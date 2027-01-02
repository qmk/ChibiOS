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
 * @file    SPIv1/hal_spi_lld.h
 * @brief   CH32 SPI subsystem low level driver header.
 *
 * @addtogroup SPI
 * @{
 */

#ifndef HAL_SPI_LLD_H
#define HAL_SPI_LLD_H

#if HAL_USE_SPI || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @brief   Circular mode support flag.
 */
#define SPI_SUPPORTS_CIRCULAR               TRUE

/**
 * @brief   Slave mode support flag.
 */
#define SPI_SUPPORTS_SLAVE_MODE             TRUE

/**
 * @name    SPI CS modes
 * @{
 */
/**
 * @brief       Selection by PAL line identifier.
 */
#define CH32_SPI_SELECT_MODE_LINE           0

/**
 * @brief       Selection by PAL port and pad number.
 */
#define CH32_SPI_SELECT_MODE_PAD            1
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   SPI1 driver enable switch.
 * @details If set to @p TRUE the support for SPI1 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SPI_USE_SPI1) || defined(__DOXYGEN__)
#define CH32_SPI_USE_SPI1                   FALSE
#endif

/**
 * @brief   SPI2 driver enable switch.
 * @details If set to @p TRUE the support for SPI2 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SPI_USE_SPI2) || defined(__DOXYGEN__)
#define CH32_SPI_USE_SPI2                   FALSE
#endif

/**
 * @brief   SPI3 driver enable switch.
 * @details If set to @p TRUE the support for SPI3 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_SPI_USE_SPI3) || defined(__DOXYGEN__)
#define CH32_SPI_USE_SPI3                   FALSE
#endif

/**
 * @brief   Handling method for SPI CS line.
 */
#if !defined(CH32_SPI_SELECT_MODE) || defined(__DOXYGEN__)
#define CH32_SPI_SELECT_MODE                CH32_SPI_SELECT_MODE_LINE
#endif

/**
 * @brief   Filler pattern used when there is nothing to transmit.
 */
#if !defined(CH32_SPI_FILLER_PATTERN) || defined(__DOXYGEN__)
#define CH32_SPI_FILLER_PATTERN             0xFFFFFFFFU
#endif

/**
 * @brief   SPI1 interrupt priority level setting.
 */
#if !defined(CH32_IRQ_SPI1_PRIORITY) || defined(__DOXYGEN__)
#define CH32_IRQ_SPI1_PRIORITY              6
#endif

/**
 * @brief   SPI2 interrupt priority level setting.
 */
#if !defined(CH32_IRQ_SPI2_PRIORITY) || defined(__DOXYGEN__)
#define CH32_IRQ_SPI2_PRIORITY              6
#endif

/**
 * @brief   SPI3 interrupt priority level setting.
 */
#if !defined(CH32_IRQ_SPI3_PRIORITY) || defined(__DOXYGEN__)
#define CH32_IRQ_SPI3_PRIORITY              6
#endif

/**
 * @brief   SPI1 DMA priority (0..3|lowest..highest).
 * @note    The priority level is used for both the TX and RX DMA streams but
 *          because of the streams ordering the RX stream has always priority
 *          over the TX stream.
 */
#if !defined(CH32_SPI_SPI1_DMA_PRIORITY) || defined(__DOXYGEN__)
#define CH32_SPI_SPI1_DMA_PRIORITY          1
#endif

/**
 * @brief   SPI2 DMA priority (0..3|lowest..highest).
 * @note    The priority level is used for both the TX and RX DMA streams but
 *          because of the streams ordering the RX stream has always priority
 *          over the TX stream.
 */
#if !defined(CH32_SPI_SPI2_DMA_PRIORITY) || defined(__DOXYGEN__)
#define CH32_SPI_SPI2_DMA_PRIORITY          1
#endif

/**
 * @brief   SPI3 DMA priority (0..3|lowest..highest).
 * @note    The priority level is used for both the TX and RX DMA streams but
 *          because of the streams ordering the RX stream has always priority
 *          over the TX stream.
 */
#if !defined(CH32_SPI_SPI3_DMA_PRIORITY) || defined(__DOXYGEN__)
#define CH32_SPI_SPI3_DMA_PRIORITY          1
#endif

/**
 * @brief   SPI DMA error hook.
 */
#if !defined(CH32_SPI_DMA_ERROR_HOOK) || defined(__DOXYGEN__)
#define CH32_SPI_DMA_ERROR_HOOK(spip)       chSysHalt("DMA failure")
#endif

/**
 * @brief   Default PAL port for Chip Select line.
 */
#if !defined(CH32_SPI_DEFAULT_PORT) || defined(__DOXYGEN__)
#define CH32_SPI_DEFAULT_PORT               GPIOA
#endif

/**
 * @brief   Default PAL pad for Chip Select line.
 */
#if !defined(CH32_SPI_DEFAULT_PAD) || defined(__DOXYGEN__)
#define CH32_SPI_DEFAULT_PAD                0U
#endif

/**
 * @brief   CTLR1 setting for default SPI configuration, clock divided by 128.
 */
#if !defined(CH32_SPI_DEFAULT_CTLR1) || defined(__DOXYGEN__)
#define CH32_SPI_DEFAULT_CTLR1              (6U << SPI_CTLR1_BR_Pos)
#endif

/**
 * @brief   CTLR2 setting for default SPI configuration.
 */
#if !defined(CH32_SPI_DEFAULT_CTLR2) || defined(__DOXYGEN__)
#define CH32_SPI_DEFAULT_CTLR2              0U
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if (CH32_SPI_SELECT_MODE == CH32_SPI_SELECT_MODE_LINE) ||                  \
    defined(__DOXYGEN__)
#define SPI_DEFAULT_CONFIGURATION                                           \
{                                                                           \
  .mode             = 0U,                                                   \
  .ssline           = PAL_LINE(CH32_SPI_DEFAULT_PORT,                       \
                               CH32_SPI_DEFAULT_PAD),                       \
  .ctlr1            = CH32_SPI_DEFAULT_CTLR1,                               \
  .ctlr2            = CH32_SPI_DEFAULT_CTLR2,                               \
  .hscr             = 0U                                                    \
}
#elif CH32_SPI_SELECT_MODE == CH32_SPI_SELECT_MODE_PAD
#define SPI_DEFAULT_CONFIGURATION                                           \
{                                                                           \
  .mode             = 0U,                                                   \
  .ssport           = CH32_SPI_DEFAULT_PORT,                                \
  .sspad            = CH32_SPI_DEFAULT_PAD,                                 \
  .ctlr1            = CH32_SPI_DEFAULT_CTLR1,                               \
  .ctlr2            = CH32_SPI_DEFAULT_CTLR2,                               \
  .hscr             = 0U                                                    \
}
#endif

#if !defined(CH32_HAS_SPI1) || !defined(CH32_HAS_SPI2) ||                   \
    !defined(CH32_HAS_SPI3)
#error "CH32_HAS_SPIx not defined in registry"
#endif

#if CH32_SPI_USE_SPI1 && (CH32_HAS_SPI1 == FALSE)
#error "SPI1 not present in the selected device"
#endif

#if CH32_SPI_USE_SPI2 && (CH32_HAS_SPI2 == FALSE)
#error "SPI2 not present in the selected device"
#endif

#if CH32_SPI_USE_SPI3 && (CH32_HAS_SPI3 == FALSE)
#error "SPI3 not present in the selected device"
#endif

#if (CH32_SPI_SELECT_MODE != CH32_SPI_SELECT_MODE_LINE) &&                  \
    (CH32_SPI_SELECT_MODE != CH32_SPI_SELECT_MODE_PAD)
#error "invalid CH32_SPI_SELECT_MODE value"
#endif

#if HAL_USE_PAL != TRUE
#error "HAL_USE_SPI requires HAL_USE_PAL"
#endif

#if CH32_SPI_USE_SPI1 &&                                                    \
    !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_SPI1_PRIORITY)
#error "Invalid IRQ priority assigned to SPI1"
#endif

#if CH32_SPI_USE_SPI2 &&                                                    \
    !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_SPI2_PRIORITY)
#error "Invalid IRQ priority assigned to SPI2"
#endif

#if CH32_SPI_USE_SPI3 &&                                                    \
    !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_SPI3_PRIORITY)
#error "Invalid IRQ priority assigned to SPI3"
#endif

#if CH32_SPI_USE_SPI1 &&                                                    \
    !CH32_DMA_IS_VALID_PRIORITY(CH32_SPI_SPI1_DMA_PRIORITY)
#error "Invalid DMA priority assigned to SPI1"
#endif

#if CH32_SPI_USE_SPI2 &&                                                    \
    !CH32_DMA_IS_VALID_PRIORITY(CH32_SPI_SPI2_DMA_PRIORITY)
#error "Invalid DMA priority assigned to SPI2"
#endif

#if CH32_SPI_USE_SPI3 &&                                                    \
    !CH32_DMA_IS_VALID_PRIORITY(CH32_SPI_SPI3_DMA_PRIORITY)
#error "Invalid DMA priority assigned to SPI3"
#endif

#if !defined(CH32_DMA_REQUIRED)
#define CH32_DMA_REQUIRED
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the SPI driver structure.
 */
#define spi_lld_driver_fields                                               \
  /* Pointer to the SPIx registers block.*/                                 \
  SPI_TypeDef               *spi;                                           \
  /* Receive DMA stream.*/                                                  \
  const ch32_dma_stream_t  *dmarx;                                          \
  /* Transmit DMA stream.*/                                                 \
  const ch32_dma_stream_t  *dmatx;                                          \
  /* RX DMA mode bit mask.*/                                                \
  uint32_t                  rxdmamode;                                      \
  /* TX DMA mode bit mask.*/                                                \
  uint32_t                  txdmamode;                                      \
  /* Sink for discarded data.*/                                             \
  uint32_t                  rxsink;                                         \
  /* Source for default TX pattern.*/                                       \
  uint32_t                  txsource;                                       \
  /* Timer of the check for lost frames.*/                                  \
  virtual_timer_t           vt;                                             \
  /* Missing frames at the last check, zero if none.*/                      \
  size_t                    missing

/**
 * @brief   Low level fields of the SPI configuration structure.
 */
#if CH32_SPI_SELECT_MODE == CH32_SPI_SELECT_MODE_LINE
#define spi_lld_config_fields                                               \
  /* The chip select line.*/                                                \
  ioline_t                  ssline;                                         \
  /* SPI CTLR1 register initialization data.*/                              \
  uint16_t                  ctlr1;                                          \
  /* SPI CTLR2 register initialization data.*/                              \
  uint16_t                  ctlr2;                                          \
  /* SPI HSCR register initialization data, the high speed read modes are   \
     required when the bit rate is high.*/                                  \
  uint16_t                  hscr
#elif CH32_SPI_SELECT_MODE == CH32_SPI_SELECT_MODE_PAD
#define spi_lld_config_fields                                               \
  /* The chip select port.*/                                                \
  ioportid_t                ssport;                                         \
  /* The chip select pad number.*/                                          \
  uint_fast8_t              sspad;                                          \
  /* SPI CTLR1 register initialization data.*/                              \
  uint16_t                  ctlr1;                                          \
  /* SPI CTLR2 register initialization data.*/                              \
  uint16_t                  ctlr2;                                          \
  /* SPI HSCR register initialization data, the high speed read modes are   \
     required when the bit rate is high.*/                                  \
  uint16_t                  hscr
#endif

#if (CH32_SPI_SELECT_MODE == CH32_SPI_SELECT_MODE_LINE) ||                  \
    defined(__DOXYGEN__)
/**
 * @brief   Asserts the slave select signal and prepares for transfers.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 *
 * @notapi
 */
#define spi_lld_select(spip) do {                                           \
                                                                            \
  palClearLine(__spi_getfield(spip, ssline));                               \
} while (0)

/**
 * @brief   Deasserts the slave select signal.
 * @details The previously selected peripheral is unselected.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 *
 * @notapi
 */
#define spi_lld_unselect(spip) do {                                         \
                                                                            \
  palSetLine(__spi_getfield(spip, ssline));                                 \
} while (0)

#elif CH32_SPI_SELECT_MODE == CH32_SPI_SELECT_MODE_PAD
#define spi_lld_select(spip) do {                                           \
                                                                            \
  palClearPad(__spi_getfield(spip, ssport), __spi_getfield(spip, sspad));   \
} while (0)

#define spi_lld_unselect(spip) do {                                         \
                                                                            \
  palSetPad(__spi_getfield(spip, ssport), __spi_getfield(spip, sspad));     \
} while (0)
#endif

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if CH32_SPI_USE_SPI1 && !defined(__DOXYGEN__)
extern SPIDriver SPID1;
#endif

#if CH32_SPI_USE_SPI2 && !defined(__DOXYGEN__)
extern SPIDriver SPID2;
#endif

#if CH32_SPI_USE_SPI3 && !defined(__DOXYGEN__)
extern SPIDriver SPID3;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void spi_lld_init(void);
  msg_t spi_lld_start(SPIDriver *spip);
  void spi_lld_stop(SPIDriver *spip);
  const hal_spi_config_t *spi_lld_setcfg(SPIDriver *spip,
                                         const SPIConfig *config);
  const hal_spi_config_t *spi_lld_selcfg(SPIDriver *spip,
                                         unsigned cfgnum);
  msg_t spi_lld_ignore(SPIDriver *spip, size_t n);
  msg_t spi_lld_exchange(SPIDriver *spip, size_t n,
                         const void *txbuf, void *rxbuf);
  msg_t spi_lld_send(SPIDriver *spip, size_t n, const void *txbuf);
  msg_t spi_lld_receive(SPIDriver *spip, size_t n, void *rxbuf);
  msg_t spi_lld_stop_transfer(SPIDriver *spip, size_t *sizep);
  uint16_t spi_lld_polled_exchange(SPIDriver *spip, uint16_t frame);
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Module inline functions.                                                  */
/*===========================================================================*/

#endif /* HAL_USE_SPI */

#endif /* HAL_SPI_LLD_H */

/** @} */
