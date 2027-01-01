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
 * I2C units.
 */
#define CH32_I2C1_EVENT_HANDLER             Vector78
#define CH32_I2C1_EVENT_NUMBER              30U
#define CH32_I2C1_ERROR_HANDLER             Vector7C
#define CH32_I2C1_ERROR_NUMBER              31U

/*
 * TIM units.
 */
#define CH32_TIM1_BRK_HANDLER               Vector88
#define CH32_TIM1_BRK_NUMBER                34U
#define CH32_TIM1_UP_HANDLER                Vector8C
#define CH32_TIM1_UP_NUMBER                 35U
#define CH32_TIM1_TRGCO_HANDLER             Vector90
#define CH32_TIM1_TRGCO_NUMBER              36U
#define CH32_TIM1_CC_HANDLER                Vector94
#define CH32_TIM1_CC_NUMBER                 37U
#define CH32_TIM2_UP_HANDLER                Vector98
#define CH32_TIM2_UP_NUMBER                 38U
#define CH32_TIM2_CC_HANDLER                VectorCC
#define CH32_TIM2_CC_NUMBER                 51U
#define CH32_TIM2_TRGCO_HANDLER             VectorD0
#define CH32_TIM2_TRGCO_NUMBER              52U
#define CH32_TIM2_BRK_HANDLER               VectorD4
#define CH32_TIM2_BRK_NUMBER                53U
#define CH32_TIM3_HANDLER                   VectorD8
#define CH32_TIM3_NUMBER                    54U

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
