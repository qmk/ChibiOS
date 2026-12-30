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

/**
 * @brief   Initial setup of one GPIO port.
 * @details Write the latch first because it also selects the direction
 *          of the pull resistors.
 */
static void gpio_init(GPIO_TypeDef *gpiop, uint32_t cfglr, uint32_t cfghr,
                      uint32_t outdr) {

  gpiop->OUTDR = outdr;
  gpiop->CFGLR = cfglr;
  gpiop->CFGHR = cfghr;
}

static void ch32_gpio_init(void) {

  /* Enabling GPIO-related clocks.*/
  rccEnableGPIO(true);

  /* Routing of the peripherals, before the pads are driven by them.*/
  AFIO->PCFR1 = VAL_AFIO_PCFR1;
  AFIO->PCFR2 = VAL_AFIO_PCFR2;

  /* Initializing all the defined GPIO ports.*/
  gpio_init(GPIOA, VAL_GPIOA_CFGLR, VAL_GPIOA_CFGHR, VAL_GPIOA_OUTDR);
  gpio_init(GPIOB, VAL_GPIOB_CFGLR, VAL_GPIOB_CFGHR, VAL_GPIOB_OUTDR);
  gpio_init(GPIOC, VAL_GPIOC_CFGLR, VAL_GPIOC_CFGHR, VAL_GPIOC_OUTDR);
  gpio_init(GPIOD, VAL_GPIOD_CFGLR, VAL_GPIOD_CFGHR, VAL_GPIOD_OUTDR);
  gpio_init(GPIOE, VAL_GPIOE_CFGLR, VAL_GPIOE_CFGHR, VAL_GPIOE_OUTDR);
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Early initialization code.
 * @details GPIO ports and system clocks are initialized before everything
 *          else.
 * @note    Called before the DATA and BSS segments are initialized.
 */
void __early_init(void) {

  ch32_gpio_init();
  ch32_clock_init();
}

/**
 * @brief   Board-specific initialization code.
 * @note    You can add your board-specific code here.
 */
void boardInit(void) {

}
