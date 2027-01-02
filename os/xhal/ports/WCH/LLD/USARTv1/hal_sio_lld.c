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
 * @file    USARTv1/hal_sio_lld.c
 * @brief   WCH SIO subsystem low level driver source.
 *
 * @addtogroup SIO
 * @{
 */

#include "hal.h"

#if (HAL_USE_SIO == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/* Bits owned by the driver in the control registers. The eight times
   oversampling mode is not supported, the baud rate divider is always
   calculated for sixteen samples per bit. Devices without that mode, the
   CH32X035 for example, have the bit reserved.*/
#if defined(USART_CTLR1_OSMOD)
#define USART_CTLR1_OSMOD_FORBIDDEN         USART_CTLR1_OSMOD
#else
#define USART_CTLR1_OSMOD_FORBIDDEN         0U
#endif
#define USART_CTLR1_CFG_FORBIDDEN           (USART_CTLR1_OSMOD_FORBIDDEN |  \
                                             USART_CTLR1_PEIE           |   \
                                             USART_CTLR1_TXEIE          |   \
                                             USART_CTLR1_TCIE           |   \
                                             USART_CTLR1_RXNEIE         |   \
                                             USART_CTLR1_IDLEIE         |   \
                                             USART_CTLR1_TE             |   \
                                             USART_CTLR1_RE             |   \
                                             USART_CTLR1_UE)
#define USART_CTLR2_CFG_FORBIDDEN           (USART_CTLR2_LBDIE)
#define USART_CTLR3_CFG_FORBIDDEN           (USART_CTLR3_DMAR           |   \
                                             USART_CTLR3_DMAT           |   \
                                             USART_CTLR3_CTSIE          |   \
                                             USART_CTLR3_EIE)

/* Flags that are cleared by a status read followed by a data read.*/
#define USART_STATR_READ_CLEARED            (SIO_LLD_STATR_RX_ERRORS    |   \
                                             USART_STATR_IDLE)

/* This mask includes ORE, NE, FE, PE bits, in the order of the SIO error
   events.*/
#define USART_STATR_ONFP_Pos                USART_STATR_PE_Pos
#define USART_STATR_ONFP_Msk                (0xFU << USART_STATR_ONFP_Pos)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   USART1 SIO driver identifier.
 */
#if (CH32_SIO_USE_USART1 == TRUE) || defined(__DOXYGEN__)
SIODriver SIOD1;
#endif

/**
 * @brief   USART2 SIO driver identifier.
 */
#if (CH32_SIO_USE_USART2 == TRUE) || defined(__DOXYGEN__)
SIODriver SIOD2;
#endif

/**
 * @brief   USART3 SIO driver identifier.
 */
#if (CH32_SIO_USE_USART3 == TRUE) || defined(__DOXYGEN__)
SIODriver SIOD3;
#endif

/**
 * @brief   USART4 SIO driver identifier.
 */
#if (CH32_SIO_USE_USART4 == TRUE) || defined(__DOXYGEN__)
SIODriver SIOD4;
#endif

/**
 * @brief   USART5 SIO driver identifier.
 */
#if (CH32_SIO_USE_USART5 == TRUE) || defined(__DOXYGEN__)
SIODriver SIOD5;
#endif

/**
 * @brief   USART6 SIO driver identifier.
 */
#if (CH32_SIO_USE_USART6 == TRUE) || defined(__DOXYGEN__)
SIODriver SIOD6;
#endif

/**
 * @brief   USART7 SIO driver identifier.
 */
#if (CH32_SIO_USE_USART7 == TRUE) || defined(__DOXYGEN__)
SIODriver SIOD7;
#endif

/**
 * @brief   USART8 SIO driver identifier.
 */
#if (CH32_SIO_USE_USART8 == TRUE) || defined(__DOXYGEN__)
SIODriver SIOD8;
#endif

/**
 * @brief   USART9 SIO driver identifier.
 */
#if (CH32_SIO_USE_USART9 == TRUE) || defined(__DOXYGEN__)
SIODriver SIOD9;
#endif

/**
 * @brief   USART10 SIO driver identifier.
 */
#if (CH32_SIO_USE_USART10 == TRUE) || defined(__DOXYGEN__)
SIODriver SIOD10;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Driver default configuration.
 * @note    In this implementation it is: SIO_DEFAULT_BITRATE-8-N-1.
 */
static const SIOConfig default_config = SIO_DEFAULT_CONFIGURATION;

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Enables again the RX-related interrupt sources.
 * @details The interrupt handler masks a source when it serves it. A source
 *          stays masked for as long as the flag that was served is asserted:
 *          until then the interrupt would be requested over and over. It
 *          is enabled again when that assertion has ended, without looking
 *          at the flag: if it is asserted again that is a new event, to be
 *          notified.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 */
static void usart_enable_rx_irqs(SIODriver *siop) {
  USART_TypeDef *u = siop->usart;
  uint32_t quiet, ctlr1;

  quiet = siop->delivered | siop->taken;
  ctlr1 = u->CTLR1;
  if (((siop->enabled & SIO_EV_RX_NOTEMPTY) != 0U) &&
      ((quiet & USART_STATR_RXNE) == 0U)) {
    ctlr1 |= USART_CTLR1_RXNEIE;
  }
  if (((siop->enabled & SIO_EV_RX_IDLE) != 0U) &&
      ((quiet & USART_STATR_IDLE) == 0U)) {
    ctlr1 |= USART_CTLR1_IDLEIE;
  }
  if (((siop->enabled & SIO_EV_PARITY_ERR) != 0U) &&
      ((quiet & USART_STATR_PE) == 0U)) {
    ctlr1 |= USART_CTLR1_PEIE;
  }
  u->CTLR1 = ctlr1;
  if (((siop->enabled & SIO_EV_RX_BREAK) != 0U) &&
      ((quiet & USART_STATR_LBD) == 0U)) {
    u->CTLR2 |= USART_CTLR2_LBDIE;
  }

  /* The following 3 are grouped.*/
  if ((siop->enabled & (SIO_EV_FRAMING_ERR |
                        SIO_EV_OVERRUN_ERR |
                        SIO_EV_NOISE_ERR)) != 0U) {
    u->CTLR3 |= USART_CTLR3_EIE;
  }
}

static inline void usart_enable_tx_irq(SIODriver *siop) {

  /* The data register has been filled: the next time it is empty is a new
     event.*/
  siop->delivered &= ~USART_STATR_TXE;
  if ((siop->enabled & SIO_EV_TX_NOTFULL) != 0U) {
    siop->usart->CTLR1 |= USART_CTLR1_TXEIE;
  }
}

static inline void usart_enable_tx_end_irq(SIODriver *siop) {

  /* Only a transmission whose end has not been reported yet has an end to
     be notified: the flag is also set after reset and after the idle frame
     sent when the transmitter is enabled.*/
  if (((siop->enabled & SIO_EV_TX_END) != 0U) && !siop->txend_acked &&
      ((siop->delivered & USART_STATR_TC) == 0U)) {
    siop->usart->CTLR1 |= USART_CTLR1_TCIE;
  }
}

/**
 * @brief   Translates the status flags that a data read clears into events.
 */
static inline sioevents_t usart_statr2latched(uint32_t statr) {

  return __sio_reloc_field(statr, USART_STATR_ONFP_Msk, USART_STATR_ONFP_Pos, SIO_EV_ALL_ERRORS_POS) |
         __sio_reloc_field(statr, USART_STATR_IDLE_Msk, USART_STATR_IDLE_Pos, SIO_EV_RX_IDLE_POS);
}

/**
 * @brief   Translates the status flags that stay in the register into
 *          events.
 */
static inline sioevents_t usart_statr2evt(uint32_t statr) {

  return __sio_reloc_field(statr, USART_STATR_TXE_Msk,  USART_STATR_TXE_Pos,  SIO_EV_TX_NOTFULL_POS)  |
         __sio_reloc_field(statr, USART_STATR_RXNE_Msk, USART_STATR_RXNE_Pos, SIO_EV_RX_NOTEMPTY_POS) |
         __sio_reloc_field(statr, USART_STATR_TC_Msk,   USART_STATR_TC_Pos,   SIO_EV_TX_END_POS)      |
         __sio_reloc_field(statr, USART_STATR_LBD_Msk,  USART_STATR_LBD_Pos,  SIO_EV_RX_BREAK_POS);
}

/**
 * @brief   Records awaited events taken before their interrupt was served.
 * @details An idle flag cleared by a data read or taken by a status clear, or
 *          a transmission end whose source has been masked, has no interrupt
 *          left to wake its waiter: the USART vector is pended and the handler
 *          wakes the waiter from this record. An event the handler has served
 *          already has no waiter anymore and is not recorded.
 * @note    A data write clears the transmission complete flag too and is not
 *          recorded: the wait then lasts until the new transmission ends.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] events    events taken from the status register
 */
static inline void usart_save_wakeups(SIODriver *siop, sioevents_t events) {

#if SIO_USE_SYNCHRONIZATION == TRUE
  sioevents_t awaited = (sioevents_t)0;

  if (siop->sync_rxidle != NULL) {
    awaited |= SIO_EV_RX_IDLE;
  }
  if (siop->sync_txend != NULL) {
    awaited |= SIO_EV_TX_END;
  }
  awaited &= events;
  if (awaited != 0U) {
    siop->wakeups |= awaited;
    pficSetPending(siop->irq);
  }
#else
  (void)siop;
  (void)events;
#endif
}

#if (SIO_USE_SYNCHRONIZATION == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Wakes the waiters of the recorded events.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 */
static void usart_serve_wakeups(SIODriver *siop) {
  sioevents_t wakeups;

  chSysLockFromISR();
  wakeups = siop->wakeups;
  siop->wakeups = (sioevents_t)0;
  chSysUnlockFromISR();

  if ((wakeups & SIO_EV_RX_IDLE) != 0U) {
    __sio_wakeup_rxidle(siop);
  }
  if ((wakeups & SIO_EV_TX_END) != 0U) {
    __sio_wakeup_txend(siop);
  }
}
#endif

/**
 * @brief   Reads the status register, moving into the latch the flags that
 *          only a data register read can clear.
 * @details Nothing is moved unless one of the requested events is pending
 *          in the status register. The flags are left set in the register,
 *          where they are ignored from then on, and are cleared by the
 *          next read of a received frame. Only error flags found without
 *          a frame, which have none to wait for, are cleared at once by a
 *          dummy read of the data register.
 * @note    A frame completed between the status read and that dummy data
 *          read is taken by the latter and lost. The peripheral offers no
 *          way to close that window, which is a few clock cycles wide and
 *          is only open when an error flag is found set after its frame
 *          has been read.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] events    events being acknowledged
 * @return              The status register value, without the flags that
 *                      are in the latch.
 */
static uint32_t usart_sync_status(SIODriver *siop, sioevents_t events) {
  USART_TypeDef *u = siop->usart;
  uint32_t raw, statr, flags;

  raw   = u->STATR;
  statr = raw & ~siop->taken;
  flags = statr & USART_STATR_READ_CLEARED;
  if ((usart_statr2latched(flags) & events) != 0U) {
    siop->latched |= usart_statr2latched(flags);
    usart_save_wakeups(siop, usart_statr2latched(flags));
    if (((raw & (USART_STATR_RXNE | USART_STATR_PE)) != 0U) ||
        ((flags & SIO_LLD_STATR_RX_ERRORS) == 0U)) {
      /* There is a frame, or there is going to be one (the parity error
         flag is raised before the frame is available and must not be
         cleared until then), or it is just the idle flag, which the first
         frame of the next burst clears before it can be raised again.*/
      siop->taken |= flags;
    }
    else {
      (void)u->DATAR;
      siop->taken      = 0U;
      siop->delivered &= ~(USART_STATR_RXNE | USART_STATR_READ_CLEARED);
    }
    statr &= ~USART_STATR_READ_CLEARED;
  }

  return statr;
}

/**
 * @brief   Takes the received frame out of the data register.
 * @details The read sequence clears the error and idle flags, those not
 *          yet taken go in the latch. The flags that were set are no more,
 *          whatever is found set from now on is a new event.
 * @note    An idle flag raised between the two reads is cleared without having
 *          been seen, as measured on a CH32V205, and that idle time is not
 *          reported. The peripheral offers no way to close that window, which
 *          is a few clock cycles wide unless an interrupt comes in between.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The received frame.
 */
static inline uint32_t usart_get_frame(SIODriver *siop) {
  USART_TypeDef *u = siop->usart;
  uint32_t statr, datar;
  sioevents_t flags;

  statr = u->STATR;
  datar = u->DATAR;
  flags = usart_statr2latched(statr & ~siop->taken);
  siop->latched   |= flags;
  if ((flags & SIO_EV_RX_IDLE) != 0U) {
    usart_save_wakeups(siop, SIO_EV_RX_IDLE);
  }
  siop->taken      = 0U;
  siop->delivered &= ~(USART_STATR_RXNE | USART_STATR_READ_CLEARED);

  return datar;
}

/**
 * @brief   Returns all the pending events.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] statr     status register value, without the flags that are
 *                      in the latch
 * @return              The pending event flags.
 */
static inline sioevents_t usart_get_events(SIODriver *siop, uint32_t statr) {
  sioevents_t events;

  events = siop->latched | usart_statr2latched(statr) | usart_statr2evt(statr);

  /* The transmission complete flag is the state of the transmitter and
     stays set, as an event it is reported once per transmission.*/
  if (siop->txend_acked) {
    events &= ~SIO_EV_TX_END;
  }

  return events;
}

/**
 * @brief   Returns the pending RX events the callback has not been told about.
 * @details Those are the enabled ones whose last interrupt was served while
 *          there was no callback. It may have been the only one: a source
 *          served is masked until its flag is cleared.
 * @note    The TX events are left out: a transmission is started by writing
 *          data, not by enabling an event.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] statr     status register value, without the flags that are
 *                      in the latch
 * @return              The missed event flags.
 */
static inline sioevents_t usart_get_missed(SIODriver *siop, uint32_t statr) {

  return siop->unnotified & siop->enabled & usart_get_events(siop, statr) &
         ~(SIO_EV_TX_NOTFULL | SIO_EV_TX_END);
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level SIO driver initialization.
 *
 * @notapi
 */
void sio_lld_init(void) {

  /* Driver instances initialization.*/
#if CH32_SIO_USE_USART1 == TRUE
  sioObjectInit(&SIOD1);
  SIOD1.usart       = USART1;
  SIOD1.clock       = CH32_USART1_CLOCK;
  SIOD1.irq         = CH32_USART1_NUMBER;
#endif
#if CH32_SIO_USE_USART2 == TRUE
  sioObjectInit(&SIOD2);
  SIOD2.usart       = USART2;
  SIOD2.clock       = CH32_USART2_CLOCK;
  SIOD2.irq         = CH32_USART2_NUMBER;
#endif
#if CH32_SIO_USE_USART3 == TRUE
  sioObjectInit(&SIOD3);
  SIOD3.usart       = USART3;
  SIOD3.clock       = CH32_USART3_CLOCK;
  SIOD3.irq         = CH32_USART3_NUMBER;
#endif
#if CH32_SIO_USE_USART4 == TRUE
  sioObjectInit(&SIOD4);
  SIOD4.usart       = USART4;
  SIOD4.clock       = CH32_USART4_CLOCK;
  SIOD4.irq         = CH32_USART4_NUMBER;
#endif
#if CH32_SIO_USE_USART5 == TRUE
  sioObjectInit(&SIOD5);
  SIOD5.usart       = USART5;
  SIOD5.clock       = CH32_USART5_CLOCK;
  SIOD5.irq         = CH32_USART5_NUMBER;
#endif
#if CH32_SIO_USE_USART6 == TRUE
  sioObjectInit(&SIOD6);
  SIOD6.usart       = USART6;
  SIOD6.clock       = CH32_USART6_CLOCK;
  SIOD6.irq         = CH32_USART6_NUMBER;
#endif
#if CH32_SIO_USE_USART7 == TRUE
  sioObjectInit(&SIOD7);
  SIOD7.usart       = USART7;
  SIOD7.clock       = CH32_USART7_CLOCK;
  SIOD7.irq         = CH32_USART7_NUMBER;
#endif
#if CH32_SIO_USE_USART8 == TRUE
  sioObjectInit(&SIOD8);
  SIOD8.usart       = USART8;
  SIOD8.clock       = CH32_USART8_CLOCK;
  SIOD8.irq         = CH32_USART8_NUMBER;
#endif
#if CH32_SIO_USE_USART9 == TRUE
  sioObjectInit(&SIOD9);
  SIOD9.usart       = USART9;
  SIOD9.clock       = CH32_USART9_CLOCK;
  SIOD9.irq         = CH32_USART9_NUMBER;
#endif
#if CH32_SIO_USE_USART10 == TRUE
  sioObjectInit(&SIOD10);
  SIOD10.usart      = USART10;
  SIOD10.clock      = CH32_USART10_CLOCK;
  SIOD10.irq        = CH32_USART10_NUMBER;
#endif
}

/**
 * @brief   Configures and activates the SIO peripheral.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t sio_lld_start(SIODriver *siop) {
  const SIOConfig *config = (const SIOConfig *)siop->config;

  /* Enables the peripheral.*/
  if (false) {
  }
#if CH32_SIO_USE_USART1 == TRUE
  else if (&SIOD1 == siop) {
    rccEnableUSART1(true);
    rccResetUSART1();
  }
#endif
#if CH32_SIO_USE_USART2 == TRUE
  else if (&SIOD2 == siop) {
    rccEnableUSART2(true);
    rccResetUSART2();
  }
#endif
#if CH32_SIO_USE_USART3 == TRUE
  else if (&SIOD3 == siop) {
    rccEnableUSART3(true);
    rccResetUSART3();
  }
#endif
#if CH32_SIO_USE_USART4 == TRUE
  else if (&SIOD4 == siop) {
    rccEnableUSART4(true);
    rccResetUSART4();
  }
#endif
#if CH32_SIO_USE_USART5 == TRUE
  else if (&SIOD5 == siop) {
    rccEnableUSART5(true);
    rccResetUSART5();
  }
#endif
#if CH32_SIO_USE_USART6 == TRUE
  else if (&SIOD6 == siop) {
    rccEnableUSART6(true);
    rccResetUSART6();
  }
#endif
#if CH32_SIO_USE_USART7 == TRUE
  else if (&SIOD7 == siop) {
    rccEnableUSART7(true);
    rccResetUSART7();
  }
#endif
#if CH32_SIO_USE_USART8 == TRUE
  else if (&SIOD8 == siop) {
    rccEnableUSART8(true);
    rccResetUSART8();
  }
#endif
#if CH32_SIO_USE_USART9 == TRUE
  else if (&SIOD9 == siop) {
    rccEnableUSART9(true);
    rccResetUSART9();
  }
#endif
#if CH32_SIO_USE_USART10 == TRUE
  else if (&SIOD10 == siop) {
    rccEnableUSART10(true);
    rccResetUSART10();
  }
#endif
  else {
    chDbgAssert(false, "invalid SIO instance");
  }

  /* The waiters of the previous session are gone.*/
  siop->wakeups = (sioevents_t)0;

  /* Configures the peripheral.*/
  if (config == NULL) {
    config = &default_config;
  }
  siop->config = sio_lld_setcfg(siop, config);
  if (siop->config == NULL) {
    sio_lld_stop(siop);
    return HAL_RET_CONFIG_ERROR;
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the SIO peripheral.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 *
 * @notapi
 */
void sio_lld_stop(SIODriver *siop) {

  /* Disables the peripheral.*/
  if (false) {
  }
#if CH32_SIO_USE_USART1 == TRUE
  else if (&SIOD1 == siop) {
    rccResetUSART1();
    rccDisableUSART1();
  }
#endif
#if CH32_SIO_USE_USART2 == TRUE
  else if (&SIOD2 == siop) {
    rccResetUSART2();
    rccDisableUSART2();
  }
#endif
#if CH32_SIO_USE_USART3 == TRUE
  else if (&SIOD3 == siop) {
    rccResetUSART3();
    rccDisableUSART3();
  }
#endif
#if CH32_SIO_USE_USART4 == TRUE
  else if (&SIOD4 == siop) {
    rccResetUSART4();
    rccDisableUSART4();
  }
#endif
#if CH32_SIO_USE_USART5 == TRUE
  else if (&SIOD5 == siop) {
    rccResetUSART5();
    rccDisableUSART5();
  }
#endif
#if CH32_SIO_USE_USART6 == TRUE
  else if (&SIOD6 == siop) {
    rccResetUSART6();
    rccDisableUSART6();
  }
#endif
#if CH32_SIO_USE_USART7 == TRUE
  else if (&SIOD7 == siop) {
    rccResetUSART7();
    rccDisableUSART7();
  }
#endif
#if CH32_SIO_USE_USART8 == TRUE
  else if (&SIOD8 == siop) {
    rccResetUSART8();
    rccDisableUSART8();
  }
#endif
#if CH32_SIO_USE_USART9 == TRUE
  else if (&SIOD9 == siop) {
    rccResetUSART9();
    rccDisableUSART9();
  }
#endif
#if CH32_SIO_USE_USART10 == TRUE
  else if (&SIOD10 == siop) {
    rccResetUSART10();
    rccDisableUSART10();
  }
#endif
  else {
    chDbgAssert(false, "invalid SIO instance");
  }
}

/**
 * @brief   SIO configuration.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] config    pointer to the @p SIOConfig structure
 * @return              A pointer to the current configuration structure.
 *
 * @notapi
 */
const SIOConfig *sio_lld_setcfg(SIODriver *siop, const SIOConfig *config) {
  USART_TypeDef *u = siop->usart;
  uint32_t brr;
  syssts_t sts;

  if (config == NULL) {
    config = &default_config;
  }

  /* Sixteen samples per bit, the divider is a fixed point number with four
     fractional bits: the rounded ratio between the clock and the rate.*/
  if (config->baud == 0U) {
    return NULL;
  }
  brr = (siop->clock + (config->baud / 2U)) / config->baud;
  if ((brr < 16U) || (brr > 0xFFFFU)) {
    return NULL;
  }

  sts = chSysGetStatusAndLockX();

  /* Setting up USART.*/
  u->CTLR1 = config->ctlr1 & ~USART_CTLR1_CFG_FORBIDDEN;
  u->CTLR2 = config->ctlr2 & ~USART_CTLR2_CFG_FORBIDDEN;
  u->CTLR3 = config->ctlr3 & ~USART_CTLR3_CFG_FORBIDDEN;
  u->BRR   = brr;

  /* Resetting the status, a frame not yet read is discarded. The flags
     that are not cleared by the read sequence are cleared by writing zero.
     The transmission complete flag is the state of the transmitter and is
     left alone, there is no transmission to report.*/
  (void)u->STATR;
  (void)u->DATAR;
  u->STATR = USART_STATR_TC;
  siop->latched     = (sioevents_t)0;
  siop->taken       = 0U;
  siop->delivered   = 0U;
  siop->unnotified  = (sioevents_t)0;
  siop->txend_acked = true;

  /* Starting operations. The interrupt sources are those of the enabled
     events, the registers written above had them all disabled: this
     matters when the configuration is changed while the driver is
     running.*/
  u->CTLR1 |= USART_CTLR1_UE | USART_CTLR1_TE | USART_CTLR1_RE;
  sio_lld_update_enable_flags(siop);

  chSysRestoreStatusX(sts);

  return config;
}

/**
 * @brief       Selects one of the pre-defined SIO configurations.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] cfgnum    driver configuration number
 * @return              The configuration pointer.
 *
 * @notapi
 */
const hal_sio_config_t *sio_lld_selcfg(SIODriver *siop,
                                       unsigned cfgnum) {

#if SIO_USE_CONFIGURATIONS == TRUE
  extern const sio_configurations_t sio_configurations;

  if (cfgnum >= sio_configurations.cfgsnum) {
    return NULL;
  }

  return (const void *)sio_lld_setcfg(siop, &sio_configurations.cfgs[cfgnum]);
#else

  if (cfgnum > 0U) {
    return NULL;
  }

  return (const void *)sio_lld_setcfg(siop, NULL);
#endif
}

/**
 * @brief   Enable flags change notification.
 * @note    Framing, noise and overrun errors are flagged together with the
 *          received frame: without the multi buffer mode they have no
 *          interrupt source of their own, they are notified when the
 *          @p SIO_EV_RX_NOTEMPTY event is enabled.
 * @note    Setting a callback does not notify the RX events whose interrupt
 *          was served without one. This function does, if they are enabled and
 *          still pending: it pends the USART vector.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 */
void sio_lld_update_enable_flags(SIODriver *siop) {
  uint32_t ctlr1, ctlr2, ctlr3, quiet;
  syssts_t sts;

  sts = chSysGetStatusAndLockX();

  ctlr1 = siop->usart->CTLR1 & ~(USART_CTLR1_TXEIE  | USART_CTLR1_RXNEIE |
                                 USART_CTLR1_IDLEIE | USART_CTLR1_TCIE   |
                                 USART_CTLR1_PEIE);
  ctlr2 = siop->usart->CTLR2 & ~(USART_CTLR2_LBDIE);
  ctlr3 = siop->usart->CTLR3 & ~(USART_CTLR3_EIE);

  ctlr1 |= __sio_reloc_field(siop->enabled, SIO_EV_RX_NOTEMPTY, SIO_EV_RX_NOTEMPTY_POS, USART_CTLR1_RXNEIE_Pos) |
           __sio_reloc_field(siop->enabled, SIO_EV_TX_NOTFULL,  SIO_EV_TX_NOTFULL_POS,  USART_CTLR1_TXEIE_Pos)  |
           __sio_reloc_field(siop->enabled, SIO_EV_RX_IDLE,     SIO_EV_RX_IDLE_POS,     USART_CTLR1_IDLEIE_Pos) |
           __sio_reloc_field(siop->enabled, SIO_EV_TX_END,      SIO_EV_TX_END_POS,      USART_CTLR1_TCIE_Pos)   |
           __sio_reloc_field(siop->enabled, SIO_EV_PARITY_ERR,  SIO_EV_PARITY_ERR_POS,  USART_CTLR1_PEIE_Pos);
  ctlr2 |= __sio_reloc_field(siop->enabled, SIO_EV_RX_BREAK,    SIO_EV_RX_BREAK_POS,    USART_CTLR2_LBDIE_Pos);

  /* The following 3 are grouped.*/
  if ((siop->enabled & (SIO_EV_FRAMING_ERR |
                        SIO_EV_OVERRUN_ERR |
                        SIO_EV_NOISE_ERR)) != 0U) {
    ctlr3 |= USART_CTLR3_EIE;
  }

  /* A flag whose interrupt has been served, or that has been taken
     already, stays masked until it is cleared: it is not a new event. The
     same for the end of a transmission already reported, or of none.*/
  quiet  = siop->delivered | siop->taken;
  if (siop->txend_acked) {
    quiet |= USART_STATR_TC;
  }
  ctlr1 &= ~(__sio_reloc_field(quiet, USART_STATR_RXNE_Msk, USART_STATR_RXNE_Pos, USART_CTLR1_RXNEIE_Pos) |
             __sio_reloc_field(quiet, USART_STATR_IDLE_Msk, USART_STATR_IDLE_Pos, USART_CTLR1_IDLEIE_Pos) |
             __sio_reloc_field(quiet, USART_STATR_PE_Msk,   USART_STATR_PE_Pos,   USART_CTLR1_PEIE_Pos)   |
             __sio_reloc_field(quiet, USART_STATR_TC_Msk,   USART_STATR_TC_Pos,   USART_CTLR1_TCIE_Pos)   |
             __sio_reloc_field(quiet, USART_STATR_TXE_Msk,  USART_STATR_TXE_Pos,  USART_CTLR1_TXEIE_Pos));
  ctlr2 &= ~__sio_reloc_field(quiet, USART_STATR_LBD_Msk,  USART_STATR_LBD_Pos,  USART_CTLR2_LBDIE_Pos);

  /* Setting up the operation.*/
  siop->usart->CTLR1 = ctlr1;
  siop->usart->CTLR2 = ctlr2;
  siop->usart->CTLR3 = ctlr3;

  /* The masks are left alone, the missed events are not new ones.*/
  if ((siop->cb != NULL) &&
      (usart_get_missed(siop, siop->usart->STATR & ~siop->taken) != 0U)) {
    pficSetPending(siop->irq);
  }

  chSysRestoreStatusX(sts);
}

/**
 * @brief   Get and clears SIO error event flags.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The pending event flags.
 *
 * @notapi
 */
sioevents_t sio_lld_get_and_clear_errors(SIODriver *siop) {
  uint32_t statr;
  sioevents_t errors;
  syssts_t sts;

  sts = chSysGetStatusAndLockX();

  /* Error flags are moved from the status register to the latch.*/
  statr = usart_sync_status(siop, SIO_EV_ALL_ERRORS);

  /* The break flag is cleared by writing zero, writing one to the other
     flags leaves them alone.*/
  if ((statr & USART_STATR_LBD) != 0U) {
    siop->usart->STATR = ~USART_STATR_LBD;
    siop->latched   |= SIO_EV_RX_BREAK;
    siop->delivered &= ~USART_STATR_LBD;
  }

  errors = siop->latched & (SIO_EV_ALL_ERRORS | SIO_EV_RX_BREAK);
  siop->latched &= ~errors;

  /* Now the RX-related interrupts can be enabled again.*/
  usart_enable_rx_irqs(siop);

  chSysRestoreStatusX(sts);

  return errors;
}

/**
 * @brief   Get and clears SIO event flags.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] events    events to be returned and cleared
 * @return              The pending event flags.
 *
 * @notapi
 */
sioevents_t sio_lld_get_and_clear_events(SIODriver *siop, sioevents_t events) {
  uint32_t statr;
  sioevents_t pending;
  syssts_t sts;

  sts = chSysGetStatusAndLockX();

  statr = usart_sync_status(siop, events);
  pending = usart_get_events(siop, statr) & events;

  /* Clearing captured events. The data events follow the state of the
     data registers and cannot be cleared.*/
  siop->latched &= ~pending;
  if ((pending & SIO_EV_TX_END) != 0U) {
    siop->txend_acked   = true;
    siop->usart->CTLR1 &= ~USART_CTLR1_TCIE;
    usart_save_wakeups(siop, SIO_EV_TX_END);
  }
  if ((pending & SIO_EV_RX_BREAK) != 0U) {
    siop->usart->STATR = ~USART_STATR_LBD;
    siop->delivered   &= ~USART_STATR_LBD;
  }

  /* Now the RX-related interrupts can be enabled again.*/
  usart_enable_rx_irqs(siop);

  chSysRestoreStatusX(sts);

  return pending;
}

/**
 * @brief   Returns the pending SIO event flags.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The pending event flags.
 *
 * @notapi
 */
sioevents_t sio_lld_get_events(SIODriver *siop) {
  sioevents_t events;
  syssts_t sts;

  /* Nothing is cleared here, the status register is only read.*/
  sts = chSysGetStatusAndLockX();
  events = usart_get_events(siop, siop->usart->STATR & ~siop->taken);
  chSysRestoreStatusX(sts);

  return events;
}

/**
 * @brief   Reads data from the RX FIFO.
 * @details The function is not blocking, it writes frames until there
 *          is space available without waiting.
 *
 * @param[in] siop          pointer to an @p SIODriver structure
 * @param[in] buffer        pointer to the buffer for read frames
 * @param[in] n             maximum number of frames to be read
 * @return                  The number of frames copied from the buffer.
 * @retval 0                if the RX FIFO is empty.
 */
size_t sio_lld_read(SIODriver *siop, uint8_t *buffer, size_t n) {
  size_t rd;
  syssts_t sts;

  sts = chSysGetStatusAndLockX();

  rd = 0U;
  while ((rd < n) && !sio_lld_is_rx_empty(siop)) {
    *buffer++ = (uint8_t)usart_get_frame(siop);
    rd++;
  }

  /* If the data register has been emptied then its interrupt is enabled
     again, same for the sources of the flags cleared by the reads.*/
  usart_enable_rx_irqs(siop);

  chSysRestoreStatusX(sts);

  return rd;
}

/**
 * @brief   Writes data into the TX FIFO.
 * @details The function is not blocking, it writes frames until there
 *          is space available without waiting.
 *
 * @param[in] siop          pointer to an @p SIODriver structure
 * @param[in] buffer        pointer to the buffer for read frames
 * @param[in] n             maximum number of frames to be written
 * @return                  The number of frames copied from the buffer.
 * @retval 0                if the TX FIFO is full.
 */
size_t sio_lld_write(SIODriver *siop, const uint8_t *buffer, size_t n) {
  size_t wr;
  syssts_t sts;

  sts = chSysGetStatusAndLockX();

  wr = 0U;
  while (true) {

    /* TX FIFO full condition. The status read followed by the data write
       is also the sequence that clears the transmission complete flag.*/
    if (sio_lld_is_tx_full(siop)) {
      break;
    }

    /* Buffer emptied condition.*/
    if (wr >= n) {
      break;
    }

    siop->usart->DATAR = (uint32_t)*buffer++;
    wr++;
  }

  /* A new transmission has a new end to report and to be notified. The
     data register has been filled and the interrupt is enabled again, also
     when the last frame has left it already for an idle shift register:
     see sio_lld_put(). When nothing is written there is nothing to enable:
     a register found full was filled by a write that did it.*/
  if (wr > 0U) {
    siop->txend_acked = false;
    siop->delivered  &= ~USART_STATR_TC;
    usart_enable_tx_irq(siop);
  }
  usart_enable_tx_end_irq(siop);

  chSysRestoreStatusX(sts);

  return wr;
}

/**
 * @brief   Returns one frame from the RX FIFO.
 * @note    If the FIFO is empty then the returned value is unpredictable.
 * @note    The data register is read after the status register, the flags
 *          cleared by that sequence are kept in the latch.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The frame from RX FIFO.
 *
 * @notapi
 */
msg_t sio_lld_get(SIODriver *siop) {
  msg_t msg;
  syssts_t sts;

  sts = chSysGetStatusAndLockX();

  msg = (msg_t)usart_get_frame(siop);

  /* The data register has been emptied, its interrupt is enabled again
     together with the sources of the flags cleared by the read.*/
  usart_enable_rx_irqs(siop);

  chSysRestoreStatusX(sts);

  return msg;
}

/**
 * @brief   Pushes one frame into the TX FIFO.
 * @note    If the FIFO is full then the behavior is unpredictable.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] data      frame to be written
 *
 * @notapi
 */
void sio_lld_put(SIODriver *siop, uint_fast16_t data) {
  syssts_t sts;

  sts = chSysGetStatusAndLockX();

  /* The status read followed by the data write is the sequence that clears
     the transmission complete flag.*/
  (void)siop->usart->STATR;
  siop->usart->DATAR = data;
  siop->txend_acked  = false;
  siop->delivered   &= ~USART_STATR_TC;

  /* The data register has been filled and the interrupt is enabled again,
     also when the frame has left it already for an idle shift register:
     the register is empty again, which is a new event.*/
  usart_enable_tx_irq(siop);

  /* A new transmission has a new end to be notified.*/
  usart_enable_tx_end_irq(siop);

  chSysRestoreStatusX(sts);
}

/**
 * @brief   Control operation on a serial port.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] operation control operation code
 * @param[in,out] arg   operation argument
 *
 * @return              The control operation status.
 * @retval HAL_RET_UNKNOWN_CTL The driver implements no control operations.
 *
 * @notapi
 */
msg_t sio_lld_control(SIODriver *siop, unsigned int operation, void *arg) {

  (void)siop;
  (void)operation;
  (void)arg;

  return HAL_RET_UNKNOWN_CTL;
}

/**
 * @brief   Serves an USART interrupt.
 * @note    The handler does not read the data register: it masks the
 *          sources it has served and leaves flags and data to the code
 *          that consumes them.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 *
 * @notapi
 */
void sio_lld_serve_interrupt(SIODriver *siop) {
  USART_TypeDef *u = siop->usart;
  uint32_t ctlr1, ctlr2, ctlr3, rawstatr, statr, statrmask;
  sioevents_t events;

  chDbgAssert((siop->state == HAL_DRV_STATE_STARTING) ||
                (siop->state == HAL_DRV_STATE_READY) ||
                (siop->state == HAL_DRV_STATE_STOPPING), "invalid state");

  /* While the driver is stopping the interrupt sources are masked and the
     events discarded, the stop path resets the peripheral shortly after.*/
  if (siop->state == HAL_DRV_STATE_STOPPING) {
    u->CTLR1 &= ~(USART_CTLR1_TXEIE  | USART_CTLR1_RXNEIE |
                  USART_CTLR1_IDLEIE | USART_CTLR1_TCIE   |
                  USART_CTLR1_PEIE);
    u->CTLR2 &= ~USART_CTLR2_LBDIE;
    u->CTLR3 &= ~USART_CTLR3_EIE;
    return;
  }

  /* Read on control registers.*/
  ctlr1 = u->CTLR1;
  ctlr2 = u->CTLR2;
  ctlr3 = u->CTLR3;

  /* Flags that have been taken already and are waiting for a data read to
     be cleared are not events, their sources stay off until then.*/
  ctlr1 &= ~(__sio_reloc_field(siop->taken, USART_STATR_IDLE_Msk, USART_STATR_IDLE_Pos, USART_CTLR1_IDLEIE_Pos) |
             __sio_reloc_field(siop->taken, USART_STATR_PE_Msk,   USART_STATR_PE_Pos,   USART_CTLR1_PEIE_Pos));

  /* Calculating the mask of status bits that should be processed according
     to the state of the various CTLRx registers.*/
  statrmask = __sio_reloc_field(ctlr1, USART_CTLR1_TXEIE,  USART_CTLR1_TXEIE_Pos,  USART_STATR_TXE_Pos)  |
              __sio_reloc_field(ctlr1, USART_CTLR1_RXNEIE, USART_CTLR1_RXNEIE_Pos, USART_STATR_RXNE_Pos) |
              __sio_reloc_field(ctlr1, USART_CTLR1_IDLEIE, USART_CTLR1_IDLEIE_Pos, USART_STATR_IDLE_Pos) |
              __sio_reloc_field(ctlr1, USART_CTLR1_TCIE,   USART_CTLR1_TCIE_Pos,   USART_STATR_TC_Pos)   |
              __sio_reloc_field(ctlr1, USART_CTLR1_PEIE,   USART_CTLR1_PEIE_Pos,   USART_STATR_PE_Pos)   |
              __sio_reloc_field(ctlr2, USART_CTLR2_LBDIE,  USART_CTLR2_LBDIE_Pos,  USART_STATR_LBD_Pos);
  if ((ctlr1 & USART_CTLR1_RXNEIE) != 0U) {
    /* NOTE: Framing, noise and overrun errors come with the RX data
             interrupt, they have no source of their own because the
             multi buffer mode is not used.*/
    statrmask |= USART_STATR_NE | USART_STATR_FE | USART_STATR_ORE;
  }

  /* Status flags to be processed.*/
  rawstatr = u->STATR;
  statr = rawstatr & ~siop->taken & statrmask;
  if (statr != 0U) {

    /* Error flags handled as a group.
       NOTE: LBD is mapped here too, so RX paths stay quiescent until the
             application clears errors.*/
    if ((statr & (SIO_LLD_STATR_RX_ERRORS | USART_STATR_LBD)) != 0U) {

      /* NOTE: We could get here because various causes: PEIE, LBDIE and
               RXNEIE. Because RXNEIE we can get here even when the
               application has not enabled errors notifications.*/

#if SIO_USE_SYNCHRONIZATION == TRUE
      /* The idle state ends when an RX error event is detected. An idle
         flag still in the status register is the trace of an older idle
         time, it can only be ignored until a data read clears it.*/
      siop->latched &= ~SIO_EV_RX_IDLE;
      siop->taken   |= rawstatr & USART_STATR_IDLE;
#endif

      /* All RX-related interrupt sources disabled. Those whose flag is
         part of this event stay disabled until the flag is cleared, the
         others until the application clears the errors.*/
      ctlr1 &= ~(USART_CTLR1_PEIE | USART_CTLR1_RXNEIE | USART_CTLR1_IDLEIE);
      ctlr2 &= ~(USART_CTLR2_LBDIE);
      ctlr3 &= ~(USART_CTLR3_EIE);
      siop->delivered |= statr & (USART_STATR_PE | USART_STATR_LBD);

      /* RX waiters must always be woken on errors, the enabled mask only
         controls which IRQ sources are armed, not whether synchronization
         should notice an already pending error condition.*/
      __sio_wakeup_errors(siop);
    }
    /* If there are no errors then we check for the other RX-related
       status flags.*/
    else {

      /* Idle RX flag.*/
      if ((statr & USART_STATR_IDLE) != 0U) {

        /* Interrupt source disabled.*/
        ctlr1 &= ~USART_CTLR1_IDLEIE;
        siop->delivered |= USART_STATR_IDLE;

        /* Waiting thread woken, if any.*/
        __sio_wakeup_rxidle(siop);
      }

      /* RX FIFO is non-empty.*/
      if ((statr & USART_STATR_RXNE) != 0U) {

#if SIO_USE_SYNCHRONIZATION == TRUE
        /* The idle state ends when an RX data event is detected, see
           above. The idle source stays enabled when the flag is clear:
           the end of this burst must be notified.
           An idle flag notified in this same pass is kept: with the
           interrupt served late the two flags cannot be ordered, and
           taking it would leave the waiter just woken with nothing to
           find. The same for one still to be notified from the record. At
           worst an idle time is reported once too often.*/
        if ((siop->wakeups & SIO_EV_RX_IDLE) == 0U) {
          siop->latched &= ~SIO_EV_RX_IDLE;
        }
        if (((rawstatr & USART_STATR_IDLE) != 0U) &&
            ((statr & USART_STATR_IDLE) == 0U)) {
          siop->taken |= USART_STATR_IDLE;
          ctlr1 &= ~USART_CTLR1_IDLEIE;
        }
#endif

        /* Interrupt source disabled.*/
        ctlr1 &= ~USART_CTLR1_RXNEIE;
        siop->delivered |= USART_STATR_RXNE;

        /* Waiting thread woken, if any.*/
        __sio_wakeup_rx(siop);
      }
    }

    /* TX FIFO is non-full.*/
    if ((statr & USART_STATR_TXE) != 0U) {

      /* Interrupt source disabled, until the data register is filled
         again: an empty register that has been notified is not notified
         again by enabling the event.*/
      ctlr1 &= ~USART_CTLR1_TXEIE;
      siop->delivered |= USART_STATR_TXE;

      /* Waiting thread woken, if any.*/
      __sio_wakeup_tx(siop);
    }

    /* Physical transmission end.*/
    if ((statr & USART_STATR_TC) != 0U) {

      /* Interrupt source disabled, until the next transmission.*/
      ctlr1 &= ~USART_CTLR1_TCIE;
      siop->delivered |= USART_STATR_TC;

      /* Waiting thread woken, if any.*/
      __sio_wakeup_txend(siop);
    }
  }

#if SIO_USE_SYNCHRONIZATION == TRUE
  /* Events taken by a data read or by a status clear before getting here.
     This comes after the errors: they have woken the RX waiters already.*/
  if (siop->wakeups != 0U) {
    usart_serve_wakeups(siop);
  }
#endif

  /* Updating control registers, some sources could have been disabled.*/
  u->CTLR1 = ctlr1;
  u->CTLR2 = ctlr2;
  u->CTLR3 = ctlr3;

  /* The callback is invoked, also for the events it has missed. Without a
     callback they are recorded, see sio_lld_update_enable_flags().*/
  events = usart_statr2latched(statr) | usart_statr2evt(statr);
  if (siop->cb == NULL) {
    siop->unnotified |= events;
  }
  else {
    events |= usart_get_missed(siop, rawstatr & ~siop->taken);
    siop->unnotified &= ~events;
    if (events != 0U) {
      __sio_callback(siop);
    }
  }
}

#endif /* HAL_USE_SIO == TRUE */

/** @} */
