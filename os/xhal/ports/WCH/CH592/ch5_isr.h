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
 * @file    CH592/ch5_isr.h
 * @brief   CH592 interrupt assignments.
 *
 * @addtogroup CH592_ISR
 * @{
 */

#ifndef CH5_ISR_H
#define CH5_ISR_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    ISR names and numbers
 * @note    The vector names are those of the kernel port, the number in the
 *          name is the offset of the slot in the vector table.
 * @{
 */
/*
 * GPIO units.
 */
#define CH5_GPIOA_HANDLER           Vector44
#define CH5_GPIOA_NUMBER            17U
#define CH5_GPIOB_HANDLER           Vector48
#define CH5_GPIOB_NUMBER            18U

/*
 * Radio link engine.
 */
#define CH5_LLE_HANDLER             Vector54
#define CH5_LLE_NUMBER              21U

/*
 * USB full-speed device.
 */
#define CH5_USBFS_HANDLER           Vector58
#define CH5_USBFS_NUMBER            22U

/*
 * UART units.
 */
#define CH5_UART0_HANDLER           Vector68
#define CH5_UART0_NUMBER            26U
#define CH5_UART1_HANDLER           Vector6C
#define CH5_UART1_NUMBER            27U
#define CH5_UART2_HANDLER           Vector84
#define CH5_UART2_NUMBER            33U
#define CH5_UART3_HANDLER           Vector88
#define CH5_UART3_NUMBER            34U
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   GPIO interrupt priority level setting.
 * @details The priority is shared by the GPIOA and GPIOB vectors, used
 *          when PAL events are enabled.
 * @note    The default is 6.
 */
#if !defined(CH5_IRQ_GPIO_PRIORITY) || defined(__DOXYGEN__)
#define CH5_IRQ_GPIO_PRIORITY               6
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  void irqInit(void);
  void irqDeinit(void);
#ifdef __cplusplus
}
#endif

#endif /* CH5_ISR_H */

/** @} */
