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
 * @file    CH32X035/ch32_registry.h
 * @brief   CH32X035 capabilities registry.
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
 * @name    CH32X035 capabilities
 * @{
 */
/* GPIO attributes. Ports of 24 pads, the number of pads bonded out
   depends on the package.*/
#define CH32_HAS_GPIOA                      TRUE
#define CH32_HAS_GPIOB                      TRUE
#define CH32_HAS_GPIOC                      TRUE

/* USART attributes. All the peripherals are clocked by the HB clock.*/
#define CH32_HAS_USART1                     TRUE
#define CH32_USART1_CLOCK                   CH32_HCLK
#define CH32_HAS_USART2                     TRUE
#define CH32_USART2_CLOCK                   CH32_HCLK
#define CH32_HAS_USART3                     TRUE
#define CH32_USART3_CLOCK                   CH32_HCLK
#define CH32_HAS_USART4                     TRUE
#define CH32_USART4_CLOCK                   CH32_HCLK
#define CH32_HAS_USART5                     FALSE
#define CH32_HAS_USART6                     FALSE
#define CH32_HAS_USART7                     FALSE
#define CH32_HAS_USART8                     FALSE
#define CH32_HAS_USART9                     FALSE
#define CH32_HAS_USART10                    FALSE

/* TIM attributes, all the counters have 16 bits and are clocked by the HB
   clock. TIM1 and TIM2 are advanced timers.*/
#define CH32_TIM_MAX_CHANNELS               4

#define CH32_HAS_TIM1                       TRUE
#define CH32_TIM1_CLOCK                     CH32_HCLK
#define CH32_TIM1_IS_32BITS                 FALSE
#define CH32_TIM1_HAS_BDTR                  TRUE
#define CH32_TIM1_CHANNELS                  4

#define CH32_HAS_TIM2                       TRUE
#define CH32_TIM2_CLOCK                     CH32_HCLK
#define CH32_TIM2_IS_32BITS                 FALSE
#define CH32_TIM2_HAS_BDTR                  TRUE
#define CH32_TIM2_CHANNELS                  4

#define CH32_HAS_TIM3                       TRUE
#define CH32_TIM3_CLOCK                     CH32_HCLK
#define CH32_TIM3_IS_32BITS                 FALSE
#define CH32_TIM3_HAS_BDTR                  FALSE
#define CH32_TIM3_CHANNELS                  2

#define CH32_HAS_TIM4                       FALSE
#define CH32_HAS_TIM5                       FALSE
#define CH32_HAS_TIM6                       FALSE
#define CH32_HAS_TIM7                       FALSE
#define CH32_HAS_TIM8                       FALSE

/* DMA attributes. There is no request multiplexer, each peripheral request is
   wired to one channel, all the requests of a channel are in OR.*/
#define CH32_DMA_HAS_EXTEM                  FALSE
#define CH32_DMA1_NUM_CHANNELS              8
#define CH32_DMA2_NUM_CHANNELS              0

/* SPI attributes. There is no I2S.*/
#define CH32_HAS_SPI1                       TRUE
#define CH32_SPI1_SUPPORTS_I2S              FALSE
#define CH32_SPI1_CLOCK                     CH32_HCLK
#define CH32_SPI1_RX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 2)
#define CH32_SPI1_TX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 3)

#define CH32_HAS_SPI2                       FALSE
#define CH32_HAS_SPI3                       FALSE

/* I2C attributes. There is one unit, without the rise time register and
   without the SMBus mode.*/
#define CH32_I2C_HAS_RTR                    FALSE
#define CH32_I2C_HAS_SMBUS                  FALSE
#define CH32_HAS_I2C1                       TRUE
#define CH32_I2C1_BASE                      I2C1_BASE
#define CH32_I2C1_CLOCK                     CH32_HCLK
#define CH32_I2C1_RX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 7)
#define CH32_I2C1_TX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 6)

#define CH32_HAS_I2C2                       FALSE

/* USB attributes. The full speed controller, device mode, on PC16 (D-)
   and PC17 (D+), reference manual chapter 18. WCH_USBFS_CH5 selects the
   CH5 variant of the USBFSv2 driver.*/
#define CH32_HAS_USBFS                      TRUE
#define WCH_USBFS_CH5                       FALSE

/* EFL attributes. Every device has 62kB, programmed in 256 bytes pages and
   erased in 1kB sectors (reference manual sections 20.1 and 20.4.3). The
   HSI, which the controller needs, is the only system clock source and is
   always on.*/
#define CH32_HAS_EFL                        TRUE
#define CH32_FLASH_MEMORY_BASE              0x08000000U
#define CH32_FLASH_SIZE                     (62U * 1024U)
#define CH32_FLASH_PAGE_SIZE                256U
#define CH32_FLASH_SECTOR_SIZE              1024U
#define CH32_HSI_ALWAYS_ON                  TRUE
/** @} */

#endif /* CH32_REGISTRY_H */

/** @} */
