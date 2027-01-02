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
 * @file    TIMv1/hal_icu_lld.h
 * @brief   CH32 ICU subsystem low level driver header.
 *
 * @addtogroup HAL_ICU
 * @{
 */

#ifndef HAL_ICU_LLD_H
#define HAL_ICU_LLD_H

#include "ch32_tim.h"

#if HAL_USE_ICU || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   ICUD1 driver enable switch.
 * @details If set to @p TRUE the support for ICUD1 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_ICU_USE_TIM1) || defined(__DOXYGEN__)
#define CH32_ICU_USE_TIM1                   FALSE
#endif

/**
 * @brief   ICUD2 driver enable switch.
 * @details If set to @p TRUE the support for ICUD2 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_ICU_USE_TIM2) || defined(__DOXYGEN__)
#define CH32_ICU_USE_TIM2                   FALSE
#endif

/**
 * @brief   ICUD3 driver enable switch.
 * @details If set to @p TRUE the support for ICUD3 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_ICU_USE_TIM3) || defined(__DOXYGEN__)
#define CH32_ICU_USE_TIM3                   FALSE
#endif

/**
 * @brief   ICUD4 driver enable switch.
 * @details If set to @p TRUE the support for ICUD4 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_ICU_USE_TIM4) || defined(__DOXYGEN__)
#define CH32_ICU_USE_TIM4                   FALSE
#endif

/**
 * @brief   ICUD5 driver enable switch.
 * @details If set to @p TRUE the support for ICUD5 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_ICU_USE_TIM5) || defined(__DOXYGEN__)
#define CH32_ICU_USE_TIM5                   FALSE
#endif

/**
 * @brief   ICUD8 driver enable switch.
 * @details If set to @p TRUE the support for ICUD8 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_ICU_USE_TIM8) || defined(__DOXYGEN__)
#define CH32_ICU_USE_TIM8                   FALSE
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

#if CH32_ICU_USE_TIM1 && !CH32_HAS_TIM1
#error "TIM1 not present in the selected device"
#endif

#if CH32_ICU_USE_TIM2 && !CH32_HAS_TIM2
#error "TIM2 not present in the selected device"
#endif

#if CH32_ICU_USE_TIM3 && !CH32_HAS_TIM3
#error "TIM3 not present in the selected device"
#endif

#if CH32_ICU_USE_TIM4 && !CH32_HAS_TIM4
#error "TIM4 not present in the selected device"
#endif

#if CH32_ICU_USE_TIM5 && !CH32_HAS_TIM5
#error "TIM5 not present in the selected device"
#endif

#if CH32_ICU_USE_TIM8 && !CH32_HAS_TIM8
#error "TIM8 not present in the selected device"
#endif

#if !CH32_ICU_USE_TIM1 && !CH32_ICU_USE_TIM2 && !CH32_ICU_USE_TIM3 &&       \
    !CH32_ICU_USE_TIM4 && !CH32_ICU_USE_TIM5 && !CH32_ICU_USE_TIM8
#error "ICU driver activated but no TIM peripheral assigned"
#endif

/* Checks on allocation of TIMx units.*/
#if CH32_ICU_USE_TIM1
#if defined(CH32_TIM1_IS_USED)
#error "ICUD1 requires TIM1 but the timer is already used"
#else
#define CH32_TIM1_IS_USED
#endif
#endif

#if CH32_ICU_USE_TIM2
#if defined(CH32_TIM2_IS_USED)
#error "ICUD2 requires TIM2 but the timer is already used"
#else
#define CH32_TIM2_IS_USED
#endif
#endif

#if CH32_ICU_USE_TIM3
#if defined(CH32_TIM3_IS_USED)
#error "ICUD3 requires TIM3 but the timer is already used"
#else
#define CH32_TIM3_IS_USED
#endif
#endif

#if CH32_ICU_USE_TIM4
#if defined(CH32_TIM4_IS_USED)
#error "ICUD4 requires TIM4 but the timer is already used"
#else
#define CH32_TIM4_IS_USED
#endif
#endif

#if CH32_ICU_USE_TIM5
#if defined(CH32_TIM5_IS_USED)
#error "ICUD5 requires TIM5 but the timer is already used"
#else
#define CH32_TIM5_IS_USED
#endif
#endif

#if CH32_ICU_USE_TIM8
#if defined(CH32_TIM8_IS_USED)
#error "ICUD8 requires TIM8 but the timer is already used"
#else
#define CH32_TIM8_IS_USED
#endif
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

#define icu_lld_config_fields                                               \
  /* Input channel, 1 or 2.*/                                               \
  icuchannel_t              channel;                                        \
  /* DMAINTENR register initialization data, only the DMA request bits are  \
     used. The interrupt bits belong to the driver.*/                       \
  uint32_t                  dmaintenr;                                      \
  /* ATRLR register initialization data, the counter overflows after this   \
     value. Zero selects the maximum of the counter.*/                      \
  uint32_t                  atrlr

#define icu_lld_driver_fields                                               \
  /* Timer base clock.*/                                                    \
  uint32_t                  clock;                                          \
  /* Maximum value of the ATRLR register.*/                                 \
  uint32_t                  max_atrlr;                                      \
  /* Pointer to the TIMx registers block.*/                                 \
  ch32_tim_t               *tim;                                            \
  /* Capture registers of the width and of the period.*/                    \
  volatile uint32_t         *wccrp;                                         \
  volatile uint32_t         *pccrp;                                         \
  /* Latest edge, as the event it makes, zero if not known.*/               \
  icu_events_t              edge

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Returns the width of the latest pulse.
 *
 * @param[in] icup      pointer to the @p hal_icu_driver_c object
 * @return              The number of ticks.
 *
 * @notapi
 */
#define icu_lld_get_width(icup)                                             \
  ((icucnt_t)(*((icup)->wccrp) + 1U))

/**
 * @brief   Returns the width of the latest cycle.
 *
 * @param[in] icup      pointer to the @p hal_icu_driver_c object
 * @return              The number of ticks.
 *
 * @notapi
 */
#define icu_lld_get_period(icup)                                            \
  ((icucnt_t)(*((icup)->pccrp) + 1U))

/**
 * @brief   Check on notifications status.
 *
 * @param[in] icup      pointer to the @p hal_icu_driver_c object
 * @return              The notifications status.
 *
 * @notapi
 */
#define icu_lld_are_notifications_enabled(icup)                             \
  (bool)(((icup)->tim->DMAINTENR & CH32_TIM_DMAINTENR_IRQ_MASK) != 0U)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if CH32_ICU_USE_TIM1 && !defined(__DOXYGEN__)
extern hal_icu_driver_c ICUD1;
#endif

#if CH32_ICU_USE_TIM2 && !defined(__DOXYGEN__)
extern hal_icu_driver_c ICUD2;
#endif

#if CH32_ICU_USE_TIM3 && !defined(__DOXYGEN__)
extern hal_icu_driver_c ICUD3;
#endif

#if CH32_ICU_USE_TIM4 && !defined(__DOXYGEN__)
extern hal_icu_driver_c ICUD4;
#endif

#if CH32_ICU_USE_TIM5 && !defined(__DOXYGEN__)
extern hal_icu_driver_c ICUD5;
#endif

#if CH32_ICU_USE_TIM8 && !defined(__DOXYGEN__)
extern hal_icu_driver_c ICUD8;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void icu_lld_init(void);
  msg_t icu_lld_start(hal_icu_driver_c *icup);
  void icu_lld_stop(hal_icu_driver_c *icup);
  const hal_icu_config_t *icu_lld_setcfg(hal_icu_driver_c *icup,
                                         const hal_icu_config_t *config);
  const hal_icu_config_t *icu_lld_selcfg(hal_icu_driver_c *icup,
                                         unsigned cfgnum);
  void icu_lld_set_callback(hal_icu_driver_c *icup, drv_cb_t cb);
  void icu_lld_start_capture(hal_icu_driver_c *icup);
  bool icu_lld_wait_capture(hal_icu_driver_c *icup);
  void icu_lld_stop_capture(hal_icu_driver_c *icup);
  void icu_lld_enable_events(hal_icu_driver_c *icup, icu_events_t events);
  void icu_lld_disable_events(hal_icu_driver_c *icup, icu_events_t events);
  void icu_lld_serve_interrupt(hal_icu_driver_c *icup);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_ICU */

#endif /* HAL_ICU_LLD_H */

/** @} */
