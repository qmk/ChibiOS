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
 * @file        hal_mailbox.h
 * @brief       Generated Mailbox Driver header.
 * @note        This is a generated file, do not edit directly.
 *
 * @addtogroup  HAL_MAILBOX
 * @brief       Mailbox Driver macros and structures.
 * @{
 */

#ifndef HAL_MAILBOX_H
#define HAL_MAILBOX_H

#include "hal_cb_driver.h"

#if (HAL_USE_MAILBOX == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Module constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Module pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief       Support for thread synchronization API.
 */
#if !defined(MAILBOX_USE_SYNCHRONIZATION) || defined(__DOXYGEN__)
#define MAILBOX_USE_SYNCHRONIZATION         TRUE
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/* Checks on MAILBOX_USE_SYNCHRONIZATION configuration.*/
#if (MAILBOX_USE_SYNCHRONIZATION != FALSE) && (MAILBOX_USE_SYNCHRONIZATION != TRUE)
#error "invalid MAILBOX_USE_SYNCHRONIZATION value"
#endif

/*===========================================================================*/
/* Module macros.                                                            */
/*===========================================================================*/

/**
 * @name    Low level driver helper macros
 * @{
 */
#if (MAILBOX_USE_SYNCHRONIZATION == TRUE) || defined (__DOXYGEN__)
/**
 * @brief       Wakes up the RX-waiting thread.
 * @details     To be called by the LLD interrupt handler, out of the system
 *              lock, after serving the receive FIFOs.
 *
 * @param[in,out] mbp           Pointer to the @p hal_mailbox_driver_c object
 *
 * @notapi
 */
#define __mbox_wakeup_rx(mbp)                                               \
  do {                                                                      \
    chSysLockFromISR();                                                     \
    chThdResumeI(&(mbp)->sync_rx, MSG_OK);                                  \
    chSysUnlockFromISR();                                                   \
  } while (false)

#else
#define __mbox_wakeup_rx(mbp)
#endif /* MAILBOX_USE_SYNCHRONIZATION == TRUE */
/** @} */

/*===========================================================================*/
/* Module data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief       Type of structure representing a mailbox driver.
 */
typedef struct hal_mailbox_driver hal_mailbox_driver_c;

/**
 * @brief       Type of structure representing a mailbox configuration.
 */
typedef struct hal_mailbox_config hal_mailbox_config_t;

typedef struct hal_mailbox_driver MailboxDriver;
typedef struct hal_mailbox_config MailboxConfig;

/* Inclusion of LLD header.*/
#include "hal_mailbox_lld.h"

/**
 * @brief       Driver configuration structure.
 */
struct hal_mailbox_config {
  /* End of the mandatory fields.*/
  mailbox_lld_config_fields;
#if (defined(MAILBOX_CONFIG_EXT_FIELDS)) || defined (__DOXYGEN__)
  MAILBOX_CONFIG_EXT_FIELDS
#endif /* defined(MAILBOX_CONFIG_EXT_FIELDS) */
};

/**
 * @class       hal_mailbox_driver_c
 * @extends     hal_cb_driver_c
 *
 * @brief       Class of a mailbox driver.
 * @details     A mailbox driver is one user of a hardware mailbox cluster: a
 *              set of unidirectional hardware FIFOs carrying 32 bits messages
 *              between processing cores. The driver does not interpret the
 *              messages, they are typically used as doorbells or short
 *              commands.<br> The driver callback is invoked from the interrupt
 *              handler, out of any system lock, when at least one enabled
 *              receive FIFO holds a message. The callback is expected to drain
 *              the FIFOs using @p mboxFetchX(), the set of FIFOs requiring
 *              service is returned by @p mboxGetPendingX(). Receive FIFOs left
 *              non-empty by the callback are masked until they are drained,
 *              this prevents an interrupt storm from a level-sensitive
 *              interrupt source.<br> With @p MAILBOX_USE_SYNCHRONIZATION
 *              enabled a thread can also wait for messages using @p
 *              mboxSynchronizeRX(), the callback and the waiting thread can be
 *              used together.
 *
 * @name        Class @p hal_mailbox_driver_c structures
 * @{
 */

/**
 * @brief       Type of a mailbox driver class.
 */
typedef struct hal_mailbox_driver hal_mailbox_driver_c;

/**
 * @brief       Class @p hal_mailbox_driver_c virtual methods table.
 */
struct hal_mailbox_driver_vmt {
  /* From base_object_c.*/
  void (*dispose)(void *ip);
  /* From hal_base_driver_c.*/
  msg_t (*start)(void *ip, const void *config);
  void (*stop)(void *ip, driver_state_t prevstate);
  const void * (*setcfg)(void *ip, const void *config);
  const void * (*selcfg)(void *ip, unsigned cfgnum);
  /* From hal_cb_driver_c.*/
  void (*oncbset)(void *ip, drv_cb_t cb);
  /* From hal_mailbox_driver_c.*/
};

/**
 * @brief       Structure representing a mailbox driver class.
 */
struct hal_mailbox_driver {
  /**
   * @brief       Virtual Methods Table.
   */
  const struct hal_mailbox_driver_vmt *vmt;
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
  /**
   * @brief       Driver callback.
   * @note        Can be @p NULL.
   */
  drv_cb_t                  cb;
#if (MAILBOX_USE_SYNCHRONIZATION == TRUE) || defined (__DOXYGEN__)
  /**
   * @brief       Synchronization point for RX.
   */
  thread_reference_t        sync_rx;
#endif /* MAILBOX_USE_SYNCHRONIZATION == TRUE */
  /* End of the mandatory fields.*/
  mailbox_lld_driver_fields;
};
/** @} */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  /* Methods of hal_mailbox_driver_c.*/
  void *__mbox_objinit_impl(void *ip, const void *vmt);
  void __mbox_dispose_impl(void *ip);
  msg_t __mbox_start_impl(void *ip, const void *config);
  void __mbox_stop_impl(void *ip, driver_state_t prevstate);
  const void *__mbox_setcfg_impl(void *ip, const void *config);
  const void *__mbox_selcfg_impl(void *ip, unsigned cfgnum);
  void __mbox_oncbset_impl(void *ip, drv_cb_t cb);
  msg_t mboxPostX(void *ip, uint32_t fifo, uint32_t msg);
  msg_t mboxFetchX(void *ip, uint32_t fifo, uint32_t *msgp);
  uint32_t mboxGetPendingX(void *ip);
#if (MAILBOX_USE_SYNCHRONIZATION == TRUE) || defined (__DOXYGEN__)
  msg_t mboxSynchronizeRX(void *ip, sysinterval_t timeout);
#endif /* MAILBOX_USE_SYNCHRONIZATION == TRUE */
  /* Regular functions.*/
  void mboxInit(void);
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Module inline functions.                                                  */
/*===========================================================================*/

/**
 * @name        Default constructor of hal_mailbox_driver_c
 * @{
 */
/**
 * @brief       Default initialization function of @p hal_mailbox_driver_c.
 *
 * @param[out]    self          Pointer to a @p hal_mailbox_driver_c instance
 *                              to be initialized.
 * @return                      Pointer to the initialized object.
 *
 * @objinit
 */
CC_FORCE_INLINE
static inline hal_mailbox_driver_c *mboxObjectInit(hal_mailbox_driver_c *self) {
  extern const struct hal_mailbox_driver_vmt __hal_mailbox_driver_vmt;

  return (hal_mailbox_driver_c *)__mbox_objinit_impl(self,
                                                     &__hal_mailbox_driver_vmt);
}
/** @} */

#endif /* HAL_USE_MAILBOX == TRUE */

#endif /* HAL_MAILBOX_H */

/** @} */
