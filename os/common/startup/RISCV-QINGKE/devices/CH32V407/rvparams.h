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
 * @file    CH32V407/rvparams.h
 * @brief   RISC-V QingKe parameters for the CH32V407.
 *
 * @defgroup RISCV_QINGKE_CH32V407 CH32V407 RISC-V QingKe Specific Parameters
 * @ingroup RISCV_QINGKE_SPECIFIC
 * @details This file contains the RISC-V QingKe specific parameters for the
 *          CH32V407 platform.
 * @{
 */

#ifndef RVPARAMS_H
#define RVPARAMS_H

/* Standard RISC-V CSR definitions shared across all RISC-V ports.*/
#include "riscv_csr.h"

/**
 * @brief   RISC-V architecture identifier.
 * @note    The QingKe V3V of the CH32V407 implements RV32IMACB and an
 *          integer vector unit with 64 bits registers (Zve64x), there is
 *          no FPU. The port is built for the RV32IMC subset.
 * @note    The vector state is not part of the context of a thread. The
 *          startup code leaves the VS field of @p mstatus at zero, which
 *          disables the vector instructions. The application must not change
 *          it, the interrupts and the context switch would lose data.
 */
#define RISCV_ARCH                  rv32imc

/**
 * @brief   QingKe core identifier.
 */
#define RISCV_QINGKE                1

/**
 * @brief   QingKe core model.
 */
#define RISCV_QINGKE_MODEL          "V3V"

/**
 * @brief   Number of interrupt vectors.
 * @note    The CH32V407 has interrupt numbers 0-103, the numbers below 16
 *          belong to the core: 12 is the SysTick, 14 is the software
 *          interrupt. The number 64 is reserved.
 */
#define RISCV_NUM_INTERRUPTS        104

/**
 * @brief   Number of implemented PFIC priority bits, from bit 7 down.
 * @note    Measured: bit 4 reads as zero in all the priorities and in the
 *          threshold and is not used to order the interrupts. The reference
 *          manual gives four bits.
 */
#define RISCV_PFIC_PRIORITY_BITS    3

/**
 * @brief   Number of hardware interrupt nesting levels.
 */
#define RISCV_PFIC_NESTING_LEVELS   2

/**
 * @brief   The QingKe V3V has a PMP unit.
 * @note    The port does not use it.
 */
#define RISCV_PMP_PRESENT           1

/**
 * @brief   The core has the interrupt nesting control CSR (0xBC1).
 */
#define RISCV_QINGKE_HAS_INESTCR    1

/**
 * @brief   1 when the SysTick counter and compare registers are 64 bits
 *          wide, 0 when they are 32 bits wide.
 * @note    The QingKe V3V SysTick is 32 bits wide, its software interrupt
 *          request bit is in the status register.
 */
#define RISCV_QINGKE_STK_64BIT      0

/**
 * @brief   A @p fence.i follows every global interrupt mask through
 *          @p mstatus.
 * @note    Measured unnecessary on the CH32V407 (a pending interrupt is
 *          never taken after the @p csrci or the @p csrrci).
 *          @p qingke_irq_disable() always executes one, the kernel lock of
 *          the advanced mode, which is the PFIC threshold, does not.
 */
#define RISCV_QINGKE_MASK_FENCE     0

/**
 * @brief   The @p lr.w and @p sc.w instructions form an atomic sequence.
 * @note    The QingKe V3V has the A extension but the behaviour of a
 *          sequence interrupted by an exception handler has not been
 *          measured, the sequences are considered not atomic.
 */
#define RISCV_QINGKE_LRSC_ATOMIC    0

/**
 * @brief   The advanced (fast interrupt) kernel mode is supported.
 * @note    Its hardware stacking and nesting behaviour was measured on the
 *          CH32V407.
 */
#define RISCV_QINGKE_ADVANCED_SUPPORTED 1

/**
 * @brief   Value written in the interrupt system control CSR by the
 *          advanced kernel mode.
 * @note    Hardware stacking, nesting and one preemption bit.
 */
#define RISCV_QINGKE_INTSYSCR_ADVANCED  (INTSYSCR_HWSTKEN |                   \
                                         INTSYSCR_INESTEN |                   \
                                         INTSYSCR_PREEMPT_1BIT)

/**
 * @brief   Default value written in the core configuration CSR at reset.
 * @note    The instruction prefetch is enabled, without it the core runs
 *          two to three times slower.
 * @note    Code that masks the interrupts through the CSR 0x800, like the
 *          vendor's @p __disable_irq(), needs @p CORECFGR_IE_REMAP_EN in
 *          the value written at reset too (@p CRT0_CORECFGR_INIT): the
 *          reference manual (9.2.4.1) gives that CSR as writable only with
 *          it.
 */
#define RISCV_QINGKE_CORECFGR_DEFAULT   0x00000001U

/**
 * @brief   QingKe custom CSR addresses.
 * @note    The reference manual (9.2.4.1) gives @p GINTENR as writable only
 *          when @p CORECFGR_IE_REMAP_EN is set, and as a read only copy of
 *          @p mstatus otherwise.
 */
#define CSR_GINTENR                 0x800   /* Mirror of MIE and MPIE       */
#define CSR_INTSYSCR                0x804   /* Interrupt system control     */
#define CSR_CORECFGR                0xBC0   /* Core configuration           */
#define CSR_INESTCR                 0xBC1   /* Interrupt nesting control    */

/**
 * @brief   INTSYSCR bit definitions.
 */
#define INTSYSCR_HWSTKEN            (1U << 0)   /* Hardware stacking        */
#define INTSYSCR_INESTEN            (1U << 1)   /* Interrupt nesting        */
#define INTSYSCR_PREEMPT_1BIT       (1U << 2)   /* One preemption bit       */
#define INTSYSCR_PREEMPT_2BIT       (1U << 3)   /* Two preemption bits      */

/**
 * @brief   CORECFGR bit definitions.
 */
#define CORECFGR_FETCH_MODE1        (1U << 0)   /* Instruction prefetch     */
#define CORECFGR_IE_REMAP_EN        (1U << 5)   /* GINTENR writable         */

/* Standard RISC-V CSR addresses, MSTATUS/MIE/MCAUSE bit definitions are
   provided by riscv_csr.h (included above).*/

#endif /* RVPARAMS_H */

/** @} */
