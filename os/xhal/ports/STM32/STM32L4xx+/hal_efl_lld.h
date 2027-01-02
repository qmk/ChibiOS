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
 * @file    hal_efl_lld.h
 * @brief   STM32L4+ Embedded Flash subsystem low level driver header.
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

/**
 * @name    Flash memory organization
 * @note    The flash size is the maximum size of the device or half of it.
 * @{
 */
/**
 * @brief   Address of the flash size register, the size is in KB.
 */
#define STM32_FLASH_SIZE_REGISTER           FLASHSIZE_BASE

/**
 * @brief   Maximum flash size of the selected device in KB.
 */
#if defined(STM32L4P5xx) || defined(STM32L4Q5xx) || defined(__DOXYGEN__)
#define STM32_FLASH_MAX_SIZE_KB             1024U
#else
#define STM32_FLASH_MAX_SIZE_KB             2048U
#endif

/**
 * @brief   Programming unit in bytes.
 */
#define STM32_FLASH_LINE_SIZE               8U

/**
 * @brief   Sector size in single bank mode.
 */
#define STM32_FLASH_SECTOR_SIZE_SINGLE      8192U

/**
 * @brief   Sector size in dual bank mode.
 */
#define STM32_FLASH_SECTOR_SIZE_DUAL        4096U
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    STM32L4+ configuration options
 * @{
 */
/**
 * @brief   Suggested wait time during erase operations polling.
 */
#if !defined(STM32_FLASH_WAIT_TIME_MS) || defined(__DOXYGEN__)
#define STM32_FLASH_WAIT_TIME_MS            5
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(STM32L4P5xx) && !defined(STM32L4Q5xx) && !defined(STM32L4R5xx) && \
    !defined(STM32L4R7xx) && !defined(STM32L4R9xx) && !defined(STM32L4S5xx) && \
    !defined(STM32L4S7xx) && !defined(STM32L4S9xx)
#error "This EFL driver does not support the selected device"
#endif

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the embedded flash driver structure.
 */
#define efl_lld_driver_fields                                               \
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
  flash_error_t efl_lld_program(hal_efl_driver_c *self,
                                flash_offset_t offset, size_t n,
                                const uint8_t *pp);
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
