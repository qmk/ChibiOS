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
 * @file    common/LLD/um32_uart.h
 * @brief   UM324xF DesignWare 16550 FIFO UART low-level helpers.
 *
 * @addtogroup SIO
 * @{
 */

#ifndef UM32_UART_H
#define UM32_UART_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    UART LCR line format helpers
 * @{
 */
#define UM32_UART_LCR_WL5                   0x00U
#define UM32_UART_LCR_WL6                   UART_LCR_DLS_0
#define UM32_UART_LCR_WL7                   UART_LCR_DLS_1
#define UM32_UART_LCR_WL8                   UART_LCR_DLS

#define UM32_UART_LCR_STOP1                 0x00U
#define UM32_UART_LCR_STOP2                 UART_LCR_STOP

#define UM32_UART_LCR_PARITY_NONE           0x00U
#define UM32_UART_LCR_PARITY_ODD            UART_LCR_PEN
#define UM32_UART_LCR_PARITY_EVEN           (UART_LCR_PEN | UART_LCR_EPS)

#define UM32_UART_LCR_8N1                   (UM32_UART_LCR_WL8 |            \
                                             UM32_UART_LCR_STOP1 |          \
                                             UM32_UART_LCR_PARITY_NONE)
/** @} */

/**
 * @brief   DesignWare busy-detect interrupt ID in IIR[3:0].
 */
#define UM32_UART_IIR_IID_BUSY              0x07U

/**
 * @brief   DesignWare character-timeout interrupt ID in IIR[3:0].
 */
#define UM32_UART_IIR_IID_TIMEOUT           0x0CU

/**
 * @brief   Allowed MCR user configuration bits (auto RTS/CTS flow control).
 */
#define UM32_UART_MCR_CFG_MASK              (UART_MCR_AFCE | UART_MCR_RTS)

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

/*===========================================================================*/
/* Driver inline functions.                                                  */
/*===========================================================================*/

/**
 * @brief   Computes and validates the 16x + 1/64 fractional baud divisor.
 * @details Rejects out-of-range configurations or baud errors exceeding 2.5%.
 *
 * @param[in] clock     APB kernel clock frequency in Hz
 * @param[in] baud      target baud rate
 * @param[in] lcr       LCR data/stop/parity bits
 * @param[in] mcr       MCR flow-control bits
 * @param[out] intdivp  integer divisor (1..65535)
 * @param[out] fracp    6-bit fractional divisor (0..63)
 * @return              Validation status.
 * @retval true         if the configuration is valid.
 * @retval false        if the configuration cannot be applied.
 *
 * @notapi
 */
static inline bool um32_uart_calc_divisor(uint32_t clock,
                                          uint32_t baud,
                                          uint32_t lcr,
                                          uint32_t mcr,
                                          uint32_t *intdivp,
                                          uint32_t *fracp) {
  uint32_t num, scaled_div, intdiv, frac;
  uint64_t actual_num, target_num, error;

  if ((baud == 0U) || (baud > (clock / 16U)) ||
      (lcr > 0x3FU) || ((mcr & ~UM32_UART_MCR_CFG_MASK) != 0U)) {
    return false;
  }

  /* Baud = clock / (16 * (intdiv + frac / 64)) = (4 * clock) / scaled_div.*/
  num = 4U * clock;
  scaled_div = (num + (baud / 2U)) / baud;
  intdiv = scaled_div >> 6U;
  frac = scaled_div & 0x3FU;
  if ((intdiv == 0U) || (intdiv > 0xFFFFU)) {
    return false;
  }

  actual_num = (uint64_t)scaled_div * (uint64_t)baud;
  target_num = (uint64_t)num;
  error = actual_num > target_num ? actual_num - target_num
                                  : target_num - actual_num;
  if ((error * 40ULL) > actual_num) {
    return false;
  }

  *intdivp = intdiv;
  *fracp = frac;
  return true;
}

/**
 * @brief   Programs the DesignWare 16550 divisor, line format and FIFOs.
 * @details Isolates external RX via internal loopback while programming LCR
 *          and the divisor registers so DesignWare never latches busy-detect
 *          if the external RX pin transitions mid-setup.
 *
 * @param[in] u         pointer to the @p UART_TypeDef register block
 * @param[in] intdiv    integer divisor (1..65535)
 * @param[in] frac      fractional divisor (0..63)
 * @param[in] lcr       LCR data/stop/parity bits
 * @param[in] mcr       MCR flow-control bits
 *
 * @notapi
 */
static inline void um32_uart_setup_hw(UART_TypeDef *u,
                                      uint32_t intdiv,
                                      uint32_t frac,
                                      uint32_t lcr,
                                      uint32_t mcr) {

  u->MCR = UART_MCR_LB;
  u->DLF = frac;
  u->LCR = UART_LCR_DLAB;
  u->DLL = intdiv & 0xFFU;
  u->DLH = (intdiv >> 8U) & 0xFFU;
  u->LCR = lcr;
  (void)u->USR;
  /* Coalesce RX interrupts at 4 characters (UART_FCR_RT_0); short tails
     raise the character-timeout interrupt (IID 0x0C) after four frame
     times even below the FIFO threshold. Flushing RFIFOR does not clear a
     pending timeout, so read the empty RBR once before leaving loopback.*/
  u->FCR = UART_FCR_FIFOE | UART_FCR_RT_0 |
           UART_FCR_RFIFOR | UART_FCR_XFIFOR;
  (void)u->RBR;
  u->MCR = mcr & UM32_UART_MCR_CFG_MASK;
  (void)u->LSR;
}

#endif /* UM32_UART_H */

/** @} */
