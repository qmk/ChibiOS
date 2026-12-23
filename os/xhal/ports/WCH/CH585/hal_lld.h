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
 * @file    CH585/hal_lld.h
 * @brief   CH585 HAL subsystem low level driver header.
 * @pre     Define CH585M, CH5_HSECLK and CH5_HSE_CAP_PF in board.h.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef HAL_LLD_H
#define HAL_LLD_H

#include "ch585.h"
#include "ch5_registry.h"

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    Platform identification
 * @{
 */
#define PLATFORM_NAME           "CH585M"
/** @} */

/**
 * @name    Clock points
 * @{
 */
#define CLK_HSE                 0U
#define CLK_HCLK                1U
#define CLK_SYSCLK              2U
#define CLK_PLL                 3U
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   System clock frequency.
 * @details CH585M uses HSE as the reference for the 624 MHz PLL.
 *          The system divider sees half that clock. Select 78 MHz
 *          (divide by four) or 52 MHz (divide by six).
 */
#if !defined(CH5_SYSCLK) || defined(__DOXYGEN__)
#define CH5_SYSCLK              78000000U
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*
 * Configuration-related checks.
 */
#if !defined(__CH585_XMCUCONF__)
#error "CH585 requires its own xmcuconf.h"
#endif

#if !defined(CH5_HSECLK) || (CH5_HSECLK != 32000000U)
#error "CH585 requires a 32MHz crystal"
#endif

/**
 * @brief   Encoded R8_XT32M_TUNE oscillator load field.
 * @details The WCH HSECapTypeDef order wraps at 24 pF. Codes 0 to 7
 *          select 10 to 24 pF and codes 8 to 11 select 2 to 8 pF.
 */
#if !defined(CH5_HSE_CAP_PF)
#error "define CH5_HSE_CAP_PF in board.h"
#elif (CH5_HSE_CAP_PF < 2) || (CH5_HSE_CAP_PF > 24) || (CH5_HSE_CAP_PF & 1)
#error "CH5_HSE_CAP_PF must be an even number from 2 through 24"
#elif CH5_HSE_CAP_PF < 10
#define CH5_HSE_CAP_BITS        (((CH5_HSE_CAP_PF / 2U) + 7U) << 4)
#else
#define CH5_HSE_CAP_BITS        (((CH5_HSE_CAP_PF / 2U) - 5U) << 4)
#endif

/** @brief PLL frequency at the input to the system divider. */
#define CH5_PLLCLK              312000000U

/**
 * @name    Clock selection and flash timing
 * @{
 */
#if (CH5_SYSCLK == 78000000U) || (CH5_SYSCLK == 52000000U)
#define CH5_CLK_SELECT          (CH5_OSC_HSE | CH5_XROM_PLL | CH5_CLK_PLL_SEL | \
                                 (CH5_PLLCLK / CH5_SYSCLK))
#define CH5_FLASH_TIMING        1U
#else
#error "unsupported CH5_SYSCLK"
#endif
/** @} */

/**
 * @brief   HB clock frequency.
 */
#define CH5_HCLK                CH5_SYSCLK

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
 * @{
 */
/**
 * @brief   Returns the counter frequency in Hz.
 */
#define HAL_LLD_GET_CNT_FREQUENCY()         CH5_HCLK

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
  ((clkpt) == CLK_HSE ? CH5_HSECLK :                                        \
   (clkpt) == CLK_PLL ? CH5_PLLCLK :                                        \
   ((clkpt) == CLK_SYSCLK || (clkpt) == CLK_HCLK) ? CH5_HCLK : 0U)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

/* Various helpers.*/
#include "pfic.h"
#include "ch5_isr.h"

#ifdef __cplusplus
extern "C" {
#endif
  void hal_lld_init(void);
  void ch5_clock_init(void);
#ifdef __cplusplus
}
#endif

#endif /* HAL_LLD_H */

/** @} */
