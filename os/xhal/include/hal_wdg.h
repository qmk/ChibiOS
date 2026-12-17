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
 * @file        hal_wdg.h
 * @brief       Generated WDG Driver header.
 * @note        This is a generated file, do not edit directly.
 *
 * @addtogroup  HAL_WDG
 * @brief       WDG Driver macros and structures.
 * @{
 */

#ifndef HAL_WDG_H
#define HAL_WDG_H

#include "hal_base_driver.h"

#if (HAL_USE_WDG == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Module constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Module pre-compile time settings.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Module macros.                                                            */
/*===========================================================================*/

/**
 * @name    Macro functions
 * @{
 */
/**
 * @brief       Resets the watchdog counter.
 *
 * @param[in]     wdgp          Pointer to the watchdog driver.
 *
 * @iclass
 */
#define wdgResetI(wdgp)                                                     \
  wdg_lld_reset(wdgp)
/** @} */

/*===========================================================================*/
/* Module data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief       Type of structure representing a watchdog driver.
 */
typedef struct hal_wdg_driver hal_wdg_driver_c;

/**
 * @brief       Type of structure representing a watchdog configuration.
 */
typedef struct hal_wdg_config hal_wdg_config_t;

typedef struct hal_wdg_driver WDGDriver;
typedef struct hal_wdg_config WDGConfig;

/* Inclusion of LLD header.*/
#include "hal_wdg_lld.h"

/**
 * @brief       Driver configuration structure.
 */
struct hal_wdg_config {
  /* End of the mandatory fields.*/
  wdg_lld_config_fields;
#if (defined(WDG_CONFIG_EXT_FIELDS)) || defined (__DOXYGEN__)
  WDG_CONFIG_EXT_FIELDS
#endif /* defined(WDG_CONFIG_EXT_FIELDS) */
};

/**
 * @class       hal_wdg_driver_c
 * @extends     hal_base_driver_c
 *
 * @brief       Class of a watchdog driver.
 *
 * @name        Class @p hal_wdg_driver_c structures
 * @{
 */

/**
 * @brief       Type of a WDG driver class.
 */
typedef struct hal_wdg_driver hal_wdg_driver_c;

/**
 * @brief       Class @p hal_wdg_driver_c virtual methods table.
 */
struct hal_wdg_driver_vmt {
  /* From base_object_c.*/
  void (*dispose)(void *ip);
  /* From hal_base_driver_c.*/
  msg_t (*start)(void *ip, const void *config);
  void (*stop)(void *ip, driver_state_t prevstate);
  const void * (*setcfg)(void *ip, const void *config);
  const void * (*selcfg)(void *ip, unsigned cfgnum);
  /* From hal_wdg_driver_c.*/
};

/**
 * @brief       Structure representing a WDG driver class.
 */
struct hal_wdg_driver {
  /**
   * @brief       Virtual Methods Table.
   */
  const struct hal_wdg_driver_vmt *vmt;
  /**
   * @brief       Driver state.
   */
  driver_state_t            state;
  /**
   * @brief       Associated configuration structure.
   */
  const void                *config;
  /**
   * @brief       Driver argument.
   */
  void                      *arg;
#if (CH_CFG_SMP_MODE == TRUE) || defined (__DOXYGEN__)
  /**
   * @brief       Core that started the driver.
   */
  core_id_t                 core;
#endif /* CH_CFG_SMP_MODE == TRUE */
#if (HAL_USE_MUTUAL_EXCLUSION == TRUE) || defined (__DOXYGEN__)
  /**
   * @brief       Driver mutual exclusion object.
   */
  driver_mutex_t            mutex;
#endif /* HAL_USE_MUTUAL_EXCLUSION == TRUE */
#if (HAL_USE_REGISTRY == TRUE) || defined (__DOXYGEN__)
  /**
   * @brief       Driver name, @p NULL if not registered.
   */
  const char                *name;
  /**
   * @brief       Registry link structure.
   */
  hal_regent_t              regent;
#endif /* HAL_USE_REGISTRY == TRUE */
  /* End of the mandatory fields.*/
  wdg_lld_driver_fields;
};
/** @} */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  /* Methods of hal_wdg_driver_c.*/
  void *__wdg_objinit_impl(void *ip, const void *vmt);
  void __wdg_dispose_impl(void *ip);
  msg_t __wdg_start_impl(void *ip, const void *config);
  void __wdg_stop_impl(void *ip, driver_state_t prevstate);
  const void *__wdg_setcfg_impl(void *ip, const void *config);
  const void *__wdg_selcfg_impl(void *ip, unsigned cfgnum);
  void wdgReset(void *ip);
  /* Regular functions.*/
  void wdgInit(void);
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Module inline functions.                                                  */
/*===========================================================================*/

/**
 * @name        Default constructor of hal_wdg_driver_c
 * @{
 */
/**
 * @brief       Default initialization function of @p hal_wdg_driver_c.
 *
 * @param[out]    self          Pointer to a @p hal_wdg_driver_c instance to be
 *                              initialized.
 * @return                      Pointer to the initialized object.
 *
 * @objinit
 */
CC_FORCE_INLINE
static inline hal_wdg_driver_c *wdgObjectInit(hal_wdg_driver_c *self) {
  extern const struct hal_wdg_driver_vmt __hal_wdg_driver_vmt;

  return (hal_wdg_driver_c *)__wdg_objinit_impl(self, &__hal_wdg_driver_vmt);
}
/** @} */

#endif /* HAL_USE_WDG == TRUE */

#endif /* HAL_WDG_H */

/** @} */
