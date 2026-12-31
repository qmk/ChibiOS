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
 * @file    USBFSv2/hal_usb_lld.h
 * @brief   WCH USBFS (CH32X035, CH592, CH572 and CH570) USB subsystem low
 *          level driver header.
 * @details On CH32X035 starting USB takes over PC16 (D-) and PC17 (D+) and
 *          sets the transceiver supply and pull-up in AFIO. Stopping
 *          leaves both pads as floating inputs. Reconfigure them before
 *          reuse.
 * @details On CH592 starting USB gives PB10 (D-) and PB11 (D+) to the
 *          transceiver, bit @p CH5_PIN_USB_IE of @p CH5_PIN_ANALOG_IE,
 *          and clears @p CH5_UDP_PU_EN in the same register so that the
 *          controller alone switches the D+ pull-up. Stopping clears both
 *          bits. The GPIO configuration of the two pads is not touched.
 * @details On CH572 and CH570 the data lines are the debug pins, PA0 is
 *          SWDIO and D-, PA1 is SWCLK and D+. Starting USB makes both pads
 *          floating inputs, turns the debug interface off and gives the
 *          pads to the transceiver in @p CH5_PIN_ALTERNATE. A debug probe
 *          loses the device until the device is reset. Stopping leaves both
 *          pads as floating inputs and the debug interface off, a host can
 *          be attached. The application can set @p CH5_PIN_DEBUG_EN.
 * @note    Isochronous endpoints are unsupported. Check packet sizes and
 *          the endpoint buffer budget with assertions enabled.
 *
 * @addtogroup USB
 * @{
 */

#ifndef HAL_USB_LLD_H
#define HAL_USB_LLD_H

#if (HAL_USE_USB == TRUE) || defined(__DOXYGEN__)

#include "wch_usbfs.h"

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

#if (WCH_USBFS_CH5 == TRUE) && !defined(__DOXYGEN__)
/* USB is clocked from the PLL, which the PLL profiles of HCLK keep
   powered. All of them run at 48MHz or more, fast enough for the endpoint
   zero guarded stores, see usb_ep0_try_in().*/
#if !CH5_HAS_USBFS || !CH5_USB_USE_USBFS
#error "USB driver activated without USBFS"
#endif
#if CH5_HCLK < 48000000U
#error "USBFS requires a PLL profile of at least 48MHz"
#endif
#if !defined(WCH_USBFS_DEBUG_PINS)
#error "WCH_USBFS_DEBUG_PINS not defined in registry"
#endif
#if !defined(WCH_USBFS_SRAM_SIZE)
#error "WCH_USBFS_SRAM_SIZE not defined in registry"
#endif
#if !defined(CH5_IRQ_USBFS_PRIORITY)
#error "CH5_IRQ_USBFS_PRIORITY not defined"
#endif
#define WCH_USBFS_USE                       CH5_USB_USE_USBFS
#define WCH_USBFS_HCLK                      CH5_HCLK
#define WCH_USBFS_IRQ                       CH5_USBFS_NUMBER
#define WCH_USBFS_HANDLER                   CH5_USBFS_HANDLER
#define WCH_USBFS_PRIORITY                  CH5_IRQ_USBFS_PRIORITY
#define WCH_USBFS_SOF_NOTIFY                CH5_USB_USBFS_SOF_NOTIFY
#define WCH_USBFS_BUFFERS_SIZE              CH5_USB_USBFS_BUFFERS_SIZE
#define WCH_USBFS_WAKEUP_DURATION           CH5_USB_USBFS_WAKEUP_DURATION
#else
/**
 * @name    CH32 configuration options
 * @{
 */
/**
 * @brief   USB driver enable switch.
 * @details If set to @p TRUE the support for the USBFS controller is
 *          included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_USB_USE_USBFS) || defined(__DOXYGEN__)
#define CH32_USB_USE_USBFS                  FALSE
#endif

/**
 * @brief   Supply voltage of the device, 5V.
 * @details If set to @p TRUE the transceiver output goes through its
 *          regulator, limited to about 3.3V, and the D+ pull-up is the 10k
 *          one: the setting for a VDD above 4V. If set to @p FALSE the
 *          transceiver is supplied directly by VDD and the D+ pull-up is the
 *          1.5k one: the setting for a VDD of 3.3V. Reference manual
 *          section 8.3.2.4, AFIO_CTLR.
 * @note    The default is @p TRUE. At 5V the 3.3V setting would drive the
 *          data lines at VDD. At 3.3V the 5V setting works until the bus is
 *          suspended: the device was seen to stop answering after the
 *          resume.
 */
#if !defined(CH32_USB_USBFS_VDD_5V) || defined(__DOXYGEN__)
#define CH32_USB_USBFS_VDD_5V               TRUE
#endif

/**
 * @brief   Start of frame notification switch.
 * @details If set to @p TRUE the binder, when there is one, is notified
 *          every millisecond while the bus is active. If set to @p FALSE
 *          the events are not notified, for applications whose services do
 *          not use them.
 * @note    The USB serial service flushes its output buffer from the start
 *          of frame notification.
 * @note    The notification does not come from the controller start of
 *          frame interrupt, which the reference manual marks as reserved
 *          and WCH's code does not use. A virtual timer of the kernel makes the
 *          interrupt of the controller pending every millisecond instead,
 *          the notification is sent from the interrupt handler. It is not
 *          synchronized with the frames of the bus.
 */
#if !defined(CH32_USB_USBFS_SOF_NOTIFY) || defined(__DOXYGEN__)
#define CH32_USB_USBFS_SOF_NOTIFY           TRUE
#endif

/**
 * @brief   Size of the endpoint buffers pool in bytes.
 * @details Each endpoint other than zero and four takes 64 bytes for each
 *          direction in use when it is initialized, the size the controller
 *          gives to a buffer. Endpoint four has its buffers in a fixed area
 *          after the endpoint zero one. Endpoints that do not fit are a
 *          programming error, caught by an assertion.
 * @note    The default holds twelve directions, all the endpoints but four
 *          with both of them.
 */
#if !defined(CH32_USB_USBFS_BUFFERS_SIZE) || defined(__DOXYGEN__)
#define CH32_USB_USBFS_BUFFERS_SIZE         768U
#endif

/**
 * @brief   Duration of the resume signalling sent to the host, in
 *          milliseconds.
 * @note    The USB specification requires 1 to 15 milliseconds. The value
 *          rounded up to whole system ticks must be 2 to 14 milliseconds,
 *          a margin for the latency of the timer.
 */
#if !defined(CH32_USB_USBFS_WAKEUP_DURATION) || defined(__DOXYGEN__)
#define CH32_USB_USBFS_WAKEUP_DURATION      8U
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/* Registry checks for robustness.*/
#if !defined(CH32_HAS_USBFS)
#error "CH32_HAS_USBFS not defined in registry"
#endif

/* Device selection checks.*/
#if CH32_USB_USE_USBFS && !CH32_HAS_USBFS
#error "USBFS not present in the selected device"
#endif

#if !CH32_USB_USE_USBFS
#error "USB driver activated but no USB peripheral assigned"
#endif

/* IRQ priority checks. The USB vector handler interacts with the kernel,
   therefore a kernel-compatible priority is required.*/
#if !defined(CH32_IRQ_USBFS_PRIORITY)
#error "CH32_IRQ_USBFS_PRIORITY not defined in xmcuconf.h"
#endif

/* An endpoint zero IN packet is written in the buffer shortly after the
   check that no SETUP packet is being received, see usb_ep0_try_in(), and
   the time between the two grows as HCLK falls. The guard was measured on
   the CH32X035 at 24MHz and 48MHz only.*/
#if CH32_USB_USE_USBFS && (CH32_HCLK < 24000000U)
#error "USBFS requires CH32_HCLK of at least 24MHz"
#endif

#define WCH_USBFS_USE                       CH32_USB_USE_USBFS
#define WCH_USBFS_HCLK                      CH32_HCLK
#define WCH_USBFS_IRQ                       CH32_USBFS_NUMBER
#define WCH_USBFS_HANDLER                   CH32_USBFS_HANDLER
#define WCH_USBFS_PRIORITY                  CH32_IRQ_USBFS_PRIORITY
#define WCH_USBFS_SOF_NOTIFY                CH32_USB_USBFS_SOF_NOTIFY
#define WCH_USBFS_BUFFERS_SIZE              CH32_USB_USBFS_BUFFERS_SIZE
#define WCH_USBFS_WAKEUP_DURATION           CH32_USB_USBFS_WAKEUP_DURATION
#endif

#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(WCH_USBFS_PRIORITY)
#error "Invalid IRQ priority assigned to USBFS"
#endif

#if WCH_USBFS_CH5 == TRUE
#if (WCH_USBFS_BUFFERS_SIZE == 0U) || ((WCH_USBFS_BUFFERS_SIZE % 64U) != 0U)
#error "USBFS buffer size must be a positive multiple of 64"
#endif
#elif (WCH_USBFS_BUFFERS_SIZE % 64U) != 0U
#error "CH32_USB_USBFS_BUFFERS_SIZE must be a multiple of 64"
#endif

/* Both edges run on timer expiry. Reserve 1ms for interrupt latency at
   each end of the USB 1..15ms range, including rounding to whole ticks.*/
#define WCH_USBFS_WAKE_TICKS                                               \
  (((WCH_USBFS_WAKEUP_DURATION) * (CH_CFG_ST_FREQUENCY) + 999U) / 1000U)
#if (WCH_USBFS_WAKE_TICKS * 1000U < 2U * (CH_CFG_ST_FREQUENCY)) ||         \
    (WCH_USBFS_WAKE_TICKS * 1000U > 14U * (CH_CFG_ST_FREQUENCY))
#error "USBFS wakeup must round to 2..14ms at the system tick rate"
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
} wch_usbfs_ep_side_t;

/**
 * @brief   Type of the hardware context of an endpoint pair.
 */
typedef struct {
  /**
   * @brief   IN direction context.
   */
  wch_usbfs_ep_side_t           in;
  /**
   * @brief   OUT direction context.
   */
  wch_usbfs_ep_side_t           out;
} wch_usbfs_ep_context_t;

/**
 * @brief   Type of the phase of a remote wake-up request.
 */
typedef enum {
  WCH_USBFS_WAKE_IDLE = 0,          /**< No request in progress.            */
  WCH_USBFS_WAKE_GUARD = 1,         /**< Waiting for the bus idle time.     */
  WCH_USBFS_WAKE_DRIVE = 2,         /**< Driving the K state.               */
  WCH_USBFS_WAKE_SETTLE = 3,        /**< K released, bus state not valid.   */
  WCH_USBFS_WAKE_CHECK = 4          /**< Bus state check due in the handler.*/
} wch_usbfs_wake_phase_t;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the USB configuration structure.
 */
#define usb_lld_config_fields

/**
 * @brief   Low level fields of the USB driver structure, CH5 only.
 */
#if (WCH_USBFS_CH5 == TRUE) || defined(__DOXYGEN__)
#define usb_lld_driver_ch5_fields                                           \
  /* The device was detached while the interrupt handler was serving a      \
     transaction, a SETUP packet behind it is discarded with it.*/          \
  bool                          discard_after_token;
#else
#define usb_lld_driver_ch5_fields
#endif

/**
 * @brief   Low level fields of the USB driver structure.
 */
#define usb_lld_driver_fields                                               \
  /* Pointer to the USBFS registers block.*/                                \
  wch_usbfs_t                   *usbfs;                                     \
  /* Next allocation offset in the endpoint buffers pool.*/                 \
  uint16_t                      noffset;                                    \
  /* The bus is in suspend state: MIS_ST as read at the last suspend        \
     interrupt or after a remote wake-up, cleared by a transaction, a bus   \
     reset and when the device is detached.*/                               \
  bool                          suspended;                                  \
  /* Remote wake-up timer. The start of frame timer can be in use for a     \
     deferred endpoint zero packet.*/                                       \
  virtual_timer_t               wake_vt;                                    \
  /* Realtime counter at the start of the current wake-up phase.*/          \
  rtcnt_t                       wake_since;                                 \
  /* Phase of the remote wake-up request.*/                                 \
  volatile wch_usbfs_wake_phase_t wake_phase;                               \
  /* The transaction flagged in INT_ST is being served by the interrupt     \
     handler, it is not a new one.*/                                        \
  bool                          serving;                                    \
  /* Start of frame notification due, set by the timer.*/                   \
  volatile bool                 sof_due;                                    \
  /* Start of frame notification timer. Without the notification, the      \
     timer that paces the retries of a deferred endpoint zero packet.*/     \
  virtual_timer_t               sof_vt;                                     \
  /* Last SETUP packet, taken out of the buffer shared by all the endpoint  \
     zero traffic.*/                                                        \
  uint8_t                       setup_pkt[8];                               \
  /* Endpoint zero IN packet waiting for the shared buffer.*/               \
  bool                          ep0_in_pending;                             \
  /* Retries of the deferred packet made by pending the interrupt.*/        \
  uint8_t                       ep0_in_retries;                             \
  /* A retry of the deferred packet is due, set by the timer after the      \
     immediate retries.*/                                                   \
  volatile bool                 ep0_in_due;                                 \
  usb_lld_driver_ch5_fields                                                 \
  /* Endpoints hardware contexts, index zero is endpoint zero.*/            \
  wch_usbfs_ep_context_t        epd[USB_MAX_ENDPOINTS + 1U]

/**
 * @brief   Returns the current frame number.
 * @note    The controller does not expose the frame number in device mode,
 *          zero is returned.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The current frame number.
 *
 * @notapi
 */
#define usb_lld_get_frame_number(usbp) ((void)(usbp), 0U)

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

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if (WCH_USBFS_USE == TRUE) && !defined(__DOXYGEN__)
extern hal_usb_driver_c USBD1;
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
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_USB == TRUE */

#endif /* HAL_USB_LLD_H */

/** @} */
