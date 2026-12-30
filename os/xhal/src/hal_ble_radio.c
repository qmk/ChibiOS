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
 * @file        hal_ble_radio.c
 * @brief       Generated Bluetooth LE Radio Driver source.
 * @note        This is a generated file, do not edit directly.
 *
 * @addtogroup  HAL_BLE_RADIO
 * @{
 */

#include "hal.h"

#if (HAL_USE_BLE_RADIO == TRUE) || defined(__DOXYGEN__)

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
 * @brief       Radio Driver initialization.
 *
 * @init
 */
void bleradioInit(void) {

  ble_radio_lld_init();
}

/*===========================================================================*/
/* Module class "hal_ble_radio_driver_c" methods.                            */
/*===========================================================================*/

/**
 * @name        Methods implementations of hal_ble_radio_driver_c
 * @{
 */
/**
 * @brief       Implementation of object creation.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[out]    ip            Pointer to a @p hal_ble_radio_driver_c instance
 *                              to be initialized.
 * @param[in]     vmt           VMT pointer for the new object.
 * @return                      A new reference to the object.
 */
void *__bleradio_objinit_impl(void *ip, const void *vmt) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;

  /* Initialization of the ancestors-defined parts.*/
  __cbdrv_objinit_impl(self, vmt);

  /* Initialization code.*/
  self->operation = NULL;
  self->status    = BLE_RADIO_STATUS_DONE;
  self->sequence  = 0U;
#if BLE_RADIO_USE_SYNCHRONIZATION == TRUE
  self->thread    = NULL;
#endif

  return self;
}

/**
 * @brief       Implementation of object finalization.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c instance
 *                              to be disposed.
 */
void __bleradio_dispose_impl(void *ip) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;

  /* No finalization code.*/
  (void)self;

  /* Finalization of the ancestors-defined parts.*/
  __cbdrv_dispose_impl(self);
}

/**
 * @brief       Override of method @p __drv_start().
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c
 *                              instance.
 * @param[in]     config        Driver configuration or @p NULL.
 * @return                      The operation status.
 */
msg_t __bleradio_start_impl(void *ip, const void *config) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;
  msg_t msg;

  /* Without a configuration the low level driver uses its default one, not the
     first entry of the application table.*/
  self->config = __bleradio_setcfg_impl(self, config);
  if (self->config == NULL) {
    return HAL_RET_CONFIG_ERROR;
  }

  self->status = BLE_RADIO_STATUS_DONE;

  msg = ble_radio_lld_start(self);
  if (msg != HAL_RET_SUCCESS) {
    self->config = NULL;
  }

  return msg;
}

/**
 * @brief       Override of method @p __drv_stop().
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c
 *                              instance.
 * @param[in]     prevstate     Driver state when the stop was requested, it
 *                              allows the class to abort an operation in
 *                              progress.
 */
void __bleradio_stop_impl(void *ip, driver_state_t prevstate) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;

  /* An operation in progress is stopped, unless another context has done that
     since the state changed. No callback is invoked in the STOPPING state.*/
  (void)prevstate;
  bleradioStopOperation(self);

  ble_radio_lld_stop(self);
}

/**
 * @brief       Override of method @p __drv_set_cfg().
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c
 *                              instance.
 * @param[in]     config        New driver configuration.
 * @return                      The configuration pointer.
 */
const void *__bleradio_setcfg_impl(void *ip, const void *config) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;

  return (const void *)ble_radio_lld_setcfg(self,
                                        (const hal_ble_radio_config_t *)config);
}

/**
 * @brief       Override of method @p __drv_sel_cfg().
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c
 *                              instance.
 * @param[in]     cfgnum        Driver configuration number.
 * @return                      The configuration pointer.
 */
const void *__bleradio_selcfg_impl(void *ip, unsigned cfgnum) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;

  return (const void *)ble_radio_lld_selcfg(self, cfgnum);
}

/**
 * @brief       Override of method @p __cbdrv_on_cb_set().
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c
 *                              instance.
 * @param         cb            Callback function to be associated. Passing @p
 *                              NULL disables the existing callback, if any.
 */
void __bleradio_oncbset_impl(void *ip, drv_cb_t cb) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;

  ble_radio_lld_set_callback(self, cb);
}
/** @} */

/**
 * @brief       VMT structure of Bluetooth LE radio driver class.
 * @note        It is public because accessed by the inlined constructor.
 */
const struct hal_ble_radio_driver_vmt __hal_ble_radio_driver_vmt = {
  .dispose                  = __bleradio_dispose_impl,
  .start                    = __bleradio_start_impl,
  .stop                     = __bleradio_stop_impl,
  .setcfg                   = __bleradio_setcfg_impl,
  .selcfg                   = __bleradio_selcfg_impl,
  .oncbset                  = __bleradio_oncbset_impl
};

/**
 * @name        Regular methods of hal_ble_radio_driver_c
 * @{
 */
/**
 * @brief       Starts a radio operation.
 * @details     The start time can be up to 2^31 - 1 microseconds ahead. If it
 *              is less than @p BLE_RADIO_START_LEAD_TIME ahead, or in the
 *              past, then an operation that begins by sending can end with @p
 *              BLE_RADIO_STATUS_LATE, and one that begins by receiving uses
 *              what is left of its window.
 * @note        If it fails then no callback is invoked for this operation.
 * @note        The operation, the exchanges returned by the reply callback and
 *              their buffers are used in place. The operation must not change
 *              until it ends. An exchange must not change until the next call
 *              of the reply callback or the end of the operation.
 * @note        The callback of an operation can start the next one. If another
 *              context can start one too, for example after a stop, then the
 *              later call gets @p HAL_RET_INV_STATE.
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c
 *                              instance.
 * @param[in]     op            Operation to start.
 * @return                      The operation status, the result of the
 *                              exchanges is given by @p bleradioGetStatusX()
 *                              after the end.
 * @retval HAL_RET_SUCCESS      If the operation has been accepted.
 * @retval HAL_RET_INV_STATE    If an operation is active or the driver is
 *                              being stopped.
 * @retval HAL_RET_INV_ARG      If the modulation, the size of the frame, the
 *                              alignment of a buffer or the memory it is in is
 *                              not supported.
 * @retval HAL_RET_HW_FAILURE   If the radio does not respond.
 *
 * @iclass
 */
msg_t bleradioStartOperationI(void *ip, const ble_radio_operation_t *op) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;
  msg_t msg;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (op != NULL));
  chDbgCheck((op->first.tx != NULL) || (op->first.rx != NULL));
  chDbgCheck((op->first.tx == NULL) ||
               (op->first.tx_size ==
                (size_t)op->first.tx[1] + BLE_RADIO_FRAME_HEADER_SIZE));
  chDbgCheck((op->first.rx == NULL) ||
               ((op->first.rx_size >= BLE_RADIO_FRAME_HEADER_SIZE) &&
                (op->reply != NULL)));
  chDbgCheck((op->first.tx != NULL) || (op->window > 0U));
  chDbgCheck((op->channel < BLE_RADIO_CHANNELS) &&
               (op->crc_init <= 0xFFFFFFU));
  chDbgAssert((self->state == HAL_DRV_STATE_READY) ||
                (self->state == HAL_DRV_STATE_ACTIVE) ||
                (self->state == HAL_DRV_STATE_COMPLETE) ||
                (self->state == HAL_DRV_STATE_ERROR) ||
                (self->state == HAL_DRV_STATE_STOPPING),
                "not ready");

  /* Two contexts can try to start an operation. The other states are refused
     too, a thread could be stopping the driver.*/
  if ((self->state != HAL_DRV_STATE_READY) &&
      (self->state != HAL_DRV_STATE_COMPLETE) &&
      (self->state != HAL_DRV_STATE_ERROR)) {
    return HAL_RET_INV_STATE;
  }

  /* Limits of the low level driver.*/
  if (((op->phy != BLE_RADIO_PHY_LE_1M) &&
       ((BLE_RADIO_SUPPORTS_LE_2M != TRUE) ||
        (op->phy != BLE_RADIO_PHY_LE_2M))) ||
      ((op->first.tx != NULL) &&
       (op->first.tx_size >
        BLE_RADIO_FRAME_HEADER_SIZE + BLE_RADIO_MAX_PAYLOAD_SIZE)) ||
      ((((uintptr_t)op->first.tx | (uintptr_t)op->first.rx) %
        BLE_RADIO_BUFFERS_ALIGNMENT) != 0U)) {
    return HAL_RET_INV_ARG;
  }

  self->operation = op;
  self->sequence++;
  self->state     = HAL_DRV_STATE_ACTIVE;
  msg = ble_radio_lld_start_operation(self, op);
  if (msg != HAL_RET_SUCCESS) {
    self->operation = NULL;
    self->state     = HAL_DRV_STATE_READY;
  }

  return msg;
}

/**
 * @brief       Starts a radio operation.
 * @note        See @p bleradioStartOperationI().
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c
 *                              instance.
 * @param[in]     op            Operation to start.
 * @return                      The operation status.
 * @retval HAL_RET_SUCCESS      If the operation has been accepted.
 * @retval HAL_RET_INV_STATE    If an operation is active or the driver is
 *                              being stopped.
 * @retval HAL_RET_INV_ARG      If the modulation, the size of the frame, the
 *                              alignment of a buffer or the memory it is in is
 *                              not supported.
 * @retval HAL_RET_HW_FAILURE   If the radio does not respond.
 *
 * @api
 */
msg_t bleradioStartOperation(void *ip, const ble_radio_operation_t *op) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;
  msg_t msg;

  chSysLock();
  msg = bleradioStartOperationI(self, op);
  chSysUnlock();

  return msg;
}

/**
 * @brief       Stops the current operation, if any.
 * @details     A packet being sent can be cut. When the function returns the
 *              radio no longer uses the buffers of the operation, its status
 *              is @p BLE_RADIO_STATUS_STOPPED and no new callback is invoked
 *              for it.
 * @note        A callback that was interrupted by the caller, or that runs on
 *              another core, is not waited for. It can still read the buffers
 *              and change its own data, so these must not be reused before it
 *              has returned. A thread on the core that serves the radio
 *              interrupt never sees a running callback. The choice of a reply
 *              callback is ignored. The callback at the end of an operation
 *              can still start the next one after this function has returned:
 *              who stops the radio for good must change a state, under the
 *              lock, that this callback checks in the critical section in
 *              which it starts an operation.
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c
 *                              instance.
 *
 * @iclass
 */
void bleradioStopOperationI(void *ip) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  chDbgAssert((self->state == HAL_DRV_STATE_STOPPING) ||
                (self->state == HAL_DRV_STATE_READY) ||
                (self->state == HAL_DRV_STATE_ACTIVE) ||
                (self->state == HAL_DRV_STATE_COMPLETE) ||
                (self->state == HAL_DRV_STATE_ERROR),
                "invalid state");

  /* The state does not tell, an operation can still be in progress while the
     driver is being stopped.*/
  if (self->operation != NULL) {
    ble_radio_lld_stop_operation(self);
    self->operation = NULL;
    self->status    = BLE_RADIO_STATUS_STOPPED;
    self->sequence++;
    if (self->state == HAL_DRV_STATE_ACTIVE) {
      self->state   = HAL_DRV_STATE_READY;
    }
    _ble_radio_wakeup_i(self, MSG_RESET);
  }
}

/**
 * @brief       Stops the current operation, if any.
 * @note        See @p bleradioStopOperationI().
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c
 *                              instance.
 *
 * @api
 */
void bleradioStopOperation(void *ip) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;

  chSysLock();
  bleradioStopOperationI(self);
  chSchRescheduleS();
  chSysUnlock();
}

#if (BLE_RADIO_USE_SYNCHRONIZATION == TRUE) || defined (__DOXYGEN__)
/**
 * @brief       Waits for the end of the current operation.
 * @note        The driver callback can start another operation before the
 *              waiting thread runs, the status is then the one of the last
 *              operation that ended.
 * @note        Only one thread can wait.
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c
 *                              instance.
 * @param[in]     timeout       Synchronization timeout.
 * @return                      The synchronization result.
 * @retval MSG_OK               If the operation has ended, or none was active
 *                              at the time of the call. See @p
 *                              bleradioGetStatusX().
 * @retval MSG_TIMEOUT          If the operation has not ended in time.
 * @retval MSG_RESET            If the operation or the driver has been
 *                              stopped, or if the operation ended with a
 *                              hardware failure during the wait.
 *
 * @sclass
 */
msg_t bleradioSynchronizeS(void *ip, sysinterval_t timeout) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;

  chDbgCheckClassS();
  chDbgCheck(self != NULL);
  chDbgAssert(self->thread == NULL, "already waiting");

  if ((self->state == HAL_DRV_STATE_READY) ||
      (self->state == HAL_DRV_STATE_COMPLETE) ||
      (self->state == HAL_DRV_STATE_ERROR)) {
    return MSG_OK;
  }
  if (self->operation == NULL) {
    /* The driver is not started or its operation is already stopped. In the
       STOPPING state before that the thread waits for it.*/
    return MSG_RESET;
  }

  return chThdSuspendTimeoutS(&self->thread, timeout);
}

/**
 * @brief       Waits for the end of the current operation.
 * @note        The driver callback can start another operation before the
 *              waiting thread runs, the status is then the one of the last
 *              operation that ended.
 * @note        Only one thread can wait.
 *
 * @param[in,out] ip            Pointer to a @p hal_ble_radio_driver_c
 *                              instance.
 * @param[in]     timeout       Synchronization timeout.
 * @return                      The synchronization result.
 * @retval MSG_OK               If the operation has ended, or none was active
 *                              at the time of the call. See @p
 *                              bleradioGetStatusX().
 * @retval MSG_TIMEOUT          If the operation has not ended in time.
 * @retval MSG_RESET            If the operation or the driver has been
 *                              stopped, or if the operation ended with a
 *                              hardware failure during the wait.
 *
 * @api
 */
msg_t bleradioSynchronize(void *ip, sysinterval_t timeout) {
  hal_ble_radio_driver_c *self = (hal_ble_radio_driver_c *)ip;
  msg_t msg;

  chSysLock();
  msg = bleradioSynchronizeS(self, timeout);
  chSysUnlock();

  return msg;
}
#endif /* BLE_RADIO_USE_SYNCHRONIZATION == TRUE */
/** @} */

#endif /* HAL_USE_BLE_RADIO == TRUE */

/** @} */
