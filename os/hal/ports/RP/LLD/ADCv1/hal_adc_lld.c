/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio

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
 * @brief   RP2040/RP2350 ADC subsystem low level driver source.
 *
 * @addtogroup ADC
 * @{
 */

#include "hal.h"

#if HAL_USE_ADC || defined(__DOXYGEN__)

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
#if RP_ADC_USE_ADC1 || defined(__DOXYGEN__)
ADCDriver ADCD1;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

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
 * @brief   Wakes up the conversion waiter, if any.
 * @note    Called with the system lock held.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 * @param[in] msg       the wakeup message
 */
static void adc_lld_wakeup_i(ADCDriver *adcp, msg_t msg) {

#if ADC_USE_WAIT == TRUE
  osalThreadResumeI(&adcp->thread, msg);
#else
  (void)adcp;
  (void)msg;
#endif
}

/**
 * @brief   Takes the conversion waiter, if any.
 * @details Used when a callback is due: the waiter is taken in the same
 *          critical section which ends the conversion and resumed after
 *          the callback. The driver is ready during the callback, another
 *          core can start a new conversion and wait on it, that waiter must
 *          not be woken by the end of the previous conversion.
 * @note    Called with the system lock held.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 * @return              The waiter reference, @p NULL if none.
 */
static thread_reference_t adc_lld_take_waiter_i(ADCDriver *adcp) {
#if ADC_USE_WAIT == TRUE
  thread_reference_t tr = adcp->thread;

  adcp->thread = NULL;

  return tr;
#else
  (void)adcp;

  return NULL;
#endif
}

/**
 * @brief   Resumes a waiter taken by @p adc_lld_take_waiter_i().
 * @note    Called with the system lock held.
 *
 * @param[in,out] trp   pointer to the waiter reference
 * @param[in] msg       the wakeup message
 */
static void adc_lld_resume_waiter_i(thread_reference_t *trp, msg_t msg) {

#if ADC_USE_WAIT == TRUE
  osalThreadResumeI(trp, msg);
#else
  (void)trp;
  (void)msg;
#endif
}

/**
 * @brief   Terminates the conversion on an error, locked part.
 * @details Stops the conversion and performs the state transitions of
 *          @p _adc_isr_error_code() which precede the callback.
 * @note    Called with the system lock held on an active conversion.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 * @param[out] trp      the waiter to be resumed after the callback, see
 *                      @p adc_lld_take_waiter_i()
 * @return              The error callback to be invoked after unlocking,
 *                      @p NULL if none.
 */
static adcerrorcallback_t adc_lld_error_i(ADCDriver *adcp,
                                          thread_reference_t *trp) {
  adcerrorcallback_t ecb = adcp->grpp->error_cb;

  adc_lld_stop_conversion(adcp);
  if (ecb != NULL) {
    adcp->state = ADC_ERROR;
    *trp = adc_lld_take_waiter_i(adcp);
  }
  else {
    adcp->state = ADC_READY;
    adcp->grpp  = NULL;
    adc_lld_wakeup_i(adcp, MSG_TIMEOUT);
  }

  return ecb;
}

/**
 * @brief   Terminates the conversion on an error, callback part.
 * @details Invokes the error callback outside the critical section then
 *          completes the state transitions of @p _adc_isr_error_code().
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 * @param[in] ecb       error callback returned by @p adc_lld_error_i()
 * @param[in] emask     the errors mask
 * @param[in,out] trp   the waiter taken by @p adc_lld_error_i()
 */
static void adc_lld_error_cb(ADCDriver *adcp, adcerrorcallback_t ecb,
                             adcerror_t emask, thread_reference_t *trp) {

  if (ecb != NULL) {
    ecb(adcp, emask);

    osalSysLockFromISR();
    if (adcp->state == ADC_ERROR) {
      adcp->state = ADC_READY;
      adcp->grpp  = NULL;
    }
    adc_lld_resume_waiter_i(trp, MSG_TIMEOUT);
    osalSysUnlockFromISR();
  }
}

/**
 * @brief   Returns the ADC-level errors of the conversion.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 * @return              The errors mask.
 */
static adcerror_t adc_lld_get_errors(ADCDriver *adcp) {
  adcerror_t emask = 0U;

  if ((adcp->adc->FCS & ADC_FCS_OVER) != 0U) {
    emask |= ADC_ERR_OVERFLOW;
  }
  if ((adcp->adc->CS & ADC_CS_ERR_STICKY) != 0U) {
    emask |= ADC_ERR_CONVERSION;
  }

  return emask;
}

/**
 * @brief   ADC data DMA channel service routine.
 * @details In circular mode the completion of the data channel re-arms it
 *          and reports the completed half or the full buffer. In linear
 *          mode only the errors of the data transfer are served here, the
 *          conversion is completed by the stop channel, see
 *          @p adc_lld_serve_stop_interrupt().
 * @note    The DMA dispatcher acknowledges the event and samples the
 *          channel before this routine runs, the event can therefore be
 *          stale: the conversion may have been stopped, or stopped and
 *          restarted, in between. The driver state, the conversion kind
 *          and the live channel state are checked, the channel re-armed
 *          and the driver state changed in one critical section, an
 *          event not matching the live conversion is dropped. A
 *          completion of the circular data channel is real only while
 *          the channel is idle: a restarted conversion keeps its channel
 *          busy until its own completion, which is then served by this
 *          event and its own interrupt is discarded before the channel is
 *          re-armed.
 * @note    The callbacks are invoked outside the critical section. The
 *          driver state is checked again after unlocking, a stop served
 *          at the unlock suppresses the callback, a stop from another
 *          context racing with the callback invocation itself can still
 *          be followed by it once.
 *
 * @param[in] p         parameter for the registered function
 * @param[in] ct        content of the CTRL_TRIG register
 */
static void adc_lld_serve_dma_interrupt(void *p, uint32_t ct) {
  ADCDriver *adcp = (ADCDriver *)p;
  const ADCConversionGroup *grpp;
  thread_reference_t tr = NULL;
  adccallback_t cb = NULL;
  adcerrorcallback_t ecb = NULL;
  adcerror_t emask = 0U;
  bool full = false;

  osalSysLockFromISR();

  grpp = adcp->grpp;
  if ((adcp->state == ADC_ACTIVE) && (grpp != NULL)) {
    /* DMA errors handling.*/
    if ((ct & (DMA_CTRL_TRIG_READ_ERROR | DMA_CTRL_TRIG_WRITE_ERROR)) != 0U) {
      emask = ADC_ERR_DMAFAILURE;
    }
    /* Linear conversions are completed by the stop channel, circular
       completions are real only with the data channel idle.*/
    else if (grpp->circular &&
             ((adcp->dma->channel->CTRL_TRIG & DMA_CTRL_TRIG_BUSY) == 0U)) {
      /* Check for ADC-level errors during transfer.*/
      emask = adc_lld_get_errors(adcp);
      if (emask == 0U) {
        /* Circular mode: re-arm DMA before callback.*/
        size_t total = (size_t)grpp->num_channels * adcp->depth;
        adcsample_t *dest;
        size_t count;

        if (adcp->depth > 1U) {
          /* Double-buffer mode with half-transfer notifications.*/
          size_t half_count = total / 2U;
          if (!adcp->half) {
            /* First half complete, re-arm DMA for second half.*/
            adcp->half = true;
            dest = adcp->samples + half_count;
            count = total - half_count;
          }
          else {
            /* Second half complete, re-arm DMA for first half.*/
            adcp->half = false;
            dest = adcp->samples;
            count = half_count;
            full = true;
          }
        }
        else {
          /* Depth of one: no half buffer, the full buffer is re-armed.*/
          dest = adcp->samples;
          count = total;
          full = true;
        }

        /* A completion of this channel still pending here is the one being
           served, taken by the stale event of an earlier conversion. It is
           discarded while the channel is idle: the DMA dispatcher would
           otherwise serve it on the running channel and pause it.*/
        adcp->dma->dma->INTS0 = adcp->dma->chnmask;
        adcp->dma->dma->INTS1 = adcp->dma->chnmask;

        dmaChannelSetDestinationX(adcp->dma, (uint32_t)dest);
        dmaChannelSetCounterX(adcp->dma, (uint32_t)count);
        dmaChannelSetModeX(adcp->dma, adcp->dmamode);
        dmaChannelEnableX(adcp->dma);

        /* Callback captured under the lock, the full buffer callback
           sees the ADC_COMPLETE state, see _adc_isr_full_code().*/
        cb = grpp->end_cb;
        if (full && (cb != NULL)) {
          adcp->state = ADC_COMPLETE;
        }
      }
    }
    else {
      /* Stale or linear completion event, nothing to do.*/
    }

    if (emask != 0U) {
      ecb = adc_lld_error_i(adcp, &tr);
    }
  }

  osalSysUnlockFromISR();

  if (emask != 0U) {
    adc_lld_error_cb(adcp, ecb, emask, &tr);
  }
  /* A stop requested while the lock was held, for example by an
     interrupt masked by it, is served at the unlock: the callback is
     skipped if the conversion is no longer the one which completed.*/
  else if ((cb != NULL) &&
           (adcp->state == (full ? ADC_COMPLETE : ADC_ACTIVE)) &&
           (adcp->grpp == grpp)) {
    cb(adcp);
    if (full) {
      osalSysLockFromISR();
      if (adcp->state == ADC_COMPLETE) {
        adcp->state = ADC_ACTIVE;
      }
      osalSysUnlockFromISR();
    }
  }
}

/**
 * @brief   ADC stop DMA channel service routine.
 * @details Completes linear conversions. The stop channel is chained to
 *          the data channel and clears START_MANY with a single transfer
 *          after the end of the data transfer, its completion therefore
 *          follows the completion of the data transfer. The ADC is
 *          stopped when this routine runs, the FIFO status checked here
 *          covers the transfer and the conversions up to the stop
 *          transfer, not the conversions which would otherwise continue
 *          until the completion is served, whatever its latency.
 * @note    The conversion already in progress when the stop channel clears
 *          START_MANY still completes, an error in that conversion is
 *          reported as @p ADC_ERR_CONVERSION although it is not part of
 *          the transfer.
 * @note    The conversions continue until the stop transfer, if that
 *          transfer is delayed until they fill the FIFO an overflow is
 *          reported.
 * @note    The event can be stale, see @p adc_lld_serve_dma_interrupt().
 *          A successful stop transfer is real only with START_MANY clear:
 *          every conversion start sets it in the critical section which
 *          also makes the driver active, only the stop transfer clears it
 *          while the driver stays active.
 *
 * @param[in] p         parameter for the registered function
 * @param[in] ct        content of the CTRL_TRIG register
 */
static void adc_lld_serve_stop_interrupt(void *p, uint32_t ct) {
  ADCDriver *adcp = (ADCDriver *)p;
  const ADCConversionGroup *grpp;
  thread_reference_t tr = NULL;
  adccallback_t cb = NULL;
  adcerrorcallback_t ecb = NULL;
  adcerror_t emask = 0U;

  osalSysLockFromISR();

  grpp = adcp->grpp;
  if ((adcp->state == ADC_ACTIVE) && (grpp != NULL) && !grpp->circular) {
    if ((ct & (DMA_CTRL_TRIG_READ_ERROR | DMA_CTRL_TRIG_WRITE_ERROR)) != 0U) {
      /* The stop transfer failed, the ADC is only stopped by the error
         handling below.*/
      emask = ADC_ERR_DMAFAILURE | adc_lld_get_errors(adcp);
      ecb = adc_lld_error_i(adcp, &tr);
    }
    else if ((adcp->adc->CS & ADC_CS_START_MANY) == 0U) {
      emask = adc_lld_get_errors(adcp);
      if (emask != 0U) {
        ecb = adc_lld_error_i(adcp, &tr);
      }
      else {
        /* End conversion, see _adc_isr_full_code().*/
        adc_lld_stop_conversion(adcp);
        adcp->state = ADC_READY;
        cb = grpp->end_cb;
        if (cb == NULL) {
          adcp->grpp = NULL;
          adc_lld_wakeup_i(adcp, MSG_OK);
        }
        else {
          tr = adc_lld_take_waiter_i(adcp);
        }
      }
    }
    else {
      /* Stale event, a new conversion is running.*/
    }
  }

  osalSysUnlockFromISR();

  if (emask != 0U) {
    adc_lld_error_cb(adcp, ecb, emask, &tr);
  }
  /* The conversion is complete, its callback is invoked then its waiter
     is woken, as _adc_isr_full_code() does. The waiter was taken with the
     end of the conversion, a conversion started during the callback from
     the other core has its own.*/
  else if (cb != NULL) {
    cb(adcp);

    osalSysLockFromISR();
    if ((adcp->state == ADC_READY) && (adcp->grpp == grpp)) {
      adcp->grpp = NULL;
    }
    adc_lld_resume_waiter_i(&tr, MSG_OK);
    osalSysUnlockFromISR();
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

#if RP_ADC_USE_ADC1
  /* Driver initialization.*/
  adcObjectInit(&ADCD1);
  ADCD1.adc     = ADC;
  ADCD1.dma     = NULL;
  ADCD1.dmastop = NULL;
  ADCD1.dmamode = DMA_CTRL_TRIG_DATA_SIZE_HWORD |
                  DMA_CTRL_TRIG_INCR_WRITE      |
                  DMA_CTRL_TRIG_TREQ_ADC        |
#if RP_ADC_ADC1_DMA_PRIORITY > 0
                  DMA_CTRL_TRIG_HIGH_PRIORITY   |
#endif
                  0U;
  ADCD1.csstop  = 0U;
  ADCD1.half    = false;
#endif
}

/**
 * @brief   Configures and activates the ADC peripheral.
 * @details Two DMA channels are claimed: the data channel draining the
 *          ADC FIFO and the stop channel which linear conversions chain
 *          to the data channel.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t adc_lld_start(ADCDriver *adcp) {

  /* If in stopped state then enables the ADC and DMA clocks.*/
  if (adcp->state == ADC_STOP) {
#if RP_ADC_USE_ADC1
    if (&ADCD1 == adcp) {
      /* Allocate DMA channels.*/
      adcp->dma = dmaChannelAllocI(RP_DMA_CHANNEL_ID_ANY,
                                  RP_ADC_ADC1_DMA_IRQ_PRIORITY,
                                  adc_lld_serve_dma_interrupt,
                                  (void *)adcp);
      if (adcp->dma == NULL) {
        return HAL_RET_NO_RESOURCE;
      }
      adcp->dmastop = dmaChannelAllocI(RP_DMA_CHANNEL_ID_ANY,
                                       RP_ADC_ADC1_DMA_IRQ_PRIORITY,
                                       adc_lld_serve_stop_interrupt,
                                       (void *)adcp);
      if (adcp->dmastop == NULL) {
        dmaChannelFreeI(adcp->dma);
        adcp->dma = NULL;
        return HAL_RET_NO_RESOURCE;
      }

      /* The allocation enabled this core's DMA vector, the channel
         interrupts are routed to it by adc_lld_start_conversion().*/
      adcp->dmacore = SIO->CPUID;

      /* Reset ADC peripheral.*/
      rp_peripheral_reset(RESETS_ALLREG_ADC);
      rp_peripheral_unreset(RESETS_ALLREG_ADC);

      /* Enable ADC.*/
      adcp->adc->CS = ADC_CS_EN;

      /* Wait for ADC ready.*/
      while ((adcp->adc->CS & ADC_CS_READY) == 0U) {
      }

      /* Clear any pending FIFO errors.*/
      adcp->adc->FCS = ADC_FCS_UNDER | ADC_FCS_OVER;

      /* Drain any samples in FIFO.*/
      adc_lld_drain_fifo(adcp->adc);

      /* Set DMA source to ADC FIFO (constant across conversions).*/
      dmaChannelSetSourceX(adcp->dma, (uint32_t)&adcp->adc->FIFO);

      /* The stop channel transfers a single word from csstop to CS
         (constant across conversions).*/
      dmaChannelSetSourceX(adcp->dmastop, (uint32_t)&adcp->csstop);
      dmaChannelSetDestinationX(adcp->dmastop, (uint32_t)&adcp->adc->CS);
      dmaChannelSetCounterX(adcp->dmastop, 1U);
    }
#endif /* RP_ADC_USE_ADC1 */
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the ADC peripheral.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adc_lld_stop(ADCDriver *adcp) {

  /* If in ready state then disables the ADC peripheral and clock.*/
  if (adcp->state == ADC_READY) {
#if RP_ADC_USE_ADC1
    if (&ADCD1 == adcp) {
      /* The DMA interrupts belong to the core that started the driver. The
         end of a linear conversion makes the driver ready before its
         callback is invoked: on another core the stop would not exclude
         the DMA handler and could leave it accessing a DMA placed under
         reset, which hangs the core.*/
      osalDbgAssert(SIO->CPUID == adcp->dmacore, "wrong core");

      /* Stop conversions. NOTE: CLR alias may also clear W1C ERR_STICKY
         as a side-effect; acceptable during shutdown.*/
      adcp->adc->CLR.CS = ADC_CS_START_MANY | ADC_CS_TS_EN;

      /* Disable FIFO and DMA.*/
      adcp->adc->FCS = 0U;

      /* Drain FIFO.*/
      adc_lld_drain_fifo(adcp->adc);

      /* Disable ADC.*/
      adcp->adc->CS = 0U;

      /* Release DMA channels.*/
      dmaChannelFreeI(adcp->dmastop);
      adcp->dmastop = NULL;
      dmaChannelFreeI(adcp->dma);
      adcp->dma = NULL;

      /* Hold ADC in reset to gate the peripheral clock.*/
      rp_peripheral_reset(RESETS_ALLREG_ADC);
    }
#endif
  }
}

/**
 * @brief   Starts an ADC conversion.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adc_lld_start_conversion(ADCDriver *adcp) {
  uint32_t cs_val;
  uint32_t fcs_val;
  uint32_t mode;
  uint32_t dma_count;
  const ADCConversionGroup *grpp = adcp->grpp;

  /* A channel left running by a previous conversion is aborted before
     being reprogrammed: on a busy channel a trigger does not reload the
     transfer count and a WRITE_ADDR write moves the running sequence.
     The stop channel goes first so that it cannot be chained into.*/
  dmaChannelDisableX(adcp->dmastop);
  dmaChannelDisableX(adcp->dma);

  /* Clear any previous errors (SET alias writes 1 to W1C bits).*/
  adcp->adc->SET.CS = ADC_CS_ERR_STICKY;
  adcp->adc->FCS = ADC_FCS_UNDER | ADC_FCS_OVER;

  /* Drain FIFO.*/
  adc_lld_drain_fifo(adcp->adc);

  /* Build CS register value.*/
  cs_val = ADC_CS_EN |
           ((grpp->channel << ADC_CS_AINSEL_POS) & ADC_CS_AINSEL_MASK);

  /* Enable temperature sensor if needed.*/
  if (grpp->ts_enabled) {
    cs_val |= ADC_CS_TS_EN;
  }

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
  fcs_val = ADC_FCS_EN | ADC_FCS_DREQ_EN | (1U << ADC_FCS_THRESH_POS);
  adcp->adc->FCS = fcs_val;

  /* DMA setup.*/
  mode = adcp->dmamode;
  adcp->half = false;

  /* Circular with depth > 1: DMA first half, ISR re-arms second half.
     Otherwise: DMA full buffer.*/
  if (grpp->circular && (adcp->depth > 1U)) {
    dma_count = ((uint32_t)grpp->num_channels * (uint32_t)adcp->depth) / 2U;
  }
  else {
    dma_count = (uint32_t)grpp->num_channels * (uint32_t)adcp->depth;
  }

  /* Configure DMA transfer (source address set once in adc_lld_start).*/
  dmaChannelSetDestinationX(adcp->dma, (uint32_t)adcp->samples);
  dmaChannelSetCounterX(adcp->dma, dma_count);
  if (grpp->circular) {
    dmaChannelSetModeX(adcp->dma, mode);
  }
  else {
    /* Linear conversion, the ADC is free-running and would keep filling
       the FIFO after the last transfer until the completion interrupt
       is served, overflowing it if the interrupt is served late. The
       data channel chains into the stop channel which clears START_MANY
       right after the end of the transfer.
       NOTE: rp_dma.h offers no helper accepting a chain target,
       dmaChannelSetModeX() enforces self-chaining, the control registers
       are therefore programmed directly through the channel pointers.
       The AL1_CTRL alias is not a trigger register so the stop channel
       can be armed enabled without being started, only the chain event
       raised by the data channel completion starts it.*/
    adcp->dmastop->channel->AL1_CTRL =
      DMA_CTRL_TRIG_DATA_SIZE_WORD                        |
      DMA_CTRL_TRIG_TREQ_PERMANENT                        |
      (mode & DMA_CTRL_TRIG_HIGH_PRIORITY)                |
      DMA_CTRL_TRIG_CHAIN_TO(adcp->dmastop->chnidx)       |
      DMA_CTRL_TRIG_EN;
    adcp->dma->channel->AL1_CTRL =
      (mode & ~DMA_CTRL_TRIG_CHAIN_TO_Msk) |
      DMA_CTRL_TRIG_CHAIN_TO(adcp->dmastop->chnidx);

    /* The stop channel completion terminates the conversion.*/
    dmaChannelEnableInterruptOnCoreX(adcp->dmastop, adcp->dmacore);
  }

  /* Enable DMA channel interrupt, on the core owning the DMA vector
     which may not be the calling one.*/
  dmaChannelEnableInterruptOnCoreX(adcp->dma, adcp->dmacore);

  /* Enable DMA channel.*/
  dmaChannelEnableX(adcp->dma);

  /* Wait for ADC ready before starting conversion.*/
  while ((adcp->adc->CS & ADC_CS_READY) == 0U) {
  }

  /* Start continuous conversion (second step: add START_MANY).*/
  adcp->adc->CS = cs_val | ADC_CS_START_MANY;
}

/**
 * @brief   Stops an ongoing conversion.
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adc_lld_stop_conversion(ADCDriver *adcp) {

  /* Stop conversions. Using CLR alias for atomic bit clear.*/
  adcp->adc->CLR.CS = ADC_CS_START_MANY;

  /* The stop channel is disabled first so that a completion of the data
     channel cannot chain into it during the teardown.*/
  dmaChannelDisableX(adcp->dmastop);
  dmaChannelDisableInterruptX(adcp->dmastop);

  /* Disable DMA channel.*/
  dmaChannelDisableX(adcp->dma);
  dmaChannelDisableInterruptX(adcp->dma);

  /* Disable FIFO.*/
  adcp->adc->FCS = 0U;

  /* Drain FIFO.*/
  adc_lld_drain_fifo(adcp->adc);
}

/**
 * @brief   Enables the temperature sensor.
 * @note    Must be called after @p adcStart().
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adcRPEnableTS(ADCDriver *adcp) {

  adcp->adc->SET.CS = ADC_CS_TS_EN;
}

/**
 * @brief   Disables the temperature sensor.
 * @note    Must be called after @p adcStart().
 *
 * @param[in] adcp      pointer to the @p ADCDriver object
 *
 * @notapi
 */
void adcRPDisableTS(ADCDriver *adcp) {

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
  osalDbgCheck(gpio >= RP_ADC_BASE_PIN);
  osalDbgCheck(gpio < (RP_ADC_BASE_PIN + RP_ADC_NUM_CHANNELS - 1U));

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

#endif /* HAL_USE_ADC */

/** @} */
