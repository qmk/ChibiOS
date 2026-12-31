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
 * @file    UARTv1/hal_sio_lld.h
 * @brief   UM324xF DesignWare 16550 FIFO UART SIO low level driver header.
 * @note    Covers UART1..UART6 (16-byte RX/TX FIFOs with 1/64 fractional
 *          baud rate divisor). The UART has no shift-register-empty
 *          interrupt, so transmission completion is checked after TX FIFO
 *          empty at system tick resolution.
 * @note    With @p SIO_EV_RX_IDLE enabled, observed FIFO activity starts
 *          a virtual timer for 48 bit times rounded up to ticks plus
 *          one tick. The driver infers idle from FIFO activity; a full
 *          FIFO cannot show further growth. Read the pad for line level.
 *
 * @addtogroup SIO
 * @{
 */

#ifndef HAL_SIO_LLD_H
#define HAL_SIO_LLD_H

#if (HAL_USE_SIO == TRUE) || defined(__DOXYGEN__)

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

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    UM324xF SIO configuration options
 * @{
 */
/**
 * @brief   SIO driver 1 (UART1) enable switch.
 */
#if !defined(UM32_SIO_USE_UART1) || defined(__DOXYGEN__)
#define UM32_SIO_USE_UART1                  FALSE
#endif

/**
 * @brief   SIO driver 2 (UART2) enable switch.
 */
#if !defined(UM32_SIO_USE_UART2) || defined(__DOXYGEN__)
#define UM32_SIO_USE_UART2                  FALSE
#endif

/**
 * @brief   SIO driver 3 (UART3) enable switch.
 */
#if !defined(UM32_SIO_USE_UART3) || defined(__DOXYGEN__)
#define UM32_SIO_USE_UART3                  FALSE
#endif

/**
 * @brief   SIO driver 4 (UART4) enable switch.
 */
#if !defined(UM32_SIO_USE_UART4) || defined(__DOXYGEN__)
#define UM32_SIO_USE_UART4                  FALSE
#endif

/**
 * @brief   SIO driver 5 (UART5) enable switch.
 */
#if !defined(UM32_SIO_USE_UART5) || defined(__DOXYGEN__)
#define UM32_SIO_USE_UART5                  FALSE
#endif

/**
 * @brief   SIO driver 6 (UART6) enable switch.
 */
#if !defined(UM32_SIO_USE_UART6) || defined(__DOXYGEN__)
#define UM32_SIO_USE_UART6                  FALSE
#endif

/**
 * @brief   UART1 interrupt priority level setting.
 */
#if !defined(UM32_SIO_UART1_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define UM32_SIO_UART1_IRQ_PRIORITY         12
#endif

/**
 * @brief   UART2 interrupt priority level setting.
 */
#if !defined(UM32_SIO_UART2_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define UM32_SIO_UART2_IRQ_PRIORITY         12
#endif

/**
 * @brief   UART3 interrupt priority level setting.
 */
#if !defined(UM32_SIO_UART3_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define UM32_SIO_UART3_IRQ_PRIORITY         12
#endif

/**
 * @brief   UART4 interrupt priority level setting.
 */
#if !defined(UM32_SIO_UART4_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define UM32_SIO_UART4_IRQ_PRIORITY         12
#endif

/**
 * @brief   UART5 interrupt priority level setting.
 */
#if !defined(UM32_SIO_UART5_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define UM32_SIO_UART5_IRQ_PRIORITY         12
#endif

/**
 * @brief   UART6 interrupt priority level setting.
 */
#if !defined(UM32_SIO_UART6_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define UM32_SIO_UART6_IRQ_PRIORITY         12
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !UM32_SIO_USE_UART1 && !UM32_SIO_USE_UART2 &&                           \
    !UM32_SIO_USE_UART3 && !UM32_SIO_USE_UART4 &&                           \
    !UM32_SIO_USE_UART5 && !UM32_SIO_USE_UART6
#error "SIO driver activated but no UART peripheral assigned"
#endif

#if !defined(__CHIBIOS_RT__)
#error "the UM324xF UART SIO driver requires ChibiOS/RT virtual timers"
#endif

#if UM32_SIO_USE_UART1
#if !UM32_HAS_UART1 || defined(UM32_UART1_IS_USED)
#error "UART1 unavailable"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(UM32_SIO_UART1_IRQ_PRIORITY)
#error "invalid IRQ priority assigned to UART1"
#endif
#define UM32_UART1_IS_USED
#endif

#if UM32_SIO_USE_UART2
#if !UM32_HAS_UART2 || defined(UM32_UART2_IS_USED)
#error "UART2 unavailable"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(UM32_SIO_UART2_IRQ_PRIORITY)
#error "invalid IRQ priority assigned to UART2"
#endif
#define UM32_UART2_IS_USED
#endif

#if UM32_SIO_USE_UART3
#if !UM32_HAS_UART3 || defined(UM32_UART3_IS_USED)
#error "UART3 unavailable"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(UM32_SIO_UART3_IRQ_PRIORITY)
#error "invalid IRQ priority assigned to UART3"
#endif
#define UM32_UART3_IS_USED
#endif

#if UM32_SIO_USE_UART4
#if !UM32_HAS_UART4 || defined(UM32_UART4_IS_USED)
#error "UART4 unavailable"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(UM32_SIO_UART4_IRQ_PRIORITY)
#error "invalid IRQ priority assigned to UART4"
#endif
#define UM32_UART4_IS_USED
#endif

#if UM32_SIO_USE_UART5
#if !UM32_HAS_UART5 || defined(UM32_UART5_IS_USED)
#error "UART5 unavailable"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(UM32_SIO_UART5_IRQ_PRIORITY)
#error "invalid IRQ priority assigned to UART5"
#endif
#define UM32_UART5_IS_USED
#endif

#if UM32_SIO_USE_UART6
#if !UM32_HAS_UART6 || defined(UM32_UART6_IS_USED)
#error "UART6 unavailable"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(UM32_SIO_UART6_IRQ_PRIORITY)
#error "invalid IRQ priority assigned to UART6"
#endif
#define UM32_UART6_IS_USED
#endif

/**
 * @brief   Default SIO configuration, SIO_DEFAULT_BITRATE-8-N-1.
 */
#define SIO_DEFAULT_CONFIGURATION                                           \
  { .baud = SIO_DEFAULT_BITRATE, .lcr = UM32_UART_LCR_8N1, .mcr = 0U }

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the SIO configuration structure.
 * @note    @p lcr bits 5:0 select data width, stop bits and parity;
 *          @p mcr selects optional auto-flow control (@p UART_MCR_AFCE |
 *          @p UART_MCR_RTS).
 */
#define sio_lld_config_fields                                               \
  uint32_t                  baud;                                           \
  uint32_t                  lcr;                                            \
  uint32_t                  mcr

/**
 * @brief   Low level fields of the SIO driver structure.
 */
#define sio_lld_driver_fields                                               \
  UART_TypeDef              *uart;                                          \
  volatile uint32_t         *ckenr;                                         \
  volatile uint32_t         *rstr;                                          \
  uint32_t                  ckmask;                                         \
  uint32_t                  clock;                                          \
  uint32_t                  irq;                                            \
  uint32_t                  prio;                                           \
  sioevents_t               latched;                                        \
  sioevents_t               delivered;                                      \
  sioevents_t               wakeups;                                        \
  virtual_timer_t           txvt;                                           \
  virtual_timer_t           rxvt;                                           \
  sysinterval_t             idle_delay;                                     \
  uint8_t                   rxcount;                                        \
  bool                      rx_seen;                                        \
  bool                      rx_burst;                                       \
  bool                      rx_idle;                                        \
  bool                      tx_pending

/**
 * @brief   Determines the state of the RX FIFO using non-destructive USR.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The RX FIFO state.
 * @retval false        if RX FIFO is not empty
 * @retval true         if RX FIFO is empty
 *
 * @notapi
 */
#define sio_lld_is_rx_empty(siop)                                           \
  (((siop)->uart->USR & UART_USR_RFNE) == 0U)

/**
 * @brief   Determines the state of the TX FIFO using non-destructive USR.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The TX FIFO state.
 * @retval false        if TX FIFO is not full
 * @retval true         if TX FIFO is full
 *
 * @notapi
 */
#define sio_lld_is_tx_full(siop)                                            \
  (((siop)->uart->USR & UART_USR_TFNF) == 0U)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if UM32_SIO_USE_UART1 && !defined(__DOXYGEN__)
extern SIODriver SIOD1;
#endif

#if UM32_SIO_USE_UART2 && !defined(__DOXYGEN__)
extern SIODriver SIOD2;
#endif

#if UM32_SIO_USE_UART3 && !defined(__DOXYGEN__)
extern SIODriver SIOD3;
#endif

#if UM32_SIO_USE_UART4 && !defined(__DOXYGEN__)
extern SIODriver SIOD4;
#endif

#if UM32_SIO_USE_UART5 && !defined(__DOXYGEN__)
extern SIODriver SIOD5;
#endif

#if UM32_SIO_USE_UART6 && !defined(__DOXYGEN__)
extern SIODriver SIOD6;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  bool sio_lld_has_rx_errors(SIODriver *siop);
  bool sio_lld_is_rx_idle(SIODriver *siop);
  bool sio_lld_is_tx_ongoing(SIODriver *siop);
  void sio_lld_init(void);
  msg_t sio_lld_start(SIODriver *siop);
  void sio_lld_stop(SIODriver *siop);
  const SIOConfig *sio_lld_setcfg(SIODriver *siop, const SIOConfig *config);
  const hal_sio_config_t *sio_lld_selcfg(SIODriver *siop,
                                         unsigned cfgnum);
  void sio_lld_update_enable_flags(SIODriver *siop);
  sioevents_t sio_lld_get_and_clear_errors(SIODriver *siop);
  sioevents_t sio_lld_get_and_clear_events(SIODriver *siop,
                                           sioevents_t events);
  sioevents_t sio_lld_get_events(SIODriver *siop);
  size_t sio_lld_read(SIODriver *siop, uint8_t *buffer, size_t n);
  size_t sio_lld_write(SIODriver *siop, const uint8_t *buffer, size_t n);
  msg_t sio_lld_get(SIODriver *siop);
  void sio_lld_put(SIODriver *siop, uint_fast16_t data);
  msg_t sio_lld_control(SIODriver *siop, unsigned int operation, void *arg);
  void sio_lld_serve_interrupt(SIODriver *siop);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_SIO == TRUE */

#endif /* HAL_SIO_LLD_H */

/** @} */
