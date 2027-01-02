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
 * @file    SPIv1/hal_spi_lld.c
 * @brief   CH32 SPI subsystem low level driver source.
 *
 * @addtogroup SPI
 * @{
 */

#include "hal.h"

#if HAL_USE_SPI || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @name    Low level status information
 * @{
 */
#define SPI_STS_RXDMA_FAIL          (1U << 8)
#define SPI_STS_TXDMA_FAIL          (1U << 9)
/** @} */

/* Interval of the check for lost frames.*/
#define SPI_CHECK_INTERVAL          TIME_MS2I(2)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/** @brief SPI1 driver identifier.*/
#if CH32_SPI_USE_SPI1 || defined(__DOXYGEN__)
SPIDriver SPID1;
#endif

/** @brief SPI2 driver identifier.*/
#if CH32_SPI_USE_SPI2 || defined(__DOXYGEN__)
SPIDriver SPID2;
#endif

/** @brief SPI3 driver identifier.*/
#if CH32_SPI_USE_SPI3 || defined(__DOXYGEN__)
SPIDriver SPID3;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Driver default configuration.
 */
static const hal_spi_config_t spi_default_config = SPI_DEFAULT_CONFIGURATION;

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Validates a SPI configuration.
 * @note    The frames have 8 or 16 bits.
 *
 * @param[in] config    pointer to the @p hal_spi_config_t structure
 * @param[out] dsizep   pointer to the DMA data size mode
 * @return              Configuration validity.
 */
static bool spi_lld_validate_config(const hal_spi_config_t *config,
                                    uint32_t *dsizep) {

  switch (config->mode & SPI_MODE_FSIZE_MASK) {
  case SPI_MODE_FSIZE_8:
    *dsizep = CH32_DMA_CR_PSIZE_BYTE | CH32_DMA_CR_MSIZE_BYTE;
    return true;
  case SPI_MODE_FSIZE_16:
    *dsizep = CH32_DMA_CR_PSIZE_HWORD | CH32_DMA_CR_MSIZE_HWORD;
    return true;
  default:
    return false;
  }
}

/**
 * @brief   Configures and enables a SPI.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] config    pointer to the @p hal_spi_config_t structure
 */
static void spi_lld_enable(SPIDriver *spip,
                           const hal_spi_config_t *config) {
  uint32_t ctlr1, ctlr2;

  /* The frame size is the one specified in the mode field.*/
  ctlr1 = config->ctlr1 & ~(SPI_CTLR1_MSTR | SPI_CTLR1_SPE | SPI_CTLR1_DFF);
  ctlr2 = config->ctlr2 | SPI_CTLR2_RXDMAEN | SPI_CTLR2_TXDMAEN;
  if ((config->mode & SPI_MODE_FSIZE_MASK) == SPI_MODE_FSIZE_16) {
    ctlr1 |= SPI_CTLR1_DFF;
  }
  if ((config->mode & SPI_MODE_SLAVE) == 0U) {
    ctlr1 |= SPI_CTLR1_MSTR;
    ctlr2 |= SPI_CTLR2_SSOE;
  }

  /* DFF and the other settings are only written while SPE is zero. SSOE is
     set before MSTR: until it is, the NSS pad is an input of the master and
     a low level on it is a mode fault, which clears MSTR and SPE.*/
  spip->spi->CTLR2 = ctlr2;
  spip->spi->CTLR1 = ctlr1;
  spip->spi->HSCR  = config->hscr;
  spip->spi->CTLR1 = ctlr1 | SPI_CTLR1_SPE;
}

/**
 * @brief   Disables a SPI.
 * @note    This is done nicely or by brutally resetting it depending on
 *          the mode and settings.
 * @note    DMAs are also disabled because this is required by the correct
 *          disable procedure.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 */
static void spi_lld_disable(SPIDriver *spip) {

  if ((__spi_getfield(spip, mode) & SPI_MODE_SLAVE) == 0U) {
    /* Master mode, stopping gracefully.*/

    /* Stopping TX DMA channel.*/
    dmaStreamDisable(spip->dmatx);

    /* Waiting for current frame completion then stop SPI.*/
    while ((spip->spi->STATR & SPI_STATR_BSY) != 0U) {
    }

    /* Clearing SPE and the rest.*/
    spip->spi->CTLR1 = 0U;
    spip->spi->CTLR2 = 0U;

    /* Now it is idle, stopping RX DMA channel.*/
    dmaStreamDisable(spip->dmarx);
  }
  else {
    /* Slave mode, this will not be nice.*/

    /* Stopping DMAs.*/
    dmaStreamDisable(spip->dmatx);
    dmaStreamDisable(spip->dmarx);

    /* Resetting SPI, this will stop it for sure and leave it
       in a clean state.*/
    if (false) {
    }

#if CH32_SPI_USE_SPI1
    else if (&SPID1 == spip) {
      rccResetSPI1();
    }
#endif

#if CH32_SPI_USE_SPI2
    else if (&SPID2 == spip) {
      rccResetSPI2();
    }
#endif

#if CH32_SPI_USE_SPI3
    else if (&SPID3 == spip) {
      rccResetSPI3();
    }
#endif

    else {
      chDbgAssert(false, "invalid SPI instance");
    }
  }
}

/**
 * @brief   Applies a validated SPI configuration.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] config    pointer to the @p hal_spi_config_t structure
 * @param[in] dsize     DMA data size mode
 */
static void spi_lld_apply_config(SPIDriver *spip,
                                 const hal_spi_config_t *config,
                                 uint32_t dsize) {

  /* Configuration-specific DMA setup.*/
  spip->rxdmamode &= ~CH32_DMA_CR_SIZE_MASK;
  spip->txdmamode &= ~CH32_DMA_CR_SIZE_MASK;
  spip->rxdmamode |= dsize;
  spip->txdmamode |= dsize;

  if ((config->mode & SPI_MODE_CIRCULAR) != 0U) {
    spip->rxdmamode |= (CH32_DMA_CR_CIRC | CH32_DMA_CR_HTIE);
    spip->txdmamode |= (CH32_DMA_CR_CIRC | CH32_DMA_CR_HTIE);
  }
  else {
    spip->rxdmamode &= ~(CH32_DMA_CR_CIRC | CH32_DMA_CR_HTIE);
    spip->txdmamode &= ~(CH32_DMA_CR_CIRC | CH32_DMA_CR_HTIE);
  }

  /* SPI setup.*/
  spi_lld_enable(spip, config);
}

/**
 * @brief   Shared end-of-rx service routine.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] flags     pre-shifted content of the ISR register
 */
static void spi_lld_serve_rx_interrupt(SPIDriver *spip, uint32_t flags) {

  if (spip->state != HAL_DRV_STATE_ACTIVE) {
    return;
  }

  /* DMA errors handling.*/
  if ((flags & CH32_DMA_ISR_TEIF) != 0U) {
#if defined(CH32_SPI_DMA_ERROR_HOOK)
    /* Hook first, if defined.*/
    CH32_SPI_DMA_ERROR_HOOK(spip);
#endif
    /* Stopping DMAs.*/
    dmaStreamDisable(spip->dmatx);
    dmaStreamDisable(spip->dmarx);

    /* Reporting the failure.*/
    _spi_isr_error_code(spip);
  }
  else if ((__spi_getfield(spip, mode) & SPI_MODE_CIRCULAR) != 0U) {
    _spi_isr_circular_code(spip, (flags & CH32_DMA_ISR_HTIF) != 0U,
                           (flags & CH32_DMA_ISR_TCIF) != 0U);
  }
  else {
    /* Stopping DMAs.*/
    dmaStreamDisable(spip->dmatx);
    dmaStreamDisable(spip->dmarx);

    /* Operation finished interrupt.*/
    _spi_isr_complete_code(spip);
  }
}

/**
 * @brief   Shared end-of-tx service routine.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] flags     pre-shifted content of the ISR register
 */
static void spi_lld_serve_tx_interrupt(SPIDriver *spip, uint32_t flags) {

  if (spip->state != HAL_DRV_STATE_ACTIVE) {
    return;
  }

  /* DMA errors handling.*/
  if ((flags & CH32_DMA_ISR_TEIF) != 0U) {
#if defined(CH32_SPI_DMA_ERROR_HOOK)
    /* Hook first, if defined.*/
    CH32_SPI_DMA_ERROR_HOOK(spip);
#endif

    /* Stopping DMAs.*/
    dmaStreamDisable(spip->dmatx);
    dmaStreamDisable(spip->dmarx);

    /* Reporting the failure.*/
    _spi_isr_error_code(spip);
  }
}

/**
 * @brief   Checks if a lost frame can be detected in the current mode.
 * @note    A slave cannot know if its master is going to send more clocks, a
 *          circular transfer does not wait for a last frame.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 */
static bool spi_lld_is_checked(SPIDriver *spip) {

  return (__spi_getfield(spip, mode) &
          (SPI_MODE_SLAVE | SPI_MODE_CIRCULAR)) == 0U;
}

/**
 * @brief   Periodic check for lost frames.
 * @details Other DMA streams can keep the RX stream waiting until the next
 *          frame arrives, one of the two is lost and the RX stream never
 *          reaches the end of the transfer. The overrun flag is not enough to
 *          find it, on a CH32V205 frames were lost without it being set.
 *
 * @param[in] vtp       pointer to the @p virtual_timer_t object
 * @param[in] arg       pointer to the @p SPIDriver object
 */
static void spi_lld_check(virtual_timer_t *vtp, void *arg) {
  SPIDriver *spip = (SPIDriver *)arg;
  size_t missing = 0U;

  chSysLockFromISR();

  if ((spip->state == HAL_DRV_STATE_ACTIVE) && spi_lld_is_checked(spip)) {
    if ((dmaStreamGetTransactionSize(spip->dmatx) == 0U) &&
        ((spip->spi->STATR & (SPI_STATR_BSY | SPI_STATR_TXE |
                              SPI_STATR_RXNE)) == SPI_STATR_TXE)) {
      /* The SPI is idle and there is nothing to be read, no more frames can
         arrive.*/
      missing = dmaStreamGetTransactionSize(spip->dmarx);
    }

    if ((missing != 0U) && (missing == spip->missing)) {
      /* No change since the last check, the frames are lost.*/
      dmaStreamDisable(spip->dmatx);
      dmaStreamDisable(spip->dmarx);

      /* Reporting the failure.*/
      _spi_isr_error_code_i(spip);
    }
    else {
      spip->missing = missing;
      chVTSetI(vtp, SPI_CHECK_INTERVAL, spi_lld_check, spip);
    }
  }

  chSysUnlockFromISR();
}

/**
 * @brief   Starts the DMA streams of a transfer.
 * @note    The timer is left running at the end of a transfer, a sequence of
 *          short transfers does not start it again each time.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 */
static void spi_lld_start_streams(SPIDriver *spip) {

  spip->missing = 0U;
  if (spi_lld_is_checked(spip) && !chVTIsArmedI(&spip->vt)) {
    chVTSetI(&spip->vt, SPI_CHECK_INTERVAL, spi_lld_check, spip);
  }

  dmaStreamEnable(spip->dmarx);
  dmaStreamEnable(spip->dmatx);
}

/**
 * @brief   DMA streams allocation.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] rxstream  stream to be allocated for RX
 * @param[in] txstream  stream to be allocated for TX
 * @param[in] priority  streams IRQ priority
 * @return              The operation status.
 */
static msg_t spi_lld_get_dma(SPIDriver *spip, uint32_t rxstream,
                             uint32_t txstream, uint32_t priority) {

  spip->dmarx = dmaStreamAlloc(rxstream, priority,
                               (ch32_dmaisr_t)spi_lld_serve_rx_interrupt,
                               (void *)spip);
  if (spip->dmarx == NULL) {
    return HAL_RET_NO_RESOURCE;
  }

  spip->dmatx = dmaStreamAlloc(txstream, priority,
                               (ch32_dmaisr_t)spi_lld_serve_tx_interrupt,
                               (void *)spip);
  if (spip->dmatx == NULL) {
    dmaStreamFree(spip->dmarx);
    return HAL_RET_NO_RESOURCE;
  }

  return HAL_RET_SUCCESS;
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level SPI driver initialization.
 *
 * @notapi
 */
void spi_lld_init(void) {

#if CH32_SPI_USE_SPI1
  spiObjectInit(&SPID1);
  SPID1.spi       = SPI1;
  SPID1.dmarx     = NULL;
  SPID1.dmatx     = NULL;
  SPID1.missing   = 0U;
  chVTObjectInit(&SPID1.vt);
  SPID1.rxdmamode = CH32_DMA_CR_PL(CH32_SPI_SPI1_DMA_PRIORITY) |
                    CH32_DMA_CR_DIR_P2M |
                    CH32_DMA_CR_TCIE |
                    CH32_DMA_CR_TEIE;
  SPID1.txdmamode = CH32_DMA_CR_PL(CH32_SPI_SPI1_DMA_PRIORITY) |
                    CH32_DMA_CR_DIR_M2P |
                    CH32_DMA_CR_TEIE;
#endif

#if CH32_SPI_USE_SPI2
  spiObjectInit(&SPID2);
  SPID2.spi       = SPI2;
  SPID2.dmarx     = NULL;
  SPID2.dmatx     = NULL;
  SPID2.missing   = 0U;
  chVTObjectInit(&SPID2.vt);
  SPID2.rxdmamode = CH32_DMA_CR_PL(CH32_SPI_SPI2_DMA_PRIORITY) |
                    CH32_DMA_CR_DIR_P2M |
                    CH32_DMA_CR_TCIE |
                    CH32_DMA_CR_TEIE;
  SPID2.txdmamode = CH32_DMA_CR_PL(CH32_SPI_SPI2_DMA_PRIORITY) |
                    CH32_DMA_CR_DIR_M2P |
                    CH32_DMA_CR_TEIE;
#endif

#if CH32_SPI_USE_SPI3
  spiObjectInit(&SPID3);
  SPID3.spi       = SPI3;
  SPID3.dmarx     = NULL;
  SPID3.dmatx     = NULL;
  SPID3.missing   = 0U;
  chVTObjectInit(&SPID3.vt);
  SPID3.rxdmamode = CH32_DMA_CR_PL(CH32_SPI_SPI3_DMA_PRIORITY) |
                    CH32_DMA_CR_DIR_P2M |
                    CH32_DMA_CR_TCIE |
                    CH32_DMA_CR_TEIE;
  SPID3.txdmamode = CH32_DMA_CR_PL(CH32_SPI_SPI3_DMA_PRIORITY) |
                    CH32_DMA_CR_DIR_M2P |
                    CH32_DMA_CR_TEIE;
#endif

}

/**
 * @brief   Configures and activates the SPI peripheral.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t spi_lld_start(SPIDriver *spip) {
  const hal_spi_config_t *config = (const hal_spi_config_t *)spip->config;
  uint32_t dsize;
  msg_t msg;

  if (config == NULL) {
    config = &spi_default_config;
  }
  if (!spi_lld_validate_config(config, &dsize)) {
    return HAL_RET_CONFIG_ERROR;
  }

  /* Resetting TX pattern source.*/
  spip->txsource = (uint32_t)CH32_SPI_FILLER_PATTERN;

  /* Activating SPI unit.*/
  if (false) {
  }

#if CH32_SPI_USE_SPI1
  else if (&SPID1 == spip) {
    msg = spi_lld_get_dma(spip,
                          CH32_SPI1_RX_DMA_STREAM,
                          CH32_SPI1_TX_DMA_STREAM,
                          CH32_IRQ_SPI1_PRIORITY);
    if (msg != HAL_RET_SUCCESS) {
      return msg;
    }
    rccEnableSPI1(true);
    rccResetSPI1();
  }
#endif

#if CH32_SPI_USE_SPI2
  else if (&SPID2 == spip) {
    msg = spi_lld_get_dma(spip,
                          CH32_SPI2_RX_DMA_STREAM,
                          CH32_SPI2_TX_DMA_STREAM,
                          CH32_IRQ_SPI2_PRIORITY);
    if (msg != HAL_RET_SUCCESS) {
      return msg;
    }
    rccEnableSPI2(true);
    rccResetSPI2();
  }
#endif

#if CH32_SPI_USE_SPI3
  else if (&SPID3 == spip) {
    msg = spi_lld_get_dma(spip,
                          CH32_SPI3_RX_DMA_STREAM,
                          CH32_SPI3_TX_DMA_STREAM,
                          CH32_IRQ_SPI3_PRIORITY);
    if (msg != HAL_RET_SUCCESS) {
      return msg;
    }
    rccEnableSPI3(true);
    rccResetSPI3();
  }
#endif

  else {
    chDbgAssert(false, "invalid SPI instance");
  }

  /* DMA setup.*/
  dmaStreamSetPeripheral(spip->dmarx, &spip->spi->DATAR);
  dmaStreamSetPeripheral(spip->dmatx, &spip->spi->DATAR);

  /* Configures the peripheral.*/
  spi_lld_apply_config(spip, config, dsize);
  spip->config = config;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the SPI peripheral.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 *
 * @notapi
 */
void spi_lld_stop(SPIDriver *spip) {

  /* The check uses the DMA streams.*/
  chVTReset(&spip->vt);

  /* Just in case this has been called uncleanly.*/
  spi_lld_disable(spip);

  /* SPI cleanup.*/
  spip->spi->CTLR1 = 0;
  spip->spi->CTLR2 = 0;

  /* DMA channels release.*/
  dmaStreamFree(spip->dmatx);
  dmaStreamFree(spip->dmarx);
  spip->dmarx = NULL;
  spip->dmatx = NULL;

  /* Clock shutdown.*/
  if (false) {
  }

#if CH32_SPI_USE_SPI1
  else if (&SPID1 == spip) {
    rccDisableSPI1();
  }
#endif

#if CH32_SPI_USE_SPI2
  else if (&SPID2 == spip) {
    rccDisableSPI2();
  }
#endif

#if CH32_SPI_USE_SPI3
  else if (&SPID3 == spip) {
    rccDisableSPI3();
  }
#endif

  else {
    chDbgAssert(false, "invalid SPI instance");
  }
}

/**
 * @brief   SPI configuration.
 *
 * @param[in] spip      pointer to the @p hal_spi_driver_c object
 * @param[in] config    pointer to the @p hal_spi_config_t structure
 * @return              A pointer to the current configuration structure.
 *
 * @notapi
 */
const hal_spi_config_t *spi_lld_setcfg(hal_spi_driver_c *spip,
                                       const hal_spi_config_t *config) {
  uint32_t dsize;

  chDbgAssert(spip->state == HAL_DRV_STATE_READY, "not ready");

  if (config == NULL) {
    config = &spi_default_config;
  }

  if (!spi_lld_validate_config(config, &dsize)) {
    return NULL;
  }

  /* De-activation before live re-configuration.*/
  spi_lld_disable(spip);

  /* SPI setup.*/
  spi_lld_apply_config(spip, config, dsize);

  return config;
}

/**
 * @brief       Selects one of the pre-defined SPI configurations.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] cfgnum    driver configuration number
 * @return              The configuration pointer.
 *
 * @notapi
 */
const hal_spi_config_t *spi_lld_selcfg(SPIDriver *spip,
                                       unsigned cfgnum) {
#if SPI_USE_CONFIGURATIONS == TRUE
  extern const spi_configurations_t spi_configurations;

  if (cfgnum >= spi_configurations.cfgsnum) {
    return NULL;
  }

  return (const void *)spi_lld_setcfg(spip, &spi_configurations.cfgs[cfgnum]);
#else

  if (cfgnum > 0U) {
    return NULL;
  }

  return (const void *)spi_lld_setcfg(spip, NULL);
#endif
}

/**
 * @brief   Ignores data on the SPI bus.
 * @details This synchronous function performs the transmission of a series of
 *          idle words on the SPI bus and ignores the received data.
 * @pre     In order to use this function the option @p SPI_USE_SYNCHRONIZATION
 *          must be enabled.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] n         number of words to be ignored
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the operation has been started.
 * @retval HAL_RET_INV_ARG      if @p n exceeds the DMA transfer limit.
 *
 * @notapi
 */
msg_t spi_lld_ignore(SPIDriver *spip, size_t n) {

  if (n > CH32_DMA_MAX_TRANSFER) {
    return HAL_RET_INV_ARG;
  }

  dmaStreamSetMemory0(spip->dmarx, &spip->rxsink);
  dmaStreamSetTransactionSize(spip->dmarx, n);
  dmaStreamSetMode(spip->dmarx, spip->rxdmamode);

  dmaStreamSetMemory0(spip->dmatx, &spip->txsource);
  dmaStreamSetTransactionSize(spip->dmatx, n);
  dmaStreamSetMode(spip->dmatx, spip->txdmamode);

  spi_lld_start_streams(spip);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Exchanges data on the SPI bus.
 * @details This asynchronous function starts a simultaneous transmit/receive
 *          operation.
 * @post    At the end of the operation the configured callback is invoked.
 * @note    The buffers are organized as uint8_t arrays for data sizes below or
 *          equal to 8 bits else it is organized as uint16_t arrays.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] n         number of words to be exchanged
 * @param[in] txbuf     the pointer to the transmit buffer
 * @param[out] rxbuf    the pointer to the receive buffer
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the operation has been started.
 * @retval HAL_RET_INV_ARG      if @p n exceeds the DMA transfer limit.
 *
 * @notapi
 */
msg_t spi_lld_exchange(SPIDriver *spip, size_t n,
                       const void *txbuf, void *rxbuf) {

  if (n > CH32_DMA_MAX_TRANSFER) {
    return HAL_RET_INV_ARG;
  }

  dmaStreamSetMemory0(spip->dmarx, rxbuf);
  dmaStreamSetTransactionSize(spip->dmarx, n);
  dmaStreamSetMode(spip->dmarx, spip->rxdmamode | CH32_DMA_CR_MINC);

  dmaStreamSetMemory0(spip->dmatx, txbuf);
  dmaStreamSetTransactionSize(spip->dmatx, n);
  dmaStreamSetMode(spip->dmatx, spip->txdmamode | CH32_DMA_CR_MINC);

  spi_lld_start_streams(spip);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Sends data over the SPI bus.
 * @details This asynchronous function starts a transmit operation.
 * @post    At the end of the operation the configured callback is invoked.
 * @note    The buffers are organized as uint8_t arrays for data sizes below or
 *          equal to 8 bits else it is organized as uint16_t arrays.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] n         number of words to send
 * @param[in] txbuf     the pointer to the transmit buffer
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the operation has been started.
 * @retval HAL_RET_INV_ARG      if @p n exceeds the DMA transfer limit.
 *
 * @notapi
 */
msg_t spi_lld_send(SPIDriver *spip, size_t n, const void *txbuf) {

  if (n > CH32_DMA_MAX_TRANSFER) {
    return HAL_RET_INV_ARG;
  }

  dmaStreamSetMemory0(spip->dmarx, &spip->rxsink);
  dmaStreamSetTransactionSize(spip->dmarx, n);
  dmaStreamSetMode(spip->dmarx, spip->rxdmamode);

  dmaStreamSetMemory0(spip->dmatx, txbuf);
  dmaStreamSetTransactionSize(spip->dmatx, n);
  dmaStreamSetMode(spip->dmatx, spip->txdmamode | CH32_DMA_CR_MINC);

  spi_lld_start_streams(spip);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Receives data from the SPI bus.
 * @details This asynchronous function starts a receive operation.
 * @post    At the end of the operation the configured callback is invoked.
 * @note    The buffers are organized as uint8_t arrays for data sizes below or
 *          equal to 8 bits else it is organized as uint16_t arrays.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] n         number of words to receive
 * @param[out] rxbuf    the pointer to the receive buffer
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the operation has been started.
 * @retval HAL_RET_INV_ARG      if @p n exceeds the DMA transfer limit.
 *
 * @notapi
 */
msg_t spi_lld_receive(SPIDriver *spip, size_t n, void *rxbuf) {

  if (n > CH32_DMA_MAX_TRANSFER) {
    return HAL_RET_INV_ARG;
  }

  dmaStreamSetMemory0(spip->dmarx, rxbuf);
  dmaStreamSetTransactionSize(spip->dmarx, n);
  dmaStreamSetMode(spip->dmarx, spip->rxdmamode | CH32_DMA_CR_MINC);

  dmaStreamSetMemory0(spip->dmatx, &spip->txsource);
  dmaStreamSetTransactionSize(spip->dmatx, n);
  dmaStreamSetMode(spip->dmatx, spip->txdmamode);

  spi_lld_start_streams(spip);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Aborts the ongoing SPI operation, if any.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[out] sizep    pointer to the counter of frames not yet transferred
 *                      or @p NULL
 * @return              The operation status.
 *
 * @notapi
 */
msg_t spi_lld_stop_transfer(SPIDriver *spip, size_t *sizep) {

  /* Size of unprocessed data.*/
  if (sizep != NULL) {
    *sizep = dmaStreamGetTransactionSize(spip->dmarx);
  }

  if ((__spi_getfield(spip, mode) & SPI_MODE_SLAVE) == 0U) {
    /* Stopping TX DMA.*/
    dmaStreamDisable(spip->dmatx);

    /* Waiting for current frame completion then stop SPI.*/
    while ((spip->spi->STATR & SPI_STATR_BSY) != 0U) {
      /* Still busy.*/
    }

    /* Stopping RX DMA.*/
    dmaStreamDisable(spip->dmarx);
  }
  else {
    const hal_spi_config_t *config = __spi_getconf(spip);

    /* In slave mode a graceful stop may be impossible because no additional
       clock can be generated locally.*/
    spi_lld_disable(spip);
    spi_lld_enable(spip, config);
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Exchanges one frame using a polled wait.
 * @details This synchronous function exchanges one frame using a polled
 *          synchronization method. This function is useful when exchanging
 *          small amount of data on high speed channels, usually in this
 *          situation is much more efficient just wait for completion using
 *          polling than suspending the thread waiting for an interrupt.
 *
 * @param[in] spip      pointer to the @p SPIDriver object
 * @param[in] frame     the data frame to send over the SPI bus
 * @return              The received data frame from the SPI bus.
 */
uint16_t spi_lld_polled_exchange(SPIDriver *spip, uint16_t frame) {

  spip->spi->DATAR = frame;
  while ((spip->spi->STATR & SPI_STATR_RXNE) == 0U) {
    /* Waiting frame transfer.*/
  }

  return spip->spi->DATAR;
}

#endif /* HAL_USE_SPI */

/** @} */
