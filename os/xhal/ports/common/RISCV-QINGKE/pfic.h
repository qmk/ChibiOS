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
 * @file    RISCV-QINGKE/pfic.h
 * @brief   QingKe PFIC support macros and structures.
 *
 * @addtogroup RISCV_QINGKE_PFIC
 * @{
 */

#ifndef PFIC_H
#define PFIC_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @brief   Number of interrupt priority levels.
 * @note    Zero is the most urgent level.
 */
#define PFIC_PRIORITY_LEVELS            (1U << RISCV_PFIC_PRIORITY_BITS)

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
 * @brief   Priority level to priority register value conversion macro.
 */
#define PFIC_PRIORITY_MASK(prio)        RISCV_QINGKE_PRIORITY_BYTE(prio)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  void pficEnableVector(uint32_t n, uint32_t prio);
  void pficDisableVector(uint32_t n);
  void pficClearPending(uint32_t n);
  void pficSetPending(uint32_t n);
#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE
  void pficEnableFastVector(uint32_t channel, uint32_t n, uint32_t prio,
                            void (*handler)(void));
  void pficDisableFastVector(uint32_t channel, uint32_t n);
#endif
#ifdef __cplusplus
}
#endif

#endif /* PFIC_H */

/** @} */
