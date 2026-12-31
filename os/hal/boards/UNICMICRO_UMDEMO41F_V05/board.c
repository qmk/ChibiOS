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
 * @file    UNICMICRO_UMDEMO41F_V05/board.c
 * @brief   Unicmicro UMDEMO41F_V05 (UM3241F) board initialization.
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
 * @brief   Early initialization code.
 * @details System clocks and GPIO port clocks are enabled before C runtime
 *          data initialization.
 */
void __early_init(void) {

  um32_clock_init();
  RCM->AHB1CKENR |= UM32_GPIO_EN_MASK;
  RCM->AHB1RSTR  &= ~UM32_GPIO_EN_MASK;
}

/**
 * @brief   Board-specific initialization code.
 * @details Preserves SWD debug pins on PA13/PA14, initializes active-high
 *          status LEDs on PC5/PC4 and routes UART1 to PB6 (TX) / PA10 (RX).
 */
void boardInit(void) {

  /* Status LEDs on UMDEMO41F_V05 are active-high; start switched off.*/
  palClearLine(LINE_LED0);
  palClearLine(LINE_LED1);
  palSetLineMode(LINE_LED0, PAL_MODE_OUTPUT_PUSHPULL);
  palSetLineMode(LINE_LED1, PAL_MODE_OUTPUT_PUSHPULL);

  /* Default console/test serial port: UART1 on PB6 (TX) and PA10 (RX).*/
  palSetLine(LINE_UART1_TX);
  palSetLineMode(LINE_UART1_TX, PAL_MODE_ALTERNATE(7U));
  palSetLineMode(LINE_UART1_RX,
                 PAL_MODE_ALTERNATE(7U) | PAL_UM32_PUPDR_PULLUP);
}
