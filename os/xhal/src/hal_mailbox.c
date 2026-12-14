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
 * @file        hal_mailbox.c
 * @brief       Generated Mailbox Driver source.
 * @note        This is a generated file, do not edit directly.
 *
 * @addtogroup  HAL_MAILBOX
 * @{
 */

#include "hal.h"

#if (HAL_USE_MAILBOX == TRUE) || defined(__DOXYGEN__)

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

/*===========================================================================*/
/* Module exported functions.                                                */
/*===========================================================================*/

/**
 * @brief       Mailbox Driver initialization.
 *
 * @init
 */
void mboxInit(void) {

  mailbox_lld_init();
}

/*===========================================================================*/
/* Module class "hal_mailbox_driver_c" methods.                              */
/*===========================================================================*/

/**
 * @name        Methods implementations of hal_mailbox_driver_c
 * @{
 */
/**
 * @brief       Implementation of object creation.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[out]    ip            Pointer to a @p hal_mailbox_driver_c instance
 *                              to be initialized.
 * @param[in]     vmt           VMT pointer for the new object.
 * @return                      A new reference to the object.
 */
void *__mbox_objinit_impl(void *ip, const void *vmt) {
  hal_mailbox_driver_c *self = (hal_mailbox_driver_c *)ip;

  /* Initialization of the ancestors-defined parts.*/
  __cbdrv_objinit_impl(self, vmt);

  /* Initialization code.*/
#if MAILBOX_USE_SYNCHRONIZATION == TRUE
  self->sync_rx = NULL;
#endif

  return self;
}

/**
 * @brief       Implementation of object finalization.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_mailbox_driver_c instance
 *                              to be disposed.
 */
void __mbox_dispose_impl(void *ip) {
  hal_mailbox_driver_c *self = (hal_mailbox_driver_c *)ip;

  /* No finalization code.*/
  (void)self;

  /* Finalization of the ancestors-defined parts.*/
  __cbdrv_dispose_impl(self);
}

/**
 * @brief       Override of method @p __drv_start().
 *
 * @param[in,out] ip            Pointer to a @p hal_mailbox_driver_c instance.
 * @param[in]     config        Driver configuration or @p NULL.
 * @return                      The operation status.
 */
msg_t __mbox_start_impl(void *ip, const void *config) {
  hal_mailbox_driver_c *self = (hal_mailbox_driver_c *)ip;

  if (config != NULL) {
    self->config = __mbox_setcfg_impl(self, config);
  }
  else {
    self->config = __mbox_selcfg_impl(self, 0U);
  }

  if (self->config == NULL) {
    return HAL_RET_CONFIG_ERROR;
  }

  return mailbox_lld_start(self);
}

/**
 * @brief       Override of method @p __drv_stop().
 *
 * @param[in,out] ip            Pointer to a @p hal_mailbox_driver_c instance.
 * @param[in]     prevstate     Driver state when the stop was requested, it
 *                              allows the class to abort an operation in
 *                              progress.
 */
void __mbox_stop_impl(void *ip, driver_state_t prevstate) {
  hal_mailbox_driver_c *self = (hal_mailbox_driver_c *)ip;

  (void)prevstate;

  mailbox_lld_stop(self);

#if MAILBOX_USE_SYNCHRONIZATION == TRUE
  /* Informing a waiting thread, if any.*/
  chSysLock();
  chThdResumeI(&self->sync_rx, MSG_RESET);
  chSchRescheduleS();
  chSysUnlock();
#endif
}

/**
 * @brief       Override of method @p __drv_set_cfg().
 *
 * @param[in,out] ip            Pointer to a @p hal_mailbox_driver_c instance.
 * @param[in]     config        New driver configuration.
 * @return                      The configuration pointer.
 */
const void *__mbox_setcfg_impl(void *ip, const void *config) {
  hal_mailbox_driver_c *self = (hal_mailbox_driver_c *)ip;

  return mailbox_lld_setcfg(self, (const hal_mailbox_config_t *)config);
}

/**
 * @brief       Override of method @p __drv_sel_cfg().
 *
 * @param[in,out] ip            Pointer to a @p hal_mailbox_driver_c instance.
 * @param[in]     cfgnum        Driver configuration number.
 * @return                      The configuration pointer.
 */
const void *__mbox_selcfg_impl(void *ip, unsigned cfgnum) {
  hal_mailbox_driver_c *self = (hal_mailbox_driver_c *)ip;

  return mailbox_lld_selcfg(self, cfgnum);
}

/**
 * @brief       Override of method @p __cbdrv_on_cb_set().
 *
 * @param[in,out] ip            Pointer to a @p hal_mailbox_driver_c instance.
 * @param         cb            Callback function to be associated. Passing @p
 *                              NULL disables the existing callback, if any.
 */
void __mbox_oncbset_impl(void *ip, drv_cb_t cb) {
  hal_mailbox_driver_c *self = (hal_mailbox_driver_c *)ip;

  mailbox_lld_oncbset(self, cb);
}
/** @} */

/**
 * @brief       VMT structure of mailbox driver class.
 * @note        It is public because accessed by the inlined constructor.
 */
const struct hal_mailbox_driver_vmt __hal_mailbox_driver_vmt = {
  .dispose                  = __mbox_dispose_impl,
  .start                    = __mbox_start_impl,
  .stop                     = __mbox_stop_impl,
  .setcfg                   = __mbox_setcfg_impl,
  .selcfg                   = __mbox_selcfg_impl,
  .oncbset                  = __mbox_oncbset_impl
};

/**
 * @name        Regular methods of hal_mailbox_driver_c
 * @{
 */
/**
 * @brief       Posts a message to a transmit FIFO.
 * @details     The operation never blocks.
 *
 * @param[in,out] ip            Pointer to a @p hal_mailbox_driver_c instance.
 * @param[in]     fifo          Hardware FIFO number.
 * @param[in]     msg           Message to be posted.
 * @return                      The operation status.
 * @retval HAL_RET_SUCCESS      Message posted.
 * @retval HAL_RET_HW_BUSY      The FIFO is full.
 *
 * @xclass
 */
msg_t mboxPostX(void *ip, uint32_t fifo, uint32_t msg) {
  hal_mailbox_driver_c *self = (hal_mailbox_driver_c *)ip;

  chDbgCheck(self != NULL);
  chDbgAssert(self->state == HAL_DRV_STATE_READY, "not ready");

  return mailbox_lld_post(self, fifo, msg);
}

/**
 * @brief       Fetches a message from a receive FIFO.
 * @details     The operation never blocks. Fetching the last message of a FIFO
 *              re-enables its interrupt if it had been masked.
 *
 * @param[in,out] ip            Pointer to a @p hal_mailbox_driver_c instance.
 * @param[in]     fifo          Hardware FIFO number.
 * @param[out]    msgp          Pointer to the message buffer.
 * @return                      The operation status.
 * @retval HAL_RET_SUCCESS      Message fetched.
 * @retval HAL_RET_NO_RESOURCE  The FIFO is empty.
 *
 * @xclass
 */
msg_t mboxFetchX(void *ip, uint32_t fifo, uint32_t *msgp) {
  hal_mailbox_driver_c *self = (hal_mailbox_driver_c *)ip;

  chDbgCheck((self != NULL) && (msgp != NULL));
  chDbgAssert(self->state == HAL_DRV_STATE_READY, "not ready");

  return mailbox_lld_fetch(self, fifo, msgp);
}

/**
 * @brief       Returns the receive FIFOs holding messages.
 *
 * @param[in,out] ip            Pointer to a @p hal_mailbox_driver_c instance.
 * @return                      A bitmask, bit N is set if FIFO N holds at
 *                              least one message.
 *
 * @xclass
 */
uint32_t mboxGetPendingX(void *ip) {
  hal_mailbox_driver_c *self = (hal_mailbox_driver_c *)ip;

  chDbgCheck(self != NULL);
  chDbgAssert(self->state == HAL_DRV_STATE_READY, "not ready");

  return mailbox_lld_get_pending(self);
}

#if (MAILBOX_USE_SYNCHRONIZATION == TRUE) || defined (__DOXYGEN__)
/**
 * @brief       Synchronizes with messages in the receive FIFOs.
 * @details     Returns immediately if a receive FIFO already holds a message,
 *              otherwise waits for one. The FIFOs holding messages are then
 *              returned by @p mboxGetPendingX().
 * @note        This function can only be called by a single thread at time.
 *
 * @param[in,out] ip            Pointer to a @p hal_mailbox_driver_c instance.
 * @param[in]     timeout       Synchronization timeout.
 * @return                      The synchronization result.
 * @retval MSG_OK               If a receive FIFO holds a message.
 * @retval MSG_TIMEOUT          If synchronization timed out.
 * @retval MSG_RESET            If the driver has been stopped while waiting.
 *
 * @api
 */
msg_t mboxSynchronizeRX(void *ip, sysinterval_t timeout) {
  hal_mailbox_driver_c *self = (hal_mailbox_driver_c *)ip;
  msg_t msg;

  chDbgCheck(self != NULL);

  chSysLock();

  chDbgAssert(self->state == HAL_DRV_STATE_READY, "invalid state");

  msg = MSG_OK;
  while (mailbox_lld_get_pending(self) == 0U) {
    msg = chThdSuspendTimeoutS(&self->sync_rx, timeout);
    if (msg != MSG_OK) {
      break;
    }
  }

  chSysUnlock();

  return msg;
}
#endif /* MAILBOX_USE_SYNCHRONIZATION == TRUE */
/** @} */

#endif /* HAL_USE_MAILBOX == TRUE */

/** @} */
