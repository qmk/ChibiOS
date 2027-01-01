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
 * @file    common/UM324xF/um32_registry.h
 * @brief   UM324xF capabilities registry.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef UM32_REGISTRY_H
#define UM32_REGISTRY_H

#if !defined(UM3241F) && !defined(UM3247F) && !defined(__DOXYGEN__)
#error "UM324xF device not specified (define UM3241F or UM3247F in board.h)"
#endif

#include "um324xf.h"

/*===========================================================================*/
/* Platform capabilities.                                                    */
/*===========================================================================*/

/**
 * @name    UM324xF capabilities
 * @{
 */

/* GPIO attributes.*/
#define UM32_HAS_GPIOA                      TRUE
#define UM32_HAS_GPIOB                      TRUE
#define UM32_HAS_GPIOC                      TRUE
#define UM32_HAS_GPIOD                      TRUE
#define UM32_HAS_GPIOE                      TRUE
#define UM32_HAS_GPIOF                      FALSE
#define UM32_HAS_GPIOG                      FALSE
#define UM32_HAS_GPIOH                      TRUE
#define UM32_GPIO_EN_MASK                   (RCM_AHB1CKENR_GPIOAEN |        \
                                             RCM_AHB1CKENR_GPIOBEN |        \
                                             RCM_AHB1CKENR_GPIOCEN |        \
                                             RCM_AHB1CKENR_GPIODEN |        \
                                             RCM_AHB1CKENR_GPIOEEN |        \
                                             RCM_AHB1CKENR_GPIOHEN)

/* EXTI attributes.*/
#define UM32_EXTI_NUM_LINES                 16U

/* DMA attributes (2 DesignWare controllers x 8 channels).*/
#define UM32_HAS_DMA1                       TRUE
#define UM32_HAS_DMA2                       TRUE
#define UM32_DMA_CONTROLLERS                2U
#define UM32_DMA_CHANNELS                   8U

/* TIM attributes.*/
#define UM32_HAS_TIM1                       TRUE
#define UM32_TIM1_IS_32BITS                 FALSE
#define UM32_TIM1_CHANNELS                  4

#define UM32_HAS_TIM2                       TRUE
#define UM32_TIM2_IS_32BITS                 TRUE
#define UM32_TIM2_CHANNELS                  4

#define UM32_HAS_TIM3                       TRUE
#define UM32_TIM3_IS_32BITS                 FALSE
#define UM32_TIM3_CHANNELS                  4

#define UM32_HAS_TIM4                       TRUE
#define UM32_TIM4_IS_32BITS                 FALSE
#define UM32_TIM4_CHANNELS                  4

#define UM32_HAS_TIM5                       TRUE
#define UM32_TIM5_IS_32BITS                 TRUE
#define UM32_TIM5_CHANNELS                  4

#define UM32_HAS_TIM6                       TRUE
#define UM32_TIM6_IS_32BITS                 FALSE
#define UM32_TIM6_CHANNELS                  0

#define UM32_HAS_TIM7                       TRUE
#define UM32_TIM7_IS_32BITS                 FALSE
#define UM32_TIM7_CHANNELS                  0

#define UM32_HAS_TIM8                       TRUE
#define UM32_TIM8_IS_32BITS                 FALSE
#define UM32_TIM8_CHANNELS                  4

#define UM32_HAS_TIM9                       TRUE
#define UM32_TIM9_IS_32BITS                 FALSE
#define UM32_TIM9_CHANNELS                  2

#define UM32_HAS_TIM10                      TRUE
#define UM32_TIM10_IS_32BITS                FALSE
#define UM32_TIM10_CHANNELS                 1

#define UM32_HAS_TIM11                      TRUE
#define UM32_TIM11_IS_32BITS                FALSE
#define UM32_TIM11_CHANNELS                 1

#define UM32_HAS_TIM12                      TRUE
#define UM32_TIM12_IS_32BITS                FALSE
#define UM32_TIM12_CHANNELS                 2

#define UM32_HAS_TIM13                      TRUE
#define UM32_TIM13_IS_32BITS                FALSE
#define UM32_TIM13_CHANNELS                 2

#define UM32_HAS_TIM14                      TRUE
#define UM32_TIM14_IS_32BITS                FALSE
#define UM32_TIM14_CHANNELS                 1

/* UART / USART attributes.*/
#define UM32_HAS_UART1                      TRUE
#define UM32_HAS_UART2                      TRUE
#define UM32_HAS_UART3                      TRUE
#define UM32_HAS_UART4                      TRUE
#define UM32_HAS_UART5                      TRUE
#define UM32_HAS_UART6                      TRUE
#define UM32_HAS_USART7                     TRUE
#define UM32_HAS_USART8                     TRUE
#define UM32_HAS_LPUART                     TRUE

/* SPI / QSPI attributes.*/
#define UM32_HAS_SPI1                       TRUE
#define UM32_HAS_SPI2                       TRUE
#define UM32_HAS_SPI3                       TRUE
#if defined(UM3247F) || defined(__DOXYGEN__)
#define UM32_HAS_SPI4                       TRUE
#else
#define UM32_HAS_SPI4                       FALSE
#endif
#define UM32_HAS_QSPI                       TRUE

/* I2C attributes.*/
#define UM32_HAS_I2C1                       TRUE
#define UM32_HAS_I2C2                       TRUE
#define UM32_HAS_I2C3                       TRUE

/* CAN attributes.*/
#define UM32_HAS_CAN1                       TRUE
#define UM32_HAS_CAN2                       TRUE

/* ADC / DAC attributes.*/
#define UM32_HAS_ADC1                       TRUE
#define UM32_HAS_ADC2                       TRUE
#define UM32_HAS_DAC1                       TRUE

/* USB / SDIO / EMAC / Crypto / RNG / Watchdog attributes.*/
#define UM32_HAS_USB                        TRUE
#define UM32_HAS_SDIO                       TRUE
#define UM32_HAS_ETH                        TRUE
#define UM32_HAS_RNG                        TRUE
#define UM32_HAS_IWDT                       TRUE
#define UM32_HAS_WWDT                       TRUE
#define UM32_HAS_RTC                        TRUE

/** @} */

#endif /* UM32_REGISTRY_H */

/** @} */
