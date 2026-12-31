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
 * @file    CH32X035/hal_lld.h
 * @brief   CH32X035 HAL subsystem low level driver header.
 * @pre     One of the following macros must be defined in the @p board.h
 *          file:
 *          - CH32X035C8, CH32X035D8, CH32X035F7, CH32X035F8, CH32X035G8,
 *            CH32X035R8, CH32X033F8.
 *          .
 *
 * @addtogroup HAL
 * @{
 */

#ifndef HAL_LLD_H
#define HAL_LLD_H

#include "ch32x035.h"
#include "ch32_registry.h"

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    Platform identification
 * @{
 */
#if defined(CH32X035C8) || defined(__DOXYGEN__)
#define PLATFORM_NAME           "CH32X035C8"

#elif defined(CH32X035D8)
#define PLATFORM_NAME           "CH32X035D8"

#elif defined(CH32X035F7)
#define PLATFORM_NAME           "CH32X035F7"

#elif defined(CH32X035F8)
#define PLATFORM_NAME           "CH32X035F8"

#elif defined(CH32X035G8)
#define PLATFORM_NAME           "CH32X035G8"

#elif defined(CH32X035R8)
#define PLATFORM_NAME           "CH32X035R8"

#elif defined(CH32X033F8)
#define PLATFORM_NAME           "CH32X033F8"

#else
#error "CH32X035 device not specified"
#endif
/** @} */

/**
 * @name    Internal clock sources
 * @note    The HSI is the only system clock source of this device, there is
 *          no external oscillator and no PLL.
 * @{
 */
#define CH32_HSICLK             48000000U   /**< High speed internal clock. */
/** @} */

/**
 * @name    Absolute maximum ratings
 * @{
 */
#define CH32_SYSCLK_MAX         48000000U   /**< Maximum system clock.      */
/** @} */

/**
 * @name    Flash wait states thresholds
 * @{
 */
#define CH32_0WS_THRESHOLD      12000000U
#define CH32_1WS_THRESHOLD      24000000U
/** @} */

/**
 * @name    Configuration options values
 * @note    The HB prescaler field has two codes for some of the ratios, the
 *          ones of the reference manual table are used.
 * @{
 */
#define CH32_HPRE_DIV1          (0U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV2          (1U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV3          (2U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV4          (3U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV5          (4U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV6          (5U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV7          (6U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV8          (7U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV16         (11U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV32         (12U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV64         (13U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV128        (14U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV256        (15U << RCC_CFGR0_HPRE_Pos)
/** @} */

/**
 * @name    Clock points
 * @{
 */
#define CLK_SYSCLK              0U
#define CLK_HSI                 1U
#define CLK_HCLK                2U
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   Keeps the clock tree and flash timing set by earlier code.
 * @details Still call @p ch32_clock_init() from the board hook to start
 *          SysTick. The configured clocks must match the running clocks
 *          for tick intervals, timeouts and baud rates to be correct.
 */
#if !defined(CH32_NO_INIT) || defined(__DOXYGEN__)
#define CH32_NO_INIT                        FALSE
#endif

/**
 * @brief   HB prescaler value.
 * @note    The default is the full speed of the HSI, 48MHz.
 */
#if !defined(CH32_HPRE) || defined(__DOXYGEN__)
#define CH32_HPRE                           CH32_HPRE_DIV1
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*
 * Configuration-related checks.
 */
#if !defined(__CH32X035_XMCUCONF__)
#error "Using a wrong xmcuconf.h file, __CH32X035_XMCUCONF__ not defined"
#endif

/**
 * @brief   System clock frequency.
 */
#define CH32_SYSCLK                         CH32_HSICLK

/**
 * @brief   HB frequency.
 */
#if (CH32_HPRE == CH32_HPRE_DIV1) || defined(__DOXYGEN__)
#define CH32_HCLK                           (CH32_SYSCLK / 1U)
#elif CH32_HPRE == CH32_HPRE_DIV2
#define CH32_HCLK                           (CH32_SYSCLK / 2U)
#elif CH32_HPRE == CH32_HPRE_DIV3
#define CH32_HCLK                           (CH32_SYSCLK / 3U)
#elif CH32_HPRE == CH32_HPRE_DIV4
#define CH32_HCLK                           (CH32_SYSCLK / 4U)
#elif CH32_HPRE == CH32_HPRE_DIV5
#define CH32_HCLK                           (CH32_SYSCLK / 5U)
#elif CH32_HPRE == CH32_HPRE_DIV6
#define CH32_HCLK                           (CH32_SYSCLK / 6U)
#elif CH32_HPRE == CH32_HPRE_DIV7
#define CH32_HCLK                           (CH32_SYSCLK / 7U)
#elif CH32_HPRE == CH32_HPRE_DIV8
#define CH32_HCLK                           (CH32_SYSCLK / 8U)
#elif CH32_HPRE == CH32_HPRE_DIV16
#define CH32_HCLK                           (CH32_SYSCLK / 16U)
#elif CH32_HPRE == CH32_HPRE_DIV32
#define CH32_HCLK                           (CH32_SYSCLK / 32U)
#elif CH32_HPRE == CH32_HPRE_DIV64
#define CH32_HCLK                           (CH32_SYSCLK / 64U)
#elif CH32_HPRE == CH32_HPRE_DIV128
#define CH32_HCLK                           (CH32_SYSCLK / 128U)
#elif CH32_HPRE == CH32_HPRE_DIV256
#define CH32_HCLK                           (CH32_SYSCLK / 256U)
#else
#error "invalid CH32_HPRE value specified"
#endif

/**
 * @brief   Flash settings.
 * @note    The field value 2 selects three wait states.
 */
#if (CH32_HCLK <= CH32_0WS_THRESHOLD) || defined(__DOXYGEN__)
#define CH32_FLASHBITS                      0U
#elif CH32_HCLK <= CH32_1WS_THRESHOLD
#define CH32_FLASHBITS                      1U
#else
#define CH32_FLASHBITS                      2U
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Counter type for safety timeouts.
 */
typedef uint32_t halcnt_t;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @name    Safety module counter support
 * @note    The counter is the low word of the core SysTick, free running on
 *          the HB clock. It is also the realtime counter of the kernel port.
 * @note    The frequency reported is the configured one. While the clock
 *          tree is being set up the counter runs at another speed, timeouts
 *          taken in that phase are scaled by the clock setup code.
 * @{
 */
/**
 * @brief   Returns the counter frequency in Hz.
 */
#define HAL_LLD_GET_CNT_FREQUENCY()         CH32_HCLK

/**
 * @brief   Returns the current counter value.
 */
#define HAL_LLD_GET_CNT_VALUE()                                             \
  ((halcnt_t)QINGKE_STK(QINGKE_STK_CNT))
/** @} */

/**
 * @brief   Returns the frequency of a clock point in Hz.
 * @note    Static implementation, the clock tree is fixed at compile time.
 *
 * @param[in] clkpt     clock point to be returned
 * @return              The clock point frequency in Hz or zero if the
 *                      frequency is unknown.
 *
 * @notapi
 */
#define hal_lld_get_clock_point(clkpt)                                      \
  ((clkpt) == CLK_SYSCLK   ? CH32_SYSCLK    :                               \
   (clkpt) == CLK_HSI      ? CH32_HSICLK    :                               \
   (clkpt) == CLK_HCLK     ? CH32_HCLK      :                               \
   0U)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

/* Various helpers.*/
#include "cache.h"
#include "pfic.h"
#include "ch32_isr.h"
#include "ch32_rcc.h"
#include "ch32_dma.h"

#ifdef __cplusplus
extern "C" {
#endif
  void hal_lld_init(void);
  void ch32_clock_init(void);
#ifdef __cplusplus
}
#endif

#endif /* HAL_LLD_H */

/** @} */
