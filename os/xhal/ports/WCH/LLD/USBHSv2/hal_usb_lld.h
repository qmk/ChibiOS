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
 * @file    USBHSv2/hal_usb_lld.h
 * @brief   WCH USBHS (second generation) USB subsystem low level driver
 *          header.
 * @details Device mode driver for the high speed USB controller of CH32V205,
 *          CH32V407 and related devices. The controller operates at high
 *          speed or at full speed and transfers packets directly from and to
 *          RAM: the driver gives it one buffer per endpoint direction, taken
 *          from a static pool, and copies the packets between those buffers
 *          and the transfer buffers.
 * @note    The speed negotiated with the host is known some time after the
 *          bus reset, see @p usb_lld_is_high_speed(). An application that
 *          supports both speeds selects its descriptors when they are
 *          requested, not on the reset event.
 * @note    Isochronous endpoints are unsupported. There is no high
 *          bandwidth support and the manual leaves the response of an
 *          empty or halted isochronous endpoint unspecified. Initializing
 *          one triggers an assertion with @p CH_DBG_ENABLE_ASSERTS,
 *          including on @p SET_INTERFACE after configuration.
 * @note    Link power management (LPM) is not supported: the controller's
 *          LPM enable bit is left clear and its LPM events are not handled.
 *          An application that has a BOS descriptor must not advertise the
 *          LPM capability in it.
 *
 * @addtogroup USB
 * @{
 */

#ifndef HAL_USB_LLD_H
#define HAL_USB_LLD_H

#if (HAL_USE_USB == TRUE) || defined(__DOXYGEN__)

#include "wch_usbhs.h"

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @brief   Maximum endpoint address.
 */
#define USB_MAX_ENDPOINTS                   USB_ENDPOINTS_NUMBER

/**
 * @brief   Status stage handling method.
 */
#define USB_EP0_STATUS_STAGE                USB_EP0_STATUS_STAGE_SW

/**
 * @brief   The address is changed after the status packet has been sent.
 */
#define USB_SET_ADDRESS_MODE                USB_LATE_SET_ADDRESS

/**
 * @brief   Method for set address acknowledge.
 */
#define USB_SET_ADDRESS_ACK_HANDLING        USB_SET_ADDRESS_ACK_SW

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    CH32 configuration options
 * @{
 */
/**
 * @brief   USB driver enable switch.
 * @details If set to @p TRUE the support for the USBHS controller is
 *          included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_USB_USE_USBHS) || defined(__DOXYGEN__)
#define CH32_USB_USE_USBHS                  FALSE
#endif

/**
 * @brief   USB driver 2 enable switch.
 * @details If set to @p TRUE the support for the second USBHS controller is
 *          included, in the devices which have one. The other options apply
 *          to both the controllers.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_USB_USE_USBHS2) || defined(__DOXYGEN__)
#define CH32_USB_USE_USBHS2                 FALSE
#endif

/**
 * @brief   High speed operation enable switch.
 * @details If set to @p TRUE the controller negotiates high speed and
 *          falls back to full speed when the host does not support it. If
 *          set to @p FALSE the controller operates at full speed only.
 * @note    The default is @p FALSE: on an high speed link the endpoint
 *          descriptors need high speed packet sizes and intervals, which
 *          the application must provide.
 */
#if !defined(CH32_USB_USBHS_HIGH_SPEED) || defined(__DOXYGEN__)
#define CH32_USB_USBHS_HIGH_SPEED           FALSE
#endif

/**
 * @brief   Start of frame interrupt enable switch.
 * @details If set to @p TRUE the start of frame events are notified to the
 *          binder, when there is one: that is an interrupt every 125us on
 *          an high speed link. If set to @p FALSE the events are not
 *          notified, for applications whose services do not use them.
 * @note    The USB serial service flushes its output buffer from the start
 *          of frame notification.
 */
#if !defined(CH32_USB_USBHS_SOF_INTERRUPT) || defined(__DOXYGEN__)
#define CH32_USB_USBHS_SOF_INTERRUPT        TRUE
#endif

/**
 * @brief   Size of the endpoint buffers pool in bytes, for each controller.
 * @details Each direction of each endpoint other than endpoint zero takes a
 *          buffer when the endpoint is initialized: of the maximum packet
 *          size for the IN direction, of the largest of the two maximum
 *          packet sizes of the endpoint for the OUT direction, both rounded
 *          up to a multiple of four. Endpoints that do not fit are a
 *          programming error, caught by an assertion.
 * @note    The default holds one pair of bulk endpoints at high speed, 512
 *          bytes each way, and 512 bytes more. Two such pairs take 2048
 *          bytes, and so does one endpoint with a 1024 bytes IN direction
 *          and an OUT direction of any size.
 */
#if !defined(CH32_USB_USBHS_BUFFERS_SIZE) || defined(__DOXYGEN__)
#define CH32_USB_USBHS_BUFFERS_SIZE         1536U
#endif

/**
 * @brief   IN endpoints NAK statistics enable switch.
 * @details If set to @p TRUE the driver counts, in the @p in_naks field of
 *          the driver object, the times it finds that the host has been
 *          answered NAK on the IN direction of an endpoint since the driver
 *          last wrote its control register: the host asked for a packet
 *          that was not ready. The flag is looked at when a transaction is
 *          served and when a packet is made ready, so the counter tells how
 *          many times a packet was late, not how many NAKs were sent, and
 *          an endpoint that is never used is never counted. It is meant for
 *          measurements of a periodic endpoint. The count is a lower bound:
 *          the flag is cleared by the writes of the control register, a NAK
 *          sent between the driver looking at the flag and its next write
 *          of the register is not counted.
 */
#if !defined(CH32_USB_USBHS_NAK_STATISTICS) || defined(__DOXYGEN__)
#define CH32_USB_USBHS_NAK_STATISTICS       FALSE
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/* Registry checks for robustness.*/
#if !defined(CH32_HAS_USBHS)
#error "CH32_HAS_USBHS not defined in registry"
#endif

#if !defined(CH32_HAS_USBHS2)
#error "CH32_HAS_USBHS2 not defined in registry"
#endif

/* Device selection checks.*/
#if CH32_USB_USE_USBHS && !CH32_HAS_USBHS
#error "USBHS not present in the selected device"
#endif

#if CH32_USB_USE_USBHS2 && !CH32_HAS_USBHS2
#error "USBHS2 not present in the selected device"
#endif

#if !CH32_USB_USE_USBHS && !CH32_USB_USE_USBHS2
#error "USB driver activated but no USB peripheral assigned"
#endif

/* IRQ priority checks. The USB vector handler interacts with the kernel,
   therefore a kernel-compatible priority is required.*/
#if CH32_USB_USE_USBHS && !defined(CH32_IRQ_USBHS_PRIORITY)
#error "CH32_IRQ_USBHS_PRIORITY not defined in xmcuconf.h"
#endif

#if CH32_USB_USE_USBHS &&                                                   \
    !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USBHS_PRIORITY)
#error "Invalid IRQ priority assigned to USBHS"
#endif

#if CH32_USB_USE_USBHS2 && !defined(CH32_IRQ_USBHS2_PRIORITY)
#error "CH32_IRQ_USBHS2_PRIORITY not defined in xmcuconf.h"
#endif

#if CH32_USB_USE_USBHS2 &&                                                  \
    !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USBHS2_PRIORITY)
#error "Invalid IRQ priority assigned to USBHS2"
#endif

/* The controller is clocked by its own PLL.*/
#if CH32_USBHSPLL_AVAILABLE == FALSE
#error "unsupported USBHS PLL reference frequency, see CH32_USBHSPLLSRC"
#endif

/* The HSI can be 1% off on the CH32V205, 2.2% off on the CH32V407, while
   USB allows 0.25% at full speed and 0.05% at high speed, and nothing trims
   it from the SOF packets.*/
#if CH32_USBHSPLLSRC != CH32_USBHSPLLSRC_HSE
#error "USBHS requires its PLL to be clocked by the HSE"
#endif

#if (CH32_USBHSPLLSRC == CH32_USBHSPLLSRC_HSE) &&                           \
    (CH32_HSE_ENABLED == FALSE) && (CH32_NO_INIT == FALSE)
#error "the USBHS PLL is clocked by the HSE, which is not enabled"
#endif

#if (CH32_USB_USBHS_BUFFERS_SIZE & 3U) != 0U
#error "CH32_USB_USBHS_BUFFERS_SIZE must be a multiple of four"
#endif

/* An endpoint zero IN packet is written in the buffer shortly after the
   check that no SETUP packet is being received, see usb_ep0_try_in(), and
   the time between the two grows as HCLK falls. At high speed a SETUP
   packet follows its token closely, and the guard was measured on the
   CH32V205 down to 72MHz only, where the check and the writes took 236ns
   under DMA load.*/
#if (CH32_USB_USBHS_HIGH_SPEED == TRUE) && (CH32_HCLK < 72000000U)
#error "USBHS high speed requires CH32_HCLK of at least 72MHz"
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Type of the hardware context of one endpoint direction.
 * @note    The data PID sequence is hardware state owned by this driver. It
 *          is kept out of the architecture-defined endpoint state
 *          structures because the PID of one endpoint-zero direction must
 *          survive transfers of the opposite direction within the same
 *          control transaction.
 */
typedef struct {
  /**
   * @brief   Buffer used by the controller for this direction.
   */
  uint8_t                       *buf;
  /**
   * @brief   Data PID of the next packet, zero or one.
   */
  uint8_t                       next_pid;
  /**
   * @brief   A packet is waiting to be exchanged with the host.
   */
  bool                          armed;
  /**
   * @brief   The direction is halted, it answers STALL.
   */
  bool                          halted;
  /**
   * @brief   OUT direction only, the data sequence restarts from DATA0
   *          after the packet that is waiting to be served.
   */
  bool                          restart;
} wch_usbhs_ep_side_t;

/**
 * @brief   Type of the hardware context of an endpoint pair.
 */
typedef struct {
  /**
   * @brief   IN direction context.
   */
  wch_usbhs_ep_side_t           in;
  /**
   * @brief   OUT direction context.
   */
  wch_usbhs_ep_side_t           out;
} wch_usbhs_ep_context_t;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the USB configuration structure.
 */
#define usb_lld_config_fields

/**
 * @brief   Low level fields of the USB driver structure.
 */
#if (CH32_USB_USBHS_NAK_STATISTICS == TRUE) || defined(__DOXYGEN__)
#define usb_lld_nak_statistics_fields                                       \
  /* Late IN packets, see CH32_USB_USBHS_NAK_STATISTICS.*/                  \
  uint32_t                      in_naks[USB_MAX_ENDPOINTS + 1U];
#else
#define usb_lld_nak_statistics_fields
#endif

/**
 * @brief   Test mode field of the driver object.
 */
#if (CH32_USB_USBHS_HIGH_SPEED == TRUE) || defined(__DOXYGEN__)
#define usb_lld_test_mode_fields                                            \
  /* A test mode has been entered, the controller is not a device any       \
     more and the driver does not access the endpoints.*/                   \
  bool                          test_mode;
#else
#define usb_lld_test_mode_fields
#endif

#define usb_lld_driver_fields                                               \
  /* Pointer to the USBHS registers block.*/                                \
  wch_usbhs_t                   *usbhs;                                     \
  /* Next allocation offset in the endpoint buffers pool.*/                 \
  uint16_t                      noffset;                                    \
  /* The bus is in suspend state: MIS_ST as read at the last suspend        \
     interrupt, cleared by a bus reset and when the device is detached.*/   \
  bool                          suspended;                                  \
  /* The link is up, the negotiated speed is known.*/                       \
  bool                          link_ready;                                 \
  /* The link is a high speed one, valid when link_ready is set.*/          \
  bool                          high_speed;                                 \
  /* Last SETUP packet, taken out of the buffer shared by all the endpoint  \
     zero traffic.*/                                                        \
  uint8_t                       setup_pkt[8];                               \
  /* A busy SIE deferred the current endpoint zero IN packet.*/             \
  bool                          ep0_in_pending;                             \
  /* Retries of the deferred packet made by pending the interrupt.*/        \
  uint8_t                       ep0_in_retries;                             \
  /* The SOF interrupt is enabled only to retry the deferred packet.*/      \
  bool                          ep0_in_sof;                                 \
  usb_lld_nak_statistics_fields                                             \
  usb_lld_test_mode_fields                                                  \
  /* Endpoints hardware contexts, index zero is endpoint zero.*/            \
  wch_usbhs_ep_context_t        epd[USB_MAX_ENDPOINTS + 1U]

/**
 * @brief   Returns the current frame number.
 * @note    At high speed the microframe number is not included.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The current frame number.
 *
 * @notapi
 */
#define usb_lld_get_frame_number(usbp)                                      \
  ((usbp)->usbhs->FRAME_NO & USBHS_FRAME_NO_MASK)

/**
 * @brief   Returns the exact size of a receive transaction.
 * @details The received size can be different from the size specified in
 *          @p usbStartReceiveI() because the last packet could have a size
 *          different from the expected one.
 * @pre     The OUT endpoint must have been configured in transaction mode
 *          in order to use this function.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 * @return              Received data size.
 *
 * @notapi
 */
#define usb_lld_get_transaction_size(usbp, ep)                              \
  ((usbp)->epc[ep]->out_state->rxcnt)

/**
 * @brief   Checks if the link with the host has been established.
 * @details The speed is negotiated during the bus reset, which ends some
 *          milliseconds after the reset event has been notified.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The link state.
 * @retval false        if the speed is not yet known.
 * @retval true         if the speed is known.
 * @note    Extension of this driver, not part of the USB driver API.
 *
 * @api
 */
#define usb_lld_is_link_ready(usbp) ((usbp)->link_ready)

/**
 * @brief   Returns the speed negotiated with the host.
 * @pre     The link must be up, see @p usb_lld_is_link_ready(). The host
 *          does not send requests before that.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The link speed.
 * @retval false        if the link is a full speed one.
 * @retval true         if the link is a high speed one.
 * @note    Extension of this driver, not part of the USB driver API.
 *
 * @api
 */
#define usb_lld_is_high_speed(usbp) ((usbp)->high_speed)

#if (CH32_USB_USBHS_HIGH_SPEED == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Checks whether a test mode can be entered.
 * @details The test modes exist on a high speed link only, the speed is the
 *          negotiated one: the controller falls back to full speed when the
 *          host does not support the high one.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] selector  test mode selector
 * @return              The test mode availability.
 *
 * @notapi
 */
#define usb_lld_check_test_mode(usbp, selector)                             \
  ((usbp)->link_ready && (usbp)->high_speed &&                              \
   ((selector) >= USB_TEST_MODE_J) && ((selector) <= USB_TEST_MODE_PACKET))

/**
 * @brief   Enters a test mode.
 * @note    The USB specification leaves a test mode by a power cycle only.
 *          Stopping the driver also leaves it, a firmware escape outside the
 *          specification.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] selector  test mode selector
 *
 * @notapi
 */
#define usb_lld_set_test_mode(usbp, selector)                               \
  usb_lld_enter_test_mode(usbp, selector)

/**
 * @brief   Checks whether a test mode has been entered.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The test mode state.
 *
 * @notapi
 */
#define usb_lld_in_test_mode(usbp) ((usbp)->test_mode)
#else
#define usb_lld_in_test_mode(usbp) false
#endif

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if (CH32_USB_USE_USBHS == TRUE) && !defined(__DOXYGEN__)
extern hal_usb_driver_c USBD1;
#endif

#if (CH32_USB_USE_USBHS2 == TRUE) && !defined(__DOXYGEN__)
extern hal_usb_driver_c USBD2;
#endif

#if (USB_USE_CONFIGURATIONS == TRUE) && !defined(__DOXYGEN__)
extern struct usb_configurations usb_configurations;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void usb_lld_init(void);
  const hal_usb_config_t *usb_lld_setcfg(hal_usb_driver_c *usbp,
                                         const hal_usb_config_t *config);
  const hal_usb_config_t *usb_lld_selcfg(hal_usb_driver_c *usbp,
                                         unsigned cfgnum);
  msg_t usb_lld_start(hal_usb_driver_c *usbp);
  void usb_lld_stop(hal_usb_driver_c *usbp);
  void usb_lld_reset(hal_usb_driver_c *usbp);
  void usb_lld_set_address(hal_usb_driver_c *usbp);
  void usb_lld_init_endpoint(hal_usb_driver_c *usbp, usbep_t ep);
  void usb_lld_disable_endpoints(hal_usb_driver_c *usbp);
  usbepstatus_t usb_lld_get_status_in(hal_usb_driver_c *usbp, usbep_t ep);
  usbepstatus_t usb_lld_get_status_out(hal_usb_driver_c *usbp, usbep_t ep);
  void usb_lld_read_setup(hal_usb_driver_c *usbp, usbep_t ep, uint8_t *buf);
  void usb_lld_start_out(hal_usb_driver_c *usbp, usbep_t ep);
  void usb_lld_start_in(hal_usb_driver_c *usbp, usbep_t ep);
  void usb_lld_stall_out(hal_usb_driver_c *usbp, usbep_t ep);
  void usb_lld_stall_in(hal_usb_driver_c *usbp, usbep_t ep);
  void usb_lld_clear_out(hal_usb_driver_c *usbp, usbep_t ep);
  void usb_lld_clear_in(hal_usb_driver_c *usbp, usbep_t ep);
  void usb_lld_serve_interrupt(hal_usb_driver_c *usbp);
  void usb_lld_connect_bus(hal_usb_driver_c *usbp);
  void usb_lld_disconnect_bus(hal_usb_driver_c *usbp);
  void usb_lld_wakeup_host(hal_usb_driver_c *usbp);
#if CH32_USB_USBHS_HIGH_SPEED == TRUE
  void usb_lld_enter_test_mode(hal_usb_driver_c *usbp, uint8_t selector);
#endif
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_USB == TRUE */

#endif /* HAL_USB_LLD_H */

/** @} */
