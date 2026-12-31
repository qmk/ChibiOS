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
 * @file    TIMv1/hal_pwm_lld.c
 * @brief   CH32 PWM subsystem low level driver source.
 *
 * @addtogroup HAL_PWM
 * @{
 */

#include "hal.h"

#if HAL_USE_PWM || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#if (PWM_USE_CONFIGURATIONS != TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Driver default configuration.
 */
static const hal_pwm_config_t pwm_default_config = {
  .frequency      = 1000000U,
  .period         = 1000U,
  .enabled_events = 0U,
  .channels       = {
    { .mode = PWM_OUTPUT_DISABLED },
    { .mode = PWM_OUTPUT_DISABLED },
    { .mode = PWM_OUTPUT_DISABLED },
    { .mode = PWM_OUTPUT_DISABLED }
  },
  .ctlr2          = 0U,
  .bdtr           = 0U,
  .dmaintenr      = 0U
};
#endif

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if CH32_PWM_USE_TIM1 || defined(__DOXYGEN__)
hal_pwm_driver_c PWMD1;
#endif

#if CH32_PWM_USE_TIM2 || defined(__DOXYGEN__)
hal_pwm_driver_c PWMD2;
#endif

#if CH32_PWM_USE_TIM3 || defined(__DOXYGEN__)
hal_pwm_driver_c PWMD3;
#endif

#if CH32_PWM_USE_TIM4 || defined(__DOXYGEN__)
hal_pwm_driver_c PWMD4;
#endif

#if CH32_PWM_USE_TIM5 || defined(__DOXYGEN__)
hal_pwm_driver_c PWMD5;
#endif

#if CH32_PWM_USE_TIM8 || defined(__DOXYGEN__)
hal_pwm_driver_c PWMD8;
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static uint32_t pwm_lld_events_to_dmaintenr(pwm_events_t events) {
  uint32_t dmaintenr = 0U;

  if ((events & PWM_EVENT_PERIOD) != 0U) {
    dmaintenr |= CH32_TIM_DMAINTENR_UIE;
  }
  if ((events & PWM_EVENT_CHANNEL(0U)) != 0U) {
    dmaintenr |= CH32_TIM_DMAINTENR_CC1IE;
  }
  if ((events & PWM_EVENT_CHANNEL(1U)) != 0U) {
    dmaintenr |= CH32_TIM_DMAINTENR_CC2IE;
  }
  if ((events & PWM_EVENT_CHANNEL(2U)) != 0U) {
    dmaintenr |= CH32_TIM_DMAINTENR_CC3IE;
  }
  if ((events & PWM_EVENT_CHANNEL(3U)) != 0U) {
    dmaintenr |= CH32_TIM_DMAINTENR_CC4IE;
  }

  return dmaintenr;
}

/**
 * @brief   Applies a validated configuration.
 *
 * @param[in] pwmp      pointer to a @p hal_pwm_driver_c object
 * @param[in] cfg       pointer to the configuration
 * @return              The operation result.
 * @retval false        if the configuration has been applied.
 * @retval true         if the frequency is not possible, nothing has been
 *                      written.
 */
static bool pwm_lld_configure(hal_pwm_driver_c *pwmp,
                              const hal_pwm_config_t *cfg) {
  uint32_t psc;
  uint32_t ccer;

  psc = (pwmp->clock / cfg->frequency) - 1U;
  if ((psc > 0xFFFFU) ||
      (((psc + 1U) * cfg->frequency) != pwmp->clock)) {
    return true;
  }

  pwmp->period         = cfg->period;
  pwmp->enabled        = 0U;
  pwmp->enabled_events = cfg->enabled_events;
  pwmp->events         = 0U;

  /* With URS set the update event made here loads the registers but does not
     set UIF and does not make a DMA request.*/
  pwmp->tim->CTLR1    = CH32_TIM_CTLR1_URS;
  pwmp->tim->CHCVR[0] = 0U;
  pwmp->tim->CHCVR[1] = 0U;
  pwmp->tim->CHCVR[2] = 0U;
  pwmp->tim->CHCVR[3] = 0U;
  pwmp->tim->CNT      = 0U;

  /* All channels configured in PWM1 mode with preload enabled.*/
  pwmp->tim->CHCTLR1 = CH32_TIM_CHCTLR1_OC1M(6) | CH32_TIM_CHCTLR1_OC1PE |
                       CH32_TIM_CHCTLR1_OC2M(6) | CH32_TIM_CHCTLR1_OC2PE;
  pwmp->tim->CHCTLR2 = CH32_TIM_CHCTLR2_OC3M(6) | CH32_TIM_CHCTLR2_OC3PE |
                       CH32_TIM_CHCTLR2_OC4M(6) | CH32_TIM_CHCTLR2_OC4PE;

  pwmp->tim->PSC = psc;
  pwmp->tim->ATRLR = cfg->period - 1U;
  pwmp->tim->CTLR2 = cfg->ctlr2;

  ccer = 0U;
  switch (cfg->channels[0].mode & PWM_OUTPUT_MASK) {
  case PWM_OUTPUT_ACTIVE_LOW:
    ccer |= CH32_TIM_CCER_CC1P;
    /* Falls through.*/
  case PWM_OUTPUT_ACTIVE_HIGH:
    ccer |= CH32_TIM_CCER_CC1E;
    /* Falls through.*/
  default:
    ;
  }
  switch (cfg->channels[1].mode & PWM_OUTPUT_MASK) {
  case PWM_OUTPUT_ACTIVE_LOW:
    ccer |= CH32_TIM_CCER_CC2P;
    /* Falls through.*/
  case PWM_OUTPUT_ACTIVE_HIGH:
    ccer |= CH32_TIM_CCER_CC2E;
    /* Falls through.*/
  default:
    ;
  }
  switch (cfg->channels[2].mode & PWM_OUTPUT_MASK) {
  case PWM_OUTPUT_ACTIVE_LOW:
    ccer |= CH32_TIM_CCER_CC3P;
    /* Falls through.*/
  case PWM_OUTPUT_ACTIVE_HIGH:
    ccer |= CH32_TIM_CCER_CC3E;
    /* Falls through.*/
  default:
    ;
  }
  switch (cfg->channels[3].mode & PWM_OUTPUT_MASK) {
  case PWM_OUTPUT_ACTIVE_LOW:
    ccer |= CH32_TIM_CCER_CC4P;
    /* Falls through.*/
  case PWM_OUTPUT_ACTIVE_HIGH:
    ccer |= CH32_TIM_CCER_CC4E;
    /* Falls through.*/
  default:
    ;
  }

  if (pwmp->has_bdtr) {
    switch (cfg->channels[0].mode & PWM_COMPLEMENTARY_OUTPUT_MASK) {
    case PWM_COMPLEMENTARY_OUTPUT_ACTIVE_LOW:
      ccer |= CH32_TIM_CCER_CC1NP;
      /* Falls through.*/
    case PWM_COMPLEMENTARY_OUTPUT_ACTIVE_HIGH:
      ccer |= CH32_TIM_CCER_CC1NE;
      /* Falls through.*/
    default:
      ;
    }
    switch (cfg->channels[1].mode & PWM_COMPLEMENTARY_OUTPUT_MASK) {
    case PWM_COMPLEMENTARY_OUTPUT_ACTIVE_LOW:
      ccer |= CH32_TIM_CCER_CC2NP;
      /* Falls through.*/
    case PWM_COMPLEMENTARY_OUTPUT_ACTIVE_HIGH:
      ccer |= CH32_TIM_CCER_CC2NE;
      /* Falls through.*/
    default:
      ;
    }
    switch (cfg->channels[2].mode & PWM_COMPLEMENTARY_OUTPUT_MASK) {
    case PWM_COMPLEMENTARY_OUTPUT_ACTIVE_LOW:
      ccer |= CH32_TIM_CCER_CC3NP;
      /* Falls through.*/
    case PWM_COMPLEMENTARY_OUTPUT_ACTIVE_HIGH:
      ccer |= CH32_TIM_CCER_CC3NE;
      /* Falls through.*/
    default:
      ;
    }
  }

  pwmp->tim->CCER      = ccer;
  pwmp->tim->SWEVGR    = CH32_TIM_SWEVGR_UG;
  pwmp->tim->INTFR     = 0U;
  pwmp->tim->DMAINTENR = (cfg->dmaintenr & ~CH32_TIM_DMAINTENR_IRQ_MASK) |
                         pwm_lld_events_to_dmaintenr(cfg->enabled_events);
  if (pwmp->has_bdtr) {
    pwmp->tim->BDTR = cfg->bdtr | CH32_TIM_BDTR_MOE;
  }

  pwmp->tim->CTLR1 = CH32_TIM_CTLR1_ARPE | CH32_TIM_CTLR1_URS |
                     CH32_TIM_CTLR1_CEN;

  return false;
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level PWM driver initialization.
 *
 * @notapi
 */
void pwm_lld_init(void) {

#if CH32_PWM_USE_TIM1
  pwmObjectInit(&PWMD1);
  PWMD1.channels   = CH32_TIM1_CHANNELS;
  PWMD1.tim        = CH32_TIM1;
  PWMD1.has_bdtr   = (bool)(CH32_TIM1_HAS_BDTR == TRUE);
  PWMD1.max_period = (CH32_TIM1_IS_32BITS == TRUE) ? 0xFFFFFFFFU :
                                                      0xFFFFU;
#endif

#if CH32_PWM_USE_TIM2
  pwmObjectInit(&PWMD2);
  PWMD2.channels   = CH32_TIM2_CHANNELS;
  PWMD2.tim        = CH32_TIM2;
  PWMD2.has_bdtr   = (bool)(CH32_TIM2_HAS_BDTR == TRUE);
  PWMD2.max_period = (CH32_TIM2_IS_32BITS == TRUE) ? 0xFFFFFFFFU :
                                                      0xFFFFU;
#endif

#if CH32_PWM_USE_TIM3
  pwmObjectInit(&PWMD3);
  PWMD3.channels   = CH32_TIM3_CHANNELS;
  PWMD3.tim        = CH32_TIM3;
  PWMD3.has_bdtr   = (bool)(CH32_TIM3_HAS_BDTR == TRUE);
  PWMD3.max_period = (CH32_TIM3_IS_32BITS == TRUE) ? 0xFFFFFFFFU :
                                                      0xFFFFU;
#endif

#if CH32_PWM_USE_TIM4
  pwmObjectInit(&PWMD4);
  PWMD4.channels   = CH32_TIM4_CHANNELS;
  PWMD4.tim        = CH32_TIM4;
  PWMD4.has_bdtr   = (bool)(CH32_TIM4_HAS_BDTR == TRUE);
  PWMD4.max_period = (CH32_TIM4_IS_32BITS == TRUE) ? 0xFFFFFFFFU :
                                                      0xFFFFU;
#endif

#if CH32_PWM_USE_TIM5
  pwmObjectInit(&PWMD5);
  PWMD5.channels   = CH32_TIM5_CHANNELS;
  PWMD5.tim        = CH32_TIM5;
  PWMD5.has_bdtr   = (bool)(CH32_TIM5_HAS_BDTR == TRUE);
  PWMD5.max_period = (CH32_TIM5_IS_32BITS == TRUE) ? 0xFFFFFFFFU :
                                                      0xFFFFU;
#endif

#if CH32_PWM_USE_TIM8
  pwmObjectInit(&PWMD8);
  PWMD8.channels   = CH32_TIM8_CHANNELS;
  PWMD8.tim        = CH32_TIM8;
  PWMD8.has_bdtr   = (bool)(CH32_TIM8_HAS_BDTR == TRUE);
  PWMD8.max_period = (CH32_TIM8_IS_32BITS == TRUE) ? 0xFFFFFFFFU :
                                                      0xFFFFU;
#endif
}

/**
 * @brief   Configures and activates the PWM peripheral.
 *
 * @param[in] pwmp      pointer to a @p hal_pwm_driver_c object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t pwm_lld_start(hal_pwm_driver_c *pwmp) {
  const hal_pwm_config_t *cfg;

  cfg = (const hal_pwm_config_t *)pwmp->config;
  if (cfg == NULL) {
    cfg = pwm_lld_selcfg(pwmp, 0U);
  }
  if (cfg == NULL) {
    return HAL_RET_CONFIG_ERROR;
  }

  if ((cfg->frequency == 0U) || (cfg->period == 0U) ||
      (cfg->period > pwmp->max_period)) {
    return HAL_RET_CONFIG_ERROR;
  }

  pwmp->config = cfg;

#if CH32_PWM_USE_TIM1
  if (&PWMD1 == pwmp) {
    rccEnableTIM1(true);
    rccResetTIM1();
    pwmp->clock = CH32_TIM1_CLOCK;
  }
#endif

#if CH32_PWM_USE_TIM2
  if (&PWMD2 == pwmp) {
    rccEnableTIM2(true);
    rccResetTIM2();
    pwmp->clock = CH32_TIM2_CLOCK;
  }
#endif

#if CH32_PWM_USE_TIM3
  if (&PWMD3 == pwmp) {
    rccEnableTIM3(true);
    rccResetTIM3();
    pwmp->clock = CH32_TIM3_CLOCK;
  }
#endif

#if CH32_PWM_USE_TIM4
  if (&PWMD4 == pwmp) {
    rccEnableTIM4(true);
    rccResetTIM4();
    pwmp->clock = CH32_TIM4_CLOCK;
  }
#endif

#if CH32_PWM_USE_TIM5
  if (&PWMD5 == pwmp) {
    rccEnableTIM5(true);
    rccResetTIM5();
    pwmp->clock = CH32_TIM5_CLOCK;
  }
#endif

#if CH32_PWM_USE_TIM8
  if (&PWMD8 == pwmp) {
    rccEnableTIM8(true);
    rccResetTIM8();
    pwmp->clock = CH32_TIM8_CLOCK;
  }
#endif

  if (pwm_lld_configure(pwmp, cfg)) {
    pwm_lld_stop(pwmp);
    return HAL_RET_CONFIG_ERROR;
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the PWM peripheral.
 *
 * @param[in] pwmp      pointer to a @p hal_pwm_driver_c object
 *
 * @notapi
 */
void pwm_lld_stop(hal_pwm_driver_c *pwmp) {

  pwmp->tim->CTLR1     = 0U;
  pwmp->tim->DMAINTENR = 0U;
  pwmp->tim->INTFR     = 0U;
  if (pwmp->has_bdtr) {
    pwmp->tim->BDTR = 0U;
  }

#if CH32_PWM_USE_TIM1
  if (&PWMD1 == pwmp) {
    rccDisableTIM1();
  }
#endif

#if CH32_PWM_USE_TIM2
  if (&PWMD2 == pwmp) {
    rccDisableTIM2();
  }
#endif

#if CH32_PWM_USE_TIM3
  if (&PWMD3 == pwmp) {
    rccDisableTIM3();
  }
#endif

#if CH32_PWM_USE_TIM4
  if (&PWMD4 == pwmp) {
    rccDisableTIM4();
  }
#endif

#if CH32_PWM_USE_TIM5
  if (&PWMD5 == pwmp) {
    rccDisableTIM5();
  }
#endif

#if CH32_PWM_USE_TIM8
  if (&PWMD8 == pwmp) {
    rccDisableTIM8();
  }
#endif
}

const hal_pwm_config_t *pwm_lld_setcfg(hal_pwm_driver_c *pwmp,
                                       const hal_pwm_config_t *config) {

  if (config == NULL) {
    return pwm_lld_selcfg(pwmp, 0U);
  }

  if ((config->frequency == 0U) || (config->period == 0U) ||
      (config->period > pwmp->max_period)) {
    return NULL;
  }

  /* Live reconfiguration, all the channels are disabled.*/
  if ((pwmp->state == HAL_DRV_STATE_READY) &&
      pwm_lld_configure(pwmp, config)) {
    return NULL;
  }

  return config;
}

const hal_pwm_config_t *pwm_lld_selcfg(hal_pwm_driver_c *pwmp,
                                       unsigned cfgnum) {

#if PWM_USE_CONFIGURATIONS == TRUE
  extern const pwm_configurations_t pwm_configurations;

  if (cfgnum >= pwm_configurations.cfgsnum) {
    return NULL;
  }

  return pwm_lld_setcfg(pwmp, &pwm_configurations.cfgs[cfgnum]);
#else
  if (cfgnum != 0U) {
    return NULL;
  }

  return pwm_lld_setcfg(pwmp, &pwm_default_config);
#endif
}

void pwm_lld_set_callback(hal_pwm_driver_c *pwmp, drv_cb_t cb) {
  (void)pwmp;
  (void)cb;
}

/**
 * @brief   Enables a PWM channel.
 *
 * @param[in] pwmp      pointer to a @p hal_pwm_driver_c object
 * @param[in] channel   PWM channel identifier
 * @param[in] width     PWM pulse width as clock pulses number
 *
 * @notapi
 */
void pwm_lld_enable_channel(hal_pwm_driver_c *pwmp,
                            pwmchannel_t channel,
                            pwmcnt_t width) {

  pwmp->tim->CHCVR[channel] = width;
}

/**
 * @brief   Disables a PWM channel and its notification.
 *
 * @param[in] pwmp      pointer to a @p hal_pwm_driver_c object
 * @param[in] channel   PWM channel identifier
 *
 * @notapi
 */
void pwm_lld_disable_channel(hal_pwm_driver_c *pwmp, pwmchannel_t channel) {

  pwmp->tim->CHCVR[channel] = 0U;

  pwm_lld_disable_events(pwmp, PWM_EVENT_CHANNEL(channel));
}

/**
 * @brief   Enables PWM event notifications.
 *
 * @param[in] pwmp      pointer to a @p hal_pwm_driver_c object
 * @param[in] events    events mask
 *
 * @notapi
 */
void pwm_lld_enable_events(hal_pwm_driver_c *pwmp, pwm_events_t events) {
  uint32_t dmaintenr;

  chDbgAssert((events & ~PWM_EVENT_ALL) == 0U, "unsupported events");

  /* The flags of the periods without notification are dropped, they would be
     served at once. The events already enabled are left alone, one of them
     could be pending. The flags are in the same positions of the enable
     bits.*/
  dmaintenr  = pwm_lld_events_to_dmaintenr(events);
  dmaintenr &= ~pwmp->tim->DMAINTENR;
  if (dmaintenr != 0U) {
    pwmp->tim->INTFR = ~dmaintenr;
    pwmp->tim->DMAINTENR |= dmaintenr;
  }
}

/**
 * @brief   Disables PWM event notifications.
 *
 * @param[in] pwmp      pointer to a @p hal_pwm_driver_c object
 * @param[in] events    events mask
 *
 * @notapi
 */
void pwm_lld_disable_events(hal_pwm_driver_c *pwmp, pwm_events_t events) {
  uint32_t dmaintenr;

  dmaintenr = pwm_lld_events_to_dmaintenr(events);
  pwmp->tim->DMAINTENR &= ~dmaintenr;
}

/**
 * @brief   Shared IRQ handler.
 *
 * @param[in] pwmp      pointer to a @p hal_pwm_driver_c object
 *
 * @notapi
 */
void pwm_lld_serve_interrupt(hal_pwm_driver_c *pwmp) {
  pwm_events_t events = 0U;
  uint32_t intfr;

  intfr  = pwmp->tim->INTFR;
  intfr &= pwmp->tim->DMAINTENR & CH32_TIM_DMAINTENR_IRQ_MASK;
  pwmp->tim->INTFR = ~intfr;

  if ((intfr & CH32_TIM_INTFR_CC1IF) != 0U) {
    events |= PWM_EVENT_CHANNEL(0U);
  }
  if ((intfr & CH32_TIM_INTFR_CC2IF) != 0U) {
    events |= PWM_EVENT_CHANNEL(1U);
  }
  if ((intfr & CH32_TIM_INTFR_CC3IF) != 0U) {
    events |= PWM_EVENT_CHANNEL(2U);
  }
  if ((intfr & CH32_TIM_INTFR_CC4IF) != 0U) {
    events |= PWM_EVENT_CHANNEL(3U);
  }
  if ((intfr & CH32_TIM_INTFR_UIF) != 0U) {
    events |= PWM_EVENT_PERIOD;
  }

  if (events != 0U) {
    _pwm_isr_invoke_cb(pwmp, events);
  }
}

#endif /* HAL_USE_PWM */

/** @} */
