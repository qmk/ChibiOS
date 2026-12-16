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
 * @file    MBOXv1/ti_mailbox.h
 * @brief   TI mailbox cluster registers layout header.
 * @details Register map of the OMAP4-style mailbox cluster used by the K3
 *          family: 16 message FIFOs and 4 interrupt users. All registers are
 *          32 bits wide and must be accessed with full 32-bit reads and
 *          writes, a K3 interconnect requirement.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef TI_MAILBOX_H
#define TI_MAILBOX_H

/**
 * @brief   Number of message FIFOs in a cluster.
 */
#define TI_MAILBOX_NUM_FIFOS                16U

/**
 * @brief   Number of interrupt users in a cluster.
 */
#define TI_MAILBOX_NUM_USERS                4U

/**
 * @brief   Per-user interrupt registers block.
 */
typedef struct {
  volatile uint32_t     STATUS_RAW;
  volatile uint32_t     STATUS_CLR;
  volatile uint32_t     ENABLE_SET;
  volatile uint32_t     ENABLE_CLR;
} TI_MAILBOX_IRQ_TypeDef;

/**
 * @brief   TI mailbox cluster registers block.
 */
typedef struct {
  volatile uint32_t     REVISION;
  volatile uint32_t     resvd0[3];
  volatile uint32_t     SYSCONFIG;
  volatile uint32_t     resvd1[11];
  volatile uint32_t     MESSAGE[TI_MAILBOX_NUM_FIFOS];
  volatile uint32_t     FIFOSTATUS[TI_MAILBOX_NUM_FIFOS];
  volatile uint32_t     MSGSTATUS[TI_MAILBOX_NUM_FIFOS];
  TI_MAILBOX_IRQ_TypeDef IRQ[TI_MAILBOX_NUM_USERS];
} TI_MAILBOX_TypeDef;

/**
 * @name    Interrupt bits, one pair per FIFO
 * @{
 */
#define TI_MAILBOX_IRQ_NEWMSG(f)            (1U << (2U * (f)))
#define TI_MAILBOX_IRQ_NOTFULL(f)           (1U << ((2U * (f)) + 1U))
/** @} */

/**
 * @name    FIFOSTATUS and MSGSTATUS fields
 * @{
 */
#define TI_MAILBOX_FIFOSTATUS_FULL          (1U << 0)
#define TI_MAILBOX_MSGSTATUS_MASK           (0x7FU << 0)
/** @} */

#endif /* TI_MAILBOX_H */

/** @} */
