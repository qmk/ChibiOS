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
 * @file    SPIv1/hal_i2s_lld.h
 * @brief   CH32 I2S subsystem low level driver header.
 *
 * @addtogroup I2S
 * @{
 */

#ifndef HAL_I2S_LLD_H
#define HAL_I2S_LLD_H

#if HAL_USE_I2S || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    Static I2S modes
 * @{
 */
#define CH32_I2S_MODE_SLAVE                 0U
#define CH32_I2S_MODE_MASTER                1U
#define CH32_I2S_MODE_RX                    2U
#define CH32_I2S_MODE_TX                    4U
#define CH32_I2S_MODE_RXTX                  (CH32_I2S_MODE_RX |             \
                                             CH32_I2S_MODE_TX)
/** @} */

/**
 * @name    Mode checks
 * @{
 */
#define CH32_I2S_IS_MASTER(mode)                                            \
  (((mode) & CH32_I2S_MODE_MASTER) != 0U)
#define CH32_I2S_RX_ENABLED(mode)                                           \
  (((mode) & CH32_I2S_MODE_RX) != 0U)
#define CH32_I2S_TX_ENABLED(mode)                                           \
  (((mode) & CH32_I2S_MODE_TX) != 0U)
/** @} */

/**
 * @name    I2S error flags
 * @{
 */
#define I2S_NO_ERROR                        0U
#define I2S_ERR_DMAFAILURE                  (1U << 0)
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   I2SD2 driver enable switch.
 * @details If set to @p TRUE the support for I2SD2 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_I2S_USE_SPI2) || defined(__DOXYGEN__)
#define CH32_I2S_USE_SPI2                   FALSE
#endif

/**
 * @brief   I2SD3 driver enable switch.
 * @details If set to @p TRUE the support for I2SD3 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_I2S_USE_SPI3) || defined(__DOXYGEN__)
#define CH32_I2S_USE_SPI3                   FALSE
#endif

/**
 * @brief   I2SD2 mode, master or slave and one direction.
 */
#if !defined(CH32_I2S_SPI2_MODE) || defined(__DOXYGEN__)
#define CH32_I2S_SPI2_MODE                  (CH32_I2S_MODE_MASTER |         \
                                             CH32_I2S_MODE_RX)
#endif

/**
 * @brief   I2SD3 mode, master or slave and one direction.
 */
#if !defined(CH32_I2S_SPI3_MODE) || defined(__DOXYGEN__)
#define CH32_I2S_SPI3_MODE                  (CH32_I2S_MODE_MASTER |         \
                                             CH32_I2S_MODE_RX)
#endif

/**
 * @brief   SPI2 interrupt priority level setting, shared with the SPI driver.
 */
#if !defined(CH32_IRQ_SPI2_PRIORITY) || defined(__DOXYGEN__)
#define CH32_IRQ_SPI2_PRIORITY              6
#endif

/**
 * @brief   SPI3 interrupt priority level setting, shared with the SPI driver.
 */
#if !defined(CH32_IRQ_SPI3_PRIORITY) || defined(__DOXYGEN__)
#define CH32_IRQ_SPI3_PRIORITY              6
#endif

/**
 * @brief   I2SD2 DMA priority (0..3|lowest..highest).
 */
#if !defined(CH32_I2S_SPI2_DMA_PRIORITY) || defined(__DOXYGEN__)
#define CH32_I2S_SPI2_DMA_PRIORITY          1
#endif

/**
 * @brief   I2SD3 DMA priority (0..3|lowest..highest).
 */
#if !defined(CH32_I2S_SPI3_DMA_PRIORITY) || defined(__DOXYGEN__)
#define CH32_I2S_SPI3_DMA_PRIORITY          1
#endif

/**
 * @brief   I2S DMA error hook.
 */
#if !defined(CH32_I2S_DMA_ERROR_HOOK) || defined(__DOXYGEN__)
#define CH32_I2S_DMA_ERROR_HOOK(i2sp)       chSysHalt("DMA failure")
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(CH32_HAS_SPI2) || !defined(CH32_HAS_SPI3)
#error "CH32_HAS_SPIx not defined in registry"
#endif

#if !defined(CH32_I2S_HAS_WS_SYNC)
#error "CH32_I2S_HAS_WS_SYNC not defined in registry"
#endif

#if CH32_I2S_USE_SPI2 && (CH32_HAS_SPI2 == FALSE)
#error "SPI2 not present in the selected device"
#endif

#if CH32_I2S_USE_SPI3 && (CH32_HAS_SPI3 == FALSE)
#error "SPI3 not present in the selected device"
#endif

#if CH32_I2S_USE_SPI2 && (CH32_SPI2_SUPPORTS_I2S != TRUE)
#error "SPI2 does not support I2S mode"
#endif

#if CH32_I2S_USE_SPI3 && (CH32_SPI3_SUPPORTS_I2S != TRUE)
#error "SPI3 does not support I2S mode"
#endif

#if CH32_I2S_USE_SPI2 && (CH32_SPI2_I2S_CLOCK == 0U)
#error "I2S clock source of SPI2 not available"
#endif

#if CH32_I2S_USE_SPI3 && (CH32_SPI3_I2S_CLOCK == 0U)
#error "I2S clock source of SPI3 not available"
#endif

#if CH32_I2S_USE_SPI2 && (CH32_SPI2_I2S_CLOCK > CH32_I2SCLK_MAX)
#error "SPI2 I2S clock exceeding maximum frequency (CH32_I2SCLK_MAX)"
#endif

#if CH32_I2S_USE_SPI3 && (CH32_SPI3_I2S_CLOCK > CH32_I2SCLK_MAX)
#error "SPI3 I2S clock exceeding maximum frequency (CH32_I2SCLK_MAX)"
#endif

#if !CH32_I2S_USE_SPI2 && !CH32_I2S_USE_SPI3
#error "I2S driver activated but no SPI peripheral assigned"
#endif

#if CH32_I2S_USE_SPI2 && !CH32_I2S_RX_ENABLED(CH32_I2S_SPI2_MODE) &&        \
    !CH32_I2S_TX_ENABLED(CH32_I2S_SPI2_MODE)
#error "I2S2 neither RX nor TX enabled"
#endif

#if CH32_I2S_USE_SPI3 && !CH32_I2S_RX_ENABLED(CH32_I2S_SPI3_MODE) &&        \
    !CH32_I2S_TX_ENABLED(CH32_I2S_SPI3_MODE)
#error "I2S3 neither RX nor TX enabled"
#endif

#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI2_MODE) &&                              \
    CH32_I2S_TX_ENABLED(CH32_I2S_SPI2_MODE)
#error "I2S2 RX and TX mode not supported in this driver implementation"
#endif

#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI3_MODE) &&                              \
    CH32_I2S_TX_ENABLED(CH32_I2S_SPI3_MODE)
#error "I2S3 RX and TX mode not supported in this driver implementation"
#endif

#if CH32_I2S_USE_SPI2 &&                                                    \
    !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_SPI2_PRIORITY)
#error "Invalid IRQ priority assigned to SPI2"
#endif

#if CH32_I2S_USE_SPI3 &&                                                    \
    !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_SPI3_PRIORITY)
#error "Invalid IRQ priority assigned to SPI3"
#endif

#if CH32_I2S_USE_SPI2 &&                                                    \
    !CH32_DMA_IS_VALID_PRIORITY(CH32_I2S_SPI2_DMA_PRIORITY)
#error "Invalid DMA priority assigned to SPI2"
#endif

#if CH32_I2S_USE_SPI3 &&                                                    \
    !CH32_DMA_IS_VALID_PRIORITY(CH32_I2S_SPI3_DMA_PRIORITY)
#error "Invalid DMA priority assigned to SPI3"
#endif

#if HAL_USE_SPI && CH32_I2S_USE_SPI2 && CH32_SPI_USE_SPI2
#error "SPI2 is assigned to both the I2S and SPI drivers"
#endif

#if HAL_USE_SPI && CH32_I2S_USE_SPI3 && CH32_SPI_USE_SPI3
#error "SPI3 is assigned to both the I2S and SPI drivers"
#endif

#if !defined(CH32_DMA_REQUIRED)
#define CH32_DMA_REQUIRED
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Type of an I2S error mask.
 */
typedef uint32_t i2serror_t;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the I2S driver structure.
 */
#define i2s_lld_driver_fields                                               \
  /* Pointer to the SPIx registers block.*/                                 \
  SPI_TypeDef               *spi;                                           \
  /* Mode bits of the I2S_CFGR register.*/                                  \
  uint16_t                  cfg;                                            \
  /* Receive DMA channel.*/                                                 \
  const ch32_dma_stream_t   *dmarx;                                         \
  /* Transmit DMA channel.*/                                                \
  const ch32_dma_stream_t   *dmatx;                                         \
  /* RX DMA mode bit mask.*/                                                \
  uint32_t                  rxdmamode;                                      \
  /* TX DMA mode bit mask.*/                                                \
  uint32_t                  txdmamode

/**
 * @brief   Low level fields of the I2S configuration structure.
 */
#define i2s_lld_config_fields                                               \
  /* I2S_CFGR register initialization data, the mode and enable bits belong \
     to the driver.*/                                                       \
  int16_t                   i2scfgr;                                        \
  /* I2SPR register initialization data.*/                                  \
  int16_t                   i2spr

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if CH32_I2S_USE_SPI2 && !defined(__DOXYGEN__)
extern I2SDriver I2SD2;
#endif

#if CH32_I2S_USE_SPI3 && !defined(__DOXYGEN__)
extern I2SDriver I2SD3;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void i2s_lld_init(void);
  msg_t i2s_lld_start(I2SDriver *i2sp);
  void i2s_lld_stop(I2SDriver *i2sp);
  const I2SConfig *i2s_lld_setcfg(I2SDriver *i2sp, const I2SConfig *config);
  const I2SConfig *i2s_lld_selcfg(I2SDriver *i2sp, unsigned cfgnum);
  msg_t i2s_lld_start_exchange(I2SDriver *i2sp);
  void i2s_lld_stop_exchange(I2SDriver *i2sp);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_I2S */

#endif /* HAL_I2S_LLD_H */

/** @} */
