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
 * @file    DMAv1/ch32_dma.h
 * @brief   DMA helper driver header.
 * @note    The channels are named "streams" as in the other ports having a DMA
 *          helper driver.
 *
 * @addtogroup CH32_DMA
 * @{
 */

#ifndef CH32_DMA_H
#define CH32_DMA_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @brief   Maximum number of transfers in a single operation.
 */
#define CH32_DMA_MAX_TRANSFER       65535

/**
 * @brief   Total number of DMA streams.
 * @details This is the total number of streams among all the DMA units.
 */
#define CH32_DMA_STREAMS            (CH32_DMA1_NUM_CHANNELS +               \
                                     CH32_DMA2_NUM_CHANNELS)

/**
 * @brief   Mask of the ISR bits passed to the DMA callback functions.
 */
#define CH32_DMA_ISR_MASK           0x0E

/**
 * @brief   Checks if a DMA priority is within the valid range.
 * @param[in] prio      DMA priority
 *
 * @retval              The check result.
 * @retval false        invalid DMA priority.
 * @retval true         correct DMA priority.
 */
#define CH32_DMA_IS_VALID_PRIORITY(prio) (((prio) >= 0U) && ((prio) <= 3U))

/**
 * @brief   Checks if a DMA stream id is within the valid range.
 *
 * @param[in] id        DMA stream id
 * @retval              The check result.
 * @retval false        invalid DMA channel.
 * @retval true         correct DMA channel.
 */
#define CH32_DMA_IS_VALID_STREAM(id) (((id) >= 0U) &&                       \
                                       ((id) < CH32_DMA_STREAMS))

/**
 * @brief   Returns an unique numeric identifier for a DMA stream.
 *
 * @param[in] dma       the DMA unit number
 * @param[in] stream    the stream number
 * @return              An unique numeric stream identifier.
 */
#define CH32_DMA_STREAM_ID(dma, stream)                                     \
  ((((dma) - 1) * CH32_DMA1_NUM_CHANNELS) + ((stream) - 1))

/**
 * @brief   Returns a DMA stream identifier mask.
 *
 *
 * @param[in] dma       the DMA unit number
 * @param[in] stream    the stream number
 * @return              A DMA stream identifier mask.
 */
#define CH32_DMA_STREAM_ID_MSK(dma, stream)                                 \
  (1U << CH32_DMA_STREAM_ID(dma, stream))

/**
 * @brief   Checks if a DMA stream unique identifier belongs to a mask.
 *
 * @param[in] id        the stream numeric identifier
 * @param[in] mask      the stream numeric identifiers mask
 *
 * @retval              The check result.
 * @retval false        id does not belong to the mask.
 * @retval true         id belongs to the mask.
 */
#define CH32_DMA_IS_VALID_ID(id, mask) (((1U << (id)) & (mask)))

/**
 * @name    DMA streams identifiers
 * @{
 */
/**
 * @brief   Returns a pointer to a ch32_dma_stream_t structure.
 *
 * @param[in] id        the stream numeric identifier
 * @return              A pointer to the ch32_dma_stream_t constant structure
 *                      associated to the DMA stream.
 */
#define CH32_DMA_STREAM(id)         (&_ch32_dma_streams[id])

#define CH32_DMA1_STREAM1           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 1))
#define CH32_DMA1_STREAM2           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 2))
#define CH32_DMA1_STREAM3           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 3))
#define CH32_DMA1_STREAM4           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 4))
#define CH32_DMA1_STREAM5           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 5))
#define CH32_DMA1_STREAM6           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 6))
#define CH32_DMA1_STREAM7           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 7))
#if (CH32_DMA1_NUM_CHANNELS >= 8) || defined(__DOXYGEN__)
#define CH32_DMA1_STREAM8           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 8))
#endif
#if (CH32_DMA1_NUM_CHANNELS >= 9) || defined(__DOXYGEN__)
#define CH32_DMA1_STREAM9           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 9))
#endif
#if (CH32_DMA1_NUM_CHANNELS >= 10) || defined(__DOXYGEN__)
#define CH32_DMA1_STREAM10          CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 10))
#endif
#if (CH32_DMA1_NUM_CHANNELS >= 11) || defined(__DOXYGEN__)
#define CH32_DMA1_STREAM11          CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 11))
#endif
#if (CH32_DMA1_NUM_CHANNELS >= 12) || defined(__DOXYGEN__)
#define CH32_DMA1_STREAM12          CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 12))
#endif
#if (CH32_DMA1_NUM_CHANNELS >= 13) || defined(__DOXYGEN__)
#define CH32_DMA1_STREAM13          CH32_DMA_STREAM(CH32_DMA_STREAM_ID(1, 13))
#endif
#if (CH32_DMA2_NUM_CHANNELS > 0) || defined(__DOXYGEN__)
#define CH32_DMA2_STREAM1           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(2, 1))
#define CH32_DMA2_STREAM2           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(2, 2))
#define CH32_DMA2_STREAM3           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(2, 3))
#define CH32_DMA2_STREAM4           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(2, 4))
#define CH32_DMA2_STREAM5           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(2, 5))
#define CH32_DMA2_STREAM6           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(2, 6))
#define CH32_DMA2_STREAM7           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(2, 7))
#endif
#if (CH32_DMA2_NUM_CHANNELS >= 8) || defined(__DOXYGEN__)
#define CH32_DMA2_STREAM8           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(2, 8))
#endif
#if (CH32_DMA2_NUM_CHANNELS >= 9) || defined(__DOXYGEN__)
#define CH32_DMA2_STREAM9           CH32_DMA_STREAM(CH32_DMA_STREAM_ID(2, 9))
#endif
#if (CH32_DMA2_NUM_CHANNELS >= 10) || defined(__DOXYGEN__)
#define CH32_DMA2_STREAM10          CH32_DMA_STREAM(CH32_DMA_STREAM_ID(2, 10))
#endif
#if (CH32_DMA2_NUM_CHANNELS >= 11) || defined(__DOXYGEN__)
#define CH32_DMA2_STREAM11          CH32_DMA_STREAM(CH32_DMA_STREAM_ID(2, 11))
#endif
/** @} */

/**
 * @name    CFGR register constants
 * @note    The 64 bits sizes do not exist on all the devices. On the CH32V407
 *          a 64 bits access to the non-zero wait area of the flash only works
 *          on chips whose fifth digit from the end of the lot number is above
 *          zero.
 * @{
 */
#define CH32_DMA_CFGR_RESET_VALUE   0x00000000U
#define CH32_DMA_CR_EN              DMA_CH_CFGR_EN
#define CH32_DMA_CR_TEIE            DMA_CH_CFGR_TEIE
#define CH32_DMA_CR_HTIE            DMA_CH_CFGR_HTIE
#define CH32_DMA_CR_TCIE            DMA_CH_CFGR_TCIE
#define CH32_DMA_CR_DIR_MASK        (DMA_CH_CFGR_DIR | DMA_CH_CFGR_MEM2MEM)
#define CH32_DMA_CR_DIR_P2M         0U
#define CH32_DMA_CR_DIR_M2P         DMA_CH_CFGR_DIR
#define CH32_DMA_CR_DIR_M2M         DMA_CH_CFGR_MEM2MEM
#define CH32_DMA_CR_CIRC            DMA_CH_CFGR_CIRC
#define CH32_DMA_CR_PINC            DMA_CH_CFGR_PINC
#define CH32_DMA_CR_MINC            DMA_CH_CFGR_MINC
#define CH32_DMA_CR_PSIZE_MASK      DMA_CH_CFGR_PSIZE
#define CH32_DMA_CR_PSIZE_BYTE      (0U << DMA_CH_CFGR_PSIZE_Pos)
#define CH32_DMA_CR_PSIZE_HWORD     (1U << DMA_CH_CFGR_PSIZE_Pos)
#define CH32_DMA_CR_PSIZE_WORD      (2U << DMA_CH_CFGR_PSIZE_Pos)
#if defined(DMA_CH_CFGR_PSIZE_Bits64) || defined(__DOXYGEN__)
#define CH32_DMA_CR_PSIZE_DWORD     DMA_CH_CFGR_PSIZE_Bits64
#endif
#define CH32_DMA_CR_MSIZE_MASK      DMA_CH_CFGR_MSIZE
#define CH32_DMA_CR_MSIZE_BYTE      (0U << DMA_CH_CFGR_MSIZE_Pos)
#define CH32_DMA_CR_MSIZE_HWORD     (1U << DMA_CH_CFGR_MSIZE_Pos)
#define CH32_DMA_CR_MSIZE_WORD      (2U << DMA_CH_CFGR_MSIZE_Pos)
#if defined(DMA_CH_CFGR_MSIZE_Bits64) || defined(__DOXYGEN__)
#define CH32_DMA_CR_MSIZE_DWORD     DMA_CH_CFGR_MSIZE_Bits64
#endif
#define CH32_DMA_CR_SIZE_MASK       (CH32_DMA_CR_PSIZE_MASK |               \
                                     CH32_DMA_CR_MSIZE_MASK)
#define CH32_DMA_CR_PL_MASK         DMA_CH_CFGR_PL
#define CH32_DMA_CR_PL(n)           ((n) << DMA_CH_CFGR_PL_Pos)
/** @} */

/**
 * @name    Status flags passed to the ISR callbacks
 * @{
 */
#define CH32_DMA_ISR_TEIF           (1U << 3)
#define CH32_DMA_ISR_HTIF           (1U << 2)
#define CH32_DMA_ISR_TCIF           (1U << 1)
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(CH32_DMA1_NUM_CHANNELS)
#error "CH32_DMA1_NUM_CHANNELS not defined in registry"
#endif

#if !defined(CH32_DMA2_NUM_CHANNELS)
#error "CH32_DMA2_NUM_CHANNELS not defined in registry"
#endif

#if !defined(CH32_DMA_HAS_EXTEM)
#error "CH32_DMA_HAS_EXTEM not defined in registry"
#endif

#if CH32_DMA_HAS_EXTEM == TRUE
#if (CH32_DMA1_NUM_CHANNELS < 7) || (CH32_DMA1_NUM_CHANNELS > 13) ||        \
    ((CH32_DMA2_NUM_CHANNELS != 0) && (CH32_DMA2_NUM_CHANNELS < 7)) ||      \
    (CH32_DMA2_NUM_CHANNELS > 11)
#error "unsupported channels configuration"
#endif
#else
#if (CH32_DMA1_NUM_CHANNELS < 7) || (CH32_DMA1_NUM_CHANNELS > 8) ||         \
    ((CH32_DMA2_NUM_CHANNELS != 0) && (CH32_DMA2_NUM_CHANNELS < 7)) ||      \
    (CH32_DMA2_NUM_CHANNELS > 8)
#error "unsupported channels configuration"
#endif
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Type of a DMA callback.
 * @details Only pending flags whose interrupt sources are enabled are passed.
 *          The callback is not invoked if no enabled source is pending.
 *
 * @param[in] p         parameter for the registered function
 * @param[in] flags     enabled pending ISR flags, aligned to bit zero
 */
typedef void (*ch32_dmaisr_t)(void *p, uint32_t flags);

/**
 * @brief   CH32 DMA stream descriptor structure.
 */
typedef struct {
  volatile const uint32_t *intfr;       /**< @brief Flags register.         */
  volatile uint32_t     *intfcr;        /**< @brief Flags clear register.   */
  DMA_CH_TypeDef        *channel;       /**< @brief Associated DMA channel. */
  uint8_t               shift;          /**< @brief Bit offset in the flags
                                             registers.                     */
  uint8_t               selfindex;      /**< @brief Index to self in array. */
  uint8_t               vector;         /**< @brief Associated IRQ vector.  */
} ch32_dma_stream_t;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @name    Macro Functions
 * @{
 */
/**
 * @brief   Associates a peripheral data register to a DMA stream.
 * @note    This function can be invoked in both ISR or thread context.
 * @pre     The stream must have been allocated using @p dmaStreamAlloc().
 * @post    After use the stream can be released using @p dmaStreamFree().
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 * @param[in] addr      value to be written in the PADDR register
 *
 * @special
 */
#define dmaStreamSetPeripheral(dmastp, addr) {                              \
  (dmastp)->channel->PADDR = (uint32_t)(addr);                              \
}

/**
 * @brief   Associates a memory destination to a DMA stream.
 * @note    This function can be invoked in both ISR or thread context.
 * @pre     The stream must have been allocated using @p dmaStreamAlloc().
 * @post    After use the stream can be released using @p dmaStreamFree().
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 * @param[in] addr      value to be written in the MADDR register
 *
 * @special
 */
#define dmaStreamSetMemory0(dmastp, addr) {                                 \
  (dmastp)->channel->MADDR = (uint32_t)(addr);                              \
}

/**
 * @brief   Sets the number of transfers to be performed.
 * @note    This function can be invoked in both ISR or thread context.
 * @pre     The stream must have been allocated using @p dmaStreamAlloc().
 * @post    After use the stream can be released using @p dmaStreamFree().
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 * @param[in] size      value to be written in the CNTR register
 *
 * @special
 */
#define dmaStreamSetTransactionSize(dmastp, size) {                         \
  (dmastp)->channel->CNTR = (uint32_t)(size);                               \
}

/**
 * @brief   Returns the number of transfers to be performed.
 * @note    This function can be invoked in both ISR or thread context.
 * @pre     The stream must have been allocated using @p dmaStreamAlloc().
 * @post    After use the stream can be released using @p dmaStreamFree().
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 * @return              The number of transfers to be performed.
 *
 * @special
 */
#define dmaStreamGetTransactionSize(dmastp) ((size_t)((dmastp)->channel->CNTR))

/**
 * @brief   Programs the stream mode settings.
 * @note    This function can be invoked in both ISR or thread context.
 * @pre     The stream must have been allocated using @p dmaStreamAlloc().
 * @post    After use the stream can be released using @p dmaStreamFree().
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 * @param[in] mode      value to be written in the CFGR register
 *
 * @special
 */
#define dmaStreamSetMode(dmastp, mode) {                                    \
  (dmastp)->channel->CFGR = (uint32_t)(mode);                               \
}

/**
 * @brief   DMA stream enable.
 * @note    This function can be invoked in both ISR or thread context.
 * @pre     The stream must have been allocated using @p dmaStreamAlloc().
 * @post    After use the stream can be released using @p dmaStreamFree().
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 *
 * @special
 */
#define dmaStreamEnable(dmastp) {                                           \
  (dmastp)->channel->CFGR |= CH32_DMA_CR_EN;                                \
}

/**
 * @brief   DMA stream disable.
 * @details The function disables the specified stream and then clears any
 *          pending interrupt.
 * @note    This function can be invoked in both ISR or thread context.
 * @note    Interrupts enabling flags are set to zero after this call.
 * @pre     The stream must have been allocated using @p dmaStreamAlloc().
 * @post    After use the stream can be released using @p dmaStreamFree().
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 *
 * @special
 */
#define dmaStreamDisable(dmastp) {                                          \
  (dmastp)->channel->CFGR &= ~(CH32_DMA_CR_TCIE | CH32_DMA_CR_HTIE |        \
                               CH32_DMA_CR_TEIE | CH32_DMA_CR_EN);          \
  dmaStreamClearInterrupt(dmastp);                                          \
}

/**
 * @brief   DMA stream interrupt sources clear.
 * @note    This function can be invoked in both ISR or thread context.
 * @pre     The stream must have been allocated using @p dmaStreamAlloc().
 * @post    After use the stream can be released using @p dmaStreamFree().
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 *
 * @special
 */
#define dmaStreamClearInterrupt(dmastp) {                                   \
  *(dmastp)->intfcr = CH32_DMA_ISR_MASK << (dmastp)->shift;                 \
}

/**
 * @brief   Starts a memory to memory operation using the specified stream.
 * @note    The default transfer data mode is "byte to byte" but it can be
 *          changed by specifying extra options in the @p mode parameter.
 * @pre     The stream must have been allocated using @p dmaStreamAlloc().
 * @post    After use the stream can be released using @p dmaStreamFree().
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 * @param[in] mode      value to be written in the CFGR register, this value
 *                      is implicitly ORed with:
 *                      - @p CH32_DMA_CR_MINC
 *                      - @p CH32_DMA_CR_PINC
 *                      - @p CH32_DMA_CR_DIR_M2M
 *                      - @p CH32_DMA_CR_EN
 *                      .
 * @param[in] src       source address
 * @param[in] dst       destination address
 * @param[in] n         number of data units to copy
 */
#define dmaStartMemCopy(dmastp, mode, src, dst, n) {                        \
  dmaStreamSetPeripheral(dmastp, src);                                      \
  dmaStreamSetMemory0(dmastp, dst);                                         \
  dmaStreamSetTransactionSize(dmastp, n);                                   \
  dmaStreamSetMode(dmastp, (mode) |                                         \
                           CH32_DMA_CR_MINC | CH32_DMA_CR_PINC |            \
                           CH32_DMA_CR_DIR_M2M | CH32_DMA_CR_EN);           \
}

/**
 * @brief   Polled wait for DMA transfer end.
 * @pre     The stream must have been allocated using @p dmaStreamAlloc().
 * @post    After use the stream can be released using @p dmaStreamFree().
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 */
#define dmaWaitCompletion(dmastp) {                                         \
  while ((dmastp)->channel->CNTR > 0U)                                      \
    ;                                                                       \
  dmaStreamDisable(dmastp);                                                 \
}
/** @} */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if !defined(__DOXYGEN__)
extern const ch32_dma_stream_t _ch32_dma_streams[CH32_DMA_STREAMS];
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void dmaInit(void);
  const ch32_dma_stream_t *dmaStreamAllocI(uint32_t id,
                                           uint32_t priority,
                                           ch32_dmaisr_t func,
                                           void *param);
  const ch32_dma_stream_t *dmaStreamAlloc(uint32_t id,
                                          uint32_t priority,
                                          ch32_dmaisr_t func,
                                          void *param);
  void dmaStreamFreeI(const ch32_dma_stream_t *dmastp);
  void dmaStreamFree(const ch32_dma_stream_t *dmastp);
  void dmaServeInterrupt(const ch32_dma_stream_t *dmastp);
#ifdef __cplusplus
}
#endif

#endif /* CH32_DMA_H */

/** @} */
