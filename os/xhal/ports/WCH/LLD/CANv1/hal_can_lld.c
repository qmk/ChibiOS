/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

/**
 * @file    CANv1/hal_can_lld.c
 * @brief   CH32 CAN subsystem low level driver source.
 *
 * @addtogroup CAN
 * @{
 */

#include "hal.h"

#if HAL_USE_CAN || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define CAN_START_TIMEOUT          TIME_MS2I(250U)
#define CAN_CTLR_OPTIONS           (CAN_CTLR_DBF | CAN_CTLR_TTCM |          \
                                    CAN_CTLR_ABOM | CAN_CTLR_AWUM |         \
                                    CAN_CTLR_NART | CAN_CTLR_RFLM |         \
                                    CAN_CTLR_TXFP)
#define CAN_BTIMR_OPTIONS          (CAN_BTIMR_SILM | CAN_BTIMR_LBKM |       \
                                    CAN_BTIMR_SJW_Msk | CAN_BTIMR_TS2_Msk | \
                                    CAN_BTIMR_TS1_Msk | CAN_BTIMR_BRP_Msk)

/* The device headers name the registers and the bits of the mailboxes and of
   the FIFOs in different ways, the layout is the same.*/
#define TSTATR_RQCP(n)             (1U << ((n) * 8U))
#define TSTATR_TXOK(n)             (2U << ((n) * 8U))
#define TSTATR_ABRQ(n)             (128U << ((n) * 8U))
#define TSTATR_TME(n)              (1U << (26U + (n)))
#define TSTATR_RQCP_ALL            (TSTATR_RQCP(0U) | TSTATR_RQCP(1U) |    \
                                    TSTATR_RQCP(2U))
#define TSTATR_TME_ALL             (TSTATR_TME(0U) | TSTATR_TME(1U) |      \
                                    TSTATR_TME(2U))
#define RFIFO_FMP                  (3U << 0)
#define RFIFO_FOVR                 (1U << 4)
#define RFIFO_RFOM                 (1U << 5)

/**
 * @brief   Accesses a receive FIFO register, they follow TSTATR.
 */
#define CAN_RFIFO(canp, n)                                                  \
  ((&(canp)->can->TSTATR)[1U + (n)])

/**
 * @brief   Accesses a transmission mailbox.
 */
#define CAN_TX_MAILBOX(canp, n)                                             \
  (((ch32_can_mailbox_t *)(uint32_t)&(canp)->can->TXMIR0)[n])

/**
 * @brief   Accesses a receive FIFO output mailbox.
 */
#define CAN_RX_MAILBOX(canp, n)                                             \
  (((ch32_can_mailbox_t *)(uint32_t)&(canp)->can->RXMIR0)[n])

/**
 * @brief   Type of a mailbox registers block.
 */
typedef struct {
  volatile uint32_t         IR;         /**< @brief Identifier.             */
  volatile uint32_t         DTR;        /**< @brief Length and time stamp.  */
  volatile uint32_t         DLR;        /**< @brief Data, low word.         */
  volatile uint32_t         DHR;        /**< @brief Data, high word.        */
} ch32_can_mailbox_t;

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

hal_can_driver_c CAND1;

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/* Thread-context startup handshakes, not used by X/I-class APIs.*/
static bool can_lld_wait(hal_can_driver_c *canp,
                         uint32_t mask, uint32_t value) {
  systime_t start = chVTGetSystemTimeX();

  while ((canp->can->STATR & mask) != value) {
    if (chTimeDiffX(start, chVTGetSystemTimeX()) >= CAN_START_TIMEOUT) {
      return false;
    }
    chThdSleep(1);
  }
  return true;
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Initializes the driver without accessing stopped hardware.
 * @notapi
 */
void can_lld_init(void) {

  canObjectInit(&CAND1);
  CAND1.can = CAN1;
}

/**
 * @brief   Configures and starts the controller.
 * @notapi
 */
msg_t can_lld_start(hal_can_driver_c *canp) {
  const hal_can_config_t *cfg = (const hal_can_config_t *)canp->config;

  if (cfg == NULL) {
    cfg = can_lld_selcfg(canp, 0U);
  }
  if ((cfg == NULL) || (can_lld_setcfg(canp, cfg) == NULL)) {
    return HAL_RET_CONFIG_ERROR;
  }
  canp->config = cfg;

  rccEnableCAN1(true);
  rccResetCAN1();
  canp->can->INTENR = 0U;

  /* Reset leaves bxCAN asleep. INRQ must be set with SLEEP cleared.*/
  canp->can->CTLR = CAN_CTLR_INRQ;
  if (!can_lld_wait(canp, CAN_STATR_INAK | CAN_STATR_SLAK, CAN_STATR_INAK)) {
    goto failed;
  }
  canp->can->BTIMR = cfg->btimr;
  canp->can->CTLR = cfg->ctlr | CAN_CTLR_INRQ;
  can_lld_set_filters(canp, 0U, NULL);
  can_lld_reset(canp);

  /* Exit requires bus synchronization (11 recessive bits). A disconnected
     or dominant RX input must not leave drvStart() blocked indefinitely.*/
  canp->can->CTLR = cfg->ctlr;
  if (!can_lld_wait(canp, CAN_STATR_INAK, 0U)) {
    goto failed;
  }

  canp->can->STATR = CAN_STATR_ERRI | CAN_STATR_WKUI | CAN_STATR_SLAKI;
  canp->can->TSTATR = TSTATR_RQCP_ALL;
  canp->can->INTENR = CAN_INTENR_TMEIE | CAN_INTENR_FMPIE0 | CAN_INTENR_FMPIE1 |
                      CAN_INTENR_ERRIE | CAN_INTENR_BOFIE | CAN_INTENR_EPVIE |
                      CAN_INTENR_EWGIE | CAN_INTENR_FOVIE0 | CAN_INTENR_FOVIE1
                      #if CAN_USE_SLEEP_MODE
                      | CAN_INTENR_WKUIE
                      #endif
                      #if CH32_CAN_REPORT_ALL_ERRORS
                      | CAN_INTENR_LECIE
                      #endif
                      ;

  return HAL_RET_SUCCESS;

failed:
  canp->can->INTENR = 0U;
  rccResetCAN1();
  rccDisableCAN1();
  return HAL_RET_HW_FAILURE;
}

/**
 * @brief   Disables interrupts and discards pending transfers.
 * @notapi
 */
void can_lld_stop(hal_can_driver_c *canp) {

  canp->can->INTENR = 0U;
  rccResetCAN1();
  rccDisableCAN1();
}

/**
 * @brief   Resets the frontend's cached notifications.
 * @notapi
 */
void can_lld_reset(hal_can_driver_c *canp) {

  canp->events = 0U;
  canp->rx_mailbox_mask = 0U;
  canp->tx_mailbox_mask = 0U;
  canp->tx_error_mask = 0U;
  canp->errors = 0U;
}

/**
 * @brief   Validates a configuration without touching hardware.
 * @note    Hardware changes require stop/start.
 * @notapi
 */
const hal_can_config_t *can_lld_setcfg(hal_can_driver_c *canp,
                                      const hal_can_config_t *config) {

  if (config == NULL) {
    return can_lld_selcfg(canp, 0U);
  }
  if (((config->ctlr & ~CAN_CTLR_OPTIONS) != 0U) ||
      ((config->btimr & ~CAN_BTIMR_OPTIONS) != 0U) ||
      (((config->btimr & CAN_BTIMR_TS2_Msk) >> CAN_BTIMR_TS2_Pos) >=
       CH32_CAN_MAX_TS2) ||
      (((config->btimr & CAN_BTIMR_SJW_Msk) >> CAN_BTIMR_SJW_Pos) >=
       CH32_CAN_MAX_SJW) ||
      (((config->btimr & CAN_BTIMR_SJW_Msk) >> CAN_BTIMR_SJW_Pos) >
       ((config->btimr & CAN_BTIMR_TS2_Msk) >> CAN_BTIMR_TS2_Pos))) {
    return NULL;
  }
  if ((canp->state == HAL_DRV_STATE_READY) && (config != canp->config)) {
    return NULL;
  }
  return config;
}

/**
 * @brief   Selects a user configuration; no guessed default bit rate.
 * @notapi
 */
const hal_can_config_t *can_lld_selcfg(hal_can_driver_c *canp,
                                      unsigned cfgnum) {
#if CAN_USE_CONFIGURATIONS
  extern const can_configurations_t can_configurations;

  if (cfgnum < can_configurations.cfgsnum) {
    return can_lld_setcfg(canp, &can_configurations.cfgs[cfgnum]);
  }
#else
  (void)canp;
  (void)cfgnum;
#endif
  return NULL;
}

/**
 * @brief   Callback association hook; notifications also serve waiters.
 * @notapi
 */
void can_lld_set_callback(hal_can_driver_c *canp, drv_cb_t cb) {

  (void)canp;
  (void)cb;
}

/**
 * @brief   Determines whether a frame can be transmitted.
 *
 * @param[in] canp      pointer to the @p hal_can_driver_c object
 * @param[in] mailbox   mailbox number, @p CAN_ANY_MAILBOX for any mailbox
 *
 * @return              The queue space availability.
 * @retval false        no space in the transmit queue.
 * @retval true         transmit slot available.
 *
 * @notapi
 */
bool can_lld_is_tx_empty(hal_can_driver_c *canp, canmbx_t mailbox) {

  switch (mailbox) {
  case CAN_ANY_MAILBOX:
    return (canp->can->TSTATR & TSTATR_TME_ALL) != 0;
  case 1:
    return (canp->can->TSTATR & TSTATR_TME(0U)) != 0;
  case 2:
    return (canp->can->TSTATR & TSTATR_TME(1U)) != 0;
  case 3:
    return (canp->can->TSTATR & TSTATR_TME(2U)) != 0;
  default:
    return false;
  }
}

/**
 * @brief   Inserts a frame into the transmit queue.
 *
 * @param[in] canp      pointer to the @p hal_can_driver_c object
 * @param[in] ctfp      pointer to the CAN frame to be transmitted
 * @param[in] mailbox   mailbox number,  @p CAN_ANY_MAILBOX for any mailbox
 *
 * @notapi
 */
void can_lld_transmit(hal_can_driver_c *canp,
                      canmbx_t mailbox,
                      const CANTxFrame *ctfp) {
  uint32_t txmir, data[2] = {0U, 0U};
  unsigned i, bytes;
  ch32_can_mailbox_t *tmbp;

  /* Pointer to a free transmission mailbox.*/
  switch (mailbox) {
  case CAN_ANY_MAILBOX:
    tmbp = &CAN_TX_MAILBOX(canp, (canp->can->TSTATR & CAN_TSTATR_CODE) >>
                                 CAN_TSTATR_CODE_Pos);
    break;
  case 1:
    tmbp = &CAN_TX_MAILBOX(canp, 0U);
    break;
  case 2:
    tmbp = &CAN_TX_MAILBOX(canp, 1U);
    break;
  case 3:
    tmbp = &CAN_TX_MAILBOX(canp, 2U);
    break;
  default:
    return;
  }

  /* Preparing the message.*/
  if (ctfp->IDE)
    txmir = ((uint32_t)ctfp->EID << 3) | ((uint32_t)ctfp->RTR << 1) |
            CAN_TXMIR_IDE;
  else
    txmir = ((uint32_t)ctfp->SID << 21) | ((uint32_t)ctfp->RTR << 1);
  tmbp->DTR = ctfp->DLC;
  bytes = ctfp->RTR ? 0U : (ctfp->DLC > 8U ? 8U : ctfp->DLC);
  for (i = 0U; i < bytes; i++) {
    data[i / 4U] |= (uint32_t)ctfp->data8[i] << ((i % 4U) * 8U);
  }
  tmbp->DLR = data[0];
  tmbp->DHR = data[1];
  tmbp->IR  = txmir | CAN_TXMIR_TXRQ;
}

/**
 * @brief   Determines whether a frame has been received.
 *
 * @param[in] canp      pointer to the @p hal_can_driver_c object
 * @param[in] mailbox   mailbox number, @p CAN_ANY_MAILBOX for any mailbox
 *
 * @return              The queue space availability.
 * @retval false        no space in the transmit queue.
 * @retval true         transmit slot available.
 *
 * @notapi
 */
bool can_lld_is_rx_nonempty(hal_can_driver_c *canp, canmbx_t mailbox) {

  switch (mailbox) {
  case CAN_ANY_MAILBOX:
    return ((CAN_RFIFO(canp, 0U) & RFIFO_FMP) != 0 ||
            (CAN_RFIFO(canp, 1U) & RFIFO_FMP) != 0);
  case 1:
    return (CAN_RFIFO(canp, 0U) & RFIFO_FMP) != 0;
  case 2:
    return (CAN_RFIFO(canp, 1U) & RFIFO_FMP) != 0;
  default:
    return false;
  }
}

/**
 * @brief   Receives a frame from the input queue.
 *
 * @param[in] canp      pointer to the @p hal_can_driver_c object
 * @param[in] mailbox   mailbox number, @p CAN_ANY_MAILBOX for any mailbox
 * @param[out] crfp     pointer to the buffer where the CAN frame is copied
 *
 * @notapi
 */
void can_lld_receive(hal_can_driver_c *canp,
                     canmbx_t mailbox,
                     CANRxFrame *crfp) {
  uint32_t rxmir, rxmdtr;

  if (mailbox == CAN_ANY_MAILBOX) {
    if ((CAN_RFIFO(canp, 0U) & RFIFO_FMP) != 0)
      mailbox = 1;
    else if ((CAN_RFIFO(canp, 1U) & RFIFO_FMP) != 0)
      mailbox = 2;
    else {
      /* Should not happen, do nothing.*/
      return;
    }
  }
  switch (mailbox) {
  case 1:
    /* Fetches the message.*/
    rxmir  = CAN_RX_MAILBOX(canp, 0U).IR;
    rxmdtr = CAN_RX_MAILBOX(canp, 0U).DTR;
    crfp->data32[0] = CAN_RX_MAILBOX(canp, 0U).DLR;
    crfp->data32[1] = CAN_RX_MAILBOX(canp, 0U).DHR;

    /* Releases the mailbox.*/
    CAN_RFIFO(canp, 0U) = RFIFO_RFOM;

    /* If the queue is empty re-enables the interrupt in order to generate
       events again.*/
    if ((CAN_RFIFO(canp, 0U) & RFIFO_FMP) == 0)
      canp->can->INTENR |= CAN_INTENR_FMPIE0;
    break;
  case 2:
    /* Fetches the message.*/
    rxmir  = CAN_RX_MAILBOX(canp, 1U).IR;
    rxmdtr = CAN_RX_MAILBOX(canp, 1U).DTR;
    crfp->data32[0] = CAN_RX_MAILBOX(canp, 1U).DLR;
    crfp->data32[1] = CAN_RX_MAILBOX(canp, 1U).DHR;

    /* Releases the mailbox.*/
    CAN_RFIFO(canp, 1U) = RFIFO_RFOM;

    /* If the queue is empty re-enables the interrupt in order to generate
       events again.*/
    if ((CAN_RFIFO(canp, 1U) & RFIFO_FMP) == 0)
      canp->can->INTENR |= CAN_INTENR_FMPIE1;
    break;
  default:
    /* Should not happen, do nothing.*/
    return;
  }

  /* Decodes the various fields in the RX frame.*/
  crfp->RTR = (rxmir & CAN_RXMIR_RTR) >> CAN_RXMIR_RTR_Pos;
  crfp->IDE = (rxmir & CAN_RXMIR_IDE) >> CAN_RXMIR_IDE_Pos;
  if (crfp->IDE)
    crfp->EID = rxmir >> 3;
  else
    crfp->SID = rxmir >> 21;
  crfp->DLC = rxmdtr & CAN_RXMDTR_DLC;
  crfp->FMI = (uint8_t)(rxmdtr >> CAN_RXMDTR_FMI_Pos);
  crfp->TIME = (uint16_t)(rxmdtr >> CAN_RXMDTR_TIME_Pos);
}

/**
 * @brief   Tries to abort an ongoing transmission.
 *
 * @param[in] canp      pointer to the @p hal_can_driver_c object
 * @param[in] mailbox   mailbox number
 *
 * @notapi
 */
void can_lld_abort(hal_can_driver_c *canp,
                   canmbx_t mailbox) {

  if ((mailbox >= 1U) && (mailbox <= CAN_TX_MAILBOXES)) {
    canp->can->TSTATR = TSTATR_ABRQ(0U) << ((mailbox - 1U) * 8U);
  }
}

#if CAN_USE_SLEEP_MODE || defined(__DOXYGEN__)
/**
 * @brief   Enters the sleep mode.
 *
 * @param[in] canp      pointer to the @p hal_can_driver_c object
 *
 * @notapi
 */
void can_lld_sleep(hal_can_driver_c *canp) {

  canp->can->CTLR |= CAN_CTLR_SLEEP;
}

/**
 * @brief   Enforces leaving the sleep mode.
 *
 * @param[in] canp      pointer to the @p hal_can_driver_c object
 *
 * @notapi
 */
void can_lld_wakeup(hal_can_driver_c *canp) {

  canp->can->CTLR &= ~CAN_CTLR_SLEEP;
}
#endif /* CAN_USE_SLEEP_MODE */

/**
 * @brief   Services transmission completions.
 * @notapi
 */
void can_lld_serve_tx_interrupt(hal_can_driver_c *canp) {
  uint32_t tstatr = canp->can->TSTATR;
  canmbxmask_t flags = 0U;
  unsigned i;

  /* Only RQCP bits are W1C acknowledgements; never replay abort requests.*/
  canp->can->TSTATR = tstatr & TSTATR_RQCP_ALL;
  if (((canp->can->INTENR & CAN_INTENR_TMEIE) == 0U) ||
      ((canp->state != HAL_DRV_STATE_READY) && (canp->state != CAN_SLEEP))) {
    return;
  }
  for (i = 0U; i < CAN_TX_MAILBOXES; i++) {
    uint32_t status = tstatr >> (i * 8U);
    canmbxmask_t mask = CAN_MAILBOX_TO_MASK(i + 1U);

    if ((status & TSTATR_RQCP(0U)) != 0U) {
      flags |= mask;
      /* A completed abort is not a successful transmission either.*/
      if ((status & TSTATR_TXOK(0U)) == 0U) {
        flags |= mask << 16U;
      }
    }
  }
  if (flags != 0U) {
    _can_tx_empty_isr(canp, flags);
  }
}

/**
 * @brief   Services one receive FIFO.
 */
static void can_lld_serve_rx_interrupt(hal_can_driver_c *canp,
                                       unsigned fifo) {
  volatile uint32_t *rfifo = &CAN_RFIFO(canp, fifo);
  uint32_t status = *rfifo;
  uint32_t fmpie = fifo == 0U ? CAN_INTENR_FMPIE0 : CAN_INTENR_FMPIE1;
  uint32_t fovie = fifo == 0U ? CAN_INTENR_FOVIE0 : CAN_INTENR_FOVIE1;
  uint32_t intenr = canp->can->INTENR;

  /* FIFO register layouts match. Acknowledge overflow before callbacks,
     without releasing a frame or clearing unrelated W1C bits.*/
  if ((status & RFIFO_FOVR) != 0U) {
    *rfifo = RFIFO_FOVR;
  }
  if (canp->state == HAL_DRV_STATE_STARTING) {
    /* A frame left in the FIFO repeats the interrupt and can keep drvStart()
       from ending, it is discarded. Masking the source instead would lose
       the notifications, only receive() enables it again.*/
    if ((status & RFIFO_FMP) != 0U) {
      *rfifo = RFIFO_RFOM;
    }
    return;
  }
  if ((canp->state != HAL_DRV_STATE_READY) && (canp->state != CAN_SLEEP)) {
    /* Being stopped, a pending frame can keep drvStop() from going on. All
       sources are masked, like can_lld_stop() does.*/
    canp->can->INTENR = 0U;
    return;
  }
  if (((status & RFIFO_FMP) != 0U) && ((intenr & fmpie) != 0U)) {
    /* The consumer must drain this FIFO. receive() rearms the notification
       once it is empty, matching the classic HAL notification model.*/
    canp->can->INTENR &= ~fmpie;
    _can_rx_full_isr(canp, CAN_MAILBOX_TO_MASK(fifo + 1U));
  }
  if (((status & RFIFO_FOVR) != 0U) && ((intenr & fovie) != 0U)) {
    _can_error_isr(canp, CAN_OVERFLOW_ERROR);
  }
}

/**
 * @brief   Services FIFO0.
 * @notapi
 */
void can_lld_serve_rx0_interrupt(hal_can_driver_c *canp) {

  can_lld_serve_rx_interrupt(canp, 0U);
}

/**
 * @brief   Services FIFO1.
 * @notapi
 */
void can_lld_serve_rx1_interrupt(hal_can_driver_c *canp) {

  can_lld_serve_rx_interrupt(canp, 1U);
}

/**
 * @brief   Services enabled status-change and error events.
 * @notapi
 */
void can_lld_serve_sce_interrupt(hal_can_driver_c *canp) {
  uint32_t statr = canp->can->STATR;
  uint32_t intenr = canp->can->INTENR;
  uint32_t errsr = canp->can->ERRSR;
  canerror_t errors;

  canp->can->STATR = statr & (CAN_STATR_ERRI | CAN_STATR_WKUI |
                              CAN_STATR_SLAKI);
  if ((canp->state != HAL_DRV_STATE_READY) && (canp->state != CAN_SLEEP)) {
    return;
  }
#if CAN_USE_SLEEP_MODE
  if (((statr & CAN_STATR_WKUI) != 0U) && ((intenr & CAN_INTENR_WKUIE) != 0U) &&
      (canp->state == CAN_SLEEP)) {
    can_lld_wakeup(canp);
    _can_wakeup_isr(canp);
  }
#endif
  if (((statr & CAN_STATR_ERRI) != 0U) && ((intenr & CAN_INTENR_ERRIE) != 0U)) {
    errors = (errsr & (CAN_ERRSR_EWGF | CAN_ERRSR_EPVF | CAN_ERRSR_BOFF));
#if CH32_CAN_REPORT_ALL_ERRORS
    if (((errsr & CAN_ERRSR_LEC) != 0U) &&
        ((errsr & CAN_ERRSR_LEC) != CAN_ERRSR_LEC)) {
      errors |= CAN_FRAMING_ERROR;
    }
#endif
    /* Retain HAL's raw ERRSR low halfword in bits 31:16.*/
    _can_error_isr(canp, errors | (errsr << 16U));
  }
}

/**
 * @brief   Replaces all filter banks; zero entries selects accept-all FIFO0.
 * @note    Caller serializes access and quiesces traffic during replacement.
 * @notapi
 */
void can_lld_set_filters(hal_can_driver_c *canp, uint8_t num,
                         const CANFilter *cfp) {
  uint32_t used = 0U;
  unsigned i;
  bool valid = (num <= CH32_CAN_MAX_FILTERS) && ((num == 0U) || (cfp != NULL));

  if (valid) {
    for (i = 0U; i < num; i++) {
      uint32_t mask;

      if (cfp[i].filter >= CH32_CAN_MAX_FILTERS) {
        valid = false;
        break;
      }
      mask = 1U << cfp[i].filter;
      if ((used & mask) != 0U) {
        valid = false;
        break;
      }
      used |= mask;
    }
  }
  chDbgAssert(valid, "invalid filters");
  if (!valid) {
    return;
  }

  canp->can->FCTLR |= CAN_FCTLR_FINIT;
  canp->can->FWR = 0U;
  canp->can->FMCFGR = 0U;
  canp->can->FSCFGR = 0U;
  canp->can->FAFIFOR = 0U;
  for (i = 0U; i < CH32_CAN_MAX_FILTERS; i++) {
    canp->can->FR[i * 2U] = 0U;
    canp->can->FR[(i * 2U) + 1U] = 0U;
  }
  if (num == 0U) {
    canp->can->FSCFGR = 1U;
    canp->can->FWR = 1U;
  }
  else {
    for (i = 0U; i < num; i++) {
      uint32_t mask = 1U << cfp[i].filter;

      if (cfp[i].mode != 0U) {
        canp->can->FMCFGR |= mask;
      }
      if (cfp[i].scale != 0U) {
        canp->can->FSCFGR |= mask;
      }
      if (cfp[i].assignment != 0U) {
        canp->can->FAFIFOR |= mask;
      }
      canp->can->FR[cfp[i].filter * 2U] = cfp[i].register1;
      canp->can->FR[(cfp[i].filter * 2U) + 1U] = cfp[i].register2;
    }
    canp->can->FWR = used;
  }
  canp->can->FCTLR &= ~CAN_FCTLR_FINIT;
}

/**
 * @brief   Replaces the filter table of a ready controller.
 * @note    Serialize with lifecycle operations and quiesce bus traffic;
 *          reception is disabled while FINIT is set. Reapply after restart.
 * @api
 */
void canCH32SetFilters(hal_can_driver_c *canp, uint8_t num,
                       const CANFilter *cfp) {

  chDbgCheck(canp != NULL);
  chSysLock();
  chDbgAssert(canp->state == HAL_DRV_STATE_READY, "invalid state");
  can_lld_set_filters(canp, num, cfp);
  chSysUnlock();
}

#endif /* HAL_USE_CAN */

/** @} */
