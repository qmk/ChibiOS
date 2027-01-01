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
 * @file    ADCv1/hal_adc_lld.c
 * @brief   WCH ADC subsystem low level driver source.
 *
 * @addtogroup HAL_ADC
 * @{
 */

#include "hal.h"

#if HAL_USE_ADC || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/* Some device headers have another name for this bit.*/
#if !defined(ADC_CTLR2_SWSTART)
#define ADC_CTLR2_SWSTART                   ADC_CTLR2_RSWSTART
#endif

/* Dual mode field, reserved in the devices with a single unit.*/
#define ADC_CTLR1_DUALMOD_MASK              (15U << 16)

/* CTLR1 bits that conversion groups cannot set.*/
#define ADC_CTLR1_RESERVED                                                  \
  (ADC_CTLR1_EOCIE | ADC_CTLR1_JEOCIE | ADC_CTLR1_DUALMOD_MASK)

/* CTLR2 bits that conversion groups cannot set.*/
#define ADC_CTLR2_RESERVED                                                  \
  (ADC_CTLR2_ADON | ADC_CTLR2_CAL | ADC_CTLR2_RSTCAL | ADC_CTLR2_TSVREFE |  \
   ADC_CTLR2_SWSTART | ADC_CTLR2_JSWSTART)

/* Regular group started by software.*/
#define ADC_CTLR2_EXTSEL_SWSTART            ADC_CTLR2_EXTSEL_Msk

/* Maximum length of a regular sequence.*/
#define ADC_MAX_CHANNELS                    16U

/* Stabilization time after a power up, in microseconds.*/
#define ADC_STABILIZATION_TIME              1U

/* DMA counter reads that are enough for a pending request to be served.*/
#define ADC_FLUSH_READS                     32U

/* The vector is shared in the devices with two units.*/
#if defined(CH32_ADC1_2_HANDLER)
#define ADC_IRQ_PRIORITY                    CH32_IRQ_ADC1_2_PRIORITY
#else
#define ADC_IRQ_PRIORITY                    CH32_IRQ_ADC1_PRIORITY
#endif

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/** @brief ADC1 driver identifier.*/
#if CH32_ADC_USE_ADC1 || defined(__DOXYGEN__)
hal_adc_driver_c ADCD1;
#endif

/** @brief ADC2 driver identifier.*/
#if CH32_ADC_USE_ADC2 || defined(__DOXYGEN__)
hal_adc_driver_c ADCD2;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

#if (ADC_USE_CONFIGURATIONS != TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Driver default configuration.
 */
static const hal_adc_config_t adc_default_config = {
  .tsvrefe      = false
};
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Powers up the analog part.
 * @note    The regular group is not started, ADON is written once.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] config    pointer to the @p hal_adc_config_t structure
 */
static void adc_lld_analog_on(hal_adc_driver_c *adcp,
                              const hal_adc_config_t *config) {

  adcp->adc->CTLR2 = config->tsvrefe ? (ADC_CTLR2_ADON | ADC_CTLR2_TSVREFE) :
                                       ADC_CTLR2_ADON;
  chSysPolledDelayX(US2RTC(CH32_HCLK, ADC_STABILIZATION_TIME));
}

/**
 * @brief   Powers down the analog part.
 * @note    This is the only way to abort an ongoing sequence. The calibration
 *          data and the settings of the sensor are retained.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 */
static void adc_lld_analog_off(hal_adc_driver_c *adcp) {

  adcp->adc->CTLR2 &= ADC_CTLR2_TSVREFE;
}

/**
 * @brief   Calibrates an ADC unit.
 * @pre     The analog part must be powered up.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 */
static void adc_lld_calibrate(hal_adc_driver_c *adcp) {

  adcp->adc->CTLR2 |= ADC_CTLR2_RSTCAL;
  while ((adcp->adc->CTLR2 & ADC_CTLR2_RSTCAL) != 0U) {
    /* Waiting for the calibration register initialization.*/
  }

  adcp->adc->CTLR2 |= ADC_CTLR2_CAL;
  while ((adcp->adc->CTLR2 & ADC_CTLR2_CAL) != 0U) {
    /* Waiting for the calibration end.*/
  }
}

/**
 * @brief   Drops the DMA request left by the previous conversion.
 * @details A software started group runs until it is stopped. If this is done
 *          late, after the end of the transfer, another sample is converted
 *          and its request stays pending, then the old sample would be the
 *          first one of the next conversion. It is not removed by clearing
 *          the ADC flags or the data register, the DMA has to serve it.
 * @pre     The analog part must be powered down.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 */
static void adc_lld_flush_request(hal_adc_driver_c *adcp) {
  static adcsample_t dummy;
  unsigned i;

  dmaStreamSetMemory0(adcp->dmastp, &dummy);
  dmaStreamSetTransactionSize(adcp->dmastp, 1U);
  dmaStreamSetMode(adcp->dmastp,
                   adcp->dmamode & ~(CH32_DMA_CR_MINC | CH32_DMA_CR_TCIE |
                                     CH32_DMA_CR_TEIE));
  dmaStreamEnable(adcp->dmastp);
  for (i = 0U; i < ADC_FLUSH_READS; i++) {
    if (dmaStreamGetTransactionSize(adcp->dmastp) == 0U) {
      break;
    }
  }
  dmaStreamDisable(adcp->dmastp);
}

/**
 * @brief   ADC DMA service routine.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] flags     pre-shifted content of the INTFR register
 */
static void adc_lld_serve_dma_interrupt(hal_adc_driver_c *adcp,
                                        uint32_t flags) {

  /* An ADC error or a callback may already have stopped the conversion.*/
  if ((adcp->grpp == NULL) ||
      ((adcp->state != ADC_ACTIVE_LINEAR) &&
       (adcp->state != ADC_ACTIVE_CIRCULAR))) {
    return;
  }

  /* DMA errors handling.*/
  if ((flags & CH32_DMA_ISR_TEIF) != 0U) {
    /* DMA, this could help only if the DMA tries to access an unmapped
       address space or violates alignment rules.*/
    _adc_isr_error_code(adcp, ADC_ERR_DMAFAILURE);
  }
  else if ((flags & CH32_DMA_ISR_TCIF) != 0U) {
    /* Transfer complete takes priority over a pending half transfer.*/
    _adc_isr_full_code(adcp);
  }
  else if ((flags & CH32_DMA_ISR_HTIF) != 0U) {
    /* Half transfer processing.*/
    _adc_isr_half_code(adcp);
  }
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level ADC driver initialization.
 *
 * @notapi
 */
void adc_lld_init(void) {

#if CH32_ADC_USE_ADC1
  adcObjectInit(&ADCD1);
  ADCD1.adc     = ADC1;
  ADCD1.dmastp  = NULL;
  ADCD1.dmamode = CH32_DMA_CR_PL(CH32_ADC_ADC1_DMA_PRIORITY) |
                  CH32_DMA_CR_DIR_P2M |
                  CH32_DMA_CR_MSIZE_HWORD | CH32_DMA_CR_PSIZE_HWORD |
                  CH32_DMA_CR_MINC | CH32_DMA_CR_TCIE | CH32_DMA_CR_TEIE;
#endif

#if CH32_ADC_USE_ADC2
  adcObjectInit(&ADCD2);
  ADCD2.adc     = ADC2;
  ADCD2.dmastp  = NULL;
  ADCD2.dmamode = CH32_DMA_CR_PL(CH32_ADC_ADC2_DMA_PRIORITY) |
                  CH32_DMA_CR_DIR_P2M |
                  CH32_DMA_CR_MSIZE_HWORD | CH32_DMA_CR_PSIZE_HWORD |
                  CH32_DMA_CR_MINC | CH32_DMA_CR_TCIE | CH32_DMA_CR_TEIE;
#endif

  /* The prescaler is shared by the units, it is set while both are off.*/
  RCC->CFGR0 = (RCC->CFGR0 & ~RCC_CFGR0_ADCPRE_Msk) |
               (CH32_ADC_ADCPRE << RCC_CFGR0_ADCPRE_Pos);
}

/**
 * @brief   Configures and activates the ADC peripheral.
 * @note    The unit is calibrated here.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t adc_lld_start(hal_adc_driver_c *adcp) {
  const hal_adc_config_t *config = (const hal_adc_config_t *)adcp->config;

  if (config == NULL) {
    config = adc_lld_selcfg(adcp, 0U);
  }
  if (config == NULL) {
    return HAL_RET_CONFIG_ERROR;
  }

  if (false) {
  }

#if CH32_ADC_USE_ADC1
  else if (&ADCD1 == adcp) {
    adcp->dmastp = dmaStreamAlloc(CH32_ADC1_DMA_STREAM,
                                  ADC_IRQ_PRIORITY,
                                  (ch32_dmaisr_t)adc_lld_serve_dma_interrupt,
                                  (void *)adcp);
    if (adcp->dmastp == NULL) {
      return HAL_RET_NO_RESOURCE;
    }
    rccEnableADC1(true);
    rccResetADC1();
  }
#endif

#if CH32_ADC_USE_ADC2
  else if (&ADCD2 == adcp) {
    adcp->dmastp = dmaStreamAlloc(CH32_ADC2_DMA_STREAM,
                                  ADC_IRQ_PRIORITY,
                                  (ch32_dmaisr_t)adc_lld_serve_dma_interrupt,
                                  (void *)adcp);
    if (adcp->dmastp == NULL) {
      return HAL_RET_NO_RESOURCE;
    }
    rccEnableADC2(true);
    rccResetADC2();
  }
#endif

  else {
    chDbgAssert(false, "invalid ADC instance");
    return HAL_RET_CONFIG_ERROR;
  }

  /* Setting DMA peripheral-side pointer.*/
  dmaStreamSetPeripheral(adcp->dmastp, &adcp->adc->RDATAR);

  /* The unit is left powered down after the calibration.*/
  adc_lld_analog_on(adcp, config);
  adc_lld_calibrate(adcp);
  adc_lld_analog_off(adcp);

  adcp->config = config;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the ADC peripheral.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 *
 * @notapi
 */
void adc_lld_stop(hal_adc_driver_c *adcp) {

  /* Stopping the ongoing conversion, if any, and the sensor.*/
  dmaStreamDisable(adcp->dmastp);
  adcp->adc->CTLR1 = 0U;
  adcp->adc->CTLR2 = 0U;

  /* Releasing the associated DMA channel.*/
  dmaStreamFree(adcp->dmastp);
  adcp->dmastp = NULL;

#if CH32_ADC_USE_ADC1
  if (&ADCD1 == adcp) {
    rccDisableADC1();
  }
#endif

#if CH32_ADC_USE_ADC2
  if (&ADCD2 == adcp) {
    rccDisableADC2();
  }
#endif
}

/**
 * @brief   ADC configuration.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] config    pointer to the @p hal_adc_config_t structure
 * @return              A pointer to the current configuration structure.
 *
 * @notapi
 */
const hal_adc_config_t *adc_lld_setcfg(hal_adc_driver_c *adcp,
                                       const hal_adc_config_t *config) {

  if (config == NULL) {
    return adc_lld_selcfg(adcp, 0U);
  }

  /* When starting the peripheral has no clock yet, the configuration is
     applied by the caller.*/
  if (adcp->state == HAL_DRV_STATE_READY) {
    adcp->adc->CTLR2 = config->tsvrefe ? ADC_CTLR2_TSVREFE : 0U;
  }

  return config;
}

/**
 * @brief   Selects one of the pre-defined ADC configurations.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] cfgnum    driver configuration number
 * @return              The configuration pointer.
 *
 * @notapi
 */
const hal_adc_config_t *adc_lld_selcfg(hal_adc_driver_c *adcp,
                                       unsigned cfgnum) {
#if ADC_USE_CONFIGURATIONS == TRUE
  extern const adc_configurations_t adc_configurations;

  if (cfgnum >= adc_configurations.cfgsnum) {
    return NULL;
  }

  return adc_lld_setcfg(adcp, &adc_configurations.cfgs[cfgnum]);
#else

  if (cfgnum > 0U) {
    return NULL;
  }

  return adc_lld_setcfg(adcp, &adc_default_config);
#endif
}

/**
 * @brief   Changes the driver callback.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] cb        callback function
 *
 * @notapi
 */
void adc_lld_set_callback(hal_adc_driver_c *adcp, drv_cb_t cb) {

  (void)adcp;
  (void)cb;
}

/**
 * @brief   Starts an ADC conversion.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] grpnum    number of the conversion group
 * @param[out] samples  pointer to the samples buffer
 * @param[in] depth     buffer depth (matrix rows number)
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the operation has been started.
 * @retval HAL_RET_CONFIG_ERROR if the conversion group is not valid.
 * @retval HAL_RET_INV_ARG      if the buffer exceeds the DMA transfer limit.
 *
 * @notapi
 */
msg_t adc_lld_start_conversion(hal_adc_driver_c *adcp, unsigned grpnum,
                               adcsample_t *samples, size_t depth) {
  const hal_adc_config_t *config = (const hal_adc_config_t *)adcp->config;
  const adc_conversion_group_t *grpp;
  uint32_t dmamode, ctlr2;
  size_t channels;

  if ((config == NULL) || (config->grps == NULL) ||
      (grpnum >= config->grps->grpsnum)) {
    return HAL_RET_CONFIG_ERROR;
  }

  grpp     = &config->grps->grps[grpnum];
  channels = (size_t)grpp->num_channels;
  if ((channels == 0U) || (channels > ADC_MAX_CHANNELS)) {
    return HAL_RET_CONFIG_ERROR;
  }
  if (depth > ((size_t)CH32_DMA_MAX_TRANSFER / channels)) {
    return HAL_RET_INV_ARG;
  }

  adcp->grpp = grpp;

  adc_lld_flush_request(adcp);

  /* DMA setup.*/
  dmamode = adcp->dmamode;
  if (adcp->state == ADC_ACTIVE_CIRCULAR) {
    dmamode |= CH32_DMA_CR_CIRC;
    if (depth > 1U) {
      /* If circular buffer depth > 1, then the half transfer interrupt
         is enabled in order to allow streaming processing.*/
      dmamode |= CH32_DMA_CR_HTIE;
    }
  }
  dmaStreamSetMemory0(adcp->dmastp, samples);
  dmaStreamSetTransactionSize(adcp->dmastp, channels * depth);
  dmaStreamSetMode(adcp->dmastp, dmamode);
  dmaStreamEnable(adcp->dmastp);

  /* ADC setup.*/
  adc_lld_analog_on(adcp, config);
  adcp->adc->STATR   = 0U;
  adcp->adc->CTLR1   = (grpp->ctlr1 & ~ADC_CTLR1_RESERVED) | ADC_CTLR1_SCAN;
  adcp->adc->SAMPTR1 = grpp->samptr1;
  adcp->adc->SAMPTR2 = grpp->samptr2;
#if CH32_ADC_HAS_AUX == TRUE
  adcp->adc->AUX     = grpp->aux;
#endif
  adcp->adc->WDHTR   = grpp->wdhtr;
  adcp->adc->WDLTR   = grpp->wdltr;
  adcp->adc->RSQR1   = (grpp->rsqr1 & ~ADC_RSQR1_L_Msk) |
                       ((channels - 1U) << ADC_RSQR1_L_Pos);
  adcp->adc->RSQR2   = grpp->rsqr2;
  adcp->adc->RSQR3   = grpp->rsqr3;

  /* The conversion starts here unless an external trigger is specified.*/
  ctlr2 = (adcp->adc->CTLR2 & ADC_CTLR2_TSVREFE) | ADC_CTLR2_ADON |
          (grpp->ctlr2 & ~ADC_CTLR2_RESERVED) | ADC_CTLR2_DMA;
  if ((ctlr2 & ADC_CTLR2_EXTTRIG) == 0U) {
    ctlr2 |= ADC_CTLR2_CONT | ADC_CTLR2_EXTSEL_SWSTART | ADC_CTLR2_EXTTRIG;
    adcp->adc->CTLR2 = ctlr2;
    ctlr2 |= ADC_CTLR2_SWSTART;
  }
  adcp->adc->CTLR2   = ctlr2;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Stops an ongoing conversion.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 *
 * @notapi
 */
void adc_lld_stop_conversion(hal_adc_driver_c *adcp) {

  adc_lld_analog_off(adcp);
  adcp->adc->CTLR1 &= ~ADC_CTLR1_AWDIE;
  dmaStreamDisable(adcp->dmastp);
}

/**
 * @brief   ADC interrupt handler.
 * @note    The analog watchdog is the only source used, it is enabled by the
 *          conversion group.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 *
 * @notapi
 */
void adc_lld_serve_interrupt(hal_adc_driver_c *adcp) {
  uint32_t statr = adcp->adc->STATR;

  if (((adcp->adc->CTLR1 & ADC_CTLR1_AWDIE) != 0U) &&
      ((statr & ADC_STATR_AWD) != 0U)) {
    /* The flags are cleared by writing zero.*/
    adcp->adc->STATR = ~ADC_STATR_AWD;
    if (adcp->grpp != NULL) {
      _adc_isr_error_code(adcp, ADC_ERR_AWD);
    }
  }
}

#endif /* HAL_USE_ADC */

/** @} */
