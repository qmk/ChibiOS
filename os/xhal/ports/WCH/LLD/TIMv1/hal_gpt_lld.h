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
 * @file    TIMv1/hal_gpt_lld.h
 * @brief   CH32 GPT subsystem low level driver header.
 *
 * @addtogroup GPT
 * @{
 */

#ifndef HAL_GPT_LLD_H
#define HAL_GPT_LLD_H

#include "ch32_tim.h"

#if HAL_USE_GPT || defined(__DOXYGEN__)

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
 * @brief   GPTD1 driver enable switch.
 * @details If set to @p TRUE the support for GPTD1 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_GPT_USE_TIM1) || defined(__DOXYGEN__)
#define CH32_GPT_USE_TIM1                   FALSE
#endif

/**
 * @brief   GPTD2 driver enable switch.
 * @details If set to @p TRUE the support for GPTD2 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_GPT_USE_TIM2) || defined(__DOXYGEN__)
#define CH32_GPT_USE_TIM2                   FALSE
#endif

/**
 * @brief   GPTD3 driver enable switch.
 * @details If set to @p TRUE the support for GPTD3 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_GPT_USE_TIM3) || defined(__DOXYGEN__)
#define CH32_GPT_USE_TIM3                   FALSE
#endif

/**
 * @brief   GPTD4 driver enable switch.
 * @details If set to @p TRUE the support for GPTD4 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_GPT_USE_TIM4) || defined(__DOXYGEN__)
#define CH32_GPT_USE_TIM4                   FALSE
#endif

/**
 * @brief   GPTD5 driver enable switch.
 * @details If set to @p TRUE the support for GPTD5 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_GPT_USE_TIM5) || defined(__DOXYGEN__)
#define CH32_GPT_USE_TIM5                   FALSE
#endif

/**
 * @brief   GPTD6 driver enable switch.
 * @details If set to @p TRUE the support for GPTD6 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_GPT_USE_TIM6) || defined(__DOXYGEN__)
#define CH32_GPT_USE_TIM6                   FALSE
#endif

/**
 * @brief   GPTD7 driver enable switch.
 * @details If set to @p TRUE the support for GPTD7 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_GPT_USE_TIM7) || defined(__DOXYGEN__)
#define CH32_GPT_USE_TIM7                   FALSE
#endif

/**
 * @brief   GPTD8 driver enable switch.
 * @details If set to @p TRUE the support for GPTD8 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_GPT_USE_TIM8) || defined(__DOXYGEN__)
#define CH32_GPT_USE_TIM8                   FALSE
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

#if !defined(CH32_HAS_TIM6)
#define CH32_HAS_TIM6                       FALSE
#endif

#if !defined(CH32_HAS_TIM7)
#define CH32_HAS_TIM7                       FALSE
#endif

#if !defined(CH32_HAS_TIM8)
#define CH32_HAS_TIM8                       FALSE
#endif

#if CH32_GPT_USE_TIM1 && !CH32_HAS_TIM1
#error "TIM1 not present in the selected device"
#endif

#if CH32_GPT_USE_TIM2 && !CH32_HAS_TIM2
#error "TIM2 not present in the selected device"
#endif

#if CH32_GPT_USE_TIM3 && !CH32_HAS_TIM3
#error "TIM3 not present in the selected device"
#endif

#if CH32_GPT_USE_TIM4 && !CH32_HAS_TIM4
#error "TIM4 not present in the selected device"
#endif

#if CH32_GPT_USE_TIM5 && !CH32_HAS_TIM5
#error "TIM5 not present in the selected device"
#endif

#if CH32_GPT_USE_TIM6 && !CH32_HAS_TIM6
#error "TIM6 not present in the selected device"
#endif

#if CH32_GPT_USE_TIM7 && !CH32_HAS_TIM7
#error "TIM7 not present in the selected device"
#endif

#if CH32_GPT_USE_TIM8 && !CH32_HAS_TIM8
#error "TIM8 not present in the selected device"
#endif

#if !CH32_GPT_USE_TIM1 && !CH32_GPT_USE_TIM2 && !CH32_GPT_USE_TIM3 &&       \
    !CH32_GPT_USE_TIM4 && !CH32_GPT_USE_TIM5 && !CH32_GPT_USE_TIM6 &&       \
    !CH32_GPT_USE_TIM7 && !CH32_GPT_USE_TIM8
#error "GPT driver activated but no TIM peripheral assigned"
#endif

/* Checks on allocation of TIMx units.*/
#if CH32_GPT_USE_TIM1
#if defined(CH32_TIM1_IS_USED)
#error "GPTD1 requires TIM1 but the timer is already used"
#else
#define CH32_TIM1_IS_USED
#endif
#endif

#if CH32_GPT_USE_TIM2
#if defined(CH32_TIM2_IS_USED)
#error "GPTD2 requires TIM2 but the timer is already used"
#else
#define CH32_TIM2_IS_USED
#endif
#endif

#if CH32_GPT_USE_TIM3
#if defined(CH32_TIM3_IS_USED)
#error "GPTD3 requires TIM3 but the timer is already used"
#else
#define CH32_TIM3_IS_USED
#endif
#endif

#if CH32_GPT_USE_TIM4
#if defined(CH32_TIM4_IS_USED)
#error "GPTD4 requires TIM4 but the timer is already used"
#else
#define CH32_TIM4_IS_USED
#endif
#endif

#if CH32_GPT_USE_TIM5
#if defined(CH32_TIM5_IS_USED)
#error "GPTD5 requires TIM5 but the timer is already used"
#else
#define CH32_TIM5_IS_USED
#endif
#endif

#if CH32_GPT_USE_TIM6
#if defined(CH32_TIM6_IS_USED)
#error "GPTD6 requires TIM6 but the timer is already used"
#else
#define CH32_TIM6_IS_USED
#endif
#endif

#if CH32_GPT_USE_TIM7
#if defined(CH32_TIM7_IS_USED)
#error "GPTD7 requires TIM7 but the timer is already used"
#else
#define CH32_TIM7_IS_USED
#endif
#endif

#if CH32_GPT_USE_TIM8
#if defined(CH32_TIM8_IS_USED)
#error "GPTD8 requires TIM8 but the timer is already used"
#else
#define CH32_TIM8_IS_USED
#endif
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

#define gpt_lld_config_fields                                               \
  /* CTLR2 register initialization data, for example the trigger output     \
     selection of the MMS field. With MMS 000 and 010 the start of the      \
     timer also makes a pulse on TRGO.*/                                    \
  uint32_t                  ctlr2;                                          \
  /* DMAINTENR register initialization data, only the DMA request bits are  \
     used. The interrupt bits belong to the driver.*/                       \
  uint32_t                  dmaintenr

#define gpt_lld_driver_fields                                               \
  /* Clock of the timer counter, before the prescaler.*/                    \
  uint32_t                  clock;                                          \
  /* Pointer to the timer registers block.*/                                \
  ch32_tim_t               *tim;                                            \
  /* Longest interval of the timer, in ticks.*/                             \
  gptcnt_t                  maxinterval

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Returns the interval of GPT peripheral.
 * @pre     The GPT unit must be running in continuous mode.
 *
 * @param[in] gptp      pointer to a @p hal_gpt_driver_c object
 * @return              The current interval.
 *
 * @notapi
 */
#define gpt_lld_get_interval(gptp) ((gptcnt_t)((gptp)->tim->ATRLR + 1U))

/**
 * @brief   Returns the counter value of GPT peripheral.
 * @pre     The GPT unit must be running in continuous mode.
 * @note    The nature of the counter is not defined, it may count upward
 *          or downward, it could be continuously running or not.
 *
 * @param[in] gptp      pointer to a @p hal_gpt_driver_c object
 * @return              The current counter value.
 *
 * @notapi
 */
#define gpt_lld_get_counter(gptp) ((gptcnt_t)(gptp)->tim->CNT)

/**
 * @brief   Returns the TIM associated with a GPT.
 *
 * @param[in] gptp      pointer to the @p hal_gpt_driver_c object
 * @return              The TIM reference.
 *
 * @notapi
 */
#define gpt_lld_get_timer(gptp) ((gptp)->tim)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if CH32_GPT_USE_TIM1 && !defined(__DOXYGEN__)
extern hal_gpt_driver_c GPTD1;
#endif

#if CH32_GPT_USE_TIM2 && !defined(__DOXYGEN__)
extern hal_gpt_driver_c GPTD2;
#endif

#if CH32_GPT_USE_TIM3 && !defined(__DOXYGEN__)
extern hal_gpt_driver_c GPTD3;
#endif

#if CH32_GPT_USE_TIM4 && !defined(__DOXYGEN__)
extern hal_gpt_driver_c GPTD4;
#endif

#if CH32_GPT_USE_TIM5 && !defined(__DOXYGEN__)
extern hal_gpt_driver_c GPTD5;
#endif

#if CH32_GPT_USE_TIM6 && !defined(__DOXYGEN__)
extern hal_gpt_driver_c GPTD6;
#endif

#if CH32_GPT_USE_TIM7 && !defined(__DOXYGEN__)
extern hal_gpt_driver_c GPTD7;
#endif

#if CH32_GPT_USE_TIM8 && !defined(__DOXYGEN__)
extern hal_gpt_driver_c GPTD8;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void gpt_lld_init(void);
  msg_t gpt_lld_start(hal_gpt_driver_c *gptp);
  void gpt_lld_stop(hal_gpt_driver_c *gptp);
  const hal_gpt_config_t *gpt_lld_setcfg(hal_gpt_driver_c *gptp,
                                         const hal_gpt_config_t *config);
  const hal_gpt_config_t *gpt_lld_selcfg(hal_gpt_driver_c *gptp,
                                         unsigned cfgnum);
  void gpt_lld_set_callback(hal_gpt_driver_c *gptp, drv_cb_t cb);
  msg_t gpt_lld_start_timer(hal_gpt_driver_c *gptp, gptcnt_t interval);
  msg_t gpt_lld_change_interval(hal_gpt_driver_c *gptp, gptcnt_t interval);
  void gpt_lld_stop_timer(hal_gpt_driver_c *gptp);
  msg_t gpt_lld_polled_delay(hal_gpt_driver_c *gptp, gptcnt_t interval);
  void gpt_lld_serve_interrupt(hal_gpt_driver_c *gptp);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_GPT */

#endif /* HAL_GPT_LLD_H */

/** @} */
