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
 * @brief   WCH CH5xx FIFO UART low level driver.
 * @note    The UART has no shift register empty interrupt. Completion is
 *          checked after FIFO empty, at system tick resolution.
 * @note    With @p SIO_EV_RX_IDLE enabled, observed FIFO activity starts
 *          a virtual timer for 48 bit times rounded up to ticks plus
 *          one tick. The driver infers idle from FIFO activity. A full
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

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    CH5 configuration options
 * @{
 */
/**
 * @brief   SIO driver 0 enable switch.
 * @details If set to @p TRUE the support for UART0 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH5_SIO_USE_UART0) || defined(__DOXYGEN__)
#define CH5_SIO_USE_UART0                   FALSE
#endif

/**
 * @brief   SIO driver 1 enable switch.
 * @details If set to @p TRUE the support for UART1 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH5_SIO_USE_UART1) || defined(__DOXYGEN__)
#define CH5_SIO_USE_UART1                   FALSE
#endif

/**
 * @brief   SIO driver 2 enable switch.
 * @details If set to @p TRUE the support for UART2 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH5_SIO_USE_UART2) || defined(__DOXYGEN__)
#define CH5_SIO_USE_UART2                   FALSE
#endif

/**
 * @brief   SIO driver 3 enable switch.
 * @details If set to @p TRUE the support for UART3 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH5_SIO_USE_UART3) || defined(__DOXYGEN__)
#define CH5_SIO_USE_UART3                   FALSE
#endif

/**
 * @brief   UART interrupt priority level setting.
 * @details The priority is shared by all the UART units.
 * @note    The default is 5.
 */
#if !defined(CH5_IRQ_UART_PRIORITY) || defined(__DOXYGEN__)
#define CH5_IRQ_UART_PRIORITY               5
#endif

/**
 * @brief   HCLK, in Hz, from which the UART fast path is split.
 * @details At this HCLK and above only the FIFO read and the interrupt
 *          service run from SRAM, the rest of the fast path runs from
 *          flash, including the code that wakes the threads and calls the
 *          callback at the end of the interrupt service. Below it the
 *          whole fast path runs from SRAM. Zero keeps the whole fast path
 *          in SRAM at every HCLK.
 * @note    The default is zero unless the platform provides its own.
 */
#if !defined(CH5_SIO_COMPACT_FROM) || defined(__DOXYGEN__)
#define CH5_SIO_COMPACT_FROM                0U
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH5_IRQ_UART_PRIORITY)
#error "invalid CH5_IRQ_UART_PRIORITY"
#endif

#if !CH5_SIO_USE_UART0 && !CH5_SIO_USE_UART1 &&                            \
    !CH5_SIO_USE_UART2 && !CH5_SIO_USE_UART3
#error "SIO enabled without an assigned UART"
#endif

#if !defined(__CHIBIOS_RT__)
#error "the CH5xx UART SIO driver requires ChibiOS/RT virtual timers"
#endif

/* Checks on allocation of UARTx units.*/
#if CH5_SIO_USE_UART0
#if !CH5_HAS_UART0 || defined(CH5_UART0_IS_USED)
#error "UART0 unavailable"
#endif
#define CH5_UART0_IS_USED
#endif

#if CH5_SIO_USE_UART1
#if !CH5_HAS_UART1 || defined(CH5_UART1_IS_USED)
#error "UART1 unavailable"
#endif
#define CH5_UART1_IS_USED
#endif

#if CH5_SIO_USE_UART2
#if !CH5_HAS_UART2 || defined(CH5_UART2_IS_USED)
#error "UART2 unavailable"
#endif
#define CH5_UART2_IS_USED
#endif

#if CH5_SIO_USE_UART3
#if !CH5_HAS_UART3 || defined(CH5_UART3_IS_USED)
#error "UART3 unavailable"
#endif
#define CH5_UART3_IS_USED
#endif

/**
 * @brief   Default SIO configuration, SIO_DEFAULT_BITRATE-8-N-1.
 */
#define SIO_DEFAULT_CONFIGURATION                                           \
  { .baud = SIO_DEFAULT_BITRATE, .lcr = CH5_UART_LCR_8N1 }

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the SIO configuration structure.
 * @note    LCR bits 5:0 select frame length, stop bits and parity.
 */
#define sio_lld_config_fields                                               \
  uint32_t                  baud;                                           \
  uint32_t                  lcr

/**
 * @brief   Low level fields of the SIO driver structure.
 */
#define sio_lld_driver_fields                                               \
  CH5_UART_TypeDef          *uart;                                          \
  uint32_t                  irq;                                            \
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
 * @brief   Determines the state of the RX FIFO.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The RX FIFO state.
 * @retval false        if RX FIFO is not empty
 * @retval true         if RX FIFO is empty
 *
 * @notapi
 */
#define sio_lld_is_rx_empty(siop)       ((siop)->uart->RFC == 0U)

/**
 * @brief   Determines the state of the TX FIFO.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The TX FIFO state.
 * @retval false        if TX FIFO is not full
 * @retval true         if TX FIFO is full
 *
 * @notapi
 */
#define sio_lld_is_tx_full(siop)        ((siop)->uart->TFC >= 8U)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if CH5_SIO_USE_UART0 && !defined(__DOXYGEN__)
extern SIODriver SIOD0;
#endif

#if CH5_SIO_USE_UART1 && !defined(__DOXYGEN__)
extern SIODriver SIOD1;
#endif

#if CH5_SIO_USE_UART2 && !defined(__DOXYGEN__)
extern SIODriver SIOD2;
#endif

#if CH5_SIO_USE_UART3 && !defined(__DOXYGEN__)
extern SIODriver SIOD3;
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
  sioevents_t sio_lld_get_and_clear_events(SIODriver *siop, sioevents_t events);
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
