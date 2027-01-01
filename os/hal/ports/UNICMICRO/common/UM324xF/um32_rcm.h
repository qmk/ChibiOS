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
 * @file    common/UM324xF/um32_rcm.h
 * @brief   UM324xF RCM peripheral clock and reset helpers.
 * @note    Callers must hold a system critical section when sharing RCM bus
 *          registers across concurrent threads or ISRs.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef UM32_RCM_H
#define UM32_RCM_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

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

/**
 * @name    Generic RCM peripheral clock and reset operations
 * @{
 */
#define rcmEnablePeripheral(ckenrp, mask)                                   \
  do {                                                                      \
    *(ckenrp) |= (mask);                                                    \
    (void)*(ckenrp);                                                        \
  } while (false)

#define rcmDisablePeripheral(ckenrp, mask)                                  \
  do {                                                                      \
    *(ckenrp) &= ~(mask);                                                   \
  } while (false)

#define rcmResetPeripheral(rstrp, mask)                                     \
  do {                                                                      \
    *(rstrp) |= (mask);                                                     \
    *(rstrp) &= ~(mask);                                                    \
    (void)*(rstrp);                                                         \
  } while (false)
/** @} */

/**
 * @name    AHB0 peripherals (USB, DMA1, DMA2, SDIO, EMAC)
 * @{
 */
#define rcmEnableUSB()                                                      \
  rcmEnablePeripheral(&RCM->AHB0CKENR, RCM_AHB0CKENR_USBEN)
#define rcmDisableUSB()                                                     \
  rcmDisablePeripheral(&RCM->AHB0CKENR, RCM_AHB0CKENR_USBEN)
#define rcmResetUSB()                                                       \
  rcmResetPeripheral(&RCM->AHB0RSTR, RCM_AHB0RSTR_USBRST)

#define rcmEnableDMA1()                                                     \
  rcmEnablePeripheral(&RCM->AHB0CKENR, RCM_AHB0CKENR_DMA1EN)
#define rcmDisableDMA1()                                                    \
  rcmDisablePeripheral(&RCM->AHB0CKENR, RCM_AHB0CKENR_DMA1EN)
#define rcmResetDMA1()                                                      \
  rcmResetPeripheral(&RCM->AHB0RSTR, RCM_AHB0RSTR_DMA1RST)

#define rcmEnableDMA2()                                                     \
  rcmEnablePeripheral(&RCM->AHB0CKENR, RCM_AHB0CKENR_DMA2EN)
#define rcmDisableDMA2()                                                    \
  rcmDisablePeripheral(&RCM->AHB0CKENR, RCM_AHB0CKENR_DMA2EN)
#define rcmResetDMA2()                                                      \
  rcmResetPeripheral(&RCM->AHB0RSTR, RCM_AHB0RSTR_DMA2RST)

#define rcmEnableSDIO()                                                     \
  rcmEnablePeripheral(&RCM->AHB0CKENR, RCM_AHB0CKENR_SDIOEN)
#define rcmDisableSDIO()                                                    \
  rcmDisablePeripheral(&RCM->AHB0CKENR, RCM_AHB0CKENR_SDIOEN)
/** @} */

/**
 * @name    TIM peripherals
 * @{
 */
#define rcmEnableTIM1()                                                     \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_TIM1EN)
#define rcmDisableTIM1()                                                    \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_TIM1EN)
#define rcmResetTIM1()                                                      \
  rcmResetPeripheral(&RCM->APB2RSTR, RCM_APB2RSTR_TIM1RST)

#define rcmEnableTIM2()                                                     \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM2EN)
#define rcmDisableTIM2()                                                    \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM2EN)
#define rcmResetTIM2()                                                      \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_TIM2RST)

#define rcmEnableTIM3()                                                     \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM3EN)
#define rcmDisableTIM3()                                                    \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM3EN)
#define rcmResetTIM3()                                                      \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_TIM3RST)

#define rcmEnableTIM4()                                                     \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM4EN)
#define rcmDisableTIM4()                                                    \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM4EN)
#define rcmResetTIM4()                                                      \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_TIM4RST)

#define rcmEnableTIM5()                                                     \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM5EN)
#define rcmDisableTIM5()                                                    \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM5EN)
#define rcmResetTIM5()                                                      \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_TIM5RST)

#define rcmEnableTIM6()                                                     \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM6EN)
#define rcmDisableTIM6()                                                    \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM6EN)
#define rcmResetTIM6()                                                      \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_TIM6RST)

#define rcmEnableTIM7()                                                     \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM7EN)
#define rcmDisableTIM7()                                                    \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM7EN)
#define rcmResetTIM7()                                                      \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_TIM7RST)

#define rcmEnableTIM8()                                                     \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_TIM8EN)
#define rcmDisableTIM8()                                                    \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_TIM8EN)
#define rcmResetTIM8()                                                      \
  rcmResetPeripheral(&RCM->APB2RSTR, RCM_APB2RSTR_TIM8RST)

#define rcmEnableTIM9()                                                     \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_TIM9EN)
#define rcmDisableTIM9()                                                    \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_TIM9EN)
#define rcmResetTIM9()                                                      \
  rcmResetPeripheral(&RCM->APB2RSTR, RCM_APB2RSTR_TIM9RST)

#define rcmEnableTIM10()                                                    \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_TIM10EN)
#define rcmDisableTIM10()                                                   \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_TIM10EN)
#define rcmResetTIM10()                                                     \
  rcmResetPeripheral(&RCM->APB2RSTR, RCM_APB2RSTR_TIM10RST)

#define rcmEnableTIM11()                                                    \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_TIM11EN)
#define rcmDisableTIM11()                                                   \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_TIM11EN)
#define rcmResetTIM11()                                                     \
  rcmResetPeripheral(&RCM->APB2RSTR, RCM_APB2RSTR_TIM11RST)

#define rcmEnableTIM12()                                                    \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM12EN)
#define rcmDisableTIM12()                                                   \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM12EN)
#define rcmResetTIM12()                                                     \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_TIM12RST)

#define rcmEnableTIM13()                                                    \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM13EN)
#define rcmDisableTIM13()                                                   \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM13EN)
#define rcmResetTIM13()                                                     \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_TIM13RST)

#define rcmEnableTIM14()                                                    \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM14EN)
#define rcmDisableTIM14()                                                   \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_TIM14EN)
#define rcmResetTIM14()                                                     \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_TIM14RST)
/** @} */

/**
 * @name    UART / USART peripherals
 * @{
 */
#define rcmEnableUART1()                                                    \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_UART1EN)
#define rcmDisableUART1()                                                   \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_UART1EN)
#define rcmResetUART1()                                                     \
  rcmResetPeripheral(&RCM->APB2RSTR, RCM_APB2RSTR_UART1RST)

#define rcmEnableUART2()                                                    \
  rcmEnablePeripheral(&RCM->APB0CKENR, RCM_APB0CKENR_UART2EN)
#define rcmDisableUART2()                                                   \
  rcmDisablePeripheral(&RCM->APB0CKENR, RCM_APB0CKENR_UART2EN)
#define rcmResetUART2()                                                     \
  rcmResetPeripheral(&RCM->APB0RSTR, RCM_APB0RSTR_UART2RST)

#define rcmEnableUART3()                                                    \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_UART3EN)
#define rcmDisableUART3()                                                   \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_UART3EN)
#define rcmResetUART3()                                                     \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_UART3RST)

#define rcmEnableUART4()                                                    \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_UART4EN)
#define rcmDisableUART4()                                                   \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_UART4EN)
#define rcmResetUART4()                                                     \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_UART4RST)

#define rcmEnableUART5()                                                    \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_UART5EN)
#define rcmDisableUART5()                                                   \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_UART5EN)
#define rcmResetUART5()                                                     \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_UART5RST)

#define rcmEnableUART6()                                                    \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_UART6EN)
#define rcmDisableUART6()                                                   \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_UART6EN)
#define rcmResetUART6()                                                     \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_UART6RST)

#define rcmEnableUSART7()                                                   \
  rcmEnablePeripheral(&RCM->APB0CKENR, RCM_APB0CKENR_USART7EN)
#define rcmDisableUSART7()                                                  \
  rcmDisablePeripheral(&RCM->APB0CKENR, RCM_APB0CKENR_USART7EN)

#define rcmEnableUSART8()                                                   \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_USART8EN)
#define rcmDisableUSART8()                                                  \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_USART8EN)
/** @} */

/**
 * @name    SPI, I2C, ADC and CAN peripherals
 * @{
 */
#define rcmEnableSPI1()                                                     \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_SPI1EN)
#define rcmDisableSPI1()                                                    \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_SPI1EN)
#define rcmResetSPI1()                                                      \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_SPI1RST)

#define rcmEnableSPI2()                                                     \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_SPI2EN)
#define rcmDisableSPI2()                                                    \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_SPI2EN)
#define rcmResetSPI2()                                                      \
  rcmResetPeripheral(&RCM->APB2RSTR, RCM_APB2RSTR_SPI2RST)

#define rcmEnableSPI3()                                                     \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_SPI3EN)
#define rcmDisableSPI3()                                                    \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_SPI3EN)
#define rcmResetSPI3()                                                      \
  rcmResetPeripheral(&RCM->APB2RSTR, RCM_APB2RSTR_SPI3RST)

#define rcmEnableSPI4()                                                     \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_SPI4EN)
#define rcmDisableSPI4()                                                    \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_SPI4EN)
#define rcmResetSPI4()                                                      \
  rcmResetPeripheral(&RCM->APB2RSTR, RCM_APB2RSTR_SPI4RST)

#define rcmEnableI2C1()                                                     \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_I2C1EN)
#define rcmDisableI2C1()                                                    \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_I2C1EN)
#define rcmResetI2C1()                                                      \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_I2C1RST)

#define rcmEnableI2C2()                                                     \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_I2C2EN)
#define rcmDisableI2C2()                                                    \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_I2C2EN)
#define rcmResetI2C2()                                                      \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_I2C2RST)

#define rcmEnableI2C3()                                                     \
  rcmEnablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_I2C3EN)
#define rcmDisableI2C3()                                                    \
  rcmDisablePeripheral(&RCM->APB1CKENR, RCM_APB1CKENR_I2C3EN)
#define rcmResetI2C3()                                                      \
  rcmResetPeripheral(&RCM->APB1RSTR, RCM_APB1RSTR_I2C3RST)

#define rcmEnableADC1()                                                     \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_ADC1EN)
#define rcmDisableADC1()                                                    \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_ADC1EN)
#define rcmResetADC1()                                                      \
  rcmResetPeripheral(&RCM->APB2RSTR, RCM_APB2RSTR_ADC1RST)

#define rcmEnableADC2()                                                     \
  rcmEnablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_ADC2EN)
#define rcmDisableADC2()                                                    \
  rcmDisablePeripheral(&RCM->APB2CKENR, RCM_APB2CKENR_ADC2EN)
#define rcmResetADC2()                                                      \
  rcmResetPeripheral(&RCM->APB2RSTR, RCM_APB2RSTR_ADC2RST)

#define rcmEnableCAN1()                                                     \
  rcmEnablePeripheral(&RCM->APB3CKENR, RCM_APB3CKENR_CAN1EN)
#define rcmDisableCAN1()                                                    \
  rcmDisablePeripheral(&RCM->APB3CKENR, RCM_APB3CKENR_CAN1EN)
#define rcmResetCAN1()                                                      \
  rcmResetPeripheral(&RCM->APB3RSTR, RCM_APB3RSTR_CAN1RST)

#define rcmEnableCAN2()                                                     \
  rcmEnablePeripheral(&RCM->APB3CKENR, RCM_APB3CKENR_CAN2EN)
#define rcmDisableCAN2()                                                    \
  rcmDisablePeripheral(&RCM->APB3CKENR, RCM_APB3CKENR_CAN2EN)
#define rcmResetCAN2()                                                      \
  rcmResetPeripheral(&RCM->APB3RSTR, RCM_APB3RSTR_CAN2RST)
/** @} */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#endif /* UM32_RCM_H */

/** @} */
