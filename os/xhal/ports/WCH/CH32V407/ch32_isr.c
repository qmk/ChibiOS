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
 * @file    CH32V407/ch32_isr.c
 * @brief   CH32V407 ISR handler code.
 *
 * @addtogroup CH32V407_ISR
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

#include "ch32_adc.inc"
#include "ch32_can.inc"
#include "ch32_eth.inc"
#include "ch32_exti.inc"
#include "ch32_i2c.inc"
#include "ch32_rtc.inc"
#include "ch32_tim.inc"
#include "ch32_usart.inc"

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Enables IRQ sources.
 *
 * @notapi
 */
void irqInit(void) {

  ch32_adc_irq_init();
  ch32_can_irq_init();
  ch32_eth_irq_init();
  ch32_exti_irq_init();
  ch32_i2c_irq_init();
  ch32_rtc_irq_init();
  ch32_tim_irq_init();
  ch32_usart_irq_init();
}

/**
 * @brief   Disables IRQ sources.
 *
 * @notapi
 */
void irqDeinit(void) {

  ch32_adc_irq_deinit();
  ch32_can_irq_deinit();
  ch32_eth_irq_deinit();
  ch32_exti_irq_deinit();
  ch32_i2c_irq_deinit();
  ch32_rtc_irq_deinit();
  ch32_tim_irq_deinit();
  ch32_usart_irq_deinit();
}

/** @} */
