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
 * @file    SYSTICKv1/hal_st_lld.h
 * @brief   UM324xF Classic HAL ST subsystem low level driver header.
 * @details This header is designed to be include-able without having to
 *          include other files from the HAL.
 *
 * @addtogroup ST
 * @{
 */

#ifndef HAL_ST_LLD_H
#define HAL_ST_LLD_H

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
 * @brief   SysTick and free-running timer IRQ priority.
 */
#if !defined(UM32_ST_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define UM32_ST_IRQ_PRIORITY                8
#endif

/**
 * @brief   TIMx unit (by number) to be used for free running operations.
 * @note    You must select a 32-bit timer (TIM2 or TIM5) if a 32-bit
 *          @p systick_t type is required.
 * @note    Timers 2, 3, 4 and 5 are supported.
 */
#if !defined(UM32_ST_USE_TIMER) || defined(__DOXYGEN__)
#define UM32_ST_USE_TIMER                   2
#endif

/**
 * @brief   Overrides the number of supported alarms.
 * @note    Zero means do not override.
 */
#if !defined(UM32_ST_OVERRIDE_ALARMS) || defined(__DOXYGEN__)
#define UM32_ST_OVERRIDE_ALARMS             1
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if OSAL_ST_MODE == OSAL_ST_MODE_FREERUNNING

#if UM32_ST_USE_TIMER == 2

#if defined(UM32_TIM2_IS_USED)
#error "ST requires TIM2 but the timer is already used"
#else
#define UM32_TIM2_IS_USED
#endif

#if defined(UM32_TIM2_SUPPRESS_ISR)
#define UM32_SYSTICK_SUPPRESS_ISR
#endif

#define UM32_ST_TIM                         TIM2
#define ST_LLD_NUM_ALARMS                   UM32_TIM2_CHANNELS
#define UM32_ST_USE_SYSTICK                 FALSE
#define UM32_ST_USE_TIM2                    TRUE
#define UM32_ST_USE_TIM3                    FALSE
#define UM32_ST_USE_TIM4                    FALSE
#define UM32_ST_USE_TIM5                    FALSE

#elif UM32_ST_USE_TIMER == 3

#if defined(UM32_TIM3_IS_USED)
#error "ST requires TIM3 but the timer is already used"
#else
#define UM32_TIM3_IS_USED
#endif

#if defined(UM32_TIM3_SUPPRESS_ISR)
#define UM32_SYSTICK_SUPPRESS_ISR
#endif

#define UM32_ST_TIM                         TIM3
#define ST_LLD_NUM_ALARMS                   UM32_TIM3_CHANNELS
#define UM32_ST_USE_SYSTICK                 FALSE
#define UM32_ST_USE_TIM2                    FALSE
#define UM32_ST_USE_TIM3                    TRUE
#define UM32_ST_USE_TIM4                    FALSE
#define UM32_ST_USE_TIM5                    FALSE

#elif UM32_ST_USE_TIMER == 4

#if defined(UM32_TIM4_IS_USED)
#error "ST requires TIM4 but the timer is already used"
#else
#define UM32_TIM4_IS_USED
#endif

#if defined(UM32_TIM4_SUPPRESS_ISR)
#define UM32_SYSTICK_SUPPRESS_ISR
#endif

#define UM32_ST_TIM                         TIM4
#define ST_LLD_NUM_ALARMS                   UM32_TIM4_CHANNELS
#define UM32_ST_USE_SYSTICK                 FALSE
#define UM32_ST_USE_TIM2                    FALSE
#define UM32_ST_USE_TIM3                    FALSE
#define UM32_ST_USE_TIM4                    TRUE
#define UM32_ST_USE_TIM5                    FALSE

#elif UM32_ST_USE_TIMER == 5

#if defined(UM32_TIM5_IS_USED)
#error "ST requires TIM5 but the timer is already used"
#else
#define UM32_TIM5_IS_USED
#endif

#if defined(UM32_TIM5_SUPPRESS_ISR)
#define UM32_SYSTICK_SUPPRESS_ISR
#endif

#define UM32_ST_TIM                         TIM5
#define ST_LLD_NUM_ALARMS                   UM32_TIM5_CHANNELS
#define UM32_ST_USE_SYSTICK                 FALSE
#define UM32_ST_USE_TIM2                    FALSE
#define UM32_ST_USE_TIM3                    FALSE
#define UM32_ST_USE_TIM4                    FALSE
#define UM32_ST_USE_TIM5                    TRUE

#else
#error "UM32_ST_USE_TIMER specifies an unsupported timer"
#endif

#if (UM32_ST_OVERRIDE_ALARMS < 0) ||                                        \
    (UM32_ST_OVERRIDE_ALARMS > ST_LLD_NUM_ALARMS)
#error "invalid UM32_ST_OVERRIDE_ALARMS value"
#endif

#if UM32_ST_OVERRIDE_ALARMS > 0
#undef ST_LLD_NUM_ALARMS
#define ST_LLD_NUM_ALARMS                   UM32_ST_OVERRIDE_ALARMS
#endif

#elif OSAL_ST_MODE == OSAL_ST_MODE_PERIODIC

#define UM32_ST_USE_SYSTICK                 TRUE
#define UM32_ST_USE_TIM2                    FALSE
#define UM32_ST_USE_TIM3                    FALSE
#define UM32_ST_USE_TIM4                    FALSE
#define UM32_ST_USE_TIM5                    FALSE

#else

#define UM32_ST_USE_SYSTICK                 FALSE
#define UM32_ST_USE_TIM2                    FALSE
#define UM32_ST_USE_TIM3                    FALSE
#define UM32_ST_USE_TIM4                    FALSE
#define UM32_ST_USE_TIM5                    FALSE

#endif /* OSAL_ST_MODE */

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  void st_lld_init(void);
  void st_lld_serve_interrupt(void);
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Driver inline functions.                                                  */
/*===========================================================================*/

#if (OSAL_ST_MODE == OSAL_ST_MODE_FREERUNNING) || defined(__DOXYGEN__)

/**
 * @brief   Returns the time counter value.
 *
 * @return              The counter value.
 *
 * @notapi
 */
static inline systime_t st_lld_get_counter(void) {

  return (systime_t)UM32_ST_TIM->CNT;
}

/**
 * @brief   Starts the alarm.
 * @note    Makes sure that no spurious alarms are triggered after
 *          this call.
 *
 * @param[in] abstime   the time to be set for the first alarm
 *
 * @notapi
 */
static inline void st_lld_start_alarm(systime_t abstime) {

  UM32_ST_TIM->CCR1 = (uint32_t)abstime;
  UM32_ST_TIM->SR   = ~TIM_SR_CC1IF;
#if ST_LLD_NUM_ALARMS == 1
  UM32_ST_TIM->DIER = TIM_DIER_CC1IE;
#else
  UM32_ST_TIM->DIER |= TIM_DIER_CC1IE;
#endif
}

/**
 * @brief   Stops the alarm interrupt.
 *
 * @notapi
 */
static inline void st_lld_stop_alarm(void) {

#if ST_LLD_NUM_ALARMS == 1
  UM32_ST_TIM->DIER = 0U;
#else
  UM32_ST_TIM->DIER &= ~TIM_DIER_CC1IE;
#endif
}

/**
 * @brief   Sets the alarm time.
 *
 * @param[in] abstime   the time to be set for the next alarm
 *
 * @notapi
 */
static inline void st_lld_set_alarm(systime_t abstime) {

  UM32_ST_TIM->CCR1 = (uint32_t)abstime;
}

/**
 * @brief   Returns the current alarm time.
 *
 * @return              The currently set alarm time.
 *
 * @notapi
 */
static inline systime_t st_lld_get_alarm(void) {

  return (systime_t)UM32_ST_TIM->CCR1;
}

/**
 * @brief   Determines if the alarm is active.
 *
 * @return              The alarm status.
 * @retval false        if the alarm is not active.
 * @retval true         if the alarm is active.
 *
 * @notapi
 */
static inline bool st_lld_is_alarm_active(void) {

  return (bool)((UM32_ST_TIM->DIER & TIM_DIER_CC1IE) != 0U);
}

#if (ST_LLD_NUM_ALARMS > 1) || defined(__DOXYGEN__)
/**
 * @brief   Sets an alarm compare register by channel index.
 *
 * @param[in] alarm     alarm channel number (0..3)
 * @param[in] abstime   compare value
 *
 * @notapi
 */
static inline void st_lld_set_alarm_n(unsigned alarm, systime_t abstime) {

  switch (alarm) {
  case 0U:
    UM32_ST_TIM->CCR1 = (uint32_t)abstime;
    break;
  case 1U:
    UM32_ST_TIM->CCR2 = (uint32_t)abstime;
    break;
  case 2U:
    UM32_ST_TIM->CCR3 = (uint32_t)abstime;
    break;
  default:
    UM32_ST_TIM->CCR4 = (uint32_t)abstime;
    break;
  }
}

/**
 * @brief   Returns an alarm current time.
 *
 * @param[in] alarm     alarm channel number (0..3)
 * @return              The currently set alarm time.
 *
 * @notapi
 */
static inline systime_t st_lld_get_alarm_n(unsigned alarm) {

  switch (alarm) {
  case 0U:
    return (systime_t)UM32_ST_TIM->CCR1;
  case 1U:
    return (systime_t)UM32_ST_TIM->CCR2;
  case 2U:
    return (systime_t)UM32_ST_TIM->CCR3;
  default:
    return (systime_t)UM32_ST_TIM->CCR4;
  }
}

/**
 * @brief   Starts an alarm.
 *
 * @param[in] alarm     alarm channel number (0..3)
 * @param[in] abstime   the time to be set for the first alarm
 *
 * @notapi
 */
static inline void st_lld_start_alarm_n(unsigned alarm, systime_t abstime) {

  st_lld_set_alarm_n(alarm, abstime);
  UM32_ST_TIM->SR    = ~(TIM_SR_CC1IF << alarm);
  UM32_ST_TIM->DIER |= (TIM_DIER_CC1IE << alarm);
}

/**
 * @brief   Stops an alarm interrupt.
 *
 * @param[in] alarm     alarm channel number (0..3)
 *
 * @notapi
 */
static inline void st_lld_stop_alarm_n(unsigned alarm) {

  UM32_ST_TIM->DIER &= ~(TIM_DIER_CC1IE << alarm);
}

/**
 * @brief   Determines if an alarm is active.
 *
 * @param[in] alarm     alarm channel number (0..3)
 * @return              The alarm status.
 * @retval false        if the alarm is not active.
 * @retval true         if the alarm is active.
 *
 * @notapi
 */
static inline bool st_lld_is_alarm_active_n(unsigned alarm) {

  return (bool)((UM32_ST_TIM->DIER & (TIM_DIER_CC1IE << alarm)) != 0U);
}
#endif /* ST_LLD_NUM_ALARMS > 1 */

#endif /* OSAL_ST_MODE == OSAL_ST_MODE_FREERUNNING */

#endif /* HAL_ST_LLD_H */

/** @} */
