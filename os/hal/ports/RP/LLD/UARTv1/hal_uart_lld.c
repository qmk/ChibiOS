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
 * @file    UARTv1/hal_uart_lld.c
 * @brief   RP UART subsystem low level driver source.
 *
 * @addtogroup UART
 * @{
 */

#include "hal.h"

#if (HAL_USE_UART == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define UART_LCRH_CFG_FORBIDDEN     (UART_UARTLCR_H_BRK)
#define UART_CR_CFG_FORBIDDEN       (UART_UARTCR_RXE    |                   \
                                     UART_UARTCR_TXE    |                   \
                                     UART_UARTCR_SIRLP  |                   \
                                     UART_UARTCR_SIREN  |                   \
                                     UART_UARTCR_UARTEN)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   UART0 driver identifier.
 */
#if (RP_UART_USE_UART0 == TRUE) || defined(__DOXYGEN__)
UARTDriver UARTD0;
#endif

/**
 * @brief   UART1 driver identifier.
 */
#if (RP_UART_USE_UART1 == TRUE) || defined(__DOXYGEN__)
UARTDriver UARTD1;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Driver default configuration.
 * @note    In this implementation it is: 115200-8-N-1, FIFOs enabled.
 */
static const UARTConfig default_config = {
  .txend1_cb  = NULL,
  .txend2_cb  = NULL,
  .rxend_cb   = NULL,
  .rxchar_cb  = NULL,
  .rxerr_cb   = NULL,
  .timeout_cb = NULL,
  .baud       = 115200,
  .UARTLCR_H  = UART_UARTLCR_H_WLEN_8BITS | UART_UARTLCR_H_FEN,
  .UARTCR     = 0U,
  .UARTIFLS   = UART_UARTIFLS_RXIFLSEL_1_2F | UART_UARTIFLS_TXIFLSEL_1_2E,
  .UARTDMACR  = 0U
};

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Puts the receiver in the UART_RX_IDLE state, enabling
 *          receive interrupts for idle character reception.
 *
 * @param[in] uartp     pointer to the @p UARTDriver object
 */
static void uart_enter_rx_idle_loop(UARTDriver *uartp) {

  /* UARTIMSC is updated both by the interrupt handler and by API calls,
     sources are enabled and disabled through the atomic SET and CLR
     register aliases, never by read-modify-write.*/
  uartp->uart->SET.UARTIMSC = UART_UARTIMSC_RXIM | UART_UARTIMSC_RTIM;
}

/**
 * @brief   UART initialization.
 * @details This function must be invoked with interrupts disabled.
 *
 * @param[in] uartp     pointer to the @p UARTDriver object
 */
static void uart_start(UARTDriver *uartp) {
  uint32_t div, idiv, fdiv, cr;
  halfreq_t clock;
  const UARTConfig *cfgp = uartp->config;

  osalDbgAssert(cfgp->baud > 0U, "invalid baud rate");

  clock = halClockGetPointX(RP_CLK_PERI);
  osalDbgAssert(clock > 0U, "no clock");

  /* This start path has no error channel; in release builds an invalid
     zero baud must not reach the division. The peripheral is disabled
     instead of trapping: on a restart from the ready state an early
     return alone would leave the previous configuration silently
     running in place of the requested one.*/
  if ((cfgp->baud == 0U) || (clock == 0U)) {
    uartp->uart->UARTIMSC = 0U;
    uartp->uart->UARTCR   = 0U;
    return;
  }

  div  = (8U * (uint32_t)clock) / cfgp->baud;
  idiv = div >> 7;
  fdiv = ((div & 0x7FU) + 1U) / 2U;

  /* The rounding of the fractional part can produce a carry, UARTFBRD is
     only 6 bits wide so the carry must be propagated into the integer
     part instead of being silently dropped.*/
  if (fdiv >= 64U) {
    idiv += 1U;
    fdiv = 0U;
  }

  osalDbgAssert((idiv > 0U) && (idiv <= 0xFFFFU), "invalid baud rate");

  /* The carry can push the integer part past the 16-bit register for
     edge rates; in release builds the peripheral is disabled instead of
     writing a truncated divider, consistent with the zero-baud guard
     above.*/
  if ((idiv < 1U) || (idiv > 0xFFFFU)) {
    uartp->uart->UARTIMSC = 0U;
    uartp->uart->UARTCR   = 0U;
    return;
  }

  cr = cfgp->UARTCR & ~UART_CR_CFG_FORBIDDEN;

  /* The PL011 must not have UARTLCR_H, UARTIBRD and UARTFBRD written
     while it is enabled, this matters when a running driver is
     restarted, so the UART is disabled first.*/
  uartp->uart->UARTCR    = cr;

  /* Registers settings, the LCR_H write also latches dividers values.*/
  uartp->uart->UARTIBRD  = idiv;
  uartp->uart->UARTFBRD  = fdiv;
  uartp->uart->UARTLCR_H = cfgp->UARTLCR_H & ~UART_LCRH_CFG_FORBIDDEN;
  uartp->uart->UARTIFLS  = cfgp->UARTIFLS;
  uartp->uart->UARTDMACR = cfgp->UARTDMACR;

  /* Clearing pending interrupts and the overrun condition, see
     uart_lld_serve_interrupt().*/
  uartp->uart->UARTICR   = uartp->uart->UARTRIS;
  uartp->uart->UARTRSR   = 0U;

  /* Enable RX, timeout, and error interrupts. TX interrupt is enabled
     on demand by uart_lld_start_send().*/
  uartp->uart->UARTIMSC  = UART_UARTIMSC_RXIM  | UART_UARTIMSC_RTIM |
                            UART_UARTIMSC_OEIM  | UART_UARTIMSC_BEIM |
                            UART_UARTIMSC_PEIM  | UART_UARTIMSC_FEIM;

  /* Enabling the peripheral.*/
  uartp->uart->UARTCR    = cr | UART_UARTCR_RXE |
                            UART_UARTCR_TXE | UART_UARTCR_UARTEN;
}

/**
 * @brief   UART de-initialization.
 *
 * @param[in] uartp     pointer to the @p UARTDriver object
 */
static void uart_stop(UARTDriver *uartp) {

  uartp->uart->UARTIMSC = 0U;
  uartp->uart->UARTCR   = 0U;
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level UART driver initialization.
 *
 * @notapi
 */
void uart_lld_init(void) {

#if RP_UART_USE_UART0 == TRUE
  uartObjectInit(&UARTD0);
  UARTD0.uart = UART0;
  rp_peripheral_reset(RESETS_ALLREG_UART0);
#endif

#if RP_UART_USE_UART1 == TRUE
  uartObjectInit(&UARTD1);
  UARTD1.uart = UART1;
  rp_peripheral_reset(RESETS_ALLREG_UART1);
#endif
}

/**
 * @brief   Configures and activates the UART peripheral.
 * @note    Starting a driver already in the @p UART_READY state
 *          reconfigures it, the UART is disabled before being
 *          reprogrammed.  The PL011 must not be reprogrammed while a
 *          character is being transmitted or received, a character in
 *          progress can be lost or corrupted, and the FIFOs are not
 *          flushed.  The transmitter must be drained, TX FIFO empty and
 *          @p BUSY clear, which an idle line does not imply with CTS
 *          flow control, no character may be arriving and no transmit
 *          or receive operation may be in progress.  Otherwise call
 *          @p uartStop() before @p uartStart(), the data still queued
 *          is then discarded.
 *
 * @param[in] uartp     pointer to the @p UARTDriver object
 *
 * @notapi
 */
void uart_lld_start(UARTDriver *uartp) {

  /* Using the default configuration if the application passed a
     NULL pointer.*/
  if (uartp->config == NULL) {
    uartp->config = &default_config;
  }

  if (uartp->state == UART_STOP) {
    /* The calling core owns the vector.*/
    uartp->core = SIO->CPUID;

    /* Enables the peripheral.*/
#if RP_UART_USE_UART0 == TRUE
    if (uartp == &UARTD0) {
      rp_peripheral_unreset(RESETS_ALLREG_UART0);
      nvicEnableVector(RP_UART0_IRQ_NUMBER, RP_IRQ_UART0_PRIORITY);
    }
#endif
#if RP_UART_USE_UART1 == TRUE
    if (uartp == &UARTD1) {
      rp_peripheral_unreset(RESETS_ALLREG_UART1);
      nvicEnableVector(RP_UART1_IRQ_NUMBER, RP_IRQ_UART1_PRIORITY);
    }
#endif
  }
  else {
    /* Live reconfiguration, only on the owning core: the configuration
       and the transfer state are used by the interrupt handler without
       locking.*/
    osalDbgAssert(SIO->CPUID == uartp->core, "wrong core");
  }

  uartp->rxstate = UART_RX_IDLE;
  uartp->txstate = UART_TX_IDLE;
  uartp->txprefilled = false;
  uart_start(uartp);
}

/**
 * @brief   Deactivates the UART peripheral.
 *
 * @param[in] uartp     pointer to the @p UARTDriver object
 *
 * @notapi
 */
void uart_lld_stop(UARTDriver *uartp) {

  if (uartp->state == UART_READY) {
    /* The vector belongs to the core that started the driver.*/
    osalDbgAssert(SIO->CPUID == uartp->core, "wrong core");

    uart_stop(uartp);

#if RP_UART_USE_UART0 == TRUE
    if (uartp == &UARTD0) {
      nvicDisableVector(RP_UART0_IRQ_NUMBER);
      rp_peripheral_reset(RESETS_ALLREG_UART0);
    }
#endif
#if RP_UART_USE_UART1 == TRUE
    if (uartp == &UARTD1) {
      nvicDisableVector(RP_UART1_IRQ_NUMBER);
      rp_peripheral_reset(RESETS_ALLREG_UART1);
    }
#endif
  }
}

/**
 * @brief   Starts a transmission on the UART peripheral.
 * @note    The buffers are organized as uint8_t arrays.
 *
 * @param[in] uartp     pointer to the @p UARTDriver object
 * @param[in] n         number of data frames to send
 * @param[in] txbuf     the pointer to the transmit buffer
 *
 * @notapi
 */
void uart_lld_start_send(UARTDriver *uartp, size_t n, const void *txbuf) {

  /* The RP PL011 UART has no transmission-complete interrupt; physical end
     of transmission cannot be detected without polling BUSY. txend2_cb and
     uartSendFullTimeout() are therefore unsupported on this LLD.*/
  osalDbgAssert(uartp->config->txend2_cb == NULL,
                "txend2_cb not supported on RP UARTv1");

  /* The completion of a transmission fitting the TX FIFO is pended in the
     interrupt controller of the calling core, it would never be served on
     a core not owning the vector.*/
  osalDbgAssert(SIO->CPUID == uartp->core, "wrong core");

  uartp->txbufp = (const uint8_t *)txbuf;
  uartp->txsize = n;
  uartp->txidx  = 0U;
  uartp->txprefilled = false;

  /* Fill the TX FIFO as much as possible right now.*/
  while ((uartp->txidx < uartp->txsize) &&
         ((uartp->uart->UARTFR & UART_UARTFR_TXFF) == 0U)) {
    uartp->uart->UARTDR = uartp->txbufp[uartp->txidx++];
  }

  /* If all data fit in FIFO then no TX edge may occur; pend the IRQ so
     ISR completion path still runs and releases the TX state machine.*/
  if (uartp->txidx >= uartp->txsize) {
    uartp->txprefilled = true;
#if RP_UART_USE_UART0 == TRUE
    if (uartp == &UARTD0) {
      nvicSetPending(RP_UART0_IRQ_NUMBER);
    }
#endif
#if RP_UART_USE_UART1 == TRUE
    if (uartp == &UARTD1) {
      nvicSetPending(RP_UART1_IRQ_NUMBER);
    }
#endif
  }

  /* Enable TX interrupt to continue draining the buffer from ISR.*/
  uartp->uart->SET.UARTIMSC = UART_UARTIMSC_TXIM;
}

/**
 * @brief   Stops any ongoing transmission.
 * @note    Stopping a transmission also suppresses the transmission callbacks.
 *
 * @param[in] uartp     pointer to the @p UARTDriver object
 *
 * @return              The number of data frames not transmitted by the
 *                      stopped transmit operation.
 *
 * @notapi
 */
size_t uart_lld_stop_send(UARTDriver *uartp) {
  size_t remaining;

  /* Disable TX interrupt.*/
  uartp->uart->CLR.UARTIMSC = UART_UARTIMSC_TXIM;

  remaining = uartp->txsize - uartp->txidx;
  uartp->txbufp = NULL;
  uartp->txsize = 0U;
  uartp->txidx  = 0U;
  uartp->txprefilled = false;

  return remaining;
}

/**
 * @brief   Starts a receive operation on the UART peripheral.
 * @note    The buffers are organized as uint8_t arrays.
 *
 * @param[in] uartp     pointer to the @p UARTDriver object
 * @param[in] n         number of data frames to receive
 * @param[out] rxbuf    the pointer to the receive buffer
 *
 * @notapi
 */
void uart_lld_start_receive(UARTDriver *uartp, size_t n, void *rxbuf) {

  uartp->rxbufp = (uint8_t *)rxbuf;
  uartp->rxsize = n;
  uartp->rxidx  = 0U;
}

/**
 * @brief   Stops any ongoing receive operation.
 * @note    Stopping a receive operation also suppresses the receive callbacks.
 *
 * @param[in] uartp     pointer to the @p UARTDriver object
 *
 * @return              The number of data frames not received by the
 *                      stopped receive operation.
 *
 * @notapi
 */
size_t uart_lld_stop_receive(UARTDriver *uartp) {
  size_t remaining;

  if (uartp->rxsize > uartp->rxidx) {
    remaining = uartp->rxsize - uartp->rxidx;
  }
  else {
    remaining = 0U;
  }

  uartp->rxbufp = NULL;
  uartp->rxsize = 0U;
  uartp->rxidx  = 0U;

  /* Re-enter idle loop.*/
  uart_enter_rx_idle_loop(uartp);

  return remaining;
}

/**
 * @brief   Common IRQ handler.
 * @note    This is a public function because it can be called from
 *          shared interrupt handlers.
 *
 * @param[in] uartp     pointer to the @p UARTDriver object
 *
 * @notapi
 */
void uart_lld_serve_interrupt(UARTDriver *uartp) {
  uint32_t mis;

  mis = uartp->uart->UARTMIS;

  /* Clearing all pending interrupts.*/
  uartp->uart->UARTICR = mis;

  /* The overrun condition is also held in UARTRSR.OE, which is cleared by
     a write to UARTECR, an alias of UARTRSR. On the RP2040 and the RP2350
     it has been observed that UARTICR does not clear it and that no other
     overrun interrupt is raised while it is set.  UARTICR is written
     first, in the opposite order an overrun happening between the two
     writes would have its flag cleared leaving UARTRSR.OE set.*/
  if ((mis & UART_UARTMIS_OEMIS) != 0U) {
    uartp->uart->UARTRSR = 0U;
  }

  /* Error interrupts.*/
  if ((mis & (UART_UARTMIS_OEMIS | UART_UARTMIS_BEMIS |
              UART_UARTMIS_PEMIS | UART_UARTMIS_FEMIS)) != 0U) {
    uartflags_t errors = UART_NO_ERROR;

    if ((mis & UART_UARTMIS_OEMIS) != 0U) {
      errors |= UART_OVERRUN_ERROR;
    }
    if ((mis & UART_UARTMIS_BEMIS) != 0U) {
      errors |= UART_BREAK_DETECTED;
    }
    if ((mis & UART_UARTMIS_PEMIS) != 0U) {
      errors |= UART_PARITY_ERROR;
    }
    if ((mis & UART_UARTMIS_FEMIS) != 0U) {
      errors |= UART_FRAMING_ERROR;
    }

    _uart_rx_error_isr_code(uartp, errors);
  }

  /* TX FIFO interrupt or software-pended completion for fully prefilled TX.*/
  if (((mis & UART_UARTMIS_TXMIS) != 0U) || uartp->txprefilled) {

    uartp->txprefilled = false;

    /* Feed more data into the TX FIFO.*/
    while ((uartp->txidx < uartp->txsize) &&
           ((uartp->uart->UARTFR & UART_UARTFR_TXFF) == 0U)) {
      uartp->uart->UARTDR = uartp->txbufp[uartp->txidx++];
    }

    /* All data has been written to the FIFO.*/
    if (uartp->txidx >= uartp->txsize) {

      /* Disable TX interrupt.*/
      uartp->uart->CLR.UARTIMSC = UART_UARTIMSC_TXIM;

  #if UART_USE_WAIT == TRUE
      /* Unsupported late-completion path detection must happen here, when
        a thread is actually waiting. Checking this in start_send() cannot
        catch uartSendFullTimeout(), because threadtx is not yet suspended.*/
      osalDbgAssert((uartp->early == true) || (uartp->threadtx == NULL),
                "uartSendFullTimeout not supported on RP UARTv1");
  #endif

      /* Buffer transmit complete callback.*/
      _uart_tx1_isr_code(uartp);

      /* Physical end of transmission (txend2_cb / uartSendFullTimeout) is
         not supported on this LLD because the RP PL011 UART provides no
         transmission-complete interrupt and polling BUSY from an ISR is
         prohibited.  Callers must not configure txend2_cb or use
         uartSendFullTimeout(); txend2_cb is rejected at submission time and
         uartSendFullTimeout() is rejected at completion time by assertions.*/
    }
  }

  /* Receive timeout interrupt.*/
  if ((mis & UART_UARTMIS_RTMIS) != 0U) {
    if (uartp->rxstate == UART_RX_IDLE) {
      _uart_timeout_isr_code(uartp);
    }
  }

  /* RX FIFO interrupt or receive timeout — drain available data.  Also
     done on overrun: the RX FIFO is full and can have been left full by a
     completed receive operation, no RX FIFO interrupt follows then and
     each other lost character would raise an overrun interrupt.  Without
     an active receive operation the data goes to the character callback,
     or is discarded, as on the other two interrupts.*/
  if ((mis & (UART_UARTMIS_RXMIS | UART_UARTMIS_RTMIS |
              UART_UARTMIS_OEMIS)) != 0U) {

    while ((uartp->uart->UARTFR & UART_UARTFR_RXFE) == 0U) {
      uint16_t c = (uint16_t)(uartp->uart->UARTDR & 0xFFU);

      if (uartp->rxstate == UART_RX_ACTIVE) {
        /* Store into active receive buffer.*/
        uartp->rxbufp[uartp->rxidx++] = (uint8_t)c;

        if (uartp->rxidx >= uartp->rxsize) {
          /* Receive buffer complete, uses the standard macro which
             handles state transition, idle loop re-entry, callback,
             and thread wakeup.*/
          _uart_rx_complete_isr_code(uartp);
          break;
        }
      }
      else {
        /* Idle state, dispatch single character.*/
        uartp->rxbuf = c;
        _uart_rx_idle_code(uartp);
      }
    }
  }
}

#endif /* HAL_USE_UART */

/** @} */
