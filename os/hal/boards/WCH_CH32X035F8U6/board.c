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
 * @note    The output latch is written first: it also selects the direction
 *          of the pull resistors.
 */
static void gpio_init(GPIO_TypeDef *gpiop, uint32_t cfglr, uint32_t cfghr,
                      uint32_t cfgxr, uint32_t outdr) {

  gpiop->OUTDR = outdr;
  gpiop->CFGLR = cfglr;
#if HAL_USE_PAL
  /* Seed the PAL copy in .noinit before C startup clears BSS. On
     revision 0, later updates to pads 8-15 use this copy for the pads
     they must preserve.*/
  _pal_lld_writecfghr(gpiop, cfghr);
#else
  gpiop->CFGHR = cfghr;
#endif
  gpiop->CFGXR = cfgxr;
}

static void ch32_gpio_init(void) {

  /* Enabling GPIO-related clocks.*/
  rccEnableGPIO(true);

  /* Remapping of the alternate functions, before the pads are set.*/
  AFIO->PCFR1 = VAL_AFIO_PCFR1;

  /* Initializing all the defined GPIO ports.*/
  gpio_init(GPIOA, VAL_GPIOA_CFGLR, VAL_GPIOA_CFGHR, VAL_GPIOA_CFGXR,
            VAL_GPIOA_OUTDR);
  gpio_init(GPIOB, VAL_GPIOB_CFGLR, VAL_GPIOB_CFGHR, VAL_GPIOB_CFGXR,
            VAL_GPIOB_OUTDR);
  gpio_init(GPIOC, VAL_GPIOC_CFGLR, VAL_GPIOC_CFGHR, VAL_GPIOC_CFGXR,
            VAL_GPIOC_OUTDR);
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
