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
 * @file    TIMv1/hal_gpt_lld.c
 * @brief   CH32 GPT subsystem low level driver source.
 *
 * @addtogroup HAL_GPT
 * @{
 */

#include "hal.h"

#if HAL_USE_GPT || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   Longest interval of a timer, in ticks.
 * @note    The auto-reload register holds the interval minus one.
 */
#define GPT_MAX_INTERVAL(is32bits)                                          \
  ((is32bits) ? (gptcnt_t)0xFFFFFFFFU : (gptcnt_t)0x10000U)

#if (GPT_USE_CONFIGURATIONS != TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Driver default configuration.
 */
static const hal_gpt_config_t gpt_default_config = {
  .frequency = GPT_DEFAULT_FREQUENCY,
  .ctlr2     = 0U,
  .dmaintenr = 0U
};
#endif

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   GPTD1 driver identifier.
 * @note    The driver GPTD1 allocates the complex timer TIM1 when enabled.
 */
#if CH32_GPT_USE_TIM1 || defined(__DOXYGEN__)
hal_gpt_driver_c GPTD1;
#endif

/**
 * @brief   GPTD2 driver identifier.
 * @note    The driver GPTD2 allocates the timer TIM2 when enabled.
 */
#if CH32_GPT_USE_TIM2 || defined(__DOXYGEN__)
hal_gpt_driver_c GPTD2;
#endif

/**
 * @brief   GPTD3 driver identifier.
 * @note    The driver GPTD3 allocates the timer TIM3 when enabled.
 */
#if CH32_GPT_USE_TIM3 || defined(__DOXYGEN__)
hal_gpt_driver_c GPTD3;
#endif

/**
 * @brief   GPTD4 driver identifier.
 * @note    The driver GPTD4 allocates the timer TIM4 when enabled.
 */
#if CH32_GPT_USE_TIM4 || defined(__DOXYGEN__)
hal_gpt_driver_c GPTD4;
#endif

/**
 * @brief   GPTD5 driver identifier.
 * @note    The driver GPTD5 allocates the timer TIM5 when enabled.
 */
#if CH32_GPT_USE_TIM5 || defined(__DOXYGEN__)
hal_gpt_driver_c GPTD5;
#endif

/**
 * @brief   GPTD6 driver identifier.
 * @note    The driver GPTD6 allocates the timer TIM6 when enabled.
 */
#if CH32_GPT_USE_TIM6 || defined(__DOXYGEN__)
hal_gpt_driver_c GPTD6;
#endif

/**
 * @brief   GPTD7 driver identifier.
 * @note    The driver GPTD7 allocates the timer TIM7 when enabled.
 */
#if CH32_GPT_USE_TIM7 || defined(__DOXYGEN__)
hal_gpt_driver_c GPTD7;
#endif

/**
 * @brief   GPTD8 driver identifier.
 * @note    The driver GPTD8 allocates the timer TIM8 when enabled.
 */
#if CH32_GPT_USE_TIM8 || defined(__DOXYGEN__)
hal_gpt_driver_c GPTD8;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Checks an interval against the limits of the timer.
 * @note    Intervals 0 and 1 cannot be used, the counter does not run
 *          with an auto-reload value of zero.
 *
 * @param[in] gptp      pointer to the @p hal_gpt_driver_c object
 * @param[in] interval  interval in ticks
 * @return              The check result.
 * @retval true         if the timer can use the interval.
 * @retval false        if the interval is out of range.
 */
static bool gpt_is_valid_interval(hal_gpt_driver_c *gptp,
                                  gptcnt_t interval) {

  return (bool)((interval >= (gptcnt_t)2) &&
                (interval <= gptp->maxinterval));
}

/**
 * @brief   Applies a configuration to a stopped timer.
 *
 * @param[in] gptp      pointer to the @p hal_gpt_driver_c object
 * @param[in] cfg       pointer to the configuration
 * @return              The operation result.
 * @retval false        if the configuration has been applied.
 * @retval true         if the frequency is not possible, nothing has been
 *                      written.
 */
static bool gpt_lld_configure(hal_gpt_driver_c *gptp,
                              const hal_gpt_config_t *cfg) {
  uint32_t psc;

  if (cfg->frequency == 0U) {
    return true;
  }
  psc = (gptp->clock / cfg->frequency) - 1U;
  if ((psc > 0xFFFFU) ||
      (((psc + 1U) * cfg->frequency) != gptp->clock)) {
    return true;
  }

  /* The prescaler is buffered, it is loaded by an update event. There is
     none in the polled mode, updates are disabled there.*/
  gptp->tim->CTLR1     = 0U;
  gptp->tim->DMAINTENR = 0U;
  gptp->tim->PSC       = psc;
  gptp->tim->SWEVGR    = CH32_TIM_SWEVGR_UG;
  gptp->tim->CTLR2     = cfg->ctlr2;
  gptp->tim->INTFR     = 0U;
  gptp->tim->DMAINTENR = cfg->dmaintenr & ~CH32_TIM_DMAINTENR_IRQ_MASK;

  return false;
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level GPT driver initialization.
 *
 * @notapi
 */
void gpt_lld_init(void) {

#if CH32_GPT_USE_TIM1
  GPTD1.tim = CH32_TIM1;
  GPTD1.maxinterval = GPT_MAX_INTERVAL(CH32_TIM1_IS_32BITS);
  gptObjectInit(&GPTD1);
#endif

#if CH32_GPT_USE_TIM2
  GPTD2.tim = CH32_TIM2;
  GPTD2.maxinterval = GPT_MAX_INTERVAL(CH32_TIM2_IS_32BITS);
  gptObjectInit(&GPTD2);
#endif

#if CH32_GPT_USE_TIM3
  GPTD3.tim = CH32_TIM3;
  GPTD3.maxinterval = GPT_MAX_INTERVAL(CH32_TIM3_IS_32BITS);
  gptObjectInit(&GPTD3);
#endif

#if CH32_GPT_USE_TIM4
  GPTD4.tim = CH32_TIM4;
  GPTD4.maxinterval = GPT_MAX_INTERVAL(CH32_TIM4_IS_32BITS);
  gptObjectInit(&GPTD4);
#endif

#if CH32_GPT_USE_TIM5
  GPTD5.tim = CH32_TIM5;
  GPTD5.maxinterval = GPT_MAX_INTERVAL(CH32_TIM5_IS_32BITS);
  gptObjectInit(&GPTD5);
#endif

#if CH32_GPT_USE_TIM6
  GPTD6.tim = CH32_TIM6;
  GPTD6.maxinterval = GPT_MAX_INTERVAL(CH32_TIM6_IS_32BITS);
  gptObjectInit(&GPTD6);
#endif

#if CH32_GPT_USE_TIM7
  GPTD7.tim = CH32_TIM7;
  GPTD7.maxinterval = GPT_MAX_INTERVAL(CH32_TIM7_IS_32BITS);
  gptObjectInit(&GPTD7);
#endif

#if CH32_GPT_USE_TIM8
  GPTD8.tim = CH32_TIM8;
  GPTD8.maxinterval = GPT_MAX_INTERVAL(CH32_TIM8_IS_32BITS);
  gptObjectInit(&GPTD8);
#endif
}

/**
 * @brief   Configures and activates the GPT peripheral.
 *
 * @param[in] gptp      pointer to the @p hal_gpt_driver_c object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t gpt_lld_start(hal_gpt_driver_c *gptp) {
  const hal_gpt_config_t *cfg;

  cfg = (const hal_gpt_config_t *)gptp->config;
  if (cfg == NULL) {
    cfg = gpt_lld_selcfg(gptp, 0U);
  }
  if ((cfg == NULL) || (cfg->frequency == 0U)) {
    return HAL_RET_CONFIG_ERROR;
  }

  gptp->config = cfg;

#if CH32_GPT_USE_TIM1
  if (&GPTD1 == gptp) {
    rccEnableTIM1(true);
    rccResetTIM1();
    gptp->clock = CH32_TIM1_CLOCK;
  }
#endif

#if CH32_GPT_USE_TIM2
  if (&GPTD2 == gptp) {
    rccEnableTIM2(true);
    rccResetTIM2();
    gptp->clock = CH32_TIM2_CLOCK;
  }
#endif

#if CH32_GPT_USE_TIM3
  if (&GPTD3 == gptp) {
    rccEnableTIM3(true);
    rccResetTIM3();
    gptp->clock = CH32_TIM3_CLOCK;
  }
#endif

#if CH32_GPT_USE_TIM4
  if (&GPTD4 == gptp) {
    rccEnableTIM4(true);
    rccResetTIM4();
    gptp->clock = CH32_TIM4_CLOCK;
  }
#endif

#if CH32_GPT_USE_TIM5
  if (&GPTD5 == gptp) {
    rccEnableTIM5(true);
    rccResetTIM5();
    gptp->clock = CH32_TIM5_CLOCK;
  }
#endif

#if CH32_GPT_USE_TIM6
  if (&GPTD6 == gptp) {
    rccEnableTIM6(true);
    rccResetTIM6();
    gptp->clock = CH32_TIM6_CLOCK;
  }
#endif

#if CH32_GPT_USE_TIM7
  if (&GPTD7 == gptp) {
    rccEnableTIM7(true);
    rccResetTIM7();
    gptp->clock = CH32_TIM7_CLOCK;
  }
#endif

#if CH32_GPT_USE_TIM8
  if (&GPTD8 == gptp) {
    rccEnableTIM8(true);
    rccResetTIM8();
    gptp->clock = CH32_TIM8_CLOCK;
  }
#endif

  if (gpt_lld_configure(gptp, cfg)) {
    gpt_lld_stop(gptp);
    return HAL_RET_CONFIG_ERROR;
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the GPT peripheral.
 *
 * @param[in] gptp      pointer to the @p hal_gpt_driver_c object
 *
 * @notapi
 */
void gpt_lld_stop(hal_gpt_driver_c *gptp) {

  gptp->tim->CTLR1     = 0U;
  gptp->tim->DMAINTENR = 0U;
  gptp->tim->INTFR     = 0U;

#if CH32_GPT_USE_TIM1
  if (&GPTD1 == gptp) {
    rccDisableTIM1();
  }
#endif

#if CH32_GPT_USE_TIM2
  if (&GPTD2 == gptp) {
    rccDisableTIM2();
  }
#endif

#if CH32_GPT_USE_TIM3
  if (&GPTD3 == gptp) {
    rccDisableTIM3();
  }
#endif

#if CH32_GPT_USE_TIM4
  if (&GPTD4 == gptp) {
    rccDisableTIM4();
  }
#endif

#if CH32_GPT_USE_TIM5
  if (&GPTD5 == gptp) {
    rccDisableTIM5();
  }
#endif

#if CH32_GPT_USE_TIM6
  if (&GPTD6 == gptp) {
    rccDisableTIM6();
  }
#endif

#if CH32_GPT_USE_TIM7
  if (&GPTD7 == gptp) {
    rccDisableTIM7();
  }
#endif

#if CH32_GPT_USE_TIM8
  if (&GPTD8 == gptp) {
    rccDisableTIM8();
  }
#endif
}

const hal_gpt_config_t *gpt_lld_setcfg(hal_gpt_driver_c *gptp,
                                       const hal_gpt_config_t *config) {

  if (config == NULL) {
    return gpt_lld_selcfg(gptp, 0U);
  }

  /* Live reconfiguration, the timer is stopped in this state.*/
  if ((gptp->state == HAL_DRV_STATE_READY) &&
      gpt_lld_configure(gptp, config)) {
    return NULL;
  }

  return config;
}

const hal_gpt_config_t *gpt_lld_selcfg(hal_gpt_driver_c *gptp,
                                       unsigned cfgnum) {

#if GPT_USE_CONFIGURATIONS == TRUE
  extern const gpt_configurations_t gpt_configurations;

  if (cfgnum < gpt_configurations.cfgsnum) {
    return gpt_lld_setcfg(gptp, &gpt_configurations.cfgs[cfgnum]);
  }
#else
  if (cfgnum != 0U) {
    return NULL;
  }

  return gpt_lld_setcfg(gptp, &gpt_default_config);
#endif

  return NULL;
}

void gpt_lld_set_callback(hal_gpt_driver_c *gptp, drv_cb_t cb) {

  if (gptp->state == GPT_CONTINUOUS) {
    if (cb != NULL) {
      if ((gptp->tim->DMAINTENR & CH32_TIM_DMAINTENR_UIE) == 0U) {
        /* The flag of the periods without a callback is dropped, it would
           be served at once.*/
        gptp->tim->INTFR = ~CH32_TIM_INTFR_UIF;
        gptp->tim->DMAINTENR |= CH32_TIM_DMAINTENR_UIE;
      }
    }
    else {
      gptp->tim->DMAINTENR &= ~CH32_TIM_DMAINTENR_UIE;
    }
  }
}

/**
 * @brief   Starts the timer in continuous mode.
 *
 * @param[in] gptp      pointer to the @p hal_gpt_driver_c object
 * @param[in] interval  period in ticks
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS  if the operation succeeded.
 * @retval HAL_RET_INV_ARG  if the interval is 0 or 1, or above 0x10000
 *                          on a 16-bit timer.
 *
 * @notapi
 */
msg_t gpt_lld_start_timer(hal_gpt_driver_c *gptp, gptcnt_t interval) {

  if (!gpt_is_valid_interval(gptp, interval)) {
    return HAL_RET_INV_ARG;
  }

  /* With URS set the update event made here loads the registers but does not
     set UIF and does not make a DMA request.*/
  gptp->tim->CTLR1  = CH32_TIM_CTLR1_URS;
  gptp->tim->ATRLR  = (uint32_t)(interval - 1U);
  gptp->tim->SWEVGR = CH32_TIM_SWEVGR_UG;
  gptp->tim->CNT    = 0U;
  gptp->tim->INTFR  = 0U;
  if (drvGetCallbackX(gptp) != NULL) {
    gptp->tim->DMAINTENR |= CH32_TIM_DMAINTENR_UIE;
  }
  gptp->tim->CTLR1 = CH32_TIM_CTLR1_ARPE | CH32_TIM_CTLR1_URS |
                     CH32_TIM_CTLR1_CEN;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Changes the interval of GPT peripheral.
 * @details This function changes the interval of a running GPT unit.
 * @pre     The GPT unit must be running in continuous mode.
 * @post    The GPT unit interval is changed to the new value.
 * @note    The function has effect at the next cycle start.
 *
 * @param[in] gptp      pointer to the @p hal_gpt_driver_c object
 * @param[in] interval  new cycle time in timer ticks
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS  if the operation succeeded.
 * @retval HAL_RET_INV_ARG  if the interval is 0 or 1, or above 0x10000
 *                          on a 16-bit timer.
 *
 * @notapi
 */
msg_t gpt_lld_change_interval(hal_gpt_driver_c *gptp, gptcnt_t interval) {

  if (!gpt_is_valid_interval(gptp, interval)) {
    return HAL_RET_INV_ARG;
  }

  gptp->tim->ATRLR = (uint32_t)(interval - 1U);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Stops the timer.
 *
 * @param[in] gptp      pointer to the @p hal_gpt_driver_c object
 *
 * @notapi
 */
void gpt_lld_stop_timer(hal_gpt_driver_c *gptp) {

  gptp->tim->CTLR1      = 0U;
  gptp->tim->INTFR      = 0U;
  gptp->tim->DMAINTENR &= ~CH32_TIM_DMAINTENR_IRQ_MASK;
}

/**
 * @brief   Starts the timer in one shot mode and waits for completion.
 * @details This function specifically polls the timer waiting for completion
 *          in order to not have extra delays caused by interrupt servicing,
 *          this function is only recommended for short delays.
 *
 * @param[in] gptp      pointer to the @p hal_gpt_driver_c object
 * @param[in] interval  time interval in ticks
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS  if the operation succeeded.
 * @retval HAL_RET_INV_ARG  if the interval is 0 or 1, or above 0x10000
 *                          on a 16-bit timer.
 *
 * @notapi
 */
msg_t gpt_lld_polled_delay(hal_gpt_driver_c *gptp, gptcnt_t interval) {

  if (!gpt_is_valid_interval(gptp, interval)) {
    return HAL_RET_INV_ARG;
  }

  gptp->tim->CTLR1  = CH32_TIM_CTLR1_UDIS;
  gptp->tim->ATRLR  = (uint32_t)(interval - 1U);
  gptp->tim->SWEVGR = CH32_TIM_SWEVGR_UG;
  gptp->tim->INTFR  = 0U;
  gptp->tim->CTLR1  = CH32_TIM_CTLR1_OPM | CH32_TIM_CTLR1_URS |
                      CH32_TIM_CTLR1_CEN;
  while ((gptp->tim->INTFR & CH32_TIM_INTFR_UIF) == 0U) {
  }
  gptp->tim->INTFR = 0U;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Shared IRQ handler.
 *
 * @param[in] gptp      pointer to a @p hal_gpt_driver_c object
 *
 * @notapi
 */
void gpt_lld_serve_interrupt(hal_gpt_driver_c *gptp) {
  uint32_t intfr;

  intfr  = gptp->tim->INTFR;
  intfr &= gptp->tim->DMAINTENR & CH32_TIM_DMAINTENR_IRQ_MASK;
  gptp->tim->INTFR = ~intfr;
  if ((intfr & CH32_TIM_INTFR_UIF) != 0U) {
    _gpt_isr_invoke_cb(gptp);
  }
}

#endif /* HAL_USE_GPT */

/** @} */
