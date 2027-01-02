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
 * @file    RTCv1/ch32_rtc.inc
 * @brief   Shared RTC handlers.
 *
 * @addtogroup CH32_RTC_HANDLER
 * @{
 */

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if HAL_USE_RTC
#if !defined(CH32_IRQ_RTC_PRIORITY)
#error "CH32_IRQ_RTC_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_RTC_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_RTC_PRIORITY"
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

static inline void ch32_rtc_irq_init(void) {

#if HAL_USE_RTC
  pficEnableVector(CH32_RTC_NUMBER, CH32_IRQ_RTC_PRIORITY);
#endif
}

static inline void ch32_rtc_irq_deinit(void) {

#if HAL_USE_RTC
  pficDisableVector(CH32_RTC_NUMBER);
#endif
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if HAL_USE_RTC || defined(__DOXYGEN__)
/**
 * @brief   RTC interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_RTC_HANDLER) {

  CH_IRQ_PROLOGUE();

  rtc_lld_serve_interrupt(&RTCD1);

  CH_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/** @} */
