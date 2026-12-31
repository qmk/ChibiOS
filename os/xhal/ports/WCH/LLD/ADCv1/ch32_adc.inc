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
 * @file    ADCv1/ch32_adc.inc
 * @brief   Shared ADC handlers.
 *
 * @addtogroup CH32_ADC_HANDLER
 * @{
 */

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if HAL_USE_ADC
#if defined(CH32_ADC1_2_HANDLER)
#if !defined(CH32_IRQ_ADC1_2_PRIORITY)
#error "CH32_IRQ_ADC1_2_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_ADC1_2_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_ADC1_2_PRIORITY"
#endif
#else
#if !defined(CH32_IRQ_ADC1_PRIORITY)
#error "CH32_IRQ_ADC1_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_ADC1_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_ADC1_PRIORITY"
#endif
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

static inline void ch32_adc_irq_init(void) {

#if HAL_USE_ADC
#if defined(CH32_ADC1_2_HANDLER)
  pficEnableVector(CH32_ADC1_2_NUMBER, CH32_IRQ_ADC1_2_PRIORITY);
#else
  pficEnableVector(CH32_ADC1_NUMBER, CH32_IRQ_ADC1_PRIORITY);
#endif
#endif
}

static inline void ch32_adc_irq_deinit(void) {

#if HAL_USE_ADC
#if defined(CH32_ADC1_2_HANDLER)
  pficDisableVector(CH32_ADC1_2_NUMBER);
#else
  pficDisableVector(CH32_ADC1_NUMBER);
#endif
#endif
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if (HAL_USE_ADC && defined(CH32_ADC1_2_HANDLER)) || defined(__DOXYGEN__)
/**
 * @brief   ADC1 and ADC2 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_ADC1_2_HANDLER) {

  CH_IRQ_PROLOGUE();

#if CH32_ADC_USE_ADC1
  adc_lld_serve_interrupt(&ADCD1);
#endif
#if CH32_ADC_USE_ADC2
  adc_lld_serve_interrupt(&ADCD2);
#endif

  CH_IRQ_EPILOGUE();
}
#endif

#if (HAL_USE_ADC && !defined(CH32_ADC1_2_HANDLER)) || defined(__DOXYGEN__)
/**
 * @brief   ADC1 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_ADC1_HANDLER) {

  CH_IRQ_PROLOGUE();

  adc_lld_serve_interrupt(&ADCD1);

  CH_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/** @} */
