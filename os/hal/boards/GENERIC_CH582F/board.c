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
 * @file    GENERIC_CH582F/board.c
 * @brief   Generic CH582F board initialization.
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
 *          default UART0 mapping.
 */
void boardInit(void) {

  /* Keep the power-on USB and debug pin functions. Select the default
     UART0 mapping, RX on PB4 and TX idle high on PB7. Route port B
     interrupts 8 and 9 to the bonded pins PB22 and PB23.*/
  CH5_PIN_ALTERNATE = (CH5_PIN_ALTERNATE & ~CH5_PIN_UART0) | CH5_PIN_INTX;
  GPIOB->PU |= 1U << 4;
  GPIOB->OUT |= 1U << 7;
  GPIOB->DIR |= 1U << 7;
}
