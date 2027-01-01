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
 * @file    UM324xF/um32_isr.c
 * @brief   UM324xF Classic HAL ISR handler code.
 *
 * @addtogroup HAL
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if (HAL_USE_PAL && (PAL_USE_WAIT || PAL_USE_CALLBACKS)) || defined(__DOXYGEN__)
/**
 * @brief   EXTI[0] interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_EXTI0_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x0001U);

  OSAL_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI[1] interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_EXTI1_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x0002U);

  OSAL_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI[2] interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_EXTI2_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x0004U);

  OSAL_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI[3] interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_EXTI3_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x0008U);

  OSAL_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI[4] interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_EXTI4_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x0010U);

  OSAL_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI[9:5] interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_EXTI9_5_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x03E0U);

  OSAL_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI[15:10] interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_EXTI15_10_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0xFC00U);

  OSAL_IRQ_EPILOGUE();
}
#endif /* HAL_USE_PAL && (PAL_USE_WAIT || PAL_USE_CALLBACKS) */

#if UM32_ST_USE_TIM2 || defined(__DOXYGEN__)
/**
 * @brief   TIM2 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_TIM2_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  st_lld_serve_interrupt();

  OSAL_IRQ_EPILOGUE();
}
#endif

#if UM32_ST_USE_TIM3 || defined(__DOXYGEN__)
/**
 * @brief   TIM3 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_TIM3_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  st_lld_serve_interrupt();

  OSAL_IRQ_EPILOGUE();
}
#endif

#if UM32_ST_USE_TIM4 || defined(__DOXYGEN__)
/**
 * @brief   TIM4 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_TIM4_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  st_lld_serve_interrupt();

  OSAL_IRQ_EPILOGUE();
}
#endif

#if UM32_ST_USE_TIM5 || defined(__DOXYGEN__)
/**
 * @brief   TIM5 interrupt handler.
 *
 * @isr
 */
OSAL_IRQ_HANDLER(UM32_TIM5_HANDLER) {

  OSAL_IRQ_PROLOGUE();

  st_lld_serve_interrupt();

  OSAL_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Enables IRQ sources.
 *
 * @notapi
 */
void irqInit(void) {

#if UM32_ST_USE_TIM2
  nvicEnableVector(UM32_TIM2_NUMBER, UM32_ST_IRQ_PRIORITY);
#endif
#if UM32_ST_USE_TIM3
  nvicEnableVector(UM32_TIM3_NUMBER, UM32_ST_IRQ_PRIORITY);
#endif
#if UM32_ST_USE_TIM4
  nvicEnableVector(UM32_TIM4_NUMBER, UM32_ST_IRQ_PRIORITY);
#endif
#if UM32_ST_USE_TIM5
  nvicEnableVector(UM32_TIM5_NUMBER, UM32_ST_IRQ_PRIORITY);
#endif
#if HAL_USE_PAL && (PAL_USE_WAIT || PAL_USE_CALLBACKS)
  nvicEnableVector(UM32_EXTI0_NUMBER, UM32_IRQ_EXTI_PRIORITY);
  nvicEnableVector(UM32_EXTI1_NUMBER, UM32_IRQ_EXTI_PRIORITY);
  nvicEnableVector(UM32_EXTI2_NUMBER, UM32_IRQ_EXTI_PRIORITY);
  nvicEnableVector(UM32_EXTI3_NUMBER, UM32_IRQ_EXTI_PRIORITY);
  nvicEnableVector(UM32_EXTI4_NUMBER, UM32_IRQ_EXTI_PRIORITY);
  nvicEnableVector(UM32_EXTI9_5_NUMBER, UM32_IRQ_EXTI_PRIORITY);
  nvicEnableVector(UM32_EXTI15_10_NUMBER, UM32_IRQ_EXTI_PRIORITY);
#endif
}

/**
 * @brief   Disables IRQ sources.
 *
 * @notapi
 */
void irqDeinit(void) {

#if UM32_ST_USE_TIM2
  nvicDisableVector(UM32_TIM2_NUMBER);
#endif
#if UM32_ST_USE_TIM3
  nvicDisableVector(UM32_TIM3_NUMBER);
#endif
#if UM32_ST_USE_TIM4
  nvicDisableVector(UM32_TIM4_NUMBER);
#endif
#if UM32_ST_USE_TIM5
  nvicDisableVector(UM32_TIM5_NUMBER);
#endif
#if HAL_USE_PAL && (PAL_USE_WAIT || PAL_USE_CALLBACKS)
  nvicDisableVector(UM32_EXTI0_NUMBER);
  nvicDisableVector(UM32_EXTI1_NUMBER);
  nvicDisableVector(UM32_EXTI2_NUMBER);
  nvicDisableVector(UM32_EXTI3_NUMBER);
  nvicDisableVector(UM32_EXTI4_NUMBER);
  nvicDisableVector(UM32_EXTI9_5_NUMBER);
  nvicDisableVector(UM32_EXTI15_10_NUMBER);
#endif
}

/** @} */
