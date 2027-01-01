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
 * @file    CH32H417_V3F/rvparams.h
 * @brief   RISC-V QingKe parameters for the CH32H417, V3F core.
 *
 * @defgroup RISCV_QINGKE_CH32H417_V3F CH32H417 V3F core RISC-V QingKe Specific Parameters
 * @ingroup RISCV_QINGKE_SPECIFIC
 * @details This file contains the RISC-V QingKe specific parameters for the
 *          V3F core (core 0) of the CH32H417.
 * @{
 */

#ifndef RVPARAMS_H
#define RVPARAMS_H

/* Standard RISC-V CSR definitions shared across all RISC-V ports.*/
#include "riscv_csr.h"

/**
 * @brief   RISC-V architecture identifier.
 * @note    The QingKe V3F of the CH32H417 implements RV32IMAFCB. The port is
 *          built for the RV32IMC subset and the soft float ABI.
 * @note    The floating point registers are not part of the context of a
 *          thread. The startup code leaves the FS field of @p mstatus at
 *          zero, which disables the floating point instructions. The
 *          application must not change it, the interrupts and the context
 *          switch would lose data.
 */
#define RISCV_ARCH                  rv32imc

/**
 * @brief   QingKe core identifier.
 */
#define RISCV_QINGKE                1

/**
 * @brief   QingKe core model.
 */
#define RISCV_QINGKE_MODEL          "V3F"

/**
 * @brief   Number of interrupt vectors.
 * @note    The CH32H417 has interrupt numbers 0-148. The numbers below 32
 *          are private to each core: 12 and 13 are the two SysTick, 14 is
 *          the software interrupt, 16 to 19 the inter-processor channels
 *          and 28 the hardware semaphores. The others are shared, enabling
 *          one of them from a core routes it to that core.
 */
#define RISCV_NUM_INTERRUPTS        149

/**
 * @brief   Number of implemented PFIC priority bits, from bit 7 down.
 */
#define RISCV_PFIC_PRIORITY_BITS    4

/**
 * @brief   Number of hardware interrupt nesting levels.
 */
#define RISCV_PFIC_NESTING_LEVELS   2

/**
 * @brief   The QingKe V3F has a PMP unit.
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
 * @note    The two SysTick of the CH32H417 are 32 bits wide.
 */
#define RISCV_QINGKE_STK_64BIT      0

/**
 * @brief   SysTick used by this core.
 * @note    The device has two counters, each one is given to a core: SysTick
 *          0 to the V3F and SysTick 1 to the V5F. Both are clocked by HCLK,
 *          which is also the clock of the V3F, not that of the V5F.
 */
#define RISCV_QINGKE_STK_INDEX      0

/**
 * @brief   A @p fence.i follows every global interrupt mask through
 *          @p mstatus.
 * @note    Asked for by the QingKe V3 processor manual. Measured on this core:
 *          with and without the fence no interrupt is taken inside a lock,
 *          moving the SysTick match over it in steps of one cycle.
 */
#define RISCV_QINGKE_MASK_FENCE     1

/**
 * @brief   The @p lr.w and @p sc.w instructions form an atomic sequence.
 * @note    The QingKe V3F has the A extension but the behaviour of a
 *          sequence interrupted by an exception handler has not been
 *          measured, the sequences are considered not atomic.
 */
#define RISCV_QINGKE_LRSC_ATOMIC    0

/**
 * @brief   The advanced (fast interrupt) kernel mode is supported.
 * @note    Its hardware stacking and nesting behaviour has not been measured
 *          on this core.
 */
#define RISCV_QINGKE_ADVANCED_SUPPORTED 0

/**
 * @brief   Value written in the interrupt system control CSR by the
 *          advanced kernel mode.
 * @note    Hardware stacking, nesting and one preemption bit.
 */
#define RISCV_QINGKE_INTSYSCR_ADVANCED  (INTSYSCR_HWSTKEN |                   \
                                         INTSYSCR_INESTEN |                   \
                                         INTSYSCR_PREEMPT_1BIT)

/* The port does not save the floating point registers and leaves the FPU
   off: an instruction of the F extension is an exception.*/
#if defined(__riscv_flen)
#error "the F extension is not supported on the CH32H417, remove it from MCU"
#endif

/**
 * @brief   Default value written in the core configuration CSR at reset.
 * @note    Value of the startup code of the vendor. The upper half holds the
 *          reset values of the floating point clock dividers.
 * @note    Bit 6, @p int_fence, is set as in the startup code of the vendor. The
 *          reference manual says that a fence then clears the interrupt
 *          requests. Measured on both cores: neither @p fence nor @p fence.i
 *          drops a pending software interrupt or SysTick interrupt, with the
 *          bit set or clear.
 */
#define RISCV_QINGKE_CORECFGR_DEFAULT   0x123703E1

/**
 * @brief   QingKe custom CSR addresses.
 * @note    The reference manual gives @p GINTENR, there UACCES_MSTATUS
 *          (4.2.1.20), as writable only when @p CORECFGR_IE_REMAP_EN, there
 *          non_usta (4.2.2.1), is set, and as a read only copy of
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
