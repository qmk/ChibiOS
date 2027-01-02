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
 * @file    USARTv1/hal_sio_lld.h
 * @brief   WCH SIO subsystem low level driver header.
 * @details Driver for the USART with separate status and data registers,
 *          the model of the STM32F1 one. On this peripheral the error flags
 *          and the idle flag can only be cleared by reading the status
 *          register and then the data register, which also takes the
 *          received frame, if any. The driver does not read the data
 *          register just to clear flags: the flags are copied into a
 *          latch, which is what the events API reports and clears, and
 *          those left in the status register are ignored until the read of
 *          a frame clears them. The exception is an error flag found
 *          without a frame, which is cleared by a dummy read.
 * @note    The peripheral has a one frame receiver and one set of flags:
 *          an idle time or an error on a frame is not seen as a new event
 *          while the flag of the previous one is waiting for a frame to
 *          be read. A frame that completes between the two accesses of
 *          the dummy read mentioned above is lost.
 * @note    The multi buffer (DMA) mode is not supported, the DMAR and DMAT
 *          bits of the configuration are ignored.
 * @note    The idle flag is raised once after each burst and stays set
 *          until a data read. With the synchronization API enabled the
 *          idle state is ended by the interrupt of the next received
 *          frame, as in the other SIO drivers: an idle time that begins
 *          and ends while that interrupt is delayed is not seen.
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
 * @brief   Mask of RX-related errors in the STATR register.
 */
#define SIO_LLD_STATR_RX_ERRORS         (USART_STATR_NE | USART_STATR_FE |  \
                                         USART_STATR_PE | USART_STATR_ORE)

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    CH32 configuration options
 * @{
 */
/**
 * @brief   SIO driver 1 enable switch.
 * @details If set to @p TRUE the support for USART1 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SIO_USE_USART1) || defined(__DOXYGEN__)
#define CH32_SIO_USE_USART1                 FALSE
#endif

/**
 * @brief   SIO driver 2 enable switch.
 * @details If set to @p TRUE the support for USART2 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SIO_USE_USART2) || defined(__DOXYGEN__)
#define CH32_SIO_USE_USART2                 FALSE
#endif

/**
 * @brief   SIO driver 3 enable switch.
 * @details If set to @p TRUE the support for USART3 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SIO_USE_USART3) || defined(__DOXYGEN__)
#define CH32_SIO_USE_USART3                 FALSE
#endif

/**
 * @brief   SIO driver 4 enable switch.
 * @details If set to @p TRUE the support for USART4 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SIO_USE_USART4) || defined(__DOXYGEN__)
#define CH32_SIO_USE_USART4                 FALSE
#endif

/**
 * @brief   SIO driver 5 enable switch.
 * @details If set to @p TRUE the support for USART5 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SIO_USE_USART5) || defined(__DOXYGEN__)
#define CH32_SIO_USE_USART5                 FALSE
#endif

/**
 * @brief   SIO driver 6 enable switch.
 * @details If set to @p TRUE the support for USART6 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SIO_USE_USART6) || defined(__DOXYGEN__)
#define CH32_SIO_USE_USART6                 FALSE
#endif

/**
 * @brief   SIO driver 7 enable switch.
 * @details If set to @p TRUE the support for USART7 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SIO_USE_USART7) || defined(__DOXYGEN__)
#define CH32_SIO_USE_USART7                 FALSE
#endif

/**
 * @brief   SIO driver 8 enable switch.
 * @details If set to @p TRUE the support for USART8 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SIO_USE_USART8) || defined(__DOXYGEN__)
#define CH32_SIO_USE_USART8                 FALSE
#endif

/**
 * @brief   SIO driver 9 enable switch.
 * @details If set to @p TRUE the support for USART9 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SIO_USE_USART9) || defined(__DOXYGEN__)
#define CH32_SIO_USE_USART9                 FALSE
#endif

/**
 * @brief   SIO driver 10 enable switch.
 * @details If set to @p TRUE the support for USART10 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SIO_USE_USART10) || defined(__DOXYGEN__)
#define CH32_SIO_USE_USART10                FALSE
#endif

/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if CH32_SIO_USE_USART1 && !CH32_HAS_USART1
#error "USART1 not present in the selected device"
#endif

#if CH32_SIO_USE_USART2 && !CH32_HAS_USART2
#error "USART2 not present in the selected device"
#endif

#if CH32_SIO_USE_USART3 && !CH32_HAS_USART3
#error "USART3 not present in the selected device"
#endif

#if CH32_SIO_USE_USART4 && !CH32_HAS_USART4
#error "USART4 not present in the selected device"
#endif

#if CH32_SIO_USE_USART5 && !CH32_HAS_USART5
#error "USART5 not present in the selected device"
#endif

#if CH32_SIO_USE_USART6 && !CH32_HAS_USART6
#error "USART6 not present in the selected device"
#endif

#if CH32_SIO_USE_USART7 && !CH32_HAS_USART7
#error "USART7 not present in the selected device"
#endif

#if CH32_SIO_USE_USART8 && !CH32_HAS_USART8
#error "USART8 not present in the selected device"
#endif

#if CH32_SIO_USE_USART9 && !CH32_HAS_USART9
#error "USART9 not present in the selected device"
#endif

#if CH32_SIO_USE_USART10 && !CH32_HAS_USART10
#error "USART10 not present in the selected device"
#endif

#if !CH32_SIO_USE_USART1 && !CH32_SIO_USE_USART2 &&                         \
    !CH32_SIO_USE_USART3 && !CH32_SIO_USE_USART4 &&                         \
    !CH32_SIO_USE_USART5 && !CH32_SIO_USE_USART6 &&                         \
    !CH32_SIO_USE_USART7 && !CH32_SIO_USE_USART8 &&                         \
    !CH32_SIO_USE_USART9 && !CH32_SIO_USE_USART10
#error "SIO driver activated but no USART peripheral assigned"
#endif

#define SIO_DEFAULT_CONFIGURATION                                           \
{                                                                           \
  .baud  = SIO_DEFAULT_BITRATE,                                             \
  .ctlr1 = 0U,                                                              \
  .ctlr2 = 0U,                                                              \
  .ctlr3 = 0U                                                               \
}

/* Checks on allocation of USARTx units.*/
#if CH32_SIO_USE_USART1
#if defined(CH32_USART1_IS_USED)
#error "SIOD1 requires USART1 but it is already used"
#else
#define CH32_USART1_IS_USED
#endif
#endif

#if CH32_SIO_USE_USART2
#if defined(CH32_USART2_IS_USED)
#error "SIOD2 requires USART2 but it is already used"
#else
#define CH32_USART2_IS_USED
#endif
#endif

#if CH32_SIO_USE_USART3
#if defined(CH32_USART3_IS_USED)
#error "SIOD3 requires USART3 but it is already used"
#else
#define CH32_USART3_IS_USED
#endif
#endif

#if CH32_SIO_USE_USART4
#if defined(CH32_USART4_IS_USED)
#error "SIOD4 requires USART4 but it is already used"
#else
#define CH32_USART4_IS_USED
#endif
#endif

#if CH32_SIO_USE_USART5
#if defined(CH32_USART5_IS_USED)
#error "SIOD5 requires USART5 but it is already used"
#else
#define CH32_USART5_IS_USED
#endif
#endif

#if CH32_SIO_USE_USART6
#if defined(CH32_USART6_IS_USED)
#error "SIOD6 requires USART6 but it is already used"
#else
#define CH32_USART6_IS_USED
#endif
#endif

#if CH32_SIO_USE_USART7
#if defined(CH32_USART7_IS_USED)
#error "SIOD7 requires USART7 but it is already used"
#else
#define CH32_USART7_IS_USED
#endif
#endif

#if CH32_SIO_USE_USART8
#if defined(CH32_USART8_IS_USED)
#error "SIOD8 requires USART8 but it is already used"
#else
#define CH32_USART8_IS_USED
#endif
#endif

#if CH32_SIO_USE_USART9
#if defined(CH32_USART9_IS_USED)
#error "SIOD9 requires USART9 but it is already used"
#else
#define CH32_USART9_IS_USED
#endif
#endif

#if CH32_SIO_USE_USART10
#if defined(CH32_USART10_IS_USED)
#error "SIOD10 requires USART10 but it is already used"
#else
#define CH32_USART10_IS_USED
#endif
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the SIO driver structure.
 */
#define sio_lld_driver_fields                                               \
  /* Pointer to the USARTx registers block.*/                               \
  USART_TypeDef             *usart;                                         \
  /* Clock frequency of the USART.*/                                        \
  uint32_t                  clock;                                          \
  /* Interrupt vector number.*/                                             \
  uint32_t                  irq;                                            \
  /* Events taken from the status register and not yet returned.*/          \
  sioevents_t               latched;                                        \
  /* Status flags taken already, to be cleared by a data read.*/            \
  uint32_t                  taken;                                          \
  /* Status flags whose interrupt has been served and is masked until the   \
     flag is cleared.*/                                                     \
  uint32_t                  delivered;                                      \
  /* Events whose last interrupt was served while there was no callback.*/  \
  sioevents_t               unnotified;                                     \
  /* Awaited events taken before their interrupt, waiters to be woken.*/    \
  sioevents_t               wakeups;                                        \
  /* The end of the last transmission has been acknowledged.*/              \
  bool                      txend_acked

/**
 * @brief   Low level fields of the SIO configuration structure.
 * @details Supply the baud rate and framing bits. The driver masks the
 *          enable, interrupt, DMA and oversampling controls in CTLR1..3,
 *          then enables both directions with 16 samples per bit. Route
 *          the signals and configure the pads separately in board code.
 */
#define sio_lld_config_fields                                               \
  /* Desired baud rate.*/                                                   \
  uint32_t                  baud;                                           \
  /* USART CTLR1 register initialization data.*/                            \
  uint32_t                  ctlr1;                                          \
  /* USART CTLR2 register initialization data.*/                            \
  uint32_t                  ctlr2;                                          \
  /* USART CTLR3 register initialization data.*/                            \
  uint32_t                  ctlr3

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
#define sio_lld_is_rx_empty(siop)                                           \
  (bool)(((siop)->usart->STATR & USART_STATR_RXNE) == 0U)

/**
 * @brief   Determines the activity state of the receiver.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The RX activity state.
 * @retval false        if RX is in active state.
 * @retval true         if RX is in idle state.
 *
 * @notapi
 */
#define sio_lld_is_rx_idle(siop)                                            \
  (bool)((((siop)->usart->STATR & ~(siop)->taken &                          \
           USART_STATR_IDLE) != 0U) ||                                      \
         (((siop)->latched & SIO_EV_RX_IDLE) != 0U))

/**
 * @brief   Determines if RX has pending error events to be read and cleared.
 * @note    Only error and protocol errors are handled, data events are not
 *          considered.
 * @note    The status register is read before the latch, here and in
 *          @p sio_lld_is_rx_idle(): code interrupting the evaluation can
 *          move a flag from the former to the latter, not the other way.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The RX error events.
 * @retval false        if RX has no pending events
 * @retval true         if RX has pending events
 *
 * @notapi
 */
#define sio_lld_has_rx_errors(siop)                                         \
  (bool)((((siop)->usart->STATR & ~(siop)->taken &                          \
           (SIO_LLD_STATR_RX_ERRORS | USART_STATR_LBD)) != 0U) ||           \
         (((siop)->latched & (SIO_EV_ALL_ERRORS | SIO_EV_RX_BREAK)) != 0U))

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
#define sio_lld_is_tx_full(siop)                                            \
  (bool)(((siop)->usart->STATR & USART_STATR_TXE) == 0U)

/**
 * @brief   Determines the transmission state.
 *
 * @param[in] siop      pointer to the @p SIODriver object
 * @return              The TX FIFO state.
 * @retval false        if transmission is idle
 * @retval true         if transmission is ongoing
 *
 * @notapi
 */
#define sio_lld_is_tx_ongoing(siop)                                         \
  (bool)(((siop)->usart->STATR & USART_STATR_TC) == 0U)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if (CH32_SIO_USE_USART1 == TRUE) && !defined(__DOXYGEN__)
extern SIODriver SIOD1;
#endif

#if (CH32_SIO_USE_USART2 == TRUE) && !defined(__DOXYGEN__)
extern SIODriver SIOD2;
#endif

#if (CH32_SIO_USE_USART3 == TRUE) && !defined(__DOXYGEN__)
extern SIODriver SIOD3;
#endif

#if (CH32_SIO_USE_USART4 == TRUE) && !defined(__DOXYGEN__)
extern SIODriver SIOD4;
#endif

#if (CH32_SIO_USE_USART5 == TRUE) && !defined(__DOXYGEN__)
extern SIODriver SIOD5;
#endif

#if (CH32_SIO_USE_USART6 == TRUE) && !defined(__DOXYGEN__)
extern SIODriver SIOD6;
#endif

#if (CH32_SIO_USE_USART7 == TRUE) && !defined(__DOXYGEN__)
extern SIODriver SIOD7;
#endif

#if (CH32_SIO_USE_USART8 == TRUE) && !defined(__DOXYGEN__)
extern SIODriver SIOD8;
#endif

#if (CH32_SIO_USE_USART9 == TRUE) && !defined(__DOXYGEN__)
extern SIODriver SIOD9;
#endif

#if (CH32_SIO_USE_USART10 == TRUE) && !defined(__DOXYGEN__)
extern SIODriver SIOD10;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void sio_lld_init(void);
  msg_t  sio_lld_start(SIODriver *siop);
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
