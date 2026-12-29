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
 * @file    USBv1/hal_usb_lld.c
 * @brief   RP USB subsystem low level driver source.
 * @note    This driver is based on the RP2040 USB LLD originally created by
 *          @hanya and @xyzz wth significant improvements by @KarlK90. It has
 *          been updated for the RP2350 and to fix a few defects and errata.
 *
 * @addtogroup USB
 * @{
 */

#include <string.h>

#include "hal.h"

#if (HAL_USE_USB == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   Get endpoint control register.
 */
#define EP_CTRL(ep)       (USB_DPSRAM->EPCTRL[ep - 1])
/**
 * @brief   Get buffer control register for endpoint.
 */
#define BUF_CTRL(ep)      (USB_DPSRAM->BUFCTRL[ep])

/**
 * @brief   No operation instruction of the buffer control publish delay.
 * @note    The 32-bit encoding is used on ARMv8-M Mainline (RP2350
 *          Cortex-M33), see @p usb_buffer_control_publish().
 */
#if defined(__ARM_ARCH_8M_MAIN__) || defined(__DOXYGEN__)
#define USB_PUBLISH_NOP   "nop.w\n\t"
#else
#define USB_PUBLISH_NOP   "nop\n\t"
#endif

/**
 * @brief   Tells if the endpoint abort can be used.
 * @details RP2040-E2 makes it unusable on RP2040B0 and RP2040B1, it is fixed
 *          in RP2040B2.
 */
#if defined(RP2350) || defined(__DOXYGEN__)
#define USB_ABORT_IS_USABLE()   true
#else
#define USB_ABORT_IS_USABLE()                                               \
  ((SYSINFO->CHIPID & SYSINFO_CHIPID_REVISION_Msk) >=                       \
   SYSINFO_CHIPID_REVISION_B2)
#endif

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   USB1 driver identifier.
 */
#if (RP_USB_USE_USB1 == TRUE) || defined(__DOXYGEN__)
hal_usb_driver_c USBD1;

/**
 * @brief   Driver default configuration.
 */
static const hal_usb_config_t default_usb_config = {
};
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   EP0 state.
 * @note    The IN and OUT states are separate objects, as in the classic HAL
 *          driver. The phases of a control transfer are sequential, but a
 *          completion reported by the controller is not guaranteed to belong
 *          to the phase in progress. A completion served for the direction
 *          that is not in progress must not find, and modify, the state of
 *          the other direction. The per-direction data PIDs and DPRAM buffer
 *          assignments live in the driver endpoint hardware contexts.
 */
static struct {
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
 * @note    The setup buffer is not used, setup packets are captured by the
 *          hardware in the dedicated DPRAM area.
 */
static const USBEndpointConfig ep0config = {
  .ep_mode          = USB_EP_MODE_TYPE_CTRL,
  .setup_cb         = _usb_ep0setup,
  .in_cb            = _usb_ep0in,
  .out_cb           = _usb_ep0out,
  .in_maxsize       = 0x40U,
  .out_maxsize      = 0x40U,
  .in_state         = &ep0_state.in,
  .out_state        = &ep0_state.out,
  .ep_buffers       = 1U,
  .setup_buf        = NULL
};

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

#if defined(__ARM_ARCH_8M_MAIN__) || defined(__riscv)
/**
 * @brief   Copy memory using byte accesses.
 * @note    On RP2350 USB DPRAM requires strict alignment.
 */
static inline void usb_dpram_memcpy(void *dst, const void *src, size_t n) {
  volatile uint8_t *d = (volatile uint8_t *)dst;
  const volatile uint8_t *s = (const volatile uint8_t *)src;

  while (n-- > 0) {
    *d++ = *s++;
  }
}
#else
/**
 * @brief   Copy memory using memcpy
 * @note    On RP2040 USB DPRAM is normal memory.
 */
#define usb_dpram_memcpy(dst, src, n) memcpy(dst, src, n)
#endif

/**
 * @brief   Publishes a buffer control word, arming AVAILABLE separately.
 * @details The USB controller can sample a buffer control register while a
 *          processor write to it is still in flight and then act on a
 *          partially updated word. Both the RP2040 and the RP2350
 *          datasheets therefore require the AVAILABLE bits to be written
 *          in a separate, later write than the rest of the word. The word
 *          is published with the AVAILABLE bits masked off, that write is
 *          completed by a barrier, a short fixed delay is executed and
 *          only then the complete word is written. Words carrying no
 *          AVAILABLE bit hand nothing over to the controller and are
 *          published in a single write.
 * @note    Masking both AVAILABLE bits covers all the arming shapes used
 *          by this driver: buffer 0 alone, buffer 1 alone (the word
 *          shifted left by 16) and both buffers armed by one word.
 * @note    The delay is a fixed sequence of twelve no operation
 *          instructions, the budget used by the vendor reference
 *          implementation, lasting at least twelve processor cycles on
 *          every core. The RP2040 Cortex-M0+ and the RP2350 Hazard3 cores
 *          execute each NOP in one cycle. The RP2350 Cortex-M33 folds a
 *          NOP with a preceding 16-bit instruction, twelve 16-bit NOPs
 *          would execute in pairs in about six cycles, so the 32-bit
 *          encoding is used there: a 32-bit NOP following the barrier or
 *          another 32-bit NOP is not folded and takes one cycle. Twelve
 *          processor cycles cover one 48 MHz USB clock period for any
 *          system clock up to 576 MHz (48 MHz * 12), well above the RP2350
 *          overclocking bound of 300 MHz and any RP2040 system clock, six
 *          cycles would only cover it up to 288 MHz. A fixed instruction
 *          sequence is used rather than a cycle counter because ARMv6-M
 *          (RP2040) has none.
 *
 * @param[out] bcp      pointer to the buffer control register
 * @param[in] buf_ctrl  buffer control word to be published
 */
static void usb_buffer_control_publish(volatile uint32_t *bcp,
                                       uint32_t buf_ctrl) {
  uint32_t avail;

  avail = buf_ctrl & (USB_BUFFER_BUFFER0_AVAILABLE |
                      USB_BUFFER_BUFFER1_AVAILABLE);

  if (avail != 0U) {
    /* Everything but the hand over to the controller. */
    *bcp = buf_ctrl & ~avail;
    __DSB();

    /* Separation of the two writes, see the note above. */
    __asm__ volatile (USB_PUBLISH_NOP USB_PUBLISH_NOP USB_PUBLISH_NOP
                      USB_PUBLISH_NOP USB_PUBLISH_NOP USB_PUBLISH_NOP
                      USB_PUBLISH_NOP USB_PUBLISH_NOP USB_PUBLISH_NOP
                      USB_PUBLISH_NOP USB_PUBLISH_NOP USB_PUBLISH_NOP
                      : : : "memory");
  }

  *bcp = buf_ctrl;
  __DSB();
}

/**
 * @brief   Buffer mode for isochronous in buffer control register.
 */
static uint16_t usb_isochronous_buffer_mode(uint16_t size) {
  switch (size) {
    case 128:
      return 0;
    case 256:
      return 1;
    case 512:
      return 2;
    case 1024:
      return 3;
    default:
      return 0;
  }
}

/**
 * @brief   Calculate isochronous buffer size in valid step.
 * @details Valid buffer size is one of 128, 256, 512 or 1024.
 */
static uint16_t usb_isochronous_buffer_size(uint16_t max_size) {
  uint16_t size;

  /* Double buffer offset must be one of 128, 256, 512 or 1024. */
  size = ((max_size - 1) / 128 + 1) * 128;
  if (size > 512) {
    /* 640, 768, 896, 1024 and above, 1024 is the only legal offset from
       here on. */
    size = 1024;
  } else if (size > 256) {
    /* 384 rounds up to the next legal offset, 512 is already legal. */
    size = 512;
  }
  return size;
}

/**
 * @brief   Calculate next offset for buffer data, 64 bytes aligned.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] size      buffer size to allocate
 * @param[in] is_double true if double-buffered (allocates size * 2)
 * @return              offset into DATA region for the buffer
 */
static uint16_t usb_buffer_next_offset(hal_usb_driver_c *usbp, uint16_t size,
                                       bool is_double) {
  uint16_t offset;
  uint16_t alloc;

  offset = usbp->noffset;
  alloc = is_double ? (uint16_t)(size * 2U) : size;

  chDbgAssert((uint32_t)offset + alloc <= USB_DPRAM_DATA_SIZE,
              "USB DPRAM buffer overflow");

  usbp->noffset += alloc;

  return offset;
}

/**
 * @brief   Revokes the buffers of endpoint 0.
 * @details The controller does not take back a buffer of endpoint zero
 *          that has been made available to it, either on a SETUP packet
 *          or on a bus reset: a reply that the host has not collected, or
 *          a reception still waiting for its packet, would be used in the
 *          data or status stage of the next control transfer. Such
 *          buffers are revoked here, the callers discard the completions
 *          of endpoint zero.
 * @note    The buffer controls can be modified safely only after the
 *          controller has acknowledged the abort of the endpoint, as in
 *          @p usb_lld_disable_endpoints(). This function does
 *          not use the abort on any RP2040, RP2040-E2 makes it unusable on
 *          RP2040B0 and RP2040B1: there the buffer controls are cleared
 *          without the acknowledge.
 * @note    No completion is expected on endpoint zero from here until the
 *          upper layer starts the next transfer: the callers clear the
 *          armed flags of endpoint zero, @p reset_ep0() directly and
 *          @p usb_lld_reset() through @p usb_lld_init_endpoint(). One
 *          that the controller raises anyway, for a transaction that
 *          outlived the revocation, is discarded by
 *          @p usb_serve_endpoint() if no transfer has been started again
 *          in its direction by then.
 */
static void usb_revoke_ep0_buffers(void) {
  const uint32_t available = USB_BUFFER_BUFFER0_AVAILABLE |
                             USB_BUFFER_BUFFER1_AVAILABLE;

  if (((BUF_CTRL(0).IN | BUF_CTRL(0).OUT) & available) != 0U) {
#if defined(RP2350)
    uint32_t start = TIMER0->TIMERAWL;

    /* Bounded wait, the acknowledge comes when the endpoint is idle.
       With the abort requested the controller answers NAK to every new
       access to the endpoint, so only a transaction already in progress
       can delay the acknowledge, and for much less than the bound. If it
       does not come the buffers are taken back anyway, as in
       usb_lld_disable_endpoints(): left available, they would be sent
       in the new transfer, which is what this function prevents.*/
    USB->SET.ABORT = USB_EP_ABORT_EP0_IN | USB_EP_ABORT_EP0_OUT;
    while ((USB->ABORTDONE & (USB_EP_ABORT_EP0_IN | USB_EP_ABORT_EP0_OUT)) !=
           (USB_EP_ABORT_EP0_IN | USB_EP_ABORT_EP0_OUT)) {
      if ((uint32_t)(TIMER0->TIMERAWL - start) > 1000U) {
        break;
      }
    }
#endif
    BUF_CTRL(0).IN  = 0U;
    BUF_CTRL(0).OUT = 0U;
#if defined(RP2350)
    /* The abort requests are released before the done flags are
       acknowledged, as in usb_lld_disable_endpoints().*/
    USB->CLR.ABORT = USB_EP_ABORT_EP0_IN | USB_EP_ABORT_EP0_OUT;
    USB->CLR.ABORTDONE = USB_EP_ABORT_EP0_IN | USB_EP_ABORT_EP0_OUT;
#endif
  }
}

/**
 * @brief   Reset endpoint 0 on a SETUP packet.
 * @details A SETUP packet starts a new control transfer and ends the one
 *          in progress, if any. The controller clears the stall of
 *          endpoint zero by itself, the buffers of the superseded
 *          transfer are revoked here.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void reset_ep0(hal_usb_driver_c *usbp) {

  usb_revoke_ep0_buffers();

  /* A completion of endpoint zero raised after usb_lld_serve_interrupt()
     sampled INTS, and BUFF_STATUS when INTS showed it, by a token
     answered from a buffer of the superseded transfer, is discarded
     here. One already pending then has been served before this SETUP
     packet, BUFF_STATUS is handled before SETUP_REQ.*/
  USB->CLR.BUFSTATUS = USB_BUFF_STATUS_EP0_IN | USB_BUFF_STATUS_EP0_OUT;

  usbp->epd[0].out.next_pid = 1U;
  usbp->epd[0].in.next_pid = 1U;
  usbp->epd[0].out.armed = false;
  usbp->epd[0].in.armed = false;
}

/**
 * @brief   Withdraws the buffers of the transfers in progress.
 * @details The upper layer considers all the transfers terminated on a bus
 *          suspend and can reuse their memory, the controller would go on
 *          with them after the resume. The buffers are taken back and the
 *          transfers are not armed any more, the data toggles are left
 *          matching the last packets exchanged with the host: a buffer
 *          that has not been used gives back its PID.
 * @note    The endpoints keep their configuration and their halt
 *          condition, they answer NAK until a transfer is started again.
 * @note    The abort is not used here on RP2040, see
 *          @p usb_revoke_ep0_buffers(). The bus is idle when a suspend is
 *          detected, no transaction is in progress.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 */
static void usb_withdraw_buffers(hal_usb_driver_c *usbp) {
  const USBEndpointConfig *epcp;
  uint32_t mask, word;
  usbep_t ep;
#if defined(RP2350)
  uint32_t start;
#endif

  chSysLockFromISR();

  /* Transfers in progress, same bits layout as the ABORT, ABORTDONE and
     BUFSTATUS registers.*/
  mask = 0U;
  for (ep = 0U; ep <= (usbep_t)USB_MAX_ENDPOINTS; ep++) {
    epcp = usbp->epc[ep];
    if (epcp == NULL) {
      continue;
    }
    if ((epcp->in_state != NULL) && usbp->epd[ep].in.armed) {
      mask |= 1U << (ep * 2U);
    }
    if ((epcp->out_state != NULL) && usbp->epd[ep].out.armed) {
      mask |= 2U << (ep * 2U);
    }
  }

  if (mask != 0U) {
#if defined(RP2350)
    /* Bounded wait for the acknowledge, see usb_revoke_ep0_buffers().*/
    start = TIMER0->TIMERAWL;
    USB->SET.ABORT = mask;
    while ((USB->ABORTDONE & mask) != mask) {
      if ((uint32_t)(TIMER0->TIMERAWL - start) > 1000U) {
        break;
      }
    }
#endif

    for (ep = 0U; ep <= (usbep_t)USB_MAX_ENDPOINTS; ep++) {
      epcp = usbp->epc[ep];
      if ((mask & (1U << (ep * 2U))) != 0U) {
        word = BUF_CTRL(ep).IN;
        BUF_CTRL(ep).IN = word & USB_BUFFER_STALL;
        if ((word & USB_BUFFER_BUFFER0_AVAILABLE) != 0U) {
          usbp->epd[ep].in.next_pid ^= 1U;
        }
        if ((word & USB_BUFFER_BUFFER1_AVAILABLE) != 0U) {
          usbp->epd[ep].in.next_pid ^= 1U;
        }
        usbp->epd[ep].in.armed = false;
      }
      if ((mask & (2U << (ep * 2U))) != 0U) {
        word = BUF_CTRL(ep).OUT;
        BUF_CTRL(ep).OUT = word & USB_BUFFER_STALL;
        if ((word & USB_BUFFER_BUFFER0_AVAILABLE) != 0U) {
          usbp->epd[ep].out.next_pid ^= 1U;
        }
        usbp->epd[ep].out.armed = false;
      }
    }

#if defined(RP2350)
    /* Same order as in usb_lld_disable_endpoints().*/
    USB->CLR.ABORT = mask;
    USB->CLR.ABORTDONE = mask;
#endif

    /* A completion not served yet belongs to a terminated transfer.*/
    USB->CLR.BUFSTATUS = mask;
  }

  chSysUnlockFromISR();
}

#if (RP_USB_E15_WORKAROUND == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   TIMER0 timestamp of the most recent frame start.
 */
static volatile uint32_t usb_e15_last_sof_time;

/**
 * @brief   Defers a bulk IN publication falling into the frame end.
 * @details RP2040-E15: making a bulk IN buffer available during roughly
 *          the last 200 us of a frame can corrupt the transfer on
 *          affected host topologies. Publication is delayed by busy-wait
 *          until the next frame starts; if frame timing stops (suspend
 *          or detach) the wait is abandoned after one frame time.
 */
static void usb_e15_defer_if_frame_end(const USBEndpointConfig *epcp) {

  if ((epcp->ep_mode & USB_EP_MODE_TYPE) != USB_EP_MODE_TYPE_BULK) {
    return;
  }
  /* The position inside the nominal 1 ms frame cadence is derived by
     modulo from the last recorded SOF: this path often runs inside the
     USB interrupt handler where the SOF handler cannot refresh the
     timestamp, and a timestamp stale by whole frames still yields the
     correct position. The wait is bounded to the ~200 us frame tail by
     construction, also when SOFs have stopped entirely.*/
  while (((TIMER0->TIMERAWL - usb_e15_last_sof_time) % 1000U) >= 800U) {
  }
}
#endif /* RP_USB_E15_WORKAROUND == TRUE */

/**
 * @brief   Prepare buffer for receiving data.
 */
static uint32_t usb_prepare_out_ep_buffer(hal_usb_driver_c *usbp, usbep_t ep,
                                          uint8_t buffer_index) {
    uint32_t buf_ctrl = 0;
    const USBEndpointConfig *epcp = usbp->epc[ep];
    USBOutEndpointState *oesp = usbp->epc[ep]->out_state;
    rp_usb_ep_side_t *oepd = &usbp->epd[ep].out;
    uint16_t buf_len;

    /* PID */
    buf_ctrl |= oepd->next_pid ? USB_BUFFER_BUFFER0_DATA_PID : 0;
    oepd->next_pid ^= 1U;

    /* The uint16_t width is safe here, the clamp to out_maxsize (a
       hardware packet size, at most 1023) is what bounds the value. */
    buf_len = oesp->rxsize < epcp->out_maxsize ? oesp->rxsize : epcp->out_maxsize;
    buf_ctrl |= USB_BUFFER_BUFFER0_AVAILABLE | buf_len;
    buf_ctrl &= ~USB_BUFFER_BUFFER0_FULL;

    /* The rxsize field holds the remaining transfer size, this buffer is
       the last one of the transfer when it covers all of the remaining
       data. */
    if (buf_len >= oesp->rxsize) {
        /* Last buffer */
        buf_ctrl |= USB_BUFFER_BUFFER0_LAST;
    }

    if (buffer_index) {
      buf_ctrl = buf_ctrl << 16;
    }

    return buf_ctrl;
}

/**
 * @brief   Selects the buffering mode of the endpoint zero.
 * @details The mode bits of the endpoint zero are in SIE_CTRL together with the
 *          pull-up control, which is changed without a lock and possibly by
 *          the other core. Only the mode bits are touched, through the atomic
 *          aliases, so a concurrent @p usbDisconnectBus() is never undone.
 * @note    To be called before the buffer is handed over, with no other buffer
 *          of the endpoint zero armed: both directions share these bits. The
 *          new interrupt mode is enabled before the old one is disabled, one
 *          of the two is always enabled.
 */
static void usb_ep0_set_double_buffered(bool enable) {

  if (enable) {
    USB->SET.SIECTRL = USB_EP_BUFFER_DOUBLE | USB_EP_BUFFER_IRQ_DOUBLE_EN;
    USB->CLR.SIECTRL = USB_EP_BUFFER_IRQ_EN;
  }
  else {
    USB->SET.SIECTRL = USB_EP_BUFFER_IRQ_EN;
    USB->CLR.SIECTRL = USB_EP_BUFFER_DOUBLE | USB_EP_BUFFER_IRQ_DOUBLE_EN;
  }
}

/**
 * @brief   Prepare for receiving data from host.
 */
static void usb_prepare_out_ep(hal_usb_driver_c *usbp, usbep_t ep) {
  uint32_t buf_ctrl;

  /* Fill first buffer */
  buf_ctrl = usb_prepare_out_ep_buffer(usbp, ep, 0);

  /* The buffers are always handed over starting from buffer 0, see
     usb_prepare_in_ep().*/
  buf_ctrl |= USB_BUFFER_RESET_BUFFER;

  /* To avoid short packet, we use single buffered here. */
  /* Single buffered */
  if (ep == 0) {
    usb_ep0_set_double_buffered(false);
  } else {
    uint32_t ep_ctrl = EP_CTRL(ep).OUT;

    ep_ctrl &= ~(USB_EP_BUFFER_DOUBLE | USB_EP_BUFFER_IRQ_DOUBLE_EN);
    ep_ctrl |= USB_EP_BUFFER_IRQ_EN;
    EP_CTRL(ep).OUT = ep_ctrl;
  }

  usb_buffer_control_publish(&BUF_CTRL(ep).OUT, buf_ctrl);
}

/**
 * @brief   Prepare buffer for sending data.
 */
static uint32_t usb_prepare_in_ep_buffer(hal_usb_driver_c *usbp, usbep_t ep,
                                         uint8_t buffer_index) {
    uint8_t *buff;
    uint16_t buf_len;
    uint32_t buf_ctrl = 0;
    const USBEndpointConfig *epcp = usbp->epc[ep];
    USBInEndpointState *iesp = usbp->epc[ep]->in_state;
    rp_usb_ep_side_t *iepd = &usbp->epd[ep].in;

    /* The txsize - txlast difference is the size of data to be sent but
       not yet in the buffer. uint16_t is safe for buf_len, the clamp to
       in_maxsize (a hardware packet size, at most 1023) is what bounds
       the value. */
    buf_len = epcp->in_maxsize < iesp->txsize - iesp->txlast ?
              epcp->in_maxsize : iesp->txsize - iesp->txlast;

    iesp->txlast += buf_len;

    /* Host only? */
    if (iesp->txsize <= iesp->txlast) {
      /* Last buffer */
      buf_ctrl |= USB_BUFFER_BUFFER0_LAST;
    }

    /* PID */
    buf_ctrl |= iepd->next_pid ? USB_BUFFER_BUFFER0_DATA_PID : 0;
    iepd->next_pid ^= 1U;

    /* Copy data into hardware buffer */
    buff = (uint8_t*)iepd->hw_buf + (buffer_index == 0 ? 0 : iepd->buf_size);
    usb_dpram_memcpy((void *)buff, (void *)iesp->txbuf, buf_len);
    iesp->txbuf += buf_len;

    buf_ctrl |= USB_BUFFER_BUFFER0_FULL |
                USB_BUFFER_BUFFER0_AVAILABLE |
                buf_len;

    if (buffer_index) {
      buf_ctrl = buf_ctrl << 16;
    }

    return buf_ctrl;
}

/**
 * @brief   Prepare endpoint for sending data.
 */
static void usb_prepare_in_ep(hal_usb_driver_c *usbp, usbep_t ep) {
  uint32_t buf_ctrl;
  USBInEndpointState *iesp = usbp->epc[ep]->in_state;
  rp_usb_ep_side_t *iepd = &usbp->epd[ep].in;

  /* Fill first buffer */
  buf_ctrl = usb_prepare_in_ep_buffer(usbp, ep, 0);

  /* The buffers are always handed over starting from buffer 0, and in
     double buffered mode the controller picks the buffer through a select
     that it flips after each buffer and that cannot be read. The select is
     at buffer 0 after a pair has been used up, not after a transfer that
     was abandoned with one buffer of its pair used: the next pair would
     then be sent starting from buffer 1. The select is reset on every
     hand over, the controller clears the bit by itself.*/
  buf_ctrl |= USB_BUFFER_RESET_BUFFER;

  /* Second buffer if required */
  /* The txsize - txlast difference is the size not yet in the buffer */
  if (iesp->txsize - iesp->txlast > 0) {
    buf_ctrl |= usb_prepare_in_ep_buffer(usbp, ep, 1);
  }

  /* An isochronous buffer 1 lies at the offset encoded in bits 27:28, in
     the buffer 1 half of the word, which must match the buf_size used to
     place the copy. The controller writes that half back with everything
     but length, PID and LAST cleared, so the offset is encoded again on
     every arm rather than preserved.*/
  if ((usbp->epc[ep]->ep_mode & USB_EP_MODE_TYPE) == USB_EP_MODE_TYPE_ISOC) {
    buf_ctrl |= (uint32_t)usb_isochronous_buffer_mode(iepd->buf_size) <<
                USB_BUFFER_DOUBLE_BUFFER_OFFSET_Pos;
  }

  if (ep == 0) {
    usb_ep0_set_double_buffered((buf_ctrl & USB_BUFFER_BUFFER1_AVAILABLE) != 0U);
  } else {
    uint32_t ep_ctrl = EP_CTRL(ep).IN;

    if (buf_ctrl & USB_BUFFER_BUFFER1_AVAILABLE) {
      /* Double buffered */
      ep_ctrl &= ~USB_EP_BUFFER_IRQ_EN;
      ep_ctrl |= USB_EP_BUFFER_DOUBLE | USB_EP_BUFFER_IRQ_DOUBLE_EN;
    } else {
      /* Single buffered */
      ep_ctrl &= ~(USB_EP_BUFFER_DOUBLE | USB_EP_BUFFER_IRQ_DOUBLE_EN);
      ep_ctrl |= USB_EP_BUFFER_IRQ_EN;
    }
    EP_CTRL(ep).IN = ep_ctrl;
  }

#if RP_USB_E15_WORKAROUND == TRUE
  usb_e15_defer_if_frame_end(usbp->epc[ep]);
#endif

  usb_buffer_control_publish(&BUF_CTRL(ep).IN, buf_ctrl);
}

/**
 * @brief   Takes back the buffers of an endpoint direction.
 * @details The buffers that the controller has not used are taken back. If
 *          there is none then no transfer is in progress or its completion
 *          is pending: the stall is removed and the received length, needed
 *          to serve the completion, is left in the buffer control. The same
 *          is done when the buffers are left to the controller.
 * @note    A transaction can be in progress, a host can clear the halt of an
 *          endpoint that is in use. The endpoint is aborted and the
 *          acknowledge is waited for, for a bounded time: if it does not come
 *          the buffers are not taken back.
 * @note    The abort is unusable on RP2040B0 and RP2040B1, see RP2040-E2.
 *          There the controller samples AVAILABLE at the token and writes its
 *          half of the word at the end of the transaction, inverting FULL:
 *          with AVAILABLE removed no other transaction can start, and after
 *          the time of the longest one FULL tells if the buffer has been
 *          used. The wait is done with the system locked, about 100 us unless
 *          a transaction completes before.
 * @note    On RP2040B0 and RP2040B1 a transaction can also end between the
 *          load and the store of the byte with AVAILABLE, the store puts FULL
 *          back then. It is seen in BUFF_STATUS, except for the first buffer
 *          of a pair, which does not set it: that packet is sent twice. The
 *          load and the store are kept next to each other for this reason.
 * @note    The caller holds the system lock. On RP2040 the RP2040-E15
 *          workaround can add up to 200 us to it when a bulk IN buffer is
 *          handed over again.
 * @note    The buffers of an isochronous endpoint are left to the
 *          controller, there is no data toggle to restart.
 *
 * @param[in] epcp      pointer to the endpoint configuration
 * @param[in,out] bcp   pointer to the buffer control register
 * @param[in] mask      bit of the endpoint direction in the ABORT, ABORTDONE
 *                      and BUFSTATUS registers
 * @return              The buffer control word, AVAILABLE is set for the
 *                      buffers that have been taken back.
 * @retval 0            if no buffer has been taken back.
 */
static uint32_t usb_take_back_buffers(const USBEndpointConfig *epcp,
                                      volatile uint32_t *bcp, uint32_t mask) {
  const uint32_t available = USB_BUFFER_BUFFER0_AVAILABLE |
                             USB_BUFFER_BUFFER1_AVAILABLE;
  const bool can_abort = USB_ABORT_IS_USABLE();
  uint32_t word, start;

  word = *bcp;
  if ((epcp->ep_mode & USB_EP_MODE_TYPE) == USB_EP_MODE_TYPE_ISOC) {
    word &= ~available;
  }

  if (((word & available) != 0U) && can_abort) {
    /* Bounded wait for the acknowledge, see usb_revoke_ep0_buffers(). One
       left from an abort before must not be taken for it.*/
    USB->CLR.ABORTDONE = mask;
    start = TIMER0->TIMERAWL;
    USB->SET.ABORT = mask;
    while ((USB->ABORTDONE & mask) == 0U) {
      if ((uint32_t)(TIMER0->TIMERAWL - start) > 1000U) {
        break;
      }
    }

    /* Without the acknowledge the buffers still belong to the controller,
       they are left there with the old PID.*/
    word = (USB->ABORTDONE & mask) != 0U ? *bcp : 0U;
  }
#if !defined(RP2350)
  else if ((word & available) != 0U) {
    volatile uint8_t *bp = (volatile uint8_t *)bcp;
    uint32_t used, elapsed, b1, b3;

    /* Only the bytes with AVAILABLE and FULL are written, the low byte of
       the length belongs to the controller. Buffer 1 goes first: it cannot
       be started any more when buffer 0 is found available, so that a single
       transaction can be in progress during the wait.*/
    b3 = bp[3];
    bp[3] = (uint8_t)(b3 & ~(USB_BUFFER_BUFFER1_AVAILABLE >> 24));
    b1 = bp[1];
    bp[1] = (uint8_t)(b1 & ~(USB_BUFFER_BUFFER0_AVAILABLE >> 8));
    __DSB();

    /* A transaction of 64 bytes takes about 60 us from the token to the
       handshake, the time is taken once no other one can start.*/
    start = TIMER0->TIMERAWL;
    word = (word & 0x00FF00FFU) | (b1 << 8) | (b3 << 24);
    do {
      /* The time is read before the word, which is looked at once more after
         the end of the wait.*/
      elapsed = TIMER0->TIMERAWL - start;
      used = (word ^ *bcp) & (USB_BUFFER_BUFFER0_FULL |
                              USB_BUFFER_BUFFER1_FULL);
    } while ((used == 0U) && ((word & available) != 0U) && (elapsed <= 100U));
    if ((used & USB_BUFFER_BUFFER0_FULL) != 0U) {
      word &= ~USB_BUFFER_BUFFER0_AVAILABLE;
    }
    if ((used & USB_BUFFER_BUFFER1_FULL) != 0U) {
      word &= ~USB_BUFFER_BUFFER1_AVAILABLE;
    }

    /* The flag was cleared before the buffers were handed over: if it is
       set they have all been used.*/
    if ((USB->BUFSTATUS & mask) != 0U) {
      word &= ~available;
    }
  }
#endif

  if ((word & available) != 0U) {
    *bcp = 0U;
  } else {
    if ((*bcp & USB_BUFFER_STALL) != 0U) {
      *bcp &= ~USB_BUFFER_STALL;
    }
    word = 0U;
  }
  __DSB();

  if (can_abort) {
    /* Same order as in usb_lld_disable_endpoints().*/
    USB->CLR.ABORT = mask;
    USB->CLR.ABORTDONE = mask;
  }

  return word;
}

/**
 * @brief   Work on an endpoint after transfer.
 */
static void usb_serve_endpoint(hal_usb_driver_c *usbp, usbep_t ep, bool is_in) {
  const USBEndpointConfig *epcp = usbp->epc[ep];
  USBOutEndpointState *oesp;
  USBInEndpointState *iesp;
  size_t n;

  /* A completion can be pending for an endpoint, or for an endpoint
     direction, that has no configuration any more: the endpoints have been
     disabled by a callback served earlier in this same interrupt, or the
     controller has completed a transaction after its buffer was taken
     back, which usb_lld_disable_endpoints() cannot exclude on RP2040.
     There is nothing to serve it with, it is discarded.*/
  if ((epcp == NULL) ||
      (is_in ? (epcp->in_state == NULL) : (epcp->out_state == NULL))) {
    return;
  }

  /* A completion is served only for a transfer that the upper layer has
     started and that has not been completed or revoked since. Any other
     one is discarded: the upper layer does not expect it, on endpoint
     zero it would be served against the state of another transfer. One
     can be raised by a transaction that the controller completed after
     its buffer was taken back without the acknowledge, on RP2040 or on
     RP2350 past the bound of the wait, see usb_revoke_ep0_buffers(). It
     is discarded only while no transfer has been started again in its
     direction: a late completion in a direction that the upper layer has
     already restarted cannot be told apart from the completion of the
     new transfer and is served as one.*/
  if (is_in) {
    /* IN endpoint */
    iesp = usbp->epc[ep]->in_state;
    if (!usbp->epd[ep].in.armed) {
      return;
    }

    /* The txlast field is the size sent plus the size of the last buffer */
    iesp->txcnt = iesp->txlast;
    n = iesp->txsize - iesp->txcnt;
    if (n > 0) {
      /* Transfer not completed, there are more packets to send. */
      usb_prepare_in_ep(usbp, ep);
    } else {
      /* Transfer complete */
      usbp->epd[ep].in.armed = false;
      _usb_isr_invoke_in_cb(usbp, ep);
    }
  } else {
    /* OUT endpoint */
    oesp = usbp->epc[ep]->out_state;
    if (!usbp->epd[ep].out.armed) {
      return;
    }

    /* Length received */
    n = BUF_CTRL(ep).OUT & USB_BUFFER_BUFFER0_TRANS_LENGTH_Msk;

    /* The programmed buffer length is already the smaller of the remaining
       transfer size and the endpoint packet size, so a longer reported
       length would be a hardware anomaly. Clamping it to both bounds the
       copy by the programmed length: it stays inside the endpoint DPRAM
       buffer and the user buffer, and the remaining size cannot
       underflow. */
    if (n > oesp->rxsize) {
      n = oesp->rxsize;
    }
    if (n > epcp->out_maxsize) {
      n = epcp->out_maxsize;
    }

    /* Copy received data into user buffer */
    usb_dpram_memcpy((void *)oesp->rxbuf, (void *)usbp->epd[ep].out.hw_buf, n);
    oesp->rxbuf += n;
    oesp->rxcnt += n;
    oesp->rxsize -= n;

    oesp->rxpkts -= 1;

    /* Short packet or all packets have been received. */
    if (oesp->rxpkts == 0 || n < epcp->out_maxsize) {
      /* Transfer complete */
      usbp->epd[ep].out.armed = false;
      _usb_isr_invoke_out_cb(usbp, ep);
    } else {
      /* Receive remained data */
      usb_prepare_out_ep(usbp, ep);
    }
  }
}

/*===========================================================================*/
/* Driver interrupt handlers and threads.                                    */
/*===========================================================================*/

#if (RP_USB_USE_USB1 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USB interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(RP_USBCTRL_IRQ_HANDLER) {

  CH_IRQ_PROLOGUE();

  usb_lld_serve_interrupt(&USBD1);

  CH_IRQ_EPILOGUE();
}
#endif /* RP_USB_USE_USB1 == TRUE */

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level USB driver initialization.
 *
 * @notapi
 */
void usb_lld_init(void) {
#if RP_USB_USE_USB1 == TRUE
  /* Driver initialization.*/
  usbObjectInit(&USBD1);

  /* Reset buffer offset. */
  USBD1.noffset = 0;
#endif
}

/**
 * @brief   Configures and activates the USB peripheral.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t usb_lld_start(hal_usb_driver_c *usbp) {

  if (usbp->config == NULL) {
    usbp->config = &default_usb_config;
  }

  if (false) {
  }
#if RP_USB_USE_USB1 == TRUE
  else if (&USBD1 == usbp) {

    chDbgAssert(RP_USB_CLK == 48000000U,
                "invalid USB clock frequency");

    /* Reset usb controller, the registers are left at their reset
       values. Those must not be cleared, the RP2350 enables silicon
       fixes in LINESTATE_TUNING by default.*/
    rp_peripheral_reset(RESETS_ALLREG_USBCTRL);
    rp_peripheral_unreset(RESETS_ALLREG_USBCTRL);

    /* Clear any previous state in dpram, it is not reset with the
       controller.*/
    memset(USB_DPSRAM, 0, sizeof(*USB_DPSRAM));

    /* Mux the controller to the onboard usb phy */
    USB->MUXING = USB_USB_MUXING_SOFTCON | USB_USB_MUXING_TO_PHY;

#if RP_USB_FORCE_VBUS_DETECT == TRUE
    /* Force VBUS detect so the device thinks it is plugged into a host */
    USB->PWR = USB_USB_PWR_VBUS_DETECT_OVERRIDE_EN | USB_USB_PWR_VBUS_DETECT;
#else
#if RP_USE_EXTERNAL_VBUS_DETECT == TRUE
    /* If VBUS is detected by pin without USB VBUS DET pin,
     * define usb_vbus_detect which returns true if VBUS is enabled.
     */
    if (usb_vbus_detect()) {
      USB->PWR = USB_USB_PWR_VBUS_DETECT_OVERRIDE_EN | USB_USB_PWR_VBUS_DETECT;
    }
#endif /* RP_USE_EXTERNAL_VBUS_DETECT */
#endif /* RP_USB_FORCE_VBUS_DETECT */

    /* Reset procedure enforced on driver start.*/
    usb_lld_reset(usbp);

    /* Enable the USB controller in device mode. */
    USB->MAINCTRL = USB_MAIN_CTRL_CONTROLLER_EN;

    /* Enable an interrupt per EP0 transaction */
    USB->SIECTRL = USB_SIE_CTRL_EP0_INT_1BUF;

    /* Enable interrupts */
    USB->INTE = USB_INTE_SETUP_REQ |
                USB_INTE_DEV_RESUME_FROM_HOST |
                USB_INTE_DEV_SUSPEND |
                USB_INTE_BUS_RESET |
                USB_INTE_BUFF_STATUS;

#if RP_USB_E15_WORKAROUND == TRUE
    /* The frame-end publication guard needs continuous frame timing.*/
    USB->SET.INTE = USB_INTE_DEV_SOF;
#endif

#if RP_USB_USE_ERROR_DATA_SEQ_INTR == TRUE
    USB->SET.INTE = USB_INTE_ERROR_DATA_SEQ;
#endif /* RP_USB_USE_ERROR_DATA_SEQ_INTR */

    /* Enable USB interrupt. */
    nvicEnableVector(RP_USBCTRL_IRQ_NUMBER, RP_IRQ_USB0_PRIORITY);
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

  if (usbp->state != HAL_DRV_STATE_STOP) {
#if RP_USB_USE_USB1 == TRUE
    if (&USBD1 == usbp) {
      /* Disable USB interrupt */
      USB->INTE = 0;
      nvicDisableVector(RP_USBCTRL_IRQ_NUMBER);

      /* Disable controller */
      USB->CLR.MAINCTRL = USB_MAIN_CTRL_CONTROLLER_EN;
    }
#endif
  }
}

/**
 * @brief   USB configuration.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] config    pointer to the @p hal_usb_config_t structure
 * @return              A pointer to the current configuration structure.
 * @retval NULL         if the configuration failed.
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
 * @brief   USB enumerated configuration selection.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] cfgnum    driver configuration number
 * @return              A pointer to the current configuration structure.
 * @retval NULL         if the configuration failed.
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
    int ep;

    /* EP0 initialization. The buffers of the control transfer interrupted
       by the bus reset are revoked: left available, a stale reply would
       be sent to an IN token, or a stale reception would take the OUT
       data, of the first control transfer on the new bus, which can reach
       the controller before its SETUP is served. The controller keeps the
       device address across a bus reset, so the buffers are revoked
       before the address is set back to zero: until then the device does
       not answer the default address.*/
    usbp->epc[0] = &ep0config;
    usb_lld_init_endpoint(usbp, 0U);
    usb_revoke_ep0_buffers();

    /* Reset device address. */
    USB->DEVADDRCTRL = 0U;

    /* Reset USB memory */
    usbp->noffset = 0U;

    /* Clear all non control endpoint registers */
    for (ep = 1; ep <= USB_MAX_ENDPOINTS; ep++) {
        EP_CTRL(ep).IN   = 0U;
        BUF_CTRL(ep).IN  = 0U;
        EP_CTRL(ep).OUT  = 0U;
        BUF_CTRL(ep).OUT = 0U;
    }

    /* Discard all pending buffer completions, they belong to transfers
       that were aborted by the bus reset. */
    USB->CLR.BUFSTATUS = 0xFFFFFFFFU;

#if RP_USB_E15_WORKAROUND == FALSE
    /* The binder SOF service needs frame interrupts. The decision is
       taken here because a binder can be attached after the driver
       start and this path runs on every bus reset. With the E15
       workaround enabled the SOF interrupt is permanently enabled at
       driver start instead. */
    if (usbp->binder != NULL) {
        USB->SET.INTE = USB_INTE_DEV_SOF;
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
  /* Set address to hardware here. */
  USB->DEVADDRCTRL = USB_ADDR_ENDP0_ADDRESS_Msk & (usbp->address << USB_ADDR_ENDP0_ADDRESS_Pos);
}

/**
 * @brief   Enables an endpoint.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_init_endpoint(hal_usb_driver_c *usbp, usbep_t ep) {
    uint16_t                 buf_size;
    uint16_t                 buf_offset;
    uint32_t                 buf_ctrl;
    const USBEndpointConfig *epcp = usbp->epc[ep];
    rp_usb_ep_context_t     *epdp = &usbp->epd[ep];

    if (ep == 0) {
        epdp->in.hw_buf    = (uint8_t *)&USB_DPSRAM->EP0BUF0;
        epdp->in.buf_size  = 64;
        epdp->in.next_pid  = 0U;
        epdp->in.armed     = false;
        epdp->out.hw_buf   = (uint8_t *)&USB_DPSRAM->EP0BUF0;
        epdp->out.buf_size = 64;
        epdp->out.next_pid = 0U;
        epdp->out.armed    = false;
        USB->SET.SIECTRL = USB_EP_BUFFER_IRQ_EN;
        return;
    }

    /* Isochronous endpoints cannot be bidirectional per USB 2.0 specification. */
    if (epcp->ep_mode == USB_EP_MODE_TYPE_ISOC) {
        chDbgAssert((epcp->in_state == NULL) || (epcp->out_state == NULL),
                    "isochronous EP cannot be IN and OUT");
    }

    if (epcp->in_state) {
        buf_ctrl          = 0U;
        BUF_CTRL(ep).IN   = buf_ctrl;
        epdp->in.next_pid = 0U;
        epdp->in.armed    = false;

        if (epcp->ep_mode == USB_EP_MODE_TYPE_ISOC) {
            buf_size = usb_isochronous_buffer_size(epcp->in_maxsize);
            buf_ctrl |= usb_isochronous_buffer_mode(buf_size) << USB_BUFFER_DOUBLE_BUFFER_OFFSET_Pos;
        } else {
            buf_size = 64;
        }
        buf_offset        = usb_buffer_next_offset(usbp, buf_size, true);
        epdp->in.hw_buf   = (uint8_t *)&USB_DPSRAM->DATA[buf_offset];
        epdp->in.buf_size = buf_size;

        EP_CTRL(ep).IN  = USB_EP_EN | (epcp->ep_mode << USB_EP_TYPE_Pos) | ((uint8_t *)epdp->in.hw_buf - (uint8_t *)USB_DPSRAM);
        BUF_CTRL(ep).IN = buf_ctrl;
    }

    if (epcp->out_state) {
        buf_ctrl           = 0U;
        BUF_CTRL(ep).OUT   = buf_ctrl;
        epdp->out.next_pid = 0U;
        epdp->out.armed    = false;

        if (epcp->ep_mode == USB_EP_MODE_TYPE_ISOC) {
            buf_size = usb_isochronous_buffer_size(epcp->out_maxsize);
            buf_ctrl |= usb_isochronous_buffer_mode(buf_size) << USB_BUFFER_DOUBLE_BUFFER_OFFSET_Pos;
        } else {
            buf_size = 64;
        }
        buf_offset         = usb_buffer_next_offset(usbp, buf_size, false);
        epdp->out.hw_buf   = (uint8_t *)&USB_DPSRAM->DATA[buf_offset];
        epdp->out.buf_size = buf_size;

        EP_CTRL(ep).OUT  = USB_EP_EN | (epcp->ep_mode << USB_EP_TYPE_Pos) | ((uint8_t *)epdp->out.hw_buf - (uint8_t *)USB_DPSRAM);
        BUF_CTRL(ep).OUT = buf_ctrl;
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
  uint8_t ep;

  /* Reset the packet memory allocator. */
  usbp->noffset = 0U;

#if defined(RP2350)
  /* Buffer controls may still be owned by the controller (AVAILABLE
     set, transaction admitted); the hardware defines EP_ABORT_DONE as
     the point where they are safe to modify. Abort all non-EP0
     endpoints and wait, bounded, for the acknowledge before touching
     the buffer controls. RP2040 has the same registers, the abort is
     not used here because RP2040-E2 makes it unusable on RP2040B0 and
     RP2040B1, see usb_revoke_ep0_buffers(): its teardown below remains
     best-effort. */
  USB->ABORT = 0xFFFFFFFCU;
  {
    uint32_t start = TIMER0->TIMERAWL;

    while ((USB->ABORTDONE & 0xFFFFFFFCU) != 0xFFFFFFFCU) {
      if ((uint32_t)(TIMER0->TIMERAWL - start) > 1000U) {
        break;
      }
    }
  }
#endif

  /* Fully tear down all non control endpoints, mirroring the reset path:
     clearing only USB_EP_EN would leave stale buffer controls (AVAILABLE,
     STALL, PIDs) behind for the next configuration. */
  for (ep = 1; ep <= USB_MAX_ENDPOINTS; ep++) {
    EP_CTRL(ep).IN   = 0U;
    BUF_CTRL(ep).IN  = 0U;
    EP_CTRL(ep).OUT  = 0U;
    BUF_CTRL(ep).OUT = 0U;
  }

#if defined(RP2350)
  /* Releasing the abort requests after the buffer controls are clean,
     then acknowledging the done flags: they are sticky write-clear and
     held asserted while the abort request stands (bootrom teardown uses
     this order), so clearing them first could leave them set to falsely
     satisfy the next teardown's wait. */
  USB->ABORT = 0U;
  USB->CLR.ABORTDONE = 0xFFFFFFFCU;
#endif

  /* Discard pending buffer completions of the torn down endpoints, EP0
     (bits 0 and 1) is left untouched. */
  USB->CLR.BUFSTATUS = 0xFFFFFFFCU;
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
  (void)usbp;

  if (BUF_CTRL(ep).OUT & USB_BUFFER_STALL) {
    return EP_STATUS_STALLED;
  }
  /* EP0 is always active once USB is started - it has no EPCTRL entry. */
  if (ep == 0U) {
    return EP_STATUS_ACTIVE;
  }
  if (EP_CTRL(ep).OUT & USB_EP_EN) {
    return EP_STATUS_ACTIVE;
  }
  return EP_STATUS_DISABLED;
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
  (void)usbp;

  if (BUF_CTRL(ep).IN & USB_BUFFER_STALL) {
    return EP_STATUS_STALLED;
  }
  /* EP0 is always active once USB is started - it has no EPCTRL entry. */
  if (ep == 0U) {
    return EP_STATUS_ACTIVE;
  }
  if (EP_CTRL(ep).IN & USB_EP_EN) {
    return EP_STATUS_ACTIVE;
  }
  return EP_STATUS_DISABLED;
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
  (void)usbp;
  (void)ep;
  /* Copy data from hardware buffer to user buffer */
  usb_dpram_memcpy(buf, (void *)USB_DPSRAM->SETUPPACKET, 8);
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
  USBOutEndpointState *oesp = usbp->epc[ep]->out_state;

  /* Transfer initialization.*/
  if (oesp->rxsize == 0U) {
    /* Special case for zero sized packets.*/
    oesp->rxpkts = 1U;
  } else {
    oesp->rxpkts = (oesp->rxsize + usbp->epc[ep]->out_maxsize - 1) /
                   usbp->epc[ep]->out_maxsize;
  }

  usbp->epd[ep].out.armed = true;
  usb_prepare_out_ep(usbp, ep);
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

  iesp->txlast = 0;
  usbp->epd[ep].in.armed = true;

  /* Prepare IN endpoint. */
  usb_prepare_in_ep(usbp, ep);
}

/**
 * @brief   Brings an OUT endpoint in the stalled state.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_stall_out(hal_usb_driver_c *usbp, usbep_t ep) {
    (void)usbp;

    if (ep == 0) {
        USB->SET.EPSTALLARM = USB_EP_STALL_ARM_EP0_OUT;
    }
    BUF_CTRL(ep).OUT |= USB_BUFFER_STALL;
    __DSB();
}

/**
 * @brief   Brings an IN endpoint in the stalled state.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_stall_in(hal_usb_driver_c *usbp, usbep_t ep) {
    (void)usbp;

    if (ep == 0) {
        USB->SET.EPSTALLARM = USB_EP_STALL_ARM_EP0_IN;
    }
    BUF_CTRL(ep).IN |= USB_BUFFER_STALL;
    __DSB();
}

/**
 * @brief   Brings an OUT endpoint in the active state.
 * @details The data toggle of the endpoint goes back to DATA0, for a transfer
 *          in progress too.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_clear_out(hal_usb_driver_c *usbp, usbep_t ep) {
  uint32_t word = 0U;

  /* The endpoints can have been disabled since the request was checked.*/
  if (usbp->epc[ep] == NULL) {
    return;
  }

  if (ep > 0U) {
    /* A buffer handed over before has the old PID, the controller would
       acknowledge and discard a packet with the other one: it is taken back
       and handed over again. If the reception has been completed already,
       and only its service is pending, the next buffer takes the PID from
       next_pid.*/
    word = usb_take_back_buffers(usbp->epc[ep], &BUF_CTRL(ep).OUT,
                                 2U << (ep * 2U));
  }

  /* The sequence starts again from DATA0.*/
  usbp->epd[ep].out.next_pid = 0U;

  if ((word != 0U) && usbp->epd[ep].out.armed) {
    usb_prepare_out_ep(usbp, ep);
  }
}

/**
 * @brief   Brings an IN endpoint in the active state.
 * @details The data toggle of the endpoint goes back to DATA0, for a transfer
 *          in progress too.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 * @param[in] ep        endpoint number
 *
 * @notapi
 */
void usb_lld_clear_in(hal_usb_driver_c *usbp, usbep_t ep) {
  USBInEndpointState *iesp;
  uint32_t word = 0U;
  size_t n;

  /* The endpoints can have been disabled since the request was checked.*/
  if (usbp->epc[ep] == NULL) {
    return;
  }

  if (ep > 0U) {
    /* See usb_lld_clear_out(). The packets not sent yet go back to the
       transfer, one of a pair can have been sent.*/
    word = usb_take_back_buffers(usbp->epc[ep], &BUF_CTRL(ep).IN,
                                 1U << (ep * 2U));
  }

  /* The sequence starts again from DATA0.*/
  usbp->epd[ep].in.next_pid = 0U;

  if ((word != 0U) && usbp->epd[ep].in.armed) {
    n = 0U;
    if ((word & USB_BUFFER_BUFFER0_AVAILABLE) != 0U) {
      n += (word & USB_BUFFER_BUFFER0_TRANS_LENGTH_Msk) >>
           USB_BUFFER_BUFFER0_TRANS_LENGTH_Pos;
    }
    if ((word & USB_BUFFER_BUFFER1_AVAILABLE) != 0U) {
      n += (word & USB_BUFFER_BUFFER1_TRANS_LENGTH_Msk) >>
           USB_BUFFER_BUFFER1_TRANS_LENGTH_Pos;
    }
    iesp = usbp->epc[ep]->in_state;
    iesp->txlast -= n;
    iesp->txbuf  -= n;
    usb_prepare_in_ep(usbp, ep);
  }
}

/**
 * @brief   USB interrupt service routine.
 *
 * @param[in] usbp      pointer to the @p hal_usb_driver_c object
 *
 * @notapi
 */
void usb_lld_serve_interrupt(hal_usb_driver_c *usbp) {
  uint32_t ints;

  /* While the driver is stopping no event is served and no callback is
     invoked, the interrupt sources are disabled so that the interrupt
     does not fire again until the stop disables the vector.*/
  if (usbp->state == HAL_DRV_STATE_STOPPING) {
    USB->INTE = 0U;
    return;
  }

  ints = USB->INTS;

  /* Bus reset must be handled before BUFF_STATUS and SETUP_REQ: the
   * pre-reset completions belong to transfers that died with the bus and
   * usb_lld_reset() discards them, and processing SETUP first would queue
   * a response that _usb_reset() destroys. The remaining bits of this
   * pre-reset snapshot are equally stale, so the handler stops here;
   * anything still genuinely pending re-enters the interrupt. */
  if (ints & USB_INTS_BUS_RESET) {
    uint32_t stale;

    /* Suspend/resume causes captured in this snapshot predate the reset
       and are discarded. */
    stale = USB_SIE_STATUS_SUSPENDED | USB_SIE_STATUS_RESUME;

    /* A SETUP can be pending together with the reset when the interrupt
       service was delayed. One received after the reset is the first
       SETUP of the fresh bus: SETUP_REC is left set, the handler
       re-enters after the reset processing and serves it against clean
       state, discarding it would force a host retry. One received before
       the reset must not be served: the request would be executed, and
       its reply left in the endpoint zero buffer for the next transfer,
       in a device that the host has just reset. The two status bits do
       not tell the order, the SETUP is known to predate the reset in two
       cases:
       - The device still has a non-zero address. The address is cleared
         by usb_lld_reset() only, the controller keeps it across a bus
         reset, and a host addresses a device at zero after a reset, so
         that SETUP was accepted at the old address.
       - The bus is still in the reset condition, SE0 in the line
         state: no packet can have followed the reset yet.
       What is left is a reset that is over, pending in a device at
       address zero. There the SETUP is served, it is normally the first
       one of the enumeration; a stale one cannot be told apart there and
       is served too. */
    if (((USB->DEVADDRCTRL & USB_ADDR_ENDP0_ADDRESS_Msk) != 0U) ||
        ((USB->SIESTATUS & USB_SIE_STATUS_LINE_STATE_Msk) ==
         USB_SIE_STATUS_LINE_STATE_SE0)) {
      stale |= USB_SIE_STATUS_SETUP_REC;
    }

    USB->CLR.SIESTATUS = USB_SIE_STATUS_BUS_RESET;
    USB->CLR.SIESTATUS = stale;

    _usb_reset(usbp);
    return;
  }

  /* Endpoint events handling. */
  if (ints & USB_INTS_BUFF_STATUS) {
    uint32_t buf_status = USB->BUFSTATUS;
    uint32_t bit = 1U;
    uint8_t i;

    for (i = 0; buf_status && i < 32; i++) {
      if (buf_status & bit) {
        /* Clear flag. */
        USB->CLR.BUFSTATUS = bit;
        /* Finish on the endpoint or transfer remained data. */
        usb_serve_endpoint(usbp, i >> 1U, (i & 1U) == 0);

        buf_status &= ~bit;
      }
      bit <<= 1U;
    }
  }

  /* USB setup packet handling. */
  if (ints & USB_INTS_SETUP_REQ) {
    USB->CLR.SIESTATUS = USB_SIE_STATUS_SETUP_REC;

    reset_ep0(usbp);

    _usb_isr_invoke_setup_cb(usbp, 0);
  }

  /* USB bus SUSPEND condition handling.*/
  if (ints & USB_INTS_DEV_SUSPEND) {
    USB->CLR.SIESTATUS = USB_SIE_STATUS_SUSPENDED;

    /* The transfers are terminated by the suspend, their buffers are taken
       back before the upper layer is told.*/
    usb_withdraw_buffers(usbp);
    _usb_suspend(usbp);
  }

  /* Resume condition handling */
  if (ints & USB_INTS_DEV_RESUME_FROM_HOST) {
    USB->CLR.SIESTATUS = USB_SIE_STATUS_RESUME;

    _usb_wakeup(usbp);
  }

  /* SOF handling.*/
  if (ints & USB_INTS_DEV_SOF) {
#if RP_USB_E15_WORKAROUND == TRUE
    /* Frame timing reference for the bulk IN publication guard.*/
    usb_e15_last_sof_time = TIMER0->TIMERAWL;
#else
    /* SOF interrupt was used to detect resume of the USB bus after issuing a
     * remote wake up of the host, therefore we disable it again. */
    if (usbp->binder == NULL) {
      USB->CLR.INTE = USB_INTE_DEV_SOF;
    }
#endif
    if (usbp->state == USB_SUSPENDED) {
      _usb_wakeup(usbp);
    }

    _usb_isr_invoke_sof_cb(usbp);

    /* Reading SOF_RD clears the DEV_SOF interrupt flag. It does not by
       itself address RP2040-E15; the actual workaround is the bulk IN
       publication guard around the frame end. */
    (void)USB->SOFRD;
  }

#if RP_USB_USE_ERROR_DATA_SEQ_INTR == TRUE
  if (ints & USB_INTS_ERROR_DATA_SEQ) {
    USB->CLR.SIESTATUS = USB_SIE_STATUS_DATA_SEQ_ERROR;
  }
#endif /* RP_USB_USE_ERROR_DATA_SEQ_INTR */
}

#endif /* HAL_USE_USB == TRUE */

/** @} */
