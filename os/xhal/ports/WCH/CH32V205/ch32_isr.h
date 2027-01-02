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
 * DMA streams.
 */
#define CH32_DMA1_CH1_HANDLER               Vector6C
#define CH32_DMA1_CH1_NUMBER                27U
#define CH32_DMA1_CH2_HANDLER               Vector70
#define CH32_DMA1_CH2_NUMBER                28U
#define CH32_DMA1_CH3_HANDLER               Vector74
#define CH32_DMA1_CH3_NUMBER                29U
#define CH32_DMA1_CH4_HANDLER               Vector78
#define CH32_DMA1_CH4_NUMBER                30U
#define CH32_DMA1_CH5_HANDLER               Vector7C
#define CH32_DMA1_CH5_NUMBER                31U
#define CH32_DMA1_CH6_HANDLER               Vector80
#define CH32_DMA1_CH6_NUMBER                32U
#define CH32_DMA1_CH7_HANDLER               Vector84
#define CH32_DMA1_CH7_NUMBER                33U
#define CH32_DMA1_CH8_HANDLER               VectorF8
#define CH32_DMA1_CH8_NUMBER                62U
#define CH32_DMA2_CH1_HANDLER               Vector134
#define CH32_DMA2_CH1_NUMBER                77U
#define CH32_DMA2_CH2_HANDLER               Vector138
#define CH32_DMA2_CH2_NUMBER                78U
#define CH32_DMA2_CH3_HANDLER               Vector13C
#define CH32_DMA2_CH3_NUMBER                79U
#define CH32_DMA2_CH4_HANDLER               Vector140
#define CH32_DMA2_CH4_NUMBER                80U
#define CH32_DMA2_CH5_HANDLER               Vector144
#define CH32_DMA2_CH5_NUMBER                81U
#define CH32_DMA2_CH6_HANDLER               Vector148
#define CH32_DMA2_CH6_NUMBER                82U
#define CH32_DMA2_CH7_HANDLER               Vector14C
#define CH32_DMA2_CH7_NUMBER                83U
#define CH32_DMA2_CH8_HANDLER               Vector150
#define CH32_DMA2_CH8_NUMBER                84U

/*
 * ADC units.
 */
#define CH32_ADC1_HANDLER                   Vector88
#define CH32_ADC1_NUMBER                    34U

/*
 * CAN units.
 */
#define CH32_CAN1_TX_HANDLER                Vector8C
#define CH32_CAN1_TX_NUMBER                 35U
#define CH32_CAN1_RX0_HANDLER               Vector90
#define CH32_CAN1_RX0_NUMBER                36U
#define CH32_CAN1_RX1_HANDLER               Vector94
#define CH32_CAN1_RX1_NUMBER                37U
#define CH32_CAN1_SCE_HANDLER               Vector98
#define CH32_CAN1_SCE_NUMBER                38U

/*
 * I2C units.
 */
#define CH32_I2C1_EVENT_HANDLER             VectorBC
#define CH32_I2C1_EVENT_NUMBER              47U
#define CH32_I2C1_ERROR_HANDLER             VectorC0
#define CH32_I2C1_ERROR_NUMBER              48U
#define CH32_I2C2_EVENT_HANDLER             VectorC4
#define CH32_I2C2_EVENT_NUMBER              49U
#define CH32_I2C2_ERROR_HANDLER             VectorC8
#define CH32_I2C2_ERROR_NUMBER              50U

/*
 * RTC unit.
 */
#define CH32_RTC_HANDLER                    Vector4C
#define CH32_RTC_NUMBER                     19U

/*
 * TIM units.
 */
#define CH32_TIM1_BRK_HANDLER               VectorA0
#define CH32_TIM1_BRK_NUMBER                40U
#define CH32_TIM1_UP_HANDLER                VectorA4
#define CH32_TIM1_UP_NUMBER                 41U
#define CH32_TIM1_TRGCO_HANDLER             VectorA8
#define CH32_TIM1_TRGCO_NUMBER              42U
#define CH32_TIM1_CC_HANDLER                VectorAC
#define CH32_TIM1_CC_NUMBER                 43U
#define CH32_TIM2_HANDLER                   VectorB0
#define CH32_TIM2_NUMBER                    44U
#define CH32_TIM3_HANDLER                   VectorB4
#define CH32_TIM3_NUMBER                    45U
#define CH32_TIM4_HANDLER                   VectorB8
#define CH32_TIM4_NUMBER                    46U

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
