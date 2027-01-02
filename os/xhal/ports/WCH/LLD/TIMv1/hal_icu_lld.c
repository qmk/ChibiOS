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
 * @file    TIMv1/hal_icu_lld.c
 * @brief   CH32 ICU subsystem low level driver source.
 *
 * @addtogroup HAL_ICU
 * @{
 */

#include "hal.h"

#if HAL_USE_ICU || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#if (ICU_USE_CONFIGURATIONS != TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Driver default configuration.
 */
static const hal_icu_config_t icu_default_config = {
  .mode           = ICU_INPUT_ACTIVE_HIGH,
  .frequency      = 1000000U,
  .enabled_events = 0U,
  .channel        = ICU_CHANNEL_1,
  .dmaintenr      = 0U,
  .atrlr          = 0U
};
#endif

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if CH32_ICU_USE_TIM1 || defined(__DOXYGEN__)
hal_icu_driver_c ICUD1;
#endif

#if CH32_ICU_USE_TIM2 || defined(__DOXYGEN__)
hal_icu_driver_c ICUD2;
#endif

#if CH32_ICU_USE_TIM3 || defined(__DOXYGEN__)
hal_icu_driver_c ICUD3;
#endif

#if CH32_ICU_USE_TIM4 || defined(__DOXYGEN__)
hal_icu_driver_c ICUD4;
#endif

#if CH32_ICU_USE_TIM5 || defined(__DOXYGEN__)
hal_icu_driver_c ICUD5;
#endif

#if CH32_ICU_USE_TIM8 || defined(__DOXYGEN__)
hal_icu_driver_c ICUD8;
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static bool icu_lld_validate_config(hal_icu_driver_c *icup,
                                    const hal_icu_config_t *cfg) {

  return (bool)(((cfg->mode == ICU_INPUT_ACTIVE_HIGH) ||
                 (cfg->mode == ICU_INPUT_ACTIVE_LOW)) &&
                ((cfg->channel == ICU_CHANNEL_1) ||
                 (cfg->channel == ICU_CHANNEL_2)) &&
                (cfg->frequency != 0U) &&
                (cfg->atrlr <= icup->max_atrlr));
}

static uint32_t icu_lld_events_to_dmaintenr(const hal_icu_config_t *cfg,
                                            icu_events_t events) {
  uint32_t dmaintenr = 0U;

  /* A width is measured from the edge that starts the cycle, and an overflow
     makes both measures invalid, those interrupts are required too.*/
  if ((events & (ICU_EVENT_WIDTH | ICU_EVENT_PERIOD)) != 0U) {
    events |= ICU_EVENT_PERIOD | ICU_EVENT_OVERFLOW;
  }

  if ((events & ICU_EVENT_OVERFLOW) != 0U) {
    dmaintenr |= CH32_TIM_DMAINTENR_UIE;
  }

  if (cfg->channel == ICU_CHANNEL_1) {
    if ((events & ICU_EVENT_PERIOD) != 0U) {
      dmaintenr |= CH32_TIM_DMAINTENR_CC1IE;
    }
    if ((events & ICU_EVENT_WIDTH) != 0U) {
      dmaintenr |= CH32_TIM_DMAINTENR_CC2IE;
    }
  }
  else {
    if ((events & ICU_EVENT_WIDTH) != 0U) {
      dmaintenr |= CH32_TIM_DMAINTENR_CC1IE;
    }
    if ((events & ICU_EVENT_PERIOD) != 0U) {
      dmaintenr |= CH32_TIM_DMAINTENR_CC2IE;
    }
  }

  return dmaintenr;
}

/**
 * @brief   Converts the interrupt flags in ICU events.
 * @details The edges and the overflow served by one interrupt are put in
 *          order using the captured values, the period edge restarts the
 *          counter. A measure that is not certain is not reported.
 * @note    Requires each interrupt to be served within half of the counter
 *          range. If all the pulses are shorter than the interrupt latency and
 *          the periods longer than the counter range then the widths can be
 *          missing until two edges are served separately.
 *
 * @param[in] icup      pointer to a @p hal_icu_driver_c object
 * @return              The events, also those not enabled.
 */
static icu_events_t icu_lld_get_events(hal_icu_driver_c *icup) {
  const hal_icu_config_t *cfg = (const hal_icu_config_t *)icup->config;
  icu_events_t events = 0U;
  uint32_t intfr, clear, widthif, periodif, half;
  uint32_t width = 0U, period = 0U;
  bool active, overflow, lost, restarted, valid;

  if (cfg->channel == ICU_CHANNEL_1) {
    periodif = CH32_TIM_INTFR_CC1IF;
    widthif  = CH32_TIM_INTFR_CC2IF;
  }
  else {
    periodif = CH32_TIM_INTFR_CC2IF;
    widthif  = CH32_TIM_INTFR_CC1IF;
  }

  /* The edges are not followed if only the overflow is notified.*/
  if ((icup->enabled_events & (ICU_EVENT_WIDTH | ICU_EVENT_PERIOD)) == 0U) {
    periodif = 0U;
    widthif  = 0U;
  }

  /* Reading a capture register clears its flag. An edge that comes before the
     reading sets the overcapture flag, one that comes later sets the capture
     flag again.*/
  intfr = icup->tim->INTFR;
  if ((intfr & widthif) != 0U) {
    width = *icup->wccrp;
  }
  if ((intfr & periodif) != 0U) {
    period = *icup->pccrp;
  }
  overflow = (bool)((intfr & CH32_TIM_INTFR_UIF) != 0U);
  lost     = (bool)((icup->tim->INTFR &
                     (CH32_TIM_INTFR_CC1OF | CH32_TIM_INTFR_CC2OF)) != 0U);
  clear    = intfr & CH32_TIM_INTFR_UIF;
  if (lost) {
    /* The order of the edges is not known, those still pending are dropped,
       restarting from the next one.*/
    clear |= CH32_TIM_INTFR_CC1IF | CH32_TIM_INTFR_CC2IF |
             CH32_TIM_INTFR_CC1OF | CH32_TIM_INTFR_CC2OF;
    icup->edge = 0U;
  }
  icup->tim->INTFR = ~clear;

  half   = (icup->tim->ATRLR / 2U) + 1U;
  active = (bool)(icup->state == ICU_ACTIVE);

  if ((intfr & widthif) != 0U) {
    /* The counter has restarted after the width edge if it is behind it. With
       an overflow the width of a cycle already active is valid only if it was
       captured just before.*/
    restarted = (bool)(width > icup->tim->CNT);
    valid     = active && (!overflow || (restarted && (width >= half)));
    if (!lost) {
      if ((intfr & periodif) == 0U) {
        icup->edge = ICU_EVENT_WIDTH;
      }
      else if (restarted) {
        /* Both edges, a period edge came after the width edge.*/
        icup->edge = ICU_EVENT_PERIOD;
      }
      else if ((icup->edge == ICU_EVENT_WIDTH) ||
               ((icup->edge == 0U) &&
                ((icup->enabled_events & ICU_EVENT_WIDTH) != 0U) &&
                ((period - width) >= half))) {
        /* Both edges, the width edge is the last one, the whole pulse is
           here. The edge before them tells it, or the distance of the values:
           in the other order it is the delay of the width interrupt.*/
        icup->edge = ICU_EVENT_WIDTH;
        valid = true;
      }
    }
    if (valid) {
      icup->width = (icucnt_t)(width + 1U);
      events |= ICU_EVENT_WIDTH;
    }
  }
  else if (((intfr & periodif) != 0U) && !lost) {
    icup->edge = ICU_EVENT_PERIOD;
  }

  if (overflow) {
    events |= ICU_EVENT_OVERFLOW;
    icup->state = ICU_WAITING;
  }

  if ((intfr & periodif) != 0U) {
    if (active && !overflow) {
      icup->period = (icucnt_t)(period + 1U);
      events |= ICU_EVENT_PERIOD;
    }
    icup->state = ICU_ACTIVE;
  }

  return events;
}

static bool icu_lld_wait_edge(hal_icu_driver_c *icup) {
  const hal_icu_config_t *cfg = (const hal_icu_config_t *)icup->config;
  uint32_t intfr;
  bool result;

  /* Polled mode so re-enabling interrupts while waiting.*/
  chSysUnlock();

  if (cfg->channel == ICU_CHANNEL_1) {
    while (((intfr = icup->tim->INTFR) &
            (CH32_TIM_INTFR_CC1IF | CH32_TIM_INTFR_UIF)) == 0U) {
    }
  }
  else {
    while (((intfr = icup->tim->INTFR) &
            (CH32_TIM_INTFR_CC2IF | CH32_TIM_INTFR_UIF)) == 0U) {
    }
  }

  result = (bool)((intfr & CH32_TIM_INTFR_UIF) != 0U);

  chSysLock();

  icup->tim->INTFR = ~(CH32_TIM_INTFR_CC1IF |
                       CH32_TIM_INTFR_CC2IF |
                       CH32_TIM_INTFR_UIF);

  return result;
}

/**
 * @brief   Applies a validated configuration.
 *
 * @param[in] icup      pointer to a @p hal_icu_driver_c object
 * @param[in] cfg       pointer to the configuration
 * @return              The operation result.
 * @retval false        if the configuration has been applied.
 * @retval true         if the frequency is not possible, nothing has been
 *                      written.
 */
static bool icu_lld_configure(hal_icu_driver_c *icup,
                              const hal_icu_config_t *cfg) {
  uint32_t psc;

  psc = (icup->clock / cfg->frequency) - 1U;
  if ((psc > 0xFFFFU) ||
      (((psc + 1U) * cfg->frequency) != icup->clock)) {
    return true;
  }

  icup->width          = 0U;
  icup->period         = 0U;
  icup->enabled_events = cfg->enabled_events & ICU_EVENT_ALL;
  icup->events         = 0U;

  /* The channels and the slave mode are switched off first, their settings
     can only change in that state.*/
  icup->tim->CTLR1     = 0U;
  icup->tim->CCER      = 0U;
  icup->tim->SMCFGR    = 0U;
  icup->tim->CHCVR[0]  = 0U;
  icup->tim->CHCVR[1]  = 0U;
  icup->tim->CNT       = 0U;
  icup->tim->INTFR     = 0U;
  icup->tim->DMAINTENR = cfg->dmaintenr & ~CH32_TIM_DMAINTENR_IRQ_MASK;

  icup->tim->PSC = psc;
  if (cfg->atrlr == 0U) {
    icup->tim->ATRLR = icup->max_atrlr;
  }
  else {
    icup->tim->ATRLR = cfg->atrlr;
  }

  if (cfg->channel == ICU_CHANNEL_1) {
    icup->tim->CHCTLR1 = CH32_TIM_CHCTLR1_CC1S(1) |
                         CH32_TIM_CHCTLR1_CC2S(2);
    icup->tim->SMCFGR = CH32_TIM_SMCFGR_TS(5) | CH32_TIM_SMCFGR_SMS(4);

    if (cfg->mode == ICU_INPUT_ACTIVE_HIGH) {
      icup->tim->CCER = CH32_TIM_CCER_CC1E |
                        CH32_TIM_CCER_CC2E | CH32_TIM_CCER_CC2P;
    }
    else {
      icup->tim->CCER = CH32_TIM_CCER_CC1E | CH32_TIM_CCER_CC1P |
                        CH32_TIM_CCER_CC2E;
    }

    icup->wccrp = &icup->tim->CHCVR[1];
    icup->pccrp = &icup->tim->CHCVR[0];
  }
  else {
    icup->tim->CHCTLR1 = CH32_TIM_CHCTLR1_CC1S(2) |
                         CH32_TIM_CHCTLR1_CC2S(1);
    icup->tim->SMCFGR = CH32_TIM_SMCFGR_TS(6) | CH32_TIM_SMCFGR_SMS(4);

    if (cfg->mode == ICU_INPUT_ACTIVE_HIGH) {
      icup->tim->CCER = CH32_TIM_CCER_CC1E | CH32_TIM_CCER_CC1P |
                        CH32_TIM_CCER_CC2E;
    }
    else {
      icup->tim->CCER = CH32_TIM_CCER_CC1E |
                        CH32_TIM_CCER_CC2E | CH32_TIM_CCER_CC2P;
    }

    icup->wccrp = &icup->tim->CHCVR[0];
    icup->pccrp = &icup->tim->CHCVR[1];
  }

  icup->tim->DMAINTENR |= icu_lld_events_to_dmaintenr(cfg,
                                                      icup->enabled_events);

  return false;
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level ICU driver initialization.
 *
 * @notapi
 */
void icu_lld_init(void) {

#if CH32_ICU_USE_TIM1
  icuObjectInit(&ICUD1);
  ICUD1.tim       = CH32_TIM1;
  ICUD1.max_atrlr = (CH32_TIM1_IS_32BITS == TRUE) ? 0xFFFFFFFFU : 0xFFFFU;
#endif

#if CH32_ICU_USE_TIM2
  icuObjectInit(&ICUD2);
  ICUD2.tim       = CH32_TIM2;
  ICUD2.max_atrlr = (CH32_TIM2_IS_32BITS == TRUE) ? 0xFFFFFFFFU : 0xFFFFU;
#endif

#if CH32_ICU_USE_TIM3
  icuObjectInit(&ICUD3);
  ICUD3.tim       = CH32_TIM3;
  ICUD3.max_atrlr = (CH32_TIM3_IS_32BITS == TRUE) ? 0xFFFFFFFFU : 0xFFFFU;
#endif

#if CH32_ICU_USE_TIM4
  icuObjectInit(&ICUD4);
  ICUD4.tim       = CH32_TIM4;
  ICUD4.max_atrlr = (CH32_TIM4_IS_32BITS == TRUE) ? 0xFFFFFFFFU : 0xFFFFU;
#endif

#if CH32_ICU_USE_TIM5
  icuObjectInit(&ICUD5);
  ICUD5.tim       = CH32_TIM5;
  ICUD5.max_atrlr = (CH32_TIM5_IS_32BITS == TRUE) ? 0xFFFFFFFFU : 0xFFFFU;
#endif

#if CH32_ICU_USE_TIM8
  icuObjectInit(&ICUD8);
  ICUD8.tim       = CH32_TIM8;
  ICUD8.max_atrlr = (CH32_TIM8_IS_32BITS == TRUE) ? 0xFFFFFFFFU : 0xFFFFU;
#endif
}

/**
 * @brief   Configures and activates the ICU peripheral.
 *
 * @param[in] icup      pointer to a @p hal_icu_driver_c object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t icu_lld_start(hal_icu_driver_c *icup) {
  const hal_icu_config_t *cfg;

  cfg = (const hal_icu_config_t *)icup->config;
  if (cfg == NULL) {
    cfg = icu_lld_selcfg(icup, 0U);
  }
  if ((cfg == NULL) || !icu_lld_validate_config(icup, cfg)) {
    return HAL_RET_CONFIG_ERROR;
  }

  icup->config = cfg;

#if CH32_ICU_USE_TIM1
  if (&ICUD1 == icup) {
    rccEnableTIM1(true);
    rccResetTIM1();
    icup->clock = CH32_TIM1_CLOCK;
  }
#endif

#if CH32_ICU_USE_TIM2
  if (&ICUD2 == icup) {
    rccEnableTIM2(true);
    rccResetTIM2();
    icup->clock = CH32_TIM2_CLOCK;
  }
#endif

#if CH32_ICU_USE_TIM3
  if (&ICUD3 == icup) {
    rccEnableTIM3(true);
    rccResetTIM3();
    icup->clock = CH32_TIM3_CLOCK;
  }
#endif

#if CH32_ICU_USE_TIM4
  if (&ICUD4 == icup) {
    rccEnableTIM4(true);
    rccResetTIM4();
    icup->clock = CH32_TIM4_CLOCK;
  }
#endif

#if CH32_ICU_USE_TIM5
  if (&ICUD5 == icup) {
    rccEnableTIM5(true);
    rccResetTIM5();
    icup->clock = CH32_TIM5_CLOCK;
  }
#endif

#if CH32_ICU_USE_TIM8
  if (&ICUD8 == icup) {
    rccEnableTIM8(true);
    rccResetTIM8();
    icup->clock = CH32_TIM8_CLOCK;
  }
#endif

  if (icu_lld_configure(icup, cfg)) {
    icu_lld_stop(icup);
    return HAL_RET_CONFIG_ERROR;
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the ICU peripheral.
 *
 * @param[in] icup      pointer to a @p hal_icu_driver_c object
 *
 * @notapi
 */
void icu_lld_stop(hal_icu_driver_c *icup) {

  icup->tim->CTLR1     = 0U;
  icup->tim->DMAINTENR = 0U;
  icup->tim->INTFR     = 0U;

#if CH32_ICU_USE_TIM1
  if (&ICUD1 == icup) {
    rccDisableTIM1();
  }
#endif

#if CH32_ICU_USE_TIM2
  if (&ICUD2 == icup) {
    rccDisableTIM2();
  }
#endif

#if CH32_ICU_USE_TIM3
  if (&ICUD3 == icup) {
    rccDisableTIM3();
  }
#endif

#if CH32_ICU_USE_TIM4
  if (&ICUD4 == icup) {
    rccDisableTIM4();
  }
#endif

#if CH32_ICU_USE_TIM5
  if (&ICUD5 == icup) {
    rccDisableTIM5();
  }
#endif

#if CH32_ICU_USE_TIM8
  if (&ICUD8 == icup) {
    rccDisableTIM8();
  }
#endif
}

const hal_icu_config_t *icu_lld_setcfg(hal_icu_driver_c *icup,
                                       const hal_icu_config_t *config) {

  if (config == NULL) {
    return icu_lld_selcfg(icup, 0U);
  }

  if (!icu_lld_validate_config(icup, config)) {
    return NULL;
  }

  /* Live reconfiguration, there is no capture going on in this state.*/
  if ((icup->state == HAL_DRV_STATE_READY) &&
      icu_lld_configure(icup, config)) {
    return NULL;
  }

  return config;
}

const hal_icu_config_t *icu_lld_selcfg(hal_icu_driver_c *icup,
                                       unsigned cfgnum) {

#if ICU_USE_CONFIGURATIONS == TRUE
  extern const icu_configurations_t icu_configurations;

  if (cfgnum >= icu_configurations.cfgsnum) {
    return NULL;
  }

  return icu_lld_setcfg(icup, &icu_configurations.cfgs[cfgnum]);
#else
  if (cfgnum != 0U) {
    return NULL;
  }

  return icu_lld_setcfg(icup, &icu_default_config);
#endif
}

void icu_lld_set_callback(hal_icu_driver_c *icup, drv_cb_t cb) {
  (void)icup;
  (void)cb;
}

/**
 * @brief   Starts the input capture.
 *
 * @param[in] icup      pointer to a @p hal_icu_driver_c object
 *
 * @notapi
 */
void icu_lld_start_capture(hal_icu_driver_c *icup) {

  icup->edge = 0U;

  /* With URS set the update event made here loads the registers but does not
     set UIF and does not make a DMA request.*/
  icup->tim->CTLR1  = CH32_TIM_CTLR1_URS;
  icup->tim->SWEVGR = CH32_TIM_SWEVGR_UG;
  icup->tim->INTFR  = 0U;
  icup->tim->CTLR1  = CH32_TIM_CTLR1_URS | CH32_TIM_CTLR1_CEN;
}

/**
 * @brief   Waits for a completed capture.
 *
 * @param[in] icup      pointer to a @p hal_icu_driver_c object
 * @return              The capture status.
 * @retval false        if the capture is successful.
 * @retval true         if a timer overflow occurred.
 *
 * @notapi
 */
bool icu_lld_wait_capture(hal_icu_driver_c *icup) {

  if (icup->state == ICU_WAITING) {
    if (icu_lld_wait_edge(icup)) {
      return true;
    }
  }

  return icu_lld_wait_edge(icup);
}

/**
 * @brief   Stops the input capture.
 *
 * @param[in] icup      pointer to a @p hal_icu_driver_c object
 *
 * @notapi
 */
void icu_lld_stop_capture(hal_icu_driver_c *icup) {

  icup->tim->CTLR1      = 0U;
  icup->tim->DMAINTENR &= ~CH32_TIM_DMAINTENR_IRQ_MASK;
  icup->tim->INTFR      = 0U;
}

/**
 * @brief   Enables ICU event notifications.
 *
 * @param[in] icup      pointer to a @p hal_icu_driver_c object
 * @param[in] events    event flags to be enabled
 *
 * @notapi
 */
void icu_lld_enable_events(hal_icu_driver_c *icup, icu_events_t events) {
  const hal_icu_config_t *cfg = (const hal_icu_config_t *)icup->config;
  uint32_t dmaintenr;

  (void)events;

  /* Only the interrupts not already enabled. The flags without notification
     are old, they are dropped, an enabled one could be pending and is left
     alone. The flags are in the same positions of the enable bits.*/
  dmaintenr  = icu_lld_events_to_dmaintenr(cfg, icup->enabled_events);
  dmaintenr &= ~icup->tim->DMAINTENR;
  if (dmaintenr != 0U) {
    icup->tim->INTFR = icup->tim->DMAINTENR & CH32_TIM_DMAINTENR_IRQ_MASK;
  }

  /* If the signal was not followed then the measures start from the next
     cycle.*/
  if ((dmaintenr & icu_lld_events_to_dmaintenr(cfg, ICU_EVENT_PERIOD)) != 0U) {
    icup->edge  = 0U;
    icup->state = ICU_WAITING;
  }

  icup->tim->DMAINTENR |= dmaintenr;
}

/**
 * @brief   Disables ICU event notifications.
 *
 * @param[in] icup      pointer to a @p hal_icu_driver_c object
 * @param[in] events    event flags to be disabled
 *
 * @notapi
 */
void icu_lld_disable_events(hal_icu_driver_c *icup, icu_events_t events) {
  const hal_icu_config_t *cfg = (const hal_icu_config_t *)icup->config;
  uint32_t dmaintenr;

  (void)events;

  /* The events still enabled can need the same interrupts.*/
  dmaintenr  = icup->tim->DMAINTENR & ~CH32_TIM_DMAINTENR_IRQ_MASK;
  dmaintenr |= icu_lld_events_to_dmaintenr(cfg, icup->enabled_events);
  icup->tim->DMAINTENR = dmaintenr;
}

/**
 * @brief   Shared IRQ handler.
 *
 * @param[in] icup      pointer to a @p hal_icu_driver_c object
 *
 * @notapi
 */
void icu_lld_serve_interrupt(hal_icu_driver_c *icup) {
  icu_events_t events;

  /* The lock is required by the timers with two vectors, those can have
     different priorities.*/
  chSysLockFromISR();

  /* A polled capture needs the flags, the vector can be shared with another
     timer.*/
  if (icup->enabled_events != 0U) {
    /* Events are only served while a capture is running, the state is not
       changed otherwise, for example while the driver is stopping.*/
    if ((icup->state == ICU_WAITING) || (icup->state == ICU_ACTIVE)) {
      events = icu_lld_get_events(icup) & icup->enabled_events;
      if (events != 0U) {
        _icu_isr_invoke_cb_i(icup, events);
      }
    }
    else {
      icup->tim->INTFR = 0U;
    }
  }

  chSysUnlockFromISR();
}

#endif /* HAL_USE_ICU */

/** @} */
