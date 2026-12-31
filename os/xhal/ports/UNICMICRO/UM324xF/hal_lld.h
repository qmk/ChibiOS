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
 * @file    UM324xF/hal_lld.h
 * @brief   UM324xF HAL subsystem low level driver header.
 * @pre     This module requires the following macros to be defined in the
 *          @p board.h file:
 *          - @p UM3241F or @p UM3247F.
 *          - @p UM32_XTHCLK (external crystal frequency in Hz).
 *          .
 *
 * @addtogroup HAL
 * @{
 */

#ifndef HAL_LLD_H
#define HAL_LLD_H

#include "um32_registry.h"

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    Platform identification
 * @{
 */
#if defined(UM3247F) || defined(__DOXYGEN__)
#define PLATFORM_NAME                       "UM3247F Cortex-M4F"

#elif defined(UM3241F)
#define PLATFORM_NAME                       "UM3241F Cortex-M4F"

#else
#error "UM324xF device not specified"
#endif
/** @} */

/**
 * @name    Internal clock sources
 * @{
 */
#define UM32_RCHCLK                         24000000U
#define UM32_RCLCLK                         32000U
/** @} */

/**
 * @name    RCM_CFGR0 bus prescaler bit encodings
 * @{
 */
#define UM32_HPRE_DIV1                      0x00000000U
#define UM32_HPRE_DIV2                      RCM_CFGR0_AHB_DIV_3
#define UM32_HPRE_DIV4                      (RCM_CFGR0_AHB_DIV_3 |          \
                                             RCM_CFGR0_AHB_DIV_0)
#define UM32_HPRE_DIV8                      (RCM_CFGR0_AHB_DIV_3 |          \
                                             RCM_CFGR0_AHB_DIV_1)
#define UM32_HPRE_DIV16                     (RCM_CFGR0_AHB_DIV_3 |          \
                                             RCM_CFGR0_AHB_DIV_1 |          \
                                             RCM_CFGR0_AHB_DIV_0)

#define UM32_PPRE0_DIV1                     0x00000000U
#define UM32_PPRE0_DIV2                     RCM_CFGR0_APB0_DIV_3
#define UM32_PPRE0_DIV4                     (RCM_CFGR0_APB0_DIV_3 |         \
                                             RCM_CFGR0_APB0_DIV_0)
#define UM32_PPRE0_DIV8                     (RCM_CFGR0_APB0_DIV_3 |         \
                                             RCM_CFGR0_APB0_DIV_1)

#define UM32_PPRE1_DIV1                     0x00000000U
#define UM32_PPRE1_DIV2                     RCM_CFGR0_APB1_DIV_3
#define UM32_PPRE1_DIV4                     (RCM_CFGR0_APB1_DIV_3 |         \
                                             RCM_CFGR0_APB1_DIV_0)
#define UM32_PPRE1_DIV8                     (RCM_CFGR0_APB1_DIV_3 |         \
                                             RCM_CFGR0_APB1_DIV_1)

#define UM32_PPRE2_DIV1                     0x00000000U
#define UM32_PPRE2_DIV2                     RCM_CFGR0_APB2_DIV_3
#define UM32_PPRE2_DIV4                     (RCM_CFGR0_APB2_DIV_3 |         \
                                             RCM_CFGR0_APB2_DIV_0)
#define UM32_PPRE2_DIV8                     (RCM_CFGR0_APB2_DIV_3 |         \
                                             RCM_CFGR0_APB2_DIV_1)

#define UM32_PPRE3_DIV1                     0x00000000U
#define UM32_PPRE3_DIV2                     RCM_CFGR0_APB3_DIV_3
#define UM32_PPRE3_DIV4                     (RCM_CFGR0_APB3_DIV_3 |         \
                                             RCM_CFGR0_APB3_DIV_0)
#define UM32_PPRE3_DIV8                     (RCM_CFGR0_APB3_DIV_3 |         \
                                             RCM_CFGR0_APB3_DIV_1)
/** @} */

/**
 * @name    RCM_CFGR1 timer clock source bit encodings
 * @{
 */
#define UM32_TIM_CLK_SEL1_PCLK1             0x00000000U
#define UM32_TIM_CLK_SEL1_PLL0              RCM_CFGR1_TIM_CLK_SEL1

#define UM32_TIM_CLK_SEL2_PCLK2             0x00000000U
#define UM32_TIM_CLK_SEL2_PLL0              RCM_CFGR1_TIM_CLK_SEL2
/** @} */

/**
 * @name    Clock points
 * @{
 */
#define CLK_XTH                             0U
#define CLK_PLL0                            1U
#define CLK_SYSCLK                          2U
#define CLK_HCLK                            3U
#define CLK_PCLK0                           4U
#define CLK_PCLK1                           5U
#define CLK_PCLK2                           6U
#define CLK_PCLK3                           7U
#define CLK_USB                             8U
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   Disables the RCM/clock initialization in the HAL.
 * @note    RCM write protection (@p RCM->RCMPR) is still unlocked so that
 *          peripheral clock-gate and reset registers remain writable.
 */
#if !defined(UM32_NO_INIT) || defined(__DOXYGEN__)
#define UM32_NO_INIT                        FALSE
#endif

/**
 * @brief   Allows overclocking above the 288 MHz rated limit up to 336 MHz.
 * @note    Operation above the 288 MHz nominal datasheet specification is
 *          compile-tested only in this port and has not been validated on
 *          EVB hardware.
 */
#if !defined(UM32_ALLOW_OVERCLOCK) || defined(__DOXYGEN__)
#define UM32_ALLOW_OVERCLOCK                FALSE
#endif

/**
 * @brief   PLL0 reference divider (1..63).
 */
#if !defined(UM32_PLL0_DM) || defined(__DOXYGEN__)
#define UM32_PLL0_DM                        (UM32_XTHCLK / 1000000U)
#endif

/**
 * @brief   PLL0 feedback multiplier (1..1023).
 */
#if !defined(UM32_PLL0_DN) || defined(__DOXYGEN__)
#define UM32_PLL0_DN                        576U
#endif

/**
 * @brief   PLL0 post-divider (1..7).
 */
#if !defined(UM32_PLL0_DP) || defined(__DOXYGEN__)
#define UM32_PLL0_DP                        2U
#endif

/**
 * @brief   AHB clock prescaler.
 */
#if !defined(UM32_HPRE) || defined(__DOXYGEN__)
#define UM32_HPRE                           UM32_HPRE_DIV1
#endif

/**
 * @brief   APB0 clock prescaler.
 */
#if !defined(UM32_PPRE0) || defined(__DOXYGEN__)
#define UM32_PPRE0                          UM32_PPRE0_DIV2
#endif

/**
 * @brief   APB1 clock prescaler.
 */
#if !defined(UM32_PPRE1) || defined(__DOXYGEN__)
#define UM32_PPRE1                          UM32_PPRE1_DIV1
#endif

/**
 * @brief   APB2 clock prescaler.
 */
#if !defined(UM32_PPRE2) || defined(__DOXYGEN__)
#define UM32_PPRE2                          UM32_PPRE2_DIV1
#endif

/**
 * @brief   APB3 clock prescaler.
 */
#if !defined(UM32_PPRE3) || defined(__DOXYGEN__)
#define UM32_PPRE3                          UM32_PPRE3_DIV4
#endif

/**
 * @brief   APB1 timer group (TIM2..TIM5, TIM12..TIM14) clock source.
 */
#if !defined(UM32_TIM_CLK_SEL1) || defined(__DOXYGEN__)
#define UM32_TIM_CLK_SEL1                   UM32_TIM_CLK_SEL1_PCLK1
#endif

/**
 * @brief   APB2 timer group (TIM1, TIM8..TIM11) clock source.
 */
#if !defined(UM32_TIM_CLK_SEL2) || defined(__DOXYGEN__)
#define UM32_TIM_CLK_SEL2                   UM32_TIM_CLK_SEL2_PCLK2
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*
 * Configuration-related checks.
 */
#if !defined(__UM324XF_XMCUCONF__)
#error "Using a wrong xmcuconf.h file, __UM324XF_XMCUCONF__ not defined"
#endif

#if !defined(UM32_XTHCLK)
#error "UM32_XTHCLK not defined in board.h"
#endif

#if (UM32_XTHCLK < 1000000U) || (UM32_XTHCLK > 48000000U)
#error "UM32_XTHCLK outside acceptable range (1..48 MHz)"
#endif

#if (UM32_PLL0_DM < 1U) || (UM32_PLL0_DM > 63U)
#error "UM32_PLL0_DM outside acceptable range (1..63)"
#endif

#if (UM32_XTHCLK % UM32_PLL0_DM) != 0U
#error "UM32_XTHCLK is not an exact multiple of UM32_PLL0_DM"
#endif

#if (UM32_PLL0_DN < 1U) || (UM32_PLL0_DN > 1023U)
#error "UM32_PLL0_DN outside acceptable range (1..1023)"
#endif

#if (UM32_PLL0_DP < 1U) || (UM32_PLL0_DP > 7U)
#error "UM32_PLL0_DP outside acceptable range (1..7)"
#endif

/**
 * @brief   XTH crystal speed filter bits.
 */
#if (UM32_XTHCLK <= 4000000U) || defined(__DOXYGEN__)
#define UM32_XTH_SF                         0U
#elif UM32_XTHCLK <= 12000000U
#define UM32_XTH_SF                         RCM_CR0_XTH_SF_0
#elif UM32_XTHCLK <= 24000000U
#define UM32_XTH_SF                         RCM_CR0_XTH_SF_1
#else
#define UM32_XTH_SF                         RCM_CR0_XTH_SF
#endif

/**
 * @brief   PLL0 VCO frequency.
 */
#define UM32_PLL0VCOCLK                     ((UM32_XTHCLK / UM32_PLL0_DM) * \
                                             UM32_PLL0_DN)

#if (UM32_PLL0VCOCLK < 300000000U) || (UM32_PLL0VCOCLK > 600000000U)
#error "UM32_PLL0VCOCLK outside acceptable VCO range (300..600 MHz)"
#endif

#if (UM32_PLL0VCOCLK % UM32_PLL0_DP) != 0U
#error "UM32_PLL0VCOCLK is not an exact multiple of UM32_PLL0_DP"
#endif

/**
 * @brief   PLL0 output clock frequency.
 */
#define UM32_PLL0CLK                        (UM32_PLL0VCOCLK / UM32_PLL0_DP)

/**
 * @name    System and bus clock frequency limits
 * @{
 */
#if (UM32_ALLOW_OVERCLOCK == TRUE) || defined(__DOXYGEN__)
#define UM32_SYSCLK_MAX                     336000000U
#define UM32_HCLK_MAX                       336000000U
#define UM32_PCLK0_MAX                      168000000U
#define UM32_PCLK1_MAX                      336000000U
#define UM32_PCLK2_MAX                      336000000U
#define UM32_PCLK3_MAX                      84000000U
#else
#define UM32_SYSCLK_MAX                     288000000U
#define UM32_HCLK_MAX                       288000000U
#define UM32_PCLK0_MAX                      144000000U
#define UM32_PCLK1_MAX                      288000000U
#define UM32_PCLK2_MAX                      288000000U
#define UM32_PCLK3_MAX                      72000000U
#endif
/** @} */

/**
 * @brief   System clock frequency.
 */
#define UM32_SYSCLK                         UM32_PLL0CLK

#if UM32_SYSCLK > UM32_SYSCLK_MAX
#error "UM32_SYSCLK above maximum frequency"
#endif

/**
 * @brief   AHB frequency.
 */
#if (UM32_HPRE == UM32_HPRE_DIV1) || defined(__DOXYGEN__)
#define UM32_HCLK                           (UM32_SYSCLK / 1U)
#elif UM32_HPRE == UM32_HPRE_DIV2
#define UM32_HCLK                           (UM32_SYSCLK / 2U)
#elif UM32_HPRE == UM32_HPRE_DIV4
#define UM32_HCLK                           (UM32_SYSCLK / 4U)
#elif UM32_HPRE == UM32_HPRE_DIV8
#define UM32_HCLK                           (UM32_SYSCLK / 8U)
#elif UM32_HPRE == UM32_HPRE_DIV16
#define UM32_HCLK                           (UM32_SYSCLK / 16U)
#else
#error "invalid UM32_HPRE value specified"
#endif

#if UM32_HCLK > UM32_HCLK_MAX
#error "UM32_HCLK above maximum frequency"
#endif

/**
 * @brief   APB0 frequency.
 */
#if (UM32_PPRE0 == UM32_PPRE0_DIV1) || defined(__DOXYGEN__)
#define UM32_PCLK0                          (UM32_HCLK / 1U)
#elif UM32_PPRE0 == UM32_PPRE0_DIV2
#define UM32_PCLK0                          (UM32_HCLK / 2U)
#elif UM32_PPRE0 == UM32_PPRE0_DIV4
#define UM32_PCLK0                          (UM32_HCLK / 4U)
#elif UM32_PPRE0 == UM32_PPRE0_DIV8
#define UM32_PCLK0                          (UM32_HCLK / 8U)
#else
#error "invalid UM32_PPRE0 value specified"
#endif

#if UM32_PCLK0 > UM32_PCLK0_MAX
#error "UM32_PCLK0 above maximum frequency"
#endif

/**
 * @brief   APB1 frequency.
 */
#if (UM32_PPRE1 == UM32_PPRE1_DIV1) || defined(__DOXYGEN__)
#define UM32_PCLK1                          (UM32_HCLK / 1U)
#elif UM32_PPRE1 == UM32_PPRE1_DIV2
#define UM32_PCLK1                          (UM32_HCLK / 2U)
#elif UM32_PPRE1 == UM32_PPRE1_DIV4
#define UM32_PCLK1                          (UM32_HCLK / 4U)
#elif UM32_PPRE1 == UM32_PPRE1_DIV8
#define UM32_PCLK1                          (UM32_HCLK / 8U)
#else
#error "invalid UM32_PPRE1 value specified"
#endif

#if UM32_PCLK1 > UM32_PCLK1_MAX
#error "UM32_PCLK1 above maximum frequency"
#endif

/**
 * @brief   APB2 frequency.
 */
#if (UM32_PPRE2 == UM32_PPRE2_DIV1) || defined(__DOXYGEN__)
#define UM32_PCLK2                          (UM32_HCLK / 1U)
#elif UM32_PPRE2 == UM32_PPRE2_DIV2
#define UM32_PCLK2                          (UM32_HCLK / 2U)
#elif UM32_PPRE2 == UM32_PPRE2_DIV4
#define UM32_PCLK2                          (UM32_HCLK / 4U)
#elif UM32_PPRE2 == UM32_PPRE2_DIV8
#define UM32_PCLK2                          (UM32_HCLK / 8U)
#else
#error "invalid UM32_PPRE2 value specified"
#endif

#if UM32_PCLK2 > UM32_PCLK2_MAX
#error "UM32_PCLK2 above maximum frequency"
#endif

/**
 * @brief   APB3 frequency.
 */
#if (UM32_PPRE3 == UM32_PPRE3_DIV1) || defined(__DOXYGEN__)
#define UM32_PCLK3                          (UM32_HCLK / 1U)
#elif UM32_PPRE3 == UM32_PPRE3_DIV2
#define UM32_PCLK3                          (UM32_HCLK / 2U)
#elif UM32_PPRE3 == UM32_PPRE3_DIV4
#define UM32_PCLK3                          (UM32_HCLK / 4U)
#elif UM32_PPRE3 == UM32_PPRE3_DIV8
#define UM32_PCLK3                          (UM32_HCLK / 8U)
#else
#error "invalid UM32_PPRE3 value specified"
#endif

#if UM32_PCLK3 > UM32_PCLK3_MAX
#error "UM32_PCLK3 above maximum frequency"
#endif

/**
 * @brief   APB1 timer group (TIM2..TIM5, TIM12..TIM14) clock frequency.
 * @note    With @p TIM_CLK_SEL1 = 0 timers run directly at @p PCLK1 (no x2
 *          multiplier when @p APB1 is divided); with @p TIM_CLK_SEL1 = 1 they
 *          run at @p PLL0CLK. Basic timers TIM6 and TIM7 always use @p PCLK1.
 */
#if (UM32_TIM_CLK_SEL1 == UM32_TIM_CLK_SEL1_PCLK1) || defined(__DOXYGEN__)
#define UM32_TIMCLK1                        UM32_PCLK1
#elif UM32_TIM_CLK_SEL1 == UM32_TIM_CLK_SEL1_PLL0
#define UM32_TIMCLK1                        UM32_PLL0CLK
#else
#error "invalid UM32_TIM_CLK_SEL1 value specified"
#endif

/**
 * @brief   APB2 timer group (TIM1, TIM8..TIM11) clock frequency.
 * @note    With @p TIM_CLK_SEL2 = 0 timers run directly at @p PCLK2 (no x2
 *          multiplier when @p APB2 is divided); with @p TIM_CLK_SEL2 = 1 they
 *          run at @p PLL0CLK.
 */
#if (UM32_TIM_CLK_SEL2 == UM32_TIM_CLK_SEL2_PCLK2) || defined(__DOXYGEN__)
#define UM32_TIMCLK2                        UM32_PCLK2
#elif UM32_TIM_CLK_SEL2 == UM32_TIM_CLK_SEL2_PLL0
#define UM32_TIMCLK2                        UM32_PLL0CLK
#else
#error "invalid UM32_TIM_CLK_SEL2 value specified"
#endif

/**
 * @brief   USB/SDIO kernel clock divider and frequency.
 */
#define UM32_USB_DIV                        ((UM32_PLL0CLK + 24000000U) /   \
                                             48000000U)
#if (UM32_USB_DIV < 1U) || (UM32_USB_DIV > 8U)
#error "UM32_PLL0CLK cannot derive a valid USB/SDIO prescaler (1..8)"
#endif
#define UM32_USBCLK                         (UM32_PLL0CLK / UM32_USB_DIV)

/**
 * @brief   Flash wait states and EFC_TIME register value.
 */
#define UM32_FLASH_WS                       (UM32_HCLK / 50000000U)
#define UM32_EFC_TIME                       ((0xA5U << EFC_TIME_REGWE_Pos) | \
                                             (UM32_FLASH_WS <<               \
                                              EFC_TIME_RWAITCYC_Pos) |       \
                                             (((UM32_HCLK - 1U) /            \
                                               1000000U) <<                  \
                                              EFC_TIME_FREQ_Pos))

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Type of a timeout counter.
 */
typedef uint32_t halcnt_t;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Real time counter frequency exported to the safety module.
 */
#define HAL_LLD_GET_CNT_FREQUENCY()         SystemCoreClock

/**
 * @brief   Real time counter value exported to the safety module.
 */
#define HAL_LLD_GET_CNT_VALUE()             ((halcnt_t)(DWT->CYCCNT))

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
  ((clkpt) == CLK_XTH    ? UM32_XTHCLK :                                    \
   (clkpt) == CLK_PLL0   ? UM32_PLL0CLK :                                   \
   (clkpt) == CLK_SYSCLK ? UM32_SYSCLK :                                    \
   (clkpt) == CLK_HCLK   ? UM32_HCLK :                                      \
   (clkpt) == CLK_PCLK0  ? UM32_PCLK0 :                                     \
   (clkpt) == CLK_PCLK1  ? UM32_PCLK1 :                                     \
   (clkpt) == CLK_PCLK2  ? UM32_PCLK2 :                                     \
   (clkpt) == CLK_PCLK3  ? UM32_PCLK3 :                                     \
   (clkpt) == CLK_USB    ? UM32_USBCLK : 0U)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

/* Various helpers.*/
#include "nvic.h"
#include "cache.h"
#include "mpu_v7m.h"
#include "um32_isr.h"

#ifdef __cplusplus
extern "C" {
#endif
  void hal_lld_init(void);
  void um32_clock_init(void);
#ifdef __cplusplus
}
#endif

#endif /* HAL_LLD_H */

/** @} */
