/*
    T3 Gemstone - Copyright (C) 2026 T3 Foundation (https://t3vakfi.org).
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
 * @file    MBOXv1/hal_mailbox_lld.c
 * @brief   AM67 mailbox subsystem low level driver source.
 *
 * @addtogroup HAL_MAILBOX
 * @{
 */

#include "hal.h"

#if (HAL_USE_MAILBOX == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   Maximum number of callback invocations for a single interrupt.
 * @details Bounds the time spent in the handler when the callback keeps
 *          finding new messages or does not drain the FIFOs.
 */
#define MAILBOX_MAX_ROUNDS                  4U

/**
 * @brief   Mask of the valid FIFO numbers.
 */
#define MAILBOX_FIFO_MASK                   ((1U << TI_MAILBOX_NUM_FIFOS) - 1U)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   MAILBOX0 driver identifier.
 */
#if (AM67_MAILBOX_USE_MAILBOX0 == TRUE) || defined(__DOXYGEN__)
MailboxDriver MAILBOXD1;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Converts a FIFO mask into the matching NEWMSG interrupt bits.
 *
 * @param[in] fifos     mask of FIFO numbers
 * @return              The interrupt bits mask.
 */
static uint32_t mailbox_newmsg_bits(uint32_t fifos) {
  uint32_t bits = 0U;
  uint32_t f;

  for (f = 0U; f < TI_MAILBOX_NUM_FIFOS; f++) {
    if ((fifos & (1U << f)) != 0U) {
      bits |= TI_MAILBOX_IRQ_NEWMSG(f);
    }
  }

  return bits;
}

/**
 * @brief   Returns the mask of the FIFOs holding messages.
 *
 * @param[in] mbp       pointer to the @p MailboxDriver object
 * @param[in] fifos     mask of the FIFOs to be checked
 * @return              The mask of non-empty FIFOs.
 */
static uint32_t mailbox_nonempty(MailboxDriver *mbp, uint32_t fifos) {
  uint32_t pending = 0U;
  uint32_t f;

  for (f = 0U; f < TI_MAILBOX_NUM_FIFOS; f++) {
    if (((fifos & (1U << f)) != 0U) &&
        ((mbp->mbx->MSGSTATUS[f] & TI_MAILBOX_MSGSTATUS_MASK) != 0U)) {
      pending |= (1U << f);
    }
  }

  return pending;
}

/**
 * @brief   Validates a configuration.
 *
 * @param[in] mbp       pointer to the @p MailboxDriver object
 * @param[in] config    configuration to be validated
 * @return              The configuration if valid, @p NULL otherwise.
 */
static const MailboxConfig *mailbox_validate_config(MailboxDriver *mbp,
                                                    const MailboxConfig *config) {

  if (config == NULL) {
    return NULL;
  }

  /* The vector of the driver serves one interrupt user only, any other user
     would enable bits that never interrupt this core.*/
  if ((config->user != mbp->user) ||
      ((config->rx_fifos & ~MAILBOX_FIFO_MASK) != 0U)) {
    return NULL;
  }

  return config;
}

/**
 * @brief   Common interrupt service routine.
 * @details The callback runs out of the system lock. A FIFO is acknowledged
 *          only after it has been drained. It is acknowledged first and
 *          checked again afterward, so that a message arriving in between is
 *          not lost. A FIFO still holding messages after the last round is
 *          masked, @p mailbox_lld_fetch() unmasks it once empty.
 *
 * @param[in] mbp       pointer to the @p MailboxDriver object
 */
static void mailbox_serve_interrupt(MailboxDriver *mbp) {
  const MailboxConfig *config = (const MailboxConfig *)mbp->config;
  TI_MAILBOX_IRQ_TypeDef *irqp = &mbp->mbx->IRQ[config->user];
  uint32_t rxbits = mailbox_newmsg_bits(config->rx_fifos);
  uint32_t status, fifos, pending, f;
  unsigned round;

  /* Only the sources enabled by this driver are ever expected, anything else
     standing would keep a level-sensitive line asserted forever, it is
     masked here.*/
  status = irqp->STATUS_CLR;
  if ((status & ~rxbits) != 0U) {
    irqp->ENABLE_CLR = status & ~rxbits;
  }

  fifos = 0U;
  for (f = 0U; f < TI_MAILBOX_NUM_FIFOS; f++) {
    if ((status & TI_MAILBOX_IRQ_NEWMSG(f) & rxbits) != 0U) {
      fifos |= (1U << f);
    }
  }

  for (round = 0U; (fifos != 0U) && (round < MAILBOX_MAX_ROUNDS); round++) {
    drv_cb_t cb = mbp->cb;

    if (cb != NULL) {
      cb(mbp);
    }

    /* Acknowledge, then look again: a message posted after the callback
       drained the FIFO is seen here and gets another round.*/
    irqp->STATUS_CLR = mailbox_newmsg_bits(fifos);
    fifos = mailbox_nonempty(mbp, fifos);
  }

  /* Still not drained after the last round, masked until the application
     fetches the messages. The FIFO is checked again after masking because a
     concurrent fetch could have emptied it before the mask took effect, and
     then nobody would unmask it.*/
  if (fifos != 0U) {
    pending = mailbox_newmsg_bits(fifos);
    irqp->ENABLE_CLR = pending;
    fifos = mailbox_nonempty(mbp, fifos);
    irqp->ENABLE_SET = pending & ~mailbox_newmsg_bits(fifos);
  }

  /* After the rounds and the masking: the waiting thread finds the FIFOs
     through mboxGetPendingX(), masked ones included.*/
  __mbox_wakeup_rx(mbp);
}

/**
 * @brief   Vector handler.
 *
 * @param[in] arg       pointer to the @p MailboxDriver object
 * @return              The preemption required flag.
 */
static bool mailbox_irq_handler(void *arg) {
  MailboxDriver *mbp = (MailboxDriver *)arg;
  bool preemption_required;

  /* Called out of the lock, the driver callback must not run while holding
     it.*/
  mailbox_serve_interrupt(mbp);

  chSysLockFromISR();
  preemption_required = chSchIsPreemptionRequired();
  chSysUnlockFromISR();

  return preemption_required;
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level MAILBOX driver initialization.
 *
 * @notapi
 */
void mailbox_lld_init(void) {

#if AM67_MAILBOX_USE_MAILBOX0 == TRUE
  mboxObjectInit(&MAILBOXD1);
  MAILBOXD1.mbx = (TI_MAILBOX_TypeDef *)(void *)AM67_MAILBOX0_BASE;
  MAILBOXD1.irq = AM67_MAILBOX0_IRQ;
  MAILBOXD1.user = AM67_MAILBOX0_IRQ_USER;
#endif
}

/**
 * @brief   Configures and activates the MAILBOX peripheral.
 *
 * @param[in] mbp       pointer to the @p MailboxDriver object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t mailbox_lld_start(MailboxDriver *mbp) {
  const MailboxConfig *config = (const MailboxConfig *)mbp->config;

  /* The configuration was validated by the setcfg hook.*/
  chDbgAssert(config != NULL, "no configuration");

#if AM67_MAILBOX_USE_MAILBOX0 == TRUE
  if (&MAILBOXD1 == mbp) {
    TI_MAILBOX_IRQ_TypeDef *irqp = &mbp->mbx->IRQ[config->user];

    /* Nothing of this user is left enabled by a previous owner. The status
       is not acknowledged: a message already waiting is reported by the
       first interrupt after the enable.*/
    irqp->ENABLE_CLR = 0xFFFFFFFFU;

    /* Handler and priority are installed before the vector is unmasked, the
       line is level sensitive and a standing source would otherwise be
       dispatched to nothing.*/
    vimSetHandler(mbp->irq, mailbox_irq_handler, (void *)mbp);
    vimSetPriority(mbp->irq, AM67_MAILBOX_MAILBOX0_IRQ_PRIORITY);
    vimEnableInterrupt(mbp->irq);
    irqp->ENABLE_SET = mailbox_newmsg_bits(config->rx_fifos);
  }
  else
#endif
  {
    chDbgAssert(false, "invalid MAILBOX instance");
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the MAILBOX peripheral.
 *
 * @param[in] mbp       pointer to the @p MailboxDriver object
 *
 * @notapi
 */
void mailbox_lld_stop(MailboxDriver *mbp) {
  const MailboxConfig *config = (const MailboxConfig *)mbp->config;

#if AM67_MAILBOX_USE_MAILBOX0 == TRUE
  if (&MAILBOXD1 == mbp) {
    mbp->mbx->IRQ[config->user].ENABLE_CLR = 0xFFFFFFFFU;
    vimDisableInterrupt(mbp->irq);
    vimSetHandler(mbp->irq, NULL, NULL);
  }
#else
  (void)config;
#endif
}

/**
 * @brief   Validates a configuration, applying it when live.
 * @details While @p HAL_DRV_STATE_STARTING the configuration is only
 *          validated, the start hook applies it. While
 *          @p HAL_DRV_STATE_READY the set of enabled receive FIFOs is
 *          changed, the interrupt user cannot change on the fly.
 *
 * @param[in,out] mbp   pointer to the @p MailboxDriver object
 * @param[in]     config new configuration
 * @return              The configuration to be used or @p NULL.
 *
 * @notapi
 */
const MailboxConfig *mailbox_lld_setcfg(MailboxDriver *mbp,
                                        const MailboxConfig *config) {
  const MailboxConfig *oldcfg;

  chDbgCheck(mbp != NULL);

  if (mailbox_validate_config(mbp, config) == NULL) {
    return NULL;
  }

  if (mbp->state == HAL_DRV_STATE_STARTING) {
    return config;
  }

  oldcfg = (const MailboxConfig *)mbp->config;
  if (config->user != oldcfg->user) {
    return NULL;
  }

  /* The handler derives the expected sources from mbp->config, it must see
     the new set before any enable is written, the class stores the same
     pointer again on return.*/
  mbp->config = config;
  mbp->mbx->IRQ[config->user].ENABLE_CLR =
    mailbox_newmsg_bits(oldcfg->rx_fifos & ~config->rx_fifos);
  mbp->mbx->IRQ[config->user].ENABLE_SET =
    mailbox_newmsg_bits(config->rx_fifos);

  return config;
}

/**
 * @brief   Selects one of the predefined configurations.
 * @note    There are no predefined configurations, the user, which depends
 *          on the board, must be provided.
 *
 * @param[in,out] mbp   pointer to the @p MailboxDriver object
 * @param[in]     cfgnum configuration selector
 * @return              Always @p NULL.
 *
 * @notapi
 */
const MailboxConfig *mailbox_lld_selcfg(MailboxDriver *mbp, unsigned cfgnum) {

  chDbgCheck(mbp != NULL);
  (void)cfgnum;

  return NULL;
}

/**
 * @brief   Posts a message to a FIFO.
 *
 * @param[in] mbp       pointer to the @p MailboxDriver object
 * @param[in] fifo      FIFO number
 * @param[in] msg       message
 * @return              The operation status.
 *
 * @notapi
 */
msg_t mailbox_lld_post(MailboxDriver *mbp, uint32_t fifo, uint32_t msg) {
  syssts_t sts;
  msg_t ret;

  chDbgCheck(fifo < TI_MAILBOX_NUM_FIFOS);

  /* The check and the write are one zone, a poster in the callback could
     take the last slot in between.*/
  sts = chSysGetStatusAndLockX();
  if ((mbp->mbx->FIFOSTATUS[fifo] & TI_MAILBOX_FIFOSTATUS_FULL) != 0U) {
    ret = HAL_RET_HW_BUSY;
  }
  else {
    mbp->mbx->MESSAGE[fifo] = msg;
    ret = HAL_RET_SUCCESS;
  }
  chSysRestoreStatusX(sts);

  return ret;
}

/**
 * @brief   Fetches a message from a FIFO.
 * @details Unmasks the FIFO interrupt once the FIFO is empty, if it is one
 *          of the configured receive FIFOs.
 *
 * @param[in]  mbp      pointer to the @p MailboxDriver object
 * @param[in]  fifo     FIFO number
 * @param[out] msgp     message buffer
 * @return              The operation status.
 *
 * @notapi
 */
msg_t mailbox_lld_fetch(MailboxDriver *mbp, uint32_t fifo, uint32_t *msgp) {
  const MailboxConfig *config = (const MailboxConfig *)mbp->config;
  syssts_t sts;

  chDbgCheck(fifo < TI_MAILBOX_NUM_FIFOS);

  /* The check, the read and the unmask are one zone, the callback could
     drain the FIFO in between.*/
  sts = chSysGetStatusAndLockX();
  if ((mbp->mbx->MSGSTATUS[fifo] & TI_MAILBOX_MSGSTATUS_MASK) == 0U) {
    chSysRestoreStatusX(sts);

    return HAL_RET_NO_RESOURCE;
  }

  *msgp = mbp->mbx->MESSAGE[fifo];

  /* Idempotent when the FIFO was not masked.*/
  if (((config->rx_fifos & (1U << fifo)) != 0U) &&
      ((mbp->mbx->MSGSTATUS[fifo] & TI_MAILBOX_MSGSTATUS_MASK) == 0U)) {
    mbp->mbx->IRQ[config->user].ENABLE_SET = TI_MAILBOX_IRQ_NEWMSG(fifo);
  }
  chSysRestoreStatusX(sts);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Returns the receive FIFOs holding messages.
 *
 * @param[in] mbp       pointer to the @p MailboxDriver object
 * @return              The mask of non-empty receive FIFOs.
 *
 * @notapi
 */
uint32_t mailbox_lld_get_pending(MailboxDriver *mbp) {
  const MailboxConfig *config = (const MailboxConfig *)mbp->config;

  return mailbox_nonempty(mbp, config->rx_fifos);
}

#endif /* HAL_USE_MAILBOX == TRUE */

/** @} */
