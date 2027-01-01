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
 * @file    UARTv1/hal_sio_lld.c
 * @brief   UM324xF Classic HAL DesignWare 16550 UART SIO low level code.
 *
 * @addtogroup SIO
 * @{
 */

#include "hal.h"

#if (HAL_USE_SIO == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/* Receive error events, also reported to the RX waiters.*/
#define RX_ERRORS                   SIO_EV_ALL_ERRORS

/* Receive data events, served through the one-shot RX interrupt.*/
#define RX_EVENTS                   (SIO_EV_RXNOTEMPY | SIO_EV_RXIDLE)

/* Deferred MSG_RESET wakeup bits for live sioStart() reconfiguration.*/
#define RESET_WAIT_RX               (1U << 0)
#define RESET_WAIT_RXIDLE           (1U << 1)
#define RESET_WAIT_TX               (1U << 2)
#define RESET_WAIT_TXEND            (1U << 3)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   UART1 SIO driver identifier.
 */
#if UM32_SIO_USE_UART1 || defined(__DOXYGEN__)
SIODriver SIOD1;
#endif

/**
 * @brief   UART2 SIO driver identifier.
 */
#if UM32_SIO_USE_UART2 || defined(__DOXYGEN__)
SIODriver SIOD2;
#endif

/**
 * @brief   UART3 SIO driver identifier.
 */
#if UM32_SIO_USE_UART3 || defined(__DOXYGEN__)
SIODriver SIOD3;
#endif

/**
 * @brief   UART4 SIO driver identifier.
 */
#if UM32_SIO_USE_UART4 || defined(__DOXYGEN__)
SIODriver SIOD4;
#endif

/**
 * @brief   UART5 SIO driver identifier.
 */
#if UM32_SIO_USE_UART5 || defined(__DOXYGEN__)
SIODriver SIOD5;
#endif

/**
 * @brief   UART6 SIO driver identifier.
 */
#if UM32_SIO_USE_UART6 || defined(__DOXYGEN__)
SIODriver SIOD6;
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
 * @brief   Returns the events awaited by synchronization threads.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The awaited events.
 */
static inline sioevents_t waited_events(SIODriver *siop) {

#if SIO_USE_SYNCHRONIZATION == TRUE
  sioevents_t waited = 0U;
  bool wait_rx = (siop->sync_rx != NULL) &&
                 ((siop->reset_mask & RESET_WAIT_RX) == 0U);
  bool wait_rxidle = (siop->sync_rxidle != NULL) &&
                     ((siop->reset_mask & RESET_WAIT_RXIDLE) == 0U);

  if ((siop->sync_txend != NULL) &&
      ((siop->reset_mask & RESET_WAIT_TXEND) == 0U)) {
    waited |= SIO_EV_TXDONE;
  }
  if (wait_rx || wait_rxidle) {
    waited |= RX_ERRORS;
  }
  if (wait_rxidle) {
    waited |= SIO_EV_RXIDLE;
  }
  return waited;
#else
  (void)siop;
  return 0U;
#endif
}

/**
 * @brief   Latches the line status events.
 * @details Keeps event decoding off the per-byte path. The original status
 *          is returned so that @p sample_status() can tail-call this
 *          function.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] lsr       sampled LSR register value
 * @param[in] notify    pend the UART interrupt for newly latched events
 *                      that are enabled or awaited; the waiters are
 *                      notified even if the event is cleared before the
 *                      interrupt is served
 * @return              The @p lsr value.
 */
CC_NO_INLINE
static uint32_t latch_status(SIODriver *siop, uint32_t lsr, bool notify) {
  sioevents_t flags = 0U;

  if ((lsr & UART_LSR_OE) != 0U) {
    /* A new frame can overrun a full FIFO without changing its level.
       Invalidate the sample even if this error is already latched. The
       idle query then reports activity immediately and the next FIFO
       observation restarts the timer outside this status poll.*/
    siop->rxcount = UINT8_MAX;
    flags |= SIO_EV_OVERRUN_ERR;
  }
  if ((lsr & UART_LSR_PE) != 0U) {
    flags |= SIO_EV_PARITY_ERR;
  }
  if ((lsr & UART_LSR_FE) != 0U) {
    flags |= SIO_EV_FRAMING_ERR;
  }
  if ((lsr & UART_LSR_BI) != 0U) {
    flags |= SIO_EV_RXBREAK;
  }
  if (((lsr & UART_LSR_TEMT) != 0U) && siop->tx_pending) {
    flags |= SIO_EV_TXDONE;
    siop->tx_pending = false;
  }

  /* The ISR itself is already about to deliver the sampled events.*/
  flags &= ~siop->latched;
  siop->latched |= flags;
  if (notify && (flags != 0U)) {
    sioevents_t waited = waited_events(siop);

    if ((flags & (siop->enabled | waited)) != 0U) {
      /* A get-and-clear in the same critical zone can consume the latch
         before the ISR runs. The present waiters are notified from this
         separate record; the application-visible latch stays clearable.*/
      siop->wakeups |= flags & waited;
      nvicSetPending(siop->irq);
    }
  }
  return lsr;
}

/**
 * @brief   Samples the line status register.
 * @details Reads the destructive LSR under the system lock. Polling for TX
 *          completion must preserve RX errors even if the hardware drops
 *          the IRQ.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] notify    pend the UART interrupt for newly latched events
 * @return              The sampled LSR register value.
 */
static uint32_t sample_status(SIODriver *siop, bool notify) {
  uint32_t lsr = siop->uart->LSR;

  if (((lsr & (UART_LSR_OE | UART_LSR_PE | UART_LSR_FE |
               UART_LSR_BI)) != 0U) ||
      (((lsr & UART_LSR_TEMT) != 0U) && siop->tx_pending)) {
    return latch_status(siop, lsr, notify);
  }
  return lsr;
}

/**
 * @brief   Returns whether THRE must start a transmission end check.
 * @details With synchronization enabled a thread can wait for completion
 *          even when @p SIO_EV_TXDONE notifications are masked. A late
 *          waiter starts a timer when sampling the shift register under
 *          the system lock. Callback-only writes with @p SIO_EV_TXDONE
 *          disabled need no extra IRQ.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              @p true if a completion timer check is required.
 */
static inline bool needs_tx_check(SIODriver *siop) {
  bool requested = (siop->enabled & SIO_EV_TXDONE) != 0U;

#if SIO_USE_SYNCHRONIZATION == TRUE
  requested = requested ||
              ((siop->sync_txend != NULL) &&
               ((siop->reset_mask & RESET_WAIT_TXEND) == 0U));
#endif
  return requested && siop->tx_pending && !chVTIsArmedI(&siop->txvt);
}

/**
 * @brief   Returns whether receive activity must run the idle check timer.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              @p true if idle detection is enabled or awaited.
 */
static inline bool needs_rx_idle(SIODriver *siop) {
  bool requested = (siop->enabled & SIO_EV_RXIDLE) != 0U;

#if SIO_USE_SYNCHRONIZATION == TRUE
  requested = requested ||
              ((siop->sync_rxidle != NULL) &&
               ((siop->reset_mask & RESET_WAIT_RXIDLE) == 0U));
#endif
  return requested;
}

/**
 * @brief   Updates the UART interrupt enables.
 * @details Data interrupts are one-shot. A read or write arms the
 *          corresponding source again. @p UART_IER_ETBEI (THRE) also starts
 *          the final shift-register check, for the @p SIO_EV_TXDONE event
 *          or its waiter.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 */
static void set_irqs(SIODriver *siop) {
  sioevents_t active = siop->enabled | waited_events(siop);
  sioevents_t armed = siop->enabled & ~siop->delivered;
  uint32_t ier = 0U;

  if ((active & RX_ERRORS) != 0U) {
    ier |= UART_IER_ELSI;
  }
  if (((active & RX_EVENTS) != 0U) && !siop->rx_seen) {
    ier |= UART_IER_ERBFI;
  }
  if (((armed & SIO_EV_TXNOTFULL) != 0U) || needs_tx_check(siop)) {
    ier |= UART_IER_ETBEI;
  }
  siop->uart->IER = ier;
}

/**
 * @brief   Ends the receiver idle state, a receive burst is in progress.
 * @details An idle event not yet delivered is kept; it marks the end of
 *          the previous burst.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 */
static void rx_end_idle(SIODriver *siop) {

  siop->rx_burst = true;
  siop->rx_idle = false;
  if ((siop->delivered & SIO_EV_RXIDLE) != 0U) {
    siop->latched &= ~SIO_EV_RXIDLE;
    siop->delivered &= ~SIO_EV_RXIDLE;
  }
  siop->wakeups &= ~SIO_EV_RXIDLE;
}

/**
 * @brief   Transmission end check timer callback.
 * @note    Both timer paths defer notification to the peripheral's own ISR.
 *
 * @param[in] vtp       pointer to the @p virtual_timer_t object
 * @param[in] arg       pointer to the @p SIODriver object
 */
static void tx_check(virtual_timer_t *vtp, void *arg) {
  SIODriver *siop = arg;

  (void)vtp;
  nvicSetPending(siop->irq);
}

/**
 * @brief   Receive idle check timer callback.
 * @details The timer is restarted while the RX FIFO level (@p RFL) changes;
 *          the receiver enters the idle state and the idle event is latched
 *          after a quiet interval. While unread frames keep
 *          @p UART_IER_ERBFI masked the timer keeps watching @p RFL, so
 *          that a new burst ends the idle state.
 *
 * @param[in] vtp       pointer to the @p virtual_timer_t object
 * @param[in] arg       pointer to the @p SIODriver object
 */
static void rx_check(virtual_timer_t *vtp, void *arg) {
  SIODriver *siop = arg;
  uint8_t count;

  chSysLockFromISR();
  if (siop->state == SIO_READY) {
    count = (uint8_t)siop->uart->RFL;
    if (count != siop->rxcount) {
      siop->rxcount = count;
      rx_end_idle(siop);
      chVTSetI(vtp, siop->idle_delay, rx_check, arg);
    }
    else {
      siop->rx_burst = false;
      if (!siop->rx_idle) {
        siop->rx_idle = true;
        siop->latched |= SIO_EV_RXIDLE;
        /* The waiter is notified even if the event is cleared before the
           UART interrupt is served.*/
        siop->wakeups |= waited_events(siop) & SIO_EV_RXIDLE;
        if (((siop->enabled | siop->wakeups) & SIO_EV_RXIDLE) != 0U) {
          nvicSetPending(siop->irq);
        }
      }
      if (count != 0U) {
        chVTSetI(vtp, siop->idle_delay, rx_check, arg);
      }
    }
  }
  chSysUnlockFromISR();
}

/**
 * @brief   Records receiver activity.
 * @details Ends the idle state and restarts the idle detection timer.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 */
static void rx_activity(SIODriver *siop) {

  rx_end_idle(siop);
  siop->rxcount = (uint8_t)siop->uart->RFL;
  if (needs_rx_idle(siop)) {
    chVTSetI(&siop->rxvt, siop->idle_delay, rx_check, siop);
  }
}

/**
 * @brief   Tracks receiver activity after a FIFO observation.
 * @details FIFO growth or an observed overrun restarts idle detection.
 *          Otherwise the idle timer is started if none is running and a
 *          receive burst is in progress or unread frames keep
 *          @p UART_IER_ERBFI masked; an existing deadline is kept.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] grew      @p true if the FIFO grew or its sample was invalidated
 */
static void rx_track(SIODriver *siop, bool grew) {

  if (grew) {
    rx_activity(siop);
  }
  else if (needs_rx_idle(siop) &&
           (siop->rx_burst || !sio_lld_is_rx_empty(siop)) &&
           !chVTIsArmedI(&siop->rxvt)) {
    chVTSetI(&siop->rxvt, siop->idle_delay, rx_check, siop);
  }
}

/**
 * @brief   Initializes a driver instance.
 *
 * @param[out] siop     pointer to the @p SIODriver object
 * @param[in] uart      pointer to the UART registers block
 * @param[in] ckenr     pointer to the RCM clock-enable register
 * @param[in] rstr      pointer to the RCM peripheral-reset register
 * @param[in] ckmask    clock/reset bit mask
 * @param[in] clock     APB kernel clock frequency in Hz
 * @param[in] irq       NVIC interrupt number
 * @param[in] prio      NVIC interrupt priority
 */
static void init_uart(SIODriver *siop,
                      UART_TypeDef *uart,
                      volatile uint32_t *ckenr,
                      volatile uint32_t *rstr,
                      uint32_t ckmask,
                      uint32_t clock,
                      uint32_t irq,
                      uint32_t prio) {

  sioObjectInit(siop);
  siop->uart   = uart;
  siop->ckenr  = ckenr;
  siop->rstr   = rstr;
  siop->ckmask = ckmask;
  siop->clock  = clock;
  siop->irq    = irq;
  siop->prio   = prio;
  chVTObjectInit(&siop->rxvt);
  chVTObjectInit(&siop->txvt);
}

#if SIO_USE_SYNCHRONIZATION == TRUE
/**
 * @brief   Captures the bitmask of currently active synchronization waiters.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              Bitmask of active waiters to reset.
 */
static uint8_t pending_waiters(const SIODriver *siop) {
  uint8_t mask = 0U;

  if (siop->sync_rx != NULL) {
    mask |= RESET_WAIT_RX;
  }
  if (siop->sync_rxidle != NULL) {
    mask |= RESET_WAIT_RXIDLE;
  }
  if (siop->sync_tx != NULL) {
    mask |= RESET_WAIT_TX;
  }
  if (siop->sync_txend != NULL) {
    mask |= RESET_WAIT_TXEND;
  }
  return mask;
}

/**
 * @brief   Resumes captured synchronization waiters with @p MSG_RESET.
 * @note    Must be called with the system locked from ISR context.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] mask      bitmask of waiters to resume
 */
static void resume_reset_waiters_i(SIODriver *siop, uint8_t mask) {

  if ((mask & RESET_WAIT_RX) != 0U) {
    osalThreadResumeI(&siop->sync_rx, MSG_RESET);
  }
  if ((mask & RESET_WAIT_RXIDLE) != 0U) {
    osalThreadResumeI(&siop->sync_rxidle, MSG_RESET);
  }
  if ((mask & RESET_WAIT_TX) != 0U) {
    osalThreadResumeI(&siop->sync_tx, MSG_RESET);
  }
  if ((mask & RESET_WAIT_TXEND) != 0U) {
    osalThreadResumeI(&siop->sync_txend, MSG_RESET);
  }
}
#endif

/**
 * @brief   Resets the UART peripheral and driver event state.
 * @note    Must be called with the system locked.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 */
static void reset_uart(SIODriver *siop) {

  *siop->ckenr |= siop->ckmask;
  *siop->rstr  |= siop->ckmask;
  *siop->rstr  &= ~siop->ckmask;
  siop->uart->IER = 0U;
  siop->uart->MCR = 0U;
  chVTResetI(&siop->rxvt);
  chVTResetI(&siop->txvt);
  nvicClearPending(siop->irq);
  siop->latched    = 0U;
  siop->delivered  = 0U;
  siop->wakeups    = 0U;
  siop->rxcount    = 0U;
  siop->reset_mask = 0U;
  siop->rx_seen    = false;
  siop->rx_burst   = false;
  siop->rx_idle    = false;
  siop->tx_pending = false;
}

/**
 * @brief   Deactivates the UART on rejected live @p sioStart() reconfiguration.
 * @details Defers @p MSG_RESET waiter delivery to the pended UART IRQ so
 *          that preemption occurs only after @p sioStart() updates
 *          @p siop->state and releases the system lock.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 */
static void fail_reconfig(SIODriver *siop) {
#if SIO_USE_SYNCHRONIZATION == TRUE
  uint8_t reset_mask = pending_waiters(siop);

  if (reset_mask != 0U) {
    reset_uart(siop);
    *siop->ckenr &= ~siop->ckmask;
    siop->reset_mask = reset_mask;
    nvicEnableVector(siop->irq, siop->prio);
    nvicSetPending(siop->irq);
    return;
  }
#endif
  sio_lld_stop(siop);
}

/**
 * @brief   Returns all the pending events.
 * @note    Must be called with the system locked.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The pending event flags.
 */
static sioevents_t get_events(SIODriver *siop) {
  sioevents_t events;

  (void)sample_status(siop, true);
  events = siop->latched;
  if (!sio_lld_is_rx_empty(siop)) {
    events |= SIO_EV_RXNOTEMPY;
  }
  if (!sio_lld_is_tx_full(siop)) {
    events |= SIO_EV_TXNOTFULL;
  }
  return events;
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if UM32_SIO_USE_UART1 || defined(__DOXYGEN__)
/**
 * @brief   UART1 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_UART1_HANDLER) {

  OSAL_IRQ_PROLOGUE();
  sio_lld_serve_interrupt(&SIOD1);
  OSAL_IRQ_EPILOGUE();
}
#endif

#if UM32_SIO_USE_UART2 || defined(__DOXYGEN__)
/**
 * @brief   UART2 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_UART2_HANDLER) {

  OSAL_IRQ_PROLOGUE();
  sio_lld_serve_interrupt(&SIOD2);
  OSAL_IRQ_EPILOGUE();
}
#endif

#if UM32_SIO_USE_UART3 || defined(__DOXYGEN__)
/**
 * @brief   UART3 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_UART3_HANDLER) {

  OSAL_IRQ_PROLOGUE();
  sio_lld_serve_interrupt(&SIOD3);
  OSAL_IRQ_EPILOGUE();
}
#endif

#if UM32_SIO_USE_UART4 || defined(__DOXYGEN__)
/**
 * @brief   UART4 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_UART4_HANDLER) {

  OSAL_IRQ_PROLOGUE();
  sio_lld_serve_interrupt(&SIOD4);
  OSAL_IRQ_EPILOGUE();
}
#endif

#if UM32_SIO_USE_UART5 || defined(__DOXYGEN__)
/**
 * @brief   UART5 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_UART5_HANDLER) {

  OSAL_IRQ_PROLOGUE();
  sio_lld_serve_interrupt(&SIOD5);
  OSAL_IRQ_EPILOGUE();
}
#endif

#if UM32_SIO_USE_UART6 || defined(__DOXYGEN__)
/**
 * @brief   UART6 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_UART6_HANDLER) {

  OSAL_IRQ_PROLOGUE();
  sio_lld_serve_interrupt(&SIOD6);
  OSAL_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level SIO driver initialization.
 *
 * @notapi
 */
void sio_lld_init(void) {

#if UM32_SIO_USE_UART1
  init_uart(&SIOD1, UART1, &RCM->APB2CKENR, &RCM->APB2RSTR,
            RCM_APB2CKENR_UART1EN, UM32_PCLK2,
            UM32_UART1_NUMBER, UM32_SIO_UART1_IRQ_PRIORITY);
#endif
#if UM32_SIO_USE_UART2
  init_uart(&SIOD2, UART2, &RCM->APB0CKENR, &RCM->APB0RSTR,
            RCM_APB0CKENR_UART2EN, UM32_PCLK0,
            UM32_UART2_NUMBER, UM32_SIO_UART2_IRQ_PRIORITY);
#endif
#if UM32_SIO_USE_UART3
  init_uart(&SIOD3, UART3, &RCM->APB1CKENR, &RCM->APB1RSTR,
            RCM_APB1CKENR_UART3EN, UM32_PCLK1,
            UM32_UART3_NUMBER, UM32_SIO_UART3_IRQ_PRIORITY);
#endif
#if UM32_SIO_USE_UART4
  init_uart(&SIOD4, UART4, &RCM->APB1CKENR, &RCM->APB1RSTR,
            RCM_APB1CKENR_UART4EN, UM32_PCLK1,
            UM32_UART4_NUMBER, UM32_SIO_UART4_IRQ_PRIORITY);
#endif
#if UM32_SIO_USE_UART5
  init_uart(&SIOD5, UART5, &RCM->APB1CKENR, &RCM->APB1RSTR,
            RCM_APB1CKENR_UART5EN, UM32_PCLK1,
            UM32_UART5_NUMBER, UM32_SIO_UART5_IRQ_PRIORITY);
#endif
#if UM32_SIO_USE_UART6
  init_uart(&SIOD6, UART6, &RCM->APB1CKENR, &RCM->APB1RSTR,
            RCM_APB1CKENR_UART6EN, UM32_PCLK1,
            UM32_UART6_NUMBER, UM32_SIO_UART6_IRQ_PRIORITY);
#endif
}

/**
 * @brief   Configures and activates the SIO peripheral.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the peripheral has been started.
 * @retval HAL_RET_CONFIG_ERROR if the configuration cannot be applied.
 *
 * @notapi
 */
msg_t sio_lld_start(SIODriver *siop) {
  const SIOConfig *config;
  uint32_t intdiv, frac, ticks, extra;
  bool was_ready = siop->state == SIO_READY;
#if SIO_USE_SYNCHRONIZATION == TRUE
  uint8_t reset_mask;
#endif

  if (siop->config == NULL) {
    siop->config = &default_config;
  }
  config = siop->config;

  if (!um32_uart_calc_divisor(siop->clock, config->baud,
                              config->lcr, config->mcr,
                              &intdiv, &frac)) {
    if (was_ready) {
      fail_reconfig(siop);
    }
    return HAL_RET_CONFIG_ERROR;
  }

  /* Four maximum-length frames (48 bit times) plus one tick for rounding,
     rounded up. Split the division so that the products cannot overflow,
     then reject delays that do not fit a system interval.*/
  ticks = OSAL_ST_FREQUENCY / config->baud;
  extra = (((48U * (OSAL_ST_FREQUENCY % config->baud)) +
            config->baud - 1U) / config->baud) + 1U;
  if (ticks > (((uint32_t)TIME_MAX_INTERVAL - extra) / 48U)) {
    if (was_ready) {
      fail_reconfig(siop);
    }
    return HAL_RET_CONFIG_ERROR;
  }
  ticks = (48U * ticks) + extra;

#if SIO_USE_SYNCHRONIZATION == TRUE
  reset_mask = was_ready ? pending_waiters(siop) : 0U;
#endif
  reset_uart(siop);
  um32_uart_setup_hw(siop->uart, intdiv, frac, config->lcr, config->mcr);
  siop->idle_delay = (sysinterval_t)ticks;
  set_irqs(siop);
  nvicEnableVector(siop->irq, siop->prio);
#if SIO_USE_SYNCHRONIZATION == TRUE
  if (reset_mask != 0U) {
    /* Defer waiter wakeups to the pended UART IRQ so preemption happens
       after sioStart() updates state/enable flags and unlocks.*/
    siop->reset_mask = reset_mask;
    nvicSetPending(siop->irq);
  }
#endif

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

  nvicDisableVector(siop->irq);
  reset_uart(siop);
  *siop->ckenr &= ~siop->ckmask;
}

/**
 * @brief   Enable flags change notification.
 * @details The interrupt sources are updated and the UART interrupt is
 *          pended if a newly enabled event is already pending.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 *
 * @notapi
 */
void sio_lld_update_enable_flags(SIODriver *siop) {
  syssts_t sts;

  if (siop->state != SIO_READY) {
    return;
  }

  sts = osalSysGetStatusAndLockX();
  siop->delivered &= siop->enabled;
  if (!needs_rx_idle(siop)) {
    chVTResetI(&siop->rxvt);
  }
  else {
    rx_track(siop, (uint8_t)siop->uart->RFL != siop->rxcount);
  }
#if SIO_USE_SYNCHRONIZATION == FALSE
  if ((siop->enabled & SIO_EV_TXDONE) == 0U) {
    chVTResetI(&siop->txvt);
  }
#endif
  set_irqs(siop);
  if (((siop->enabled & siop->latched & ~siop->delivered) != 0U) ||
      (siop->rx_seen && ((siop->enabled & ~siop->delivered &
                          SIO_EV_RXNOTEMPY) != 0U))) {
    nvicSetPending(siop->irq);
  }
  osalSysRestoreStatusX(sts);
}

/**
 * @brief   Determines if RX has pending error events to be read and cleared.
 * @note    Only error and protocol errors are handled, data events are not
 *          considered.
 * @note    Can be called from any context.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The RX error events.
 * @retval false        if RX has no pending events
 * @retval true         if RX has pending events
 *
 * @notapi
 */
bool sio_lld_has_rx_errors(SIODriver *siop) {
  syssts_t sts = osalSysGetStatusAndLockX();
  bool errors;

  (void)sample_status(siop, true);
  errors = (siop->latched & RX_ERRORS) != 0U;
  osalSysRestoreStatusX(sts);
  return errors;
}

/**
 * @brief   Determines the activity state of the receiver.
 * @details A growing FIFO (@p RFL) or an observed overrun ends the idle
 *          state. Clearing @p SIO_EV_RXIDLE does not change this state.
 *          A loop on @p sioSynchronizeRXIdle() must first wait for new
 *          data using @p sioSynchronizeRX(), else it spins on a quiet
 *          line. The lock-free query checks the sample and state on both
 *          sides of the @p RFL read; an intervening update ends the idle
 *          state for at least the idle delay.
 * @note    Can be called from any context.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The RX activity state.
 * @retval false        if RX is in active state.
 * @retval true         if RX is in idle state.
 *
 * @notapi
 */
bool sio_lld_is_rx_idle(SIODriver *siop) {
  volatile uint8_t *countp = &siop->rxcount;
  volatile bool *idlep = &siop->rx_idle;
  uint8_t count = *countp;
  bool idle = *idlep;
  uint8_t level = (uint8_t)siop->uart->RFL;

  if (idle && (level == count) && *idlep && (*countp == count)) {
    return true;
  }
#if SIO_USE_SYNCHRONIZATION == TRUE
  if ((siop->enabled & SIO_EV_RXIDLE) == 0U) {
    syssts_t sts = osalSysGetStatusAndLockX();

    /* The caller may install sync_rxidle before releasing its outer lock.
       Arm idle tracking for an active or buffered burst and unmask RX
       status/data interrupts so a future burst can start the idle timer.*/
    level = (uint8_t)siop->uart->RFL;
    if (siop->rx_idle && (level == siop->rxcount)) {
      osalSysRestoreStatusX(sts);
      return true;
    }
    if (level != siop->rxcount) {
      rx_end_idle(siop);
      siop->rxcount = level;
      chVTSetI(&siop->rxvt, siop->idle_delay, rx_check, siop);
    }
    else if ((siop->rx_burst || !sio_lld_is_rx_empty(siop)) &&
             !chVTIsArmedI(&siop->rxvt)) {
      chVTSetI(&siop->rxvt, siop->idle_delay, rx_check, siop);
    }
    if (!siop->rx_seen) {
      siop->uart->IER |= UART_IER_ERBFI | UART_IER_ELSI;
    }
    else {
      siop->uart->IER |= UART_IER_ELSI;
    }
    osalSysRestoreStatusX(sts);
  }
#endif
  return false;
}

/**
 * @brief   Determines the transmission state.
 * @note    Can be called from any context.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The TX state.
 * @retval false        if transmission is idle
 * @retval true         if transmission is ongoing
 *
 * @notapi
 */
bool sio_lld_is_tx_ongoing(SIODriver *siop) {
  syssts_t sts = osalSysGetStatusAndLockX();
  bool ongoing;

  ongoing = (sample_status(siop, true) & UART_LSR_TEMT) == 0U;
#if SIO_USE_SYNCHRONIZATION == TRUE
  /* The caller installs sync_txend before releasing its outer lock.
     A masked THRE may already have come and gone. Check TEMT next tick.*/
  if (ongoing && siop->tx_pending &&
      ((siop->enabled & SIO_EV_TXDONE) == 0U) &&
      !chVTIsArmedI(&siop->txvt)) {
    chVTSetI(&siop->txvt, 1U, tx_check, siop);
  }
#endif
  osalSysRestoreStatusX(sts);
  return ongoing;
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
  syssts_t sts = osalSysGetStatusAndLockX();
  sioevents_t events = get_events(siop);

  osalSysRestoreStatusX(sts);
  return events;
}

/**
 * @brief   Gets and clears SIO event flags.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The pending event flags.
 *
 * @notapi
 */
sioevents_t sio_lld_get_and_clear_events(SIODriver *siop) {
  syssts_t sts = osalSysGetStatusAndLockX();
  sioevents_t pending = get_events(siop);

  /* Data readiness is a level and cannot be acknowledged here. Waiter
     notifications are kept apart and not consumed.*/
  siop->latched &= ~pending;
  siop->delivered &= ~(pending & ~SIO_EV_ALL_DATA);
  osalSysRestoreStatusX(sts);
  return pending;
}

/**
 * @brief   Gets and clears SIO error event flags.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The pending error event flags.
 *
 * @notapi
 */
sioevents_t sio_lld_get_and_clear_errors(SIODriver *siop) {
  syssts_t sts = osalSysGetStatusAndLockX();
  sioevents_t pending = get_events(siop) & RX_ERRORS;

  siop->latched &= ~pending;
  siop->delivered &= ~pending;
  osalSysRestoreStatusX(sts);
  return pending;
}

/**
 * @brief   Reads data from the RX FIFO.
 * @details The function is not blocking, it reads frames until the RX
 *          FIFO is empty without waiting.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[out] buffer   pointer to the buffer for read frames
 * @param[in] n         maximum number of frames to be read
 * @return              The number of frames copied into the buffer.
 * @retval 0            if the RX FIFO is empty.
 *
 * @notapi
 */
size_t sio_lld_read(SIODriver *siop, uint8_t *buffer, size_t n) {
  syssts_t sts = osalSysGetStatusAndLockX();
  uint8_t count = (uint8_t)siop->uart->RFL;
  size_t rd = 0U;

  while ((rd < n) && !sio_lld_is_rx_empty(siop)) {
    /* Capture the status of this frame before advancing the FIFO.*/
    (void)sample_status(siop, true);
    buffer[rd++] = (uint8_t)siop->uart->RBR;
  }
  if (rd != 0U) {
    uint8_t left = (uint8_t)siop->uart->RFL;
    bool grew;

    siop->rx_seen = false;
    siop->delivered &= ~SIO_EV_RXNOTEMPY;
    /* Detect growth before or during the read, including an overrun
       that invalidated the sample. Draining idle data keeps it idle.*/
    grew = (count != siop->rxcount) || ((rd + (size_t)left) != (size_t)count);
    siop->rxcount = left;
    rx_track(siop, grew);
    set_irqs(siop);
  }
  osalSysRestoreStatusX(sts);
  return rd;
}

/**
 * @brief   Writes data into the TX FIFO.
 * @details The function is not blocking, it writes frames until there
 *          is space available without waiting.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] buffer    pointer to the buffer of frames to be written
 * @param[in] n         maximum number of frames to be written
 * @return              The number of frames copied from the buffer.
 * @retval 0            if the TX FIFO is full.
 *
 * @notapi
 */
size_t sio_lld_write(SIODriver *siop, const uint8_t *buffer, size_t n) {
  syssts_t sts = osalSysGetStatusAndLockX();
  size_t wr = 0U;

  while ((wr < n) && !sio_lld_is_tx_full(siop)) {
    siop->uart->THR = (uint32_t)buffer[wr++];
  }
  if (wr != 0U) {
    chVTResetI(&siop->txvt);
    siop->tx_pending = true;
    siop->latched &= ~SIO_EV_TXDONE;
    siop->wakeups &= ~SIO_EV_TXDONE;
    siop->delivered &= ~(SIO_EV_TXNOTFULL | SIO_EV_TXDONE);
    set_irqs(siop);
  }
  osalSysRestoreStatusX(sts);
  return wr;
}

/**
 * @brief   Returns one frame from the RX FIFO.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The frame from RX FIFO.
 * @retval MSG_TIMEOUT  if the RX FIFO is empty.
 *
 * @notapi
 */
msg_t sio_lld_get(SIODriver *siop) {
  uint8_t data;

  if (sio_lld_read(siop, &data, 1U) == 0U) {
    return MSG_TIMEOUT;
  }
  return (msg_t)data;
}

/**
 * @brief   Pushes one frame into the TX FIFO.
 * @note    If the FIFO is full then the frame is discarded.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] data      frame to be written
 *
 * @notapi
 */
void sio_lld_put(SIODriver *siop, uint_fast16_t data) {
  uint8_t byte = (uint8_t)data;

  (void)sio_lld_write(siop, &byte, 1U);
}

/**
 * @brief   Control operation on a serial port.
 * @note    No control operations are implemented.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @param[in] operation control operation code
 * @param[in,out] arg   operation argument
 * @return              The control operation status.
 * @retval HAL_RET_UNKNOWN_CTL if the operation is not supported.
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
 * @brief   Serves a UART interrupt.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 *
 * @notapi
 */
void sio_lld_serve_interrupt(SIODriver *siop) {
  sioevents_t events, wakeups;
  uint32_t iir, lsr;
  bool rx_errors;
#if SIO_USE_SYNCHRONIZATION == TRUE
  uint8_t reset_mask;
#endif

  osalSysLockFromISR();

  /* While the driver is not ready the interrupt sources are masked and the
     events discarded; deferred MSG_RESET wakeups from a rejected live
     sioStart() reconfiguration are delivered here once sioStart() unlocks.*/
  if (siop->state != SIO_READY) {
#if SIO_USE_SYNCHRONIZATION == TRUE
    reset_mask = siop->reset_mask;
    siop->reset_mask = 0U;
#endif
    if ((*siop->ckenr & siop->ckmask) != 0U) {
      siop->uart->IER = 0U;
      (void)siop->uart->USR;
    }
    nvicDisableVector(siop->irq);
    chVTResetI(&siop->rxvt);
    chVTResetI(&siop->txvt);
    siop->wakeups = 0U;
#if SIO_USE_SYNCHRONIZATION == TRUE
    if (reset_mask != 0U) {
      resume_reset_waiters_i(siop, reset_mask);
    }
#endif
    osalSysUnlockFromISR();
    return;
  }

#if SIO_USE_SYNCHRONIZATION == TRUE
  reset_mask = siop->reset_mask;
  siop->reset_mask = 0U;
  if (reset_mask != 0U) {
    resume_reset_waiters_i(siop, reset_mask);
  }
#endif

  /* Reading IIR acknowledges THRE (and reading USR clears DesignWare
     busy-detect IID 0x07). Sample all sources, including any event saved
     by a concurrent X-class status query, before rearming interrupts.*/
  iir = siop->uart->IIR;
  if ((iir & UART_IIR_IID) == UM32_UART_IIR_IID_BUSY) {
    (void)siop->uart->USR;
  }

  lsr = sample_status(siop, false);
  wakeups = siop->wakeups;
  siop->wakeups = 0U;
  events = siop->latched;
  if (((lsr & UART_LSR_DR) != 0U) || !sio_lld_is_rx_empty(siop)) {
    bool grew = (uint8_t)siop->uart->RFL != siop->rxcount;

    /* Frames left by a partial read are not new activity.*/
    rx_track(siop, grew);
    if (grew) {
      wakeups &= ~SIO_EV_RXIDLE;
    }
    siop->rx_seen = true;
    events = siop->latched | SIO_EV_RXNOTEMPY;
  }
  else if ((iir & UART_IIR_IID) == UM32_UART_IIR_IID_TIMEOUT) {
    /* DesignWare character-timeout (IID 0x0C) with an empty RX FIFO is only
       cleared by reading RBR.*/
    (void)siop->uart->RBR;
  }
  /* Waiters are notified of their latched events even if callbacks for
     them are masked.*/
  wakeups |= siop->latched & waited_events(siop);
  if ((lsr & UART_LSR_THRE) != 0U) {
    events |= SIO_EV_TXNOTFULL;
    if (needs_tx_check(siop)) {
      chVTSetI(&siop->txvt, 1U, tx_check, siop);
    }
  }
  /* RX waiters must see errors even when callbacks for them are masked
     or the events have already been cleared by polling.*/
  rx_errors = ((events | wakeups) & RX_ERRORS) != 0U;
  events &= siop->enabled & ~siop->delivered;
  /* Without a callback, RX data stays undelivered: UART_IER_ERBFI stays
     masked until a read, and a later enable update replays it.*/
  siop->delivered |= siop->cb != NULL ? events
                                      : events & ~SIO_EV_RXNOTEMPY;
  wakeups |= events;
  set_irqs(siop);
  osalSysUnlockFromISR();

  (void)rx_errors;
#if SIO_USE_SYNCHRONIZATION == TRUE
  if (rx_errors) {
    __sio_wakeup_errors(siop);
  }
  else {
    if ((events & SIO_EV_RXNOTEMPY) != 0U) {
      __sio_wakeup_rx(siop);
    }
    if ((wakeups & SIO_EV_RXIDLE) != 0U) {
      __sio_wakeup_rxidle(siop);
    }
  }
  if ((events & SIO_EV_TXNOTFULL) != 0U) {
    __sio_wakeup_tx(siop);
  }
  if ((wakeups & SIO_EV_TXDONE) != 0U) {
    __sio_wakeup_txend(siop);
  }
  if (rx_errors || ((wakeups & SIO_EV_RXIDLE) != 0U)) {
    osalSysLockFromISR();
    set_irqs(siop);
    osalSysUnlockFromISR();
  }
#endif
  if (events != 0U) {
    __sio_callback(siop);
  }
}

#endif /* HAL_USE_SIO == TRUE */

/** @} */
