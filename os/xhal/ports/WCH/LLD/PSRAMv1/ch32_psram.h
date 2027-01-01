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
 * @file    PSRAMv1/ch32_psram.h
 * @brief   PSRAM controller driver header.
 * @details The memory is on a second die in the package of the CH32V467,
 *          mapped at @p CH32_PSRAM_MEMORY_BASE. It is not used by the linker
 *          scripts. The application can give it to a memory manager, for
 *          example with @p chHeapObjectInit().
 *
 * @addtogroup HAL
 * @{
 */

#ifndef CH32_PSRAM_H
#define CH32_PSRAM_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   Enables the PSRAM.
 * @details If set to @p TRUE the memory is started by the clocks
 *          initialization, it is usable from there on.
 */
#if !defined(CH32_PSRAM_ENABLED) || defined(__DOXYGEN__)
#define CH32_PSRAM_ENABLED                  FALSE
#endif

/**
 * @brief   Maximum clock of the PSRAM.
 * @details It depends on the lot: 200MHz if the fourth last character of
 *          the lot number is an M, 300MHz if it is a T.
 */
#if !defined(CH32_PSRAMCLK_MAX) || defined(__DOXYGEN__)
#define CH32_PSRAMCLK_MAX                   200000000U
#endif

/**
 * @brief   Raises the PSRAM supply from 1.8V to 1.9V.
 * @note    The PSRAM example of the vendor does it.
 */
#if !defined(CH32_PSRAM_VDD18_BOOST) || defined(__DOXYGEN__)
#define CH32_PSRAM_VDD18_BOOST              TRUE
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(CH32_HAS_PSRAM)
#error "CH32_HAS_PSRAM not defined in registry"
#endif

#if (CH32_PSRAM_ENABLED == TRUE) && (CH32_HAS_PSRAM == FALSE)
#error "PSRAM not present in the selected device"
#endif

#if (CH32_PSRAM_ENABLED == TRUE) &&                                         \
    (!defined(CH32_PSRAM_BASE) || !defined(CH32_PSRAM_CLOCK) ||             \
     !defined(CH32_PSRAM_MEMORY_BASE) || !defined(CH32_PSRAM_SIZE))
#error "CH32_PSRAM_xxx attributes not defined in registry"
#endif

#if (CH32_PSRAMCLK_MAX != 200000000U) && (CH32_PSRAMCLK_MAX != 300000000U)
#error "invalid CH32_PSRAMCLK_MAX value specified"
#endif

/**
 * @brief   PSRAM clock, the controller has no prescaler.
 */
#define CH32_PSRAMCLK                       CH32_PSRAM_CLOCK

#if (CH32_PSRAM_ENABLED == TRUE) && (CH32_PSRAMCLK > CH32_PSRAMCLK_MAX)
#error "CH32_PSRAM_CLOCK above CH32_PSRAMCLK_MAX"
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

#if (CH32_PSRAM_ENABLED == TRUE) || defined(__DOXYGEN__)
#ifdef __cplusplus
extern "C" {
#endif
  bool ch32_psram_start(void);
#ifdef __cplusplus
}
#endif
#endif /* CH32_PSRAM_ENABLED == TRUE */

#endif /* CH32_PSRAM_H */

/** @} */
