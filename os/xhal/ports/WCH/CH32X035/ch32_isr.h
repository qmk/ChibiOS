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
 * @file    CH32X035/ch32_isr.h
 * @brief   CH32X035 ISR handler header.
 *
 * @addtogroup CH32X035_ISR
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
 * DMA streams.
 */
#define CH32_DMA1_CH1_HANDLER               Vector58
#define CH32_DMA1_CH1_NUMBER                22U
#define CH32_DMA1_CH2_HANDLER               Vector5C
#define CH32_DMA1_CH2_NUMBER                23U
#define CH32_DMA1_CH3_HANDLER               Vector60
#define CH32_DMA1_CH3_NUMBER                24U
#define CH32_DMA1_CH4_HANDLER               Vector64
#define CH32_DMA1_CH4_NUMBER                25U
#define CH32_DMA1_CH5_HANDLER               Vector68
#define CH32_DMA1_CH5_NUMBER                26U
#define CH32_DMA1_CH6_HANDLER               Vector6C
#define CH32_DMA1_CH6_NUMBER                27U
#define CH32_DMA1_CH7_HANDLER               Vector70
#define CH32_DMA1_CH7_NUMBER                28U
#define CH32_DMA1_CH8_HANDLER               VectorB0
#define CH32_DMA1_CH8_NUMBER                44U

/*
 * USART units.
 */
#define CH32_USART1_HANDLER                 Vector80
#define CH32_USART1_NUMBER                  32U
#define CH32_USART2_HANDLER                 Vector9C
#define CH32_USART2_NUMBER                  39U
#define CH32_USART3_HANDLER                 VectorA8
#define CH32_USART3_NUMBER                  42U
#define CH32_USART4_HANDLER                 VectorAC
#define CH32_USART4_NUMBER                  43U

/*
 * USB units.
 */
#define CH32_USBFS_HANDLER                  VectorB4
#define CH32_USBFS_NUMBER                   45U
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
