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
 * @file    CH572/hal_lld.h
 * @brief   CH572 HAL subsystem low level driver header.
 * @pre     Select CH572D or CH570D and define CH5_HSECLK in board.h.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef HAL_LLD_H
#define HAL_LLD_H

#include "ch572.h"
#include "ch5_registry.h"

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    Platform identification
 * @{
 */
#if defined(CH570D)
#define PLATFORM_NAME           "CH570D"
#else
#define PLATFORM_NAME           "CH572D"
#endif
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
 * @details Supported values are 6400000U (HSE / 5, the reset clock),
 *          16000000U (HSE / 2), 60000000U (PLL / 10) and 100000000U
 *          (PLL / 6).
 * @note    The default is 6400000U.
 */
#if !defined(CH5_SYSCLK) || defined(__DOXYGEN__)
#define CH5_SYSCLK              6400000U
#endif

/**
 * @brief   Platform default of the UARTv1 @p CH5_SIO_COMPACT_FROM setting.
 * @note    The default is 60000000U, SRAM is scarce and at the PLL clocks
 *          only the FIFO read and the interrupt service need it.
 */
#if !defined(CH5_SIO_COMPACT_FROM) || defined(__DOXYGEN__)
#define CH5_SIO_COMPACT_FROM    60000000U
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*
 * Configuration-related checks.
 */
#if !defined(__CH572_XMCUCONF__)
#error "CH572 requires its own xmcuconf.h"
#endif

#if !defined(CH5_HSECLK) || (CH5_HSECLK != 32000000U)
#error "CH572 requires a 32MHz crystal"
#endif

/* CH572 clock profiles. Both sources are powered at reset. Only expose
   profiles with a known flash access timing and an exact system tick.*/

/**
 * @brief   PLL output clock frequency.
 */
#define CH5_PLLCLK              600000000U

/**
 * @name    Clock selection and flash timing
 * @{
 */
#if (CH5_SYSCLK == 6400000U) || defined(__DOXYGEN__)
#define CH5_CLK_SELECT          5U
#define CH5_FLASH_TIMING        2U
#elif CH5_SYSCLK == 16000000U
#define CH5_CLK_SELECT          2U
#define CH5_FLASH_TIMING        2U
#elif (CH5_SYSCLK == 100000000U) || (CH5_SYSCLK == 60000000U)
#define CH5_CLK_SELECT          (CH5_CLK_PLL_SEL | (CH5_PLLCLK / CH5_SYSCLK))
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
