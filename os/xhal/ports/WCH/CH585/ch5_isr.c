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
 * @file    CH585/ch5_isr.c
 * @brief   CH585 interrupt dispatch.
 *
 * @addtogroup CH585_ISR
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if HAL_USE_PAL && (PAL_USE_WAIT || PAL_USE_CALLBACKS)
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH5_IRQ_GPIO_PRIORITY)
#error "invalid CH5_IRQ_GPIO_PRIORITY"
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

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if (HAL_USE_PAL && (PAL_USE_WAIT || PAL_USE_CALLBACKS)) ||                \
    defined(__DOXYGEN__)
/**
 * @brief   GPIOA interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH5_GPIOA_HANDLER) {

  CH_IRQ_PROLOGUE();
  _pal_lld_serve_interrupt(GPIOA);
  CH_IRQ_EPILOGUE();
}

/**
 * @brief   GPIOB interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH5_GPIOB_HANDLER) {

  CH_IRQ_PROLOGUE();
  _pal_lld_serve_interrupt(GPIOB);
  CH_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Enables IRQ sources.
 * @note    The UART and radio vectors are enabled by their drivers on start.
 *
 * @notapi
 */
void irqInit(void) {

#if HAL_USE_PAL && (PAL_USE_WAIT || PAL_USE_CALLBACKS)
  pficEnableVector(CH5_GPIOA_NUMBER, CH5_IRQ_GPIO_PRIORITY);
  pficEnableVector(CH5_GPIOB_NUMBER, CH5_IRQ_GPIO_PRIORITY);
#endif
}

/**
 * @brief   Disables IRQ sources.
 *
 * @notapi
 */
void irqDeinit(void) {

#if HAL_USE_PAL && (PAL_USE_WAIT || PAL_USE_CALLBACKS)
  pficDisableVector(CH5_GPIOA_NUMBER);
  pficDisableVector(CH5_GPIOB_NUMBER);
#endif
}

/** @} */
