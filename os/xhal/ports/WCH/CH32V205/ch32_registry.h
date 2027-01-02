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
 * @file    CH32V205/ch32_registry.h
 * @brief   CH32V205 capabilities registry.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef CH32_REGISTRY_H
#define CH32_REGISTRY_H

/*===========================================================================*/
/* Platform capabilities.                                                    */
/*===========================================================================*/

/**
 * @name    CH32V205 capabilities
 * @{
 */
/* GPIO attributes. The ports exist on all the packages, the number of pads
   bonded out depends on the package. Each pad has an alternate function
   selector in the AFIO block.*/
#define CH32_HAS_GPIOA                      TRUE
#define CH32_HAS_GPIOB                      TRUE
#define CH32_HAS_GPIOC                      TRUE
#define CH32_HAS_GPIOD                      TRUE
#define CH32_HAS_GPIOE                      TRUE
#define CH32_GPIO_HAS_AFR                   TRUE

/* USART attributes. USART1 is on the PB2 bus, all the others on PB1.*/
#define CH32_HAS_USART1                     TRUE
#define CH32_USART1_CLOCK                   CH32_PCLK2
#define CH32_HAS_USART2                     TRUE
#define CH32_USART2_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART3                     TRUE
#define CH32_USART3_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART4                     TRUE
#define CH32_USART4_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART5                     TRUE
#define CH32_USART5_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART6                     TRUE
#define CH32_USART6_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART7                     TRUE
#define CH32_USART7_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART8                     TRUE
#define CH32_USART8_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART9                     FALSE
#define CH32_HAS_USART10                    FALSE

/* TIM attributes. TIM1 is on the PB2 bus, all the others on PB1. The counter
   of TIM4 has 32 bits.*/
#define CH32_TIM_MAX_CHANNELS               4

#define CH32_HAS_TIM1                       TRUE
#define CH32_TIM1_CLOCK                     CH32_TIMCLK2
#define CH32_TIM1_IS_32BITS                 FALSE
#define CH32_TIM1_HAS_BDTR                  TRUE
#define CH32_TIM1_CHANNELS                  4

#define CH32_HAS_TIM2                       TRUE
#define CH32_TIM2_CLOCK                     CH32_TIMCLK1
#define CH32_TIM2_IS_32BITS                 FALSE
#define CH32_TIM2_HAS_BDTR                  FALSE
#define CH32_TIM2_CHANNELS                  4

#define CH32_HAS_TIM3                       TRUE
#define CH32_TIM3_CLOCK                     CH32_TIMCLK1
#define CH32_TIM3_IS_32BITS                 FALSE
#define CH32_TIM3_HAS_BDTR                  FALSE
#define CH32_TIM3_CHANNELS                  4

#define CH32_HAS_TIM4                       TRUE
#define CH32_TIM4_CLOCK                     CH32_TIMCLK1
#define CH32_TIM4_IS_32BITS                 TRUE
#define CH32_TIM4_HAS_BDTR                  FALSE
#define CH32_TIM4_CHANNELS                  4

#define CH32_HAS_TIM5                       FALSE
#define CH32_HAS_TIM6                       FALSE
#define CH32_HAS_TIM7                       FALSE
#define CH32_HAS_TIM8                       FALSE

/* DMA attributes. There is no request multiplexer, each peripheral request is
   wired to one channel, all the requests of a channel are in OR. Some
   requests can be moved to another channel in the EXTEND_CTR1 register.*/
#define CH32_DMA_HAS_EXTEM                  FALSE
#define CH32_DMA1_NUM_CHANNELS              8
#define CH32_DMA2_NUM_CHANNELS              8

/* ADC attributes. There is a single unit, channels 16, 17 and 18 are the
   temperature sensor, the internal reference and VDDA/2. The sampling times
   are from 3.5 to 239.5 cycles. The stream is that of the reset value of the
   EXTEND_CTR1 register.*/
#define CH32_ADC_BUS_CLOCK                  CH32_PCLK2
#define CH32_ADC_SAMPLING_TYPE              2
#define CH32_ADC_HAS_AUX                    FALSE
#define CH32_HAS_ADC1                       TRUE
#define CH32_ADC1_DMA_STREAM                CH32_DMA_STREAM_ID(1, 1)
#define CH32_HAS_ADC2                       FALSE

/* SPI attributes. SPI1 is on the PB2 bus, SPI2 on PB1, there is no I2S. The
   streams are those of the reset value of the EXTEND_CTR1 register.*/
#define CH32_HAS_SPI1                       TRUE
#define CH32_SPI1_SUPPORTS_I2S              FALSE
#define CH32_SPI1_CLOCK                     CH32_PCLK2
#define CH32_SPI1_RX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 2)
#define CH32_SPI1_TX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 3)

#define CH32_HAS_SPI2                       TRUE
#define CH32_SPI2_SUPPORTS_I2S              FALSE
#define CH32_SPI2_CLOCK                     CH32_PCLK1
#define CH32_SPI2_RX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 4)
#define CH32_SPI2_TX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 5)

#define CH32_HAS_SPI3                       FALSE

/* I2C attributes, both units are on the PB1 bus. I2C2 has the DMA channels
   of SPI2.*/
#define CH32_I2C_HAS_RTR                    TRUE
#define CH32_I2C_HAS_SMBUS                  TRUE
#define CH32_HAS_I2C1                       TRUE
#define CH32_I2C1_BASE                      I2C1_BASE
#define CH32_I2C1_CLOCK                     CH32_PCLK1
#define CH32_I2C1_RX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 7)
#define CH32_I2C1_TX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 6)

#define CH32_HAS_I2C2                       TRUE
#define CH32_I2C2_BASE                      I2C2_BASE
#define CH32_I2C2_CLOCK                     CH32_PCLK1
#define CH32_I2C2_RX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 5)
#define CH32_I2C2_TX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 4)

/* CAN attributes. The limits of the time segment 2 and of the jump width are
   those of the register fields.*/
#define CH32_HAS_CAN1                       TRUE
#define CH32_CAN_MAX_FILTERS                14
#define CH32_CAN_MAX_TS2                    16
#define CH32_CAN_MAX_SJW                    16

/* RTC attributes. The RTC is a 32 bits counter with one alarm.*/
#define CH32_HAS_RTC                        TRUE
#define CH32_RTC_BUS_CLOCK                  CH32_PCLK1

/* USB attributes. The high speed controller, which also operates at full
   speed, is on PB6 (D+) and PB7 (D-).*/
#define CH32_HAS_USBHS                      TRUE
#define CH32_USBHS_BASE                     USBHS_BASE
#define CH32_HAS_USBHS2                     FALSE

/* EFL attributes. Every package has 256kB, programmed in 256 bytes pages
   and erased in 2kB sectors (reference manual sections 27.1 and
   27.3.5). The HSI, which the controller needs, can be switched off, the
   driver starts it.*/
#define CH32_HAS_EFL                        TRUE
#define CH32_FLASH_MEMORY_BASE              0x08000000U
#define CH32_FLASH_SIZE                     (256U * 1024U)
#define CH32_FLASH_PAGE_SIZE                256U
#define CH32_FLASH_SECTOR_SIZE              2048U
#define CH32_HSI_ALWAYS_ON                  FALSE
/** @} */

#endif /* CH32_REGISTRY_H */

/** @} */
