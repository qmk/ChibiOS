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
 * @file    GPIOv4/ch32_exti.inc
 * @brief   Shared EXTI handlers of the GPIO lines.
 *
 * @addtogroup CH32_EXTI_HANDLERS
 * @{
 */

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   The GPIO lines of the EXTI are in use.
 */
#if (HAL_USE_PAL == TRUE) || defined(__DOXYGEN__)
#define CH32_EXTI_GPIO_IRQ_USED                                             \
  ((PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE))
#else
#define CH32_EXTI_GPIO_IRQ_USED             FALSE
#endif

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if CH32_EXTI_GPIO_IRQ_USED
#if !defined(CH32_IRQ_EXTI0_PRIORITY)
#error "CH32_IRQ_EXTI0_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_EXTI0_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_EXTI0_PRIORITY"
#endif

#if !defined(CH32_IRQ_EXTI1_PRIORITY)
#error "CH32_IRQ_EXTI1_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_EXTI1_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_EXTI1_PRIORITY"
#endif

#if !defined(CH32_IRQ_EXTI2_PRIORITY)
#error "CH32_IRQ_EXTI2_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_EXTI2_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_EXTI2_PRIORITY"
#endif

#if !defined(CH32_IRQ_EXTI3_PRIORITY)
#error "CH32_IRQ_EXTI3_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_EXTI3_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_EXTI3_PRIORITY"
#endif

#if !defined(CH32_IRQ_EXTI4_PRIORITY)
#error "CH32_IRQ_EXTI4_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_EXTI4_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_EXTI4_PRIORITY"
#endif

#if !defined(CH32_IRQ_EXTI5_9_PRIORITY)
#error "CH32_IRQ_EXTI5_9_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_EXTI5_9_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_EXTI5_9_PRIORITY"
#endif

#if !defined(CH32_IRQ_EXTI10_15_PRIORITY)
#error "CH32_IRQ_EXTI10_15_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_EXTI10_15_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_EXTI10_15_PRIORITY"
#endif
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static inline void ch32_exti_irq_init(void) {

#if CH32_EXTI_GPIO_IRQ_USED
  pficEnableVector(CH32_EXTI0_NUMBER, CH32_IRQ_EXTI0_PRIORITY);
  pficEnableVector(CH32_EXTI1_NUMBER, CH32_IRQ_EXTI1_PRIORITY);
  pficEnableVector(CH32_EXTI2_NUMBER, CH32_IRQ_EXTI2_PRIORITY);
  pficEnableVector(CH32_EXTI3_NUMBER, CH32_IRQ_EXTI3_PRIORITY);
  pficEnableVector(CH32_EXTI4_NUMBER, CH32_IRQ_EXTI4_PRIORITY);
  pficEnableVector(CH32_EXTI5_9_NUMBER, CH32_IRQ_EXTI5_9_PRIORITY);
  pficEnableVector(CH32_EXTI10_15_NUMBER, CH32_IRQ_EXTI10_15_PRIORITY);
#endif
}

static inline void ch32_exti_irq_deinit(void) {

#if CH32_EXTI_GPIO_IRQ_USED
  pficDisableVector(CH32_EXTI0_NUMBER);
  pficDisableVector(CH32_EXTI1_NUMBER);
  pficDisableVector(CH32_EXTI2_NUMBER);
  pficDisableVector(CH32_EXTI3_NUMBER);
  pficDisableVector(CH32_EXTI4_NUMBER);
  pficDisableVector(CH32_EXTI5_9_NUMBER);
  pficDisableVector(CH32_EXTI10_15_NUMBER);
#endif
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if CH32_EXTI_GPIO_IRQ_USED || defined(__DOXYGEN__)
/**
 * @brief   EXTI line 0 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_EXTI0_HANDLER) {

  CH_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x0001U);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI line 1 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_EXTI1_HANDLER) {

  CH_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x0002U);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI line 2 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_EXTI2_HANDLER) {

  CH_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x0004U);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI line 3 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_EXTI3_HANDLER) {

  CH_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x0008U);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI line 4 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_EXTI4_HANDLER) {

  CH_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x0010U);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI lines 5 to 9 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_EXTI5_9_HANDLER) {

  CH_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0x03E0U);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   EXTI lines 10 to 15 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_EXTI10_15_HANDLER) {

  CH_IRQ_PROLOGUE();

  _pal_lld_serve_interrupt(0xFC00U);

  CH_IRQ_EPILOGUE();
}
#endif

/** @} */
