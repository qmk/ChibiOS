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
 * @file        hal_sio.c
 * @brief       Generated SIO Driver source.
 * @note        This is a generated file, do not edit directly.
 *
 * @addtogroup  HAL_SIO
 * @{
 */

#include "hal.h"

#if (HAL_USE_SIO == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Module local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Module local macros.                                                      */
/*===========================================================================*/

/*===========================================================================*/
/* Module exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Module local types.                                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Module local variables.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Module local functions.                                                   */
/*===========================================================================*/

#if (SIO_USE_SYNCHRONIZATION == TRUE) || defined (__DOXYGEN__)
static msg_t sio_suspend_s(hal_sio_driver_c *siop, thread_reference_t *trp,
                           sysinterval_t *timeoutp) {
  uint32_t session = siop->session;
  sysinterval_t timeout = *timeoutp;
  systime_t started;
  msg_t msg;

  if (timeout == TIME_IMMEDIATE) {
    return MSG_TIMEOUT;
  }
  started = timeout != TIME_INFINITE ? chVTGetSystemTimeX() : (systime_t)0;
  msg = chThdSuspendTimeoutS(trp, timeout);
  /* A wakeup clears the reference before the thread runs. A stop in
     between can no longer wake it with MSG_RESET, and a subsequent
     start can even make the driver look ready again.*/
  if ((msg != MSG_TIMEOUT) && ((siop->state != HAL_DRV_STATE_READY) ||
                              (siop->session != session))) {
    return MSG_RESET;
  }

  /* A successful wakeup can race a FIFO read or write. Recheck the
     condition even at the deadline, but never start a fresh timeout.
     The elapsed time is modulo the system time range. If intervals are
     wider and the wakeup came after more than that range, the remaining
     timeout is too long by the lost multiple of it.*/
  if ((msg == MSG_OK) && (timeout != TIME_INFINITE)) {
    sysinterval_t elapsed = chVTTimeElapsedSinceX(started);

    *timeoutp = elapsed >= timeout ? TIME_IMMEDIATE : timeout - elapsed;
  }
  return msg;
}
#endif /* SIO_USE_SYNCHRONIZATION == TRUE */

#if (SIO_USE_STREAMS_INTERFACE == TRUE) || defined (__DOXYGEN__)
static size_t sio_sync_write(hal_sio_driver_c *siop, const uint8_t *bp,
                             size_t n, sysinterval_t timeout) {
  msg_t msg;

  msg = sioSynchronizeTX(siop, timeout);
  if (msg != MSG_OK) {
    return 0U;
  }

  return sioAsyncWriteX(siop, bp, n);
}

static size_t sio_sync_read(hal_sio_driver_c *siop, uint8_t *bp, size_t n,
                            sysinterval_t timeout) {
  msg_t msg;

  msg = sioSynchronizeRX(siop, timeout);
  if (msg == SIO_MSG_ERRORS) {
    (void)sioGetAndClearErrors(siop);
  }
  else if (msg != MSG_OK) {
    return 0U;
  }

  return sioAsyncReadX(siop, bp, n);
}
#endif /* SIO_USE_STREAMS_INTERFACE == TRUE */

#if (SIO_USE_BUFFERING == TRUE) || defined (__DOXYGEN__)
static void __bsio_update_tx_irq(hal_buffered_sio_c *bsiop, bool txdone) {
  sioevents_t current;
  sioevents_t mask;

  current = sioGetEnableFlagsX(bsiop->siop);
  mask = current & ~(SIO_EV_TX_NOTFULL | SIO_EV_TX_END);
  if (!oqIsEmptyI(&bsiop->oqueue)) {
    mask |= SIO_EV_TX_NOTFULL;
  }
  if (txdone) {
    mask |= SIO_EV_TX_END;
  }
  if (mask != current) {
    sioWriteEnableFlagsX(bsiop->siop, mask);
  }
}

static void __bsio_push_data(hal_buffered_sio_c *bsiop) {
  bool txdone;

  txdone = sioIsTXOngoingX(bsiop->siop);
  while (!sioIsTXFullX(bsiop->siop)) {
    msg_t msg;

    msg = oqGetI(&bsiop->oqueue);
    if (msg < MSG_OK) {
      bsAddFlagsI(bsiop, CHN_FL_TX_NOTFULL);
      __bsio_update_tx_irq(bsiop, txdone);
      return;
    }
    sioPutX(bsiop->siop, (uint_fast16_t)msg);
    txdone = true;
  }

  __bsio_update_tx_irq(bsiop, txdone);
}

static void __bsio_pop_data(hal_buffered_sio_c *bsiop) {
  /* The idle event stays on, an application can wait for it before it reads,
     unless it comes with the data interrupt.*/
  const sioevents_t rxmask = SIO_EV_ALL_ERRORS | SIO_EV_RX_NOTEMPTY |
#if defined(SIO_LLD_RX_IDLE_SHARED)
                             SIO_EV_RX_IDLE |
#endif
                             SIO_EV_RX_BREAK;
  threads_queue_t *tqp = &bsiop->iqueue.q_waiting;
  plain_queue_t *qp = &bsiop->iqueue.q_queue;
  hal_sio_driver_c *siop = bsiop->siop;
  sioevents_t enabled;
  size_t n, size;

  /* RX FIFO needs to be fully emptied or SIO will not generate more RX FIFO
     events.*/
  while (!sioIsRXEmptyX(siop)) {

    if (qIsFullI(qp)) {
      /* The data that does not fit is left in the receiver and its events are
         switched off. Otherwise the interrupt would last, or be repeated, for
         as long as data arrives and a reader could not run to make room.
         Reading from the queue calls __bsio_inotify(), which goes on here.*/
      if (bsiop->rxoff == SIO_EV_NONE) {
        bsAddFlagsI(bsiop, CHN_FL_BUFFER_FULL_ERR);
      }
      enabled = sioGetEnableFlagsX(siop);
      if ((enabled & rxmask) != SIO_EV_NONE) {
        bsiop->rxoff |= enabled & rxmask;
        sioWriteEnableFlagsX(siop, enabled & ~rxmask);
      }
      return;
    }

    /* The data goes straight in the queue, up to the end of its buffer.*/
    size = (size_t)(qp->q_top - qp->q_wrptr);
    if (size > qGetEmptyI(qp)) {
      size = qGetEmptyI(qp);
    }
    n = sioAsyncReadX(siop, qp->q_wrptr, size);
    if ((n == 0U) || (n > size)) {
      /* Not expected, but the virtual SIO driver can return an error code.
         One frame is taken without a buffer, leaving it in the receiver
         would repeat the interrupt forever.*/
      *qp->q_wrptr = (uint8_t)sioGetX(siop);
      n = 1U;
    }

    if (qIsEmptyI(qp)) {
      bsAddFlagsI(bsiop, CHN_FL_RX_NOTEMPTY);
    }
    qp->q_counter += n;
    qp->q_wrptr   += n;
    if (qp->q_wrptr >= qp->q_top) {
      qp->q_wrptr = qp->q_buffer;
    }

    /* One thread is woken for each byte at most.*/
    while ((n > 0U) && !chThdQueueIsEmptyI(tqp)) {
      chThdDequeueNextI(tqp, MSG_OK);
      n--;
    }
  }

  /* Nothing is left behind, the events are switched on again.*/
  if (bsiop->rxoff != SIO_EV_NONE) {
    enabled = sioGetEnableFlagsX(siop) | bsiop->rxoff;
    bsiop->rxoff = SIO_EV_NONE;
    sioWriteEnableFlagsX(siop, enabled);
  }
}

static void __bsio_default_cb(void *ip) {
  hal_sio_driver_c *siop = (hal_sio_driver_c *)ip;
  hal_buffered_sio_c *bsiop = (hal_buffered_sio_c *)siop->arg;
  sioevents_t events;
  bool txend;

  if (bsiop == NULL) {
    return;
  }

  chSysLockFromISR();

  /* The transmission end is only reported if it was requested, the request
     is withdrawn by __bsio_push_data() once the transmission is over.*/
  txend = (bool)((sioGetEnableFlagsX(siop) & SIO_EV_TX_END) != 0U);

  /* Drain/fill FIFOs before re-enabling data interrupts in the LLD.
     NOTE: this assumes status/error flags are not cleared by data reads,
     otherwise non-data events could be lost before sioGetAndClearEventsX(). */
  if (!sioIsRXEmptyX(siop)) {
    __bsio_pop_data(bsiop);
  }
  if (!sioIsTXFullX(siop)) {
    __bsio_push_data(bsiop);
  }

  /* Posting the non-data SIO events as channel event flags, the masks are
     made to match. The transmission end is not cleared, on some peripherals
     it is the transmitter status and clearing it would make sioIsTXOngoingX()
     report an ongoing transmission while idle. It is reported by the callback
     withdrawing the request: the transmitter status is only read once, by
     __bsio_push_data(), so the end is reported once per transmission.*/
  events = sioGetAndClearEventsX(siop, SIO_EV_ALL_EVENTS & ~SIO_EV_TX_END);
  if (txend && ((sioGetEnableFlagsX(siop) & SIO_EV_TX_END) == 0U)) {
    events |= SIO_EV_TX_END;
    chThdResumeI(&bsiop->sync_txend, MSG_OK);
  }
  bsAddFlagsI(bsiop, (eventflags_t)(events & ~SIO_EV_ALL_DATA));

  chSysUnlockFromISR();
}

static void __bsio_inotify(io_queue_t *qp) {
  const sioevents_t mask = SIO_EV_ALL_ERRORS | SIO_EV_RX_IDLE |
                           SIO_EV_RX_BREAK;
  hal_buffered_sio_c *bsiop = (hal_buffered_sio_c *)qGetLink(qp);
  sioevents_t events;

  /* There is room in the queue again. If data was left in the receiver it is
     served from here until it has been emptied, its interrupt is off. The
     events are taken before and after: on some peripherals the idle event is
     gone once the data has been read, on others the read finds the events.*/
  if (bsiop->rxoff != SIO_EV_NONE) {
    events = sioGetAndClearEventsX(bsiop->siop, mask);
    __bsio_pop_data(bsiop);
    events |= sioGetAndClearEventsX(bsiop->siop, mask);
    bsAddFlagsI(bsiop, (eventflags_t)(events | SIO_EV_RX_NOTEMPTY));
  }
}

static void __bsio_onotify(io_queue_t *qp) {
  hal_buffered_sio_c *bsiop = (hal_buffered_sio_c *)qGetLink(qp);

  /* While not attached to the SIO driver the data stays in the queue. The
     state is not used, it is not ready yet when the start releases a
     writer.*/
  if (drvGetArgumentX(bsiop->siop) == (void *)bsiop) {
    __bsio_push_data(bsiop);
  }
}
#endif /* SIO_USE_BUFFERING == TRUE */

/*===========================================================================*/
/* Module exported functions.                                                */
/*===========================================================================*/

/**
 * @brief       SIO Driver initialization.
 * @note        This function is implicitly invoked by @p halInit(), there is
 *              no need to explicitly initialize the driver.
 *
 * @init
 */
void sioInit(void) {

  sio_lld_init();
}

/*===========================================================================*/
/* Module class "hal_sio_driver_c" methods.                                  */
/*===========================================================================*/

/**
 * @name        Interfaces implementation of hal_sio_driver_c
 * @{
 */
#if (SIO_USE_STREAMS_INTERFACE == TRUE) || defined (__DOXYGEN__)
/**
 * @brief       Implementation of interface method @p stmWrite().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     bp            Pointer to the data buffer.
 * @param[in]     n             The maximum amount of data to be transferred.
 * @return                      The number of bytes transferred. The returned
 *                              value can be less than the specified number of
 *                              bytes if an end-of-file condition has been met.
 */
static size_t __sio_chn_write_impl(void *ip, const uint8_t *bp, size_t n) {
  hal_sio_driver_c *self = oopIfGetOwner(hal_sio_driver_c, ip);

  return sio_sync_write(self, bp, n, TIME_INFINITE);
}

/**
 * @brief       Implementation of interface method @p stmRead().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[out]    bp            Pointer to the data buffer.
 * @param[in]     n             The maximum amount of data to be transferred.
 * @return                      The number of bytes transferred. The returned
 *                              value can be less than the specified number of
 *                              bytes if an end-of-file condition has been met.
 */
static size_t __sio_chn_read_impl(void *ip, uint8_t *bp, size_t n) {
  hal_sio_driver_c *self = oopIfGetOwner(hal_sio_driver_c, ip);

  return sio_sync_read(self, bp, n, TIME_INFINITE);
}

/**
 * @brief       Implementation of interface method @p stmPut().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     b             The byte value to be written to the stream.
 * @return                      The operation status.
 */
static int __sio_chn_put_impl(void *ip, uint8_t b) {
  hal_sio_driver_c *self = oopIfGetOwner(hal_sio_driver_c, ip);
  msg_t msg;

  msg = sioSynchronizeTX(self, TIME_INFINITE);
  if (msg != MSG_OK) {
    return msg;
  }

  sioPutX(self, b);
  return MSG_OK;
}

/**
 * @brief       Implementation of interface method @p stmGet().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @return                      A byte value from the stream.
 */
static int __sio_chn_get_impl(void *ip) {
  hal_sio_driver_c *self = oopIfGetOwner(hal_sio_driver_c, ip);
  msg_t msg;

  while (true) {
    msg = sioSynchronizeRX(self, TIME_INFINITE);
    if (msg == SIO_MSG_ERRORS) {
      (void)sioGetAndClearErrors(self);
      continue;
    }
    if (msg != MSG_OK) {
      return msg;
    }

    return sioGetX(self);
  }
}

/**
 * @brief       Implementation of interface method @p stmUnget().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     b             The byte value to be pushed back to the stream.
 * @return                      The operation status.
 */
static int __sio_chn_unget_impl(void *ip, int b) {
  hal_sio_driver_c *self = oopIfGetOwner(hal_sio_driver_c, ip);

  (void)self;
  (void)b;

  return STM_RESET;
}

/**
 * @brief       Implementation of interface method @p chnWriteTimeout().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     bp            Pointer to the data buffer.
 * @param[in]     n             The maximum amount of data to be transferred.
 * @param[in]     timeout       The number of ticks before the operation
 *                              timeouts, the following special values are
 *                              allowed:
 *                              - @a TIME_IMMEDIATE immediate timeout.
 *                              - @a TIME_INFINITE no timeout.
 *                              .
 * @return                      The number of bytes transferred.
 */
static size_t __sio_chn_writet_impl(void *ip, const uint8_t *bp, size_t n,
                                    sysinterval_t timeout) {
  hal_sio_driver_c *self = oopIfGetOwner(hal_sio_driver_c, ip);

  return sio_sync_write(self, bp, n, timeout);
}

/**
 * @brief       Implementation of interface method @p chnReadTimeout().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     bp            Pointer to the data buffer.
 * @param[in]     n             The maximum amount of data to be transferred.
 * @param[in]     timeout       The number of ticks before the operation
 *                              timeouts, the following special values are
 *                              allowed:
 *                              - @a TIME_IMMEDIATE immediate timeout.
 *                              - @a TIME_INFINITE no timeout.
 *                              .
 * @return                      The number of bytes transferred.
 */
static size_t __sio_chn_readt_impl(void *ip, uint8_t *bp, size_t n,
                                   sysinterval_t timeout) {
  hal_sio_driver_c *self = oopIfGetOwner(hal_sio_driver_c, ip);

  return sio_sync_read(self, bp, n, timeout);
}

/**
 * @brief       Implementation of interface method @p chnPutTimeout().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     b             The byte value to be written to the channel.
 * @param[in]     timeout       The number of ticks before the operation
 *                              timeouts, the following special values are
 *                              allowed:
 *                              - @a TIME_IMMEDIATE immediate timeout.
 *                              - @a TIME_INFINITE no timeout.
 *                              .
 * @return                      The operation status.
 */
static msg_t __sio_chn_putt_impl(void *ip, uint8_t b, sysinterval_t timeout) {
  hal_sio_driver_c *self = oopIfGetOwner(hal_sio_driver_c, ip);
  msg_t msg;

  msg = sioSynchronizeTX(self, timeout);
  if (msg != MSG_OK) {
    return msg;
  }

  sioPutX(self, b);
  return MSG_OK;
}

/**
 * @brief       Implementation of interface method @p chnGetTimeout().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     timeout       The number of ticks before the operation
 *                              timeouts, the following special values are
 *                              allowed:
 *                              - @a TIME_IMMEDIATE immediate timeout.
 *                              - @a TIME_INFINITE no timeout.
 *                              .
 * @return                      A byte value from the channel.
 */
static msg_t __sio_chn_gett_impl(void *ip, sysinterval_t timeout) {
  hal_sio_driver_c *self = oopIfGetOwner(hal_sio_driver_c, ip);
  msg_t msg;

  while (true) {
    msg = sioSynchronizeRX(self, timeout);
    if (msg == SIO_MSG_ERRORS) {
      (void)sioGetAndClearErrors(self);
      continue;
    }
    if (msg != MSG_OK) {
      return msg;
    }

    return sioGetX(self);
  }
}

/**
 * @brief       Implementation of interface method @p chnGetAndClearFlags().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     mask          Mask of flags to be returned and cleared.
 * @return                      The cleared event flags.
 */
static chnflags_t __sio_chn_getclr_impl(void *ip, chnflags_t mask) {
  hal_sio_driver_c *self = oopIfGetOwner(hal_sio_driver_c, ip);

  return (chnflags_t)sioGetAndClearEventsX(self, (sioevents_t)mask);
}

/**
 * @brief       Implementation of interface method @p chnControl().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     operation     Control operation code
 * @param[in,out] arg           Operation argument.
 * @return                      The operation status.
 */
static msg_t __sio_chn_ctl_impl(void *ip, unsigned int operation, void *arg) {
  hal_sio_driver_c *self = oopIfGetOwner(hal_sio_driver_c, ip);

  switch (operation) {
  case CHN_CTL_NOP:
    chDbgCheck(arg == NULL);
    break;
  case CHN_CTL_INVALID:
    return HAL_RET_UNKNOWN_CTL;
  default:
    /* Delegating to the LLD if supported.*/
    return sio_lld_control(self, operation, arg);
  }
  return HAL_RET_SUCCESS;
}
#endif /* SIO_USE_STREAMS_INTERFACE == TRUE */
/** @} */

/**
 * @name        Methods implementations of hal_sio_driver_c
 * @{
 */
/**
 * @brief       Implementation of object creation.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[out]    ip            Pointer to a @p hal_sio_driver_c instance to be
 *                              initialized.
 * @param[in]     vmt           VMT pointer for the new object.
 * @return                      A new reference to the object.
 */
void *__sio_objinit_impl(void *ip, const void *vmt) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;

  /* Initialization of the ancestors-defined parts.*/
  __cbdrv_objinit_impl(self, vmt);

#if (SIO_USE_STREAMS_INTERFACE == TRUE) || defined (__DOXYGEN__)
  /* Initialization of interface asynchronous_channel_i.*/
  {
    static const struct asynchronous_channel_vmt sio_chn_vmt = {
      .instance_offset      = offsetof(hal_sio_driver_c, chn),
      .write                = __sio_chn_write_impl,
      .read                 = __sio_chn_read_impl,
      .put                  = __sio_chn_put_impl,
      .get                  = __sio_chn_get_impl,
      .unget                = __sio_chn_unget_impl,
      .writet               = __sio_chn_writet_impl,
      .readt                = __sio_chn_readt_impl,
      .putt                 = __sio_chn_putt_impl,
      .gett                 = __sio_chn_gett_impl,
      .getclr               = __sio_chn_getclr_impl,
      .ctl                  = __sio_chn_ctl_impl
    };
    oopIfObjectInit(&self->chn, &sio_chn_vmt);
  }
#endif /* SIO_USE_STREAMS_INTERFACE == TRUE */

  /* Initialization code.*/
  self->enabled     = (sioevents_t)0;
  self->cb          = NULL;
#if SIO_USE_SYNCHRONIZATION == TRUE
  self->sync_rx     = NULL;
  self->sync_rxidle = NULL;
  self->sync_tx     = NULL;
  self->sync_txend  = NULL;
  self->session     = 0U;
#endif

  /* Optional, user-defined initializer.*/
#if defined(SIO_DRIVER_EXT_INIT_HOOK)
  SIO_DRIVER_EXT_INIT_HOOK(self);
#endif

  return self;
}

/**
 * @brief       Implementation of object finalization.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance to be
 *                              disposed.
 */
void __sio_dispose_impl(void *ip) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;

  /* No finalization code.*/
  (void)self;

  /* Finalization of the ancestors-defined parts.*/
  __cbdrv_dispose_impl(self);
}

/**
 * @brief       Override of method @p __drv_start().
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param[in]     config        Driver configuration or @p NULL.
 * @return                      The operation status.
 */
msg_t __sio_start_impl(void *ip, const void *config) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;
  msg_t msg;

  if (config != NULL) {
    self->config = config;
  }

  msg = sio_lld_start(self);
  if (msg == HAL_RET_SUCCESS) {
#if SIO_USE_SYNCHRONIZATION == TRUE
    /* If synchronization is enabled then all events by default.*/
    sioWriteEnableFlagsX(self, SIO_EV_ALL_EVENTS);
#else
    /* If synchronization is disabled then no events by default.*/
    sioWriteEnableFlagsX(self, SIO_EV_NONE);
#endif
  }
  else {
    self->config = NULL;
  }

  return msg;
}

/**
 * @brief       Override of method @p __drv_stop().
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param[in]     prevstate     Driver state when the stop was requested, it
 *                              allows the class to abort an operation in
 *                              progress.
 */
void __sio_stop_impl(void *ip, driver_state_t prevstate) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;

  (void)prevstate;

  sio_lld_stop(self);
  self->cb      = NULL;
  self->enabled = (sioevents_t)0;

#if SIO_USE_SYNCHRONIZATION == TRUE
  /* Invalidate waits already resumed as well as those still suspended.*/
  chSysLock();
  self->session++;
  chThdResumeI(&self->sync_rx, MSG_RESET);
  chThdResumeI(&self->sync_rxidle, MSG_RESET);
  chThdResumeI(&self->sync_tx, MSG_RESET);
  chThdResumeI(&self->sync_txend, MSG_RESET);
  chSchRescheduleS();
  chSysUnlock();
#endif
}

/**
 * @brief       Override of method @p __drv_set_cfg().
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param[in]     config        New driver configuration.
 * @return                      The configuration pointer.
 */
const void *__sio_setcfg_impl(void *ip, const void *config) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;

  return (const void *)sio_lld_setcfg(self, (const hal_sio_config_t *)config);
}

/**
 * @brief       Override of method @p __drv_sel_cfg().
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param[in]     cfgnum        Driver configuration number.
 * @return                      The configuration pointer.
 */
const void *__sio_selcfg_impl(void *ip, unsigned cfgnum) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;

  return (const void *)sio_lld_selcfg(self, cfgnum);
}
/** @} */

/**
 * @brief       VMT structure of SIO driver class.
 * @note        It is public because accessed by the inlined constructor.
 */
const struct hal_sio_driver_vmt __hal_sio_driver_vmt = {
  .dispose                  = __sio_dispose_impl,
  .start                    = __sio_start_impl,
  .stop                     = __sio_stop_impl,
  .setcfg                   = __sio_setcfg_impl,
  .selcfg                   = __sio_selcfg_impl,
  .oncbset                  = __cbdrv_oncbset_impl
};

/**
 * @name        Regular methods of hal_sio_driver_c
 * @{
 */
/**
 * @brief       Writes the enabled events flags mask.
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param         mask          Enabled events mask to be written
 *
 * @api
 */
void sioWriteEnableFlags(void *ip, sioevents_t mask) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;

  chDbgCheck(self != NULL);

  chSysLock();
  chDbgAssert(self->state == HAL_DRV_STATE_READY, "invalid state");
  sioWriteEnableFlagsX(self, mask);
  chSysUnlock();
}

/**
 * @brief       Sets flags into the enabled events flags mask.
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param         mask          Enabled events mask to be set
 *
 * @api
 */
void sioSetEnableFlags(void *ip, sioevents_t mask) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;

  chDbgCheck(self != NULL);

  chSysLock();
  chDbgAssert(self->state == HAL_DRV_STATE_READY, "invalid state");
  sioSetEnableFlagsX(self, mask);
  chSysUnlock();
}

/**
 * @brief       Clears flags from the enabled events flags mask.
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param         mask          Enabled events mask to be cleared
 *
 * @api
 */
void sioClearEnableFlags(void *ip, sioevents_t mask) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;

  chDbgCheck(self != NULL);

  chSysLock();
  chDbgAssert(self->state == HAL_DRV_STATE_READY, "invalid state");
  sioClearEnableFlagsX(self, mask);
  chSysUnlock();
}

/**
 * @brief       Get and clears SIO error event flags.
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @return                      The pending error event flags.
 *
 * @api
 */
sioevents_t sioGetAndClearErrors(void *ip) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;
  sioevents_t errors;

  chDbgCheck(self != NULL);

  chSysLock();
  chDbgAssert(self->state == HAL_DRV_STATE_READY, "invalid state");
  errors = sioGetAndClearErrorsX(self);
  chSysUnlock();

  return errors;
}

/**
 * @brief       Get and clears SIO event flags.
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param[in]     mask          Mask of events to be returned and cleared.
 * @return                      The pending event flags.
 *
 * @api
 */
sioevents_t sioGetAndClearEvents(void *ip, sioevents_t mask) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;
  sioevents_t events;

  chDbgCheck(self != NULL);

  chSysLock();
  chDbgAssert(self->state == HAL_DRV_STATE_READY, "invalid state");
  events = sioGetAndClearEventsX(self, mask);
  chSysUnlock();

  return events;
}

/**
 * @brief       Returns the pending SIO event flags.
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @return                      The pending event flags.
 *
 * @api
 */
sioevents_t sioGetEvents(void *ip) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;
  sioevents_t events;

  chDbgCheck(self != NULL);

  chSysLock();
  chDbgAssert(self->state == HAL_DRV_STATE_READY, "invalid state");
  events = sioGetEventsX(self);
  chSysUnlock();

  return events;
}

#if (SIO_USE_SYNCHRONIZATION == TRUE) || defined (__DOXYGEN__)
/**
 * @brief       Synchronizes with RX FIFO data availability.
 * @note        For portable operation, keep @p SIO_EV_RX_NOTEMPTY, @p
 *              SIO_EV_RX_IDLE, @p SIO_EV_ALL_ERRORS and @p SIO_EV_RX_BREAK
 *              enabled while waiting. Some ports use idle detection to report
 *              data below the FIFO threshold. Break detection can have its own
 *              interrupt source.
 * @note        This function can only be called by a single thread at time.
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param[in]     timeout       Synchronization timeout
 * @return                      The synchronization result.
 * @retval MSG_OK               If there is data in the RX FIFO.
 * @retval MSG_TIMEOUT          If synchronization timed out.
 * @retval MSG_RESET            If the driver has been stopped while waiting.
 * @retval SIO_MSG_ERRORS       If RX errors were detected before or during the
 *                              wait.
 *
 * @api
 */
msg_t sioSynchronizeRX(void *ip, sysinterval_t timeout) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;
  msg_t msg;

  chDbgCheck(self != NULL);

  chSysLock();

  chDbgAssert(self->state == HAL_DRV_STATE_READY, "invalid state");

  do {
    if (sioHasRXErrorsX(self)) {
      msg = SIO_MSG_ERRORS;
      break;
    }
    if (!sioIsRXEmptyX(self)) {
      msg = MSG_OK;
      break;
    }
    msg = sio_suspend_s(self, &self->sync_rx, &timeout);
  } while (msg == MSG_OK);

  chSysUnlock();

  return msg;
}

/**
 * @brief       Synchronizes with RX going idle.
 * @details     Returns immediately if the receiver is already idle. Ports
 *              differ on whether clearing @p SIO_EV_RX_IDLE ends the idle
 *              state. A loop must wait for data using @p sioSynchronizeRX()
 *              before waiting for idle again or it can spin on a quiet line.
 * @note        For portable operation, keep @p SIO_EV_RX_IDLE, @p
 *              SIO_EV_ALL_ERRORS and @p SIO_EV_RX_BREAK enabled while waiting.
 * @note        This function can only be called by a single thread at time.
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param[in]     timeout       Synchronization timeout
 * @return                      The synchronization result.
 * @retval MSG_OK               If the receiver is idle.
 * @retval MSG_TIMEOUT          If synchronization timed out.
 * @retval MSG_RESET            If the driver has been stopped while waiting.
 * @retval SIO_MSG_ERRORS       If RX errors were detected before or during the
 *                              wait.
 *
 * @api
 */
msg_t sioSynchronizeRXIdle(void *ip, sysinterval_t timeout) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;
  msg_t msg;

  chDbgCheck(self != NULL);

  chSysLock();

  chDbgAssert(self->state == HAL_DRV_STATE_READY, "invalid state");

  do {
    if (sioHasRXErrorsX(self)) {
      msg = SIO_MSG_ERRORS;
      break;
    }
    if (sioIsRXIdleX(self)) {
      msg = MSG_OK;
      break;
    }
    msg = sio_suspend_s(self, &self->sync_rxidle, &timeout);
  } while (msg == MSG_OK);

  chSysUnlock();

  return msg;
}

/**
 * @brief       Synchronizes with TX FIFO space availability.
 * @note        For portable operation, keep @p SIO_EV_TX_NOTFULL enabled while
 *              waiting.
 * @note        The exact behavior depends on low level FIFO settings such as
 *              thresholds, etc.
 * @note        This function can only be called by a single thread at time.
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param[in]     timeout       Synchronization timeout
 * @return                      The synchronization result.
 * @retval MSG_OK               If there is space in the TX FIFO.
 * @retval MSG_TIMEOUT          If synchronization timed out.
 * @retval MSG_RESET            If the driver has been stopped while waiting.
 *
 * @api
 */
msg_t sioSynchronizeTX(void *ip, sysinterval_t timeout) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;
  msg_t msg;

  chDbgCheck(self != NULL);

  chSysLock();

  chDbgAssert(self->state == HAL_DRV_STATE_READY, "invalid state");

  msg = MSG_OK;
  /*lint -save -e506 -e681 [2.1] Silencing this error because it is
    tested with a template implementation of sio_lld_is_tx_full() which
    is constant.*/
  while (sioIsTXFullX(self)) {
  /*lint -restore*/
    msg = sio_suspend_s(self, &self->sync_tx, &timeout);
    if (msg != MSG_OK) {
      break;
    }
  }

  chSysUnlock();

  return msg;
}

/**
 * @brief       Synchronizes with TX completion.
 * @details     A completion wakeup is final, even if a callback clears the
 *              event or another transmission starts before the waiter resumes.
 *              A stop or restart in that window returns @p MSG_RESET.
 * @note        For portable operation, keep @p SIO_EV_TX_END enabled while
 *              waiting.
 * @note        This function can only be called by a single thread at time.
 *
 * @param[in,out] ip            Pointer to a @p hal_sio_driver_c instance.
 * @param[in]     timeout       Synchronization timeout
 * @return                      The synchronization result.
 * @retval MSG_OK               If transmission has completed.
 * @retval MSG_TIMEOUT          If synchronization timed out.
 * @retval MSG_RESET            If the driver has been stopped while waiting.
 *
 * @api
 */
msg_t sioSynchronizeTXEnd(void *ip, sysinterval_t timeout) {
  hal_sio_driver_c *self = (hal_sio_driver_c *)ip;
  msg_t msg;

  chDbgCheck(self != NULL);

  chSysLock();

  chDbgAssert(self->state == HAL_DRV_STATE_READY, "invalid state");

  msg = MSG_OK;
  /*lint -save -e506 -e774 [2.1, 14.3] Silencing this error because
    it is tested with a template implementation of sio_lld_is_tx_ongoing()
    which is constant.*/
  if (sioIsTXOngoingX(self)) {
  /*lint -restore*/
    /* Do not sample the hardware again after the wakeup. On some ports
       clearing SIO_EV_TX_END also clears the completion status, the
       transmitter would look busy with nothing left to wake the thread.*/
    msg = sio_suspend_s(self, &self->sync_txend, &timeout);
  }

  chSysUnlock();

  return msg;
}
#endif /* SIO_USE_SYNCHRONIZATION == TRUE */
/** @} */

/*===========================================================================*/
/* Module class "hal_buffered_sio_c" methods.                                */
/*===========================================================================*/

#if (SIO_USE_BUFFERING == TRUE) || defined (__DOXYGEN__)

/**
 * @name        Interfaces implementation of hal_buffered_sio_c
 * @{
 */
/**
 * @brief       Implementation of interface method @p stmWrite().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     bp            Pointer to the data buffer.
 * @param[in]     n             The maximum amount of data to be transferred.
 * @return                      The number of bytes transferred. The returned
 *                              value can be less than the specified number of
 *                              bytes if an end-of-file condition has been met.
 */
static size_t __bsio_chn_write_impl(void *ip, const uint8_t *bp, size_t n) {
  hal_buffered_sio_c *self = oopIfGetOwner(hal_buffered_sio_c, ip);

  return oqWriteTimeout(&self->oqueue, bp, n, TIME_INFINITE);
}

/**
 * @brief       Implementation of interface method @p stmRead().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[out]    bp            Pointer to the data buffer.
 * @param[in]     n             The maximum amount of data to be transferred.
 * @return                      The number of bytes transferred. The returned
 *                              value can be less than the specified number of
 *                              bytes if an end-of-file condition has been met.
 */
static size_t __bsio_chn_read_impl(void *ip, uint8_t *bp, size_t n) {
  hal_buffered_sio_c *self = oopIfGetOwner(hal_buffered_sio_c, ip);

  return iqReadTimeout(&self->iqueue, bp, n, TIME_INFINITE);
}

/**
 * @brief       Implementation of interface method @p stmPut().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     b             The byte value to be written to the stream.
 * @return                      The operation status.
 */
static int __bsio_chn_put_impl(void *ip, uint8_t b) {
  hal_buffered_sio_c *self = oopIfGetOwner(hal_buffered_sio_c, ip);

  return oqPutTimeout(&self->oqueue, b, TIME_INFINITE);
}

/**
 * @brief       Implementation of interface method @p stmGet().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @return                      A byte value from the stream.
 */
static int __bsio_chn_get_impl(void *ip) {
  hal_buffered_sio_c *self = oopIfGetOwner(hal_buffered_sio_c, ip);

  return iqGetTimeout(&self->iqueue, TIME_INFINITE);
}

/**
 * @brief       Implementation of interface method @p stmUnget().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     b             The byte value to be pushed back to the stream.
 * @return                      The operation status.
 */
static int __bsio_chn_unget_impl(void *ip, int b) {
  hal_buffered_sio_c *self = oopIfGetOwner(hal_buffered_sio_c, ip);

  (void)self;
  (void)b;

  return STM_RESET;
}

/**
 * @brief       Implementation of interface method @p chnWriteTimeout().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     bp            Pointer to the data buffer.
 * @param[in]     n             The maximum amount of data to be transferred.
 * @param[in]     timeout       The number of ticks before the operation
 *                              timeouts, the following special values are
 *                              allowed:
 *                              - @a TIME_IMMEDIATE immediate timeout.
 *                              - @a TIME_INFINITE no timeout.
 *                              .
 * @return                      The number of bytes transferred.
 */
static size_t __bsio_chn_writet_impl(void *ip, const uint8_t *bp, size_t n,
                                     sysinterval_t timeout) {
  hal_buffered_sio_c *self = oopIfGetOwner(hal_buffered_sio_c, ip);

  return oqWriteTimeout(&self->oqueue, bp, n, timeout);
}

/**
 * @brief       Implementation of interface method @p chnReadTimeout().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     bp            Pointer to the data buffer.
 * @param[in]     n             The maximum amount of data to be transferred.
 * @param[in]     timeout       The number of ticks before the operation
 *                              timeouts, the following special values are
 *                              allowed:
 *                              - @a TIME_IMMEDIATE immediate timeout.
 *                              - @a TIME_INFINITE no timeout.
 *                              .
 * @return                      The number of bytes transferred.
 */
static size_t __bsio_chn_readt_impl(void *ip, uint8_t *bp, size_t n,
                                    sysinterval_t timeout) {
  hal_buffered_sio_c *self = oopIfGetOwner(hal_buffered_sio_c, ip);

  return iqReadTimeout(&self->iqueue, bp, n, timeout);
}

/**
 * @brief       Implementation of interface method @p chnPutTimeout().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     b             The byte value to be written to the channel.
 * @param[in]     timeout       The number of ticks before the operation
 *                              timeouts, the following special values are
 *                              allowed:
 *                              - @a TIME_IMMEDIATE immediate timeout.
 *                              - @a TIME_INFINITE no timeout.
 *                              .
 * @return                      The operation status.
 */
static msg_t __bsio_chn_putt_impl(void *ip, uint8_t b, sysinterval_t timeout) {
  hal_buffered_sio_c *self = oopIfGetOwner(hal_buffered_sio_c, ip);

  return oqPutTimeout(&self->oqueue, b, timeout);
}

/**
 * @brief       Implementation of interface method @p chnGetTimeout().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     timeout       The number of ticks before the operation
 *                              timeouts, the following special values are
 *                              allowed:
 *                              - @a TIME_IMMEDIATE immediate timeout.
 *                              - @a TIME_INFINITE no timeout.
 *                              .
 * @return                      A byte value from the channel.
 */
static msg_t __bsio_chn_gett_impl(void *ip, sysinterval_t timeout) {
  hal_buffered_sio_c *self = oopIfGetOwner(hal_buffered_sio_c, ip);

  return iqGetTimeout(&self->iqueue, timeout);
}

/**
 * @brief       Implementation of interface method @p chnGetAndClearFlags().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     mask          Mask of flags to be returned and cleared.
 * @return                      The cleared event flags.
 */
static chnflags_t __bsio_chn_getclr_impl(void *ip, chnflags_t mask) {
  hal_buffered_sio_c *self = oopIfGetOwner(hal_buffered_sio_c, ip);
  chnflags_t flags;
  syssts_t sts;

  sts = chSysGetStatusAndLockX();
  flags = self->flags & mask;
  self->flags &= ~mask;
  chSysRestoreStatusX(sts);

  return flags;
}

/**
 * @brief       Implementation of interface method @p chnControl().
 *
 * @param[in,out] ip            Pointer to the @p asynchronous_channel_i class
 *                              interface.
 * @param[in]     operation     Control operation code
 * @param[in,out] arg           Operation argument.
 * @return                      The operation status.
 */
static msg_t __bsio_chn_ctl_impl(void *ip, unsigned int operation, void *arg) {
  hal_buffered_sio_c *self = oopIfGetOwner(hal_buffered_sio_c, ip);
  msg_t msg;

  switch (operation) {
  case CHN_CTL_NOP:
    chDbgCheck(arg == NULL);
    return HAL_RET_SUCCESS;
  case CHN_CTL_TX_WAIT:
    chDbgCheck(arg == NULL);

    /* The transmission is over when the output queue is empty and the
       transmission end is no longer requested, see __bsio_push_data().*/
    chSysLock();
    if (drvGetArgumentX(self->siop) != (void *)self) {
      msg = MSG_RESET;
    }
    else if (oqIsEmptyI(&self->oqueue) &&
             ((sioGetEnableFlagsX(self->siop) & SIO_EV_TX_END) == 0U)) {
      msg = MSG_OK;
    }
    else {
      msg = chThdSuspendTimeoutS(&self->sync_txend, TIME_INFINITE);
    }
    chSysUnlock();

    return msg;
  default:
    break;
  }

  return HAL_RET_UNKNOWN_CTL;
}
/** @} */

/**
 * @name        Methods implementations of hal_buffered_sio_c
 * @{
 */
/**
 * @brief       Implementation of object creation.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[out]    ip            Pointer to a @p hal_buffered_sio_c instance to
 *                              be initialized.
 * @param[in]     vmt           VMT pointer for the new object.
 * @param[in]     siop          Pointer to the @p hal_sio_driver_c object.
 * @param[in]     ib            Pointer to the input buffer.
 * @param[in]     ibsize        Size of the input buffer.
 * @param[in]     ob            Pointer to the output buffer.
 * @param[in]     obsize        Size of the output buffer.
 * @return                      A new reference to the object.
 */
void *__bsio_objinit_impl(void *ip, const void *vmt, hal_sio_driver_c *siop,
                          uint8_t *ib, size_t ibsize, uint8_t *ob,
                          size_t obsize) {
  hal_buffered_sio_c *self = (hal_buffered_sio_c *)ip;

  /* Initialization of interface asynchronous_channel_i.*/
  {
    static const struct asynchronous_channel_vmt bsio_chn_vmt = {
      .instance_offset      = offsetof(hal_buffered_sio_c, chn),
      .write                = __bsio_chn_write_impl,
      .read                 = __bsio_chn_read_impl,
      .put                  = __bsio_chn_put_impl,
      .get                  = __bsio_chn_get_impl,
      .unget                = __bsio_chn_unget_impl,
      .writet               = __bsio_chn_writet_impl,
      .readt                = __bsio_chn_readt_impl,
      .putt                 = __bsio_chn_putt_impl,
      .gett                 = __bsio_chn_gett_impl,
      .getclr               = __bsio_chn_getclr_impl,
      .ctl                  = __bsio_chn_ctl_impl
    };
    oopIfObjectInit(&self->chn, &bsio_chn_vmt);
  }

  /* Initialization code.*/
  __drv_objinit_impl(self, vmt);

  {
    static const struct asynchronous_channel_vmt bsio_chn_vmt = {
      .instance_offset      = offsetof(hal_buffered_sio_c, chn),
      .write                = __bsio_chn_write_impl,
      .read                 = __bsio_chn_read_impl,
      .put                  = __bsio_chn_put_impl,
      .get                  = __bsio_chn_get_impl,
      .unget                = __bsio_chn_unget_impl,
      .writet               = __bsio_chn_writet_impl,
      .readt                = __bsio_chn_readt_impl,
      .putt                 = __bsio_chn_putt_impl,
      .gett                 = __bsio_chn_gett_impl,
      .getclr               = __bsio_chn_getclr_impl,
      .ctl                  = __bsio_chn_ctl_impl
    };
    oopIfObjectInit(&self->chn, &bsio_chn_vmt);
  }

  chEvtObjectInit(&self->event);
  self->flags = CHN_FL_NONE;
  self->sync_txend = NULL;
  self->rxoff = SIO_EV_NONE;
  iqObjectInit(&self->iqueue, ib, ibsize, __bsio_inotify, (void *)self);
  oqObjectInit(&self->oqueue, ob, obsize, __bsio_onotify, (void *)self);
  self->siop = siop;

  return self;
}

/**
 * @brief       Implementation of object finalization.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_buffered_sio_c instance to
 *                              be disposed.
 */
void __bsio_dispose_impl(void *ip) {
  hal_buffered_sio_c *self = (hal_buffered_sio_c *)ip;

  /* Finalization code.*/
  __drv_dispose_impl(self);

  /* Finalization of the ancestors-defined parts.*/
  __drv_dispose_impl(self);
}

/**
 * @brief       Override of method @p __drv_start().
 *
 * @param[in,out] ip            Pointer to a @p hal_buffered_sio_c instance.
 * @param[in]     config        Driver configuration or @p NULL.
 * @return                      The operation status.
 */
msg_t __bsio_start_impl(void *ip, const void *config) {
  hal_buffered_sio_c *self = (hal_buffered_sio_c *)ip;
  msg_t msg;

  /* No flags from a previous session, the SIO driver is stopped.*/
  self->flags = CHN_FL_NONE;

  /* Starting the underlying SIO driver.*/
  msg = drvStart(self->siop, config);
  if (msg == HAL_RET_SUCCESS) {
    chSysLock();
    self->config = self->siop->config;
    drvSetArgumentX(self->siop, self);
    drvSetCallbackX(self->siop, &__bsio_default_cb);
    sioWriteEnableFlagsX(self->siop,
                         SIO_EV_ALL_ERRORS | SIO_EV_RX_NOTEMPTY |
                         SIO_EV_RX_IDLE);

    /* Sending what was written while the driver was stopped, it would wait
       for the next write or interrupt. Without data the transmitter is left
       alone, there is no transmission whose end could be reported.*/
    if (!oqIsEmptyI(&self->oqueue)) {
      __bsio_push_data(self);
    }
    chSchRescheduleS();
    chSysUnlock();
  }

  return msg;
}

/**
 * @brief       Override of method @p __drv_stop().
 *
 * @param[in,out] ip            Pointer to a @p hal_buffered_sio_c instance.
 * @param[in]     prevstate     Driver state when the stop was requested, it
 *                              allows the class to abort an operation in
 *                              progress.
 */
void __bsio_stop_impl(void *ip, driver_state_t prevstate) {
  hal_buffered_sio_c *self = (hal_buffered_sio_c *)ip;

  (void)prevstate;

  /* Detaching from the SIO driver first, writes must not reach it while it is
     being stopped.*/
  chSysLock();
  drvSetCallbackX(self->siop, NULL);
  drvSetArgumentX(self->siop, NULL);
  self->rxoff = SIO_EV_NONE;
  chSysUnlock();

  drvStop(self->siop);

  /* The waiting threads would never be woken, the data of this session is not
     for the next one.*/
  chSysLock();
  iqResetI(&self->iqueue);
  oqResetI(&self->oqueue);
  bsAddFlagsI(self, CHN_FL_TX_NOTFULL);
  chThdResumeI(&self->sync_txend, MSG_RESET);
  chSchRescheduleS();
  chSysUnlock();
}

/**
 * @brief       Override of method @p __drv_set_cfg().
 *
 * @param[in,out] ip            Pointer to a @p hal_buffered_sio_c instance.
 * @param[in]     config        New driver configuration.
 * @return                      The configuration pointer.
 */
const void *__bsio_setcfg_impl(void *ip, const void *config) {
  hal_buffered_sio_c *self = (hal_buffered_sio_c *)ip;

  /* A UART reset can discard the TX completion needed by the drain.*/
  if (self->sync_txend != NULL) {
    return NULL;
  }

  /* Configuring the underlying SIO driver through its interface, its
     current configuration is updated as well.*/
  if (drvSetCfgX(self->siop, config) != HAL_RET_SUCCESS) {
    return NULL;
  }

  return self->siop->config;
}

/**
 * @brief       Override of method @p __drv_sel_cfg().
 *
 * @param[in,out] ip            Pointer to a @p hal_buffered_sio_c instance.
 * @param[in]     cfgnum        Driver configuration number.
 * @return                      The configuration pointer.
 */
const void *__bsio_selcfg_impl(void *ip, unsigned cfgnum) {
  hal_buffered_sio_c *self = (hal_buffered_sio_c *)ip;

  /* A UART reset can discard the TX completion needed by the drain.*/
  if (self->sync_txend != NULL) {
    return NULL;
  }

  /* Selecting the configuration of the underlying SIO driver through its
     interface, its current configuration is updated as well.*/
  return drvSelectCfgX(self->siop, cfgnum);
}
/** @} */

/**
 * @brief       VMT structure of buffered SIO wrapper class.
 * @note        It is public because accessed by the inlined constructor.
 */
const struct hal_buffered_sio_vmt __hal_buffered_sio_vmt = {
  .dispose                  = __bsio_dispose_impl,
  .start                    = __bsio_start_impl,
  .stop                     = __bsio_stop_impl,
  .setcfg                   = __bsio_setcfg_impl,
  .selcfg                   = __bsio_selcfg_impl
};

/**
 * @name        Regular methods of hal_buffered_sio_c
 * @{
 */
/**
 * @brief       Handles incoming data.
 * @details     This function must be called from the input interrupt service
 *              routine in order to enqueue incoming data and generate the
 *              related events.
 * @note        The incoming data event is only generated when the input queue
 *              becomes non-empty.
 *
 * @param[in,out] ip            Pointer to a @p hal_buffered_sio_c instance.
 * @param[in]     b             The byte to be written to the driver's Input
 *                              Queue
 */
void bsIncomingDataI(void *ip, uint8_t b) {
  hal_buffered_sio_c *self = (hal_buffered_sio_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);

  if (iqIsEmptyI(&self->iqueue)) {
    bsAddFlagsI(self, CHN_FL_RX_NOTEMPTY);
  }

  if (iqPutI(&self->iqueue, b) < MSG_OK) {
    bsAddFlagsI(self, CHN_FL_BUFFER_FULL_ERR);
  }
}

/**
 * @brief       Handles outgoing data.
 * @details     Must be called from the output interrupt service routine in
 *              order to get the next byte to be transmitted.
 *
 * @param[in,out] ip            Pointer to a @p hal_buffered_sio_c instance.
 * @return                      The byte value read from the driver's output
 *                              queue.
 * @retval MSG_TIMEOUT          If the queue is empty.
 */
msg_t bsRequestDataI(void *ip) {
  hal_buffered_sio_c *self = (hal_buffered_sio_c *)ip;
  msg_t b;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);

  b = oqGetI(&self->oqueue);
  if (b < MSG_OK) {
    /* Note, this event is only added when the buffer becomes fully empty in
       order to avoid continuous reporting.*/
    bsAddFlagsI(self, CHN_FL_TX_NOTFULL);
  }

  return b;
}
/** @} */

#endif /* SIO_USE_BUFFERING == TRUE */

#endif /* HAL_USE_SIO == TRUE */

/** @} */
