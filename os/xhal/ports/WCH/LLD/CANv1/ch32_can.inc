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
 * @file    CANv1/ch32_can.inc
 * @brief   Shared CAN handlers.
 *
 * @addtogroup CH32_CAN_HANDLER
 * @{
 */

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if HAL_USE_CAN && CH32_CAN_USE_CAN1
#if !defined(CH32_IRQ_CAN1_PRIORITY)
#error "CH32_IRQ_CAN1_PRIORITY not defined in xmcuconf.h"
#endif
#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH32_IRQ_CAN1_PRIORITY)
#error "Invalid IRQ priority assigned to CH32_IRQ_CAN1_PRIORITY"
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

static inline void ch32_can_irq_init(void) {

#if HAL_USE_CAN && CH32_CAN_USE_CAN1
  pficEnableVector(CH32_CAN1_TX_NUMBER, CH32_IRQ_CAN1_PRIORITY);
  pficEnableVector(CH32_CAN1_RX0_NUMBER, CH32_IRQ_CAN1_PRIORITY);
  pficEnableVector(CH32_CAN1_RX1_NUMBER, CH32_IRQ_CAN1_PRIORITY);
  pficEnableVector(CH32_CAN1_SCE_NUMBER, CH32_IRQ_CAN1_PRIORITY);
#endif
}

static inline void ch32_can_irq_deinit(void) {

#if HAL_USE_CAN && CH32_CAN_USE_CAN1
  pficDisableVector(CH32_CAN1_TX_NUMBER);
  pficDisableVector(CH32_CAN1_RX0_NUMBER);
  pficDisableVector(CH32_CAN1_RX1_NUMBER);
  pficDisableVector(CH32_CAN1_SCE_NUMBER);
#endif
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if HAL_USE_CAN && CH32_CAN_USE_CAN1 || defined(__DOXYGEN__)
/**
 * @brief   CAN1 transmission interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_CAN1_TX_HANDLER) {

  CH_IRQ_PROLOGUE();

  can_lld_serve_tx_interrupt(&CAND1);

  CH_IRQ_EPILOGUE();
}
#endif

#if HAL_USE_CAN && CH32_CAN_USE_CAN1 || defined(__DOXYGEN__)
/**
 * @brief   CAN1 receive FIFO 0 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_CAN1_RX0_HANDLER) {

  CH_IRQ_PROLOGUE();

  can_lld_serve_rx0_interrupt(&CAND1);

  CH_IRQ_EPILOGUE();
}
#endif

#if HAL_USE_CAN && CH32_CAN_USE_CAN1 || defined(__DOXYGEN__)
/**
 * @brief   CAN1 receive FIFO 1 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_CAN1_RX1_HANDLER) {

  CH_IRQ_PROLOGUE();

  can_lld_serve_rx1_interrupt(&CAND1);

  CH_IRQ_EPILOGUE();
}
#endif

#if HAL_USE_CAN && CH32_CAN_USE_CAN1 || defined(__DOXYGEN__)
/**
 * @brief   CAN1 status change and error interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_CAN1_SCE_HANDLER) {

  CH_IRQ_PROLOGUE();

  can_lld_serve_sce_interrupt(&CAND1);

  CH_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/** @} */
