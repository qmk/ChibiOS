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
 * @file    CH32V407/hal_lld.h
 * @brief   CH32V407 HAL subsystem low level driver header.
 * @pre     This module requires the following macros to be defined in the
 *          @p board.h file:
 *          - CH32_HSECLK, zero if there is no external oscillator.
 *          - CH32_HSE_BYPASS, optional, the external source is a clock
 *            signal and not a crystal.
 *          .
 *          One of the following macros must also be defined:
 *          - CH32V407KE, CH32V407RE, CH32V407VE, CH32V407WE.
 *          - CH32V467RE, CH32V467VE, CH32V467WE, with a PSRAM added.
 *          .
 *
 * @addtogroup HAL
 * @{
 */

#ifndef HAL_LLD_H
#define HAL_LLD_H

#include "ch32v407.h"
#include "ch32_registry.h"

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    Platform identification
 * @{
 */
#if defined(CH32V407KE) || defined(__DOXYGEN__)
#define PLATFORM_NAME           "CH32V407KE"

#elif defined(CH32V407RE)
#define PLATFORM_NAME           "CH32V407RE"

#elif defined(CH32V407VE)
#define PLATFORM_NAME           "CH32V407VE"

#elif defined(CH32V407WE)
#define PLATFORM_NAME           "CH32V407WE"

#elif defined(CH32V467RE)
#define PLATFORM_NAME           "CH32V467RE"

#elif defined(CH32V467VE)
#define PLATFORM_NAME           "CH32V467VE"

#elif defined(CH32V467WE)
#define PLATFORM_NAME           "CH32V467WE"

#else
#error "CH32V407 or CH32V467 device not specified"
#endif
/** @} */

/**
 * @name    Internal clock sources
 * @{
 */
#define CH32_HSICLK             20000000U   /**< High speed internal clock. */
#define CH32_LSICLK             40000U      /**< Low speed internal clock.  */
/** @} */

/**
 * @name    Absolute maximum ratings
 * @{
 */
#define CH32_SYSCLK_MAX         500000000U  /**< Maximum system clock.      */
#define CH32_HSECLK_MAX         32000000U   /**< Maximum HSE frequency.     */
#define CH32_HSECLK_MIN         5000000U    /**< Minimum HSE frequency.     */
#define CH32_PLLIN_MAX          32000000U   /**< Maximum PLL input.         */
#define CH32_PLLIN_MIN          5000000U    /**< Minimum PLL input.         */
#define CH32_PLLOUT_MAX         400000000U  /**< Maximum PLL output.        */
#define CH32_PLLOUT_MIN         100000000U  /**< Minimum PLL output.        */
#define CH32_I2SCLK_MAX         200000000U  /**< Maximum I2S unit clock, see
                                                 the note of
                                                 @p CH32_I2S2SRC.           */
/**
 * @brief   Maximum HB frequency.
 * @note    Limit at the default core voltage, which this module does not
 *          change.
 */
#define CH32_HCLK_MAX           200000000U
#define CH32_PCLK_MAX           200000000U  /**< Maximum PB1, PB2 clocks.   */
#define CH32_FLASHCLK_MAX       100000000U  /**< Maximum flash clock.       */
#define CH32_ADCCLK_MAX         30000000U   /**< Maximum ADC clock.         */
/** @} */

/**
 * @name    Configuration options values
 * @{
 */
#define CH32_SW_HSI             (0U << RCC_CFGR0_SW_Pos)    /**< From HSI.  */
#define CH32_SW_HSE             (1U << RCC_CFGR0_SW_Pos)    /**< From HSE.  */
#define CH32_SW_PLL             (2U << RCC_CFGR0_SW_Pos)    /**< From PLL.  */

#define CH32_PLLSRC_HSI         0U                  /**< PLL from HSI.      */
#define CH32_PLLSRC_HSE         RCC_CFGR0_PLLSRC    /**< PLL from HSE.      */

#define CH32_HPRE_DIV1          (0U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV2          (8U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV4          (9U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV8          (10U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV16         (11U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV64         (12U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV128        (13U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV256        (14U << RCC_CFGR0_HPRE_Pos)
#define CH32_HPRE_DIV512        (15U << RCC_CFGR0_HPRE_Pos)

#define CH32_PPRE1_DIV1         (0U << RCC_CFGR0_PPRE1_Pos)
#define CH32_PPRE1_DIV2         (4U << RCC_CFGR0_PPRE1_Pos)
#define CH32_PPRE1_DIV4         (5U << RCC_CFGR0_PPRE1_Pos)
#define CH32_PPRE1_DIV8         (6U << RCC_CFGR0_PPRE1_Pos)
#define CH32_PPRE1_DIV16        (7U << RCC_CFGR0_PPRE1_Pos)

#define CH32_PPRE2_DIV1         (0U << RCC_CFGR0_PPRE2_Pos)
#define CH32_PPRE2_DIV2         (4U << RCC_CFGR0_PPRE2_Pos)
#define CH32_PPRE2_DIV4         (5U << RCC_CFGR0_PPRE2_Pos)
#define CH32_PPRE2_DIV8         (6U << RCC_CFGR0_PPRE2_Pos)
#define CH32_PPRE2_DIV16        (7U << RCC_CFGR0_PPRE2_Pos)

#define CH32_USBHSPLLSRC_HSE    (0U << RCC_CFGR2_USBHSPLLSRC_Pos)
#define CH32_USBHSPLLSRC_HSI    (1U << RCC_CFGR2_USBHSPLLSRC_Pos)

#define CH32_I2SSRC_SYSCLK      0U                  /**< I2S from SYSCLK.   */
#define CH32_I2SSRC_USBHSPLL    1U                  /**< I2S from USBHS PLL
                                                         divided by 4.      */

#define CH32_RTCSEL_NOCLOCK     (0U << RCC_BDCTLR_RTCSEL_Pos)
#define CH32_RTCSEL_LSE         (1U << RCC_BDCTLR_RTCSEL_Pos)
#define CH32_RTCSEL_LSI         (2U << RCC_BDCTLR_RTCSEL_Pos)
#define CH32_RTCSEL_HSEDIV      (3U << RCC_BDCTLR_RTCSEL_Pos)
/** @} */

/**
 * @name    Clock points
 * @{
 */
#define CLK_SYSCLK              0U
#define CLK_HSI                 1U
#define CLK_HSE                 2U
#define CLK_PLL                 3U
#define CLK_HCLK                4U
#define CLK_PCLK1               5U
#define CLK_PCLK1TIM            6U
#define CLK_PCLK2               7U
#define CLK_PCLK2TIM            8U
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
 * @brief   Enables or disables the HSE clock source.
 */
#if !defined(CH32_HSE_ENABLED) || defined(__DOXYGEN__)
#define CH32_HSE_ENABLED                    TRUE
#endif

/**
 * @brief   Enables or disables the LSI clock source.
 */
#if !defined(CH32_LSI_ENABLED) || defined(__DOXYGEN__)
#define CH32_LSI_ENABLED                    TRUE
#endif

/**
 * @brief   Enables or disables the LSE clock source.
 */
#if !defined(CH32_LSE_ENABLED) || defined(__DOXYGEN__)
#define CH32_LSE_ENABLED                    FALSE
#endif

/**
 * @brief   RTC clock source selection.
 * @note    Another selection than the one found in the backup domain resets
 *          the whole domain, including the RTC and the backup registers.
 */
#if !defined(CH32_RTCSEL) || defined(__DOXYGEN__)
#define CH32_RTCSEL                         CH32_RTCSEL_NOCLOCK
#endif

/**
 * @brief   Main clock source selection.
 * @note    The PLL is started only if selected here. The USBHS and Ethernet
 *          PLLs are not supported as system clock sources.
 */
#if !defined(CH32_SW) || defined(__DOXYGEN__)
#define CH32_SW                             CH32_SW_PLL
#endif

/**
 * @brief   Clock source for the PLL.
 */
#if !defined(CH32_PLLSRC) || defined(__DOXYGEN__)
#define CH32_PLLSRC                         CH32_PLLSRC_HSE
#endif

/**
 * @brief   PLL multiplier value, in halves.
 * @details The multiplier has half steps, so the setting is twice the
 *          multiplier: 25 is x12.5, 32 is x16.
 * @note    The allowed values are the even ones in 16...24, all those in
 *          25...40, 42, and the multiples of four in 44...80.
 * @note    The default value is calculated for a 400MHz PLL output from a
 *          25MHz crystal.
 */
#if !defined(CH32_PLLMULX2_VALUE) || defined(__DOXYGEN__)
#define CH32_PLLMULX2_VALUE                 32
#endif

/**
 * @brief   Divider of the PLL output entering the system clock switch.
 * @note    The allowed range is 1...8.
 */
#if !defined(CH32_SYSPLLDIV_VALUE) || defined(__DOXYGEN__)
#define CH32_SYSPLLDIV_VALUE                1
#endif

/**
 * @brief   HB prescaler value.
 */
#if !defined(CH32_HPRE) || defined(__DOXYGEN__)
#define CH32_HPRE                           CH32_HPRE_DIV2
#endif

/**
 * @brief   PB1 prescaler value.
 */
#if !defined(CH32_PPRE1) || defined(__DOXYGEN__)
#define CH32_PPRE1                          CH32_PPRE1_DIV1
#endif

/**
 * @brief   PB2 prescaler value.
 */
#if !defined(CH32_PPRE2) || defined(__DOXYGEN__)
#define CH32_PPRE2                          CH32_PPRE2_DIV1
#endif

/**
 * @brief   Clock source of the USBHS PLL.
 * @note    The source frequency must be 20, 24, 25 or 32MHz, there is no
 *          divider in front of the PLL.
 * @note    The accuracy of the internal oscillator is not sufficient for
 *          USB operation.
 */
#if !defined(CH32_USBHSPLLSRC) || defined(__DOXYGEN__)
#define CH32_USBHSPLLSRC                    CH32_USBHSPLLSRC_HSE
#endif

/**
 * @brief   I2S2 clock source.
 * @note    The USBHS PLL is started by the I2S driver when selected here.
 * @note    SYSCLK can be selected up to @p CH32_I2SCLK_MAX. The limit is not
 *          in the datasheet, it is below what was measured on a device: with
 *          a unit clock of 350MHz a slave counts the CK periods twice, with
 *          400MHz a master also transmits wrong bits.
 */
#if !defined(CH32_I2S2SRC) || defined(__DOXYGEN__)
#define CH32_I2S2SRC                        CH32_I2SSRC_USBHSPLL
#endif

/**
 * @brief   I2S3 clock source.
 * @note    See @p CH32_I2S2SRC.
 */
#if !defined(CH32_I2S3SRC) || defined(__DOXYGEN__)
#define CH32_I2S3SRC                        CH32_I2SSRC_USBHSPLL
#endif

/**
 * @brief   Oscillators and PLL startup timeout in microseconds.
 * @note    The timeout is counted on a clock that can be slower than
 *          assumed while the clock tree is being set up, the real time can
 *          be longer, never shorter.
 */
#if !defined(CH32_CFG_OSCILLATORS_STARTUP_TIME) || defined(__DOXYGEN__)
#define CH32_CFG_OSCILLATORS_STARTUP_TIME   20000U
#endif

/**
 * @brief   Time allowed to the LSE to become stable, in microseconds.
 */
#if !defined(CH32_CFG_LSE_STARTUP_TIME) || defined(__DOXYGEN__)
#define CH32_CFG_LSE_STARTUP_TIME           5000000U
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*
 * Configuration-related checks.
 */
#if !defined(__CH32V407_XMCUCONF__)
#error "Using a wrong xmcuconf.h file, __CH32V407_XMCUCONF__ not defined"
#endif

#if !defined(CH32_HSECLK)
#error "CH32_HSECLK not defined in board.h"
#endif

/*
 * HSE related checks.
 */
#if CH32_HSE_ENABLED == TRUE
  #if CH32_HSECLK == 0
    #error "HSE frequency not defined"
  #elif (CH32_HSECLK < CH32_HSECLK_MIN) || (CH32_HSECLK > CH32_HSECLK_MAX)
    #error "CH32_HSECLK outside acceptable range (CH32_HSECLK_MIN...CH32_HSECLK_MAX)"
  #endif

#else /* CH32_HSE_ENABLED == FALSE */
  #if CH32_SW == CH32_SW_HSE
    #error "HSE not enabled, required by CH32_SW"
  #endif
  #if (CH32_SW == CH32_SW_PLL) && (CH32_PLLSRC == CH32_PLLSRC_HSE)
    #error "HSE not enabled, required by CH32_SW and CH32_PLLSRC"
  #endif
#endif /* CH32_HSE_ENABLED == FALSE */

/*
 * Low speed clocks related checks.
 */
#if CH32_LSE_ENABLED == TRUE
  #if !defined(CH32_LSECLK)
    #error "CH32_LSECLK not defined in board.h"
  #elif CH32_LSECLK == 0
    #error "LSE frequency not defined"
  #endif
#endif

/**
 * @brief   RTC clock frequency.
 */
#if (CH32_RTCSEL == CH32_RTCSEL_NOCLOCK) || defined(__DOXYGEN__)
#define CH32_RTCCLK                         0U
#elif CH32_RTCSEL == CH32_RTCSEL_LSE
  #if CH32_LSE_ENABLED == FALSE
    #error "LSE not enabled, required by CH32_RTCSEL"
  #endif
#define CH32_RTCCLK                         CH32_LSECLK
#elif CH32_RTCSEL == CH32_RTCSEL_LSI
  #if CH32_LSI_ENABLED == FALSE
    #error "LSI not enabled, required by CH32_RTCSEL"
  #endif
#define CH32_RTCCLK                         CH32_LSICLK
#elif CH32_RTCSEL == CH32_RTCSEL_HSEDIV
  #if CH32_HSE_ENABLED == FALSE
    #error "HSE not enabled, required by CH32_RTCSEL"
  #endif
#define CH32_RTCCLK                         (CH32_HSECLK / 128U)
#else
#error "invalid CH32_RTCSEL value specified"
#endif

/**
 * @brief   PLL activation flag.
 */
#if (CH32_SW == CH32_SW_PLL) || defined(__DOXYGEN__)
#define CH32_ACTIVATE_PLL                   TRUE
#else
#define CH32_ACTIVATE_PLL                   FALSE
#endif

/**
 * @brief   PLLMUL field.
 */
#if ((CH32_PLLMULX2_VALUE >= 16) && (CH32_PLLMULX2_VALUE <= 24) &&          \
     ((CH32_PLLMULX2_VALUE % 2) == 0)) || defined(__DOXYGEN__)
#define CH32_PLLMUL                                                         \
  ((uint32_t)((CH32_PLLMULX2_VALUE - 16) / 2) << RCC_CFGR0_PLLMUL_Pos)
#elif (CH32_PLLMULX2_VALUE >= 25) && (CH32_PLLMULX2_VALUE <= 40)
#define CH32_PLLMUL                                                         \
  ((uint32_t)(CH32_PLLMULX2_VALUE - 20) << RCC_CFGR0_PLLMUL_Pos)
#elif CH32_PLLMULX2_VALUE == 42
#define CH32_PLLMUL                         (21U << RCC_CFGR0_PLLMUL_Pos)
#elif (CH32_PLLMULX2_VALUE >= 44) && (CH32_PLLMULX2_VALUE <= 80) &&         \
      ((CH32_PLLMULX2_VALUE % 4) == 0)
#define CH32_PLLMUL                                                         \
  ((uint32_t)((CH32_PLLMULX2_VALUE / 4) + 11) << RCC_CFGR0_PLLMUL_Pos)
#else
#error "invalid CH32_PLLMULX2_VALUE value specified"
#endif

/**
 * @brief   SYSPLLDIV field.
 */
#if ((CH32_SYSPLLDIV_VALUE >= 1) && (CH32_SYSPLLDIV_VALUE <= 8)) ||         \
    defined(__DOXYGEN__)
#define CH32_SYSPLLDIV                                                      \
  ((uint32_t)(CH32_SYSPLLDIV_VALUE - 1) << RCC_CFGR2_SYSPLLDIV_Pos)
#else
#error "invalid CH32_SYSPLLDIV_VALUE value specified"
#endif

/**
 * @brief   PLL input clock frequency.
 */
#if (CH32_PLLSRC == CH32_PLLSRC_HSE) || defined(__DOXYGEN__)
#define CH32_PLLCLKIN                       CH32_HSECLK
#elif CH32_PLLSRC == CH32_PLLSRC_HSI
#define CH32_PLLCLKIN                       CH32_HSICLK
#else
#error "invalid CH32_PLLSRC value specified"
#endif

/**
 * @brief   PLL output clock frequency.
 * @note    Multiplied before being halved, the largest product of an
 *          accepted input clock fits in 32 bits.
 */
#define CH32_PLLCLKOUT                                                      \
  ((CH32_PLLCLKIN * CH32_PLLMULX2_VALUE) / 2U)

#if CH32_ACTIVATE_PLL == TRUE
  #if (CH32_PLLCLKIN < CH32_PLLIN_MIN) || (CH32_PLLCLKIN > CH32_PLLIN_MAX)
    #error "CH32_PLLCLKIN outside acceptable range (CH32_PLLIN_MIN...CH32_PLLIN_MAX)"
  #endif
  #if (CH32_PLLCLKOUT < CH32_PLLOUT_MIN) || (CH32_PLLCLKOUT > CH32_PLLOUT_MAX)
    #error "CH32_PLLCLKOUT outside acceptable range (CH32_PLLOUT_MIN...CH32_PLLOUT_MAX)"
  #endif
#endif

/**
 * @brief   System clock source.
 */
#if (CH32_SW == CH32_SW_PLL) || defined(__DOXYGEN__)
#define CH32_SYSCLK                                                         \
  (CH32_PLLCLKOUT / CH32_SYSPLLDIV_VALUE)
#elif CH32_SW == CH32_SW_HSI
#define CH32_SYSCLK                         CH32_HSICLK
#elif CH32_SW == CH32_SW_HSE
#define CH32_SYSCLK                         CH32_HSECLK
#else
#error "invalid CH32_SW value specified"
#endif

#if CH32_SYSCLK > CH32_SYSCLK_MAX
#error "CH32_SYSCLK above maximum rated frequency (CH32_SYSCLK_MAX)"
#endif

/**
 * @brief   HB frequency.
 */
#if (CH32_HPRE == CH32_HPRE_DIV1) || defined(__DOXYGEN__)
#define CH32_HCLK                           (CH32_SYSCLK / 1U)
#elif CH32_HPRE == CH32_HPRE_DIV2
#define CH32_HCLK                           (CH32_SYSCLK / 2U)
#elif CH32_HPRE == CH32_HPRE_DIV4
#define CH32_HCLK                           (CH32_SYSCLK / 4U)
#elif CH32_HPRE == CH32_HPRE_DIV8
#define CH32_HCLK                           (CH32_SYSCLK / 8U)
#elif CH32_HPRE == CH32_HPRE_DIV16
#define CH32_HCLK                           (CH32_SYSCLK / 16U)
#elif CH32_HPRE == CH32_HPRE_DIV64
#define CH32_HCLK                           (CH32_SYSCLK / 64U)
#elif CH32_HPRE == CH32_HPRE_DIV128
#define CH32_HCLK                           (CH32_SYSCLK / 128U)
#elif CH32_HPRE == CH32_HPRE_DIV256
#define CH32_HCLK                           (CH32_SYSCLK / 256U)
#elif CH32_HPRE == CH32_HPRE_DIV512
#define CH32_HCLK                           (CH32_SYSCLK / 512U)
#else
#error "invalid CH32_HPRE value specified"
#endif

#if CH32_HCLK > CH32_HCLK_MAX
#error "CH32_HCLK above maximum rated frequency (CH32_HCLK_MAX)"
#endif

/**
 * @brief   PB1 frequency and the multiplier applied to its timers clock.
 */
#if (CH32_PPRE1 == CH32_PPRE1_DIV1) || defined(__DOXYGEN__)
#define CH32_PCLK1                          (CH32_HCLK / 1U)
#define CH32_TIMCLK1                        (CH32_PCLK1 * 1U)
#elif CH32_PPRE1 == CH32_PPRE1_DIV2
#define CH32_PCLK1                          (CH32_HCLK / 2U)
#define CH32_TIMCLK1                        (CH32_PCLK1 * 2U)
#elif CH32_PPRE1 == CH32_PPRE1_DIV4
#define CH32_PCLK1                          (CH32_HCLK / 4U)
#define CH32_TIMCLK1                        (CH32_PCLK1 * 2U)
#elif CH32_PPRE1 == CH32_PPRE1_DIV8
#define CH32_PCLK1                          (CH32_HCLK / 8U)
#define CH32_TIMCLK1                        (CH32_PCLK1 * 2U)
#elif CH32_PPRE1 == CH32_PPRE1_DIV16
#define CH32_PCLK1                          (CH32_HCLK / 16U)
#define CH32_TIMCLK1                        (CH32_PCLK1 * 2U)
#else
#error "invalid CH32_PPRE1 value specified"
#endif

#if CH32_PCLK1 > CH32_PCLK_MAX
#error "CH32_PCLK1 exceeding maximum frequency (CH32_PCLK_MAX)"
#endif

/**
 * @brief   PB2 frequency and the multiplier applied to its timers clock.
 */
#if (CH32_PPRE2 == CH32_PPRE2_DIV1) || defined(__DOXYGEN__)
#define CH32_PCLK2                          (CH32_HCLK / 1U)
#define CH32_TIMCLK2                        (CH32_PCLK2 * 1U)
#elif CH32_PPRE2 == CH32_PPRE2_DIV2
#define CH32_PCLK2                          (CH32_HCLK / 2U)
#define CH32_TIMCLK2                        (CH32_PCLK2 * 2U)
#elif CH32_PPRE2 == CH32_PPRE2_DIV4
#define CH32_PCLK2                          (CH32_HCLK / 4U)
#define CH32_TIMCLK2                        (CH32_PCLK2 * 2U)
#elif CH32_PPRE2 == CH32_PPRE2_DIV8
#define CH32_PCLK2                          (CH32_HCLK / 8U)
#define CH32_TIMCLK2                        (CH32_PCLK2 * 2U)
#elif CH32_PPRE2 == CH32_PPRE2_DIV16
#define CH32_PCLK2                          (CH32_HCLK / 16U)
#define CH32_TIMCLK2                        (CH32_PCLK2 * 2U)
#else
#error "invalid CH32_PPRE2 value specified"
#endif

#if CH32_PCLK2 > CH32_PCLK_MAX
#error "CH32_PCLK2 exceeding maximum frequency (CH32_PCLK_MAX)"
#endif

/**
 * @brief   Flash clock divider, SCKMOD field.
 * @note    There are no wait states to program, the flash clock is derived
 *          from HCLK.
 */
#if (CH32_HCLK <= CH32_FLASHCLK_MAX) || defined(__DOXYGEN__)
#define CH32_FLASHBITS                      (0U << FLASH_CTLR_SCKMOD_Pos)
#else
#define CH32_FLASHBITS                      (1U << FLASH_CTLR_SCKMOD_Pos)
#endif

/**
 * @brief   USBHS PLL reference frequency.
 */
#if (CH32_USBHSPLLSRC == CH32_USBHSPLLSRC_HSE) || defined(__DOXYGEN__)
#define CH32_USBHSPLLCLKIN                  CH32_HSECLK
#elif CH32_USBHSPLLSRC == CH32_USBHSPLLSRC_HSI
#define CH32_USBHSPLLCLKIN                  CH32_HSICLK
#else
#error "invalid CH32_USBHSPLLSRC value specified"
#endif

/**
 * @brief   USBHS PLL reference selection field.
 * @note    Zero when the reference is not one of the supported frequencies,
 *          together with @p CH32_USBHSPLL_AVAILABLE set to @p FALSE: the
 *          error is raised by the drivers that need the PLL.
 */
#if (CH32_USBHSPLLCLKIN == 25000000U) || defined(__DOXYGEN__)
#define CH32_USBHSPLLCLK                    (0U << RCC_CFGR2_USBHSPLLCLK_Pos)
#define CH32_USBHSPLL_AVAILABLE             TRUE
#elif CH32_USBHSPLLCLKIN == 20000000U
#define CH32_USBHSPLLCLK                    (1U << RCC_CFGR2_USBHSPLLCLK_Pos)
#define CH32_USBHSPLL_AVAILABLE             TRUE
#elif CH32_USBHSPLLCLKIN == 24000000U
#define CH32_USBHSPLLCLK                    (2U << RCC_CFGR2_USBHSPLLCLK_Pos)
#define CH32_USBHSPLL_AVAILABLE             TRUE
#elif CH32_USBHSPLLCLKIN == 32000000U
#define CH32_USBHSPLLCLK                    (3U << RCC_CFGR2_USBHSPLLCLK_Pos)
#define CH32_USBHSPLL_AVAILABLE             TRUE
#else
#define CH32_USBHSPLLCLK                    0U
#define CH32_USBHSPLL_AVAILABLE             FALSE
#endif

/**
 * @brief   I2S clock frequency from the USBHS PLL, zero if not available.
 */
#if (CH32_USBHSPLL_AVAILABLE == TRUE) || defined(__DOXYGEN__)
#define CH32_I2SPLLCLK                      (480000000U / 4U)
#else
#define CH32_I2SPLLCLK                      0U
#endif

/**
 * @brief   I2S2 clock frequency.
 */
#if (CH32_I2S2SRC == CH32_I2SSRC_SYSCLK) || defined(__DOXYGEN__)
#define CH32_I2S2CLK                        CH32_SYSCLK
#elif CH32_I2S2SRC == CH32_I2SSRC_USBHSPLL
#define CH32_I2S2CLK                        CH32_I2SPLLCLK
#else
#error "invalid CH32_I2S2SRC value specified"
#endif

/**
 * @brief   I2S3 clock frequency.
 */
#if (CH32_I2S3SRC == CH32_I2SSRC_SYSCLK) || defined(__DOXYGEN__)
#define CH32_I2S3CLK                        CH32_SYSCLK
#elif CH32_I2S3SRC == CH32_I2SSRC_USBHSPLL
#define CH32_I2S3CLK                        CH32_I2SPLLCLK
#else
#error "invalid CH32_I2S3SRC value specified"
#endif

/**
 * @brief   ETH PLL availability.
 * @note    The PLL multiplies the HSE clock by 20 and the PHY requires an HSE
 *          clock of 25MHz. The error is raised by the driver that needs the
 *          PLL.
 */
#if ((CH32_HSE_ENABLED == TRUE) && (CH32_HSECLK == 25000000U)) ||           \
    defined(__DOXYGEN__)
#define CH32_ETHPLL_AVAILABLE               TRUE
#else
#define CH32_ETHPLL_AVAILABLE               FALSE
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
 * @note    The counter is the core SysTick, free running on the HB clock. It
 *          is also the realtime counter of the kernel port.
 * @note    The frequency reported is the configured one. While the clock
 *          tree is being set up the counter runs slower than that, timeouts
 *          taken in that phase are longer than specified.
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

/* Sources that the clock initialization leaves off have no frequency. When
   the initialization is not performed by the HAL the settings describe a
   clock tree set up by someone else and are reported as they are.*/
#if (CH32_HSE_ENABLED == TRUE) || (CH32_NO_INIT == TRUE)
#define CH32_HSE_CLOCK_POINT                CH32_HSECLK
#else
#define CH32_HSE_CLOCK_POINT                0U
#endif
#if (CH32_ACTIVATE_PLL == TRUE) || (CH32_NO_INIT == TRUE)
#define CH32_PLL_CLOCK_POINT                CH32_PLLCLKOUT
#else
#define CH32_PLL_CLOCK_POINT                0U
#endif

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
   (clkpt) == CLK_HSE      ? CH32_HSE_CLOCK_POINT :                         \
   (clkpt) == CLK_PLL      ? CH32_PLL_CLOCK_POINT :                         \
   (clkpt) == CLK_HCLK     ? CH32_HCLK      :                               \
   (clkpt) == CLK_PCLK1    ? CH32_PCLK1     :                               \
   (clkpt) == CLK_PCLK1TIM ? CH32_TIMCLK1   :                               \
   (clkpt) == CLK_PCLK2    ? CH32_PCLK2     :                               \
   (clkpt) == CLK_PCLK2TIM ? CH32_TIMCLK2   :                               \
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
#include "ch32_tim.h"
#include "ch32_psram.h"

#ifdef __cplusplus
extern "C" {
#endif
  void hal_lld_init(void);
  void ch32_clock_init(void);
  bool ch32_usbhs_pll_enable(void);
  void ch32_usbhs_pll_disable(void);
  bool ch32_eth_pll_enable(void);
  void ch32_eth_pll_disable(void);
  bool ch32_i2s_clock_enable(unsigned unit);
  void ch32_i2s_clock_disable(unsigned unit);
#ifdef __cplusplus
}
#endif

#endif /* HAL_LLD_H */

/** @} */
