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
 * @file    EFLv1/hal_efl_lld.h
 * @brief   CH32 Embedded Flash subsystem low level driver header.
 *
 * @addtogroup HAL_EFL
 * @{
 */

#ifndef HAL_EFL_LLD_H
#define HAL_EFL_LLD_H

#if (HAL_USE_EFL == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    CH32 EFL configuration options
 * @{
 */
/**
 * @brief   Allows programming a page that is not blank.
 * @details When @p FALSE a program operation is refused unless the whole
 *          256 bytes page is erased, every page is programmed once between
 *          two erases. The reference manual does not document programming
 *          a page twice, only set this option to @p TRUE on parts where it
 *          has been characterized.
 * @note    MFS programs each page several times, it needs this option set
 *          to @p TRUE: with @p FALSE every record write after the first
 *          one in a page fails.
 */
#if !defined(CH32_EFL_REWRITABLE) || defined(__DOXYGEN__)
#define CH32_EFL_REWRITABLE                 FALSE
#endif

/**
 * @brief   Time limit of a page program operation, in microseconds.
 * @note    The datasheet maximum is 2.5ms on the CH32V205 and 2.0ms on the
 *          CH32X035.
 */
#if !defined(CH32_EFL_PROGRAM_TIMEOUT_US) || defined(__DOXYGEN__)
#define CH32_EFL_PROGRAM_TIMEOUT_US         25000U
#endif

/**
 * @brief   Time limit of a sector erase operation, in microseconds.
 * @note    The datasheet maximum is 7.5ms on the CH32V205 and 3.3ms on the
 *          CH32X035.
 */
#if !defined(CH32_EFL_ERASE_TIMEOUT_US) || defined(__DOXYGEN__)
#define CH32_EFL_ERASE_TIMEOUT_US           75000U
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(CH32_HAS_EFL) || (CH32_HAS_EFL == FALSE)
#error "EFL not present in the selected device"
#endif

#if ((CH32_EFL_REWRITABLE) != TRUE) && ((CH32_EFL_REWRITABLE) != FALSE)
#error "invalid CH32_EFL_REWRITABLE value, TRUE or FALSE"
#endif

/* The time limits are also checked as the compiler evaluates them, in the
   driver source.*/
#if ((CH32_EFL_PROGRAM_TIMEOUT_US) < 1U) ||                                \
    ((CH32_EFL_PROGRAM_TIMEOUT_US) > 1000000U)
#error "invalid CH32_EFL_PROGRAM_TIMEOUT_US value, 1 to 1000000"
#endif

#if ((CH32_EFL_ERASE_TIMEOUT_US) < 1U) ||                                  \
    ((CH32_EFL_ERASE_TIMEOUT_US) > 1000000U)
#error "invalid CH32_EFL_ERASE_TIMEOUT_US value, 1 to 1000000"
#endif

/* The time limits are counted by the platform counter, which runs on
   HCLK, rounded up. The preprocessor computes in at least 64 bits.*/
#if ((((CH32_HCLK) * (CH32_EFL_ERASE_TIMEOUT_US)) + 999999U) / 1000000U) > \
    0x7FFFFFFFU
#error "CH32_EFL_ERASE_TIMEOUT_US too large for HCLK"
#endif
#if ((((CH32_HCLK) * (CH32_EFL_PROGRAM_TIMEOUT_US)) + 999999U) /           \
     1000000U) > 0x7FFFFFFFU
#error "CH32_EFL_PROGRAM_TIMEOUT_US too large for HCLK"
#endif

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the embedded flash driver structure.
 */
#define efl_lld_driver_fields                                               \
  /* Flash controller.*/                                                    \
  FLASH_TypeDef             *flash

/**
 * @brief   Low level fields of the embedded flash configuration structure.
 */
#define efl_lld_config_fields                                               \
  uint32_t                  dummy

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if !defined(__DOXYGEN__)
extern hal_efl_driver_c EFLD1;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void efl_lld_init(void);
  msg_t efl_lld_start(hal_efl_driver_c *self);
  void efl_lld_stop(hal_efl_driver_c *self);
  flash_error_t efl_lld_read(hal_efl_driver_c *self, flash_offset_t offset,
                             size_t n, uint8_t *rp);
  flash_error_t efl_lld_program(hal_efl_driver_c *self, flash_offset_t offset,
                                size_t n, const uint8_t *pp);
  flash_error_t efl_lld_start_erase_all(hal_efl_driver_c *self);
  flash_error_t efl_lld_start_erase_sector(hal_efl_driver_c *self,
                                           flash_sector_t sector);
  flash_error_t efl_lld_query_erase(hal_efl_driver_c *self, unsigned *msec);
  flash_error_t efl_lld_verify_erase(hal_efl_driver_c *self,
                                     flash_sector_t sector);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_EFL == TRUE */

#endif /* HAL_EFL_LLD_H */

/** @} */
