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
 * @file    TIMv1/ch32_tim.inc
 * @brief   Shared TIM handlers.
 *
 * @addtogroup CH32_TIM_HANDLER
 * @{
 */

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if defined(CH32_TIM1_IS_USED)
#if !defined(CH32_IRQ_TIM1_UP_PRIORITY)
#error "CH32_IRQ_TIM1_UP_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM1_UP_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM1_UP_PRIORITY"
#endif
#if !defined(CH32_IRQ_TIM1_CC_PRIORITY)
#error "CH32_IRQ_TIM1_CC_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM1_CC_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM1_CC_PRIORITY"
#endif
#endif

/* TIM2 is an advanced timer with separate vectors on some devices.*/
#if defined(CH32_TIM2_IS_USED)
#if defined(CH32_TIM2_UP_HANDLER)
#if !defined(CH32_IRQ_TIM2_UP_PRIORITY)
#error "CH32_IRQ_TIM2_UP_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM2_UP_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM2_UP_PRIORITY"
#endif
#if !defined(CH32_IRQ_TIM2_CC_PRIORITY)
#error "CH32_IRQ_TIM2_CC_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM2_CC_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM2_CC_PRIORITY"
#endif
#else
#if !defined(CH32_IRQ_TIM2_PRIORITY)
#error "CH32_IRQ_TIM2_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM2_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM2_PRIORITY"
#endif
#endif
#endif

#if defined(CH32_TIM3_IS_USED)
#if !defined(CH32_IRQ_TIM3_PRIORITY)
#error "CH32_IRQ_TIM3_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM3_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM3_PRIORITY"
#endif
#endif

#if defined(CH32_TIM4_IS_USED)
#if !defined(CH32_IRQ_TIM4_PRIORITY)
#error "CH32_IRQ_TIM4_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM4_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM4_PRIORITY"
#endif
#endif

#if defined(CH32_TIM5_IS_USED)
#if !defined(CH32_IRQ_TIM5_PRIORITY)
#error "CH32_IRQ_TIM5_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM5_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM5_PRIORITY"
#endif
#endif

#if defined(CH32_TIM6_IS_USED)
#if !defined(CH32_IRQ_TIM6_PRIORITY)
#error "CH32_IRQ_TIM6_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM6_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM6_PRIORITY"
#endif
#endif

#if defined(CH32_TIM7_IS_USED)
#if !defined(CH32_IRQ_TIM7_PRIORITY)
#error "CH32_IRQ_TIM7_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM7_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM7_PRIORITY"
#endif
#endif

#if defined(CH32_TIM8_IS_USED)
#if !defined(CH32_IRQ_TIM8_UP_PRIORITY)
#error "CH32_IRQ_TIM8_UP_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM8_UP_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM8_UP_PRIORITY"
#endif
#if !defined(CH32_IRQ_TIM8_CC_PRIORITY)
#error "CH32_IRQ_TIM8_CC_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_TIM8_CC_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_TIM8_CC_PRIORITY"
#endif
#endif

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static inline void ch32_tim_irq_init(void) {

#if defined(CH32_TIM1_IS_USED)
  pficEnableVector(CH32_TIM1_UP_NUMBER, CH32_IRQ_TIM1_UP_PRIORITY);
  pficEnableVector(CH32_TIM1_CC_NUMBER, CH32_IRQ_TIM1_CC_PRIORITY);
#endif
#if defined(CH32_TIM2_IS_USED)
#if defined(CH32_TIM2_UP_HANDLER)
  pficEnableVector(CH32_TIM2_UP_NUMBER, CH32_IRQ_TIM2_UP_PRIORITY);
  pficEnableVector(CH32_TIM2_CC_NUMBER, CH32_IRQ_TIM2_CC_PRIORITY);
#else
  pficEnableVector(CH32_TIM2_NUMBER, CH32_IRQ_TIM2_PRIORITY);
#endif
#endif
#if defined(CH32_TIM3_IS_USED)
  pficEnableVector(CH32_TIM3_NUMBER, CH32_IRQ_TIM3_PRIORITY);
#endif
#if defined(CH32_TIM4_IS_USED)
  pficEnableVector(CH32_TIM4_NUMBER, CH32_IRQ_TIM4_PRIORITY);
#endif
#if defined(CH32_TIM5_IS_USED)
  pficEnableVector(CH32_TIM5_NUMBER, CH32_IRQ_TIM5_PRIORITY);
#endif
#if defined(CH32_TIM6_IS_USED)
  pficEnableVector(CH32_TIM6_NUMBER, CH32_IRQ_TIM6_PRIORITY);
#endif
#if defined(CH32_TIM7_IS_USED)
  pficEnableVector(CH32_TIM7_NUMBER, CH32_IRQ_TIM7_PRIORITY);
#endif
#if defined(CH32_TIM8_IS_USED)
  pficEnableVector(CH32_TIM8_UP_NUMBER, CH32_IRQ_TIM8_UP_PRIORITY);
  pficEnableVector(CH32_TIM8_CC_NUMBER, CH32_IRQ_TIM8_CC_PRIORITY);
#endif
}

static inline void ch32_tim_irq_deinit(void) {

#if defined(CH32_TIM1_IS_USED)
  pficDisableVector(CH32_TIM1_UP_NUMBER);
  pficDisableVector(CH32_TIM1_CC_NUMBER);
#endif
#if defined(CH32_TIM2_IS_USED)
#if defined(CH32_TIM2_UP_HANDLER)
  pficDisableVector(CH32_TIM2_UP_NUMBER);
  pficDisableVector(CH32_TIM2_CC_NUMBER);
#else
  pficDisableVector(CH32_TIM2_NUMBER);
#endif
#endif
#if defined(CH32_TIM3_IS_USED)
  pficDisableVector(CH32_TIM3_NUMBER);
#endif
#if defined(CH32_TIM4_IS_USED)
  pficDisableVector(CH32_TIM4_NUMBER);
#endif
#if defined(CH32_TIM5_IS_USED)
  pficDisableVector(CH32_TIM5_NUMBER);
#endif
#if defined(CH32_TIM6_IS_USED)
  pficDisableVector(CH32_TIM6_NUMBER);
#endif
#if defined(CH32_TIM7_IS_USED)
  pficDisableVector(CH32_TIM7_NUMBER);
#endif
#if defined(CH32_TIM8_IS_USED)
  pficDisableVector(CH32_TIM8_UP_NUMBER);
  pficDisableVector(CH32_TIM8_CC_NUMBER);
#endif
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if defined(CH32_TIM1_IS_USED) || defined(__DOXYGEN__)
/**
 * @brief   TIM1-UP interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM1_UP_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_GPT == TRUE) && (CH32_GPT_USE_TIM1 == TRUE)
  gpt_lld_serve_interrupt(&GPTD1);
#endif
#if (HAL_USE_ICU == TRUE) && (CH32_ICU_USE_TIM1 == TRUE)
  icu_lld_serve_interrupt(&ICUD1);
#endif
#if (HAL_USE_PWM == TRUE) && (CH32_PWM_USE_TIM1 == TRUE)
  pwm_lld_serve_interrupt(&PWMD1);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if defined(CH32_TIM1_IS_USED) || defined(__DOXYGEN__)
/**
 * @brief   TIM1-CC interrupt handler.
 * @note    Not used by the GPT driver.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM1_CC_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_ICU == TRUE) && (CH32_ICU_USE_TIM1 == TRUE)
  icu_lld_serve_interrupt(&ICUD1);
#endif
#if (HAL_USE_PWM == TRUE) && (CH32_PWM_USE_TIM1 == TRUE)
  pwm_lld_serve_interrupt(&PWMD1);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if (defined(CH32_TIM2_IS_USED) && defined(CH32_TIM2_UP_HANDLER)) ||       \
    defined(__DOXYGEN__)
/**
 * @brief   TIM2-UP interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM2_UP_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_GPT == TRUE) && (CH32_GPT_USE_TIM2 == TRUE)
  gpt_lld_serve_interrupt(&GPTD2);
#endif
#if (HAL_USE_ICU == TRUE) && (CH32_ICU_USE_TIM2 == TRUE)
  icu_lld_serve_interrupt(&ICUD2);
#endif
#if (HAL_USE_PWM == TRUE) && (CH32_PWM_USE_TIM2 == TRUE)
  pwm_lld_serve_interrupt(&PWMD2);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if (defined(CH32_TIM2_IS_USED) && defined(CH32_TIM2_UP_HANDLER)) ||       \
    defined(__DOXYGEN__)
/**
 * @brief   TIM2-CC interrupt handler.
 * @note    Not used by the GPT driver.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM2_CC_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_ICU == TRUE) && (CH32_ICU_USE_TIM2 == TRUE)
  icu_lld_serve_interrupt(&ICUD2);
#endif
#if (HAL_USE_PWM == TRUE) && (CH32_PWM_USE_TIM2 == TRUE)
  pwm_lld_serve_interrupt(&PWMD2);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if (defined(CH32_TIM2_IS_USED) && !defined(CH32_TIM2_UP_HANDLER)) ||      \
    defined(__DOXYGEN__)
/**
 * @brief   TIM2 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM2_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_GPT == TRUE) && (CH32_GPT_USE_TIM2 == TRUE)
  gpt_lld_serve_interrupt(&GPTD2);
#endif
#if (HAL_USE_ICU == TRUE) && (CH32_ICU_USE_TIM2 == TRUE)
  icu_lld_serve_interrupt(&ICUD2);
#endif
#if (HAL_USE_PWM == TRUE) && (CH32_PWM_USE_TIM2 == TRUE)
  pwm_lld_serve_interrupt(&PWMD2);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if defined(CH32_TIM3_IS_USED) || defined(__DOXYGEN__)
/**
 * @brief   TIM3 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM3_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_GPT == TRUE) && (CH32_GPT_USE_TIM3 == TRUE)
  gpt_lld_serve_interrupt(&GPTD3);
#endif
#if (HAL_USE_ICU == TRUE) && (CH32_ICU_USE_TIM3 == TRUE)
  icu_lld_serve_interrupt(&ICUD3);
#endif
#if (HAL_USE_PWM == TRUE) && (CH32_PWM_USE_TIM3 == TRUE)
  pwm_lld_serve_interrupt(&PWMD3);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if defined(CH32_TIM4_IS_USED) || defined(__DOXYGEN__)
/**
 * @brief   TIM4 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM4_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_GPT == TRUE) && (CH32_GPT_USE_TIM4 == TRUE)
  gpt_lld_serve_interrupt(&GPTD4);
#endif
#if (HAL_USE_ICU == TRUE) && (CH32_ICU_USE_TIM4 == TRUE)
  icu_lld_serve_interrupt(&ICUD4);
#endif
#if (HAL_USE_PWM == TRUE) && (CH32_PWM_USE_TIM4 == TRUE)
  pwm_lld_serve_interrupt(&PWMD4);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if defined(CH32_TIM5_IS_USED) || defined(__DOXYGEN__)
/**
 * @brief   TIM5 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM5_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_GPT == TRUE) && (CH32_GPT_USE_TIM5 == TRUE)
  gpt_lld_serve_interrupt(&GPTD5);
#endif
#if (HAL_USE_ICU == TRUE) && (CH32_ICU_USE_TIM5 == TRUE)
  icu_lld_serve_interrupt(&ICUD5);
#endif
#if (HAL_USE_PWM == TRUE) && (CH32_PWM_USE_TIM5 == TRUE)
  pwm_lld_serve_interrupt(&PWMD5);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if defined(CH32_TIM6_IS_USED) || defined(__DOXYGEN__)
/**
 * @brief   TIM6 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM6_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_GPT == TRUE) && (CH32_GPT_USE_TIM6 == TRUE)
  gpt_lld_serve_interrupt(&GPTD6);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if defined(CH32_TIM7_IS_USED) || defined(__DOXYGEN__)
/**
 * @brief   TIM7 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM7_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_GPT == TRUE) && (CH32_GPT_USE_TIM7 == TRUE)
  gpt_lld_serve_interrupt(&GPTD7);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if defined(CH32_TIM8_IS_USED) || defined(__DOXYGEN__)
/**
 * @brief   TIM8-UP interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM8_UP_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_GPT == TRUE) && (CH32_GPT_USE_TIM8 == TRUE)
  gpt_lld_serve_interrupt(&GPTD8);
#endif
#if (HAL_USE_ICU == TRUE) && (CH32_ICU_USE_TIM8 == TRUE)
  icu_lld_serve_interrupt(&ICUD8);
#endif
#if (HAL_USE_PWM == TRUE) && (CH32_PWM_USE_TIM8 == TRUE)
  pwm_lld_serve_interrupt(&PWMD8);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if defined(CH32_TIM8_IS_USED) || defined(__DOXYGEN__)
/**
 * @brief   TIM8-CC interrupt handler.
 * @note    Not used by the GPT driver.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_TIM8_CC_HANDLER) {

  CH_IRQ_PROLOGUE();

#if (HAL_USE_ICU == TRUE) && (CH32_ICU_USE_TIM8 == TRUE)
  icu_lld_serve_interrupt(&ICUD8);
#endif
#if (HAL_USE_PWM == TRUE) && (CH32_PWM_USE_TIM8 == TRUE)
  pwm_lld_serve_interrupt(&PWMD8);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/** @} */
