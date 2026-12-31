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
 * @file    TIMv1/hal_pwm_lld.h
 * @brief   CH32 PWM subsystem low level driver header.
 *
 * @addtogroup HAL_PWM
 * @{
 */

#ifndef HAL_PWM_LLD_H
#define HAL_PWM_LLD_H

#include "ch32_tim.h"

#if HAL_USE_PWM || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @brief   Number of PWM channels per PWM driver.
 */
#define PWM_CHANNELS                            CH32_TIM_MAX_CHANNELS

/**
 * @name    CH32-specific PWM complementary output mode macros
 * @{
 */
/**
 * @brief   Complementary output modes mask.
 * @note    This is a CH32-specific setting.
 */
#define PWM_COMPLEMENTARY_OUTPUT_MASK           0xF0U

/**
 * @brief   Complementary output not driven.
 * @note    This is a CH32-specific setting.
 */
#define PWM_COMPLEMENTARY_OUTPUT_DISABLED       0x00U

/**
 * @brief   Complementary output, active is logic level one.
 * @note    This is a CH32-specific setting.
 * @note    This setting is only available if the timer supports the
 *          BDTR register.
 */
#define PWM_COMPLEMENTARY_OUTPUT_ACTIVE_HIGH    0x10U

/**
 * @brief   Complementary output, active is logic level zero.
 * @note    This is a CH32-specific setting.
 * @note    This setting is only available if the timer supports the
 *          BDTR register.
 */
#define PWM_COMPLEMENTARY_OUTPUT_ACTIVE_LOW     0x20U
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   PWMD1 driver enable switch.
 * @details If set to @p TRUE the support for PWMD1 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_PWM_USE_TIM1) || defined(__DOXYGEN__)
#define CH32_PWM_USE_TIM1                   FALSE
#endif

/**
 * @brief   PWMD2 driver enable switch.
 * @details If set to @p TRUE the support for PWMD2 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_PWM_USE_TIM2) || defined(__DOXYGEN__)
#define CH32_PWM_USE_TIM2                   FALSE
#endif

/**
 * @brief   PWMD3 driver enable switch.
 * @details If set to @p TRUE the support for PWMD3 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_PWM_USE_TIM3) || defined(__DOXYGEN__)
#define CH32_PWM_USE_TIM3                   FALSE
#endif

/**
 * @brief   PWMD4 driver enable switch.
 * @details If set to @p TRUE the support for PWMD4 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_PWM_USE_TIM4) || defined(__DOXYGEN__)
#define CH32_PWM_USE_TIM4                   FALSE
#endif

/**
 * @brief   PWMD5 driver enable switch.
 * @details If set to @p TRUE the support for PWMD5 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_PWM_USE_TIM5) || defined(__DOXYGEN__)
#define CH32_PWM_USE_TIM5                   FALSE
#endif

/**
 * @brief   PWMD8 driver enable switch.
 * @details If set to @p TRUE the support for PWMD8 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_PWM_USE_TIM8) || defined(__DOXYGEN__)
#define CH32_PWM_USE_TIM8                   FALSE
#endif

/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(CH32_HAS_TIM1)
#define CH32_HAS_TIM1                       FALSE
#endif

#if !defined(CH32_HAS_TIM2)
#define CH32_HAS_TIM2                       FALSE
#endif

#if !defined(CH32_HAS_TIM3)
#define CH32_HAS_TIM3                       FALSE
#endif

#if !defined(CH32_HAS_TIM4)
#define CH32_HAS_TIM4                       FALSE
#endif

#if !defined(CH32_HAS_TIM5)
#define CH32_HAS_TIM5                       FALSE
#endif

#if !defined(CH32_HAS_TIM8)
#define CH32_HAS_TIM8                       FALSE
#endif

#if CH32_PWM_USE_TIM1 && !CH32_HAS_TIM1
#error "TIM1 not present in the selected device"
#endif

#if CH32_PWM_USE_TIM2 && !CH32_HAS_TIM2
#error "TIM2 not present in the selected device"
#endif

#if CH32_PWM_USE_TIM3 && !CH32_HAS_TIM3
#error "TIM3 not present in the selected device"
#endif

#if CH32_PWM_USE_TIM4 && !CH32_HAS_TIM4
#error "TIM4 not present in the selected device"
#endif

#if CH32_PWM_USE_TIM5 && !CH32_HAS_TIM5
#error "TIM5 not present in the selected device"
#endif

#if CH32_PWM_USE_TIM8 && !CH32_HAS_TIM8
#error "TIM8 not present in the selected device"
#endif

#if !CH32_PWM_USE_TIM1 && !CH32_PWM_USE_TIM2 && !CH32_PWM_USE_TIM3 &&       \
    !CH32_PWM_USE_TIM4 && !CH32_PWM_USE_TIM5 && !CH32_PWM_USE_TIM8
#error "PWM driver activated but no TIM peripheral assigned"
#endif

/* Checks on allocation of TIMx units.*/
#if CH32_PWM_USE_TIM1
#if defined(CH32_TIM1_IS_USED)
#error "PWMD1 requires TIM1 but the timer is already used"
#else
#define CH32_TIM1_IS_USED
#endif
#endif

#if CH32_PWM_USE_TIM2
#if defined(CH32_TIM2_IS_USED)
#error "PWMD2 requires TIM2 but the timer is already used"
#else
#define CH32_TIM2_IS_USED
#endif
#endif

#if CH32_PWM_USE_TIM3
#if defined(CH32_TIM3_IS_USED)
#error "PWMD3 requires TIM3 but the timer is already used"
#else
#define CH32_TIM3_IS_USED
#endif
#endif

#if CH32_PWM_USE_TIM4
#if defined(CH32_TIM4_IS_USED)
#error "PWMD4 requires TIM4 but the timer is already used"
#else
#define CH32_TIM4_IS_USED
#endif
#endif

#if CH32_PWM_USE_TIM5
#if defined(CH32_TIM5_IS_USED)
#error "PWMD5 requires TIM5 but the timer is already used"
#else
#define CH32_TIM5_IS_USED
#endif
#endif

#if CH32_PWM_USE_TIM8
#if defined(CH32_TIM8_IS_USED)
#error "PWMD8 requires TIM8 but the timer is already used"
#else
#define CH32_TIM8_IS_USED
#endif
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

#define pwm_lld_config_fields                                               \
  /* CTLR2 register initialization data, for example the trigger output     \
     selection of the MMS field.*/                                          \
  uint32_t                  ctlr2;                                          \
  /* BDTR register initialization data, only used on the timers which have  \
     it. The MOE bit is always set by the driver.*/                         \
  uint32_t                  bdtr;                                           \
  /* DMAINTENR register initialization data, only the DMA request bits are  \
     used. The interrupt bits belong to the driver.*/                       \
  uint32_t                  dmaintenr

#define pwm_lld_driver_fields                                               \
  /* Timer base clock.*/                                                    \
  uint32_t                  clock;                                          \
  /* The timer has the BDTR register and the complementary outputs.*/       \
  bool                      has_bdtr;                                       \
  /* Maximum period, a width equal to the period, 100%, must fit in the     \
     compare registers too.*/                                               \
  pwmcnt_t                  max_period;                                     \
  /* Pointer to the TIMx registers block.*/                                 \
  ch32_tim_t               *tim

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Changes the period of the PWM peripheral.
 *
 * @param[in] pwmp      pointer to a @p hal_pwm_driver_c object
 * @param[in] period    new cycle time in ticks
 *
 * @notapi
 */
#define pwm_lld_change_period(pwmp, period)                                 \
  ((pwmp)->tim->ATRLR = (uint32_t)((period) - 1U))

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if CH32_PWM_USE_TIM1 && !defined(__DOXYGEN__)
extern hal_pwm_driver_c PWMD1;
#endif

#if CH32_PWM_USE_TIM2 && !defined(__DOXYGEN__)
extern hal_pwm_driver_c PWMD2;
#endif

#if CH32_PWM_USE_TIM3 && !defined(__DOXYGEN__)
extern hal_pwm_driver_c PWMD3;
#endif

#if CH32_PWM_USE_TIM4 && !defined(__DOXYGEN__)
extern hal_pwm_driver_c PWMD4;
#endif

#if CH32_PWM_USE_TIM5 && !defined(__DOXYGEN__)
extern hal_pwm_driver_c PWMD5;
#endif

#if CH32_PWM_USE_TIM8 && !defined(__DOXYGEN__)
extern hal_pwm_driver_c PWMD8;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void pwm_lld_init(void);
  msg_t pwm_lld_start(hal_pwm_driver_c *pwmp);
  void pwm_lld_stop(hal_pwm_driver_c *pwmp);
  const hal_pwm_config_t *pwm_lld_setcfg(hal_pwm_driver_c *pwmp,
                                         const hal_pwm_config_t *config);
  const hal_pwm_config_t *pwm_lld_selcfg(hal_pwm_driver_c *pwmp,
                                         unsigned cfgnum);
  void pwm_lld_set_callback(hal_pwm_driver_c *pwmp, drv_cb_t cb);
  void pwm_lld_enable_channel(hal_pwm_driver_c *pwmp,
                              pwmchannel_t channel,
                              pwmcnt_t width);
  void pwm_lld_disable_channel(hal_pwm_driver_c *pwmp, pwmchannel_t channel);
  void pwm_lld_enable_events(hal_pwm_driver_c *pwmp, pwm_events_t events);
  void pwm_lld_disable_events(hal_pwm_driver_c *pwmp, pwm_events_t events);
  void pwm_lld_serve_interrupt(hal_pwm_driver_c *pwmp);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_PWM */

#endif /* HAL_PWM_LLD_H */

/** @} */
