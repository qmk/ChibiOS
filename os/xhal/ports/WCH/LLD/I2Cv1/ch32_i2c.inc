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
 * @file    I2Cv1/ch32_i2c.inc
 * @brief   Shared I2C handlers.
 *
 * @addtogroup CH32_I2C_HANDLER
 * @{
 */

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if HAL_USE_I2C && CH32_I2C_USE_I2C1
#if !defined(CH32_IRQ_I2C1_PRIORITY)
#error "CH32_IRQ_I2C1_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_I2C1_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_I2C1_PRIORITY"
#endif
#endif

#if HAL_USE_I2C && CH32_I2C_USE_I2C2
#if !defined(CH32_IRQ_I2C2_PRIORITY)
#error "CH32_IRQ_I2C2_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_I2C2_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_I2C2_PRIORITY"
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

static inline void ch32_i2c_irq_init(void) {

#if HAL_USE_I2C && CH32_I2C_USE_I2C1
  pficEnableVector(CH32_I2C1_EVENT_NUMBER, CH32_IRQ_I2C1_PRIORITY);
  pficEnableVector(CH32_I2C1_ERROR_NUMBER, CH32_IRQ_I2C1_PRIORITY);
#endif
#if HAL_USE_I2C && CH32_I2C_USE_I2C2
  pficEnableVector(CH32_I2C2_EVENT_NUMBER, CH32_IRQ_I2C2_PRIORITY);
  pficEnableVector(CH32_I2C2_ERROR_NUMBER, CH32_IRQ_I2C2_PRIORITY);
#endif
}

static inline void ch32_i2c_irq_deinit(void) {

#if HAL_USE_I2C && CH32_I2C_USE_I2C1
  pficDisableVector(CH32_I2C1_EVENT_NUMBER);
  pficDisableVector(CH32_I2C1_ERROR_NUMBER);
#endif
#if HAL_USE_I2C && CH32_I2C_USE_I2C2
  pficDisableVector(CH32_I2C2_EVENT_NUMBER);
  pficDisableVector(CH32_I2C2_ERROR_NUMBER);
#endif
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if (HAL_USE_I2C && CH32_I2C_USE_I2C1) || defined(__DOXYGEN__)
/**
 * @brief   I2C1 event interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_I2C1_EVENT_HANDLER) {

  CH_IRQ_PROLOGUE();

  i2c_lld_serve_event_interrupt(&I2CD1);

  CH_IRQ_EPILOGUE();
}
#endif

#if (HAL_USE_I2C && CH32_I2C_USE_I2C1) || defined(__DOXYGEN__)
/**
 * @brief   I2C1 error interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_I2C1_ERROR_HANDLER) {

  CH_IRQ_PROLOGUE();

  i2c_lld_serve_error_interrupt(&I2CD1);

  CH_IRQ_EPILOGUE();
}
#endif

#if (HAL_USE_I2C && CH32_I2C_USE_I2C2) || defined(__DOXYGEN__)
/**
 * @brief   I2C2 event interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_I2C2_EVENT_HANDLER) {

  CH_IRQ_PROLOGUE();

  i2c_lld_serve_event_interrupt(&I2CD2);

  CH_IRQ_EPILOGUE();
}
#endif

#if (HAL_USE_I2C && CH32_I2C_USE_I2C2) || defined(__DOXYGEN__)
/**
 * @brief   I2C2 error interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_I2C2_ERROR_HANDLER) {

  CH_IRQ_PROLOGUE();

  i2c_lld_serve_error_interrupt(&I2CD2);

  CH_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/** @} */
