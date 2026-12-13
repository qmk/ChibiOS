/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio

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
 * @file    CH32X035/rvparams.h
 * @brief   RISC-V QingKe parameters for the CH32X035 and CH32X033.
 *
 * @defgroup RISCV_QINGKE_CH32X035 CH32X035 RISC-V QingKe Specific Parameters
 * @ingroup RISCV_QINGKE_SPECIFIC
 * @details This file contains the RISC-V QingKe specific parameters for the
 *          CH32X035 and CH32X033 platforms, QingKe V4C core.
 * @{
 */

#ifndef RVPARAMS_H
#define RVPARAMS_H

/* Standard RISC-V CSR definitions shared across all RISC-V ports.*/
#include "riscv_csr.h"

/**
 * @brief   RISC-V architecture identifier.
 * @note    The QingKe V4C implements RV32IMAC plus WCH extensions, there is
 *          no FPU.
 */
#define RISCV_ARCH                  rv32imac

/**
 * @brief   QingKe core identifier.
 */
#define RISCV_QINGKE                1

/**
 * @brief   QingKe core model.
 */
#define RISCV_QINGKE_MODEL          "V4C"

/**
 * @brief   Number of interrupt vectors.
 * @note    The CH32X035 has interrupt numbers 0-54, the numbers below 16
 *          belong to the core: 12 is the SysTick, 14 is the software
 *          interrupt. Number 19 is reserved.
 */
#define RISCV_NUM_INTERRUPTS        55

/**
 * @brief   Number of implemented PFIC priority bits, from bit 7 down.
 */
#define RISCV_PFIC_PRIORITY_BITS    3

/**
 * @brief   Number of hardware interrupt nesting levels.
 */
#define RISCV_PFIC_NESTING_LEVELS   2

/**
 * @brief   The QingKe V4C has a PMP unit with four regions.
 */
#define RISCV_PMP_PRESENT           1

/**
 * @brief   The core has no interrupt nesting control CSR (0xBC1).
 */
#define RISCV_QINGKE_HAS_INESTCR    0

/**
 * @brief   1 when the SysTick counter and compare registers are 64 bits
 *          wide, 0 when they are 32 bits wide.
 * @note    The software interrupt request bit is in the control register.
 */
#define RISCV_QINGKE_STK_64BIT      1

/**
 * @brief   A @p fence.i follows every global interrupt mask through
 *          @p mstatus.
 * @note    Required by the reference manual.
 */
#define RISCV_QINGKE_MASK_FENCE     1

/**
 * @brief   The @p lr.w and @p sc.w instructions form an atomic sequence.
 * @note    They do not: on this core @p sc.w always succeeds, so a sequence
 *          interrupted between the two instructions loses the update of
 *          the interrupting code. Applications are built with the Zaamo
 *          subset of the A extension, see the @p MCU setting of the make
 *          files.
 */
#define RISCV_QINGKE_LRSC_ATOMIC    0

/**
 * @brief   The advanced (fast interrupt) kernel mode is supported.
 * @note    Not on this core: measured on a CH32X033, a nested fast
 *          interrupt keeps the @p mcause and the software-written @p mepc of
 *          the handler it interrupts but loses its software-written
 *          @p mstatus, which the advanced mode exit relies on. Defining
 *          @p RISCV_QINGKE_ADVANCED_UNVERIFIED lets a test application be
 *          built anyway.
 */
#define RISCV_QINGKE_ADVANCED_SUPPORTED 0

/**
 * @brief   Value written in the interrupt system control CSR by the
 *          advanced kernel mode.
 * @note    Hardware stacking and nesting; with nesting on, bit 7 of the
 *          priority is the preemption bit.
 */
#define RISCV_QINGKE_INTSYSCR_ADVANCED  (INTSYSCR_HWSTKEN | INTSYSCR_INESTEN)

/**
 * @brief   Default value written in the core configuration CSR at reset.
 * @note    The value WCH's own start-up code writes, the register bits are
 *          not documented.
 */
#define RISCV_QINGKE_CORECFGR_DEFAULT   0x0000001FU

/**
 * @brief   QingKe custom CSR addresses.
 */
#define CSR_GINTENR                 0x800   /* Mirror of MIE and MPIE       */
#define CSR_INTSYSCR                0x804   /* Interrupt system control     */
#define CSR_CORECFGR                0xBC0   /* Core configuration           */

/**
 * @brief   INTSYSCR bit definitions.
 */
#define INTSYSCR_HWSTKEN            (1U << 0)   /* Hardware stacking        */
#define INTSYSCR_INESTEN            (1U << 1)   /* Interrupt nesting        */

/* Standard RISC-V CSR addresses, MSTATUS/MIE/MCAUSE bit definitions are
   provided by riscv_csr.h (included above).*/

#endif /* RVPARAMS_H */

/** @} */
