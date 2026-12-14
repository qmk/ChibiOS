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
 * @file        hal_usb.c
 * @brief       Generated USB Driver source.
 * @note        This is a generated file, do not edit directly.
 *
 * @addtogroup  HAL_USB
 * @{
 */

#include "string.h"
#include "hal.h"

#if (HAL_USE_USB == TRUE) || defined(__DOXYGEN__)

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

static uint16_t get_hword(const uint8_t *p) {
  uint16_t hw;

  hw  = (uint16_t)*p++;
  hw |= (uint16_t)*p << 8U;

  return hw;
}

static bool usbbnd_if_conflict(const hal_usb_service_info_t *ap,
                               const hal_usb_service_info_t *bp) {
  unsigned abase, alimit, bbase, blimit;

  if ((ap->if_count == 0U) || (bp->if_count == 0U)) {
    return false;
  }

  abase  = (unsigned)ap->if_base;
  alimit = abase + (unsigned)ap->if_count;
  bbase  = (unsigned)bp->if_base;
  blimit = bbase + (unsigned)bp->if_count;

  return (abase < blimit) && (bbase < alimit);
}

/**
 * @brief       Returns the service owning an interface, @p NULL if none.
 *
 */
static hal_usb_service_c *usbbnd_get_if_owner(hal_usb_binder_c *binderp,
                                              uint8_t ifn) {
  hal_usb_service_c *servicep;

  for (servicep = binderp->services; servicep != NULL;
       servicep = servicep->next) {
    if (usbServiceOwnsInterfaceX(servicep, ifn)) {
      return servicep;
    }
  }

  return NULL;
}

/**
 * @brief       Returns the service owning an endpoint direction, @p NULL if
 *              none.
 *
 */
static hal_usb_service_c *usbbnd_get_ep_owner(hal_usb_binder_c *binderp,
                                              usbep_t ep, bool in) {
  hal_usb_service_c *servicep;

  for (servicep = binderp->services; servicep != NULL;
       servicep = servicep->next) {
    if (in ? usbServiceOwnsInEndpointX(servicep, ep) :
             usbServiceOwnsOutEndpointX(servicep, ep)) {
      return servicep;
    }
  }

  return NULL;
}

static bool usbbnd_service_conflict(const hal_usb_service_info_t *ap,
                                    const hal_usb_service_info_t *bp) {

  if (usbbnd_if_conflict(ap, bp)) {
    return true;
  }

  /* The driver keeps one configuration per endpoint number, the directions
     are not owned separately.*/
  return ((ap->in_ep_mask | ap->out_ep_mask) &
          (bp->in_ep_mask | bp->out_ep_mask)) != 0U;
}

/**
 * @brief       Posts cached USB events unless a hardware failure is latched.
 *
 * @param[in,out] usbp          USB driver instance.
 * @param[in]     flags         Event flags to be posted.
 *
 * @iclass
 */
static void usb_post_events_i(hal_usb_driver_c *usbp, usbeventflags_t flags) {

  chDbgCheckClassI();

  if (usbp->state != USB_ERROR) {
    usbp->events |= flags;
  }
}

/**
 * @brief       Delivers a pending unconfigure notification to the services.
 * @details     The notification is delivered once, only if the services are
 *              configured and not yet unconfigured or reset.
 *
 * @param[in,out] usbp          USB driver instance.
 *
 * @iclass
 */
static void usb_unconfigure_services_i(hal_usb_driver_c *usbp) {

  chDbgCheckClassI();

  if (usbp->svcconfigured) {
    usbp->svcconfigured = false;
    if (usbp->binder != NULL) {
      usbBinderUnconfigureI(usbp->binder);
    }
  }
}

/**
 * @brief       Leaves the configured state.
 * @details     The endpoints are disabled and the services unconfigured. On a
 *              hardware failure the driver stays in @p USB_ERROR.
 *
 * @param[in,out] usbp          USB driver instance.
 *
 * @iclass
 */
static void usb_unconfigure_device_i(hal_usb_driver_c *usbp) {

  chDbgCheckClassI();

  usbDisableEndpointsI(usbp);
  usb_unconfigure_services_i(usbp);
  if (usbp->state != USB_ERROR) {
    usbp->configuration = 0U;
    usbp->state = USB_SELECTED;
    usb_post_events_i(usbp, USB_FLAGS_UNCONFIGURED);
  }
}

/**
 * @brief       Resets the setup state machine.
 * @note        Invoked under lock, a higher priority USB handler can preempt
 *              the caller and update the other busy bits.
 *
 * @param[in,out] usbp          USB driver instance.
 *
 * @iclass
 */
static void setup_reset_i(hal_usb_driver_c *usbp) {

  chDbgCheckClassI();

  usbp->receiving &= ~1U;
  usbp->transmitting &= ~1U;
  usbp->ep0n = 0U;
  usbp->ep0endcb = NULL;
  usbp->ep0state = USB_EP0_STP_WAITING;
}

/**
 * @brief       Sets the setup state machine in error state.
 * @note        Invoked under lock, a higher priority USB handler can preempt
 *              the caller and update the other busy bits.
 *
 * @param[in,out] usbp          USB driver instance.
 *
 * @iclass
 */
static void setup_error_i(hal_usb_driver_c *usbp) {

  chDbgCheckClassI();

  usb_lld_stall_in(usbp, 0U);
  usb_lld_stall_out(usbp, 0U);
  usb_post_events_i(usbp, USB_FLAGS_STALLED);
  usbp->receiving &= ~1U;
  usbp->transmitting &= ~1U;
  usbp->ep0n = 0U;
  usbp->ep0endcb = NULL;
  usbp->ep0state = USB_EP0_ERROR;
}

static void ep0_resume_waiter_i(hal_usb_driver_c *usbp, msg_t msg) {

  chThdResumeI(&usbp->ep0thread, msg);
}

static void ep0_signal_reset_i(hal_usb_driver_c *usbp) {

  usbp->ep0setup = 0U;
  usbp->ep0reset = 1U;
  usbp->ep0endcb = NULL;
  usbp->ep0seq++;
  ep0_resume_waiter_i(usbp, MSG_RESET);
}

static void ep0_signal_setup_i(hal_usb_driver_c *usbp, msg_t msg) {

  usbp->ep0setup = 1U;
  usbp->ep0reset = 0U;
  usbp->ep0endcb = NULL;
  usbp->ep0seq++;
  ep0_resume_waiter_i(usbp, msg);
}

static void ep0_take_request_i(hal_usb_driver_c *usbp) {

  memcpy(usbp->ep0req, usbp->setup, sizeof (usbp->ep0req));
  usbp->ep0rseq = usbp->ep0seq;
}

static bool ep0_is_current_i(hal_usb_driver_c *usbp) {

  if ((usbp->state == HAL_DRV_STATE_UNINIT) ||
      (usbp->state == HAL_DRV_STATE_STOP) ||
      (usbp->state == HAL_DRV_STATE_STARTING) ||
      (usbp->state == HAL_DRV_STATE_STOPPING) ||
      (usbp->state == USB_ERROR)) {
    return false;
  }

  return usbp->ep0rseq == usbp->ep0seq;
}

/**
 * @brief       Checks a request without a data stage before its effects are
 *              applied.
 * @details     The request must still be the current one and must not announce
 *              a data stage. A current request with a non-zero @p wLength is
 *              refused here, endpoint zero is stalled: the acknowledge would
 *              refuse it too, but after the effects.
 *
 * @param[in,out] usbp          USB driver instance.
 * @return                      The request status.
 * @retval false                The request has been replaced or refused, its
 *                              effects must not be applied.
 * @retval true                 The effects of the request can be applied.
 *
 * @iclass
 */
static bool ep0_accept_no_data_i(hal_usb_driver_c *usbp) {

  chDbgCheckClassI();

  if (!ep0_is_current_i(usbp)) {
    return false;
  }
  if (get_hword(&usbp->ep0req[6]) != 0U) {
    setup_error_i(usbp);
    return false;
  }

  return true;
}

static void set_address(hal_usb_driver_c *usbp) {

  chSysLockFromISR();
  /* Bus events must not undo the lifecycle transition made by drvStop().*/
  if ((usbp->state == HAL_DRV_STATE_READY) || (usbp->state == USB_SELECTED)) {
#if USB_SET_ADDRESS_MODE == USB_LATE_SET_ADDRESS
    usbp->address = usbp->ep0req[2];
    usb_lld_set_address(usbp);
#endif
    /* Address zero is the default state.*/
    usbp->state = (usbp->address != 0U) ? USB_SELECTED : HAL_DRV_STATE_READY;
    usb_post_events_i(usbp, USB_FLAGS_ADDRESS);
  }
  chSysUnlockFromISR();
}

static void set_test_mode(hal_usb_driver_c *usbp) {

  chSysLockFromISR();
  /* The request is the one whose status stage has just completed, a SETUP
     or a reset would have removed this callback. A stop removes it too, but
     after the state has changed: the driver is not accessed for a request
     that a stop in progress has replaced.*/
  if (ep0_is_current_i(usbp)) {
    usb_lld_set_test_mode(usbp, usbp->ep0req[5]);
  }
  chSysUnlockFromISR();
}

static msg_t ep0_reply_or_ack(hal_usb_driver_c *usbp, const uint8_t *buf,
                              size_t n) {
  msg_t msg;
  size_t max;

  chSysLock();
  if (usbp->state == USB_ERROR) {
    chSysUnlock();
    return HAL_RET_HW_FAILURE;
  }
  if ((usbp->state == HAL_DRV_STATE_STOP) ||
      (usbp->state == HAL_DRV_STATE_STOPPING) ||
      (usbp->ep0rseq != usbp->ep0seq)) {
    chSysUnlock();
    return MSG_RESET;
  }

  max = (size_t)get_hword(&usbp->ep0req[6]);
  if (n > max) {
    n = max;
  }

  usbp->ep0next = (uint8_t *)buf;
  usbp->ep0n = n;
  if (n != 0U) {
    usbp->ep0state = USB_EP0_IN_TX;
    usbStartTransmitI(usbp, 0U, buf, n);
  }
  else if (max != 0U) {
    /* Empty reply to a request with a data stage, a zero size packet is
       the data stage.*/
    usbp->ep0state = USB_EP0_IN_WAITING_TX0;
    usbStartTransmitI(usbp, 0U, NULL, 0U);
  }
  else {
    /* No data stage, the status stage is an IN transaction.*/
    usbp->ep0state = USB_EP0_IN_SENDING_STS;
    usbStartTransmitI(usbp, 0U, NULL, 0U);
  }

  msg = chThdSuspendTimeoutS(&usbp->ep0thread, TIME_INFINITE);
  /* The wakeup records completion or abort. A later SETUP cannot undo a
     completed status stage, even if this thread has not run in between.*/
  chSysUnlock();

  return msg;
}

static msg_t ep0_receive_or_status(hal_usb_driver_c *usbp, uint8_t *buf,
                                   size_t n) {
  msg_t msg;
  size_t max;

  chSysLock();
  if (usbp->state == USB_ERROR) {
    chSysUnlock();
    return HAL_RET_HW_FAILURE;
  }
  if ((usbp->state == HAL_DRV_STATE_STOP) ||
      (usbp->state == HAL_DRV_STATE_STOPPING) ||
      (usbp->ep0rseq != usbp->ep0seq)) {
    chSysUnlock();
    return MSG_RESET;
  }

  max = (size_t)get_hword(&usbp->ep0req[6]);
  if (n < max) {
    /* The host would send more than the buffer holds.*/
    setup_error_i(usbp);
    chSysUnlock();
    return MSG_RESET;
  }
  n = max;

  usbp->ep0next = buf;
  usbp->ep0n = n;
  if (n != 0U) {
    usbp->ep0state = USB_EP0_OUT_RX;
    usbStartReceiveI(usbp, 0U, buf, n);
  }
  else {
    usbp->ep0state = USB_EP0_IN_SENDING_STS;
    usbStartTransmitI(usbp, 0U, NULL, 0U);
  }

  msg = chThdSuspendTimeoutS(&usbp->ep0thread, TIME_INFINITE);
  /* Preserve the result delivered before any subsequent SETUP or reset.*/
  chSysUnlock();

  return msg;
}

static const uint8_t zero_status[] = {0x00U, 0x00U};
static const uint8_t active_status[] = {0x00U, 0x00U};
static const uint8_t halted_status[] = {0x01U, 0x00U};

/*===========================================================================*/
/* Module exported functions.                                                */
/*===========================================================================*/

/**
 * @brief       Binds a USB service to a USB binder.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 * @param[in]     binderp       Binder owning the service.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbServiceBind(void *ip, hal_usb_binder_c *binderp) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;
  msg_t msg;

  chDbgCheck((self != NULL) && (binderp != NULL));
  chDbgAssert(self->binder == NULL, "already bound");

  self->binder = (struct hal_usb_binder *)binderp;
  msg = usbServiceOnBind(self, (struct hal_usb_binder *)binderp);
  if (msg != HAL_RET_SUCCESS) {
    self->binder = NULL;
  }

  return msg;
}

/**
 * @brief       Unbinds a USB service from its binder.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 *
 * @api
 */
void usbServiceUnbind(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  chDbgCheck(self != NULL);

  usbServiceOnUnbind(self);
  self->binder = NULL;
}

/**
 * @brief       Notifies a USB service of a reset event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 *
 * @iclass
 */
void usbServiceResetI(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbServiceOnResetI(self);
}

/**
 * @brief       Notifies a USB service of a configuration event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 *
 * @iclass
 */
void usbServiceConfigureI(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbServiceOnConfigureI(self);
}

/**
 * @brief       Notifies a USB service of an unconfigure event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 *
 * @iclass
 */
void usbServiceUnconfigureI(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbServiceOnUnconfigureI(self);
}

/**
 * @brief       Notifies a USB service of a suspend event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 *
 * @iclass
 */
void usbServiceSuspendI(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbServiceOnSuspendI(self);
}

/**
 * @brief       Notifies a USB service of a wake-up event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 *
 * @iclass
 */
void usbServiceWakeupI(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbServiceOnWakeupI(self);
}

/**
 * @brief       Notifies a USB service of a start-of-frame event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 *
 * @iclass
 */
void usbServiceSOFI(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbServiceOnSOFI(self);
}

/**
 * @brief       Notifies a USB service of an IN endpoint event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 * @param[in]     ep            Endpoint number.
 *
 * @iclass
 */
void usbServiceInI(void *ip, usbep_t ep) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));
  usbServiceOnInI(self, ep);
}

/**
 * @brief       Notifies a USB service of an OUT endpoint event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 * @param[in]     ep            Endpoint number.
 *
 * @iclass
 */
void usbServiceOutI(void *ip, usbep_t ep) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));
  usbServiceOnOutI(self, ep);
}

/**
 * @brief       Dispatches an endpoint-zero request to a USB service.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 * @param[out]    handledp      Handled flag.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbServiceSetup(void *ip, bool *handledp) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  chDbgCheck((self != NULL) && (handledp != NULL));

  return usbServiceOnSetup(self, handledp);
}

/**
 * @brief       Binds a USB binder to a USB driver.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     usbp          USB driver instance.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbBinderBind(void *ip, hal_usb_driver_c *usbp) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;
  msg_t msg;

  chDbgCheck((self != NULL) && (usbp != NULL));
  chDbgAssert(self->usbp == NULL, "already bound");

  self->usbp = usbp;
  msg = usbBinderOnBind(self, usbp);
  if (msg != HAL_RET_SUCCESS) {
    self->usbp = NULL;
    return msg;
  }

  for (servicep = self->services; servicep != NULL; servicep = servicep->next) {
    msg = usbServiceBind(servicep, self);
    if (msg != HAL_RET_SUCCESS) {
      hal_usb_service_c *sp;

      for (sp = self->services; sp != servicep; sp = sp->next) {
        usbServiceUnbind(sp);
      }
      usbBinderOnUnbind(self);
      self->usbp = NULL;
      return msg;
    }
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief       Unbinds a USB binder from its USB driver.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 *
 * @api
 */
void usbBinderUnbind(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;

  chDbgCheck(self != NULL);

  for (servicep = self->services; servicep != NULL; servicep = servicep->next) {
    if (usbServiceGetBinderX(servicep) == self) {
      usbServiceUnbind(servicep);
    }
  }

  usbBinderOnUnbind(self);
  self->usbp = NULL;
}

/**
 * @brief       Registers a USB service on a binder.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     servicep      Service to be registered.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbBinderRegisterService(void *ip, hal_usb_service_c *servicep) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *sp;

  chDbgCheck((self != NULL) && (servicep != NULL));
  chDbgAssert(self->usbp == NULL, "registration while bound");
  chDbgAssert(usbServiceGetBinderX(servicep) == NULL, "service already bound");
  chDbgAssert((servicep->next == NULL) && (servicep->prev == NULL),
                "service already linked");
  chDbgAssert(usbServiceGetInfoX(servicep) != NULL, "missing service info");
  /* Only endpoints 1 to USB_MAX_ENDPOINTS can be owned.*/
  chDbgAssert(((usbServiceGetInfoX(servicep)->in_ep_mask |
                usbServiceGetInfoX(servicep)->out_ep_mask) &
               ~((2U << (unsigned)USB_MAX_ENDPOINTS) - 2U)) == 0U,
              "invalid endpoints in service info");

  for (sp = self->services; sp != NULL; sp = sp->next) {
    chDbgAssert(sp != servicep, "service already registered");
    if (usbbnd_service_conflict(usbServiceGetInfoX(servicep),
                                usbServiceGetInfoX(sp))) {
      return HAL_RET_INV_STATE;
    }
  }

  servicep->prev = self->service_last;
  servicep->next = NULL;
  if (self->service_last != NULL) {
    self->service_last->next = servicep;
  }
  else {
    self->services = servicep;
  }
  self->service_last = servicep;
  self->services_num++;

  return HAL_RET_SUCCESS;
}

/**
 * @brief       Unregisters a USB service from a binder.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     servicep      Service to be unregistered.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbBinderUnregisterService(void *ip, hal_usb_service_c *servicep) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *sp;

  chDbgCheck((self != NULL) && (servicep != NULL));
  chDbgAssert(self->usbp == NULL, "unregistration while bound");

  for (sp = self->services; sp != NULL; sp = sp->next) {
    if (sp == servicep) {
      break;
    }
  }
  if (sp == NULL) {
    return HAL_RET_INV_STATE;
  }

  if (servicep->prev != NULL) {
    servicep->prev->next = servicep->next;
  }
  else {
    self->services = servicep->next;
  }
  if (servicep->next != NULL) {
    servicep->next->prev = servicep->prev;
  }
  else {
    self->service_last = servicep->prev;
  }
  servicep->next = NULL;
  servicep->prev = NULL;
  self->services_num--;

  return HAL_RET_SUCCESS;
}

/**
 * @brief       Returns the next registered service.
 *
 * @param[in]     ip            Pointer to a @p hal_usb_service_c instance.
 * @return                      Pointer to the next service or @p NULL.
 *
 * @xclass
 */
hal_usb_service_c *usbBinderGetNextServiceX(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  chDbgCheck(self != NULL);

  return self->next;
}

/**
 * @brief       Requests a descriptor from a USB binder.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     dtype         Descriptor type.
 * @param[in]     dindex        Descriptor index.
 * @param[in]     lang          Language identifier.
 * @return                      Descriptor lookup result.
 *
 * @api
 */
const usb_descriptor_t *usbBinderGetDescriptor(void *ip, uint8_t dtype,
                                               uint8_t dindex, uint16_t lang) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  chDbgCheck(self != NULL);

  return usbBinderOnGetDescriptor(self, dtype, dindex, lang);
}

/**
 * @brief       Notifies a USB binder of a reset event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 *
 * @iclass
 */
void usbBinderResetI(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbBinderOnResetI(self);
}

/**
 * @brief       Notifies a USB binder of a configuration event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 *
 * @iclass
 */
void usbBinderConfigureI(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbBinderOnConfigureI(self);
}

/**
 * @brief       Notifies a USB binder of an unconfigure event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 *
 * @iclass
 */
void usbBinderUnconfigureI(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbBinderOnUnconfigureI(self);
}

/**
 * @brief       Notifies a USB binder of a suspend event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 *
 * @iclass
 */
void usbBinderSuspendI(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbBinderOnSuspendI(self);
}

/**
 * @brief       Notifies a USB binder of a wake-up event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 *
 * @iclass
 */
void usbBinderWakeupI(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbBinderOnWakeupI(self);
}

/**
 * @brief       Notifies a USB binder of a start-of-frame event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 *
 * @iclass
 */
void usbBinderSOFI(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  usbBinderOnSOFI(self);
}

/**
 * @brief       Notifies a USB binder of an IN endpoint event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     ep            Endpoint number.
 *
 * @iclass
 */
void usbBinderInI(void *ip, usbep_t ep) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));
  usbBinderOnInI(self, ep);
}

/**
 * @brief       Notifies a USB binder of an OUT endpoint event.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     ep            Endpoint number.
 *
 * @iclass
 */
void usbBinderOutI(void *ip, usbep_t ep) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));
  usbBinderOnOutI(self, ep);
}

/**
 * @brief       Offers a host endpoint halt clear to the endpoint owner.
 * @details     Invoked by the endpoint-zero worker on a
 *              CLEAR_FEATURE(ENDPOINT_HALT) request, before the halt is
 *              cleared.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     ep            Endpoint number.
 * @param[in]     in            @p true for the IN direction.
 * @return                      @p true if the owning service keeps the
 *                              endpoint halted.
 *
 * @iclass
 */
bool usbBinderClearHaltI(void *ip, usbep_t ep, bool in) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));

  servicep = usbbnd_get_ep_owner(self, ep, in);
  if (servicep == NULL) {
    return false;
  }

  return usbServiceOnClearHaltI(servicep, ep, in);
}

/**
 * @brief       Notifies the endpoint owner of a host endpoint halt clear.
 * @details     Invoked by the endpoint-zero worker after clearing the halt on
 *              a CLEAR_FEATURE(ENDPOINT_HALT) request.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     ep            Endpoint number.
 * @param[in]     in            @p true for the IN direction.
 *
 * @iclass
 */
void usbBinderHaltClearedI(void *ip, usbep_t ep, bool in) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));

  servicep = usbbnd_get_ep_owner(self, ep, in);
  if (servicep != NULL) {
    usbServiceOnHaltClearedI(servicep, ep, in);
  }
}

/**
 * @brief       Dispatches an endpoint-zero request through a USB binder.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[out]    handledp      Handled flag.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbBinderSetup(void *ip, bool *handledp) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  chDbgCheck((self != NULL) && (handledp != NULL));

  return usbBinderOnSetup(self, handledp);
}

/**
 * @brief       USB Driver initialization.
 *
 * @init
 */
void usbInit(void) {

  usb_lld_init();
}

/**
 * @brief       Latches a runtime USB hardware failure.
 * @details     The LLD must first disconnect the device and mask hardware
 *              interrupts. This helper releases waiters and posts the error
 *              event; it does not call service or endpoint callbacks.
 *
 * @param[in,out] usbp          USB driver instance.
 *
 * @iclass
 */
void _usb_error_i(hal_usb_driver_c *usbp) {

#if USB_USE_SYNCHRONIZATION == TRUE
  unsigned i;
#endif

  chDbgCheckClassI();
  if (usbp->state == USB_ERROR) {
    return;
  }
  usbp->state = USB_ERROR;
  usbp->transmitting = 0U;
  usbp->receiving = 0U;
  usbp->configuration = 0U;
  usbp->ep0n = 0U;
  usbp->ep0next = NULL;
  usbp->ep0endcb = NULL;
  usbp->ep0state = USB_EP0_ERROR;
  usbp->ep0setup = 0U;
  usbp->ep0reset = 0U;
  usbp->ep0seq++;
  chThdResumeI(&usbp->ep0thread, HAL_RET_HW_FAILURE);
#if USB_USE_SYNCHRONIZATION == TRUE
  for (i = 0U; i <= (unsigned)USB_MAX_ENDPOINTS; i++) {
    if (usbp->epc[i] != NULL) {
      if (usbp->epc[i]->in_state != NULL) {
        chThdResumeI(&usbp->epc[i]->in_state->thread, HAL_RET_HW_FAILURE);
      }
      if (usbp->epc[i]->out_state != NULL) {
        chThdResumeI(&usbp->epc[i]->out_state->thread, HAL_RET_HW_FAILURE);
      }
    }
  }
#endif
  usbp->events |= USB_FLAGS_HW_FAILURE;
}

/**
 * @brief       Common USB reset handler invoked by the LLD.
 *
 * @param[in,out] usbp          USB driver instance.
 *
 * @notapi
 */
void _usb_reset(hal_usb_driver_c *usbp) {
  unsigned i;

  /* Bus events must not undo the lifecycle transition made by drvStop().*/
  if ((usbp->state == HAL_DRV_STATE_STOPPING) || (usbp->state == USB_ERROR)) {
    return;
  }
  usbp->state         = HAL_DRV_STATE_READY;
  usbp->status        = 0U;
  usbp->address       = 0U;
  usbp->configuration = 0U;
  usbp->ep0n          = 0U;
  usbp->transmitting  = 0U;
  usbp->receiving     = 0U;
  for (i = 0U; i <= (unsigned)USB_MAX_ENDPOINTS; i++) {
#if USB_USE_SYNCHRONIZATION == TRUE
    if (usbp->epc[i] != NULL) {
      chSysLockFromISR();
      if (usbp->epc[i]->in_state != NULL) {
        chThdResumeI(&usbp->epc[i]->in_state->thread, MSG_RESET);
      }
      if (usbp->epc[i]->out_state != NULL) {
        chThdResumeI(&usbp->epc[i]->out_state->thread, MSG_RESET);
      }
      chSysUnlockFromISR();
    }
#endif
    usbp->epc[i] = NULL;
  }

    usbp->ep0state = USB_EP0_STP_WAITING;
    usbp->ep0setup = 0U;
    usbp->ep0reset = 0U;
    usb_lld_reset(usbp);
    if (usbp->state == USB_ERROR) {
      return;
    }
    chSysLockFromISR();
    /* For the services a reset is also an unconfigure notification.*/
    usbp->svcconfigured = false;
    if (usbp->binder != NULL) {
      usbBinderResetI(usbp->binder);
    }
    ep0_signal_reset_i(usbp);
    chSysUnlockFromISR();
    _usb_isr_invoke_event_cb(usbp, USB_FLAGS_RESET);
}

/**
 * @brief       Common USB suspend handler invoked by the LLD.
 *
 * @param[in,out] usbp          USB driver instance.
 *
 * @notapi
 */
void _usb_suspend(hal_usb_driver_c *usbp) {

  if ((usbp->state != HAL_DRV_STATE_STOPPING) &&
      (usbp->state != USB_SUSPENDED) && (usbp->state != USB_ERROR)) {
#if USB_USE_SYNCHRONIZATION == TRUE
    unsigned i;
#endif

    usbp->saved_state = usbp->state;
    usbp->state = USB_SUSPENDED;
    _usb_isr_invoke_event_cb(usbp, USB_FLAGS_SUSPEND);
    usbp->transmitting = 0U;
    usbp->receiving = 0U;
#if USB_USE_SYNCHRONIZATION == TRUE
    for (i = 0U; i <= (unsigned)USB_MAX_ENDPOINTS; i++) {
      if (usbp->epc[i] != NULL) {
        chSysLockFromISR();
        if (usbp->epc[i]->in_state != NULL) {
          chThdResumeI(&usbp->epc[i]->in_state->thread, MSG_RESET);
        }
        if (usbp->epc[i]->out_state != NULL) {
          chThdResumeI(&usbp->epc[i]->out_state->thread, MSG_RESET);
        }
        chSysUnlockFromISR();
      }
    }
#endif
    chSysLockFromISR();
    if (usbp->binder != NULL) {
      usbBinderSuspendI(usbp->binder);
    }
    ep0_signal_reset_i(usbp);
    chSysUnlockFromISR();
  }
}

/**
 * @brief       Common USB wake-up handler invoked by the LLD.
 *
 * @param[in,out] usbp          USB driver instance.
 *
 * @notapi
 */
void _usb_wakeup(hal_usb_driver_c *usbp) {

  if (usbp->state == USB_SUSPENDED) {
    usbp->state = usbp->saved_state;
    chSysLockFromISR();
    if (usbp->binder != NULL) {
      usbBinderWakeupI(usbp->binder);
    }
    chSysUnlockFromISR();
    _usb_isr_invoke_event_cb(usbp, USB_FLAGS_WAKEUP);
  }
}

/**
 * @brief       Common endpoint-zero SETUP handler invoked by the LLD.
 *
 * @param[in,out] usbp          USB driver instance.
 * @param[in]     ep            Endpoint number.
 *
 * @notapi
 */
void _usb_ep0setup(hal_usb_driver_c *usbp, usbep_t ep) {
  msg_t msg = MSG_OK;

  chDbgAssert(ep == 0U, "EP not zero");

  chSysLockFromISR();
  if ((usbp->state == HAL_DRV_STATE_STARTING) ||
      (usbp->state == HAL_DRV_STATE_STOPPING)) {
    chSysUnlockFromISR();
    return;
  }
  if (usbp->ep0state != USB_EP0_STP_WAITING) {
    setup_reset_i(usbp);
    msg = MSG_RESET;
  }
  usbReadSetupI(usbp, 0U, usbp->setup);
  ep0_signal_setup_i(usbp, msg);
  chSysUnlockFromISR();
}

/**
 * @brief       Common endpoint-zero IN handler invoked by the LLD.
 *
 * @param[in,out] usbp          USB driver instance.
 * @param[in]     ep            Endpoint number.
 *
 * @notapi
 */
void _usb_ep0in(hal_usb_driver_c *usbp, usbep_t ep) {
  size_t max;

  chDbgAssert(ep == 0U, "EP not zero");

  switch (usbp->ep0state) {
  case USB_EP0_IN_TX:
    max = (size_t)get_hword(&usbp->ep0req[6]);
    if ((usbp->ep0n < max) &&
        ((usbp->ep0n % usbp->epc[0]->in_maxsize) == 0U)) {
      chSysLockFromISR();
      usbStartTransmitI(usbp, 0U, NULL, 0U);
      chSysUnlockFromISR();
      usbp->ep0state = USB_EP0_IN_WAITING_TX0;
      return;
    }
    /* Falls through. */
  case USB_EP0_IN_WAITING_TX0:
    usbp->ep0state = USB_EP0_OUT_WAITING_STS;
    chSysLockFromISR();
    usbStartReceiveI(usbp, 0U, NULL, 0U);
    chSysUnlockFromISR();
    return;
  case USB_EP0_IN_SENDING_STS:
    if (usbp->ep0endcb != NULL) {
      usbp->ep0endcb(usbp);
    }
    chSysLockFromISR();
    setup_reset_i(usbp);
    ep0_resume_waiter_i(usbp, MSG_OK);
    chSysUnlockFromISR();
    return;
  case USB_EP0_OUT_WAITING_STS:
    return;
  case USB_EP0_ERROR:
    chSysLockFromISR();
    setup_error_i(usbp);
    ep0_signal_reset_i(usbp);
    chSysUnlockFromISR();
    return;
  default:
    chDbgAssert(false, "EP0 state machine error");
  }
}

/**
 * @brief       Common endpoint-zero OUT handler invoked by the LLD.
 *
 * @param[in,out] usbp          USB driver instance.
 * @param[in]     ep            Endpoint number.
 *
 * @notapi
 */
void _usb_ep0out(hal_usb_driver_c *usbp, usbep_t ep) {

  chDbgAssert(ep == 0U, "EP not zero");

  switch (usbp->ep0state) {
  case USB_EP0_OUT_RX:
    if (usbGetReceiveTransactionSizeX(usbp, 0U) != usbp->ep0n) {
      /* The data stage ended on a short packet, before the size announced
         by the request was received. The request is not acknowledged.*/
      chSysLockFromISR();
      setup_error_i(usbp);
      ep0_resume_waiter_i(usbp, MSG_RESET);
      chSysUnlockFromISR();
      return;
    }
    usbp->ep0state = USB_EP0_IN_SENDING_STS;
    chSysLockFromISR();
    usbStartTransmitI(usbp, 0U, NULL, 0U);
    chSysUnlockFromISR();
    return;
  case USB_EP0_OUT_WAITING_STS:
    /* A status stage carrying data is accepted as a zero size one.*/
    if (usbp->ep0endcb != NULL) {
      usbp->ep0endcb(usbp);
    }
    chSysLockFromISR();
    setup_reset_i(usbp);
    ep0_resume_waiter_i(usbp, MSG_OK);
    chSysUnlockFromISR();
    return;
  case USB_EP0_IN_TX:
    return;
  case USB_EP0_ERROR:
    chSysLockFromISR();
    setup_error_i(usbp);
    ep0_signal_reset_i(usbp);
    chSysUnlockFromISR();
    return;
  default:
    chDbgAssert(false, "EP0 state machine error");
  }
}

/*===========================================================================*/
/* Module class "hal_usb_service_c" methods.                                 */
/*===========================================================================*/

/**
 * @name        Methods implementations of hal_usb_service_c
 * @{
 */
/**
 * @brief       Implementation of object creation.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[out]    ip            Pointer to a @p hal_usb_service_c instance to
 *                              be initialized.
 * @param[in]     vmt           VMT pointer for the new object.
 * @return                      A new reference to the object.
 */
void *__usbsvc_objinit_impl(void *ip, const void *vmt) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  /* Initialization of the ancestors-defined parts.*/
  __bo_objinit_impl(self, vmt);

  /* Initialization code.*/
  self->binder = NULL;
  self->info   = NULL;
  self->arg    = NULL;
  self->next   = NULL;
  self->prev   = NULL;

  return self;
}

/**
 * @brief       Implementation of object finalization.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance to
 *                              be disposed.
 */
void __usbsvc_dispose_impl(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  /* No finalization code.*/
  (void)self;

  /* Finalization of the ancestors-defined parts.*/
  __bo_dispose_impl(self);
}

/**
 * @brief       Implementation of method @p usbServiceOnBind().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 * @param[in]     binderp       Binder owning the service.
 * @return                      The operation status.
 */
msg_t __usbsvc_bind_impl(void *ip, struct hal_usb_binder *binderp) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
  (void)binderp;

  return HAL_RET_SUCCESS;
}

/**
 * @brief       Implementation of method @p usbServiceOnUnbind().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 */
void __usbsvc_unbind_impl(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
}

/**
 * @brief       Implementation of method @p usbServiceOnResetI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 */
void __usbsvc_reset_impl(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
}

/**
 * @brief       Implementation of method @p usbServiceOnConfigureI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 */
void __usbsvc_configure_impl(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
}

/**
 * @brief       Implementation of method @p usbServiceOnUnconfigureI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 */
void __usbsvc_unconfigure_impl(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
}

/**
 * @brief       Implementation of method @p usbServiceOnSuspendI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 */
void __usbsvc_suspend_impl(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
}

/**
 * @brief       Implementation of method @p usbServiceOnWakeupI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 */
void __usbsvc_wakeup_impl(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
}

/**
 * @brief       Implementation of method @p usbServiceOnSOFI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 */
void __usbsvc_sof_impl(void *ip) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
}

/**
 * @brief       Implementation of method @p usbServiceOnInI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 * @param[in]     ep            Endpoint number.
 */
void __usbsvc_in_impl(void *ip, usbep_t ep) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
  (void)ep;
}

/**
 * @brief       Implementation of method @p usbServiceOnOutI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 * @param[in]     ep            Endpoint number.
 */
void __usbsvc_out_impl(void *ip, usbep_t ep) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
  (void)ep;
}

/**
 * @brief       Implementation of method @p usbServiceOnClearHaltI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 * @param[in]     ep            Endpoint number.
 * @param[in]     in            @p true for the IN direction.
 * @return                      @p true to keep the endpoint halted.
 */
bool __usbsvc_clear_halt_impl(void *ip, usbep_t ep, bool in) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
  (void)ep;
  (void)in;

  return false;
}

/**
 * @brief       Implementation of method @p usbServiceOnHaltClearedI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 * @param[in]     ep            Endpoint number.
 * @param[in]     in            @p true for the IN direction.
 */
void __usbsvc_halt_cleared_impl(void *ip, usbep_t ep, bool in) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
  (void)ep;
  (void)in;
}

/**
 * @brief       Implementation of method @p usbServiceOnSetup().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_service_c instance.
 * @param[out]    handledp      Handled flag.
 * @return                      The operation status.
 */
msg_t __usbsvc_setup_impl(void *ip, bool *handledp) {
  hal_usb_service_c *self = (hal_usb_service_c *)ip;

  (void)self;
  if (handledp != NULL) {
    *handledp = false;
  }

  return HAL_RET_SUCCESS;
}
/** @} */

/*===========================================================================*/
/* Module class "hal_usb_binder_c" methods.                                  */
/*===========================================================================*/

/**
 * @name        Methods implementations of hal_usb_binder_c
 * @{
 */
/**
 * @brief       Implementation of object creation.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[out]    ip            Pointer to a @p hal_usb_binder_c instance to be
 *                              initialized.
 * @param[in]     vmt           VMT pointer for the new object.
 * @return                      A new reference to the object.
 */
void *__usbbnd_objinit_impl(void *ip, const void *vmt) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  /* Initialization of the ancestors-defined parts.*/
  __bo_objinit_impl(self, vmt);

  /* Initialization code.*/
  self->usbp         = NULL;
  self->services     = NULL;
  self->service_last = NULL;
  self->services_num = 0U;
  self->arg          = NULL;

  return self;
}

/**
 * @brief       Implementation of object finalization.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance to be
 *                              disposed.
 */
void __usbbnd_dispose_impl(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  /* No finalization code.*/
  (void)self;

  /* Finalization of the ancestors-defined parts.*/
  __bo_dispose_impl(self);
}

/**
 * @brief       Implementation of method @p usbBinderOnBind().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     usbp          USB driver instance.
 * @return                      The operation status.
 */
msg_t __usbbnd_bind_impl(void *ip, hal_usb_driver_c *usbp) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  (void)self;
  (void)usbp;

  return HAL_RET_SUCCESS;
}

/**
 * @brief       Implementation of method @p usbBinderOnUnbind().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 */
void __usbbnd_unbind_impl(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  (void)self;
}

/**
 * @brief       Implementation of method @p usbBinderOnGetDescriptor().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     dtype         Descriptor type.
 * @param[in]     dindex        Descriptor index.
 * @param[in]     lang          Language identifier.
 * @return                      Descriptor lookup result.
 */
const usb_descriptor_t *__usbbnd_get_descriptor_impl(void *ip, uint8_t dtype,
                                                     uint8_t dindex,
                                                     uint16_t lang) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;

  (void)self;
  (void)dtype;
  (void)dindex;
  (void)lang;

  return NULL;
}

/**
 * @brief       Implementation of method @p usbBinderOnResetI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 */
void __usbbnd_reset_impl(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;

  for (servicep = self->services; servicep != NULL; servicep = servicep->next) {
    usbServiceOnResetI(servicep);
  }
}

/**
 * @brief       Implementation of method @p usbBinderOnConfigureI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 */
void __usbbnd_configure_impl(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;

  for (servicep = self->services; servicep != NULL; servicep = servicep->next) {
    usbServiceOnConfigureI(servicep);
  }
}

/**
 * @brief       Implementation of method @p usbBinderOnUnconfigureI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 */
void __usbbnd_unconfigure_impl(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;

  for (servicep = self->services; servicep != NULL; servicep = servicep->next) {
    usbServiceOnUnconfigureI(servicep);
  }
}

/**
 * @brief       Implementation of method @p usbBinderOnSuspendI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 */
void __usbbnd_suspend_impl(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;

  for (servicep = self->services; servicep != NULL; servicep = servicep->next) {
    usbServiceOnSuspendI(servicep);
  }
}

/**
 * @brief       Implementation of method @p usbBinderOnWakeupI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 */
void __usbbnd_wakeup_impl(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;

  for (servicep = self->services; servicep != NULL; servicep = servicep->next) {
    usbServiceOnWakeupI(servicep);
  }
}

/**
 * @brief       Implementation of method @p usbBinderOnSOFI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 */
void __usbbnd_sof_impl(void *ip) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;

  for (servicep = self->services; servicep != NULL; servicep = servicep->next) {
    usbServiceOnSOFI(servicep);
  }
}

/**
 * @brief       Implementation of method @p usbBinderOnInI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     ep            Endpoint number.
 */
void __usbbnd_in_impl(void *ip, usbep_t ep) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;

  for (servicep = self->services; servicep != NULL; servicep = servicep->next) {
    if (usbServiceOwnsInEndpointX(servicep, ep)) {
      usbServiceOnInI(servicep, ep);
      return;
    }
  }
}

/**
 * @brief       Implementation of method @p usbBinderOnOutI().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[in]     ep            Endpoint number.
 */
void __usbbnd_out_impl(void *ip, usbep_t ep) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;

  for (servicep = self->services; servicep != NULL; servicep = servicep->next) {
    if (usbServiceOwnsOutEndpointX(servicep, ep)) {
      usbServiceOnOutI(servicep, ep);
      return;
    }
  }
}

/**
 * @brief       Implementation of method @p usbBinderOnSetup().
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_binder_c instance.
 * @param[out]    handledp      Handled flag.
 * @return                      The operation status.
 */
msg_t __usbbnd_setup_impl(void *ip, bool *handledp) {
  hal_usb_binder_c *self = (hal_usb_binder_c *)ip;
  hal_usb_service_c *servicep;
  const uint8_t *req;

  *handledp = false;
  req = usbEp0GetRequestX(self->usbp);
  switch (req[0] & USB_RTYPE_RECIPIENT_MASK) {
  case USB_RTYPE_RECIPIENT_INTERFACE:
    servicep = usbbnd_get_if_owner(self, req[4]);
    break;
  case USB_RTYPE_RECIPIENT_ENDPOINT:
    servicep = usbbnd_get_ep_owner(self, (usbep_t)(req[4] & 0x0FU),
                                   (req[4] & 0x80U) != 0U);
    break;
  default:
    for (servicep = self->services; servicep != NULL;
         servicep = servicep->next) {
      msg_t msg;
      bool handled;

      handled = false;
      msg = usbServiceSetup(servicep, &handled);
      if ((msg != HAL_RET_SUCCESS) || handled) {
        *handledp = handled;
        return msg;
      }
    }
    return HAL_RET_SUCCESS;
  }

  if (servicep == NULL) {
    return HAL_RET_SUCCESS;
  }

  return usbServiceSetup(servicep, handledp);
}
/** @} */

/*===========================================================================*/
/* Module class "hal_usb_driver_c" methods.                                  */
/*===========================================================================*/

/**
 * @name        Methods implementations of hal_usb_driver_c
 * @{
 */
/**
 * @brief       Implementation of object creation.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[out]    ip            Pointer to a @p hal_usb_driver_c instance to be
 *                              initialized.
 * @param[in]     vmt           VMT pointer for the new object.
 * @return                      A new reference to the object.
 */
void *__usb_objinit_impl(void *ip, const void *vmt) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  /* Initialization of the ancestors-defined parts.*/
  __drv_objinit_impl(self, vmt);

  /* Initialization code.*/
  /* The fields after the base class ones are zeroed, the LLD initializes its
     own fields after this function.*/
  memset((uint8_t *)self + offsetof(hal_usb_driver_c, events), 0,
         sizeof (hal_usb_driver_c) - offsetof(hal_usb_driver_c, events));
  self->ep0state      = USB_EP0_STP_WAITING;
  self->saved_state   = HAL_DRV_STATE_STOP;

  return self;
}

/**
 * @brief       Implementation of object finalization.
 * @note        This function is meant to be used by derived classes.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance to be
 *                              disposed.
 */
void __usb_dispose_impl(void *ip) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  /* No finalization code.*/
  (void)self;

  /* Finalization of the ancestors-defined parts.*/
  __drv_dispose_impl(self);
}

/**
 * @brief       Override of method @p __drv_start().
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     config        Driver configuration or @p NULL.
 * @return                      The operation status.
 */
msg_t __usb_start_impl(void *ip, const void *config) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;
  msg_t msg;
  unsigned i;

  chDbgAssert(self->ep0thread == NULL, "EP0 waiter still pending");

  if (config != NULL) {
    self->config = __usb_setcfg_impl(self, config);
    if (self->config == NULL) {
      return HAL_RET_CONFIG_ERROR;
    }
  }

  self->events        = (usbeventflags_t)0U;
  self->transmitting  = 0U;
  self->receiving     = 0U;
  self->ep0state      = USB_EP0_STP_WAITING;
  self->ep0next       = NULL;
  self->ep0n          = 0U;
  self->ep0endcb      = NULL;
  /* Requests taken before are stale, the sequence is never reset.*/
  self->ep0seq++;
  self->ep0setup      = 0U;
  self->ep0reset      = 0U;
  self->status        = 0U;
  self->address       = 0U;
  self->configuration = 0U;
  self->svcconfigured = false;
  self->saved_state   = HAL_DRV_STATE_STOP;
  for (i = 0U; i <= (unsigned)USB_MAX_ENDPOINTS; i++) {
    self->epc[i] = NULL;
  }

  msg = usb_lld_start(self);
  if (msg != HAL_RET_SUCCESS) {
    self->config = NULL;
  }

  return msg;
}

/**
 * @brief       Override of method @p __drv_stop().
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     prevstate     Driver state when the stop was requested, it
 *                              allows the class to abort an operation in
 *                              progress.
 */
void __usb_stop_impl(void *ip, driver_state_t prevstate) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;
  hal_usb_binder_c *binderp;
  unsigned i;

  (void)prevstate;

  usb_lld_stop(self);

  /* Services are unconfigured and the waiters woken before unbinding, the
     EP0 worker can be inside a service request hook. EP0 has a waiter even
     when USB_USE_SYNCHRONIZATION is disabled.*/
  chSysLock();
  usb_unconfigure_services_i(self);
  binderp = self->binder;
  self->binder = NULL;
  self->events        = (usbeventflags_t)0U;
  self->transmitting  = 0U;
  self->receiving     = 0U;
  self->ep0state      = USB_EP0_STP_WAITING;
  self->ep0next       = NULL;
  self->ep0n          = 0U;
  self->ep0endcb      = NULL;
  /* Requests taken before are stale, the sequence is never reset.*/
  self->ep0seq++;
  self->ep0setup      = 0U;
  self->ep0reset      = 0U;
  self->status        = 0U;
  self->address       = 0U;
  self->configuration = 0U;
  self->saved_state   = HAL_DRV_STATE_STOP;
  chThdResumeI(&self->ep0thread, MSG_RESET);
  for (i = 0U; i <= (unsigned)USB_MAX_ENDPOINTS; i++) {
#if USB_USE_SYNCHRONIZATION == TRUE
    if (self->epc[i] != NULL) {
      if (self->epc[i]->in_state != NULL) {
        chThdResumeI(&self->epc[i]->in_state->thread, MSG_RESET);
      }
      if (self->epc[i]->out_state != NULL) {
        chThdResumeI(&self->epc[i]->out_state->thread, MSG_RESET);
      }
    }
#endif
    self->epc[i] = NULL;
  }
  chSchRescheduleS();
  chSysUnlock();

  /* The unbind hooks are API functions and run outside the lock.*/
  if (binderp != NULL) {
    usbBinderUnbind(binderp);
  }
}

/**
 * @brief       Override of method @p __drv_set_cfg().
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     config        New driver configuration.
 * @return                      The configuration pointer.
 */
const void *__usb_setcfg_impl(void *ip, const void *config) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  if ((self->state == USB_SELECTED) ||
      (self->state == USB_ACTIVE) ||
      (self->state == USB_SUSPENDED)) {
    return NULL;
  }

  return (const void *)usb_lld_setcfg(self,
                                      (const hal_usb_config_t *)config);
}

/**
 * @brief       Override of method @p __drv_sel_cfg().
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     cfgnum        Driver configuration number.
 * @return                      The configuration pointer.
 */
const void *__usb_selcfg_impl(void *ip, unsigned cfgnum) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  if ((self->state == USB_SELECTED) ||
      (self->state == USB_ACTIVE) ||
      (self->state == USB_SUSPENDED)) {
    return NULL;
  }

  return (const void *)usb_lld_selcfg(self, cfgnum);
}
/** @} */

/**
 * @brief       VMT structure of USB driver class.
 * @note        It is public because accessed by the inlined constructor.
 */
const struct hal_usb_driver_vmt __hal_usb_driver_vmt = {
  .dispose                  = __usb_dispose_impl,
  .start                    = __usb_start_impl,
  .stop                     = __usb_stop_impl,
  .setcfg                   = __usb_setcfg_impl,
  .selcfg                   = __usb_selcfg_impl
};

/**
 * @name        Regular methods of hal_usb_driver_c
 * @{
 */
/**
 * @brief       Attaches a USB binder to the USB driver.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     binderp       USB binder object.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbBind(void *ip, hal_usb_binder_c *binderp) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;
  msg_t msg;

  chDbgCheck((self != NULL) && (binderp != NULL));

  chSysLock();
  if ((self->state == USB_SELECTED) ||
      (self->state == USB_ACTIVE) ||
      (self->state == USB_SUSPENDED)) {
    chSysUnlock();
    return HAL_RET_INV_STATE;
  }
  chDbgAssert(self->binder == NULL, "binder already attached");
  chSysUnlock();

  msg = usbBinderBind(binderp, self);
  if (msg == HAL_RET_SUCCESS) {
    self->binder = binderp;
  }

  return msg;
}

/**
 * @brief       Detaches the currently bound USB binder.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbUnbind(void *ip) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;
  hal_usb_binder_c *binderp;

  chDbgCheck(self != NULL);

  chSysLock();
  if ((self->state == USB_SELECTED) ||
      (self->state == USB_ACTIVE) ||
      (self->state == USB_SUSPENDED)) {
    chSysUnlock();
    return HAL_RET_INV_STATE;
  }
  /* A hardware failure can leave the services configured.*/
  usb_unconfigure_services_i(self);
  binderp = self->binder;
  self->binder = NULL;
  chSchRescheduleS();
  chSysUnlock();

  /* The driver no longer refers to the binder, the unbind hooks are API
     functions and run outside the lock.*/
  if (binderp != NULL) {
    usbBinderUnbind(binderp);
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief       Connects the USB device to the bus.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 *
 * @api
 */
void usbConnectBus(void *ip) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheck(self != NULL);
  chDbgAssert(self->binder != NULL, "no binder");

  if (self->state != USB_ERROR) {
    usb_lld_connect_bus(self);
  }
}

/**
 * @brief       Disconnects the USB device from the bus.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 *
 * @api
 */
void usbDisconnectBus(void *ip) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheck(self != NULL);

  usb_lld_disconnect_bus(self);
}

/**
 * @brief       Enables an endpoint.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     ep            Endpoint number.
 * @param[in]     epcp          Endpoint configuration.
 *
 * @iclass
 */
void usbInitEndpointI(void *ip, usbep_t ep, const USBEndpointConfig *epcp) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (epcp != NULL) &&
               (ep <= (usbep_t)USB_MAX_ENDPOINTS));
  if (self->state == USB_ERROR) {
    return;
  }
  chDbgAssert(self->state == USB_ACTIVE, "invalid state");
  chDbgAssert(self->epc[ep] == NULL, "already initialized");

  self->epc[ep] = epcp;
  if (epcp->in_state != NULL) {
    memset(epcp->in_state, 0, sizeof(USBInEndpointState));
  }
  if (epcp->out_state != NULL) {
    memset(epcp->out_state, 0, sizeof(USBOutEndpointState));
  }

  usb_lld_init_endpoint(self, ep);
}

/**
 * @brief       Disables all active endpoints except endpoint zero.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 *
 * @iclass
 */
void usbDisableEndpointsI(void *ip) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;
  unsigned i;

  chDbgCheckClassI();
  chDbgCheck(self != NULL);
  if (self->state == USB_ERROR) {
    return;
  }
  chDbgAssert(self->state == USB_ACTIVE, "invalid state");

  self->transmitting &= 1U;
  self->receiving    &= 1U;
  for (i = 1U; i <= (unsigned)USB_MAX_ENDPOINTS; i++) {
#if USB_USE_SYNCHRONIZATION == TRUE
    if (self->epc[i] != NULL) {
      if (self->epc[i]->in_state != NULL) {
        chThdResumeI(&self->epc[i]->in_state->thread, MSG_RESET);
      }
      if (self->epc[i]->out_state != NULL) {
        chThdResumeI(&self->epc[i]->out_state->thread, MSG_RESET);
      }
    }
#endif
    self->epc[i] = NULL;
  }

  usb_lld_disable_endpoints(self);
}

/**
 * @brief       Reads a setup packet from endpoint zero.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     ep            Endpoint number.
 * @param[out]    buf           Setup packet buffer.
 *
 * @iclass
 */
void usbReadSetupI(void *ip, usbep_t ep, uint8_t *buf) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (buf != NULL) &&
               (ep <= (usbep_t)USB_MAX_ENDPOINTS));

  usb_lld_read_setup(self, ep, buf);
}

/**
 * @brief       Starts a receive transaction on an OUT endpoint.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     ep            Endpoint number.
 * @param[out]    buf           Receive buffer.
 * @param[in]     n             Transaction size.
 *
 * @iclass
 */
void usbStartReceiveI(void *ip, usbep_t ep, uint8_t *buf, size_t n) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;
  USBOutEndpointState *osp;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));
  if (self->state == USB_ERROR) {
    return;
  }
  chDbgAssert((self->epc[ep] != NULL) && (self->epc[ep]->out_state != NULL),
                "endpoint not configured");
  chDbgAssert((self->receiving &
                 (uint16_t)((unsigned)1U << (unsigned)ep)) == 0U,
                "already receiving");

  self->receiving |= (uint16_t)((unsigned)1U << (unsigned)ep);
  osp = self->epc[ep]->out_state;
  osp->rxbuf  = buf;
  osp->rxsize = n;
  osp->rxcnt  = 0U;
  osp->rxpkts = 0U;
#if USB_USE_SYNCHRONIZATION == TRUE
  osp->thread = NULL;
#endif

  usb_lld_start_out(self, ep);
}

/**
 * @brief       Starts a transmit transaction on an IN endpoint.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     ep            Endpoint number.
 * @param[in]     buf           Transmit buffer.
 * @param[in]     n             Transaction size.
 *
 * @iclass
 */
void usbStartTransmitI(void *ip, usbep_t ep, const uint8_t *buf, size_t n) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;
  USBInEndpointState *isp;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));
  if (self->state == USB_ERROR) {
    return;
  }
  chDbgAssert((self->epc[ep] != NULL) && (self->epc[ep]->in_state != NULL),
                "endpoint not configured");
  chDbgAssert((self->transmitting &
                 (uint16_t)((unsigned)1U << (unsigned)ep)) == 0U,
                "already transmitting");

  self->transmitting |= (uint16_t)((unsigned)1U << (unsigned)ep);
  isp = self->epc[ep]->in_state;
  isp->txbuf  = buf;
  isp->txsize = n;
  isp->txcnt  = 0U;
  isp->txlast = 0U;
#if USB_USE_SYNCHRONIZATION == TRUE
  isp->thread = NULL;
#endif

  usb_lld_start_in(self, ep);
}

#if (USB_USE_SYNCHRONIZATION == TRUE) || defined (__DOXYGEN__)
/**
 * @brief       Performs a blocking receive transaction.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     ep            Endpoint number.
 * @param[out]    buf           Receive buffer.
 * @param[in]     n             Transaction size.
 * @return                      The received size, @p MSG_RESET on
 *                              cancellation, or @p HAL_RET_HW_FAILURE if the
 *                              controller has failed.
 *
 * @api
 */
msg_t usbReceive(void *ip, usbep_t ep, uint8_t *buf, size_t n) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;
  msg_t msg;

  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));

  chSysLock();
  if (self->state == USB_ERROR) {
    chSysUnlock();
    return HAL_RET_HW_FAILURE;
  }
  if (self->state != USB_ACTIVE) {
    chSysUnlock();
    return MSG_RESET;
  }

  usbStartReceiveI(self, ep, buf, n);
  msg = chThdSuspendTimeoutS(&self->epc[ep]->out_state->thread, TIME_INFINITE);
  chSysUnlock();

  return msg;
}

/**
 * @brief       Performs a blocking transmit transaction.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     ep            Endpoint number.
 * @param[in]     buf           Transmit buffer.
 * @param[in]     n             Transaction size.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbTransmit(void *ip, usbep_t ep, const uint8_t *buf, size_t n) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;
  msg_t msg;

  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));

  chSysLock();
  if (self->state == USB_ERROR) {
    chSysUnlock();
    return HAL_RET_HW_FAILURE;
  }
  if (self->state != USB_ACTIVE) {
    chSysUnlock();
    return MSG_RESET;
  }

  usbStartTransmitI(self, ep, buf, n);
  msg = chThdSuspendTimeoutS(&self->epc[ep]->in_state->thread, TIME_INFINITE);
  chSysUnlock();

  return msg;
}
#endif /* USB_USE_SYNCHRONIZATION == TRUE */

/**
 * @brief       Waits for a new endpoint-zero setup packet.
 * @note        After @p MSG_RESET, if @p drvGetStateX() reports @p
 *              HAL_DRV_STATE_STOP or @p HAL_DRV_STATE_STOPPING, the driver is
 *              stopped or stopping. The worker must wait for an application
 *              restart or exit, not retry in a tight loop: this function
 *              returns immediately in those states. If the worker exits, the
 *              application must join it after @p drvStop() and before
 *              restarting the driver or reusing the worker's storage, then
 *              create a new worker before connecting the bus. For a bus-reset
 *              cancellation while the driver is running, the worker can retry
 *              immediately.
 * @note        @p HAL_RET_HW_FAILURE is latched until the application stops
 *              the driver. Retrying does not recover the controller; a worker
 *              polling for stop must sleep between retries to let the
 *              application handle @p USB_FLAGS_HW_FAILURE and call @p
 *              drvStop().
 * @note        On a hardware failure, configured services receive the
 *              unconfigure notification from this function, in the caller
 *              context. It must be called by the EP0 worker only, outside any
 *              service hook.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @return                      @p MSG_OK if a setup packet is available, @p
 *                              MSG_RESET on cancellation, or @p
 *                              HAL_RET_HW_FAILURE if the controller has
 *                              failed.
 *
 * @api
 */
msg_t usbEp0WaitSetup(void *ip) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;
  msg_t msg;

  chDbgCheck(self != NULL);

  chSysLock();
  if (self->state == USB_ERROR) {
    /* The fault handler does not call service hooks, the services are
       unconfigured here, outside any service code.*/
    usb_unconfigure_services_i(self);
    chSchRescheduleS();
    chSysUnlock();
    return HAL_RET_HW_FAILURE;
  }
  if ((self->state == HAL_DRV_STATE_STOP) ||
      (self->state == HAL_DRV_STATE_STOPPING) ||
      (self->state == HAL_DRV_STATE_UNINIT)) {
    chSysUnlock();
    return MSG_RESET;
  }
  if (self->ep0reset != 0U) {
    self->ep0reset = 0U;
    chSysUnlock();
    return MSG_RESET;
  }
  if (self->ep0setup != 0U) {
    self->ep0setup = 0U;
    ep0_take_request_i(self);
    chSysUnlock();
    return MSG_OK;
  }

  msg = chThdSuspendTimeoutS(&self->ep0thread, TIME_INFINITE);
  if (msg == MSG_OK) {
    if ((self->ep0setup != 0U) &&
        (self->state != HAL_DRV_STATE_STOP) &&
        (self->state != HAL_DRV_STATE_STOPPING)) {
      self->ep0setup = 0U;
      ep0_take_request_i(self);
      chSysUnlock();
      return MSG_OK;
    }
    /* A bus reset, a suspend, a fault or a stop served after the SETUP made
       this thread ready, and before it ran, has discarded that SETUP. A stop
       in progress may not have withdrawn it yet.*/
    msg = (self->state == USB_ERROR) ? HAL_RET_HW_FAILURE : MSG_RESET;
  }
  self->ep0reset = 0U;
  /* The state is checked, not the message: after a restart a stale
     failure must not unconfigure the new session.*/
  if (self->state == USB_ERROR) {
    usb_unconfigure_services_i(self);
    chSchRescheduleS();
  }
  chSysUnlock();

  return msg;
}

/**
 * @brief       Replies to the current endpoint-zero request.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     buf           Reply buffer.
 * @param[in]     n             Reply size.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbEp0Reply(void *ip, const uint8_t *buf, size_t n) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheck(self != NULL);

  return ep0_reply_or_ack(self, buf, n);
}

/**
 * @brief       Receives the data phase of the current endpoint-zero request.
 * @note        A buffer smaller than the data stage announced by the request
 *              cannot receive it: the request is stalled and @p MSG_RESET
 *              returned.
 * @note        A data stage shorter than announced by the request is not
 *              acknowledged: the request is stalled and @p MSG_RESET returned,
 *              the buffer contents are then undefined.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[out]    buf           Receive buffer.
 * @param[in]     n             Receive size.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbEp0Receive(void *ip, uint8_t *buf, size_t n) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheck(self != NULL);

  return ep0_receive_or_status(self, buf, n);
}

/**
 * @brief       Acknowledges the current endpoint-zero request.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbEp0Acknowledge(void *ip) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheck(self != NULL);

  return ep0_receive_or_status(self, NULL, 0U);
}

/**
 * @brief       Stalls endpoint zero.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 *
 * @api
 */
void usbEp0Stall(void *ip) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheck(self != NULL);

  chSysLock();
  /* A request replaced by a SETUP, a reset or a stop is not stalled, the
     stall would hit the next request.*/
  if (!ep0_is_current_i(self)) {
    chSysUnlock();
    return;
  }
  usb_lld_stall_in(self, 0);
  usb_lld_stall_out(self, 0);
  self->receiving &= ~1U;
  self->transmitting &= ~1U;
  self->ep0n = 0U;
  self->ep0endcb = NULL;
  self->ep0state = USB_EP0_ERROR;
  usb_post_events_i(self, USB_FLAGS_STALLED);
  chSysUnlock();
}

/**
 * @brief       Returns the request taken by the endpoint-zero worker.
 * @details     The eight bytes of the SETUP packet taken by the last
 *              successful @p usbEp0WaitSetup(). A later SETUP packet does not
 *              change them.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @return                      Pointer to the request bytes.
 *
 * @xclass
 */
const uint8_t *usbEp0GetRequestX(void *ip) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  return self->ep0req;
}

/**
 * @brief       Checks whether the request taken by the endpoint-zero worker is
 *              still current.
 * @details     A request stops being current when a new SETUP packet, a bus
 *              reset, a fault or a stop replaces it. Side effects of a
 *              request, like a state change, must be applied in the same
 *              critical section as this check.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @return                      The request status.
 * @retval false                The request has been replaced.
 * @retval true                 The request is still current.
 *
 * @iclass
 */
bool usbEp0IsCurrentI(void *ip) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheckClassI();

  return ep0_is_current_i(self);
}

/**
 * @brief       Handles the current standard endpoint-zero request.
 * @details     Interface descriptors, SYNCH_FRAME and the other standard
 *              requests not handled here are left to the binder, which routes
 *              them to the owning service. The owner of an endpoint can keep
 *              its halt on CLEAR_FEATURE(ENDPOINT_HALT).
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[out]    handledp      Standard-request handled flag.
 * @return                      The operation status.
 *
 * @api
 */
msg_t usbEp0HandleStandardRequest(void *ip, bool *handledp) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;
  msg_t msg = MSG_OK;
  uint16_t type;
  uint16_t recipient;
  uint16_t request;
  const usb_descriptor_t *dp;
  const uint8_t *req;
  usbep_t ep;
  bool in;

  chDbgCheck((self != NULL) && (handledp != NULL));

  *handledp = false;

  if (self->state == USB_ERROR) {
    return HAL_RET_HW_FAILURE;
  }

  /* The request taken by usbEp0WaitSetup(), a later SETUP does not change
     it. Side effects are applied only while it is still current.*/
  req = self->ep0req;
  if ((req[0] & USB_RTYPE_TYPE_MASK) != USB_RTYPE_TYPE_STD) {
    return MSG_OK;
  }

  *handledp = true;
  recipient = req[0] & USB_RTYPE_RECIPIENT_MASK;
  request = req[1];
  type = recipient | (uint16_t)(request << 8U);
  ep = req[4] & 0x0FU;
  in = (req[4] & 0x80U) != 0U;

  /* Endpoint addresses come from the host, not from a checked driver API.
     Reject nonexistent endpoints and directions before any LLD access.*/
  if (recipient == USB_RTYPE_RECIPIENT_ENDPOINT) {
    chSysLock();
    if (((req[4] & 0x70U) != 0U) || (req[5] != 0U) ||
        (ep > USB_MAX_ENDPOINTS) || (self->epc[ep] == NULL) ||
        (in ?
         (self->epc[ep]->in_state == NULL) :
         (self->epc[ep]->out_state == NULL))) {
      chSysUnlock();
      usbEp0Stall(self);
      return MSG_OK;
    }
    chSysUnlock();
  }

  switch (type) {
  case (uint32_t)USB_RTYPE_RECIPIENT_DEVICE |
       ((uint32_t)USB_REQ_GET_STATUS << 8):
    msg = usbEp0Reply(self, (const uint8_t *)&self->status, 2U);
    break;
  case (uint32_t)USB_RTYPE_RECIPIENT_DEVICE |
       ((uint32_t)USB_REQ_CLEAR_FEATURE << 8):
    if (req[2] == USB_FEATURE_DEVICE_REMOTE_WAKEUP) {
      chSysLock();
      if (!ep0_accept_no_data_i(self)) {
        chSysUnlock();
        return MSG_RESET;
      }
      self->status &= ~2U;
      chSysUnlock();
      msg = usbEp0Acknowledge(self);
    }
    else {
      usbEp0Stall(self);
    }
    break;
  case (uint32_t)USB_RTYPE_RECIPIENT_DEVICE |
       ((uint32_t)USB_REQ_SET_FEATURE << 8):
    if (req[2] == USB_FEATURE_DEVICE_REMOTE_WAKEUP) {
      chSysLock();
      if (!ep0_accept_no_data_i(self)) {
        chSysUnlock();
        return MSG_RESET;
      }
      self->status |= 2U;
      chSysUnlock();
      msg = usbEp0Acknowledge(self);
    }
    else if ((req[2] == USB_FEATURE_TEST_MODE) && (req[3] == 0U) &&
             (req[4] == 0U)) {
      chSysLock();
      /* The low level driver is not accessed for a request replaced by a
         reset or a stop.*/
      if (!ep0_is_current_i(self)) {
        chSysUnlock();
        return MSG_RESET;
      }
      if (usb_lld_check_test_mode(self, req[5])) {
        /* The test mode is entered when the status stage has completed, it
           is left by a power cycle only.*/
        self->ep0endcb = set_test_mode;
        chSysUnlock();
        msg = usbEp0Acknowledge(self);
      }
      else {
        chSysUnlock();
        usbEp0Stall(self);
      }
    }
    else {
      usbEp0Stall(self);
    }
    break;
  case (uint32_t)USB_RTYPE_RECIPIENT_DEVICE |
       ((uint32_t)USB_REQ_SET_ADDRESS << 8):
    chSysLock();
    if (!ep0_accept_no_data_i(self)) {
      chSysUnlock();
      return MSG_RESET;
    }
    if (self->state == USB_ACTIVE) {
      usb_unconfigure_device_i(self);
      if (self->state == USB_ERROR) {
        chSchRescheduleS();
        chSysUnlock();
        return HAL_RET_HW_FAILURE;
      }
    }
#if USB_SET_ADDRESS_MODE == USB_EARLY_SET_ADDRESS
    self->address = req[2];
    usb_lld_set_address(self);
#endif
    /* Commit before another SETUP or reset can replace the request state.*/
    self->ep0endcb = set_address;
    /* The unconfigure hooks can wake threads.*/
    chSchRescheduleS();
    chSysUnlock();
    msg = usbEp0Acknowledge(self);
    break;
  case (uint32_t)USB_RTYPE_RECIPIENT_DEVICE |
       ((uint32_t)USB_REQ_GET_DESCRIPTOR << 8):
    if (self->binder == NULL) {
      usbEp0Stall(self);
      break;
    }
    dp = usbBinderGetDescriptor(self->binder, req[3],
                                req[2],
                                get_hword(&req[4]));
    if (dp != NULL) {
      msg = usbEp0Reply(self, dp->ud_string, dp->ud_size);
    }
    else {
      usbEp0Stall(self);
    }
    break;
  case (uint32_t)USB_RTYPE_RECIPIENT_DEVICE |
       ((uint32_t)USB_REQ_GET_CONFIGURATION << 8):
    msg = usbEp0Reply(self, &self->configuration, 1U);
    break;
  case (uint32_t)USB_RTYPE_RECIPIENT_DEVICE |
       ((uint32_t)USB_REQ_SET_CONFIGURATION << 8):
    chSysLock();
    if (self->state == USB_ERROR) {
      chSysUnlock();
      return HAL_RET_HW_FAILURE;
    }
    if (!ep0_accept_no_data_i(self)) {
      chSysUnlock();
      return MSG_RESET;
    }
    if (self->state == USB_ACTIVE) {
      usb_unconfigure_device_i(self);
      if (self->state == USB_ERROR) {
        chSchRescheduleS();
        chSysUnlock();
        return HAL_RET_HW_FAILURE;
      }
    }
    if (req[2] != 0U) {
      self->configuration = req[2];
      self->state = USB_ACTIVE;
      if (self->binder != NULL) {
        self->svcconfigured = true;
        usbBinderConfigureI(self->binder);
      }
      if (self->state == USB_ERROR) {
        /* Failure inside the configure hooks, all of them returned and the
           services can be unconfigured now.*/
        usb_unconfigure_services_i(self);
        chSchRescheduleS();
        chSysUnlock();
        return HAL_RET_HW_FAILURE;
      }
      usb_post_events_i(self, USB_FLAGS_CONFIGURED);
    }
    /* Unconfigure and configure hooks can wake threads.*/
    chSchRescheduleS();
    chSysUnlock();
    msg = usbEp0Acknowledge(self);
    break;
  case (uint32_t)USB_RTYPE_RECIPIENT_INTERFACE |
       ((uint32_t)USB_REQ_GET_STATUS << 8):
    msg = usbEp0Reply(self, zero_status, 2U);
    break;
  case (uint32_t)USB_RTYPE_RECIPIENT_ENDPOINT |
       ((uint32_t)USB_REQ_GET_STATUS << 8):
    if (in) {
      switch (usb_lld_get_status_in(self, ep)) {
      case EP_STATUS_STALLED:
        msg = usbEp0Reply(self, halted_status, 2U);
        break;
      case EP_STATUS_ACTIVE:
        msg = usbEp0Reply(self, active_status, 2U);
        break;
      case EP_STATUS_DISABLED:
      default:
        usbEp0Stall(self);
        break;
      }
    }
    else {
      switch (usb_lld_get_status_out(self, ep)) {
      case EP_STATUS_STALLED:
        msg = usbEp0Reply(self, halted_status, 2U);
        break;
      case EP_STATUS_ACTIVE:
        msg = usbEp0Reply(self, active_status, 2U);
        break;
      case EP_STATUS_DISABLED:
      default:
        usbEp0Stall(self);
        break;
      }
    }
    break;
  case (uint32_t)USB_RTYPE_RECIPIENT_ENDPOINT |
       ((uint32_t)USB_REQ_CLEAR_FEATURE << 8):
    if (req[2] == USB_FEATURE_ENDPOINT_HALT) {
      chSysLock();
      if (!ep0_accept_no_data_i(self)) {
        chSysUnlock();
        return MSG_RESET;
      }
      /* The owning service can keep the halt, the request is acknowledged
         anyway.*/
      if ((ep != 0U) &&
          ((self->binder == NULL) ||
           !usbBinderClearHaltI(self->binder, ep, in))) {
        if (in) {
          usb_lld_clear_in(self, ep);
        }
        else {
          usb_lld_clear_out(self, ep);
        }
        if (self->binder != NULL) {
          usbBinderHaltClearedI(self->binder, ep, in);
        }
      }
      /* The halt hooks can wake threads.*/
      chSchRescheduleS();
      chSysUnlock();
      msg = usbEp0Acknowledge(self);
    }
    else {
      usbEp0Stall(self);
    }
    break;
  case (uint32_t)USB_RTYPE_RECIPIENT_ENDPOINT |
       ((uint32_t)USB_REQ_SET_FEATURE << 8):
    if (req[2] == USB_FEATURE_ENDPOINT_HALT) {
      chSysLock();
      if (!ep0_accept_no_data_i(self)) {
        chSysUnlock();
        return MSG_RESET;
      }
      if (ep != 0U) {
        if (in) {
          usb_lld_stall_in(self, ep);
        }
        else {
          usb_lld_stall_out(self, ep);
        }
      }
      chSysUnlock();
      msg = usbEp0Acknowledge(self);
    }
    else {
      usbEp0Stall(self);
    }
    break;
  default:
    *handledp = false;
    break;
  }

  return msg;
}

/**
 * @brief       Stalls an OUT endpoint.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     ep            Endpoint number.
 * @return                      @p true if the endpoint is busy and was not
 *                              stalled.
 *
 * @iclass
 */
bool usbStallReceiveI(void *ip, usbep_t ep) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));

  if (((self->receiving &
        (uint16_t)((unsigned)1U << (unsigned)ep))) != 0U) {
    return true;
  }

  usb_lld_stall_out(self, ep);
  return false;
}

/**
 * @brief       Stalls an IN endpoint.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 * @param[in]     ep            Endpoint number.
 * @return                      @p true if the endpoint is busy and was not
 *                              stalled.
 *
 * @iclass
 */
bool usbStallTransmitI(void *ip, usbep_t ep) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheckClassI();
  chDbgCheck((self != NULL) && (ep <= (usbep_t)USB_MAX_ENDPOINTS));

  if (((self->transmitting &
        (uint16_t)((unsigned)1U << (unsigned)ep))) != 0U) {
    return true;
  }

  usb_lld_stall_in(self, ep);
  return false;
}

/**
 * @brief       Starts the host wake-up procedure.
 * @note        Nothing is done unless the device is suspended and the host
 *              enabled the remote wake-up feature.
 *
 * @param[in,out] ip            Pointer to a @p hal_usb_driver_c instance.
 *
 * @api
 */
void usbWakeupHost(void *ip) {
  hal_usb_driver_c *self = (hal_usb_driver_c *)ip;

  chDbgCheck(self != NULL);

  if ((self->state == USB_SUSPENDED) && ((self->status & 2U) != 0U)) {
    usb_lld_wakeup_host(self);
  }
}
/** @} */

#endif /* HAL_USE_USB == TRUE */

/** @} */
