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
 * @file    SPIv1/hal_i2s_lld.c
 * @brief   CH32 I2S subsystem low level driver source.
 *
 * @addtogroup I2S
 * @{
 */

#include "hal.h"

#if HAL_USE_I2S || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/* Bits of I2S_CFGR that belong to the driver, ignored in configurations.*/
#define I2S_CFGR_DRIVER_MASK                (SPI_I2S_CFGR_I2SMOD |          \
                                             SPI_I2S_CFGR_I2SE   |          \
                                             SPI_I2S_CFGR_I2SCFG)

#if !CH32_I2S_IS_MASTER(CH32_I2S_SPI2_MODE)
#if CH32_I2S_TX_ENABLED(CH32_I2S_SPI2_MODE)
#define CH32_I2S2_CFGR_CFG                  0U
#endif
#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI2_MODE)
#define CH32_I2S2_CFGR_CFG                  (1U << SPI_I2S_CFGR_I2SCFG_Pos)
#endif
#else
#if CH32_I2S_TX_ENABLED(CH32_I2S_SPI2_MODE)
#define CH32_I2S2_CFGR_CFG                  (2U << SPI_I2S_CFGR_I2SCFG_Pos)
#endif
#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI2_MODE)
#define CH32_I2S2_CFGR_CFG                  ((2U << SPI_I2S_CFGR_I2SCFG_Pos) |\
                                             (1U << SPI_I2S_CFGR_I2SCFG_Pos))
#endif
#endif

#if !CH32_I2S_IS_MASTER(CH32_I2S_SPI3_MODE)
#if CH32_I2S_TX_ENABLED(CH32_I2S_SPI3_MODE)
#define CH32_I2S3_CFGR_CFG                  0U
#endif
#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI3_MODE)
#define CH32_I2S3_CFGR_CFG                  (1U << SPI_I2S_CFGR_I2SCFG_Pos)
#endif
#else
#if CH32_I2S_TX_ENABLED(CH32_I2S_SPI3_MODE)
#define CH32_I2S3_CFGR_CFG                  (2U << SPI_I2S_CFGR_I2SCFG_Pos)
#endif
#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI3_MODE)
#define CH32_I2S3_CFGR_CFG                  ((2U << SPI_I2S_CFGR_I2SCFG_Pos) |\
                                             (1U << SPI_I2S_CFGR_I2SCFG_Pos))
#endif
#endif

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if CH32_I2S_USE_SPI2 || defined(__DOXYGEN__)
I2SDriver I2SD2;
#endif

#if CH32_I2S_USE_SPI3 || defined(__DOXYGEN__)
I2SDriver I2SD3;
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static void i2s_lld_disable_exchange(I2SDriver *i2sp) {

  if (i2sp->dmatx != NULL) {
    dmaStreamDisable(i2sp->dmatx);
  }
  if (i2sp->dmarx != NULL) {
    dmaStreamDisable(i2sp->dmarx);
  }

  i2sp->spi->I2S_CFGR &= (uint16_t)~SPI_I2S_CFGR_I2SE;
}

/**
 * @brief   Number of half words moved by the DMA for a buffer.
 * @note    Samples of 24 and 32 bits take two half words each.
 */
static size_t i2s_transfer_size(const I2SConfig *config) {

  if ((config->i2scfgr & SPI_I2S_CFGR_DATLEN) != 0U) {
    return config->size * 2U;
  }

  return config->size;
}

/**
 * @brief   Writes the configuration registers.
 * @pre     The unit is not enabled.
 */
static void i2s_lld_configure(I2SDriver *i2sp, const I2SConfig *config) {
  uint32_t cfgr = (uint32_t)config->i2scfgr & ~I2S_CFGR_DRIVER_MASK;

  /* Samples of 24 and 32 bits need 32 bits channels, not all the devices
     do this without the bit.*/
  if ((cfgr & SPI_I2S_CFGR_DATLEN) != 0U) {
    cfgr |= SPI_I2S_CFGR_CHLEN;
  }

  i2sp->spi->I2SPR    = (uint16_t)config->i2spr;
  i2sp->spi->I2S_CFGR = (uint16_t)(cfgr | i2sp->cfg | SPI_I2S_CFGR_I2SMOD);
}

/**
 * @brief   Resets the unit and writes all its registers.
 * @note    The reset also drops the half words left in the data register,
 *          with one of them the next exchange would not start with the first
 *          sample.
 * @pre     The clock of the unit is enabled.
 */
static void i2s_lld_setup(I2SDriver *i2sp, const I2SConfig *config) {

#if CH32_I2S_USE_SPI2
  if (&I2SD2 == i2sp) {
    rccResetSPI2();
  }
#endif
#if CH32_I2S_USE_SPI3
  if (&I2SD3 == i2sp) {
    rccResetSPI3();
  }
#endif

  i2sp->spi->CTLR1 = 0U;
  i2sp->spi->CTLR2 = 0U;
  if (i2sp->dmarx != NULL) {
    i2sp->spi->CTLR2 |= SPI_CTLR2_RXDMAEN;
  }
  if (i2sp->dmatx != NULL) {
    i2sp->spi->CTLR2 |= SPI_CTLR2_TXDMAEN;
  }
#if CH32_I2S_HAS_WS_SYNC == TRUE
  /* A slave waits for a frame start on WS, without it the words are not
     aligned when the master is already running.*/
  if ((i2sp->cfg & (2U << SPI_I2S_CFGR_I2SCFG_Pos)) == 0U) {
    i2sp->spi->HSCR = SPI_HSCR_I2S_WS_SYNC;
  }
  else {
    i2sp->spi->HSCR = 0U;
  }
#endif

  i2s_lld_configure(i2sp, config);
}

static const I2SConfig *i2s_validate_config(I2SDriver *i2sp,
                                            const I2SConfig *config) {
  if ((config == NULL) || (config->size == 0U) ||
      (config->size > CH32_DMA_MAX_TRANSFER) ||
      (i2s_transfer_size(config) > CH32_DMA_MAX_TRANSFER)) {
    return NULL;
  }

  /* The largest divider, 511, gives twice the bit rate.*/
  if (((uint32_t)config->i2spr & (SPI_I2SPR_ODD | SPI_I2SPR_I2SDIV)) ==
      (SPI_I2SPR_ODD | SPI_I2SPR_I2SDIV)) {
    return NULL;
  }

#if CH32_I2S_USE_SPI2
  if (&I2SD2 == i2sp) {
#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI2_MODE)
    if (config->rx_buffer == NULL) {
      return NULL;
    }
#endif
#if CH32_I2S_TX_ENABLED(CH32_I2S_SPI2_MODE)
    if (config->tx_buffer == NULL) {
      return NULL;
    }
#endif
  }
#endif

#if CH32_I2S_USE_SPI3
  if (&I2SD3 == i2sp) {
#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI3_MODE)
    if (config->rx_buffer == NULL) {
      return NULL;
    }
#endif
#if CH32_I2S_TX_ENABLED(CH32_I2S_SPI3_MODE)
    if (config->tx_buffer == NULL) {
      return NULL;
    }
#endif
  }
#endif

  return config;
}

#if (CH32_I2S_USE_SPI2 && CH32_I2S_RX_ENABLED(CH32_I2S_SPI2_MODE)) ||       \
    (CH32_I2S_USE_SPI3 && CH32_I2S_RX_ENABLED(CH32_I2S_SPI3_MODE)) ||       \
    defined(__DOXYGEN__)
static void i2s_lld_serve_rx_interrupt(I2SDriver *i2sp, uint32_t flags) {

  if ((flags & CH32_DMA_ISR_TEIF) != 0U) {
#if defined(CH32_I2S_DMA_ERROR_HOOK)
    CH32_I2S_DMA_ERROR_HOOK(i2sp);
#endif
    _i2s_isr_error_code(i2sp, I2S_ERR_DMAFAILURE);
  }
  else {
    if ((flags & CH32_DMA_ISR_HTIF) != 0U) {
      _i2s_isr_half_code(i2sp);
    }
    if ((flags & CH32_DMA_ISR_TCIF) != 0U) {
      _i2s_isr_full_code(i2sp);
    }
  }
}
#endif

#if (CH32_I2S_USE_SPI2 && CH32_I2S_TX_ENABLED(CH32_I2S_SPI2_MODE)) ||       \
    (CH32_I2S_USE_SPI3 && CH32_I2S_TX_ENABLED(CH32_I2S_SPI3_MODE)) ||       \
    defined(__DOXYGEN__)
static void i2s_lld_serve_tx_interrupt(I2SDriver *i2sp, uint32_t flags) {

  if ((flags & CH32_DMA_ISR_TEIF) != 0U) {
#if defined(CH32_I2S_DMA_ERROR_HOOK)
    CH32_I2S_DMA_ERROR_HOOK(i2sp);
#endif
    _i2s_isr_error_code(i2sp, I2S_ERR_DMAFAILURE);
  }
  else {
    if ((flags & CH32_DMA_ISR_HTIF) != 0U) {
      _i2s_isr_half_code(i2sp);
    }
    if ((flags & CH32_DMA_ISR_TCIF) != 0U) {
      _i2s_isr_full_code(i2sp);
    }
  }
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level I2S driver initialization.
 *
 * @notapi
 */
void i2s_lld_init(void) {

#if CH32_I2S_USE_SPI2
  i2sObjectInit(&I2SD2);
  I2SD2.spi   = SPI2;
  I2SD2.cfg   = CH32_I2S2_CFGR_CFG;
  I2SD2.dmarx = NULL;
  I2SD2.dmatx = NULL;
#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI2_MODE)
  I2SD2.rxdmamode = CH32_DMA_CR_PL(CH32_I2S_SPI2_DMA_PRIORITY) |
                    CH32_DMA_CR_PSIZE_HWORD |
                    CH32_DMA_CR_MSIZE_HWORD |
                    CH32_DMA_CR_DIR_P2M |
                    CH32_DMA_CR_MINC |
                    CH32_DMA_CR_CIRC |
                    CH32_DMA_CR_HTIE |
                    CH32_DMA_CR_TCIE |
                    CH32_DMA_CR_TEIE;
#else
  I2SD2.rxdmamode = 0U;
#endif
#if CH32_I2S_TX_ENABLED(CH32_I2S_SPI2_MODE)
  I2SD2.txdmamode = CH32_DMA_CR_PL(CH32_I2S_SPI2_DMA_PRIORITY) |
                    CH32_DMA_CR_PSIZE_HWORD |
                    CH32_DMA_CR_MSIZE_HWORD |
                    CH32_DMA_CR_DIR_M2P |
                    CH32_DMA_CR_MINC |
                    CH32_DMA_CR_CIRC |
                    CH32_DMA_CR_HTIE |
                    CH32_DMA_CR_TCIE |
                    CH32_DMA_CR_TEIE;
#else
  I2SD2.txdmamode = 0U;
#endif
#endif

#if CH32_I2S_USE_SPI3
  i2sObjectInit(&I2SD3);
  I2SD3.spi   = SPI3;
  I2SD3.cfg   = CH32_I2S3_CFGR_CFG;
  I2SD3.dmarx = NULL;
  I2SD3.dmatx = NULL;
#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI3_MODE)
  I2SD3.rxdmamode = CH32_DMA_CR_PL(CH32_I2S_SPI3_DMA_PRIORITY) |
                    CH32_DMA_CR_PSIZE_HWORD |
                    CH32_DMA_CR_MSIZE_HWORD |
                    CH32_DMA_CR_DIR_P2M |
                    CH32_DMA_CR_MINC |
                    CH32_DMA_CR_CIRC |
                    CH32_DMA_CR_HTIE |
                    CH32_DMA_CR_TCIE |
                    CH32_DMA_CR_TEIE;
#else
  I2SD3.rxdmamode = 0U;
#endif
#if CH32_I2S_TX_ENABLED(CH32_I2S_SPI3_MODE)
  I2SD3.txdmamode = CH32_DMA_CR_PL(CH32_I2S_SPI3_DMA_PRIORITY) |
                    CH32_DMA_CR_PSIZE_HWORD |
                    CH32_DMA_CR_MSIZE_HWORD |
                    CH32_DMA_CR_DIR_M2P |
                    CH32_DMA_CR_MINC |
                    CH32_DMA_CR_CIRC |
                    CH32_DMA_CR_HTIE |
                    CH32_DMA_CR_TCIE |
                    CH32_DMA_CR_TEIE;
#else
  I2SD3.txdmamode = 0U;
#endif
#endif
}

/**
 * @brief   I2S configuration.
 *
 * @param[in] i2sp      pointer to the @p I2SDriver object
 * @param[in] config    pointer to the @p I2SConfig structure
 * @return              The configuration pointer, @p NULL if not valid.
 *
 * @notapi
 */
const I2SConfig *i2s_lld_setcfg(I2SDriver *i2sp, const I2SConfig *config) {

  config = i2s_validate_config(i2sp, config);

  /* Live reconfiguration, no exchange is active in this state.*/
  if ((config != NULL) && (i2sp->state == HAL_DRV_STATE_READY)) {
    i2s_lld_configure(i2sp, config);
  }

  return config;
}

/**
 * @brief   Selects one of the pre-defined I2S configurations.
 * @note    There are none, a configuration needs the buffers.
 *
 * @param[in] i2sp      pointer to the @p I2SDriver object
 * @param[in] cfgnum    driver configuration number
 * @return              Always @p NULL.
 *
 * @notapi
 */
const I2SConfig *i2s_lld_selcfg(I2SDriver *i2sp, unsigned cfgnum) {
  (void)i2sp;
  (void)cfgnum;

  return NULL;
}

/**
 * @brief   Configures and activates the I2S peripheral.
 *
 * @param[in] i2sp      pointer to the @p I2SDriver object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t i2s_lld_start(I2SDriver *i2sp) {
  const I2SConfig *config = (const I2SConfig *)i2sp->config;

  if (false) {
  }
#if CH32_I2S_USE_SPI2
  else if (&I2SD2 == i2sp) {
    if (ch32_i2s_clock_enable(2U)) {
      return HAL_RET_HW_FAILURE;
    }
    rccEnableSPI2(true);
#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI2_MODE)
    i2sp->dmarx = dmaStreamAlloc(CH32_SPI2_RX_DMA_STREAM,
                                 CH32_IRQ_SPI2_PRIORITY,
                                 (ch32_dmaisr_t)i2s_lld_serve_rx_interrupt,
                                 (void *)i2sp);
    if (i2sp->dmarx == NULL) {
      rccDisableSPI2();
      ch32_i2s_clock_disable(2U);
      return HAL_RET_NO_RESOURCE;
    }
#endif
#if CH32_I2S_TX_ENABLED(CH32_I2S_SPI2_MODE)
    i2sp->dmatx = dmaStreamAlloc(CH32_SPI2_TX_DMA_STREAM,
                                 CH32_IRQ_SPI2_PRIORITY,
                                 (ch32_dmaisr_t)i2s_lld_serve_tx_interrupt,
                                 (void *)i2sp);
    if (i2sp->dmatx == NULL) {
      if (i2sp->dmarx != NULL) {
        dmaStreamFree(i2sp->dmarx);
        i2sp->dmarx = NULL;
      }
      rccDisableSPI2();
      ch32_i2s_clock_disable(2U);
      return HAL_RET_NO_RESOURCE;
    }
#endif
  }
#endif
#if CH32_I2S_USE_SPI3
  else if (&I2SD3 == i2sp) {
    if (ch32_i2s_clock_enable(3U)) {
      return HAL_RET_HW_FAILURE;
    }
    rccEnableSPI3(true);
#if CH32_I2S_RX_ENABLED(CH32_I2S_SPI3_MODE)
    i2sp->dmarx = dmaStreamAlloc(CH32_SPI3_RX_DMA_STREAM,
                                 CH32_IRQ_SPI3_PRIORITY,
                                 (ch32_dmaisr_t)i2s_lld_serve_rx_interrupt,
                                 (void *)i2sp);
    if (i2sp->dmarx == NULL) {
      rccDisableSPI3();
      ch32_i2s_clock_disable(3U);
      return HAL_RET_NO_RESOURCE;
    }
#endif
#if CH32_I2S_TX_ENABLED(CH32_I2S_SPI3_MODE)
    i2sp->dmatx = dmaStreamAlloc(CH32_SPI3_TX_DMA_STREAM,
                                 CH32_IRQ_SPI3_PRIORITY,
                                 (ch32_dmaisr_t)i2s_lld_serve_tx_interrupt,
                                 (void *)i2sp);
    if (i2sp->dmatx == NULL) {
      if (i2sp->dmarx != NULL) {
        dmaStreamFree(i2sp->dmarx);
        i2sp->dmarx = NULL;
      }
      rccDisableSPI3();
      ch32_i2s_clock_disable(3U);
      return HAL_RET_NO_RESOURCE;
    }
#endif
  }
#endif
  else {
    return HAL_RET_CONFIG_ERROR;
  }

  i2s_lld_setup(i2sp, config);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the I2S peripheral.
 *
 * @param[in] i2sp      pointer to the @p I2SDriver object
 *
 * @notapi
 */
void i2s_lld_stop(I2SDriver *i2sp) {

  if (i2sp->state == HAL_DRV_STATE_STOPPING) {
    i2sp->spi->CTLR2 = 0U;
    i2sp->spi->I2S_CFGR &= (uint16_t)~SPI_I2S_CFGR_I2SE;

    if (i2sp->dmarx != NULL) {
      dmaStreamFree(i2sp->dmarx);
      i2sp->dmarx = NULL;
    }
    if (i2sp->dmatx != NULL) {
      dmaStreamFree(i2sp->dmatx);
      i2sp->dmatx = NULL;
    }

    if (false) {
    }
#if CH32_I2S_USE_SPI2
    else if (&I2SD2 == i2sp) {
      rccDisableSPI2();
      ch32_i2s_clock_disable(2U);
    }
#endif
#if CH32_I2S_USE_SPI3
    else if (&I2SD3 == i2sp) {
      rccDisableSPI3();
      ch32_i2s_clock_disable(3U);
    }
#endif
    else {
      chDbgAssert(false, "invalid I2S instance");
    }
  }
}

/**
 * @brief   Starts a continuous exchange on the configured buffer.
 *
 * @param[in] i2sp      pointer to the @p I2SDriver object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t i2s_lld_start_exchange(I2SDriver *i2sp) {
  const I2SConfig *config = (const I2SConfig *)i2sp->config;
  size_t size = i2s_transfer_size(config);

  if (i2sp->dmarx != NULL) {
    dmaStreamSetMode(i2sp->dmarx, i2sp->rxdmamode);
    dmaStreamSetPeripheral(i2sp->dmarx, &i2sp->spi->DATAR);
    dmaStreamSetMemory0(i2sp->dmarx, config->rx_buffer);
    dmaStreamSetTransactionSize(i2sp->dmarx, size);
    dmaStreamEnable(i2sp->dmarx);
  }

  if (i2sp->dmatx != NULL) {
    dmaStreamSetMode(i2sp->dmatx, i2sp->txdmamode);
    dmaStreamSetPeripheral(i2sp->dmatx, &i2sp->spi->DATAR);
    dmaStreamSetMemory0(i2sp->dmatx, (void *)config->tx_buffer);
    dmaStreamSetTransactionSize(i2sp->dmatx, size);
    dmaStreamEnable(i2sp->dmatx);
  }

  i2sp->spi->I2S_CFGR |= SPI_I2S_CFGR_I2SE;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Stops the ongoing exchange.
 *
 * @param[in] i2sp      pointer to the @p I2SDriver object
 *
 * @notapi
 */
void i2s_lld_stop_exchange(I2SDriver *i2sp) {

  i2s_lld_disable_exchange(i2sp);
  i2s_lld_setup(i2sp, (const I2SConfig *)i2sp->config);
}

#endif /* HAL_USE_I2S */

/** @} */
