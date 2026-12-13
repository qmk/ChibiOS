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
 * @file    CH32V205/ch32_isr.h
 * @brief   CH32V205 ISR handler header.
 *
 * @addtogroup CH32V205_ISR
 * @{
 */

#ifndef CH32_ISR_H
#define CH32_ISR_H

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
 * USART units.
 */
#define CH32_USART1_HANDLER                 VectorD4
#define CH32_USART1_NUMBER                  53U
#define CH32_USART2_HANDLER                 VectorD8
#define CH32_USART2_NUMBER                  54U
#define CH32_USART3_HANDLER                 VectorDC
#define CH32_USART3_NUMBER                  55U
#define CH32_USART4_HANDLER                 VectorF4
#define CH32_USART4_NUMBER                  61U
#define CH32_USART5_HANDLER                 Vector124
#define CH32_USART5_NUMBER                  73U
#define CH32_USART6_HANDLER                 Vector128
#define CH32_USART6_NUMBER                  74U
#define CH32_USART7_HANDLER                 Vector12C
#define CH32_USART7_NUMBER                  75U
#define CH32_USART8_HANDLER                 Vector130
#define CH32_USART8_NUMBER                  76U

/*
 * USB units.
 */
#define CH32_USBHS_HANDLER                  Vector114
#define CH32_USBHS_NUMBER                   69U
#define CH32_USBHS_WKUP_HANDLER             Vector11C
#define CH32_USBHS_WKUP_NUMBER              71U
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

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

#endif /* CH32_ISR_H */

/** @} */
