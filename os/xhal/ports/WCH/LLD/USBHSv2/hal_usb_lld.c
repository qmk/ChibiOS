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
 * @file    USBHSv2/hal_usb_lld.c
 * @brief   WCH USBHS (second generation) USB subsystem low level driver
 *          source.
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
 * @brief   Endpoint zero packet size, the only one allowed at high speed.
 */
#define EP0_MAX_SIZE                        64U

/**
 * @brief   Largest packet size the USB allows on an endpoint other than
 *          zero, that of a high speed interrupt endpoint.
 */
#define USBHS_MAX_PACKET_SIZE               1024U

/**
 * @brief   Retries of a deferred endpoint zero IN packet made at once.
 * @details Each retry pends the interrupt again. Past this number the
 *          packet is retried at each SOF, so that a SIE that stays busy
 *          does not keep the interrupt handler running.
 */
#define USBHS_EP0_IN_RETRIES                8U

/**
 * @brief   Interrupt sources always enabled while the driver is active.
 */
#define USBHS_INT_DEFAULT                   (USBHS_INT_BUS_RST  |           \
                                             USBHS_INT_SUSPEND  |           \
                                             USBHS_INT_TRANSFER |           \
                                             USBHS_INT_LINK_RDY)

/**
 * @brief   A SETUP packet has been received and not yet served.
 */
#define USBHS_SETUP_LATCHED                 (USBHS_EP_DONE | USBHS_EP_R_SETUP_IS)

/**
 * @brief   Counts an IN packet that was late for the host.
 * @details @p ctrl is the control register of the IN direction as read
 *          before the driver writes it, which clears the flag.
 */
#if (CH32_USB_USBHS_NAK_STATISTICS == TRUE) || defined(__DOXYGEN__)
#define usb_count_in_nak(usbp, ep, ctrl)                                    \
  do {                                                                      \
    if (((ctrl) & USBHS_EP_NAK_ACT) != 0U) {                                \
      (usbp)->in_naks[ep]++;                                                \
    }                                                                       \
  } while (false)
#else
#define usb_count_in_nak(usbp, ep, ctrl)                                    \
  do {                                                                      \
    (void)(ctrl);                                                           \
  } while (false)
#endif

/**
 * @name    Instances
 * @{
 */
/**
 * @brief   Number of enabled driver instances.
 */
#if ((CH32_USB_USE_USBHS == TRUE) && (CH32_USB_USE_USBHS2 == TRUE)) ||      \
    defined(__DOXYGEN__)
#define USB_INSTANCES                       2U
#else
#define USB_INSTANCES                       1U
#endif

/**
 * @brief   Selects a value depending on the instance.
 * @note    It is a constant when a single instance is enabled.
 */
#if (USB_INSTANCES == 2U) || defined(__DOXYGEN__)
#define USB_SELECT(usbp, usbhs, usbhs2)                                     \
  (((usbp) == &USBD2) ? (usbhs2) : (usbhs))
#elif CH32_USB_USE_USBHS2 == TRUE
#define USB_SELECT(usbp, usbhs, usbhs2)     (usbhs2)
#else
#define USB_SELECT(usbp, usbhs, usbhs2)     (usbhs)
#endif

/**
 * @brief   Index of the instance memory.
 */
#if (USB_INSTANCES == 2U) || defined(__DOXYGEN__)
#define USB_INDEX(usbp)                     USB_SELECT(usbp, 0U, 1U)
#else
#define USB_INDEX(usbp)                     0U
#endif

/**
 * @brief   Interrupt vector of the instance.
 */
#define USB_IRQ_NUMBER(usbp)                                                \
  USB_SELECT(usbp, CH32_USBHS_NUMBER, CH32_USBHS2_NUMBER)
/** @} */

/**
 * @brief   Toggle field for a data PID.
 */
#define USBHS_EP_TOG(pid)                                                   \
  (((pid) != 0U) ? USBHS_EP_TOG_DATA1 : USBHS_EP_TOG_DATA0)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   USB1 driver identifier.
 */
#if (CH32_USB_USE_USBHS == TRUE) || defined(__DOXYGEN__)
hal_usb_driver_c USBD1;
#endif

/**
 * @brief   USB2 driver identifier.
 */
#if (CH32_USB_USE_USBHS2 == TRUE) || defined(__DOXYGEN__)
hal_usb_driver_c USBD2;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Default configuration.
 */
static const hal_usb_config_t default_usb_config = {
};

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
} ep0_state[USB_INSTANCES];

/**
 * @brief   EP0 initialization structures.
 */
#define USB_EP0_CONFIG(n) {                                                 \
  .ep_mode          = USB_EP_MODE_TYPE_CTRL,                                \
  .setup_cb         = _usb_ep0setup,                                        \
  .in_cb            = _usb_ep0in,                                           \
  .out_cb           = _usb_ep0out,                                          \
  .in_maxsize       = (uint16_t)EP0_MAX_SIZE,                               \
  .out_maxsize      = (uint16_t)EP0_MAX_SIZE,                               \
  .in_state         = &ep0_state[n].in,                                     \
  .out_state        = &ep0_state[n].out,                                    \
  .ep_buffers       = 1U,                                                   \
  .setup_buf        = NULL                                                  \
}

static const USBEndpointConfig ep0config[USB_INSTANCES] = {
  USB_EP0_CONFIG(0),
#if USB_INSTANCES == 2U
  USB_EP0_CONFIG(1),
#endif
};

/**
 * @brief   Endpoint zero buffer.
 * @note    The controller has a single buffer for SETUP packets, OUT data
 *          and IN data of endpoint zero.
 */
static uint32_t ep0_buffer[USB_INSTANCES][EP0_MAX_SIZE / 4U];

/**
 * @brief   Copy of an OUT packet of endpoint zero.
 * @details A packet goes to its destination only after checking that a
 *          SETUP packet has not replaced it in the endpoint buffer while it
 *          was being copied.
 */
static uint8_t ep0_snapshot[USB_INSTANCES][EP0_MAX_SIZE];

/**
 * @brief   Buffers pool of the other endpoints.
 * @note    The controller requires buffers aligned to four bytes.
 */
static uint32_t ep_buffers[USB_INSTANCES][CH32_USB_USBHS_BUFFERS_SIZE / 4U];

#if (CH32_USB_USBHS_HIGH_SPEED == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Payload of the test packet, USB 2.0 specification 7.1.20.
 */
static const uint8_t usb_test_packet[53] = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA,
  0xEE, 0xEE, 0xEE, 0xEE, 0xEE, 0xEE, 0xEE, 0xEE,
  0xFE, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
  0x7F, 0xBF, 0xDF, 0xEF, 0xF7, 0xFB, 0xFD,
  0xFC, 0x7E, 0xBF, 0xDF, 0xEF, 0xF7, 0xFB, 0xFD, 0x7E
};

/**
 * @brief   Buffer the test packet is sent from.
 * @note    The controller takes the packet from RAM. The buffers pool is
 *          not used: its content belongs to the endpoints.
 */
static uint32_t
test_packet_buffer[USB_INSTANCES][(sizeof usb_test_packet + 3U) / 4U];
#endif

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

  p = (uint8_t *)ep_buffers[USB_INDEX(usbp)] + usbp->noffset;
  usbp->noffset = (uint16_t)(usbp->noffset + size);

  return p;
}

/**
 * @brief   Checks if a SETUP packet is waiting to be served.
 * @details The packet is in the endpoint zero buffer and the completion
 *          flag of the receiver is its only trace: until the interrupt
 *          handler has taken it, the buffer must not be written and the
 *          receiver must not be made to answer ACK, see usb_prepare_out().
 *
 * @param[in] u         pointer to the registers block
 * @return              The check result.
 */
static inline bool usb_setup_is_latched(wch_usbhs_t *u) {

  return (bool)((u->UEP[0].RX_CTRL & USBHS_SETUP_LATCHED) ==
                USBHS_SETUP_LATCHED);
}

/**
 * @brief   Response of an endpoint direction that has no packet to
 *          exchange.
 *
 * @param[in] sidep     pointer to the endpoint direction context
 * @return              The response field value.
 */
static inline uint8_t usb_idle_response(const wch_usbhs_ep_side_t *sidep) {

  return sidep->halted ? (uint8_t)USBHS_EP_RES_STALL :
                         (uint8_t)USBHS_EP_RES_NAK;
}

/**
 * @brief   Latches the negotiated speed if the link is up.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_latch_speed(hal_usb_driver_c *usbp) {
  uint8_t mis;

  mis = usbp->usbhs->MIS_ST;
  if ((mis & USBHS_MIS_ST_READY) != 0U) {
    usbp->high_speed = (bool)((mis & USBHS_MIS_ST_HS_MOD) != 0U);
    usbp->link_ready = true;
  }
}

/**
 * @brief   Copies an IN packet into the shared endpoint zero buffer.
 * @details The SIE can write a SETUP at any time. On the CH32V205, at
 *          both speeds, the first observed idle after the buffer changed
 *          was accompanied by RX completion. Check the SIE first, then
 *          RX_CTRL.DONE, before storing the two words a SETUP can
 *          overwrite. SETUP_IS alone can still describe the previous
 *          transaction after the receive completion has been cleared.
 *          A SETUP starting after the idle read must still reach RAM
 *          after the stores. Keep this empirical interval short and
 *          exclude fast interrupts from it. At high speed it is short
 *          enough from an HCLK of 72MHz, which hal_usb_lld.h requires.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] src       first byte of this packet
 * @param[in] n         number of bytes in this packet, one to 64
 * @return              Whether the packet was copied.
 */
static bool usb_ep0_try_in(hal_usb_driver_c *usbp, const uint8_t *src,
                           size_t n) {
  wch_usbhs_t *u = usbp->usbhs;
  uint32_t *buf = ep0_buffer[USB_INDEX(usbp)];
  uint32_t head[2] = {0U, 0U};
  unsigned attempt;

  /* The source need not be aligned or contain a full eight bytes.*/
  memcpy(head, src, n < sizeof head ? n : sizeof head);
  /* Bound the work per entry. Restore the incoming interrupt state
     between attempts so fast interrupts can run.*/
  for (attempt = 0U; attempt < 8U; attempt++) {
    uint32_t idle, rx, sts;

    __asm__ volatile ("csrrci %[sts], mstatus, 8" __QINGKE_MASK_FENCE "\n\t"
                      "lbu %[idle], %[mis](%[usb])\n\t"
                      "lbu %[rx], %[ctrl](%[usb])\n\t"
                      "andi %[idle], %[idle], %[free]\n\t"
                      "andi %[rx], %[rx], %[mask]\n\t"
                      "beqz %[idle], 1f\n\t"
                      "bnez %[rx], 1f\n\t"
                      "sw %[a], 0(%[dst])\n\t"
                      "sw %[b], 4(%[dst])\n"
                      "1: andi %[sts], %[sts], 8\n\t"
                      "csrs mstatus, %[sts]"
                      : [sts] "=&r" (sts), [idle] "=&r" (idle),
                        [rx] "=&r" (rx)
                      : [usb] "r" (u), [dst] "r" (buf),
                        [a] "r" (head[0]), [b] "r" (head[1]),
                        [mis] "i" (offsetof(wch_usbhs_t, MIS_ST)),
                        [ctrl] "i" (offsetof(wch_usbhs_t, UEP[0].RX_CTRL)),
                        [free] "i" (USBHS_MIS_ST_SIE_FREE),
                        [mask] "i" (USBHS_EP_DONE)
                      : "memory");
    if (rx != 0U) {
      return false;
    }
    if (idle != 0U) {
      /* A SETUP never writes beyond the first eight bytes.*/
      if (n > sizeof head) {
        memcpy(buf + 2, src + sizeof head, n - sizeof head);
      }
      return true;
    }
  }
  return false;
}

/**
 * @brief   Ends the deferral of an endpoint zero IN packet.
 * @details The packet was written, or the transfer it belongs to is over.
 *          The SOF interrupt goes back off if it was enabled only for the
 *          retries.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_ep0_end_deferral(hal_usb_driver_c *usbp) {

  usbp->ep0_in_pending = false;
  usbp->ep0_in_retries = 0U;
  if (usbp->ep0_in_sof) {
    usbp->ep0_in_sof = false;
    usbp->usbhs->INT_EN &= (uint8_t)~USBHS_INT_SOF_ACT;
  }
}

/**
 * @brief   Defers an endpoint zero IN packet that could not be written.
 * @details The first retries pend the interrupt. The later ones wait for
 *          a SOF, the interrupt of which is enabled for them if it is off.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_ep0_defer(hal_usb_driver_c *usbp) {
  wch_usbhs_t *u = usbp->usbhs;

  usbp->ep0_in_pending = true;
  if (usbp->ep0_in_retries < USBHS_EP0_IN_RETRIES) {
    usbp->ep0_in_retries++;
    pficSetPending(USB_IRQ_NUMBER(usbp));
  }
  else if ((u->INT_EN & USBHS_INT_SOF_ACT) == 0U) {
    usbp->ep0_in_sof = true;
    u->INT_EN |= (uint8_t)USBHS_INT_SOF_ACT;
  }
}

/**
 * @brief   Makes the next packet of an IN transfer available to the host.
 * @note    An halted endpoint answers STALL, the packet is exchanged after
 *          the halt condition has been cleared.
 * @note    On endpoint zero a packet with data waits, if the SIE is busy,
 *          for a later pass of the interrupt handler, see
 *          @p USBHS_EP0_IN_RETRIES.
 * @note    On endpoint zero the packet is withdrawn again if a SETUP
 *          packet is flagged right after it was made available.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 */
static void usb_prepare_in(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbhs_t *u = usbp->usbhs;
  const USBEndpointConfig *epcp = usbp->epc[ep];
  USBInEndpointState *iesp = epcp->in_state;
  wch_usbhs_ep_side_t *sidep = &usbp->epd[ep].in;
  size_t n;
  uint8_t pid;

  /* In a test mode nothing is exchanged any more, the transfer stays
     pending.*/
  if (usb_lld_in_test_mode(usbp)) {
    return;
  }

  /* A new SETUP packet supersedes whatever endpoint zero was doing, the
     packet is in the buffer that this function would overwrite.*/
  if ((ep == 0U) && usb_setup_is_latched(u)) {
    return;
  }

  /* Size of this packet, zero for a zero size transfer.*/
  n = iesp->txsize - iesp->txlast;
  if (n > (size_t)epcp->in_maxsize) {
    n = (size_t)epcp->in_maxsize;
  }
  if (ep == 0U) {
    if ((n > 0U) && !usb_ep0_try_in(usbp, iesp->txbuf + iesp->txlast, n)) {
      /* Leave the endpoint at NAK and the transfer position unchanged.
         A pending receive ends this data stage, its service ends the
         deferral. Otherwise the packet is retried later.*/
      if ((u->UEP[0].RX_CTRL & USBHS_EP_DONE) == 0U) {
        usb_ep0_defer(usbp);
      }
      return;
    }
    usb_ep0_end_deferral(usbp);
    if (usb_setup_is_latched(u)) {
      return;
    }
  }
  else if (n > 0U) {
    memcpy(sidep->buf, iesp->txbuf + iesp->txlast, n);
  }
  iesp->txlast += n;

  pid = sidep->next_pid;
  sidep->next_pid ^= 1U;
  sidep->armed = true;

  u->UEP[ep].T_LEN   = (uint16_t)n;
  usb_count_in_nak(usbp, ep, u->UEP[ep].TX_CTRL);
  u->UEP[ep].TX_CTRL = (uint8_t)(USBHS_EP_KEEP_FLAGS | USBHS_EP_TOG(pid) |
                                 (sidep->halted ? USBHS_EP_RES_STALL :
                                                  USBHS_EP_RES_ACK));

  /* A SETUP packet flagged after the check above. The controller makes
     the endpoint answer NAK when it raises the flag (measured on the
     CH32V205: in the same poll, 2 to 8 us after the bytes), and the write
     above may have made it answer again with a packet of the request the
     SETUP packet supersedes. The packet is withdrawn, the SETUP packet is
     served next. A SETUP packet flagged after this read meets the NAK of
     the controller. A transaction the controller started before the
     withdrawal cannot be recalled: a packet the host took is completed,
     as the last packet of a transfer, before the SETUP packet is served.
     The fence keeps the read after the write above, no manual of the
     QingKe V3B core orders device accesses.*/
  if (ep == 0U) {
    __asm__ volatile ("fence o, i" : : : "memory");
    if (usb_setup_is_latched(u)) {
      sidep->armed = false;
      u->UEP[0].TX_CTRL = (uint8_t)(USBHS_EP_KEEP_FLAGS | USBHS_EP_TOG(pid) |
                                    USBHS_EP_RES_NAK);
    }
  }
}

/**
 * @brief   Makes an OUT endpoint accept the next packet of a transfer.
 * @note    An halted endpoint answers STALL, the packet is exchanged after
 *          the halt condition has been cleared.
 * @note    On endpoint zero reception is withdrawn if a SETUP packet is
 *          flagged at the check following the receive control write.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 */
static void usb_prepare_out(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbhs_t *u = usbp->usbhs;
  wch_usbhs_ep_side_t *sidep = &usbp->epd[ep].out;
  uint8_t ctrl;

  /* In a test mode nothing is exchanged any more, the transfer stays
     pending.*/
  if (usb_lld_in_test_mode(usbp)) {
    return;
  }

  /* A SETUP packet not yet served supersedes this transfer.*/
  if ((ep == 0U) && usb_setup_is_latched(u)) {
    return;
  }

  sidep->armed = true;
  ctrl = (uint8_t)(USBHS_EP_KEEP_FLAGS | USBHS_EP_TOG(sidep->next_pid));
  u->UEP[ep].RX_CTRL = (uint8_t)(ctrl | (sidep->halted ? USBHS_EP_RES_STALL :
                                                         USBHS_EP_RES_ACK));

  /* A SETUP packet flagged between the check and the write above can have
     the controller's NAK replaced by ACK. On the CH32V205, at full and
     high speed, writing ACK with a SETUP packet pending allowed the data
     stage of a control write to replace it in the buffer, clearing the
     SETUP flag but leaving DONE set. NAK is restored if the SETUP packet
     is still flagged. A transaction already started cannot be recalled:
     if it replaces the SETUP packet its data can be taken for that of the
     superseded transfer. The fence orders the read after the write.*/
  if (ep == 0U) {
    __asm__ volatile ("fence o, i" : : : "memory");
    if (usb_setup_is_latched(u)) {
      sidep->armed = false;
      u->UEP[0].RX_CTRL = (uint8_t)(ctrl | USBHS_EP_RES_NAK);
    }
  }
}

/**
 * @brief   Serves the end of an IN transaction.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 */
static void usb_serve_in(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbhs_t *u = usbp->usbhs;
  wch_usbhs_ep_side_t *sidep = &usbp->epd[ep].in;
  USBInEndpointState *iesp;

  /* The event is acknowledged and the endpoint answers NAK, or STALL when
     halted, until the next packet is ready. The PID of that packet is
     written now, ahead of the response. Written together with the ACK
     response, packets were lost in pairs at high speed on a CH32V407 and
     a CH32V467: a packet armed as DATA1 was dropped by the host as a
     repetition, as if the controller took the PID too late for the IN
     token being answered. That is inferred, the reference manual does not
     describe it, and the CH32V205 did not show the loss.*/
  sidep->armed = false;
  u->UEP[ep].TX_CTRL = (uint8_t)(USBHS_EP_TOG(sidep->next_pid) |
                                 usb_idle_response(sidep));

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
 * @note    The packet is taken out of the endpoint buffer before the
 *          completion is acknowledged: on endpoint zero a SETUP packet can
 *          replace it in the buffer as soon as that is done.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 * @param[in] rxctrl    receive control register value
 */
static void usb_serve_out(hal_usb_driver_c *usbp, usbep_t ep, uint8_t rxctrl) {
  wch_usbhs_t *u = usbp->usbhs;
  const USBEndpointConfig *epcp = usbp->epc[ep];
  wch_usbhs_ep_side_t *sidep = &usbp->epd[ep].out;
  USBOutEndpointState *oesp = NULL;
  size_t n;
  bool active, match;

  /* Events of transfers that are no more active are discarded. A packet
     with an unexpected PID is a retransmission by an host that lost the
     handshake of the previous one: it has been acknowledged again and it
     is not data.*/
  active = (bool)((epcp != NULL) &&
                  ((usbp->receiving & (uint16_t)(1U << ep)) != 0U));
  match  = (bool)(active && ((rxctrl & USBHS_EP_R_TOG_MATCH) != 0U));

  n = 0U;
  if (match) {
    /* Size received, never more than what was asked or than the endpoint
       buffer can hold.*/
    oesp = epcp->out_state;
    n = (size_t)u->UEP_RX[ep].RX_LEN;
    if (n > oesp->rxsize) {
      n = oesp->rxsize;
    }
    if (n > (size_t)epcp->out_maxsize) {
      n = (size_t)epcp->out_maxsize;
    }
    if (ep == 0U) {
      /* The packet is copied aside first. If a SETUP packet has taken its
         place in the buffer the copy is not reliable: the transfer is
         superseded and its destination is left untouched, the caller
         serves the SETUP packet.*/
      memcpy(ep0_snapshot[USB_INDEX(usbp)], sidep->buf, n);
      if ((u->UEP[0].RX_CTRL & USBHS_EP_R_SETUP_IS) != 0U) {
        return;
      }
      if (n > 0U) {
        memcpy(oesp->rxbuf, ep0_snapshot[USB_INDEX(usbp)], n);
      }
    }
    else if (n > 0U) {
      memcpy(oesp->rxbuf, sidep->buf, n);
    }

    if (n > 0U) {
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

  /* The event is acknowledged. The controller has already stopped accepting
     packets on this endpoint, it does that after each one.*/
  sidep->armed = false;
  u->UEP[ep].RX_CTRL = (uint8_t)(USBHS_EP_TOG(sidep->next_pid) |
                                 usb_idle_response(sidep));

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
 * @brief   Serves the endpoint zero events.
 * @details All the traffic of endpoint zero shares one buffer and a SETUP
 *          packet can arrive at any time, also in place of the packet a
 *          transfer was waiting for: it is taken out of the buffer before
 *          anything else is done.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_serve_ep0(hal_usb_driver_c *usbp) {
  wch_usbhs_t *u = usbp->usbhs;
  uint8_t rxctrl, txctrl;

  rxctrl = u->UEP[0].RX_CTRL;
  txctrl = u->UEP[0].TX_CTRL;
  if ((rxctrl & USBHS_SETUP_LATCHED) != USBHS_SETUP_LATCHED) {

    /* Ordinary completions. The end of a status stage can enter a test
       mode, nothing else is served then.*/
    if ((txctrl & USBHS_EP_DONE) != 0U) {
      usb_serve_in(usbp, 0U);
      if (usb_lld_in_test_mode(usbp)) {
        return;
      }
    }
    if ((rxctrl & USBHS_EP_DONE) == 0U) {
      return;
    }

    usb_ep0_end_deferral(usbp);

    /* An OUT packet nobody is waiting for while an IN packet is waiting to
       be sent: the host has moved to the status stage of a control read.
       If the waiting packet is the last one of the data stage the host has
       received it and its handshake got lost: the data stage is completed
       now, the upper layer then waits for the status stage, which is this
       packet. Otherwise the host has not taken the rest of the data and
       the IN packet is withdrawn: the data stage is over and the buffer it
       is in may have been written by the OUT packet. The request then
       ends, as far as the upper layer is concerned, with the next SETUP
       packet.*/
    if (((usbp->receiving & 1U) == 0U) && usbp->epd[0].in.armed) {
      if ((usbp->epc[0] != NULL) && ((usbp->transmitting & 1U) != 0U) &&
          (usbp->epc[0]->in_state->txlast >=
           usbp->epc[0]->in_state->txsize)) {
        usb_serve_in(usbp, 0U);
      }
      if (usbp->epd[0].in.armed) {
        usbp->epd[0].in.armed = false;
        u->UEP[0].TX_CTRL = (uint8_t)(USBHS_EP_TOG(usbp->epd[0].in.next_pid) |
                                      usb_idle_response(&usbp->epd[0].in));
      }
    }
    usb_serve_out(usbp, 0U, rxctrl);

    /* A SETUP packet received while the OUT packet was being served: its
       completion flag can have been cleared together with the one of the
       OUT packet, it is served now.*/
    if ((u->UEP[0].RX_CTRL & USBHS_EP_R_SETUP_IS) == 0U) {
      return;
    }
    txctrl = u->UEP[0].TX_CTRL;
  }

  /* The new request supersedes any unarmed reply.*/
  usb_ep0_end_deferral(usbp);
  memcpy(usbp->setup_pkt, ep0_buffer[USB_INDEX(usbp)],
         sizeof usbp->setup_pkt);

  /* The end of the last IN packet of a control transfer and the next SETUP
     packet are often pending together, the former is served first. A
     transfer interrupted half way by a SETUP packet is abandoned instead,
     going on with it would write the buffer.*/
  if (((txctrl & USBHS_EP_DONE) != 0U) &&
      (ep0_state[USB_INDEX(usbp)].in.txlast >=
       ep0_state[USB_INDEX(usbp)].in.txsize)) {
    usb_serve_in(usbp, 0U);
    if (usb_lld_in_test_mode(usbp)) {
      return;
    }
  }

  /* Both directions restart from DATA1 and stop answering, this also
     acknowledges the events and removes a stall condition.*/
  usbp->epd[0].in.next_pid  = 1U;
  usbp->epd[0].in.armed     = false;
  usbp->epd[0].in.halted    = false;
  usbp->epd[0].out.next_pid = 1U;
  usbp->epd[0].out.armed    = false;
  usbp->epd[0].out.halted   = false;
  u->UEP[0].TX_CTRL = (uint8_t)(USBHS_EP_TOG_DATA1 | USBHS_EP_RES_NAK);
  if (((usbp->setup_pkt[0] & 0x80U) != 0U) &&
      ((usbp->setup_pkt[6] | usbp->setup_pkt[7]) != 0U)) {
    /* Control read: the status stage is accepted from now on. The host
       starts it when it has all the data it wants, also when the
       handshake of the last data packet got lost and the transfer does
       not look complete from this side.*/
    u->UEP[0].RX_CTRL = (uint8_t)(USBHS_EP_TOG_DATA1 | USBHS_EP_RES_ACK);
  }
  else {
    u->UEP[0].RX_CTRL = (uint8_t)(USBHS_EP_TOG_DATA1 | USBHS_EP_RES_NAK);
  }

  /* The speed is normally known by now, this covers a link event that got
     lost.*/
  if (!usbp->link_ready) {
    usb_latch_speed(usbp);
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
  wch_usbhs_t *u = usbp->usbhs;
  wch_usbhs_ep_context_t *epdp;
  usbep_t ep;
  uint8_t ctrl;

  /* Endpoint zero. A SETUP packet waiting to be served is left alone, it
     starts a new request.*/
  usb_ep0_end_deferral(usbp);
  epdp = &usbp->epd[0];
  if (epdp->in.armed) {
    epdp->in.armed = false;
    u->UEP[0].TX_CTRL = (uint8_t)(USBHS_EP_TOG(epdp->in.next_pid) |
                                  usb_idle_response(&epdp->in));
  }
  if (!usb_setup_is_latched(u)) {
    epdp->out.armed = false;
    u->UEP[0].RX_CTRL = (uint8_t)(USBHS_EP_TOG(epdp->out.next_pid) |
                                  usb_idle_response(&epdp->out));
  }

  for (ep = 1U; ep <= (usbep_t)USB_MAX_ENDPOINTS; ep++) {
    if (usbp->epc[ep] == NULL) {
      continue;
    }
    epdp = &usbp->epd[ep];
    if (epdp->in.armed) {
      epdp->in.armed = false;
      if ((u->UEP[ep].TX_CTRL & USBHS_EP_DONE) == 0U) {
        epdp->in.next_pid ^= 1U;
      }
      u->UEP[ep].TX_CTRL = (uint8_t)(USBHS_EP_TOG(epdp->in.next_pid) |
                                     usb_idle_response(&epdp->in));
    }
    if (epdp->out.armed) {
      epdp->out.armed = false;
      ctrl = u->UEP[ep].RX_CTRL;
      if (((ctrl & USBHS_EP_DONE) != 0U) &&
          ((ctrl & USBHS_EP_R_TOG_MATCH) != 0U)) {
        /* Received and acknowledged, the packet is lost with the
           transfer but the sequence goes on. A repeated packet does not
           advance it.*/
        epdp->out.next_pid ^= 1U;
      }
      u->UEP[ep].RX_CTRL = (uint8_t)(USBHS_EP_TOG(epdp->out.next_pid) |
                                     usb_idle_response(&epdp->out));
    }
  }
}

/**
 * @brief   Takes the device off the bus.
 * @details The link layer is held in reset and the device is disabled,
 *          the packets waiting on the endpoints are withdrawn. A SETUP
 *          packet not yet served is from the connection that has just
 *          ended, it is discarded with its completion flag, and so is a bus
 *          reset not yet served. The link is not ready any more and its
 *          speed is unknown.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_leave_bus(hal_usb_driver_c *usbp) {
  wch_usbhs_t *u = usbp->usbhs;

  u->CTRL = (uint8_t)((u->CTRL & ~USBHS_CTRL_DEV_EN) | USBHS_CTRL_RST_LINK);
  usb_withdraw_packets(usbp);
  usbp->epd[0].out.armed = false;
  u->UEP[0].RX_CTRL = (uint8_t)(USBHS_EP_TOG(usbp->epd[0].out.next_pid) |
                                usb_idle_response(&usbp->epd[0].out));
  usbp->suspended         = false;
  usbp->link_ready        = false;
  usbp->high_speed        = false;
  u->INT_FG = (uint8_t)(USBHS_INT_BUS_RST | USBHS_INT_SUSPEND |
                        USBHS_INT_SOF_ACT | USBHS_INT_LINK_RDY);
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if (CH32_USB_USE_USBHS == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USBHS interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USBHS_HANDLER) {

  CH_IRQ_PROLOGUE();

  usb_lld_serve_interrupt(&USBD1);

  CH_IRQ_EPILOGUE();
}
#endif /* CH32_USB_USE_USBHS == TRUE */

#if (CH32_USB_USE_USBHS2 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USBHS2 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USBHS2_HANDLER) {

  CH_IRQ_PROLOGUE();

  usb_lld_serve_interrupt(&USBD2);

  CH_IRQ_EPILOGUE();
}
#endif /* CH32_USB_USE_USBHS2 == TRUE */

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level USB driver initialization.
 *
 * @notapi
 */
void usb_lld_init(void) {

#if CH32_USB_USE_USBHS == TRUE
  /* Driver initialization.*/
  usbObjectInit(&USBD1);
  USBD1.usbhs   = (wch_usbhs_t *)CH32_USBHS_BASE;
  USBD1.noffset = 0U;
#endif

#if CH32_USB_USE_USBHS2 == TRUE
  /* Driver initialization.*/
  usbObjectInit(&USBD2);
  USBD2.usbhs   = (wch_usbhs_t *)CH32_USBHS2_BASE;
  USBD2.noffset = 0U;
#endif
}

/**
 * @brief   Configures and activates the USB peripheral.
 * @note    The device is not attached to the bus, see @p usbConnectBus().
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t usb_lld_start(hal_usb_driver_c *usbp) {
  wch_usbhs_t *u = usbp->usbhs;

  if (usbp->config == NULL) {
    usbp->config = &default_usb_config;
  }

  if (false) {
  }
#if CH32_USB_USE_USBHS == TRUE
  else if (&USBD1 == usbp) {
    /* The controllers are clocked by the same 480MHz PLL.*/
    if (ch32_usbhs_pll_enable()) {
      return HAL_RET_HW_FAILURE;
    }
    rccEnableUSBHS(true);
  }
#endif
#if CH32_USB_USE_USBHS2 == TRUE
  else if (&USBD2 == usbp) {
    if (ch32_usbhs_pll_enable()) {
      return HAL_RET_HW_FAILURE;
    }
    rccEnableUSBHS2(true);
  }
#endif
  else {
    chDbgAssert(false, "invalid USB instance");
    return HAL_RET_NO_RESOURCE;
  }

  /* The SIE leaves the reset state with the link still held, everything
     is masked and cleared.*/
  u->CTRL             = (uint8_t)(USBHS_CTRL_RST_LINK |
                                  USBHS_CTRL_PHY_SUSPENDM);
  u->INT_EN           = 0U;
  u->INT_FG           = 0xFFU;
  u->TEST_MODE        = 0U;
#if CH32_USB_USBHS_HIGH_SPEED == TRUE
  usbp->test_mode     = false;
#endif
  u->UEP_TX_EN        = 0U;
  u->UEP_RX_EN        = 0U;
  u->UEP_T_TOG_AUTO   = 0U;
  u->UEP_R_TOG_AUTO   = 0U;
  u->UEP_T_BURST      = 0U;
  u->UEP_T_BURST_MODE = 0U;
  u->UEP_R_BURST      = 0U;
  u->UEP_R_RES_MODE   = 0U;
  u->UEP_AF_MODE      = 0U;

  /* Reset procedure enforced on driver start.*/
  usb_lld_reset(usbp);

#if CH32_USB_USBHS_HIGH_SPEED == TRUE
  u->BASE_MODE = (uint8_t)USBHS_BASE_MODE_HIGH;
#else
  u->BASE_MODE = (uint8_t)USBHS_BASE_MODE_FULL;
#endif

  /* Interrupt sources. The SOF one is added by the reset procedure when
     required.*/
  u->INT_EN |= (uint8_t)USBHS_INT_DEFAULT;
  pficEnableVector(USB_IRQ_NUMBER(usbp),
                   USB_SELECT(usbp, CH32_IRQ_USBHS_PRIORITY,
                              CH32_IRQ_USBHS2_PRIORITY));

  /* The link stays in reset: releasing it is what attaches the device
     to the bus, which the application asks for with usbConnectBus().*/
  u->CTRL = (uint8_t)(USBHS_CTRL_RST_LINK | USBHS_CTRL_DMA_EN |
                      USBHS_CTRL_PHY_SUSPENDM);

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
  wch_usbhs_t *u = usbp->usbhs;

  /* The interrupt flags survive the SIE reset, they are cleared first.*/
  u->INT_EN = 0U;
  pficDisableVector(USB_IRQ_NUMBER(usbp));
  usb_ep0_end_deferral(usbp);
  u->INT_FG = 0xFFU;
  /* A test mode, if one was entered, ends here.*/
  u->TEST_MODE = 0U;
#if CH32_USB_USBHS_HIGH_SPEED == TRUE
  usbp->test_mode = false;
#endif
  u->CTRL   = (uint8_t)(USBHS_CTRL_RST_SIE | USBHS_CTRL_RST_LINK);

  if (false) {
  }
#if CH32_USB_USE_USBHS == TRUE
  else if (&USBD1 == usbp) {
    rccDisableUSBHS();
  }
#endif
#if CH32_USB_USE_USBHS2 == TRUE
  else if (&USBD2 == usbp) {
    rccDisableUSBHS2();
  }
#endif

  ch32_usbhs_pll_disable();
  usbp->link_ready = false;
  usbp->high_speed = false;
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
  wch_usbhs_t *u = usbp->usbhs;

  /* Reset device address.*/
  u->DEV_AD = 0U;

  /* The speed is negotiated again.*/
  usbp->suspended  = false;
  usbp->link_ready = false;
  usbp->high_speed = false;

  /* All the endpoints but endpoint zero are disabled.*/
  usb_lld_disable_endpoints(usbp);

  /* EP0 initialization.*/
  usbp->epc[0] = &ep0config[USB_INDEX(usbp)];
  usb_lld_init_endpoint(usbp, 0U);

#if CH32_USB_USBHS_SOF_INTERRUPT == TRUE
  /* The binder SOF service needs frame interrupts. The decision is taken
     here because a binder can be attached after the driver start and this
     path runs on every bus reset.*/
  if (usbp->binder != NULL) {
    u->INT_EN |= (uint8_t)USBHS_INT_SOF_ACT;
  }
#endif
}

/**
 * @brief   Sets the USB address.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_set_address(hal_usb_driver_c *usbp) {

  usbp->usbhs->DEV_AD = (uint8_t)(usbp->address & 0x7FU);
}

/**
 * @brief   Enables an endpoint.
 * @pre     For an endpoint other than zero, outside a test mode: not an
 *          isochronous or control endpoint, a direction with a state has a
 *          packet size of one to 1024 bytes, and the buffers fit in the
 *          pool, see @p CH32_USB_USBHS_BUFFERS_SIZE. These are programming
 *          errors, caught by assertions in a build with
 *          @p CH_DBG_ENABLE_ASSERTS.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_init_endpoint(hal_usb_driver_c *usbp, usbep_t ep) {
  wch_usbhs_t *u = usbp->usbhs;
  const USBEndpointConfig *epcp = usbp->epc[ep];
  wch_usbhs_ep_context_t *epdp = &usbp->epd[ep];
  uint16_t epmask = (uint16_t)(1U << ep);
  size_t insize, outsize, maxlen;

  /* In a test mode the endpoint registers are not written any more.*/
  if (usb_lld_in_test_mode(usbp)) {
    return;
  }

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

    epdp->in.buf       = (uint8_t *)ep0_buffer[USB_INDEX(usbp)];
    epdp->out.buf      = (uint8_t *)ep0_buffer[USB_INDEX(usbp)];
    u->UEP0_DMA        = (uint32_t)ep0_buffer[USB_INDEX(usbp)];
    u->UEP_MAX_LEN[0]  = EP0_MAX_SIZE;
    u->UEP[0].T_LEN    = 0U;
    u->UEP[0].TX_CTRL  = (uint8_t)(USBHS_EP_TOG_DATA0 | USBHS_EP_RES_NAK);
    u->UEP[0].RX_CTRL  = (uint8_t)(USBHS_EP_TOG_DATA0 | USBHS_EP_RES_NAK);
    u->UEP_TX_EN      |= 1U;
    u->UEP_RX_EN      |= 1U;
    return;
  }

  /* The packet size register is shared by the two directions of an
     endpoint number and it is the limit of what the controller writes in
     the receive buffer, which is sized accordingly. Only the directions
     in use count.*/
  insize  = (epcp->in_state != NULL) ? (size_t)epcp->in_maxsize : 0U;
  outsize = (epcp->out_state != NULL) ? (size_t)epcp->out_maxsize : 0U;
  maxlen  = (insize > outsize) ? insize : outsize;

  /* A direction in use (with a state) needs a packet size up to the
     largest the USB allows, the controller would write outside the pool
     otherwise. Isochronous endpoints are not supported, see the driver
     header, and a control endpoint is only endpoint zero.*/
  chDbgAssert((epcp->in_state == NULL) ||
              ((insize > 0U) && (insize <= USBHS_MAX_PACKET_SIZE)),
              "invalid IN packet size");
  chDbgAssert((epcp->out_state == NULL) ||
              ((outsize > 0U) && (outsize <= USBHS_MAX_PACKET_SIZE)),
              "invalid OUT packet size");
  chDbgAssert(((epcp->ep_mode & USB_EP_MODE_TYPE) != USB_EP_MODE_TYPE_ISOC) &&
              ((epcp->ep_mode & USB_EP_MODE_TYPE) != USB_EP_MODE_TYPE_CTRL),
              "unsupported endpoint type");
  if (outsize > 0U) {
    outsize = maxlen;
  }
  insize  = (insize + 3U) & ~(size_t)3U;
  outsize = (outsize + 3U) & ~(size_t)3U;
  chDbgAssert((insize + outsize) <=
              (sizeof ep_buffers[0] - (size_t)usbp->noffset),
              "endpoint buffers pool exhausted");

  /* Data toggles are handled by the driver, the hardware splitting of
     transfers is not used.*/
  u->UEP_T_TOG_AUTO &= (uint16_t)~epmask;
  u->UEP_R_TOG_AUTO &= (uint16_t)~epmask;
  u->UEP_T_BURST    &= (uint8_t)~epmask;
  u->UEP_R_BURST    &= (uint8_t)~epmask;

  u->UEP_MAX_LEN[ep] = (uint32_t)maxlen;

  if (epcp->in_state != NULL) {
    epdp->in.buf = usb_buffer_alloc(usbp, insize);
    u->UEP_TX_DMA[ep - 1U] = (uint32_t)epdp->in.buf;
    u->UEP[ep].T_LEN       = 0U;
    u->UEP[ep].TX_CTRL     = (uint8_t)(USBHS_EP_TOG_DATA0 | USBHS_EP_RES_NAK);
    u->UEP_T_ISO          &= (uint16_t)~epmask;
    u->UEP_TX_EN          |= epmask;
  }

  if (epcp->out_state != NULL) {
    epdp->out.buf = usb_buffer_alloc(usbp, outsize);
    u->UEP_RX_DMA[ep - 1U] = (uint32_t)epdp->out.buf;
    u->UEP[ep].RX_CTRL     = (uint8_t)(USBHS_EP_TOG_DATA0 | USBHS_EP_RES_NAK);
    u->UEP_R_ISO          &= (uint16_t)~epmask;
    u->UEP_RX_EN          |= epmask;
  }
}

/**
 * @brief   Disables all the active endpoints except the endpoint zero.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_disable_endpoints(hal_usb_driver_c *usbp) {
  wch_usbhs_t *u = usbp->usbhs;
  usbep_t ep;

  /* In a test mode the endpoint registers are not written any more.*/
  if (usb_lld_in_test_mode(usbp)) {
    return;
  }

  /* Reset the buffers allocator.*/
  usbp->noffset = 0U;

  /* Only endpoint zero stays enabled, the others stop answering and their
     pending events are discarded.*/
  u->UEP_TX_EN &= 1U;
  u->UEP_RX_EN &= 1U;
  u->UEP_T_ISO  = 0U;
  u->UEP_R_ISO  = 0U;
  for (ep = 1U; ep <= (usbep_t)USB_MAX_ENDPOINTS; ep++) {
    usbp->epd[ep].in.armed   = false;
    usbp->epd[ep].in.halted  = false;
    usbp->epd[ep].out.armed   = false;
    usbp->epd[ep].out.halted  = false;
    usbp->epd[ep].out.restart = false;
    u->UEP[ep].T_LEN   = 0U;
    u->UEP[ep].TX_CTRL = (uint8_t)USBHS_EP_RES_NAK;
    u->UEP[ep].RX_CTRL = (uint8_t)USBHS_EP_RES_NAK;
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
  wch_usbhs_t *u = usbp->usbhs;

  if ((u->UEP_RX_EN & (uint16_t)(1U << ep)) == 0U) {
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
  wch_usbhs_t *u = usbp->usbhs;

  if ((u->UEP_TX_EN & (uint16_t)(1U << ep)) == 0U) {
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
 * @note    A busy SIE can defer a non-empty endpoint zero packet to
 *          the USB interrupt.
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
  wch_usbhs_t *u = usbp->usbhs;

  if (usb_lld_in_test_mode(usbp)) {
    return;
  }

  usbp->epd[ep].out.halted = true;
  u->UEP[ep].RX_CTRL = (uint8_t)(USBHS_EP_KEEP_FLAGS |
                                 (u->UEP[ep].RX_CTRL & USBHS_EP_TOG_DATA1) |
                                 USBHS_EP_RES_STALL);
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
  wch_usbhs_t *u = usbp->usbhs;

  if (usb_lld_in_test_mode(usbp)) {
    return;
  }

  usbp->epd[ep].in.halted = true;
  u->UEP[ep].TX_CTRL = (uint8_t)(USBHS_EP_KEEP_FLAGS |
                                 (u->UEP[ep].TX_CTRL & USBHS_EP_TOG_DATA1) |
                                 USBHS_EP_RES_STALL);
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
  wch_usbhs_t *u = usbp->usbhs;
  wch_usbhs_ep_side_t *sidep = &usbp->epd[ep].out;
  uint8_t ctrl;

  if ((ep == 0U) || usb_lld_in_test_mode(usbp)) {
    return;
  }

  /* The endpoint stops accepting packets, then the completion flag tells
     if one was received in the meanwhile.*/
  sidep->halted = false;
  u->UEP[ep].RX_CTRL = (uint8_t)(USBHS_EP_KEEP_FLAGS |
                                 (u->UEP[ep].RX_CTRL & USBHS_EP_TOG_DATA1) |
                                 USBHS_EP_RES_NAK);
  ctrl = u->UEP[ep].RX_CTRL;

  /* The PID of the new sequence is written ahead of the response, as in
     usb_serve_in().*/
  u->UEP[ep].RX_CTRL = (uint8_t)(USBHS_EP_KEEP_FLAGS |
                                 USBHS_EP_TOG_DATA0 | USBHS_EP_RES_NAK);
  if ((ctrl & USBHS_EP_DONE) != 0U) {
    /* A packet of the old sequence is waiting to be served: the new
       sequence starts after it, whatever its service does.*/
    sidep->restart = true;
  }
  else {
    sidep->next_pid = 0U;
    if (sidep->armed) {
      u->UEP[ep].RX_CTRL = (uint8_t)(USBHS_EP_KEEP_FLAGS |
                                     USBHS_EP_TOG_DATA0 | USBHS_EP_RES_ACK);
    }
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
  wch_usbhs_t *u = usbp->usbhs;
  wch_usbhs_ep_side_t *sidep = &usbp->epd[ep].in;
  uint8_t ctrl;

  if ((ep == 0U) || usb_lld_in_test_mode(usbp)) {
    return;
  }

  /* The endpoint stops sending, then the completion flag tells if the
     waiting packet was sent in the meanwhile.*/
  sidep->halted = false;
  u->UEP[ep].TX_CTRL = (uint8_t)(USBHS_EP_KEEP_FLAGS |
                                 (u->UEP[ep].TX_CTRL & USBHS_EP_TOG_DATA1) |
                                 USBHS_EP_RES_NAK);
  ctrl = u->UEP[ep].TX_CTRL;

  /* The PID of the new sequence is written ahead of the response, as in
     usb_serve_in().*/
  u->UEP[ep].TX_CTRL = (uint8_t)(USBHS_EP_KEEP_FLAGS |
                                 USBHS_EP_TOG_DATA0 | USBHS_EP_RES_NAK);
  if (sidep->armed && ((ctrl & USBHS_EP_DONE) == 0U)) {
    /* The waiting packet is sent as DATA0.*/
    sidep->next_pid = 1U;
    u->UEP[ep].TX_CTRL = (uint8_t)(USBHS_EP_KEEP_FLAGS |
                                   USBHS_EP_TOG_DATA0 | USBHS_EP_RES_ACK);
  }
  else {
    sidep->next_pid = 0U;
  }
}

/**
 * @brief   Checks if the bus can be attached to or detached from.
 * @details Not while the controller is stopped or being started or stopped,
 *          and not in a test mode, which the link layer reset would
 *          disturb.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The check result.
 */
static bool usb_bus_is_switchable(hal_usb_driver_c *usbp) {

  return (bool)((usbp->state != HAL_DRV_STATE_UNINIT) &&
                (usbp->state != HAL_DRV_STATE_STOP) &&
                (usbp->state != HAL_DRV_STATE_STOPPING) &&
                (usbp->state != HAL_DRV_STATE_STARTING) &&
                !usb_lld_in_test_mode(usbp));
}

/**
 * @brief   Connects the USB device.
 * @note    The device attaches to the bus when the link layer leaves the
 *          reset state.
 * @note    Nothing is done while the driver is stopped and in a test mode.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_connect_bus(hal_usb_driver_c *usbp) {
  wch_usbhs_t *u = usbp->usbhs;
  syssts_t sts;

  sts = chSysGetStatusAndLockX();
  if (usb_bus_is_switchable(usbp)) {
    u->CTRL = (uint8_t)((u->CTRL & ~USBHS_CTRL_RST_LINK) | USBHS_CTRL_DEV_EN);
  }
  chSysRestoreStatusX(sts);
}

/**
 * @brief   Disconnects the USB device.
 * @details The link layer is held in reset. Clearing the device enable bit
 *          is not enough: the host still sees a device, one that does not
 *          answer, and the controller reports a suspended bus.
 * @note    The upper layer is not told, as with any other driver: its state
 *          does not change and a transfer in progress stays pending until
 *          the host resets the bus after the next attach, or the driver is
 *          stopped. Nothing is left to be exchanged on its behalf, and the
 *          speed of the link is unknown again. A SETUP packet already given
 *          to the upper layer is not withdrawn either, the bus reset after
 *          the next attach ends it.
 * @note    Nothing is done while the driver is stopped and in a test mode.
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
 * @note    Nothing is done unless the bus is suspended: a detached device
 *          is not, whatever the state of the upper layer, and the host can
 *          have resumed the bus in the meanwhile. The controller's own
 *          state is checked too: a resume or a reset not served yet.
 * @note    The controller drives the resume signalling and clears the bit
 *          by itself.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_wakeup_host(hal_usb_driver_c *usbp) {
  wch_usbhs_t *u = usbp->usbhs;
  syssts_t sts;

  sts = chSysGetStatusAndLockX();
  if (usbp->suspended && ((u->MIS_ST & USBHS_MIS_ST_SUSPEND) != 0U)) {
    u->WAKE_CTRL |= (uint8_t)USBHS_WAKE_CTRL_REMOTE_WKUP;
  }
  chSysRestoreStatusX(sts);
}

#if (CH32_USB_USBHS_HIGH_SPEED == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Enters a test mode.
 * @details The controller does not operate as a device any more and the
 *          driver stops with it: the interrupt sources are masked, so no
 *          bus event is notified and no transfer completes, the packets
 *          waiting on the endpoints are withdrawn and the functions that
 *          start a transfer or that enable, disable, stall or clear an
 *          endpoint leave the controller alone from here on. The test
 *          packet uses the transmit registers of endpoint 4, whatever the
 *          application does with that endpoint. Connecting and
 *          disconnecting do nothing either.
 * @note    The upper layer is not told: the driver state does not change
 *          and a transfer in progress, or started later, stays pending
 *          until the driver is stopped.
 * @note    The USB specification leaves a test mode by a power cycle only.
 *          Stopping the driver, which powers the controller down, also
 *          leaves it.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] selector  test mode selector, checked by
 *                      @p usb_lld_check_test_mode()
 *
 * @notapi
 */
void usb_lld_enter_test_mode(hal_usb_driver_c *usbp, uint8_t selector) {
  wch_usbhs_t *u = usbp->usbhs;

  u->INT_EN = 0U;
  usb_withdraw_packets(usbp);
  usbp->test_mode = true;

  switch (selector) {
  case USB_TEST_MODE_J:
    u->TEST_MODE = (uint8_t)(USBHS_TEST_MODE_EN | USBHS_TEST_MODE_J);
    break;
  case USB_TEST_MODE_K:
    u->TEST_MODE = (uint8_t)(USBHS_TEST_MODE_EN | USBHS_TEST_MODE_K);
    break;
  case USB_TEST_MODE_SE0_NAK:
    u->TEST_MODE = (uint8_t)(USBHS_TEST_MODE_EN | USBHS_TEST_MODE_SE0_NAK);
    break;
  case USB_TEST_MODE_PACKET:
    /* The controller sends what the IN direction of endpoint 4 points
       to, over and over. The control register is written as the code of
       the vendor does.*/
    memcpy(test_packet_buffer[USB_INDEX(usbp)], usb_test_packet,
           sizeof usb_test_packet);
    u->UEP_TX_DMA[3]   = (uint32_t)test_packet_buffer[USB_INDEX(usbp)];
    u->UEP[4].T_LEN    = (uint16_t)sizeof usb_test_packet;
    u->UEP[4].TX_CTRL  = (uint8_t)(USBHS_EP_TOG_DATA0 | USBHS_EP_RES_ACK);
    u->TEST_MODE = (uint8_t)(USBHS_TEST_MODE_EN | USBHS_TEST_MODE_PKT);
    break;
  default:
    break;
  }
}
#endif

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
  wch_usbhs_t *u = usbp->usbhs;
  uint8_t flags;
  usbep_t ep;
  bool suspended, retry;

  /* While the driver is stopping, and in a test mode, no event is served
     and no callback is invoked: an interrupt that was pending when the
     sources were disabled finds nothing to do. The interrupt sources are
     disabled so that the interrupt does not fire again until the stop
     disables the vector.*/
  if ((usbp->state == HAL_DRV_STATE_STOPPING) ||
      usb_lld_in_test_mode(usbp)) {
    u->INT_EN = 0U;
    return;
  }

  retry = usbp->ep0_in_pending;
  flags = u->INT_FG;
  /* Bus reset first: the completions pending at this point belong to
     transfers that died with the bus, the reset procedure discards them.
     The other flags of this snapshot are equally stale, anything still
     pending enters the interrupt again.
     The suspend flag is one of those and is not cleared here: the bus can
     have been suspended after the reset, with the interrupt held off for
     longer than the reset signalling, and the flag is all that tells. It
     is served with the state read from MIS_ST. Measured on the CH32V205 at
     both speeds, for the reset that follows an attach: the suspend bit
     reads clear from the read that first shows the reset flag, so the flag
     of the suspend that the reset ended finds the bus not suspended, as
     the reset procedure left the driver, and nothing is notified. A reset
     of a configured device and one that follows a resume have not been
     measured.*/
  if ((flags & USBHS_INT_BUS_RST) != 0U) {
    u->INT_FG = (uint8_t)USBHS_INT_BUS_RST;
    _usb_reset(usbp);
    return;
  }

  /* Endpoint events. The flag is the OR of the completion flags of all the
     endpoints and is cleared by clearing those. A completion left pending
     holds back its own endpoint direction only, which answers NAK after the
     packet: the controller goes on exchanging packets on the other
     endpoints and accepts a SETUP packet meanwhile. Every endpoint is
     examined, a completion that this pass does not see keeps the flag set
     and enters the interrupt again.*/
  if ((flags & USBHS_INT_TRANSFER) != 0U) {
    usb_serve_ep0(usbp);
    if (usb_lld_in_test_mode(usbp)) {
      /* Entered by the end of a status stage, the other events of this
         snapshot are not served.*/
      return;
    }
    for (ep = 1U; ep <= (usbep_t)USB_MAX_ENDPOINTS; ep++) {
      uint8_t ctrl;

      ctrl = u->UEP[ep].RX_CTRL;
      if ((ctrl & USBHS_EP_DONE) != 0U) {
        usb_serve_out(usbp, ep, ctrl);
      }
      ctrl = u->UEP[ep].TX_CTRL;
      if ((ctrl & USBHS_EP_DONE) != 0U) {
        usb_count_in_nak(usbp, ep, ctrl);
        usb_serve_in(usbp, ep);
      }
    }
  }

  /* End of the reset signalling, the negotiated speed is now valid.*/
  if ((flags & USBHS_INT_LINK_RDY) != 0U) {
    u->INT_FG = (uint8_t)USBHS_INT_LINK_RDY;
    usb_latch_speed(usbp);
  }

  /* Suspend and resume share one flag and the flag does not say which: the
     state is read from MIS_ST and only its changes are notified. Measured
     on the CH32V205: entering suspend raises the flag once with MIS_ST
     already updated. Leaving it raises the flag while MIS_ST still reads
     suspended, the bit clears within 10 microseconds, and on a resume the
     flag is then raised a second time. For the bus reset that follows an
     attach the bit reads clear from the read that first shows the reset
     flag, measured at both speeds; a reset of a configured device and one
     that follows a resume have not been measured. The reset procedure
     clears the state of the driver.*/
  if ((flags & USBHS_INT_SUSPEND) != 0U) {
    u->INT_FG = (uint8_t)USBHS_INT_SUSPEND;
    suspended = (bool)((u->MIS_ST & USBHS_MIS_ST_SUSPEND) != 0U);
    if (suspended != usbp->suspended) {
      usbp->suspended = suspended;
      if (suspended) {
        /* The upper layer cancels the transfers, nothing must be left
           waiting in the controller on their behalf.*/
        usb_withdraw_packets(usbp);
        _usb_suspend(usbp);
      }
      else {
        _usb_wakeup(usbp);
      }
    }
  }

  /* SOF handling. The flag is raised by every SOF also when its interrupt
     is not enabled. An interrupt enabled only to retry a deferred endpoint
     zero packet is not notified.*/
  if ((flags & USBHS_INT_SOF_ACT) != 0U) {
    u->INT_FG = (uint8_t)USBHS_INT_SOF_ACT;
    if (((u->INT_EN & USBHS_INT_SOF_ACT) != 0U) && !usbp->ep0_in_sof) {
      _usb_isr_invoke_sof_cb(usbp);
    }
  }

  /* The other sources are not used, their flags are just cleared.*/
  flags &= (uint8_t)(USBHS_INT_BUS_SLEEP | USBHS_INT_LPM_ACT |
                     USBHS_INT_FIFO_OV);
  if (flags != 0U) {
    u->INT_FG = flags;
  }

  /* Give hardware events priority over a deferred copy. The packet is
     retried only in a pass that started with a deferred packet, and is
     deferred again if the SIE is still busy.*/
  if (retry && usbp->ep0_in_pending) {
    if (((usbp->transmitting & 1U) != 0U) && (usbp->epc[0] != NULL) &&
        ((u->INT_FG & USBHS_INT_BUS_RST) == 0U)) {
      usbp->ep0_in_pending = false;
      usb_prepare_in(usbp, 0U);
    }
    else {
      usb_ep0_end_deferral(usbp);
    }
  }
}

#endif /* HAL_USE_USB == TRUE */

/** @} */
