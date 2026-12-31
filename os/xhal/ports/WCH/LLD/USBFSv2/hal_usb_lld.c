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
 * @file    USBFSv2/hal_usb_lld.c
 * @brief   WCH USBFS (CH32X035, CH592, CH572 and CH570) USB subsystem low
 *          level driver source.
 * @details The controller reports one transaction at a time: the transfer
 *          flag, the endpoint and the token in @p INT_ST and the received
 *          size in @p RX_LEN all describe the last one, and with
 *          @p INT_BUSY set it answers NAK to the host until the flag has
 *          been cleared (CH32X035 section 18.2.1.1, CH592 section 17.2.1,
 *          CH572 section 16.2.1).
 *          The interrupt handler serves the transaction and clears the
 *          flag last. A SETUP packet is not answered NAK: it is received
 *          in the endpoint zero buffer while the flag is set and is
 *          reported once the flag has been cleared. On CH32X035 at 24
 *          and 48 MHz @p INT_ST.SETUP_ACT was seen set before the SIE was
 *          free again.
 *
 * @addtogroup USB
 * @{
 */

#include <stddef.h>
#include <string.h>

#include "hal.h"

#if (HAL_USE_USB == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   Endpoint zero packet size.
 */
#define EP0_MAX_SIZE                        64U

/**
 * @brief   Size of a buffer of the controller, also the largest packet.
 */
#define USBFS_BUFFER_SIZE                   64U

/**
 * @brief   Retries of a deferred endpoint zero IN packet made at once.
 * @details Each retry pends the interrupt again. Past this number the
 *          packet is retried once a millisecond, so that a controller that
 *          stays busy does not keep the interrupt handler running. A
 *          transaction of another endpoint also retries it once, while the
 *          controller answers NAK.
 */
#define USBFS_EP0_IN_RETRIES                8U

/**
 * @brief   Interrupt sources always enabled while the driver is active.
 */
#define USBFS_INT_DEFAULT                   (USBFS_INT_BUS_RST  |           \
                                             USBFS_INT_TRANSFER |           \
                                             USBFS_INT_SUSPEND)

/**
 * @brief   Transmit control field for a data PID.
 */
#define USBFS_EP_T_TOG_PID(pid)                                             \
  (((pid) != 0U) ? USBFS_EP_T_TOG : 0U)

/**
 * @brief   Receive control field for a data PID.
 */
#define USBFS_EP_R_TOG_PID(pid)                                             \
  (((pid) != 0U) ? USBFS_EP_R_TOG : 0U)

#if WCH_USBFS_CH5 == FALSE
/**
 * @brief   Pull-up mode of the D+ line when attached, AFIO_CTLR.UDP_PUE.
 */
#if (CH32_USB_USBFS_VDD_5V == TRUE) || defined(__DOXYGEN__)
#define USBFS_PUE_ATTACHED                  2U
#else
#define USBFS_PUE_ATTACHED                  3U
#endif
#endif

/**
 * @brief   Idle time of the bus after the suspend is found and before the
 *          resume signalling.
 */
#define USB_WAKEUP_IDLE_TIME                TIME_MS2I(2)

/**
 * @brief   Time @p SIE_FREE must read set without a break to be believed.
 * @details Longer than the 16 bit times, 1.33us at full speed, of the
 *          longest gap between two packets of a transaction.
 */
#define USB_SIE_FREE_TIME                   US2RTC(WCH_USBFS_HCLK, 2U)

/**
 * @brief   Longest wait for the SIE to be idle.
 * @details Two transactions of 64 bytes, a transaction measured holds the
 *          SIE for up to 54us: a wait that runs out finds the SIE busy with
 *          a transaction started after the caller's change.
 */
#define USB_SIE_WAIT_TIME                   US2RTC(WCH_USBFS_HCLK, 100U)

/**
 * @brief   Data lines, PC16 is D- and PC17 is D+.
 * @note    The pads are configured through @p CFGXR and @p BSXR, the
 *          registers of the pads 16 to 23 of the port.
 */
#define USBFS_DM_PAD                        0U
#define USBFS_DP_PAD                        1U

/**
 * @brief   Pad mode field for a floating input, reference manual section
 *          8.3.2.4.
 */
#define USBFS_PAD_FLOATING                  4U

/**
 * @brief   Pad mode field for an input with pull-up or pull-down, the
 *          output data bit selecting which.
 */
#define USBFS_PAD_PULL                      8U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   USB1 driver identifier.
 */
#if (WCH_USBFS_USE == TRUE) || defined(__DOXYGEN__)
hal_usb_driver_c USBD1;

static const hal_usb_config_t default_usb_config = {
};
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   EP0 state.
 * @note    It is an union because IN and OUT endpoints are never used at the
 *          same time for EP0.
 */
static union {
  /**
   * @brief   IN EP0 state.
   */
  USBInEndpointState in;
  /**
   * @brief   OUT EP0 state.
   */
  USBOutEndpointState out;
} ep0_state;

/**
 * @brief   EP0 initialization structure.
 */
static const USBEndpointConfig ep0config = {
  .ep_mode          = USB_EP_MODE_TYPE_CTRL,
  .setup_cb         = _usb_ep0setup,
  .in_cb            = _usb_ep0in,
  .out_cb           = _usb_ep0out,
  .in_maxsize       = (uint16_t)EP0_MAX_SIZE,
  .out_maxsize      = (uint16_t)EP0_MAX_SIZE,
  .in_state         = &ep0_state.in,
  .out_state        = &ep0_state.out,
  .ep_buffers       = 1U,
  .setup_buf        = NULL
};

/**
 * @brief   Endpoint zero and endpoint four buffers.
 * @note    The controller has a single buffer for SETUP packets, OUT data
 *          and IN data of endpoint zero. The buffers of endpoint four
 *          follow it, OUT first, at the address of endpoint zero.
 */
static uint32_t ep0_buffer[(3U * USBFS_BUFFER_SIZE) / 4U];

/**
 * @brief   Buffers pool of the other endpoints.
 * @note    The controller requires buffers aligned to four bytes.
 */
static uint32_t ep_buffers[WCH_USBFS_BUFFERS_SIZE / 4U];

/**
 * @brief   Bits of the endpoint mode registers.
 * @details Index is the endpoint number: the register, offset from
 *          @p UEP4_1_MOD, and the transmit and receive enable bits.
 */
static const struct {
  uint8_t                       reg;
  uint8_t                       tx;
  uint8_t                       rx;
} ep_mode_bits[USB_MAX_ENDPOINTS + 1U] = {
  {0U, 0U,                          0U},
  {0U, (uint8_t)USBFS_UEP1_TX_EN,   (uint8_t)USBFS_UEP1_RX_EN},
  {1U, (uint8_t)USBFS_UEP2_TX_EN,   (uint8_t)USBFS_UEP2_RX_EN},
  {1U, (uint8_t)USBFS_UEP3_TX_EN,   (uint8_t)USBFS_UEP3_RX_EN},
  {0U, (uint8_t)USBFS_UEP4_TX_EN,   (uint8_t)USBFS_UEP4_RX_EN},
  {2U, (uint8_t)USBFS_UEP5_TX_EN,   (uint8_t)USBFS_UEP5_RX_EN},
  {2U, (uint8_t)USBFS_UEP6_TX_EN,   (uint8_t)USBFS_UEP6_RX_EN},
  {2U, (uint8_t)USBFS_UEP7_TX_EN,   (uint8_t)USBFS_UEP7_RX_EN}
};

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Takes a buffer from the endpoints buffers pool.
 * @pre     The space has been checked by the caller.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] size      buffer size, a multiple of four
 * @return              The buffer pointer.
 */
static uint8_t *usb_buffer_alloc(hal_usb_driver_c *usbp, size_t size) {
  uint8_t *p;

  p = (uint8_t *)ep_buffers + usbp->noffset;
  usbp->noffset = (uint16_t)(usbp->noffset + size);

  return p;
}

/**
 * @brief   Sets the buffer address of an endpoint.
 * @details CH5 maps a 16-bit DMA offset into the SRAM window at 0x20000000.
 *          Only the two aligned staging arrays are passed to the controller.
 *
 * @param[out] slot     pointer to the DMA address register
 * @param[in] buffer    pointer to the buffer
 */
static inline void usb_set_dma(wch_usbfs_dma_t *slot, const void *buffer) {

#if WCH_USBFS_CH5 == TRUE
  slot->ADDR = (uint16_t)((uintptr_t)buffer - 0x20000000U);
#else
  *slot = (uint32_t)buffer;
#endif
}

#if WCH_USBFS_CH5 == TRUE
/**
 * @brief   Checks if a buffer can be used by the controller DMA.
 *
 * @param[in] buffer    pointer to the buffer
 * @param[in] size      buffer size in bytes
 * @return              The check result.
 * @retval false        if the buffer is misaligned or not entirely in SRAM.
 * @retval true         if the buffer can be used.
 */
static bool usb_dma_valid(const void *buffer, size_t size) {
  uintptr_t start = (uintptr_t)buffer;

  return ((start & 3U) == 0U) && (start >= 0x20000000U) &&
         (size <= WCH_USBFS_SRAM_SIZE) &&
         ((start - 0x20000000U) <= (WCH_USBFS_SRAM_SIZE - size));
}
#endif

/**
 * @brief   Registers of an endpoint.
 *
 * @param[in] u         pointer to the registers block
 * @param[in] ep        endpoint number
 * @return              The endpoint registers.
 */
static inline wch_usbfs_ep_t *usb_ep_regs(wch_usbfs_t *u, usbep_t ep) {

  return (ep < 5U) ? &u->UEP[ep] : &u->UEP_H[ep - 5U];
}

/**
 * @brief   Mode register of an endpoint.
 *
 * @param[in] u         pointer to the registers block
 * @param[in] ep        endpoint number, one to seven
 * @return              The mode register.
 */
static inline volatile uint8_t *usb_ep_mode(wch_usbfs_t *u, usbep_t ep) {

  switch (ep_mode_bits[ep].reg) {
  case 0U:
    return &u->UEP4_1_MOD;
  case 1U:
    return &u->UEP2_3_MOD;
  default:
    return &u->UEP567_MOD;
  }
}

/**
 * @brief   Writes the transmit half of an endpoint control register.
 *
 * @param[in] u         pointer to the registers block
 * @param[in] ep        endpoint number
 * @param[in] bits      toggle and response of the transmit direction
 */
static inline void usb_write_tx(wch_usbfs_t *u, usbep_t ep, uint32_t bits) {
  wch_usbfs_ep_t *r = usb_ep_regs(u, ep);

  r->CTRL = (uint16_t)((r->CTRL & USBFS_EP_R_MASK) | bits);
}

/**
 * @brief   Writes the receive half of an endpoint control register.
 *
 * @param[in] u         pointer to the registers block
 * @param[in] ep        endpoint number
 * @param[in] bits      toggle and response of the receive direction
 */
static inline void usb_write_rx(wch_usbfs_t *u, usbep_t ep, uint32_t bits) {
  wch_usbfs_ep_t *r = usb_ep_regs(u, ep);

  r->CTRL = (uint16_t)((r->CTRL & USBFS_EP_T_MASK) | bits);
}

/**
 * @brief   Checks if a transaction is waiting to be served.
 * @details While the interrupt handler serves a transaction the flag is
 *          that one's, it is not reported.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] st        token and endpoint fields of @p INT_ST to match
 * @return              The check result.
 */
static bool usb_is_pending(hal_usb_driver_c *usbp, uint32_t st) {
  wch_usbfs_t *u = usbp->usbfs;

  return (bool)(!usbp->serving &&
                ((u->INT_FG & USBFS_INT_TRANSFER) != 0U) &&
                ((u->INT_ST & (USBFS_INT_ST_TOKEN_MASK |
                               USBFS_INT_ST_ENDP_MASK)) == st));
}

/**
 * @brief   Checks if a transaction status is the one of a SETUP packet.
 *
 * @param[in] st        value of @p INT_ST
 * @return              The check result.
 */
static inline bool usb_is_setup(uint8_t st) {

#if WCH_USBFS_CH5 == TRUE
  return (st & (USBFS_INT_ST_TOKEN_MASK | USBFS_INT_ST_SETUP_ACT)) ==
         (USBFS_INT_ST_TOKEN_SETUP | USBFS_INT_ST_SETUP_ACT);
#else
  return (st & USBFS_INT_ST_TOKEN_MASK) == USBFS_INT_ST_TOKEN_SETUP;
#endif
}

/**
 * @brief   Checks if a SETUP packet is waiting to be served.
 * @details The packet is in the endpoint zero buffer, until the interrupt
 *          handler has taken it the buffer must not be written.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The check result.
 */
static inline bool usb_setup_is_pending(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;

  /* SETUP can retain the preceding endpoint number. On CH5 it can
     also coexist with an earlier token until that token is acknowledged.*/
  return (bool)(!usbp->serving &&
                ((u->INT_FG & USBFS_INT_TRANSFER) != 0U) &&
                usb_is_setup(u->INT_ST));
}

#if WCH_USBFS_CH5 == TRUE
/**
 * @brief   Gives the data lines to the transceiver.
 * @details The forced D+ pull-up is turned off, the controller alone
 *          attaches the device. Data lines shared with the debug interface
 *          are floating inputs before it releases them, CH572 tables 7-5
 *          and 7-9. The controller is reset first, with its pull-up off, in
 *          case earlier code left it running.
 * @note    Called with the kernel locked, the registers are shared with the
 *          PAL driver and the board code.
 */
static void usb_acquire_pins(void) {

#if WCH_USBFS_DEBUG_PINS == TRUE
  USBD1.usbfs->BASE_CTRL = (uint8_t)(USBFS_BASE_CTRL_RST_SIE |
                                     USBFS_BASE_CTRL_CLR_ALL);
  GPIOA->DIR &= ~CH5_USB_PADS;
  GPIOA->PU &= ~CH5_USB_PADS;
  GPIOA->PD_DRV &= ~CH5_USB_PADS;
  /* The low bits turn off the digital input of the pad with that number.*/
  CH5_PIN_ALTERNATE = (CH5_PIN_ALTERNATE &
                       ~(CH5_PIN_DEBUG_EN | CH5_UDP_PU_EN | CH5_USB_PADS)) |
                      CH5_PIN_USB_EN;
#else
  CH5_PIN_ANALOG_IE = (CH5_PIN_ANALOG_IE & ~CH5_UDP_PU_EN) | CH5_PIN_USB_IE;
#endif
}

/**
 * @brief   Takes the data lines back from the transceiver.
 * @details The pull-downs of the controller also act on GPIO pads, they are
 *          turned off as after a reset. The debug interface stays off, its
 *          pull-up on D- shows a host a low-speed device.
 * @note    Called with the kernel locked, see @p usb_acquire_pins().
 */
static void usb_release_pins(void) {

#if WCH_USBFS_DEBUG_PINS == TRUE
  USBD1.usbfs->UDEV_CTRL = (uint8_t)USBFS_UDEV_CTRL_PD_DIS;
  CH5_PIN_ALTERNATE &= ~(CH5_PIN_USB_EN | CH5_UDP_PU_EN);
#else
  CH5_PIN_ANALOG_IE &= ~(CH5_PIN_USB_IE | CH5_UDP_PU_EN);
#endif
}

/**
 * @brief   Starts driving the K state.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_drive_resume(hal_usb_driver_c *usbp) {

  usbp->usbfs->UDEV_CTRL |= USBFS_UDEV_CTRL_LOW_SPEED;
}

/**
 * @brief   Stops driving the K state.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_release_resume(hal_usb_driver_c *usbp) {

  usbp->usbfs->UDEV_CTRL &= ~USBFS_UDEV_CTRL_LOW_SPEED;
}
#else
/**
 * @brief   Sets the pull-up mode of the data lines.
 *
 * @param[in] dp        D+ pull-up mode, AFIO_CTLR.UDP_PUE
 * @param[in] dm        D- pull-up mode, AFIO_CTLR.UDM_PUE
 */
static void usb_set_pullups(uint32_t dp, uint32_t dm) {

  AFIO->CTLR = (AFIO->CTLR & ~(AFIO_CTLR_UDP_PUE | AFIO_CTLR_UDM_PUE)) |
               (dp << AFIO_CTLR_UDP_PUE_Pos) | (dm << AFIO_CTLR_UDM_PUE_Pos);
}

/**
 * @brief   Sets the mode of the data line pads.
 * @details @p dm and @p dp are the mode fields of the two pads. A pad with
 *          a pull is pulled up if its @p up argument is set.
 *
 * @param[in] dm        D- pad mode field
 * @param[in] dp        D+ pad mode field
 * @param[in] dm_up     D- pulled up
 * @param[in] dp_up     D+ pulled up
 */
static void usb_set_pads(uint32_t dm, uint32_t dp, bool dm_up, bool dp_up) {
  uint32_t set, clr;

  set = (dm_up ? (1U << USBFS_DM_PAD) : 0U) |
        (dp_up ? (1U << USBFS_DP_PAD) : 0U);
  clr = ((1U << USBFS_DM_PAD) | (1U << USBFS_DP_PAD)) & ~set;
  GPIOC->BSXR  = set | (clr << 16);
  GPIOC->CFGXR = (GPIOC->CFGXR & ~((0xFU << (USBFS_DM_PAD * 4U)) |
                                   (0xFU << (USBFS_DP_PAD * 4U)))) |
                 (dm << (USBFS_DM_PAD * 4U)) | (dp << (USBFS_DP_PAD * 4U));
}

/**
 * @brief   Starts driving the K state.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_drive_resume(hal_usb_driver_c *usbp) {

  (void)usbp;
  usb_set_pads(USBFS_PAD_PULL, USBFS_PAD_PULL, true, false);
  usb_set_pullups(0U, USBFS_PUE_ATTACHED);
}

/**
 * @brief   Stops driving the K state.
 * @note    The D+ pull-up comes back only if the device is still attached.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_release_resume(hal_usb_driver_c *usbp) {
  uint8_t ctrl = usbp->usbfs->BASE_CTRL;

  usb_set_pullups(((ctrl & USBFS_BASE_CTRL_DEV_PU_EN) != 0U) ?
                  USBFS_PUE_ATTACHED : 0U, 0U);
  usb_set_pads(USBFS_PAD_FLOATING, USBFS_PAD_PULL, false, true);
}
#endif

/**
 * @brief   Discards the transfer latched at a bus boundary.
 * @details CH592 section 17.2.1, CH572 section 16.2.1. If SETUP arrived on
 *          top of another token, the first acknowledgement exposes that
 *          SETUP with the idle token. Only discard this particular
 *          successor. The CH32X035 was measured to do the same, there the
 *          exposed SETUP has its own token (section 18.2.1.6).
 *
 * @param[in] u         pointer to the registers block
 * @param[in] flags     other interrupt flags to clear
 */
static void usb_discard_transfer(wch_usbfs_t *u, uint8_t flags) {
  bool pair = false;

  if ((u->INT_FG & USBFS_INT_TRANSFER) != 0U) {
    uint8_t st = u->INT_ST;

    pair = ((st & USBFS_INT_ST_SETUP_ACT) != 0U) && !usb_is_setup(st);
    flags |= USBFS_INT_TRANSFER;
  }
  u->INT_FG = flags;
  if (pair && ((u->INT_FG & USBFS_INT_TRANSFER) != 0U) &&
      usb_is_setup(u->INT_ST)) {
    u->INT_FG = (uint8_t)USBFS_INT_TRANSFER;
  }
}

/**
 * @brief   Cancels local resume including any delayed status check.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @iclass
 */
static void usb_cancel_wake_i(hal_usb_driver_c *usbp) {

  chVTResetI(&usbp->wake_vt);
  if (usbp->wake_phase == WCH_USBFS_WAKE_DRIVE) {
    usb_release_resume(usbp);
  }
  usbp->wake_phase = WCH_USBFS_WAKE_IDLE;
}

/**
 * @brief   Checks the permission and the live bus immediately before K.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The check result.
 */
static bool usb_can_wake(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;

  return (bool)((usbp->state == USB_SUSPENDED) && usbp->suspended &&
                ((usbp->status & 2U) != 0U) &&
                ((u->BASE_CTRL & USBFS_BASE_CTRL_DEV_PU_EN) != 0U) &&
                ((u->MIS_ST &
                  (USBFS_MIS_ST_SUSPEND | USBFS_MIS_ST_BUS_RST)) ==
                 USBFS_MIS_ST_SUSPEND) &&
                ((u->INT_FG & (USBFS_INT_BUS_RST | USBFS_INT_SUSPEND |
                               USBFS_INT_TRANSFER)) == 0U));
}

/**
 * @brief   Drives and releases K at timer expiry, independently of the
 *          requesting thread. Only the USB IRQ notifies the binder.
 *
 * @param[in] vtp       pointer to the virtual timer
 * @param[in] p         pointer to the @p hal_usb_driver_c object
 */
static void usb_wake_tick(virtual_timer_t *vtp, void *p) {
  hal_usb_driver_c *usbp = (hal_usb_driver_c *)p;
  rtcnt_t elapsed;

  chSysLockFromISR();
  /* QingKe replays missed ticks in one IRQ. Use the free-running HCLK
     counter to keep such ticks from shortening a physical interval.*/
  elapsed = (rtcnt_t)(chSysGetRealtimeCounterX() - usbp->wake_since);
  switch (usbp->wake_phase) {
  case WCH_USBFS_WAKE_GUARD:
    if (!usb_can_wake(usbp)) {
      usbp->wake_phase = WCH_USBFS_WAKE_IDLE;
    }
    else if (elapsed < MS2RTC(WCH_USBFS_HCLK, 2U)) {
      chVTDoSetI(vtp, 1U, usb_wake_tick, usbp);
    }
    else {
      usbp->wake_phase = WCH_USBFS_WAKE_DRIVE;
      usb_drive_resume(usbp);
      usbp->wake_since = chSysGetRealtimeCounterX();
      chVTDoSetI(vtp, WCH_USBFS_WAKE_TICKS, usb_wake_tick, usbp);
    }
    break;
  case WCH_USBFS_WAKE_DRIVE:
    if (elapsed < MS2RTC(WCH_USBFS_HCLK, 1U)) {
      chVTDoSetI(vtp, 1U, usb_wake_tick, usbp);
      break;
    }
    usb_release_resume(usbp);
    /* The controller detects the device's own line transitions. Give
       it time to report idle again if the host ignored the request.*/
    usbp->wake_phase = WCH_USBFS_WAKE_SETTLE;
    usbp->wake_since = chSysGetRealtimeCounterX();
    chVTDoSetI(vtp, TIME_MS2I(6), usb_wake_tick, usbp);
    break;
  case WCH_USBFS_WAKE_SETTLE:
    if (elapsed < MS2RTC(WCH_USBFS_HCLK, 5U)) {
      chVTDoSetI(vtp, 1U, usb_wake_tick, usbp);
      break;
    }
    usbp->wake_phase = WCH_USBFS_WAKE_CHECK;
    pficSetPending(WCH_USBFS_IRQ);
    break;
  default:
    break;
  }
  chSysUnlockFromISR();
}

/**
 * @brief   Waits until the SIE has finished the transaction in progress.
 * @details A transaction the SIE admitted before a change of the endpoint
 *          responses or modes is completed with the old settings and
 *          latches @p UIF_TRANSFER only at its end: once @p SIE_FREE has
 *          read set for @p USB_SIE_FREE_TIME its flag can be checked. On
 *          the CH32X035 the flag was measured set at the latest when
 *          @p SIE_FREE comes back.
 * @note    Busy wait of up to @p USB_SIE_WAIT_TIME, called with the kernel
 *          locked or from the interrupt handler.
 *
 * @param[in] u         pointer to the USBFS registers block
 */
static void usb_wait_sie_free(wch_usbfs_t *u) {
  rtcnt_t start, now, free_start;
  bool idle_seen;

  start = chSysGetRealtimeCounterX();
  free_start = start;
  idle_seen = false;
  do {
    bool idle = (bool)((u->MIS_ST & USBFS_MIS_ST_SIE_FREE) != 0U);

    now = chSysGetRealtimeCounterX();
    if (!idle) {
      idle_seen = false;
    }
    else if (!idle_seen) {
      idle_seen = true;
      free_start = now;
    }
    else if ((rtcnt_t)(now - free_start) >= USB_SIE_FREE_TIME) {
      return;
    }
  } while ((rtcnt_t)(now - start) < USB_SIE_WAIT_TIME);
}

/**
 * @brief   Transmit response of an endpoint direction that has no packet to
 *          send.
 *
 * @param[in] sidep     pointer to the endpoint direction context
 * @return              The response field value.
 */
static inline uint32_t usb_idle_tx(const wch_usbfs_ep_side_t *sidep) {

  return sidep->halted ? USBFS_EP_T_RES_STALL : USBFS_EP_T_RES_NAK;
}

/**
 * @brief   Receive response of an endpoint direction that is not waiting
 *          for a packet.
 *
 * @param[in] sidep     pointer to the endpoint direction context
 * @return              The response field value.
 */
static inline uint32_t usb_idle_rx(const wch_usbfs_ep_side_t *sidep) {

  return sidep->halted ? USBFS_EP_R_RES_STALL : USBFS_EP_R_RES_NAK;
}

/**
 * @brief   Guarded copy of the first two words of an endpoint zero packet.
 * @details With MIE masked: samples @p MIS_ST.SIE_FREE, then the register
 *          at offset @p off, and stores the two words only if the SIE was
 *          idle and none of the bits in @p mask was set.
 * @note    The instruction sequence is fixed so the compiler cannot insert
 *          a call or a spill in the interval.
 */
#define USBFS_EP0_GUARDED_STORE(off, mask)                                  \
  __asm__ volatile ("csrrci %[sts], mstatus, 8" __QINGKE_MASK_FENCE "\n\t"  \
                    "lbu %[idle], %[mis](%[usb])\n\t"                       \
                    "lbu %[flags], %[fg](%[usb])\n\t"                       \
                    "andi %[idle], %[idle], %[free]\n\t"                    \
                    "andi %[flags], %[flags], %[veto]\n\t"                  \
                    "beqz %[idle], 1f\n\t"                                  \
                    "bnez %[flags], 1f\n\t"                                 \
                    "sw %[a], 0(%[dst])\n\t"                                \
                    "sw %[b], 4(%[dst])\n"                                  \
                    "1: andi %[sts], %[sts], 8\n\t"                         \
                    "csrs mstatus, %[sts]"                                  \
                    : [sts] "=&r" (sts),                                    \
                      [idle] "=&r" (idle), [flags] "=&r" (flags)            \
                    : [usb] "r" (u), [dst] "r" (ep0_buffer),                \
                      [a] "r" (head[0]), [b] "r" (head[1]),                 \
                      [mis] "i" (offsetof(wch_usbfs_t, MIS_ST)),            \
                      [fg] "i" (off),                                       \
                      [free] "i" (USBFS_MIS_ST_SIE_FREE),                   \
                      [veto] "i" (mask)                                     \
                    : "memory")

/**
 * @brief   Tries to copy a packet of a control read.
 * @details Only the first two words overlap a SETUP. Sample the SIE first,
 *          then the flag that reports a received SETUP, so a transaction
 *          finishing in between also prevents the stores. A SETUP
 *          starting after the idle sample must still receive its data PID
 *          before writing data. Keep the two aligned stores within this
 *          interval. Prepare the source words first, even for a short or
 *          unaligned reply.
 *          Outside the transfer interrupt a received SETUP sets
 *          @p INT_FG.TRANSFER. Inside it the flag is already set by the
 *          transaction being served and the controller answers NAK to the
 *          host, but a SETUP is still received: its data lands while the
 *          SIE is busy, and @p INT_ST.SETUP_ACT was seen set a few
 *          microseconds later, before the SIE was free.
 * @note    CH32X035 uses 24 or 48 MHz and CH5 uses PLL clocks of 48 MHz
 *          or more. In advanced mode a fast interrupt must not stretch the
 *          interval.
 *
 * @param[in] u         pointer to the USBFS registers block
 * @param[in] src       first byte of the packet
 * @param[in] n         number of bytes, from one to 64
 * @param[in] serving   whether called from the transfer interrupt
 * @return              Whether the packet was copied.
 */
static bool usb_ep0_try_in(wch_usbfs_t *u, const uint8_t *src, size_t n,
                           bool serving) {
  uint32_t head[2] = {0U, 0U};
  unsigned attempt;

  memcpy(head, src, n < sizeof head ? n : sizeof head);
  /* The host may already be polling for IN. Give a short NAK handshake
     a chance to finish without repeatedly entering the USB interrupt.
     Leave longer waits to the interrupt handler.*/
  for (attempt = 0U; attempt < 8U; attempt++) {
    uint32_t idle, flags, sts;

    if (serving) {
      USBFS_EP0_GUARDED_STORE(offsetof(wch_usbfs_t, INT_ST),
                              USBFS_INT_ST_SETUP_ACT);
    }
    else {
      USBFS_EP0_GUARDED_STORE(offsetof(wch_usbfs_t, INT_FG),
                              USBFS_INT_TRANSFER | USBFS_INT_BUS_RST);
    }
    if (flags != 0U) {
      return false;
    }
    if (idle != 0U) {
      /* SETUP never writes the rest of the buffer.*/
      if (n > sizeof head) {
        memcpy(ep0_buffer + 2, src + sizeof head, n - sizeof head);
      }
      return true;
    }
  }

  return false;
}

#if (WCH_USBFS_SOF_NOTIFY == FALSE) || defined(__DOXYGEN__)
/**
 * @brief   Retry timer callback.
 * @details Makes the retry of a deferred endpoint zero IN packet due, the
 *          retry is made by the interrupt handler of the controller.
 *
 * @param[in] vtp       pointer to the virtual timer
 * @param[in] p         pointer to the @p hal_usb_driver_c object
 */
static void usb_ep0_tick(virtual_timer_t *vtp, void *p) {
  hal_usb_driver_c *usbp = (hal_usb_driver_c *)p;

  (void)vtp;

  if (usbp->ep0_in_pending) {
    usbp->ep0_in_due = true;
    pficSetPending(WCH_USBFS_IRQ);
  }
}
#endif

/**
 * @brief   Ends the deferral of an endpoint zero IN packet.
 * @details The packet was written, or the transfer it belongs to is over.
 *          A timer still armed for it only makes the interrupt handler
 *          look once more, it finds nothing pending.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_ep0_end_deferral(hal_usb_driver_c *usbp) {

  usbp->ep0_in_pending = false;
  usbp->ep0_in_retries = 0U;
  usbp->ep0_in_due     = false;
}

/**
 * @brief   Defers an endpoint zero IN packet that could not be written.
 * @details The first retries pend the interrupt. The later ones are made
 *          once a millisecond, at the start of frame notification timer
 *          or, without the notification, at a timer armed for them. A
 *          transaction of another endpoint also retries the packet.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_ep0_defer(hal_usb_driver_c *usbp) {

  usbp->ep0_in_pending = true;
  if (usbp->ep0_in_retries < USBFS_EP0_IN_RETRIES) {
    usbp->ep0_in_retries++;
    usbp->ep0_in_due = true;
    pficSetPending(WCH_USBFS_IRQ);
  }
  else {
#if WCH_USBFS_SOF_NOTIFY == FALSE
    syssts_t sts;

    /* Thread code reaches here I-locked, the interrupt handler unlocked.*/
    sts = chSysGetStatusAndLockX();
    if (!chVTIsArmedI(&usbp->sof_vt)) {
      chVTDoSetI(&usbp->sof_vt, TIME_MS2I(1), usb_ep0_tick, usbp);
    }
    chSysRestoreStatusX(sts);
#endif
    usbp->ep0_in_due = false;
  }
}

/**
 * @brief   Makes the next packet of an IN transfer available to the host.
 * @note    An halted endpoint answers STALL, the packet is exchanged after
 *          the halt condition has been cleared.
 * @note    On endpoint zero a packet with data waits for an idle
 *          controller, see @p USBFS_EP0_IN_RETRIES.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 */
static void usb_prepare_in(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbfs_t *u = usbp->usbfs;
  const USBEndpointConfig *epcp = usbp->epc[ep];
  USBInEndpointState *iesp = epcp->in_state;
  wch_usbfs_ep_side_t *sidep = &usbp->epd[ep].in;
  size_t n;
  uint8_t pid;

  /* A new SETUP packet supersedes whatever endpoint zero was doing, the
     packet is in the buffer that this function would overwrite.*/
  if ((ep == 0U) && usb_setup_is_pending(usbp)) {
    return;
  }

  /* Size of this packet, zero for a zero size transfer.*/
  n = iesp->txsize - iesp->txlast;
  if (n > (size_t)epcp->in_maxsize) {
    n = (size_t)epcp->in_maxsize;
  }
  if (n > 0U) {
    if (ep == 0U) {
      /* INT_BUSY does not hold off a SETUP. On contention leave the
         endpoint at NAK and retry from the USB interrupt without
         advancing the transfer or data PID.*/
      if (!usb_ep0_try_in(u, iesp->txbuf + iesp->txlast, n,
                          usbp->serving)) {
        usb_ep0_defer(usbp);
        return;
      }
      usb_ep0_end_deferral(usbp);

      /* A SETUP received during the copy of the rest of the packet.*/
      if (usbp->serving ?
          ((u->INT_ST & USBFS_INT_ST_SETUP_ACT) != 0U) :
          usb_setup_is_pending(usbp)) {
        return;
      }
    }
    else {
      memcpy(sidep->buf, iesp->txbuf + iesp->txlast, n);
    }
  }
  iesp->txlast += n;

  pid = sidep->next_pid;
  sidep->next_pid ^= 1U;
  sidep->armed = true;

  usb_ep_regs(u, ep)->TX_LEN = (uint16_t)n;
  usb_write_tx(u, ep, USBFS_EP_T_TOG_PID(pid) |
                      (sidep->halted ? USBFS_EP_T_RES_STALL :
                                       USBFS_EP_T_RES_ACK));
}

/**
 * @brief   Retries a deferred endpoint zero IN packet.
 * @details The packet is dropped if its transfer is gone.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_ep0_retry(hal_usb_driver_c *usbp) {

  if (((usbp->transmitting & 1U) != 0U) && (usbp->epc[0] != NULL)) {
    usb_prepare_in(usbp, 0U);
  }
  else {
    usb_ep0_end_deferral(usbp);
  }
}

/**
 * @brief   Makes an OUT endpoint accept the next packet of a transfer.
 * @note    An halted endpoint answers STALL, the packet is exchanged after
 *          the halt condition has been cleared.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 */
static void usb_prepare_out(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbfs_ep_side_t *sidep = &usbp->epd[ep].out;

  /* A SETUP packet not yet served supersedes this transfer.*/
  if ((ep == 0U) && usb_setup_is_pending(usbp)) {
    return;
  }

  sidep->armed = true;
  usb_write_rx(usbp->usbfs, ep, USBFS_EP_R_TOG_PID(sidep->next_pid) |
                                (sidep->halted ? USBFS_EP_R_RES_STALL :
                                                 USBFS_EP_R_RES_ACK));
}

/**
 * @brief   Serves the end of an IN transaction.
 * @note    The controller goes on sending the same packet until the
 *          response is changed: it answers NAK until the next packet is
 *          ready.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 */
static void usb_serve_in(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbfs_ep_side_t *sidep = &usbp->epd[ep].in;
  USBInEndpointState *iesp;

  sidep->armed = false;
  usb_write_tx(usbp->usbfs, ep, USBFS_EP_T_TOG_PID(sidep->next_pid) |
                                usb_idle_tx(sidep));

  /* Events of transfers that are no more active are discarded.*/
  if ((usbp->epc[ep] == NULL) ||
      ((usbp->transmitting & (uint16_t)(1U << ep)) == 0U)) {
    return;
  }

  /* The txlast field is the size sent plus the size of the last packet.*/
  iesp = usbp->epc[ep]->in_state;
  iesp->txcnt = iesp->txlast;
  if (iesp->txcnt < iesp->txsize) {
    /* Transfer not completed, there are more packets to send.*/
    usb_prepare_in(usbp, ep);
  }
  else {
    /* Transfer complete.*/
    _usb_isr_invoke_in_cb(usbp, ep);
  }
}

/**
 * @brief   Serves the end of an OUT transaction.
 * @note    The controller goes on accepting packets until the response is
 *          changed: it answers NAK until the next packet is wanted.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 * @param[in] st        interrupt status register value
 */
static void usb_serve_out(hal_usb_driver_c *usbp, usbep_t ep, uint8_t st) {
  wch_usbfs_t *u = usbp->usbfs;
  const USBEndpointConfig *epcp = usbp->epc[ep];
  wch_usbfs_ep_side_t *sidep = &usbp->epd[ep].out;
  USBOutEndpointState *oesp = NULL;
  size_t n;
  bool active, match;

  /* An OUT packet nobody is waiting for on endpoint zero while an IN
     packet is waiting to be sent: the host has moved to the status stage
     of a control read. If the waiting packet is the last one of the data
     stage the host has received it and its handshake got lost: the data
     stage is completed now, the upper layer then waits for the status
     stage, which is this packet. Otherwise the host has not taken the rest
     of the data and the IN packet is withdrawn: the data stage is over and
     the buffer it is in has been written by the OUT packet. The request
     then ends, as far as the upper layer is concerned, with the next SETUP
     packet.*/
  if ((ep == 0U) && ((usbp->receiving & 1U) == 0U) &&
      usbp->ep0_in_pending) {
    /* A packet not yet written has not been sent either: the data stage
       is over, the OUT packet is in the buffer it would have used.*/
    usb_ep0_end_deferral(usbp);
  }
  if ((ep == 0U) && ((usbp->receiving & 1U) == 0U) &&
      usbp->epd[0].in.armed) {
    if ((usbp->epc[0] != NULL) && ((usbp->transmitting & 1U) != 0U) &&
        (usbp->epc[0]->in_state->txlast >= usbp->epc[0]->in_state->txsize)) {
      usb_serve_in(usbp, 0U);
    }
    if (usbp->epd[0].in.armed) {
      usbp->epd[0].in.armed  = false;
      usb_write_tx(u, 0U, USBFS_EP_T_TOG_PID(usbp->epd[0].in.next_pid) |
                          usb_idle_tx(&usbp->epd[0].in));
    }
  }

  /* Events of transfers that are no more active are discarded. A packet
     with an unexpected PID is a retransmission by an host that lost the
     handshake of the previous one: it has been acknowledged again and it
     is not data.*/
  active = (bool)((epcp != NULL) &&
                  ((usbp->receiving & (uint16_t)(1U << ep)) != 0U));
  match  = (bool)(active && ((st & USBFS_INT_ST_TOG_OK) != 0U));

  n = 0U;
  if (match) {
    /* Size received, never more than what was asked or than the endpoint
       buffer can hold.*/
    oesp = epcp->out_state;
    n = (size_t)u->RX_LEN;
    if (n > oesp->rxsize) {
      n = oesp->rxsize;
    }
    if (n > (size_t)epcp->out_maxsize) {
      n = (size_t)epcp->out_maxsize;
    }
    if (n > 0U) {
      memcpy(oesp->rxbuf, sidep->buf, n);
      oesp->rxbuf += n;
    }
    oesp->rxcnt  += n;
    oesp->rxsize -= n;
    sidep->next_pid ^= 1U;
  }

  /* A clear halt request served while this packet was waiting: the
     sequence restarts from DATA0 after it.*/
  if (sidep->restart) {
    sidep->restart  = false;
    sidep->next_pid = 0U;
  }

  /* The endpoint stops accepting packets.*/
  sidep->armed = false;
  usb_write_rx(u, ep, USBFS_EP_R_TOG_PID(sidep->next_pid) |
                      usb_idle_rx(sidep));

  if (!active) {
    return;
  }
  if (!match) {
    usb_prepare_out(usbp, ep);
    return;
  }

  /* Short packet or no more bytes requested.*/
  if ((oesp->rxsize == 0U) || (n < (size_t)epcp->out_maxsize)) {
    /* Transfer complete.*/
    _usb_isr_invoke_out_cb(usbp, ep);
  }
  else {
    /* Transfer not completed, there are more packets to receive.*/
    usb_prepare_out(usbp, ep);
  }
}

/**
 * @brief   Serves a SETUP transaction.
 * @details The packet is taken out of the buffer shared by all the
 *          endpoint zero traffic before anything else is done.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_serve_setup(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;

  usb_ep0_end_deferral(usbp);
  memcpy(usbp->setup_pkt, ep0_buffer, sizeof usbp->setup_pkt);

  /* Both directions restart from DATA1 and stop answering, this also
     removes a stall condition.*/
  usbp->epd[0].in.next_pid  = 1U;
  usbp->epd[0].in.armed     = false;
  usbp->epd[0].in.halted    = false;
  usbp->epd[0].out.next_pid = 1U;
  usbp->epd[0].out.armed    = false;
  usbp->epd[0].out.halted   = false;
  if (((usbp->setup_pkt[0] & 0x80U) != 0U) &&
      ((usbp->setup_pkt[6] | usbp->setup_pkt[7]) != 0U)) {
    /* Control read: the status stage is accepted from now on. The host
       starts it when it has all the data it wants, also when the handshake
       of the last data packet got lost and the transfer does not look
       complete from this side.*/
    u->UEP[0].CTRL = (uint16_t)(USBFS_EP_T_TOG | USBFS_EP_T_RES_NAK |
                                USBFS_EP_R_TOG | USBFS_EP_R_RES_ACK);
  }
  else {
    u->UEP[0].CTRL = (uint16_t)(USBFS_EP_T_TOG | USBFS_EP_T_RES_NAK |
                                USBFS_EP_R_TOG | USBFS_EP_R_RES_NAK);
  }

  _usb_isr_invoke_setup_cb(usbp, 0U);
}

/**
 * @brief   Withdraws the packets waiting on all the endpoints.
 * @details The transfers are being cancelled by the upper layer, nothing
 *          must be exchanged with the host on their behalf from now on.
 *          The PID of an IN packet that has not been sent is used again by
 *          the next one.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_withdraw_packets(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;
  wch_usbfs_ep_context_t *epdp;
  usbep_t ep;

  /* Endpoint zero. A SETUP packet waiting to be served is left alone, it
     starts a new request.*/
  epdp = &usbp->epd[0];
  usb_ep0_end_deferral(usbp);
  if (epdp->in.armed) {
    epdp->in.armed = false;
    usb_write_tx(u, 0U, USBFS_EP_T_TOG_PID(epdp->in.next_pid) |
                        usb_idle_tx(&epdp->in));
  }
  if (!usb_setup_is_pending(usbp)) {
    epdp->out.armed = false;
    usb_write_rx(u, 0U, USBFS_EP_R_TOG_PID(epdp->out.next_pid) |
                        usb_idle_rx(&epdp->out));
  }

  for (ep = 1U; ep <= (usbep_t)USB_MAX_ENDPOINTS; ep++) {
    if (usbp->epc[ep] == NULL) {
      continue;
    }
    epdp = &usbp->epd[ep];
    if (epdp->in.armed) {
      epdp->in.armed = false;
      if (!usb_is_pending(usbp, USBFS_INT_ST_TOKEN_IN | ep)) {
        /* Not sent, its PID is the next one.*/
        epdp->in.next_pid ^= 1U;
      }
      usb_write_tx(u, ep, USBFS_EP_T_TOG_PID(epdp->in.next_pid) |
                          usb_idle_tx(&epdp->in));
    }
    if (epdp->out.armed) {
      epdp->out.armed = false;
      if (usb_is_pending(usbp, USBFS_INT_ST_TOKEN_OUT | ep) &&
          ((u->INT_ST & USBFS_INT_ST_TOG_OK) != 0U)) {
        /* Received and acknowledged, the packet is lost with the transfer
           but the sequence goes on. A repeated packet does not advance
           it.*/
        epdp->out.next_pid ^= 1U;
      }
      usb_write_rx(u, ep, USBFS_EP_R_TOG_PID(epdp->out.next_pid) |
                          usb_idle_rx(&epdp->out));
    }
  }
}

/**
 * @brief   Drops a transaction still pending when the bus became idle.
 * @pre     The packets have been withdrawn, that needs the token.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_drop_pending(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;

  /* The withdrawal leaves the OUT direction alone if a SETUP is pending.*/
  usbp->epd[0].out.armed = false;
  usb_write_rx(u, 0U, USBFS_EP_R_TOG_PID(usbp->epd[0].out.next_pid) |
                      usb_idle_rx(&usbp->epd[0].out));
  usb_discard_transfer(u, 0U);
}

/**
 * @brief   Takes the device off the bus.
 * @details The D+ pull-up is removed and the device is disabled, the
 *          packets waiting on the endpoints are withdrawn and a transaction
 *          completed and not served yet is discarded.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_leave_bus(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;

  u->BASE_CTRL = (uint8_t)(u->BASE_CTRL & ~USBFS_BASE_CTRL_DEV_PU_EN);
  usb_cancel_wake_i(usbp);
#if WCH_USBFS_CH5 == FALSE
  usb_set_pullups(0U, 0U);
#endif
  usb_withdraw_packets(usbp);
  usbp->epd[0].out.armed = false;
  usb_write_rx(u, 0U, USBFS_EP_R_TOG_PID(usbp->epd[0].out.next_pid) |
                      usb_idle_rx(&usbp->epd[0].out));
  usbp->suspended = false;

  /* A transaction completed before the detach and not served yet belongs
     to the session that is gone, it is discarded with the suspend event.
     The one being served by the interrupt handler is its own business.*/
  usb_wait_sie_free(u);
#if WCH_USBFS_CH5 == TRUE
  if (usbp->serving) {
    usbp->discard_after_token = true;
    u->INT_FG = (uint8_t)USBFS_INT_SUSPEND;
  }
  else {
    usb_discard_transfer(u, USBFS_INT_SUSPEND);
  }
#else
  u->INT_FG = (uint8_t)(usbp->serving ? USBFS_INT_SUSPEND :
                                        (USBFS_INT_SUSPEND |
                                         USBFS_INT_TRANSFER));
#endif
}

#if (WCH_USBFS_SOF_NOTIFY == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Checks whether the device can receive a frame notification.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The check result.
 */
static inline bool usb_sof_enabled(hal_usb_driver_c *usbp) {

  return (bool)((usbp->state == USB_ACTIVE) && !usbp->suspended &&
                ((usbp->usbfs->BASE_CTRL & USBFS_BASE_CTRL_DEV_PU_EN) != 0U));
}

/**
 * @brief   Start of frame timer callback.
 * @details The notification is sent by the interrupt handler of the
 *          controller, made pending here: the binder is then never entered
 *          while the handler is serving a transaction.
 *
 * @param[in] vtp       pointer to the virtual timer
 * @param[in] p         pointer to the @p hal_usb_driver_c object
 */
static void usb_sof_tick(virtual_timer_t *vtp, void *p) {
  hal_usb_driver_c *usbp = (hal_usb_driver_c *)p;

  (void)vtp;

  usbp->sof_due = usb_sof_enabled(usbp);
  if (usbp->ep0_in_pending) {
    /* Endpoint zero needs retries even before configuration.*/
    usbp->ep0_in_due = true;
  }
  if (usbp->sof_due || usbp->ep0_in_due) {
    pficSetPending(WCH_USBFS_IRQ);
  }
}
#endif

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if (WCH_USBFS_USE == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USBFS interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(WCH_USBFS_HANDLER) {

  CH_IRQ_PROLOGUE();

  usb_lld_serve_interrupt(&USBD1);

  CH_IRQ_EPILOGUE();
}
#endif /* WCH_USBFS_USE == TRUE */

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level USB driver initialization.
 *
 * @notapi
 */
void usb_lld_init(void) {

#if WCH_USBFS_USE == TRUE
  /* Driver initialization.*/
  usbObjectInit(&USBD1);
  USBD1.usbfs   = (wch_usbfs_t *)USBFS_BASE;
  USBD1.noffset = 0U;
  USBD1.serving = false;
#endif
}

/**
 * @brief   Configures and activates the USB peripheral.
 * @note    The device is not attached to the bus, see @p usbConnectBus().
 * @pre     On CH5 devices the linker script places the endpoint buffers in
 *          the SRAM window that the 16-bit DMA offsets reach. A placement
 *          outside it is a build error, caught by an assertion in a build
 *          with @p CH_DBG_ENABLE_ASSERTS.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t usb_lld_start(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;
  syssts_t sts;

  if (usbp->config == NULL) {
    usbp->config = &default_usb_config;
  }

  if (false) {
  }
#if WCH_USBFS_USE == TRUE
  else if (&USBD1 == usbp) {

#if WCH_USBFS_CH5 == TRUE
    /* The PLL is powered by the clock setup and the clock gate of the
       controller is open after a reset.
       The SIE controls the D+ pull-up, including during detach.*/
    chDbgAssert(usb_dma_valid(ep0_buffer, sizeof ep0_buffer) &&
                usb_dma_valid(ep_buffers, sizeof ep_buffers),
                "endpoint buffers outside the DMA window");
    sts = chSysGetStatusAndLockX();
    usb_acquire_pins();
    chSysRestoreStatusX(sts);
#else
    /* The controller is clocked by the HSI, always on.*/
    rccEnableUSBFS(true);
    rccResetUSBFS();

    /* The AFIO and GPIOC registers below need their clocks, which the PAL
       driver also enables when it is used.*/
    rccEnablePB2(RCC_APB2PCENR_AFIOEN | RCC_APB2PCENR_IOPCEN, true);

    /* Transceiver supply and data lines, reference manual section 8.3.2.4:
       D- is a floating input and D+ an input with pull-up, its strength
       is set by the pull-up mode, none until the device attaches. The
       GPIOC and AFIO registers are shared with the PAL driver.*/
    sts = chSysGetStatusAndLockX();
#if CH32_USB_USBFS_VDD_5V == TRUE
    AFIO->CTLR = (AFIO->CTLR & ~AFIO_CTLR_USB_PHY_V33) | AFIO_CTLR_USB_IOEN;
#else
    AFIO->CTLR |= AFIO_CTLR_USB_PHY_V33 | AFIO_CTLR_USB_IOEN;
#endif
    usb_set_pullups(0U, 0U);
    usb_set_pads(USBFS_PAD_FLOATING, USBFS_PAD_PULL, false, true);
    chSysRestoreStatusX(sts);

#endif
    /* The SIE is reset, everything is masked and cleared.*/
    u->BASE_CTRL  = (uint8_t)(USBFS_BASE_CTRL_RST_SIE |
                              USBFS_BASE_CTRL_CLR_ALL);
    u->BASE_CTRL  = 0U;
    u->INT_EN     = 0U;
    u->INT_FG     = 0xFFU;
    u->UEP4_1_MOD = 0U;
    u->UEP2_3_MOD = 0U;
    u->UEP567_MOD = 0U;
    u->UEPX_MOD   = 0U;

    /* Reset procedure enforced on driver start.*/
    usb_lld_reset(usbp);

    /* The device answers NAK while a transaction waits to be served, it is
       not attached to the bus until the application asks for it with
       usbConnectBus().*/
    u->BASE_CTRL = (uint8_t)(USBFS_BASE_CTRL_INT_BUSY |
                             USBFS_BASE_CTRL_DMA_EN);
    u->UDEV_CTRL = (uint8_t)(USBFS_UDEV_CTRL_PD_DIS |
                             USBFS_UDEV_CTRL_PORT_EN);

    /* No remote wake-up in progress, set before the interrupt handler,
       which can cancel one, is enabled.*/
    chVTObjectInit(&usbp->wake_vt);
    usbp->wake_since = (rtcnt_t)0;
    usbp->wake_phase = WCH_USBFS_WAKE_IDLE;
#if WCH_USBFS_CH5 == TRUE
    usbp->discard_after_token = false;
#endif

    /* Interrupt sources.*/
    u->INT_FG  = 0xFFU;
    u->INT_EN |= (uint8_t)USBFS_INT_DEFAULT;
    pficEnableVector(WCH_USBFS_IRQ, WCH_USBFS_PRIORITY);

    /* Start of frame notifications, see WCH_USBFS_SOF_NOTIFY. Without
       them the timer paces the retries of endpoint zero, see
       usb_ep0_defer().*/
    usbp->sof_due = false;
    chVTObjectInit(&usbp->sof_vt);
#if WCH_USBFS_SOF_NOTIFY == TRUE
    sts = chSysGetStatusAndLockX();
    chVTDoSetContinuousI(&usbp->sof_vt, TIME_MS2I(1), usb_sof_tick, usbp);
    chSysRestoreStatusX(sts);
#endif
  }
#endif
  else {
    chDbgAssert(false, "invalid USB instance");
    return HAL_RET_NO_RESOURCE;
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the USB peripheral.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_stop(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;
  syssts_t sts;

#if WCH_USBFS_USE == TRUE
  if (&USBD1 == usbp) {
    sts = chSysGetStatusAndLockX();
    chVTResetI(&usbp->sof_vt);
    usb_cancel_wake_i(usbp);
#if WCH_USBFS_CH5 == TRUE
    usbp->discard_after_token = false;
#endif
    chSysRestoreStatusX(sts);
    u->INT_EN = 0U;
    pficDisableVector(WCH_USBFS_IRQ);
    u->INT_FG    = 0xFFU;
    u->UDEV_CTRL = 0U;
    u->BASE_CTRL = (uint8_t)(USBFS_BASE_CTRL_RST_SIE |
                             USBFS_BASE_CTRL_CLR_ALL);

#if WCH_USBFS_CH5 == TRUE
    sts = chSysGetStatusAndLockX();
    usb_release_pins();
    chSysRestoreStatusX(sts);
#else
    /* The pads are given back as GPIO in their reset state: floating
       inputs, the pull-up selectors at their reset value 01b (AFIO_CTLR
       resets to 0x45), which a later GPIO pull-up relies on,
       the transceiver I/O off and the transceiver supplied directly by
       VDD, as the reference manual asks for GPIO use (section 8.3.2.4).
       The clocks of AFIO and GPIOC stay enabled, they are shared with the
       PAL driver.*/
    sts = chSysGetStatusAndLockX();
    usb_set_pullups(1U, 1U);
    usb_set_pads(USBFS_PAD_FLOATING, USBFS_PAD_FLOATING, false, false);
    AFIO->CTLR = (AFIO->CTLR & ~AFIO_CTLR_USB_IOEN) | AFIO_CTLR_USB_PHY_V33;
    chSysRestoreStatusX(sts);

    rccDisableUSBFS();
#endif
    usbp->suspended = false;
    usbp->serving   = false;
    usb_ep0_end_deferral(usbp);
  }
#endif
}

/**
 * @brief   USB configuration.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] config    pointer to the @p hal_usb_config_t structure
 * @return              A pointer to the current configuration structure.
 *
 * @notapi
 */
const hal_usb_config_t *usb_lld_setcfg(hal_usb_driver_c *usbp,
                                       const hal_usb_config_t *config) {

  (void)usbp;

  if (config == NULL) {
    config = &default_usb_config;
  }

  return config;
}

/**
 * @brief   Selects one of the pre-defined USB configurations.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] cfgnum    driver configuration number
 * @return              The configuration pointer.
 *
 * @notapi
 */
const hal_usb_config_t *usb_lld_selcfg(hal_usb_driver_c *usbp,
                                       unsigned cfgnum) {

#if USB_USE_CONFIGURATIONS == TRUE
  if (cfgnum < usb_configurations.cfgsnum) {
    return usb_lld_setcfg(usbp, &usb_configurations.cfgs[cfgnum]);
  }

  return NULL;
#else
  if (cfgnum > 0U) {
    return NULL;
  }

  return usb_lld_setcfg(usbp, NULL);
#endif
}

/**
 * @brief   USB low level reset routine.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_reset(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;

  /* Reset device address.*/
  u->DEV_ADDR = 0U;

  usbp->suspended = false;

  /* All the endpoints but endpoint zero are disabled.*/
  usb_lld_disable_endpoints(usbp);

  /* EP0 initialization.*/
  usbp->epc[0] = &ep0config;
  usb_lld_init_endpoint(usbp, 0U);
}

/**
 * @brief   Sets the USB address.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_set_address(hal_usb_driver_c *usbp) {

  usbp->usbfs->DEV_ADDR = (uint8_t)(usbp->address & 0x7FU);
}

/**
 * @brief   Enables an endpoint.
 * @pre     For an endpoint other than zero: not an isochronous or control
 *          endpoint, a direction with a state has a packet size of one to
 *          64 bytes, and the buffers fit in the pool, see
 *          @p WCH_USBFS_BUFFERS_SIZE. These are programming errors,
 *          caught by assertions in a build with @p CH_DBG_ENABLE_ASSERTS.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_init_endpoint(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbfs_t *u = usbp->usbfs;
  const USBEndpointConfig *epcp = usbp->epc[ep];
  wch_usbfs_ep_context_t *epdp = &usbp->epd[ep];
  wch_usbfs_ep_t *r = usb_ep_regs(u, ep);
  bool usein, useout;
  uint8_t *base;
  uint8_t mode;

  epdp->in.next_pid  = 0U;
  epdp->in.armed     = false;
  epdp->in.halted    = false;
  epdp->out.next_pid = 0U;
  epdp->out.armed    = false;
  epdp->out.halted   = false;
  epdp->out.restart  = false;

  if (ep == 0U) {
    /* One buffer for both directions. Nothing is accepted except SETUP
       packets, which do not depend on the receiver response.*/
    usb_ep0_end_deferral(usbp);
    epdp->in.buf   = (uint8_t *)ep0_buffer;
    epdp->out.buf  = (uint8_t *)ep0_buffer;
    usb_set_dma(&u->UEP_DMA[0], ep0_buffer);
    r->TX_LEN      = 0U;
    r->CTRL        = (uint16_t)(USBFS_EP_T_RES_NAK | USBFS_EP_R_RES_NAK);
    return;
  }

  /* A direction in use (with a state) needs a packet size that fits in a
     buffer, the controller would write outside it otherwise. Isochronous
     endpoints are not supported, see the driver header, and a control
     endpoint is only endpoint zero.*/
  usein  = (bool)(epcp->in_state != NULL);
  useout = (bool)(epcp->out_state != NULL);
  chDbgAssert(!usein || ((epcp->in_maxsize > 0U) &&
                         (epcp->in_maxsize <= USBFS_BUFFER_SIZE)),
              "invalid IN packet size");
  chDbgAssert(!useout || ((epcp->out_maxsize > 0U) &&
                          (epcp->out_maxsize <= USBFS_BUFFER_SIZE)),
              "invalid OUT packet size");
  chDbgAssert(((epcp->ep_mode & USB_EP_MODE_TYPE) != USB_EP_MODE_TYPE_ISOC) &&
              ((epcp->ep_mode & USB_EP_MODE_TYPE) != USB_EP_MODE_TYPE_CTRL),
              "unsupported endpoint type");

  /* The buffers of a direction are 64 bytes whatever the packet size, the
     IN one after the OUT one when both are in use. Endpoint four has its
     buffers after the endpoint zero one.*/
  if (ep == 4U) {
    base = (uint8_t *)ep0_buffer + USBFS_BUFFER_SIZE;
  }
  else {
    size_t size = (usein ? USBFS_BUFFER_SIZE : 0U) +
                  (useout ? USBFS_BUFFER_SIZE : 0U);

    chDbgAssert(size <= (sizeof ep_buffers - (size_t)usbp->noffset),
                "endpoint buffers pool exhausted");
    base = usb_buffer_alloc(usbp, size);
  }

  /* Data toggles are handled by the driver.*/
  r->TX_LEN = 0U;
  r->CTRL   = (uint16_t)(USBFS_EP_T_RES_NAK | USBFS_EP_R_RES_NAK);
  if (ep < 4U) {
    usb_set_dma(&u->UEP_DMA[ep], base);
  }
  else if (ep > 4U) {
    usb_set_dma(&u->UEP_DMA_H[ep - 5U], base);
  }
  else {
    /* Endpoint four follows endpoint zero.*/
  }

  mode = *usb_ep_mode(u, ep) &
         (uint8_t)~(ep_mode_bits[ep].tx | ep_mode_bits[ep].rx);
  if (useout) {
    epdp->out.buf = base;
    mode |= ep_mode_bits[ep].rx;
  }
  if (usein) {
    epdp->in.buf = base + (useout ? USBFS_BUFFER_SIZE : 0U);
    mode |= ep_mode_bits[ep].tx;
  }
  *usb_ep_mode(u, ep) = mode;
}

/**
 * @brief   Disables all the active endpoints except the endpoint zero.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_disable_endpoints(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;
  usbep_t ep;

  /* Reset the buffers allocator.*/
  usbp->noffset = 0U;

  /* Only endpoint zero stays enabled, it has no enable bits.*/
  u->UEP4_1_MOD = 0U;
  u->UEP2_3_MOD = 0U;
  u->UEP567_MOD = 0U;
  for (ep = 1U; ep <= (usbep_t)USB_MAX_ENDPOINTS; ep++) {
    usbp->epd[ep].in.armed    = false;
    usbp->epd[ep].in.halted   = false;
    usbp->epd[ep].out.armed   = false;
    usbp->epd[ep].out.halted  = false;
    usbp->epd[ep].out.restart = false;
    usb_ep_regs(u, ep)->TX_LEN = 0U;
    usb_ep_regs(u, ep)->CTRL   = (uint16_t)(USBFS_EP_T_RES_NAK |
                                            USBFS_EP_R_RES_NAK);
  }

  /* A transaction of an endpoint being disabled, latched and not served
     yet, belongs to a transfer that is gone: it is discarded before the
     endpoint can be configured again, the interrupt would otherwise
     account it to the new transfer. One the SIE admitted before the
     endpoints were disabled completes first. Endpoint zero events are
     kept.*/
  usb_wait_sie_free(u);
  if (!usbp->serving && ((u->INT_FG & USBFS_INT_TRANSFER) != 0U)) {
    uint8_t st = u->INT_ST;

    if (((st & USBFS_INT_ST_TOKEN_MASK) != USBFS_INT_ST_TOKEN_SETUP) &&
        ((st & USBFS_INT_ST_ENDP_MASK) != 0U)) {
      u->INT_FG = (uint8_t)USBFS_INT_TRANSFER;
    }
  }
}

/**
 * @brief   Returns the status of an OUT endpoint.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 * @return              The endpoint status.
 * @retval EP_STATUS_DISABLED The endpoint is not active.
 * @retval EP_STATUS_STALLED  The endpoint is stalled.
 * @retval EP_STATUS_ACTIVE   The endpoint is active.
 *
 * @notapi
 */
usbepstatus_t usb_lld_get_status_out(hal_usb_driver_c *usbp, usbep_t ep) {

  if ((ep != 0U) &&
      ((*usb_ep_mode(usbp->usbfs, ep) & ep_mode_bits[ep].rx) == 0U)) {
    return EP_STATUS_DISABLED;
  }
  if (usbp->epd[ep].out.halted) {
    return EP_STATUS_STALLED;
  }

  return EP_STATUS_ACTIVE;
}

/**
 * @brief   Returns the status of an IN endpoint.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 * @return              The endpoint status.
 * @retval EP_STATUS_DISABLED The endpoint is not active.
 * @retval EP_STATUS_STALLED  The endpoint is stalled.
 * @retval EP_STATUS_ACTIVE   The endpoint is active.
 *
 * @notapi
 */
usbepstatus_t usb_lld_get_status_in(hal_usb_driver_c *usbp, usbep_t ep) {

  if ((ep != 0U) &&
      ((*usb_ep_mode(usbp->usbfs, ep) & ep_mode_bits[ep].tx) == 0U)) {
    return EP_STATUS_DISABLED;
  }
  if (usbp->epd[ep].in.halted) {
    return EP_STATUS_STALLED;
  }

  return EP_STATUS_ACTIVE;
}

/**
 * @brief   Reads a setup packet from the dedicated packet buffer.
 * @details This function must be invoked in the context of the @p setup_cb
 *          callback in order to read the received setup packet.
 * @pre     In order to use this function the endpoint must have been
 *          initialized as a control endpoint.
 * @post    The endpoint is ready to accept another packet.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 * @param[out] buf      buffer where to copy the packet data
 *
 * @notapi
 */
void usb_lld_read_setup(hal_usb_driver_c *usbp, usbep_t ep, uint8_t *buf) {

  (void)ep;

  /* The packet has been taken out of the endpoint buffer by the interrupt
     handler.*/
  memcpy(buf, usbp->setup_pkt, sizeof usbp->setup_pkt);
}

/**
 * @brief   Starts a receive operation on an OUT endpoint.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_start_out(hal_usb_driver_c *usbp, usbep_t ep) {
  usb_prepare_out(usbp, ep);
}

/**
 * @brief   Starts a transmit operation on an IN endpoint.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_start_in(hal_usb_driver_c *usbp, usbep_t ep) {
  USBInEndpointState *iesp = usbp->epc[ep]->in_state;

  if (ep == 0U) {
    usb_ep0_end_deferral(usbp);
  }
  iesp->txlast = 0U;

  usb_prepare_in(usbp, ep);
}

/**
 * @brief   Brings an OUT endpoint in the stalled state.
 * @note    A transfer in progress is not cancelled, it goes on after the
 *          halt condition has been cleared.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_stall_out(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbfs_t *u = usbp->usbfs;

  usbp->epd[ep].out.halted = true;
  usb_write_rx(u, ep, (usb_ep_regs(u, ep)->CTRL & USBFS_EP_R_TOG) |
                      USBFS_EP_R_RES_STALL);
}

/**
 * @brief   Brings an IN endpoint in the stalled state.
 * @note    A transfer in progress is not cancelled, it goes on after the
 *          halt condition has been cleared.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_stall_in(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbfs_t *u = usbp->usbfs;

  usbp->epd[ep].in.halted = true;
  usb_write_tx(u, ep, (usb_ep_regs(u, ep)->CTRL & USBFS_EP_T_TOG) |
                      USBFS_EP_T_RES_STALL);
}

/**
 * @brief   Brings an OUT endpoint in the active state.
 * @note    The data toggle restarts from DATA0, also when the endpoint was
 *          not halted. A packet that a transfer in progress is waiting for
 *          is the first of the new sequence. Endpoint zero leaves the
 *          stalled state by itself on the next SETUP packet.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_clear_out(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbfs_t *u = usbp->usbfs;
  wch_usbfs_ep_side_t *sidep = &usbp->epd[ep].out;

  if (ep == 0U) {
    return;
  }

  /* Answered NAK first: a packet the SIE admitted before is completed and
     flagged before the check.*/
  sidep->halted = false;
  usb_write_rx(u, ep, USBFS_EP_R_RES_NAK);
  usb_wait_sie_free(u);
  if (usb_is_pending(usbp, USBFS_INT_ST_TOKEN_OUT | ep)) {
    /* A packet of the old sequence is waiting to be served: the new
       sequence starts after it, whatever its service does.*/
    sidep->restart = true;
  }
  else {
    sidep->next_pid = 0U;
    usb_write_rx(u, ep, sidep->armed ? USBFS_EP_R_RES_ACK :
                                       USBFS_EP_R_RES_NAK);
  }
}

/**
 * @brief   Brings an IN endpoint in the active state.
 * @note    The data toggle restarts from DATA0, also when the endpoint was
 *          not halted. A packet waiting to be sent is the first of the new
 *          sequence. Endpoint zero leaves the stalled state by itself on
 *          the next SETUP packet.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_clear_in(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbfs_t *u = usbp->usbfs;
  wch_usbfs_ep_side_t *sidep = &usbp->epd[ep].in;

  if (ep == 0U) {
    return;
  }

  /* Answered NAK first: a packet the SIE was sending is completed and
     flagged before the check.*/
  sidep->halted = false;
  usb_write_tx(u, ep, USBFS_EP_T_RES_NAK);
  usb_wait_sie_free(u);
  if (sidep->armed && !usb_is_pending(usbp, USBFS_INT_ST_TOKEN_IN | ep)) {
    /* The waiting packet is sent as DATA0.*/
    sidep->next_pid = 1U;
    usb_write_tx(u, ep, USBFS_EP_T_RES_ACK);
  }
  else {
    sidep->next_pid = 0U;
    usb_write_tx(u, ep, USBFS_EP_T_RES_NAK);
  }
}

/**
 * @brief   Checks if the bus can be attached to or detached from.
 * @details Not while the controller is stopped or being started or stopped.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The check result.
 */
static bool usb_bus_is_switchable(hal_usb_driver_c *usbp) {

  return (bool)((usbp->state != HAL_DRV_STATE_UNINIT) &&
                (usbp->state != HAL_DRV_STATE_STOP) &&
                (usbp->state != HAL_DRV_STATE_STOPPING) &&
                (usbp->state != HAL_DRV_STATE_STARTING));
}

/**
 * @brief   Connects the USB device.
 * @note    The device attaches to the bus when the D+ pull-up is enabled.
 * @note    Nothing is done while the driver is stopped or if the device is
 *          attached already: its pull-ups can be driving a remote wake-up.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_connect_bus(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;
  syssts_t sts;

  sts = chSysGetStatusAndLockX();
  if (usb_bus_is_switchable(usbp) &&
      ((u->BASE_CTRL & USBFS_BASE_CTRL_DEV_PU_EN) == 0U)) {
#if WCH_USBFS_CH5 == FALSE
    usb_set_pullups(USBFS_PUE_ATTACHED, 0U);
#endif

    u->BASE_CTRL = (uint8_t)(u->BASE_CTRL | USBFS_BASE_CTRL_DEV_PU_EN);
  }
  chSysRestoreStatusX(sts);
}

/**
 * @brief   Disconnects the USB device.
 * @details The D+ pull-up is removed.
 * @note    The upper layer is not told, as with any other driver: its state
 *          does not change and a transfer in progress stays pending until
 *          the host resets the bus after the next attach, or the driver is
 *          stopped. Nothing is left to be exchanged on its behalf. A SETUP
 *          packet already given to the upper layer is not withdrawn either,
 *          the bus reset after the next attach ends it.
 * @note    Nothing is done while the driver is stopped.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_disconnect_bus(hal_usb_driver_c *usbp) {
  syssts_t sts;

  sts = chSysGetStatusAndLockX();
  if (usb_bus_is_switchable(usbp)) {
    usb_leave_bus(usbp);
  }
  chSysRestoreStatusX(sts);
}

/**
 * @brief   Start of host wake-up procedure.
 * @details The controller has no resume signalling of its own in device
 *          mode: the data lines are driven to the K state through their
 *          pull-ups, D- up and D+ down, for
 *          @p WCH_USBFS_WAKEUP_DURATION milliseconds, as WCH's own
 *          code does. The upper layer is told that the bus has resumed
 *          only if the host answers.
 * @note    The request is asynchronous. Keep timer callback
 *          latency, including preceding callbacks, below 1ms so K is
 *          released within 15ms even at the longest supported setting.
 * @note    On CH32X035 the timer callback writes AFIO_CTLR and the modes of
 *          the pads 16 to 23 of GPIOC: a thread changing them must hold
 *          the kernel lock, for example around @p palSetPadMode().
 * @note    Nothing is done unless the bus is suspended: a detached device
 *          is not, whatever the state of the upper layer, and the host can
 *          have resumed the bus in the meanwhile.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_wakeup_host(hal_usb_driver_c *usbp) {

  /* Start both edges from timer interrupts. One extra tick covers the
     phase of the request, even if suspend happened just before a tick.
     Each intervening bus transition cancels this one-shot request.*/
  chSysLock();
  if ((usbp->wake_phase == WCH_USBFS_WAKE_IDLE) && usb_can_wake(usbp)) {
    usbp->wake_phase = WCH_USBFS_WAKE_GUARD;
    usbp->wake_since = chSysGetRealtimeCounterX();
    chVTDoSetI(&usbp->wake_vt, USB_WAKEUP_IDLE_TIME + 1U, usb_wake_tick, usbp);
  }
  chSysUnlock();
}

/**
 * @brief   USB interrupt service routine.
 * @note    The transfers are continued outside the kernel lock, the upper
 *          layer's callbacks are invoked from here. This relies on
 *          kernel-class interrupts not nesting on this core: no other
 *          interrupt handler can start or abort a transfer in the middle.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_serve_interrupt(hal_usb_driver_c *usbp) {
  wch_usbfs_t *u = usbp->usbfs;
  uint8_t flags, st, mis;
  usbep_t ep;
  bool suspended, retry;

  /* While the driver is stopping no event is served and no callback is
     invoked: an interrupt that was pending when the sources were disabled
     finds nothing to do. The interrupt sources are disabled so that the
     interrupt does not fire again until the stop disables the vector.*/
  if (usbp->state == HAL_DRV_STATE_STOPPING) {
    u->INT_EN = 0U;
    return;
  }

  flags = u->INT_FG;

  /* Bus reset first: a transaction pending at this point belongs to a
     transfer that died with the bus, the reset procedure discards it and
     its flag is cleared, the device would answer NAK otherwise. The other
     flags of this snapshot are equally stale, anything still pending
     enters the interrupt again.*/
  if ((flags & USBFS_INT_BUS_RST) != 0U) {
    chSysLockFromISR();
    usb_cancel_wake_i(usbp);
    chSysUnlockFromISR();
#if WCH_USBFS_CH5 == TRUE
    usbp->discard_after_token = false;
    usb_discard_transfer(u, USBFS_INT_BUS_RST);
#else
    u->INT_FG = (uint8_t)(USBFS_INT_BUS_RST | USBFS_INT_TRANSFER);
#endif
    _usb_reset(usbp);
    return;
  }

  /* A real transaction proves host activity, even during the settling
     interval. Restore the endpoints before passing it to the binder.*/
  if (usbp->suspended && ((flags & USBFS_INT_TRANSFER) != 0U) &&
      ((u->BASE_CTRL & USBFS_BASE_CTRL_DEV_PU_EN) != 0U)) {
    chSysLockFromISR();
    usb_cancel_wake_i(usbp);
    chSysUnlockFromISR();
    usbp->suspended = false;
    _usb_wakeup(usbp);
  }

  /* One transaction. The controller answers NAK to everything but a SETUP
     until the flag is cleared, so the token, the received size and the
     buffers of the other endpoints stay as they are while it is served.
     A SETUP can be received into the endpoint zero buffer meanwhile.*/
  if ((flags & USBFS_INT_TRANSFER) != 0U) {
    st = u->INT_ST;
    ep = (usbep_t)(st & USBFS_INT_ST_ENDP_MASK);

    /* Endpoint zero transactions resolve a deferred packet themselves:
       a SETUP cancels it, an OUT ends its transfer.*/
    retry = usbp->ep0_in_pending && (ep != 0U) &&
            !usb_is_setup(st);
    usbp->serving = true;
    if (usb_is_setup(st)) {
      /* Endpoint zero whatever the endpoint field says, the field is not
         updated by a SETUP transaction. The same test as in
         usb_setup_is_pending().*/
      usb_serve_setup(usbp);
    }
    else if (ep <= (usbep_t)USB_MAX_ENDPOINTS) {
      /* CH5 leaves a completed token in place if SETUP_ACT arrives
         concurrently. Acknowledge this token first. The interrupt then
         repeats with the idle token and SETUP_ACT (CH592 17.2.1, CH572
         16.2.1).*/
      switch (st & USBFS_INT_ST_TOKEN_MASK) {
      case USBFS_INT_ST_TOKEN_IN:
        usb_serve_in(usbp, ep);
        break;
      case USBFS_INT_ST_TOKEN_OUT:
#if WCH_USBFS_CH5 == TRUE
        /* SETUP overwrites EP0 data, but preserves RX_LEN and TOG_OK.
           A matching status OUT has no payload to lose, the data of one
           that is not empty is ignored without a SETUP as well.
           Complete it before the next SETUP can reset the waiter.*/
        if ((ep == 0U) && ((st & USBFS_INT_ST_SETUP_ACT) != 0U) &&
            (((st & USBFS_INT_ST_TOG_OK) == 0U) ||
             ((u->RX_LEN != 0U) &&
              (usbp->ep0state != USB_EP0_OUT_WAITING_STS)) ||
             (usbp->ep0state == USB_EP0_OUT_RX))) {
          break;
        }
#endif
        usb_serve_out(usbp, ep, st);
        break;
      default:
        /* Start of frame, not enabled.*/
        break;
      }
    }
    /* While the flag is set the controller answers NAK to everything but
       a SETUP and the SIE is mostly idle: retry a packet deferred before
       this transaction, unless a bus event is waiting. Under continuous
       traffic on other endpoints the retries below would rarely find the
       SIE idle.*/
    if (retry && usbp->ep0_in_pending &&
        ((u->INT_FG & (USBFS_INT_BUS_RST | USBFS_INT_SUSPEND)) == 0U)) {
      usb_ep0_retry(usbp);
    }
    usbp->serving = false;
#if WCH_USBFS_CH5 == TRUE
    if (usbp->discard_after_token) {
      usbp->discard_after_token = false;
      usb_discard_transfer(u, 0U);
    }
    else
#endif
    {
      u->INT_FG = (uint8_t)USBFS_INT_TRANSFER;
    }
  }

  /* Suspend and resume share one flag and the flag does not say which: the
     state is read from MIS_ST and only its changes are notified. WCH's code
     reads it 10 microseconds after clearing the flag.*/
  if ((flags & USBFS_INT_SUSPEND) != 0U) {
    u->INT_FG = (uint8_t)USBFS_INT_SUSPEND;
    if (usbp->wake_phase == WCH_USBFS_WAKE_GUARD) {
      chSysLockFromISR();
      usb_cancel_wake_i(usbp);
      chSysUnlockFromISR();
    }
  }
  /* Do not expose the PHY's own K pulse or its release to services.
     A software pend samples the live status even if no edge follows.*/
  if ((((flags & USBFS_INT_SUSPEND) != 0U) ||
       (usbp->wake_phase == WCH_USBFS_WAKE_CHECK)) &&
      (usbp->wake_phase != WCH_USBFS_WAKE_DRIVE) &&
      (usbp->wake_phase != WCH_USBFS_WAKE_SETTLE) &&
      ((u->BASE_CTRL & USBFS_BASE_CTRL_DEV_PU_EN) != 0U)) {
    usbp->wake_phase = WCH_USBFS_WAKE_IDLE;
    chSysPolledDelayX(US2RTC(WCH_USBFS_HCLK, 10U));
    mis = u->MIS_ST;
    /* A reset starting during the delay can look like a resume. Leave
       its flag pending for the reset path at the next IRQ entry.*/
    if (((mis & USBFS_MIS_ST_BUS_RST) != 0U) ||
        ((u->INT_FG & USBFS_INT_BUS_RST) != 0U)) {
      return;
    }
    suspended = (bool)((mis & USBFS_MIS_ST_SUSPEND) != 0U);
    if (suspended != usbp->suspended) {
      usbp->suspended = suspended;
      if (suspended) {
        /* The upper layer cancels the transfers, nothing must be left
           waiting in the controller on their behalf.*/
        usb_withdraw_packets(usbp);
        /* The bus has been idle for 3ms. A SETUP exposed by the
           acknowledgement above is older than that, its request is
           cancelled too. Left pending it would look like host activity
           and wake up the device.*/
        if ((u->INT_FG & USBFS_INT_TRANSFER) != 0U) {
          usb_drop_pending(usbp);
        }
        _usb_suspend(usbp);
      }
      else {
        _usb_wakeup(usbp);
      }
    }
  }

  /* SETUP, reset and withdrawal discard the old request first. Without a
     transaction a deferred packet is retried only when a retry is due,
     not on every interrupt, and is deferred again if the controller is
     still busy. After a transaction the retry, if any, has been made
     above and a due one is left to the next interrupt, which is pended
     again because the pending request this entry consumed may have been
     the only one.*/
  if (usbp->ep0_in_pending && usbp->ep0_in_due) {
    if ((flags & USBFS_INT_TRANSFER) == 0U) {
      usbp->ep0_in_due = false;
      usb_ep0_retry(usbp);
    }
    else {
      pficSetPending(WCH_USBFS_IRQ);
    }
  }

  /* The other sources are not used, their flags are just cleared.*/
  flags &= (uint8_t)USBFS_INT_FIFO_OV;
  if (flags != 0U) {
    u->INT_FG = flags;
  }

#if WCH_USBFS_SOF_NOTIFY == TRUE
  /* Start of frame notification made due by the timer, sent only while the
     device is configured, attached and the bus is not suspended.*/
  if (usbp->sof_due) {
    usbp->sof_due = false;
    if (usb_sof_enabled(usbp)) {
      _usb_isr_invoke_sof_cb(usbp);
    }
  }
#endif
}

#endif /* HAL_USE_USB == TRUE */

/** @} */
