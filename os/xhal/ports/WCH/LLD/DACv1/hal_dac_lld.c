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
 * @file    DACv1/hal_dac_lld.c
 * @brief   CH32 DAC subsystem low level driver source.
 *
 * @addtogroup DAC
 * @{
 */

#include "hal.h"

#if HAL_USE_DAC || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define CHANNEL_DATA_OFFSET     3U
#define CHANNEL_REGISTER_SHIFT  16U
#define CHANNEL_REGISTER_MASK1  0xFFFF0000U
#define CHANNEL_REGISTER_MASK2  0x0000FFFFU
#define CONFIG_SINGLE_MASK      0x0000FFFFU

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/** @brief DAC1 CH1 driver identifier.*/
#if CH32_DAC_USE_DAC1_CH1 || defined(__DOXYGEN__)
DACDriver DACD1;
#endif

/** @brief DAC1 CH2 driver identifier.*/
#if (CH32_DAC_USE_DAC1_CH2 && !CH32_DAC_DUAL_MODE) || defined(__DOXYGEN__)
DACDriver DACD2;
#endif

/*===========================================================================*/
/* Driver local variables.                                                   */
/*===========================================================================*/

#if CH32_DAC_USE_DAC1_CH1 == TRUE
static const dacparams_t dac1_ch1_params = {
  .dac        = DAC1,
  .dataoffset = 0U,
  .regshift   = 0U,
  .regmask    = CHANNEL_REGISTER_MASK1,
  .dmastream  = CH32_DAC1_CH1_DMA_STREAM,
  .dmamode    = CH32_DMA_CR_PL(CH32_DAC_DAC1_CH1_DMA_PRIORITY) |
                CH32_DMA_CR_MINC | CH32_DMA_CR_CIRC |
                CH32_DMA_CR_DIR_M2P,
  .dmairqprio = CH32_IRQ_DAC1_PRIORITY
};
#endif

#if CH32_DAC_USE_DAC1_CH2 == TRUE
static const dacparams_t dac1_ch2_params = {
  .dac        = DAC1,
  .dataoffset = CHANNEL_DATA_OFFSET,
  .regshift   = CHANNEL_REGISTER_SHIFT,
  .regmask    = CHANNEL_REGISTER_MASK2,
  .dmastream  = CH32_DAC1_CH2_DMA_STREAM,
  .dmamode    = CH32_DMA_CR_PL(CH32_DAC_DAC1_CH2_DMA_PRIORITY) |
                CH32_DMA_CR_MINC | CH32_DMA_CR_CIRC |
                CH32_DMA_CR_DIR_M2P,
  .dmairqprio = CH32_IRQ_DAC1_PRIORITY
};
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Driver default configuration.
 */
static const DACConfig default_config = {
  .init     = 0U,
  .datamode = DAC_DHRM_12BIT_RIGHT,
  .cr       = 0U
};

/**
 * @brief   Shared end/half-of-tx service routine.
 *
 * @param[in] dacp      pointer to the @p DACDriver object
 * @param[in] flags     pre-shifted content of the ISR register
 */
static void dac_lld_serve_tx_interrupt(DACDriver *dacp, uint32_t flags) {
  uint32_t sequence;

  /* Ignore events without an active conversion.*/
  if ((dacp->state != HAL_DRV_STATE_ACTIVE) || (dacp->grpp == NULL)) {
    return;
  }
  sequence = dacp->sequence;

  if ((flags & CH32_DMA_ISR_TEIF) != 0U) {
    /* DMA errors handling.*/
    _dac_isr_error_code(dacp, DAC_ERR_DMAFAILURE);
  }
  else {
    if ((flags & CH32_DMA_ISR_HTIF) != 0) {
      /* Half transfer processing.*/
      _dac_isr_half_code(dacp);
    }
    if (((flags & CH32_DMA_ISR_TCIF) != 0) &&
        (dacp->state == HAL_DRV_STATE_ACTIVE) &&
        (dacp->sequence == sequence)) {
      /* Full buffer event, unless the half callback stopped/restarted.*/
      _dac_isr_full_code(dacp);
    }
  }
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level DAC driver initialization.
 *
 * @notapi
 */
void dac_lld_init(void) {

#if CH32_DAC_USE_DAC1_CH1
  dacObjectInit(&DACD1);
  DACD1.params   = &dac1_ch1_params;
  DACD1.dma      = NULL;
  DACD1.sequence = 0U;
#endif

#if CH32_DAC_USE_DAC1_CH2
  dacObjectInit(&DACD2);
  DACD2.params   = &dac1_ch2_params;
  DACD2.dma      = NULL;
  DACD2.sequence = 0U;
#endif

}

const DACConfig *dac_lld_setcfg(DACDriver *dacp, const DACConfig *config) {
  (void)dacp;

  if (config == NULL) {
    return dac_lld_selcfg(dacp, 0U);
  }

  return config;
}

const DACConfig *dac_lld_selcfg(DACDriver *dacp, unsigned cfgnum) {
  (void)dacp;

  if (cfgnum != 0U) {
    return NULL;
  }

  return &default_config;
}

void dac_lld_set_callback(DACDriver *dacp, drv_cb_t cb) {
  (void)dacp;
  (void)cb;
}

/**
 * @brief   Configures and activates the DAC peripheral.
 *
 * @param[in] dacp      pointer to the @p DACDriver object
 *
 * @notapi
 */
msg_t dac_lld_start(DACDriver *dacp) {
  const DACConfig *cfg;
  uint32_t reg;
#if CH32_DAC_DUAL_MODE == FALSE
  syssts_t sts;
#endif

  cfg = (const DACConfig *)dacp->config;
  if (cfg == NULL) {
    cfg = dac_lld_selcfg(dacp, 0U);
  }
  if (cfg == NULL) {
    return HAL_RET_CONFIG_ERROR;
  }

  dacp->config = cfg;

#if CH32_DAC_DUAL_MODE == FALSE
  /* Enabling the channel, data is initialized to the configuration default.
     The lower half word of the configuration specifies the settings of any
     channel.*/
  /* Enable and initialise the channel. The register and the clock are shared
     by the two drivers: a stop of the other one turns the clock off if it
     finds no channel enabled.*/
  sts = chSysGetStatusAndLockX();
  rccEnableDAC1(true);
  reg = dacp->params->dac->CR;
  reg &= dacp->params->regmask;
  reg |= (DAC_CR_EN_Msk(0U) | (cfg->cr & CONFIG_SINGLE_MASK)) <<
                                            dacp->params->regshift;
  dacp->params->dac->CR = reg;
  chSysRestoreStatusX(sts);
  (void)dac_lld_put_channel(dacp, 0U, (dacsample_t)cfg->init);
#else /* CH32_DAC_DUAL_MODE != FALSE */
  /* Operating in DUAL mode with two channels to setup. Set registers for
     both channels from configuration. Lower and upper half words specify
     configuration for channels CH1 & CH2 respectively.*/
  /* Enable and initialise both CH1 and CH2. Mask out DMA enable.*/
  rccEnableDAC1(true);
  reg = cfg->cr;
  reg &= ~(DAC_CR_DMAEN_Msk(0U) | DAC_CR_DMAEN_Msk(1U));
  dacp->params->dac->CR = DAC_CR_EN_Msk(1U) | DAC_CR_EN_Msk(0U) | reg;
  (void)dac_lld_put_channel(dacp, 0U, (dacsample_t)cfg->init);
  (void)dac_lld_put_channel(dacp, 1U, (dacsample_t)(cfg->init >>
                                                    (sizeof(dacsample_t) * 8)));
#endif /* CH32_DAC_DUAL_MODE == FALSE */

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the DAC peripheral.
 *
 * @param[in] dacp      pointer to the @p DACDriver object
 *
 * @notapi
 */
void dac_lld_stop(DACDriver *dacp) {

  /* If stopping then disables the DAC clock.*/
  if (dacp->state == HAL_DRV_STATE_STOPPING) {
    syssts_t sts;

    /* The register, the DMA channel and the clock are shared with the other
       driver or with its interrupts.*/
    sts = chSysGetStatusAndLockX();

    /* A conversion could be still active.*/
    if (dacp->dma != NULL) {
      dmaStreamDisable(dacp->dma);
      dmaStreamFreeI(dacp->dma);
      dacp->dma = NULL;
    }

    /* Disabling DAC.*/
#if CH32_DAC_DUAL_MODE == FALSE
    dacp->params->dac->CR &= dacp->params->regmask;
    if ((dacp->params->dac->CR &
         (DAC_CR_EN_Msk(0U) | DAC_CR_EN_Msk(1U))) == 0U) {
      rccDisableDAC1();
    }
#else
    dacp->params->dac->CR = 0U;
    rccDisableDAC1();
#endif

    chSysRestoreStatusX(sts);
  }
}

/**
 * @brief   Outputs a value directly on a DAC channel.
 * @note    While a group is active in DUAL mode on CH1 only then CH2
 *          is available for normal output (put) operations.
 *
 * @param[in] dacp      pointer to the @p DACDriver object
 * @param[in] channel   DAC channel number
 * @param[in] sample    value to be output
 *
 * @api
 */
msg_t dac_lld_put_channel(DACDriver *dacp,
                          dacchannel_t channel,
                          dacsample_t sample) {
  const DACConfig *cfg = (const DACConfig *)dacp->config;

#if CH32_DAC_DUAL_MODE
  if (dacp->grpp != NULL) {
    chDbgAssert(dacp->grpp->num_channels == 1 && channel == 1,
                                          "channel busy");
  }
#endif /* CH32_DAC_DUAL_MODE */

  switch (cfg->datamode) {
  case DAC_DHRM_12BIT_RIGHT:
#if CH32_DAC_DUAL_MODE
  case DAC_DHRM_12BIT_RIGHT_DUAL:
#endif
    if (channel == 0U) {
#if CH32_DAC_DUAL_MODE
      dacp->params->dac->DHR12R0 = (uint32_t)sample;
#else
      *(&dacp->params->dac->DHR12R0 +
        dacp->params->dataoffset) = (uint32_t)sample;
#endif
    }
#if CH32_DAC_DUAL_MODE
    else {
      dacp->params->dac->DHR12R1 = (uint32_t)sample;
    }
#endif
    break;
  case DAC_DHRM_12BIT_LEFT:
#if CH32_DAC_DUAL_MODE
  case DAC_DHRM_12BIT_LEFT_DUAL:
#endif
    if (channel == 0U) {
#if CH32_DAC_DUAL_MODE
      dacp->params->dac->DHR12L0 = (uint32_t)sample;
#else
      *(&dacp->params->dac->DHR12L0 +
        dacp->params->dataoffset) = (uint32_t)sample;
#endif
    }
#if CH32_DAC_DUAL_MODE
    else {
      dacp->params->dac->DHR12L1 = (uint32_t)sample;
    }
#endif
    break;
  case DAC_DHRM_8BIT_RIGHT:
#if CH32_DAC_DUAL_MODE
  case DAC_DHRM_8BIT_RIGHT_DUAL:
#endif
    if (channel == 0U) {
#if CH32_DAC_DUAL_MODE
      dacp->params->dac->DHR8R0 = (uint32_t)sample;
#else
      *(&dacp->params->dac->DHR8R0 +
        dacp->params->dataoffset) = (uint32_t)sample;
#endif
    }
#if CH32_DAC_DUAL_MODE
    else {
      dacp->params->dac->DHR8R1 = (uint32_t)sample;
    }
#endif
    break;
  default:
    return HAL_RET_CONFIG_ERROR;
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Starts a DAC conversion.
 * @details Starts an asynchronous conversion operation.
 * @note    In @p DAC_DHRM_8BIT_RIGHT mode the parameters passed to the
 *          callback are wrong because two samples are packed in a single
 *          dacsample_t element. This will not be corrected, do not rely
 *          on those parameters.
 * @note    In @p DAC_DHRM_8BIT_RIGHT_DUAL mode two samples are treated
 *          as a single 16 bits sample and packed into a single dacsample_t
 *          element. The num_channels must be set to one in the group
 *          conversion configuration structure.
 * @note    If using DUAL mode with a single channel conversion then CH2
 *          is enabled for manual (put_channel) for non DMA triggered use. The
 *          the data format for put operations is specified in the upper half
 *          word of the 'datamode' field. The CR setting is in the upper half
 *          word of the 'cr' field of the configuration.
 *
 * @param[in] dacp      pointer to the @p DACDriver object
 *
 * @notapi
 */
msg_t dac_lld_start_conversion(DACDriver *dacp) {
  const DACConfig *cfg = (const DACConfig *)dacp->config;
  uint32_t n, cr, dmamode, nch;
  volatile void *dacreg;

  /* Number of DMA operations per buffer.*/
  n = dacp->depth * dacp->grpp->num_channels;

  /* DMA settings depend on the chosen DAC mode.*/
  switch (cfg->datamode) {
  /* Sets the DAC data register */
  case DAC_DHRM_12BIT_RIGHT:
    nch = 1U;

    dacreg = &dacp->params->dac->DHR12R0 + dacp->params->dataoffset;
    dmamode = dacp->params->dmamode |
              CH32_DMA_CR_PSIZE_HWORD | CH32_DMA_CR_MSIZE_HWORD;
    break;
  case DAC_DHRM_12BIT_LEFT:
    nch = 1U;

    dacreg = &dacp->params->dac->DHR12L0 + dacp->params->dataoffset;
    dmamode = dacp->params->dmamode |
              CH32_DMA_CR_PSIZE_HWORD | CH32_DMA_CR_MSIZE_HWORD;
    break;
  case DAC_DHRM_8BIT_RIGHT:
    nch = 1U;

    dacreg = &dacp->params->dac->DHR8R0 + dacp->params->dataoffset;
    dmamode = dacp->params->dmamode |
              CH32_DMA_CR_PSIZE_HWORD | CH32_DMA_CR_MSIZE_BYTE;

    /* The samples are single bytes in this mode, each dacsample_t element of
       the buffer contains two of them.*/
    break;
#if CH32_DAC_DUAL_MODE == TRUE
  case DAC_DHRM_12BIT_RIGHT_DUAL:
    nch = 2U;

    dacreg = &dacp->params->dac->DHR12RD;
    dmamode = dacp->params->dmamode |
              CH32_DMA_CR_PSIZE_WORD | CH32_DMA_CR_MSIZE_WORD;
    n /= 2;
    break;
  case DAC_DHRM_12BIT_LEFT_DUAL:
    nch = 2U;

    dacreg = &dacp->params->dac->DHR12LD;
    dmamode = dacp->params->dmamode |
              CH32_DMA_CR_PSIZE_WORD | CH32_DMA_CR_MSIZE_WORD;
    n /= 2;
    break;
  case DAC_DHRM_8BIT_RIGHT_DUAL:
    nch = 1U;

    dacreg = &dacp->params->dac->DHR8RD;
    dmamode = dacp->params->dmamode |
              CH32_DMA_CR_PSIZE_HWORD | CH32_DMA_CR_MSIZE_HWORD;
    n /= 2;
    break;
#endif
  default:
    return HAL_RET_CONFIG_ERROR;
  }

  if (dacp->grpp->num_channels != nch) {
    return HAL_RET_CONFIG_ERROR;
  }

  /* A single 8 bits sample is not a transfer in the dual mode.*/
  if ((n == 0U) || (n > CH32_DMA_MAX_TRANSFER)) {
    return HAL_RET_INV_ARG;
  }

  /* Identifies restarts from callbacks even when group/buffer are reused.*/
  dacp->sequence++;

  /* Allocating the DMA channel.*/
  dacp->dma = dmaStreamAllocI(dacp->params->dmastream,
                              dacp->params->dmairqprio,
                              (ch32_dmaisr_t)dac_lld_serve_tx_interrupt,
                              (void *)dacp);
  if (dacp->dma == NULL) {
    return HAL_RET_NO_RESOURCE;
  }
  dmaStreamSetPeripheral(dacp->dma, dacreg);

  dmaStreamSetMemory0(dacp->dma, dacp->samples);
  dmaStreamSetTransactionSize(dacp->dma, n);
  dmaStreamSetMode(dacp->dma, dmamode | CH32_DMA_CR_TEIE |
                              CH32_DMA_CR_HTIE | CH32_DMA_CR_TCIE);
  dmaStreamEnable(dacp->dma);

  /* DAC configuration.*/
  cr = dacp->params->dac->CR;
#if CH32_DAC_DUAL_MODE == FALSE
  /* Start the DMA on the single channel.*/
  cr &= dacp->params->regmask;
  cr |= (DAC_CR_DMAEN_Msk(0U) | (dacp->grpp->trigger << DAC_CR_TSEL_Pos(0U)) |
         DAC_CR_TEN_Msk(0U) | DAC_CR_EN_Msk(0U) |
         (cfg->cr & CONFIG_SINGLE_MASK)) <<
                                               dacp->params->regshift;
#else
  /* Enable the DMA operation on CH1, CH2 stays enabled.*/
  cr = DAC_CR_DMAEN_Msk(0U) | (dacp->grpp->trigger << DAC_CR_TSEL_Pos(0U)) |
       DAC_CR_TEN_Msk(0U) | DAC_CR_EN_Msk(0U) | DAC_CR_EN_Msk(1U) | cfg->cr;
#endif

  dacp->params->dac->CR = cr;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Stops an ongoing conversion.
 * @details This function stops the currently ongoing conversion. The
 *          configuration is restored to start condition. The DOR values
 *          are not updated.
 *
 * @param[in] dacp      pointer to the @p DACDriver object
 *
 * @iclass
 */
void dac_lld_stop_conversion(DACDriver *dacp) {
  uint32_t cr;

  /* DMA channel disabled and released.*/
  if (dacp->dma != NULL) {
    dmaStreamDisable(dacp->dma);
    dmaStreamFreeI(dacp->dma);
    dacp->dma = NULL;
  }

  /* Restore start configuration but leave DORx at current values.*/
  cr = dacp->params->dac->CR;
#if CH32_DAC_DUAL_MODE == FALSE
  cr &= dacp->params->regmask;
  cr |= (DAC_CR_EN_Msk(0U) |
         (((const DACConfig *)dacp->config)->cr & CONFIG_SINGLE_MASK)) <<
        dacp->params->regshift;
#else
  cr = ((const DACConfig *)dacp->config)->cr |
       DAC_CR_EN_Msk(0U) | DAC_CR_EN_Msk(1U);
#endif /* CH32_DAC_DUAL_MODE == FALSE.*/

  /* Re-enable channel.*/
  dacp->params->dac->CR = cr;
}

#endif /* HAL_USE_DAC */

/** @} */
