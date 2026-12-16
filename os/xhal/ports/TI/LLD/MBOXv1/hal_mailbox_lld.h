/*
    T3 Gemstone - Copyright (C) 2026 T3 Foundation (https://t3vakfi.org).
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
 * @file    MBOXv1/hal_mailbox_lld.h
 * @brief   AM67 mailbox subsystem low level driver header.
 * @details Drives one interrupt user of a mailbox cluster. The cluster is
 *          shared with the other cores, each one owns its own interrupt user
 *          index and the FIFO directions are agreed with them, the driver
 *          only ever touches the registers of the configured user. The
 *          receive interrupt is level sensitive: the handler acknowledges a
 *          FIFO only after the callback has drained it and masks it while
 *          messages remain, so that a callback that does not drain cannot
 *          starve the core.
 *
 * @addtogroup HAL_MAILBOX
 * @{
 */

#ifndef HAL_MAILBOX_LLD_H
#define HAL_MAILBOX_LLD_H

#if (HAL_USE_MAILBOX == TRUE) || defined(__DOXYGEN__)

#include "ti_mailbox.h"

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    AM67 configuration options
 * @{
 */
/**
 * @brief   MAILBOXD1 enable switch.
 * @details If set to @p TRUE the support for the MAILBOX0 cluster is
 *          included.
 * @note    The default is @p FALSE.
 */
#if !defined(AM67_MAILBOX_USE_MAILBOX0) || defined(__DOXYGEN__)
#define AM67_MAILBOX_USE_MAILBOX0           FALSE
#endif

/**
 * @brief   MAILBOX0 interrupt priority level setting.
 */
#if !defined(AM67_MAILBOX_MAILBOX0_IRQ_PRIORITY) || defined(__DOXYGEN__)
#define AM67_MAILBOX_MAILBOX0_IRQ_PRIORITY  8U
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(AM67_HAS_MAILBOX0)
#define AM67_HAS_MAILBOX0                   FALSE
#endif

#if (AM67_MAILBOX_USE_MAILBOX0 == TRUE) && (AM67_HAS_MAILBOX0 == FALSE)
#error "MAILBOX0 not present in the selected device"
#endif

#if AM67_MAILBOX_USE_MAILBOX0 == FALSE
#error "MAILBOX driver activated but no mailbox cluster assigned"
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the MAILBOX driver structure.
 */
#define mailbox_lld_driver_fields                                           \
  TI_MAILBOX_TypeDef        *mbx;                                           \
  uint32_t                  irq;                                            \
  uint32_t                  user

/**
 * @brief   Low level fields of the MAILBOX configuration structure.
 */
#define mailbox_lld_config_fields                                           \
  uint32_t                  user;                                           \
  uint32_t                  rx_fifos

/**
 * @brief   Callback-set hook, the handler samples the callback itself.
 */
#define mailbox_lld_oncbset(mbp, cb)                                        \
  do {                                                                      \
    (void)(mbp);                                                            \
    (void)(cb);                                                             \
  } while (false)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if (AM67_MAILBOX_USE_MAILBOX0 == TRUE) && !defined(__DOXYGEN__)
extern MailboxDriver MAILBOXD1;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void mailbox_lld_init(void);
  msg_t mailbox_lld_start(MailboxDriver *mbp);
  void mailbox_lld_stop(MailboxDriver *mbp);
  const MailboxConfig *mailbox_lld_setcfg(MailboxDriver *mbp,
                                          const MailboxConfig *config);
  const MailboxConfig *mailbox_lld_selcfg(MailboxDriver *mbp,
                                          unsigned cfgnum);
  msg_t mailbox_lld_post(MailboxDriver *mbp, uint32_t fifo, uint32_t msg);
  msg_t mailbox_lld_fetch(MailboxDriver *mbp, uint32_t fifo, uint32_t *msgp);
  uint32_t mailbox_lld_get_pending(MailboxDriver *mbp);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_MAILBOX */

#endif /* HAL_MAILBOX_LLD_H */

/** @} */
