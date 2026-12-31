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
 * @file    UM324xF/um32_isr.h
 * @brief   UM324xF ISR handler header.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef UM32_ISR_H
#define UM32_ISR_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    ISRs suppressed in standard drivers
 * @{
 */
#define UM32_TIM1_SUPPRESS_ISR
#define UM32_TIM2_SUPPRESS_ISR
#define UM32_TIM3_SUPPRESS_ISR
#define UM32_TIM4_SUPPRESS_ISR
#define UM32_TIM5_SUPPRESS_ISR
#define UM32_TIM6_SUPPRESS_ISR
#define UM32_TIM7_SUPPRESS_ISR
#define UM32_TIM8_SUPPRESS_ISR
#define UM32_TIM9_SUPPRESS_ISR
#define UM32_TIM10_SUPPRESS_ISR
#define UM32_TIM11_SUPPRESS_ISR
#define UM32_TIM12_SUPPRESS_ISR
#define UM32_TIM13_SUPPRESS_ISR
#define UM32_TIM14_SUPPRESS_ISR
/** @} */

/**
 * @name    ISR names and numbers
 * @{
 */
#define UM32_WWDT_HANDLER                   Vector40
#define UM32_LVD_HANDLER                    Vector44
#define UM32_RTC_TAMPER_HANDLER             Vector48
#define UM32_EFC_HANDLER                    Vector50
#define UM32_RCM_HANDLER                    Vector54
#define UM32_EXTI0_HANDLER                  Vector58
#define UM32_EXTI1_HANDLER                  Vector5C
#define UM32_EXTI2_HANDLER                  Vector60
#define UM32_EXTI3_HANDLER                  Vector64
#define UM32_EXTI4_HANDLER                  Vector68
#define UM32_DMA1_CH0_HANDLER               Vector6C
#define UM32_DMA1_CH1_HANDLER               Vector70
#define UM32_DMA1_CH2_HANDLER               Vector74
#define UM32_DMA1_CH3_HANDLER               Vector78
#define UM32_DMA1_CH4_HANDLER               Vector7C
#define UM32_DMA1_CH5_HANDLER               Vector80
#define UM32_DMA1_CH6_HANDLER               Vector84
#define UM32_DMA1_CH7_HANDLER               Vector88
#define UM32_ADC1_HANDLER                   Vector8C
#define UM32_ADC2_HANDLER                   Vector90
#define UM32_CAN1_HANDLER                   Vector94
#define UM32_CAN2_HANDLER                   Vector98
#define UM32_EXTI9_5_HANDLER                Vector9C
#define UM32_TIM1_BRK_TIM9_HANDLER          VectorA0
#define UM32_TIM1_UP_TIM10_HANDLER          VectorA4
#define UM32_TIM1_TRG_COM_TIM11_HANDLER     VectorA8
#define UM32_TIM1_CC_HANDLER                VectorAC
#define UM32_TIM2_HANDLER                   VectorB0
#define UM32_TIM3_HANDLER                   VectorB4
#define UM32_TIM4_HANDLER                   VectorB8
#define UM32_I2C1_HANDLER                   VectorBC
#define UM32_I2C2_HANDLER                   VectorC0
#define UM32_SPI1_HANDLER                   VectorCC
#define UM32_SPI2_HANDLER                   VectorD0
#define UM32_UART1_HANDLER                  VectorD4
#define UM32_UART2_HANDLER                  VectorD8
#define UM32_UART3_HANDLER                  VectorDC
#define UM32_EXTI15_10_HANDLER              VectorE0
#define UM32_RTC_ALARM_HANDLER              VectorE4
#define UM32_TIM8_BRK_TIM12_HANDLER         VectorEC
#define UM32_TIM8_UP_TIM13_HANDLER          VectorF0
#define UM32_TIM8_TRG_COM_TIM14_HANDLER     VectorF4
#define UM32_TIM8_CC_HANDLER                VectorF8
#define UM32_SDIO_HANDLER                   VectorFC
#define UM32_TIM5_HANDLER                   Vector108
#define UM32_SPI3_HANDLER                   Vector10C
#define UM32_UART4_HANDLER                  Vector110
#define UM32_UART5_HANDLER                  Vector114
#define UM32_TIM6_HANDLER                   Vector118
#define UM32_TIM7_HANDLER                   Vector11C
#define UM32_DMA2_CH0_HANDLER               Vector120
#define UM32_DMA2_CH1_HANDLER               Vector124
#define UM32_DMA2_CH2_HANDLER               Vector128
#define UM32_DMA2_CH3_HANDLER               Vector12C
#define UM32_DMA2_CH4_HANDLER               Vector130
#define UM32_EMAC_HANDLER                   Vector134
#define UM32_SPI4_HANDLER                   Vector138
#define UM32_TS_HANDLER                     Vector140
#define UM32_OPA1_HANDLER                   Vector144
#define UM32_OPA2_HANDLER                   Vector148
#define UM32_DAC_HANDLER                    Vector14C
#define UM32_DMA2_CH5_HANDLER               Vector150
#define UM32_DMA2_CH6_HANDLER               Vector154
#define UM32_DMA2_CH7_HANDLER               Vector158
#define UM32_UART6_HANDLER                  Vector15C
#define UM32_I2C3_HANDLER                   Vector160
#define UM32_USB_HANDLER                    Vector164
#define UM32_USART7_HANDLER                 Vector170
#define UM32_USART8_HANDLER                 Vector174
#define UM32_DCMI_HANDLER                   Vector178
#define UM32_AES_HANDLER                    Vector17C
#define UM32_SHA_HANDLER                    Vector180
#define UM32_FPU_HANDLER                    Vector184
#define UM32_ACMP1_HANDLER                  Vector188
#define UM32_ACMP2_HANDLER                  Vector18C
#define UM32_ACMP3_HANDLER                  Vector190
#define UM32_I2S1_HANDLER                   Vector194
#define UM32_I2S2_HANDLER                   Vector198
#define UM32_QSPI_HANDLER                   Vector1A8
#define UM32_IWDT_HANDLER                   Vector1B4
#define UM32_LPUART_HANDLER                 Vector1EC
#define UM32_LPTIM1_HANDLER                 Vector1F4
#define UM32_LPTIM2_HANDLER                 Vector1F8

#define UM32_WWDT_NUMBER                    0
#define UM32_LVD_NUMBER                     1
#define UM32_RTC_TAMPER_NUMBER              2
#define UM32_EFC_NUMBER                     4
#define UM32_RCM_NUMBER                     5
#define UM32_EXTI0_NUMBER                   6
#define UM32_EXTI1_NUMBER                   7
#define UM32_EXTI2_NUMBER                   8
#define UM32_EXTI3_NUMBER                   9
#define UM32_EXTI4_NUMBER                   10
#define UM32_DMA1_CH0_NUMBER                11
#define UM32_DMA1_CH1_NUMBER                12
#define UM32_DMA1_CH2_NUMBER                13
#define UM32_DMA1_CH3_NUMBER                14
#define UM32_DMA1_CH4_NUMBER                15
#define UM32_DMA1_CH5_NUMBER                16
#define UM32_DMA1_CH6_NUMBER                17
#define UM32_DMA1_CH7_NUMBER                18
#define UM32_ADC1_NUMBER                    19
#define UM32_ADC2_NUMBER                    20
#define UM32_CAN1_NUMBER                    21
#define UM32_CAN2_NUMBER                    22
#define UM32_EXTI9_5_NUMBER                 23
#define UM32_TIM1_BRK_TIM9_NUMBER           24
#define UM32_TIM1_UP_TIM10_NUMBER           25
#define UM32_TIM1_TRG_COM_TIM11_NUMBER      26
#define UM32_TIM1_CC_NUMBER                 27
#define UM32_TIM2_NUMBER                    28
#define UM32_TIM3_NUMBER                    29
#define UM32_TIM4_NUMBER                    30
#define UM32_I2C1_NUMBER                    31
#define UM32_I2C2_NUMBER                    32
#define UM32_SPI1_NUMBER                    35
#define UM32_SPI2_NUMBER                    36
#define UM32_UART1_NUMBER                   37
#define UM32_UART2_NUMBER                   38
#define UM32_UART3_NUMBER                   39
#define UM32_EXTI15_10_NUMBER               40
#define UM32_RTC_ALARM_NUMBER               41
#define UM32_TIM8_BRK_TIM12_NUMBER          43
#define UM32_TIM8_UP_TIM13_NUMBER           44
#define UM32_TIM8_TRG_COM_TIM14_NUMBER      45
#define UM32_TIM8_CC_NUMBER                 46
#define UM32_SDIO_NUMBER                    47
#define UM32_TIM5_NUMBER                    50
#define UM32_SPI3_NUMBER                    51
#define UM32_UART4_NUMBER                   52
#define UM32_UART5_NUMBER                   53
#define UM32_TIM6_NUMBER                    54
#define UM32_TIM7_NUMBER                    55
#define UM32_DMA2_CH0_NUMBER                56
#define UM32_DMA2_CH1_NUMBER                57
#define UM32_DMA2_CH2_NUMBER                58
#define UM32_DMA2_CH3_NUMBER                59
#define UM32_DMA2_CH4_NUMBER                60
#define UM32_EMAC_NUMBER                    61
#define UM32_SPI4_NUMBER                    62
#define UM32_TS_NUMBER                      64
#define UM32_OPA1_NUMBER                    65
#define UM32_OPA2_NUMBER                    66
#define UM32_DAC_NUMBER                     67
#define UM32_DMA2_CH5_NUMBER                68
#define UM32_DMA2_CH6_NUMBER                69
#define UM32_DMA2_CH7_NUMBER                70
#define UM32_UART6_NUMBER                   71
#define UM32_I2C3_NUMBER                    72
#define UM32_USB_NUMBER                     73
#define UM32_USART7_NUMBER                  76
#define UM32_USART8_NUMBER                  77
#define UM32_DCMI_NUMBER                    78
#define UM32_AES_NUMBER                     79
#define UM32_SHA_NUMBER                     80
#define UM32_FPU_NUMBER                     81
#define UM32_ACMP1_NUMBER                   82
#define UM32_ACMP2_NUMBER                   83
#define UM32_ACMP3_NUMBER                   84
#define UM32_I2S1_NUMBER                    85
#define UM32_I2S2_NUMBER                    86
#define UM32_QSPI_NUMBER                    90
#define UM32_IWDT_NUMBER                    93
#define UM32_LPUART_NUMBER                  107
#define UM32_LPTIM1_NUMBER                  109
#define UM32_LPTIM2_NUMBER                  110
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   EXTI0..EXTI4, EXTI9_5 and EXTI15_10 interrupt priority level.
 */
#if !defined(UM32_IRQ_EXTI_PRIORITY) || defined(__DOXYGEN__)
#define UM32_IRQ_EXTI_PRIORITY              6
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

#endif /* UM32_ISR_H */

/** @} */
