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
 * @file    RISCV-QINGKE/hal_st_lld.h
 * @brief   QingKe SysTick ST Driver subsystem low level driver header.
 * @details The core SysTick runs free on the HB clock, the kernel port uses
 *          it as realtime counter. The system tick is generated with its
 *          compare register, which this driver moves forward by one period
 *          at each tick, so the counter is never reloaded.
 * @note    Only the periodic mode is implemented.
 *
 * @addtogroup ST
 * @{
 */

#ifndef HAL_ST_LLD_H
#define HAL_ST_LLD_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @brief   Number of supported alarms.
 */
#define ST_LLD_NUM_ALARMS                   1

/**
 * @brief   SysTick clock frequency.
 */
#define ST_LLD_CLOCK                        hal_lld_get_clock_point(CLK_HCLK)

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   SysTick interrupt priority level.
 * @note    The default is the most urgent level the kernel class has in
 *          the advanced mode: 2 with two priority bits, 4 with three. In
 *          the simplified mode every level is of the kernel class.
 */
#if !defined(QINGKE_ST_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define QINGKE_ST_IRQ_PRIORITY                                              \
  (RISCV_QINGKE_KERNEL_THRESHOLD >> (8 - RISCV_PFIC_PRIORITY_BITS))
#endif

/**
 * @brief   Shortest distance, in cycles, at which a compare value is
 *          certain to be seen by the counter.
 * @details The compare is an equality test on a running counter. A
 *          deadline closer than this to the counter, or already passed, is
 *          served immediately, up to this many cycles early, and the
 *          compare is moved to the following one: a tick served late
 *          serves all the ticks it has missed, the tick never stops for a
 *          full counter wrap.
 * @note    With a 32 bits SysTick an interrupt served late, after a debug
 *          halt with the counter running for example, serves the missed
 *          ticks modulo a counter wrap, 2^32 cycles, all of them in one
 *          interrupt: up to 2^32 divided by the tick period. With a 64
 *          bits SysTick, after 2^30 cycles, one tick is served and the
 *          missed ones are lost.
 */
#if !defined(QINGKE_ST_COMPARE_MARGIN) || defined(__DOXYGEN__)
#define QINGKE_ST_COMPARE_MARGIN            16U
#endif

/**
 * @brief   Shortest tick period accepted, in cycles.
 * @details The tick interrupt has to be served, kernel work included, in
 *          less than a period on average or the ticks pile up. The default
 *          leaves room for a kernel with all the debug options enabled.
 */
#if !defined(QINGKE_ST_MINIMUM_PERIOD) || defined(__DOXYGEN__)
#define QINGKE_ST_MINIMUM_PERIOD            4000U
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(QINGKE_ST_IRQ_PRIORITY)
#error "Invalid IRQ priority assigned to SysTick"
#endif

#if CH_CFG_ST_TIMEDELTA > 0
#error "tick-less mode not implemented by this ST driver"
#endif

#if CH_CFG_ST_FREQUENCY == 0
#error "CH_CFG_ST_FREQUENCY must be greater than zero"
#endif

#if (ST_LLD_CLOCK % CH_CFG_ST_FREQUENCY) != 0
#error "the selected ST frequency is not obtainable because integer rounding"
#endif

#if ((ST_LLD_CLOCK / CH_CFG_ST_FREQUENCY) <= (2U * QINGKE_ST_COMPARE_MARGIN)) || \
    ((ST_LLD_CLOCK / CH_CFG_ST_FREQUENCY) < QINGKE_ST_MINIMUM_PERIOD)
#error "the selected ST frequency is too high for the SysTick clock"
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  void st_lld_init(void);
  void st_lld_serve_interrupt(void);
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Driver inline functions.                                                  */
/*===========================================================================*/

#endif /* HAL_ST_LLD_H */

/** @} */
