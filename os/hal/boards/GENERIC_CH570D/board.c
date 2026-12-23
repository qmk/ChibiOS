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
 * @file    GENERIC_CH570D/board.c
 * @brief   Generic CH570D board initialization.
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Late initialization code.
 * @details The system clock is switched to the configured frequency.
 * @note    Clock switching runs from RAM after the startup copy and
 *          fence.i.
 */
void __late_init(void) {

  ch5_clock_init();
}

/**
 * @brief   Board-specific initialization code.
 * @details Keeps the power-on USB and debug pin functions and sets up the
 *          default UART1 mapping. PA2 must have its digital input enabled.
 */
void boardInit(void) {

  /* Route UART to PA2/PA3 and preserve debug on PA0/PA1. Set the TX
     latch to idle before enabling its output driver.*/
  CH5_PIN_ALTERNATE_H &= ~CH5_PIN_UART1;
  CH5_PIN_ALTERNATE &= ~(1U << 2);
  GPIOA->DIR &= ~(1U << 2);
  GPIOA->PU |= 1U << 2;
  GPIOA->SET = 1U << 3;
  GPIOA->DIR |= 1U << 3;
}
