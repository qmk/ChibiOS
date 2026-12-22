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

/* Address of an alternate functions register. The AFIO block has a pair of
   them per port, the pairs are eight bytes apart.*/
#define AFIO_AFR(offset, portidx)                                           \
  ((volatile uint32_t *)((uintptr_t)AFIO + (offset) + ((portidx) * 8U)))

/**
 * @brief   Initial setup of one GPIO port.
 * @details Write the latch first because it also selects the direction
 *          of the pull resistors. Select the AFIO route for each pad
 *          before CFGLR and CFGHR let the peripheral drive the pin.
 */
static void gpio_init(GPIO_TypeDef *gpiop, unsigned portidx,
                      uint32_t cfglr, uint32_t cfghr, uint32_t outdr,
                      uint32_t aflr, uint32_t afhr) {

  gpiop->OUTDR = outdr;
  *AFIO_AFR(offsetof(AFIO_TypeDef, GPIO_AFLR0), portidx) = aflr;
  *AFIO_AFR(offsetof(AFIO_TypeDef, GPIO_AFHR0), portidx) = afhr;
  gpiop->CFGLR = cfglr;
  gpiop->CFGHR = cfghr;
}

static void ch32_gpio_init(void) {

  /* Enabling GPIO-related clocks.*/
  rccEnableGPIO(true);

  /* Initializing all the defined GPIO ports.*/
  gpio_init(GPIOA, 0U, VAL_GPIOA_CFGLR, VAL_GPIOA_CFGHR, VAL_GPIOA_OUTDR,
            VAL_GPIOA_AFLR, VAL_GPIOA_AFHR);
  gpio_init(GPIOB, 1U, VAL_GPIOB_CFGLR, VAL_GPIOB_CFGHR, VAL_GPIOB_OUTDR,
            VAL_GPIOB_AFLR, VAL_GPIOB_AFHR);
  gpio_init(GPIOC, 2U, VAL_GPIOC_CFGLR, VAL_GPIOC_CFGHR, VAL_GPIOC_OUTDR,
            VAL_GPIOC_AFLR, VAL_GPIOC_AFHR);
  gpio_init(GPIOD, 3U, VAL_GPIOD_CFGLR, VAL_GPIOD_CFGHR, VAL_GPIOD_OUTDR,
            VAL_GPIOD_AFLR, VAL_GPIOD_AFHR);
  gpio_init(GPIOE, 4U, VAL_GPIOE_CFGLR, VAL_GPIOE_CFGHR, VAL_GPIOE_OUTDR,
            VAL_GPIOE_AFLR, VAL_GPIOE_AFHR);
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
