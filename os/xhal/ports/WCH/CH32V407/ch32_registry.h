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
 * @file    CH32V407/ch32_registry.h
 * @brief   CH32V407 capabilities registry.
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
 * @name    CH32V407 capabilities
 * @{
 */
/* Flash attributes, the zero wait and the slow parts together. The address is
   the one of the memory, FLASH_BASE in the device header is the one of the
   registers.*/
#define CH32_FLASH_MEMORY_BASE              0x08000000U
#if defined(CH32V407KE)
#define CH32_FLASH_SIZE                     (480U * 1024U)
#else
#define CH32_FLASH_SIZE                     (992U * 1024U)
#endif

/* GPIO attributes. The ports exist on all the packages, the number of pads
   bonded out depends on the package. There is no alternate function selector
   per pad, the AFIO block remaps whole peripherals.*/
#define CH32_HAS_GPIOA                      TRUE
#define CH32_HAS_GPIOB                      TRUE
#define CH32_HAS_GPIOC                      TRUE
#define CH32_HAS_GPIOD                      TRUE
#define CH32_HAS_GPIOE                      TRUE
#define CH32_GPIO_HAS_AFR                   FALSE

/* USART attributes. USART1 is on the PB2 bus, all the others on PB1. The
   CH32V407KEU6 does not have USART4, USART6 and USART10.*/
#define CH32_HAS_USART1                     TRUE
#define CH32_USART1_CLOCK                   CH32_PCLK2
#define CH32_HAS_USART2                     TRUE
#define CH32_USART2_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART3                     TRUE
#define CH32_USART3_CLOCK                   CH32_PCLK1
#if defined(CH32V407KE)
#define CH32_HAS_USART4                     FALSE
#else
#define CH32_HAS_USART4                     TRUE
#endif
#define CH32_USART4_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART5                     TRUE
#define CH32_USART5_CLOCK                   CH32_PCLK1
#if defined(CH32V407KE)
#define CH32_HAS_USART6                     FALSE
#else
#define CH32_HAS_USART6                     TRUE
#endif
#define CH32_USART6_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART7                     TRUE
#define CH32_USART7_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART8                     TRUE
#define CH32_USART8_CLOCK                   CH32_PCLK1
#define CH32_HAS_USART9                     TRUE
#define CH32_USART9_CLOCK                   CH32_PCLK1
#if defined(CH32V407KE)
#define CH32_HAS_USART10                    FALSE
#else
#define CH32_HAS_USART10                    TRUE
#endif
#define CH32_USART10_CLOCK                  CH32_PCLK1

/* DMA attributes. There is no request multiplexer, each peripheral request is
   wired to one channel, all the requests of a channel are in OR. The channels
   from 8 on are extended channels, with their own flags registers.*/
#define CH32_DMA_HAS_EXTEM                  TRUE
#define CH32_DMA1_NUM_CHANNELS              13
#define CH32_DMA2_NUM_CHANNELS              11

/* TIM attributes, all the counters have 16 bits. TIM1 and TIM8 are on the
   PB2 bus, all the others on PB1.*/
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
#define CH32_TIM4_IS_32BITS                 FALSE
#define CH32_TIM4_HAS_BDTR                  FALSE
#define CH32_TIM4_CHANNELS                  4

#define CH32_HAS_TIM5                       TRUE
#define CH32_TIM5_CLOCK                     CH32_TIMCLK1
#define CH32_TIM5_IS_32BITS                 FALSE
#define CH32_TIM5_HAS_BDTR                  FALSE
#define CH32_TIM5_CHANNELS                  4

#define CH32_HAS_TIM6                       TRUE
#define CH32_TIM6_CLOCK                     CH32_TIMCLK1
#define CH32_TIM6_IS_32BITS                 FALSE
#define CH32_TIM6_HAS_BDTR                  FALSE
#define CH32_TIM6_CHANNELS                  0

#define CH32_HAS_TIM7                       TRUE
#define CH32_TIM7_CLOCK                     CH32_TIMCLK1
#define CH32_TIM7_IS_32BITS                 FALSE
#define CH32_TIM7_HAS_BDTR                  FALSE
#define CH32_TIM7_CHANNELS                  0

#define CH32_HAS_TIM8                       TRUE
#define CH32_TIM8_CLOCK                     CH32_TIMCLK2
#define CH32_TIM8_IS_32BITS                 FALSE
#define CH32_TIM8_HAS_BDTR                  TRUE
#define CH32_TIM8_CHANNELS                  4

/* SPI attributes. SPI2 and SPI3 are also I2S units. The CH32V407KEU6 does not
   have SPI2. An I2S slave can synchronize to WS, bit I2S_WS_SYNC of HSCR.*/
#define CH32_I2S_HAS_WS_SYNC                TRUE

#define CH32_HAS_SPI1                       TRUE
#define CH32_SPI1_SUPPORTS_I2S              FALSE
#define CH32_SPI1_CLOCK                     CH32_PCLK2
#define CH32_SPI1_RX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 2)
#define CH32_SPI1_TX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 3)

#if defined(CH32V407KE)
#define CH32_HAS_SPI2                       FALSE
#else
#define CH32_HAS_SPI2                       TRUE
#endif
#define CH32_SPI2_SUPPORTS_I2S              TRUE
#define CH32_SPI2_I2S_CLOCK                 CH32_I2S2CLK
#define CH32_SPI2_CLOCK                     CH32_PCLK1
#define CH32_SPI2_RX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 4)
#define CH32_SPI2_TX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 5)

#define CH32_HAS_SPI3                       TRUE
#define CH32_SPI3_SUPPORTS_I2S              TRUE
#define CH32_SPI3_I2S_CLOCK                 CH32_I2S3CLK
#define CH32_SPI3_CLOCK                     CH32_PCLK1
#define CH32_SPI3_RX_DMA_STREAM             CH32_DMA_STREAM_ID(2, 1)
#define CH32_SPI3_TX_DMA_STREAM             CH32_DMA_STREAM_ID(2, 2)

/* I2C attributes, there is only one unit.*/
#define CH32_I2C_HAS_RTR                    TRUE
#define CH32_I2C_HAS_SMBUS                  TRUE
#define CH32_HAS_I2C1                       TRUE
#define CH32_I2C1_BASE                      I2C_BASE
#define CH32_I2C1_CLOCK                     CH32_PCLK1
#define CH32_I2C1_RX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 7)
#define CH32_I2C1_TX_DMA_STREAM             CH32_DMA_STREAM_ID(1, 6)

#define CH32_HAS_I2C2                       FALSE

/* ADC attributes. Channels 16 and 17 are the temperature sensor and the
   internal reference, only ADC1 has them. The sampling times of type 1 are from
   1.5 to 239.5 cycles, those of type 2 from 3.5 to 239.5 cycles.*/
#define CH32_ADC_BUS_CLOCK                  CH32_PCLK2
#define CH32_ADC_SAMPLING_TYPE              1
#define CH32_ADC_HAS_AUX                    TRUE
#define CH32_HAS_ADC1                       TRUE
#define CH32_ADC1_DMA_STREAM                CH32_DMA_STREAM_ID(1, 12)
#define CH32_HAS_ADC2                       TRUE
#define CH32_ADC2_DMA_STREAM                CH32_DMA_STREAM_ID(1, 13)

/* DAC attributes.*/
#define CH32_HAS_DAC1_CH1                   TRUE
#define CH32_DAC1_CH1_DMA_STREAM            CH32_DMA_STREAM_ID(2, 3)
#define CH32_HAS_DAC1_CH2                   TRUE
#define CH32_DAC1_CH2_DMA_STREAM            CH32_DMA_STREAM_ID(2, 4)

/* CAN attributes. The limits of the time segment 2 and of the jump width are in
   time units, the fields of the register are wider.*/
#define CH32_HAS_CAN1                       TRUE
#define CH32_CAN_MAX_FILTERS                14
#define CH32_CAN_MAX_TS2                    8
#define CH32_CAN_MAX_SJW                    4

/* RTC attributes. The RTC is a 32 bits counter with one alarm.*/
#define CH32_HAS_RTC                        TRUE
#define CH32_RTC_BUS_CLOCK                  CH32_PCLK1
#define CH32_RTC_ALARM_EXTI                 17

/* Watchdogs attributes.*/
#define CH32_HAS_IWDG                       TRUE

/* RNG attributes.*/
#define CH32_HAS_RNG1                       TRUE

/* PSRAM attributes. The memory is only in the CH32V467, its clock is the
   system clock.*/
#if defined(CH32V467VE) || defined(CH32V467WE)
#define CH32_HAS_PSRAM                      TRUE
#define CH32_PSRAM_SIZE                     (8U * 1024U * 1024U)
#elif defined(CH32V467RE)
#define CH32_HAS_PSRAM                      TRUE
#define CH32_PSRAM_SIZE                     (4U * 1024U * 1024U)
#else
#define CH32_HAS_PSRAM                      FALSE
#define CH32_PSRAM_SIZE                     0U
#endif
#define CH32_PSRAM_MEMORY_BASE              0x80000000U
#define CH32_PSRAM_BASE                     0x40024400U
#define CH32_PSRAM_CLOCK                    CH32_SYSCLK

/* SDIO attributes. The CH32V407KEU6 does not have it.*/
#if defined(CH32V407KE)
#define CH32_HAS_SDIO                       FALSE
#else
#define CH32_HAS_SDIO                       TRUE
#endif
#define CH32_SDIO_DMA_STREAM                CH32_DMA_STREAM_ID(2, 4)

/* ETH attributes. 10/100 MAC with DMA and internal PHY.*/
#define CH32_HAS_ETH                        TRUE
#define CH32_ETH_FACTORY_MAC_ADDRESS        0x1FFFF7E8U

/* USB attributes. There are two high speed controllers, which also operate
   at full speed: USBHS1 on PA11 (D-) and PA12 (D+), present on all the
   parts, and USBHS2 on PB6 (D-) and PB7 (D+), which the CH32V407RET6 and
   the CH32V467RET6 do not have.*/
#define CH32_HAS_USBHS                      TRUE
#define CH32_USBHS_BASE                     USBHS1_BASE
#if defined(CH32V407RE) || defined(CH32V467RE)
#define CH32_HAS_USBHS2                     FALSE
#else
#define CH32_HAS_USBHS2                     TRUE
#endif
#define CH32_USBHS2_BASE                    USBHS2_BASE
/** @} */

#endif /* CH32_REGISTRY_H */

/** @} */
