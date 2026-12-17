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
 * @file        hal_base_driver.h
 * @brief       Generated Base Driver header.
 * @note        This is a generated file, do not edit directly.
 *
 * @addtogroup  HAL_BASE_DRIVER
 * @brief       Common driver base abstract class.
 * @details     This abstract class is the common ancestor of all HAL stateful
 *              HAL drivers.
 * @{
 */

#ifndef HAL_BASE_DRIVER_H
#define HAL_BASE_DRIVER_H

/*===========================================================================*/
/* Module constants.                                                         */
/*===========================================================================*/

/**
 * @name    Common driver states
 * @{
 */
#define HAL_DRV_STATE_UNINIT                0U
#define HAL_DRV_STATE_STOP                  1U
#define HAL_DRV_STATE_STOPPING              2U
#define HAL_DRV_STATE_STARTING              3U
#define HAL_DRV_STATE_READY                 4U
#define HAL_DRV_STATE_ACTIVE                5U
/** @} */

/*===========================================================================*/
/* Module pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief       Enables the mutual exclusion APIs on driver instances.
 * @note        Disabling this option saves both code and data space.
 */
#if !defined(HAL_USE_MUTUAL_EXCLUSION) || defined(__DOXYGEN__)
#define HAL_USE_MUTUAL_EXCLUSION            TRUE
#endif

/**
 * @brief       Enables the HAL registry for drivers.
 * @note        Drivers are added to the registry explicitly, using @p
 *              drvRegister().
 * @note        Disabling this option saves both code and data space.
 */
#if !defined(HAL_USE_REGISTRY) || defined(__DOXYGEN__)
#define HAL_USE_REGISTRY                    FALSE
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/* Checks on HAL_USE_MUTUAL_EXCLUSION configuration.*/
#if (HAL_USE_MUTUAL_EXCLUSION != FALSE) && (HAL_USE_MUTUAL_EXCLUSION != TRUE)
#error "invalid HAL_USE_MUTUAL_EXCLUSION value"
#endif

/* Checks on HAL_USE_REGISTRY configuration.*/
#if (HAL_USE_REGISTRY != FALSE) && (HAL_USE_REGISTRY != TRUE)
#error "invalid HAL_USE_REGISTRY value"
#endif

#if (HAL_USE_MUTUAL_EXCLUSION == TRUE) &&                              \
    (CH_CFG_USE_MUTEXES != TRUE) && (CH_CFG_USE_SEMAPHORES != TRUE)
#error "HAL_USE_MUTUAL_EXCLUSION requires mutexes or semaphores"
#endif

/*===========================================================================*/
/* Module macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* Module data structures and types.                                         */
/*===========================================================================*/

typedef struct hal_base_driver hal_base_driver_c;

/**
 * @brief       Type of a driver state variable.
 */
typedef unsigned int driver_state_t;

#if (HAL_USE_MUTUAL_EXCLUSION == TRUE) || defined(__DOXYGEN__)
#if (CH_CFG_USE_MUTEXES == TRUE) || defined(__DOXYGEN__)
typedef mutex_t driver_mutex_t;
#elif CH_CFG_USE_SEMAPHORES == TRUE
typedef semaphore_t driver_mutex_t;
#else
typedef unsigned driver_mutex_t;
#endif
#endif

#if (HAL_USE_REGISTRY == TRUE) || defined (__DOXYGEN__)
/**
 * @brief       Type of a registry entry structure.
 */
typedef struct hal_regent hal_regent_t;

/**
 * @brief       Structure representing a registry entry.
 */
struct hal_regent {
  /**
   * @brief       Next entry in the drivers registry.
   */
  hal_regent_t              *next;
  /**
   * @brief       Previous entry in the drivers registry.
   */
  hal_regent_t              *prev;
};
#endif /* HAL_USE_REGISTRY == TRUE */

/**
 * @class       hal_base_driver_c
 * @extends     base_object_c
 *
 * @brief       Ancestor class of stateful HAL drivers.
 *
 * @name        Class @p hal_base_driver_c structures
 * @{
 */

/**
 * @brief       Type of a HAL base driver class.
 */
typedef struct hal_base_driver hal_base_driver_c;

/**
 * @brief       Class @p hal_base_driver_c virtual methods table.
 */
struct hal_base_driver_vmt {
  /* From base_object_c.*/
  void (*dispose)(void *ip);
  /* From hal_base_driver_c.*/
  msg_t (*start)(void *ip, const void *config);
  void (*stop)(void *ip, driver_state_t prevstate);
  const void * (*setcfg)(void *ip, const void *config);
  const void * (*selcfg)(void *ip, unsigned cfgnum);
};

/**
 * @brief       Structure representing a HAL base driver class.
 */
struct hal_base_driver {
  /**
   * @brief       Virtual Methods Table.
   */
  const struct hal_base_driver_vmt *vmt;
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
};
/** @} */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if !defined(__DOXYGEN__)
#if HAL_USE_REGISTRY == TRUE
extern hal_regent_t         hal_registry;
#endif /* HAL_USE_REGISTRY == TRUE */
#endif /* !defined(__DOXYGEN__) */

#ifdef __cplusplus
extern "C" {
#endif
  /* Methods of hal_base_driver_c.*/
  void *__drv_objinit_impl(void *ip, const void *vmt);
  void __drv_dispose_impl(void *ip);
  msg_t drvStart(void *ip, const void *config);
  void drvStop(void *ip);
  msg_t drvSetCfgX(void *ip, const void *config);
  const void *drvSelectCfgX(void *ip, unsigned cfgnum);
#if (HAL_USE_REGISTRY == TRUE) || defined (__DOXYGEN__)
  msg_t drvRegister(void *ip, const char *name);
  void drvUnregister(void *ip);
#endif /* HAL_USE_REGISTRY == TRUE */
  /* Regular functions.*/
  void drvInit(void);
#if HAL_USE_REGISTRY == TRUE
  hal_base_driver_c *drvRegGetFirstI(void);
  hal_base_driver_c *drvRegGetNextI(hal_base_driver_c *drvp);
  hal_base_driver_c *drvStartByName(const char *name, msg_t *msgp);
#endif
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Module inline functions.                                                  */
/*===========================================================================*/

/**
 * @name        Virtual methods of hal_base_driver_c
 * @{
 */
/**
 * @brief       Low level driver start.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 * @param[in]     config        Driver configuration or @p NULL.
 * @return                      The operation status.
 *
 * @notapi
 */
CC_FORCE_INLINE
static inline msg_t __drv_start(void *ip, const void *config) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

  return self->vmt->start(ip, config);
}

/**
 * @brief       Low level driver stop.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 * @param[in]     prevstate     Driver state when the stop was requested, it
 *                              allows the class to abort an operation in
 *                              progress.
 *
 * @notapi
 */
CC_FORCE_INLINE
static inline void __drv_stop(void *ip, driver_state_t prevstate) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

  self->vmt->stop(ip, prevstate);
}

/**
 * @brief       Reconfigures a ready driver with a specified configuration.
 * @note        The configuration pointer is retained by the driver, it is not
 *              copied. The referenced object must be immutable and remain
 *              valid until another configuration is selected or the driver is
 *              stopped.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 * @param[in]     config        New driver configuration.
 * @return                      The configuration pointer.
 * @retval NULL                 If the configuration has been rejected.
 *
 * @api
 */
CC_FORCE_INLINE
static inline const void *__drv_set_cfg(void *ip, const void *config) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

  return self->vmt->setcfg(ip, config);
}

/**
 * @brief       Reconfigures a ready driver with one of the pre-defined
 *              configurations.
 * @note        With the driver configurations table disabled (@p
 *              XXX_USE_CONFIGURATIONS set to @p FALSE) only configuration zero
 *              exists, it is the low level driver default configuration, the
 *              same used by @p drvStart() with a @p NULL configuration. With
 *              the table enabled the configurations are the entries of the
 *              application table, configuration zero is its first entry and an
 *              empty table has no configurations.
 * @note        The returned configuration pointer can be retained by the
 *              driver without copying and must remain valid for the whole time
 *              it is in use.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 * @param[in]     cfgnum        Driver configuration number.
 * @return                      The configuration pointer.
 * @retval NULL                 If the selected configuration does not exist.
 *
 * @api
 */
CC_FORCE_INLINE
static inline const void *__drv_sel_cfg(void *ip, unsigned cfgnum) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

  return self->vmt->selcfg(ip, cfgnum);
}
/** @} */

/**
 * @name        Inline methods of hal_base_driver_c
 * @{
 */
/**
 * @brief       Driver state get.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 * @return                      The driver state.
 *
 * @api
 */
CC_FORCE_INLINE
static inline driver_state_t drvGetStateX(void *ip) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

  return self->state;
}

/**
 * @brief       Driver state set.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 * @param[in]     state         New driver state.
 *
 * @api
 */
CC_FORCE_INLINE
static inline void drvSetStateX(void *ip, driver_state_t state) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

  self->state = state;
}

/**
 * @brief       Driver argument get.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 * @return                      The driver argument.
 *
 * @api
 */
CC_FORCE_INLINE
static inline void *drvGetArgumentX(void *ip) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

  return self->arg;
}

/**
 * @brief       Driver argument set.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 * @param[in]     arg           New driver argument.
 *
 * @api
 */
CC_FORCE_INLINE
static inline void drvSetArgumentX(void *ip, void *arg) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

  self->arg = arg;
}

/**
 * @brief       Driver owner core get.
 * @details     Returns the core that started the driver, the one that has to
 *              stop it. The value can be compared with the one returned by @p
 *              chSysGetCoreIdX().
 * @note        The returned value is only meaningful while the driver is
 *              started. It is always zero when the SMP mode is not enabled.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 * @return                      The core identifier.
 *
 * @xclass
 */
CC_FORCE_INLINE
static inline core_id_t drvGetCoreX(void *ip) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

#if CH_CFG_SMP_MODE == TRUE
  return self->core;
#else
  (void)self;

  return (core_id_t)0;
#endif
}

#if (HAL_USE_REGISTRY == TRUE) || defined (__DOXYGEN__)
/**
 * @brief       Driver name get.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 * @return                      The driver name.
 * @retval NULL                 If the driver is not registered.
 *
 * @api
 */
CC_FORCE_INLINE
static inline const char *drvGetNameX(void *ip) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

  return self->name;
}
#endif /* HAL_USE_REGISTRY == TRUE */

#if (HAL_USE_MUTUAL_EXCLUSION == TRUE) || defined (__DOXYGEN__)
/**
 * @brief       Driver lock.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 *
 * @api
 */
CC_FORCE_INLINE
static inline void drvLock(void *ip) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

#if CH_CFG_USE_MUTEXES == TRUE
  chMtxLock(&self->mutex);
#elif CH_CFG_USE_SEMAPHORES == TRUE
  (void)chSemWait(&self->mutex);
#else
  (void)self;
#endif
}

/**
 * @brief       Driver unlock.
 *
 * @param[in,out] ip            Pointer to a @p hal_base_driver_c instance.
 *
 * @api
 */
CC_FORCE_INLINE
static inline void drvUnlock(void *ip) {
  hal_base_driver_c *self = (hal_base_driver_c *)ip;

#if CH_CFG_USE_MUTEXES == TRUE
  chMtxUnlock(&self->mutex);
#elif CH_CFG_USE_SEMAPHORES == TRUE
  chSemSignal(&self->mutex);
#else
  (void)self;
#endif
}
#endif /* HAL_USE_MUTUAL_EXCLUSION == TRUE */
/** @} */

#endif /* HAL_BASE_DRIVER_H */

/** @} */
