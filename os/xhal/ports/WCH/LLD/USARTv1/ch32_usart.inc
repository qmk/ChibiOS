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
 * @file    USARTv1/ch32_usart.inc
 * @brief   Shared USART handlers.
 *
 * @addtogroup CH32_USART_HANDLER
 * @{
 */

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if HAL_USE_SIO == TRUE
#if CH32_SIO_USE_USART1 == TRUE
#if !defined(CH32_IRQ_USART1_PRIORITY)
#error "CH32_IRQ_USART1_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USART1_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_USART1_PRIORITY"
#endif
#endif

#if CH32_SIO_USE_USART2 == TRUE
#if !defined(CH32_IRQ_USART2_PRIORITY)
#error "CH32_IRQ_USART2_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USART2_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_USART2_PRIORITY"
#endif
#endif

#if CH32_SIO_USE_USART3 == TRUE
#if !defined(CH32_IRQ_USART3_PRIORITY)
#error "CH32_IRQ_USART3_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USART3_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_USART3_PRIORITY"
#endif
#endif

#if CH32_SIO_USE_USART4 == TRUE
#if !defined(CH32_IRQ_USART4_PRIORITY)
#error "CH32_IRQ_USART4_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USART4_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_USART4_PRIORITY"
#endif
#endif

#if CH32_SIO_USE_USART5 == TRUE
#if !defined(CH32_IRQ_USART5_PRIORITY)
#error "CH32_IRQ_USART5_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USART5_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_USART5_PRIORITY"
#endif
#endif

#if CH32_SIO_USE_USART6 == TRUE
#if !defined(CH32_IRQ_USART6_PRIORITY)
#error "CH32_IRQ_USART6_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USART6_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_USART6_PRIORITY"
#endif
#endif

#if CH32_SIO_USE_USART7 == TRUE
#if !defined(CH32_IRQ_USART7_PRIORITY)
#error "CH32_IRQ_USART7_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USART7_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_USART7_PRIORITY"
#endif
#endif

#if CH32_SIO_USE_USART8 == TRUE
#if !defined(CH32_IRQ_USART8_PRIORITY)
#error "CH32_IRQ_USART8_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USART8_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_USART8_PRIORITY"
#endif
#endif

#if CH32_SIO_USE_USART9 == TRUE
#if !defined(CH32_IRQ_USART9_PRIORITY)
#error "CH32_IRQ_USART9_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USART9_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_USART9_PRIORITY"
#endif
#endif

#if CH32_SIO_USE_USART10 == TRUE
#if !defined(CH32_IRQ_USART10_PRIORITY)
#error "CH32_IRQ_USART10_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_USART10_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_USART10_PRIORITY"
#endif
#endif

#endif /* HAL_USE_SIO == TRUE */

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static inline void ch32_usart_irq_init(void) {

#if HAL_USE_SIO == TRUE
#if CH32_SIO_USE_USART1 == TRUE
  pficEnableVector(CH32_USART1_NUMBER, CH32_IRQ_USART1_PRIORITY);
#endif
#if CH32_SIO_USE_USART2 == TRUE
  pficEnableVector(CH32_USART2_NUMBER, CH32_IRQ_USART2_PRIORITY);
#endif
#if CH32_SIO_USE_USART3 == TRUE
  pficEnableVector(CH32_USART3_NUMBER, CH32_IRQ_USART3_PRIORITY);
#endif
#if CH32_SIO_USE_USART4 == TRUE
  pficEnableVector(CH32_USART4_NUMBER, CH32_IRQ_USART4_PRIORITY);
#endif
#if CH32_SIO_USE_USART5 == TRUE
  pficEnableVector(CH32_USART5_NUMBER, CH32_IRQ_USART5_PRIORITY);
#endif
#if CH32_SIO_USE_USART6 == TRUE
  pficEnableVector(CH32_USART6_NUMBER, CH32_IRQ_USART6_PRIORITY);
#endif
#if CH32_SIO_USE_USART7 == TRUE
  pficEnableVector(CH32_USART7_NUMBER, CH32_IRQ_USART7_PRIORITY);
#endif
#if CH32_SIO_USE_USART8 == TRUE
  pficEnableVector(CH32_USART8_NUMBER, CH32_IRQ_USART8_PRIORITY);
#endif
#if CH32_SIO_USE_USART9 == TRUE
  pficEnableVector(CH32_USART9_NUMBER, CH32_IRQ_USART9_PRIORITY);
#endif
#if CH32_SIO_USE_USART10 == TRUE
  pficEnableVector(CH32_USART10_NUMBER, CH32_IRQ_USART10_PRIORITY);
#endif
#endif
}

static inline void ch32_usart_irq_deinit(void) {

#if HAL_USE_SIO == TRUE
#if CH32_SIO_USE_USART1 == TRUE
  pficDisableVector(CH32_USART1_NUMBER);
#endif
#if CH32_SIO_USE_USART2 == TRUE
  pficDisableVector(CH32_USART2_NUMBER);
#endif
#if CH32_SIO_USE_USART3 == TRUE
  pficDisableVector(CH32_USART3_NUMBER);
#endif
#if CH32_SIO_USE_USART4 == TRUE
  pficDisableVector(CH32_USART4_NUMBER);
#endif
#if CH32_SIO_USE_USART5 == TRUE
  pficDisableVector(CH32_USART5_NUMBER);
#endif
#if CH32_SIO_USE_USART6 == TRUE
  pficDisableVector(CH32_USART6_NUMBER);
#endif
#if CH32_SIO_USE_USART7 == TRUE
  pficDisableVector(CH32_USART7_NUMBER);
#endif
#if CH32_SIO_USE_USART8 == TRUE
  pficDisableVector(CH32_USART8_NUMBER);
#endif
#if CH32_SIO_USE_USART9 == TRUE
  pficDisableVector(CH32_USART9_NUMBER);
#endif
#if CH32_SIO_USE_USART10 == TRUE
  pficDisableVector(CH32_USART10_NUMBER);
#endif
#endif
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if HAL_USE_SIO == TRUE
#if (CH32_SIO_USE_USART1 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USART1 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USART1_HANDLER) {

  CH_IRQ_PROLOGUE();

  sio_lld_serve_interrupt(&SIOD1);

  CH_IRQ_EPILOGUE();
}
#endif

#if (CH32_SIO_USE_USART2 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USART2 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USART2_HANDLER) {

  CH_IRQ_PROLOGUE();

  sio_lld_serve_interrupt(&SIOD2);

  CH_IRQ_EPILOGUE();
}
#endif

#if (CH32_SIO_USE_USART3 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USART3 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USART3_HANDLER) {

  CH_IRQ_PROLOGUE();

  sio_lld_serve_interrupt(&SIOD3);

  CH_IRQ_EPILOGUE();
}
#endif

#if (CH32_SIO_USE_USART4 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USART4 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USART4_HANDLER) {

  CH_IRQ_PROLOGUE();

  sio_lld_serve_interrupt(&SIOD4);

  CH_IRQ_EPILOGUE();
}
#endif

#if (CH32_SIO_USE_USART5 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USART5 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USART5_HANDLER) {

  CH_IRQ_PROLOGUE();

  sio_lld_serve_interrupt(&SIOD5);

  CH_IRQ_EPILOGUE();
}
#endif

#if (CH32_SIO_USE_USART6 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USART6 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USART6_HANDLER) {

  CH_IRQ_PROLOGUE();

  sio_lld_serve_interrupt(&SIOD6);

  CH_IRQ_EPILOGUE();
}
#endif

#if (CH32_SIO_USE_USART7 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USART7 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USART7_HANDLER) {

  CH_IRQ_PROLOGUE();

  sio_lld_serve_interrupt(&SIOD7);

  CH_IRQ_EPILOGUE();
}
#endif

#if (CH32_SIO_USE_USART8 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USART8 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USART8_HANDLER) {

  CH_IRQ_PROLOGUE();

  sio_lld_serve_interrupt(&SIOD8);

  CH_IRQ_EPILOGUE();
}
#endif

#if (CH32_SIO_USE_USART9 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USART9 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USART9_HANDLER) {

  CH_IRQ_PROLOGUE();

  sio_lld_serve_interrupt(&SIOD9);

  CH_IRQ_EPILOGUE();
}
#endif

#if (CH32_SIO_USE_USART10 == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   USART10 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_USART10_HANDLER) {

  CH_IRQ_PROLOGUE();

  sio_lld_serve_interrupt(&SIOD10);

  CH_IRQ_EPILOGUE();
}
#endif

#endif /* HAL_USE_SIO == TRUE */

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/** @} */
