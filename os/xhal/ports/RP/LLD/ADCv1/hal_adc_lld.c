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
 * @brief   RP ADC subsystem low level driver source.
 *
 * @addtogroup ADC
 * @{
 */

#include "hal.h"

#if (HAL_USE_ADC == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @name    PAD control register bits
 * @{
 */
#define PADS_GPIO_IE                        (1U << 6)
#define PADS_GPIO_OD                        (1U << 7)
#define PADS_GPIO_PUE                       (1U << 3)
#define PADS_GPIO_PDE                       (1U << 2)
/* RP2350 pad isolation latch, set out of reset. Reserved and reading
   as zero on RP2040.*/
#define PADS_GPIO_ISO                       (1U << 8)
/** @} */

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/** @brief ADC1 driver identifier.*/
#if (RP_ADC_USE_ADC1 == TRUE) || defined(__DOXYGEN__)
hal_adc_driver_c ADCD1;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Conversion groups of the default configuration.
 * @details A single conversion group sampling the on-die temperature
 *          sensor at the free-running rate, one sample per buffer row.
 */
static const adc_conversion_groups_t adc_default_groups = {
  .grpsnum      = 1U,
  .grps         = {
    {
      .num_channels = 1U,
      .channel      = ADC_CHANNEL_TEMPSENSOR,
      .rrobin       = 0U,
      .div          = 0U,
      .ts_enabled   = true
    }
  }
};

/**
 * @brief   Driver default configuration.
 */
static const hal_adc_config_t adc_default_config = {
  .grps         = &adc_default_groups,
  .dummy        = 0U
};

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Validates an ADC configuration.
 * @details Every conversion group in the configuration is checked
 *          against the channel complement and the register field
 *          widths of the device. A configuration without conversion
 *          groups is accepted, conversion starts are then rejected by
 *          the group number guard.
 *
 * @param[in] config    pointer to the @p hal_adc_config_t structure
 * @return              Configuration validity.
 */
static bool adc_lld_validate_config(const hal_adc_config_t *config) {
  const adc_conversion_group_t *grpp;
  unsigned i;

  if (config->grps == NULL) {
    return true;
  }

  for (i = 0U; i < config->grps->grpsnum; i++) {
    grpp = &config->grps->grps[i];

    /* At least one sample per buffer row.*/
    if (grpp->num_channels == 0U) {
      return false;
    }

    /* The first (or only) channel must exist on the device.*/
    if (grpp->channel >= RP_ADC_NUM_CHANNELS) {
      return false;
    }

    /* The round-robin mask must only select channels usable on the
       device, checked unshifted so bits beyond the hardware field
       cannot be discarded by the shift. The register field is wider
       than the channel complement on some variants.*/
    if ((grpp->rrobin & ~((1U << RP_ADC_NUM_CHANNELS) - 1U)) != 0U) {
      return false;
    }

    if (grpp->rrobin == 0U) {
      /* Single-channel mode, exactly one sample per buffer row.*/
      if (grpp->num_channels != 1U) {
        return false;
      }
    }
    else {
      /* Round-robin mode, one sample per selected channel: the FIFO
         carries no channel tag so buffer positions can only be
         attributed by the scan order, see the fields note in the
         driver header.*/
      if ((unsigned)grpp->num_channels !=
          (unsigned)__builtin_popcount(grpp->rrobin)) {
        return false;
      }

      /* The scan starts from the first channel which must therefore
         be part of the selection.*/
      if ((grpp->rrobin & (1U << grpp->channel)) == 0U) {
        return false;
      }
    }

    /* The divisor must fit the DIV integer and fractional fields.*/
    if ((grpp->div & ~(ADC_DIV_INT_MASK | ADC_DIV_FRAC_MASK)) != 0U) {
      return false;
    }
  }

  return true;
}

/**
 * @brief   Drains the ADC FIFO.
 * @note    Waits for any in-progress conversion to complete before draining.
 *
 * @param[in] adc       pointer to the ADC registers block
 */
static void adc_lld_drain_fifo(ADC_TypeDef *adc) {

  /* Wait for any in-progress conversion to complete.*/
  while ((adc->CS & ADC_CS_READY) == 0U) {
  }

  /* Drain all samples from FIFO.*/
  while ((adc->FCS & ADC_FCS_EMPTY) == 0U) {
    (void)adc->FIFO;
  }
}

/**
 * @brief   Returns the raw completion state of a DMA channel.
 * @details The raw interrupt flag is set on completion and cleared when
 *          the DMA service acknowledges the event, a set flag is a
 *          completion that has not been dispatched yet.
 *
 * @param[in] dmachp    pointer to a @p rp_dma_channel_t structure
 * @return              The pending completion state.
 */
static bool adc_lld_dma_pending(const rp_dma_channel_t *dmachp) {

  return (dmachp->dma->INTR & dmachp->chnmask) != 0U;
}

/**
 * @brief   Returns the control word of the main channel, circular mode.
 * @details With @p IRQ_QUIET the channel raises its interrupt on a null
 *          trigger and not on completion.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @return              The control word, channel not enabled.
 */
static uint32_t adc_lld_circular_mode(const hal_adc_driver_c *adcp) {

  return (adcp->dmamode & ~DMA_CTRL_TRIG_CHAIN_TO_Msk) |
         DMA_CTRL_TRIG_IRQ_QUIET                       |
         DMA_CTRL_TRIG_CHAIN_TO(adcp->dma2->chnidx);
}

/**
 * @brief   Returns the control word of the circular control channel.
 * @details The channel performs a single word transfer each time it is
 *          triggered, the read address advances over the addresses list.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @return              The control word, channel enabled.
 */
static uint32_t adc_lld_control_mode(const hal_adc_driver_c *adcp) {

  return DMA_CTRL_TRIG_DATA_SIZE_WORD                     |
         DMA_CTRL_TRIG_INCR_READ                          |
         DMA_CTRL_TRIG_TREQ_PERMANENT                     |
         DMA_CTRL_TRIG_PRIORITY(RP_ADC_ADC1_DMA_PRIORITY) |
         DMA_CTRL_TRIG_CHAIN_TO(adcp->dma2->chnidx)       |
         DMA_CTRL_TRIG_EN;
}

/**
 * @brief   Circular conversion service routine.
 * @details In circular mode the main channel transfers one buffer half (or
 *          the whole single-row buffer when the depth is one) and chains to
 *          the second channel, which loads the address of the other half
 *          into the main channel and starts it again. This routine serves
 *          the completions of the second channel, raised once for each
 *          completed half, supplies the address for the next turn and then
 *          invokes @p _adc_isr_half_code_i() or @p _adc_isr_full_code_i().
 * @note    The second channel takes the addresses from a list of two words,
 *          the address of the next half and zero. The list is refilled and
 *          rewound here, if this does not happen within one half-buffer
 *          period then the second channel loads the zero, which is a null
 *          trigger: the main channel stops, nothing is written outside of
 *          the buffer or over a half not yet served, and the main channel
 *          raises its interrupt, see
 *          @p adc_lld_serve_overrun_interrupt().
 * @note    The DMA service dispatching the completions clears the control
 *          word of the served channel, it is written again here through
 *          the @p AL1_CTRL alias which is not a trigger register. A trigger
 *          received in between is lost and leaves the main channel idle,
 *          this is also a missed deadline.
 * @note    There is no rp_dma helper accepting a chain target,
 *          @p dmaChannelSetModeX() enforces self-chaining, hence the direct
 *          register access through the channel pointer.
 * @note    Called with the system lock held. The state checks, the
 *          hardware accesses and the transition out of the active state
 *          happen under the lock, a stop from the other core either
 *          comes first and the event is discarded or comes after the
 *          transition; the lock is only released during the callback.
 * @note    The DMA service acknowledges the event before this routine
 *          takes the lock, the event can therefore be stale: the
 *          conversion may have been stopped and restarted in between. The
 *          position of the second channel in the list tells if a half has
 *          been completed since the last one served. A stale event only
 *          enables the channel again.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] ct        content of the CTRL_TRIG register
 */
static void adc_lld_serve_circular_interrupt(hal_adc_driver_c *adcp,
                                             uint32_t ct) {
  const rp_dma_channel_t *dmachp = adcp->dma2;
  adcerror_t emask = 0U;
  bool second = adcp->next2;
  bool completed;

  /* Late events are discarded, in particular while the driver is stopping:
     adc_lld_stop() owns the teardown. The conversion group may have been
     reset by the error handler.*/
  if ((adcp->state != ADC_ACTIVE_CIRCULAR) || (adcp->grpp == NULL)) {
    return;
  }

  /* DMA errors handling.*/
  if ((ct & (DMA_CTRL_TRIG_READ_ERROR | DMA_CTRL_TRIG_WRITE_ERROR)) != 0U) {
    _adc_isr_error_code_i(adcp, ADC_ERR_DMAFAILURE);
    return;
  }

  completed = dmachp->channel->READ_ADDR != (uint32_t)&adcp->dmanext[0];
  if (completed) {
    size_t total = (size_t)adcp->grpp->num_channels * adcp->depth;
    adcsample_t *base = adcp->samples;

    /* Check for ADC-level errors during transfer.*/
    if ((adcp->adc->FCS & ADC_FCS_OVER) != 0U) {
      emask |= ADC_ERR_OVERFLOW;
    }
    if ((adcp->adc->CS & ADC_CS_ERR_STICKY) != 0U) {
      emask |= ADC_ERR_CONVERSION;
    }

    /* The completed half goes next, with a single row buffer both turns
       cover the whole buffer.*/
    if (second && (adcp->depth > 1U)) {
      base = base + (total / 2U);
    }
    adcp->dmanext[0] = (uint32_t)base;
    dmachp->channel->READ_ADDR = (uint32_t)&adcp->dmanext[0];
  }

  /* Second channel enabled again, not started.*/
  dmachp->channel->AL1_CTRL = adc_lld_control_mode(adcp);

  /* The main channel must be running on the other half. If it is not, the
     second channel is not about to start it and there is no further
     completion to serve then a trigger has been lost. The channels are
     checked in the order they run.*/
  if (!dmaChannelIsBusyX(adcp->dma) && !dmaChannelIsBusyX(dmachp) &&
      !adc_lld_dma_pending(dmachp)) {
    emask |= ADC_ERR_OVERFLOW;
  }

  if (emask != 0U) {
    _adc_isr_error_code_i(adcp, emask);
  }
  else if (completed) {
    adcp->next2 = !second;
    if (second || (adcp->depth == 1U)) {
      _adc_isr_full_code_i(adcp);
    }
    else {
      _adc_isr_half_code_i(adcp);
    }
  }
  else {
    /* Stale event, nothing to do.*/
  }
}

/**
 * @brief   Main channel service routine, circular conversions.
 * @details The main channel does not raise its interrupt on completion in
 *          circular mode, it does on a bus error or on the null trigger
 *          which stops it when a half has not been served in time, see
 *          @p adc_lld_serve_circular_interrupt().
 * @note    Called with the system lock held.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] ct        content of the CTRL_TRIG register
 */
static void adc_lld_serve_overrun_interrupt(hal_adc_driver_c *adcp,
                                            uint32_t ct) {

  if ((ct & (DMA_CTRL_TRIG_READ_ERROR | DMA_CTRL_TRIG_WRITE_ERROR)) != 0U) {
    _adc_isr_error_code_i(adcp, ADC_ERR_DMAFAILURE);
  }
  else if (!dmaChannelIsBusyX(adcp->dma)) {
    _adc_isr_error_code_i(adcp, ADC_ERR_OVERFLOW);
  }
  else {
    /* Stale event of an earlier conversion. The DMA service disables the
       channel under the same lock as the restart, which therefore came
       after it: the channel runs with the control word written by the
       restart, writing it again is redundant but harmless.*/
    adcp->dma->channel->AL1_CTRL = adc_lld_circular_mode(adcp) |
                                   DMA_CTRL_TRIG_EN;
  }
}

/**
 * @brief   Linear conversion stop service routine.
 * @details Completes linear conversions. The second channel is chained to
 *          the main one and clears START_MANY with a single transfer after
 *          the end of the main transfer, its completion therefore follows
 *          the completion of the main transfer. The ADC is stopped when
 *          this routine runs, the FIFO status checked here covers the
 *          transfer and the conversions up to the stop transfer, not the
 *          conversions which would otherwise continue until the completion
 *          is served, whatever its latency.
 * @note    The conversion already in progress when the second channel
 *          clears START_MANY still completes, an error in that conversion
 *          is reported as @p ADC_ERR_CONVERSION although it is not part of
 *          the transfer.
 * @note    The conversions continue until the stop transfer, if that
 *          transfer is delayed until they fill the FIFO an overflow is
 *          reported.
 * @note    Called with the system lock held, see
 *          @p adc_lld_serve_circular_interrupt().
 * @note    The event can be stale. A successful stop transfer is real
 *          only with START_MANY clear: every conversion start sets it
 *          under the lock which also makes the driver active, only the
 *          stop transfer clears it while the driver stays active.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] ct        content of the CTRL_TRIG register
 */
static void adc_lld_serve_stop_interrupt(hal_adc_driver_c *adcp,
                                         uint32_t ct) {

  /* Conversion group may have been reset by error handler, a stop
     transfer which has not run is a stale event.*/
  if ((adcp->grpp != NULL) && (adcp->state == ADC_ACTIVE_LINEAR) &&
      (((ct & (DMA_CTRL_TRIG_READ_ERROR | DMA_CTRL_TRIG_WRITE_ERROR)) != 0U) ||
       ((adcp->adc->CS & ADC_CS_START_MANY) == 0U))) {
    adcerror_t emask = 0U;

    if ((ct & (DMA_CTRL_TRIG_READ_ERROR | DMA_CTRL_TRIG_WRITE_ERROR)) != 0U) {
      /* The stop transfer failed, the ADC is only stopped by the error
         handling below.*/
      emask |= ADC_ERR_DMAFAILURE;
    }
    if ((adcp->adc->FCS & ADC_FCS_OVER) != 0U) {
      emask |= ADC_ERR_OVERFLOW;
    }
    if ((adcp->adc->CS & ADC_CS_ERR_STICKY) != 0U) {
      emask |= ADC_ERR_CONVERSION;
    }
    if (emask != 0U) {
      _adc_isr_error_code_i(adcp, emask);
    }
    else {
      _adc_isr_full_code_i(adcp);
    }
  }
}

/**
 * @brief   Main DMA channel service routine.
 * @details Serves the transfer errors and, in circular mode, the overruns.
 *          Linear conversions are completed by the second channel, see
 *          @p adc_lld_serve_stop_interrupt().
 *
 * @param[in] p         parameter for the registered function
 * @param[in] ct        content of the CTRL_TRIG register
 */
static void adc_lld_serve_dma_interrupt(void *p, uint32_t ct) {
  hal_adc_driver_c *adcp = (hal_adc_driver_c *)p;

  chSysLockFromISR();
  if (adcp->state == ADC_ACTIVE_CIRCULAR) {
    adc_lld_serve_overrun_interrupt(adcp, ct);
  }
  else if ((adcp->state == ADC_ACTIVE_LINEAR) &&
           ((ct & (DMA_CTRL_TRIG_READ_ERROR |
                   DMA_CTRL_TRIG_WRITE_ERROR)) != 0U)) {
    _adc_isr_error_code_i(adcp, ADC_ERR_DMAFAILURE);
  }
  else {
    /* Late events are discarded.*/
  }
  chSysUnlockFromISR();
}

/**
 * @brief   Second DMA channel service routine.
 * @details Serves the half and full buffer completions of circular
 *          conversions and the stop transfer of linear conversions.
 *
 * @param[in] p         parameter for the registered function
 * @param[in] ct        content of the CTRL_TRIG register
 */
static void adc_lld_serve_dma2_interrupt(void *p, uint32_t ct) {
  hal_adc_driver_c *adcp = (hal_adc_driver_c *)p;

  chSysLockFromISR();
  if (adcp->state == ADC_ACTIVE_LINEAR) {
    adc_lld_serve_stop_interrupt(adcp, ct);
  }
  else {
    adc_lld_serve_circular_interrupt(adcp, ct);
  }
  chSysUnlockFromISR();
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

#if RP_ADC_USE_ADC1 == TRUE
  /* Driver initialization.*/
  adcObjectInit(&ADCD1);
  ADCD1.adc      = ADC;
  ADCD1.dma      = NULL;
  ADCD1.dma2     = NULL;
  ADCD1.dmamode  = DMA_CTRL_TRIG_DATA_SIZE_HWORD |
                   DMA_CTRL_TRIG_INCR_WRITE      |
                   DMA_CTRL_TRIG_TREQ_ADC        |
                   DMA_CTRL_TRIG_PRIORITY(RP_ADC_ADC1_DMA_PRIORITY);
  ADCD1.csstop   = 0U;
  ADCD1.next2    = false;
  ADCD1.ts_owned = false;
#endif
}

/**
 * @brief   Configures and activates the ADC peripheral.
 * @details The DMA channels are claimed and the ADC is taken out of
 *          reset and enabled. The second channel is the control channel
 *          of circular conversions and the stop channel of linear
 *          conversions. Conversion parameters are programmed for each
 *          conversion by @p adc_lld_start_conversion(), the associated
 *          configuration only carries the conversion groups table.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t adc_lld_start(hal_adc_driver_c *adcp) {

  /* Resources claim and peripheral activation.*/
  if (false) {
  }
#if RP_ADC_USE_ADC1 == TRUE
  else if (&ADCD1 == adcp) {
    /* DMA channel allocation, the associated interrupt vector is
       enabled by the allocator.*/
    adcp->dma = dmaChannelAlloc(RP_ADC_ADC1_DMA_CHANNEL,
                                RP_ADC_ADC1_DMA_IRQ_PRIORITY,
                                adc_lld_serve_dma_interrupt,
                                (void *)adcp);
    if (adcp->dma == NULL) {
      return HAL_RET_NO_RESOURCE;
    }
    adcp->dma2 = dmaChannelAlloc(RP_DMA_CHANNEL_ID_ANY,
                                 RP_ADC_ADC1_DMA_IRQ_PRIORITY,
                                 adc_lld_serve_dma2_interrupt,
                                 (void *)adcp);
    if (adcp->dma2 == NULL) {
      dmaChannelFree(adcp->dma);
      adcp->dma = NULL;
      return HAL_RET_NO_RESOURCE;
    }

    /* The allocation enabled this core's DMA vector, the channel
       interrupts are routed to it by adc_lld_start_conversion().*/
    adcp->dmacore = SIO->CPUID;

    /* Reset ADC peripheral.*/
    rp_peripheral_reset(RESETS_ALLREG_ADC);
    rp_peripheral_unreset(RESETS_ALLREG_ADC);
  }
#endif
  else {
    chDbgAssert(false, "invalid ADC instance");
    return HAL_RET_NO_RESOURCE;
  }

  /* Enable ADC and wait for readiness.*/
  adcp->adc->CS = ADC_CS_EN;
  while ((adcp->adc->CS & ADC_CS_READY) == 0U) {
  }

  /* Clear any pending FIFO errors and drain any samples in FIFO.*/
  adcp->adc->FCS = ADC_FCS_UNDER | ADC_FCS_OVER;
  adc_lld_drain_fifo(adcp->adc);

  /* Set DMA source to ADC FIFO (constant across conversions).*/
  dmaChannelSetSourceX(adcp->dma, (uint32_t)&adcp->adc->FIFO);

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

  /* If stopping then disables the ADC and releases the DMA channel.*/
  if (adcp->state == HAL_DRV_STATE_STOPPING) {
    /* Stop conversions. NOTE: CLR alias may also clear W1C ERR_STICKY
       as a side-effect; acceptable during shutdown.*/
    adcp->adc->CLR.CS = ADC_CS_START_MANY | ADC_CS_TS_EN;
    adcp->ts_owned = false;

    /* Quiesce the DMA channels, also in case this has been called
       uncleanly. The second channel is disabled first so that a
       completion of the main channel cannot chain into it.*/
    dmaChannelDisableX(adcp->dma2);
    dmaChannelDisableInterruptX(adcp->dma2);
    dmaChannelDisableX(adcp->dma);

    /* Disable FIFO and DMA requests.*/
    adcp->adc->FCS = 0U;

    /* Drain FIFO.*/
    adc_lld_drain_fifo(adcp->adc);

    /* Disable ADC.*/
    adcp->adc->CS = 0U;

    /* Release DMA channels.*/
    dmaChannelFree(adcp->dma2);
    adcp->dma2 = NULL;
    dmaChannelFree(adcp->dma);
    adcp->dma = NULL;

    /* Hold ADC in reset to gate the peripheral clock.*/
    rp_peripheral_reset(RESETS_ALLREG_ADC);
  }
}

/**
 * @brief   ADC configuration.
 * @details No hardware is programmed at configuration time, the
 *          conversion groups carried by the configuration are validated
 *          and programmed for each conversion start.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] config    pointer to the @p hal_adc_config_t structure
 * @return              A pointer to the current configuration structure.
 * @retval NULL         if the configuration failed.
 *
 * @notapi
 */
const hal_adc_config_t *adc_lld_setcfg(hal_adc_driver_c *adcp,
                                       const hal_adc_config_t *config) {

  (void)adcp;

  if (config == NULL) {
    config = &adc_default_config;
  }

  if (!adc_lld_validate_config(config)) {
    return NULL;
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

  return adc_lld_setcfg(adcp, NULL);
#endif
}

/**
 * @brief   ADC callback setting.
 * @note    The callback is stored by the base class, it is invoked by
 *          the shared ISR macros, nothing to do here.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] cb        callback function to be associated
 *
 * @notapi
 */
void adc_lld_set_callback(hal_adc_driver_c *adcp, drv_cb_t cb) {

  (void)adcp;
  (void)cb;
}

/**
 * @brief   Starts an ADC conversion.
 * @details Circular conversions alternate the main channel over the buffer
 *          halves, the second channel starts it again on each turn, see
 *          @p adc_lld_serve_circular_interrupt(). Linear conversions use
 *          the main channel over the full buffer and chain it to the
 *          second channel which stops the ADC at the end of the
 *          transfer.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 * @param[in] grpnum    conversion group number
 * @param[out] samples  samples buffer
 * @param[in] depth     buffer depth
 * @return              The operation status.
 *
 * @notapi
 */
msg_t adc_lld_start_conversion(hal_adc_driver_c *adcp, unsigned grpnum,
                               adcsample_t *samples, size_t depth) {
  const hal_adc_config_t *config = (const hal_adc_config_t *)adcp->config;
  const adc_conversion_group_t *grpp;
  bool circular = (adcp->state == ADC_ACTIVE_CIRCULAR);
  uint32_t cs_val;
  size_t total;

  if ((config == NULL) || (config->grps == NULL) ||
      (grpnum >= config->grps->grpsnum)) {
    return HAL_RET_CONFIG_ERROR;
  }

  /* The half and full buffer events are defined over buffer halves,
     circular buffers deeper than one row must therefore have an even
     depth, matching the shared driver contract.*/
  if (circular && (depth > 1U) && ((depth & 1U) != 0U)) {
    return HAL_RET_CONFIG_ERROR;
  }

  grpp = &config->grps->grps[grpnum];
  adcp->grpp = grpp;

  /* A channel left running by a previous conversion is aborted before
     being reprogrammed: on a busy channel a trigger does not reload the
     transfer count and a WRITE_ADDR write moves the running sequence.
     The second channel goes first so that it cannot be chained into.*/
  dmaChannelDisableX(adcp->dma2);
  dmaChannelDisableX(adcp->dma);

  /* The first circular completion is the first half's.*/
  adcp->next2 = false;

  /* Second channel transfer, start address of the main channel or single CS
     write of the linear stop.*/
  if (circular) {
    dmaChannelSetSourceX(adcp->dma2, (uint32_t)&adcp->dmanext[0]);
    dmaChannelSetDestinationX(adcp->dma2,
                              (uint32_t)&adcp->dma->channel->AL2_WRITE_ADDR_TRIG);
  }
  else {
    /* The stop channel transfers a single word from csstop to CS.*/
    dmaChannelSetSourceX(adcp->dma2, (uint32_t)&adcp->csstop);
    dmaChannelSetDestinationX(adcp->dma2, (uint32_t)&adcp->adc->CS);
  }
  dmaChannelSetCounterX(adcp->dma2, 1U);

  /* Clear any previous errors (SET alias writes 1 to W1C bits).*/
  adcp->adc->SET.CS = ADC_CS_ERR_STICKY;
  adcp->adc->FCS = ADC_FCS_UNDER | ADC_FCS_OVER;

  /* Drain FIFO.*/
  adc_lld_drain_fifo(adcp->adc);

  /* Build CS register value.*/
  cs_val = ADC_CS_EN |
           ((grpp->channel << ADC_CS_AINSEL_POS) & ADC_CS_AINSEL_MASK);

  /* Enable temperature sensor if needed, the bias is kept enabled only
     while this group is converting, see adc_lld_stop_conversion().*/
  if (grpp->ts_enabled) {
    cs_val |= ADC_CS_TS_EN;
  }
  adcp->ts_owned = grpp->ts_enabled;

  /* Configure round-robin if multiple channels.*/
  if (grpp->rrobin != 0U) {
    cs_val |= (grpp->rrobin << ADC_CS_RROBIN_POS) & RP_ADC_RROBIN_MASK;
  }

  /* Write CS without START_MANY first. AINSEL must be stable when
     START_MANY transitions 0->1 to set the round-robin starting channel.*/
  adcp->adc->CS = cs_val;

  /* Same value written by the stop channel, it is only read by the DMA
     after the end of a linear transfer. It is written to the CS register
     and not to its CLR alias because an atomic alias write would also
     clear ERR_STICKY, which is checked on transfer completion.*/
  adcp->csstop = cs_val;

  /* Configure clock divisor.*/
  adcp->adc->DIV = grpp->div;

  /* Configure FIFO: enable, DMA request, threshold = 1.*/
  adcp->adc->FCS = ADC_FCS_EN | ADC_FCS_DREQ_EN | (1U << ADC_FCS_THRESH_POS);

  /* DMA setup, the source addresses have already been programmed.*/
  total = (size_t)grpp->num_channels * depth;
  if (circular) {
    size_t count;
    adcsample_t *base2;

    /* Each turn covers one buffer half, with a single row buffer it
       covers the whole buffer.*/
    if (depth > 1U) {
      count = total / 2U;
      base2 = samples + count;
    }
    else {
      count = total;
      base2 = samples;
    }

    /* Addresses list, the zero is the null trigger which stops the main
       channel if the list is not refilled in time.*/
    adcp->dmanext[0] = (uint32_t)base2;
    adcp->dmanext[1] = 0U;

    /* NOTE: rp_dma.h offers no helper accepting a chain target,
       dmaChannelSetModeX() enforces self-chaining, the control
       registers are therefore programmed directly through the channel
       pointers. The AL1_CTRL alias is not a trigger register so the
       second channel can be armed enabled without being started, only
       the chain event raised by the main channel completion starts
       it.*/
    adcp->dma2->channel->AL1_CTRL = adc_lld_control_mode(adcp);

    dmaChannelSetDestinationX(adcp->dma, (uint32_t)samples);
    dmaChannelSetCounterX(adcp->dma, (uint32_t)count);
    adcp->dma->channel->AL1_CTRL = adc_lld_circular_mode(adcp);

    /* Enable DMA channel interrupts.*/
    dmaChannelEnableInterruptOnCoreX(adcp->dma, adcp->dmacore);
    dmaChannelEnableInterruptOnCoreX(adcp->dma2, adcp->dmacore);

    /* Triggering the main channel, it starts on the first FIFO
       request.*/
    dmaChannelEnableX(adcp->dma);
  }
  else {
    /* Linear conversion, main channel over the full buffer. The ADC is
       free-running and would keep filling the FIFO after the last
       transfer until the completion interrupt is served, overflowing it
       if the interrupt is served late. The main channel chains into the
       stop channel which clears START_MANY right after the end of the
       transfer, the stop channel is armed through the AL1_CTRL alias as
       above.*/
    dmaChannelSetDestinationX(adcp->dma, (uint32_t)samples);
    dmaChannelSetCounterX(adcp->dma, (uint32_t)total);
    adcp->dma2->channel->AL1_CTRL =
      DMA_CTRL_TRIG_DATA_SIZE_WORD                                |
      DMA_CTRL_TRIG_TREQ_PERMANENT                                |
      DMA_CTRL_TRIG_PRIORITY(RP_ADC_ADC1_DMA_PRIORITY)            |
      DMA_CTRL_TRIG_CHAIN_TO(adcp->dma2->chnidx)                  |
      DMA_CTRL_TRIG_EN;
    adcp->dma->channel->AL1_CTRL =
      (adcp->dmamode & ~DMA_CTRL_TRIG_CHAIN_TO_Msk) |
      DMA_CTRL_TRIG_CHAIN_TO(adcp->dma2->chnidx);

    /* Enable DMA channel interrupts, the main channel interrupt serves
       its errors and the second channel completion terminates the
       conversion.*/
    dmaChannelEnableInterruptOnCoreX(adcp->dma, adcp->dmacore);
    dmaChannelEnableInterruptOnCoreX(adcp->dma2, adcp->dmacore);

    /* Enable DMA channel.*/
    dmaChannelEnableX(adcp->dma);
  }

  /* Wait for ADC ready before starting conversion.*/
  while ((adcp->adc->CS & ADC_CS_READY) == 0U) {
  }

  /* Start continuous conversion (second step: add START_MANY).*/
  adcp->adc->CS = cs_val | ADC_CS_START_MANY;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Stops an ongoing conversion.
 * @details Both DMA channels are quiesced and the temperature sensor
 *          bias is disabled when it had been enabled on behalf of the
 *          group, this also covers the terminal error paths which stop
 *          the conversion from the ISR.
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 *
 * @notapi
 */
void adc_lld_stop_conversion(hal_adc_driver_c *adcp) {

  /* Stop conversions. Using CLR alias for atomic bit clear.*/
  adcp->adc->CLR.CS = ADC_CS_START_MANY;

  /* The second channel is disabled first so that a completion of the
     main channel cannot chain into it during the teardown.*/
  dmaChannelDisableX(adcp->dma2);
  dmaChannelDisableInterruptX(adcp->dma2);

  /* Disable DMA channel.*/
  dmaChannelDisableX(adcp->dma);
  dmaChannelDisableInterruptX(adcp->dma);

  /* The temperature sensor bias is kept enabled only while its group
     is converting.*/
  if (adcp->ts_owned) {
    adcp->adc->CLR.CS = ADC_CS_TS_EN;
    adcp->ts_owned = false;
  }

  /* Disable FIFO.*/
  adcp->adc->FCS = 0U;

  /* Drain FIFO.*/
  adc_lld_drain_fifo(adcp->adc);
}

/**
 * @brief   Enables the temperature sensor.
 * @note    This is an RP-only functionality.
 * @note    This function is meant to be called after @p drvStart().
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 *
 * @notapi
 */
void adcRPEnableTS(hal_adc_driver_c *adcp) {

  adcp->adc->SET.CS = ADC_CS_TS_EN;
}

/**
 * @brief   Disables the temperature sensor.
 * @note    This is an RP-only functionality.
 * @note    This function is meant to be called after @p drvStart().
 *
 * @param[in] adcp      pointer to the @p hal_adc_driver_c object
 *
 * @notapi
 */
void adcRPDisableTS(hal_adc_driver_c *adcp) {

  adcp->adc->CLR.CS = ADC_CS_TS_EN;
}

/**
 * @brief   Configures a GPIO pin for ADC input.
 * @note    Disables digital I/O and pulls for proper analog operation.
 *
 * @param[in] gpio      GPIO pin number (26-29 RP2040, 26-29/40-47 RP2350)
 *
 * @api
 */
void adcRPGpioInit(uint32_t gpio) {
  uint32_t padbits;

  /* Validate GPIO range. NUM_CHANNELS includes the temperature sensor
     which has no GPIO pin, hence the -1.*/
  chDbgCheck(gpio >= RP_ADC_BASE_PIN);
  chDbgCheck(gpio < (RP_ADC_BASE_PIN + RP_ADC_NUM_CHANNELS - 1U));

  /* FUNCSEL = NULL (31): disconnect digital output driver.*/
  IO_BANK0->GPIO[gpio].CTRL = 31U;

  /* Disable pulls and digital input, enable output disable. The same
     write also releases the RP2350 pad isolation latch, which would
     otherwise keep the reset-state pull-down on the analog input.*/
  padbits = PADS_BANK0->GPIO[gpio];
  padbits &= ~(PADS_GPIO_PUE | PADS_GPIO_PDE | PADS_GPIO_IE | PADS_GPIO_ISO);
  padbits |= PADS_GPIO_OD;
  PADS_BANK0->GPIO[gpio] = padbits;
}

#endif /* HAL_USE_ADC == TRUE */

/** @} */
