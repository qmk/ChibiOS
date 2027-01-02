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
 * @file    CH57x/rvparams.h
 * @brief   RISC-V QingKe parameters for the CH57x.
 *
 * @defgroup RISCV_QINGKE_CH57x CH57x RISC-V QingKe Specific Parameters
 * @ingroup RISCV_QINGKE_SPECIFIC
 * @details This file contains the RISC-V QingKe specific parameters for the
 *          CH57x platform, QingKe V3C core.
 * @{
 */

#ifndef RVPARAMS_H
#define RVPARAMS_H

/* Standard RISC-V CSR definitions shared across all RISC-V ports.*/
#include "riscv_csr.h"

/**
 * @brief   RISC-V architecture identifier.
 * @note    The QingKe V3C implements RV32IMCB plus WCH extensions, there is
 *          no FPU.
 */
#define RISCV_ARCH                  rv32imc

/**
 * @brief   QingKe core identifier.
 */
#define RISCV_QINGKE                1

/**
 * @brief   QingKe core model.
 */
#define RISCV_QINGKE_MODEL          "V3C"

/**
 * @brief   Number of interrupt vectors.
 * @note    The CH57x has interrupt numbers 0-35, the numbers below 16
 *          belong to the core: 12 is the SysTick, 14 is the software
 *          interrupt. External slots 16, 18, 23, 25, 26 and 32 are reserved.
 */
#define RISCV_NUM_INTERRUPTS        36

/**
 * @brief   Number of implemented PFIC priority bits, from bit 7 down.
 */
#define RISCV_PFIC_PRIORITY_BITS    3

/**
 * @brief   Number of hardware interrupt nesting levels.
 */
#define RISCV_PFIC_NESTING_LEVELS   2

/**
 * @brief   The QingKe V3C has a PMP unit with four regions.
 */
#define RISCV_PMP_PRESENT           1

/**
 * @brief   The core has an interrupt nesting control CSR (0xBC1).
 */
#define RISCV_QINGKE_HAS_INESTCR    1

/**
 * @brief   1 when the SysTick counter and compare registers are 64 bits
 *          wide, 0 when they are 32 bits wide.
 * @note    Use the software interrupt bit in the status register.
 */
#define RISCV_QINGKE_STK_64BIT      0

/**
 * @brief   A @p fence.i follows every global interrupt mask through
 *          @p mstatus.
 * @note    Required by the reference manual.
 */
#define RISCV_QINGKE_MASK_FENCE     1

/**
 * @brief   LR/SC atomicity is unavailable on this core.
 * @note    This core has no atomic extension.
 */
#if defined(__riscv_zaamo) || defined(__riscv_zalrsc) || defined(__riscv_atomic)
#error "CH57x does not implement RISC-V atomics"
#endif
#define RISCV_QINGKE_LRSC_ATOMIC    0

/**
 * @brief   Only compact kernel mode is enabled.
 * @note    Advanced mode has not been verified on the CH57x.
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
 * @details Prefetch mode 1, jump and loop acceleration for code in flash, and
 *          a writable @p GINTENR.
 * @note    The CH570 and CH572 EVT startup writes 0x25, without the loop
 *          acceleration.
 * @note    The loop buffer keeps its content when flash is programmed. Code
 *          that does so has to clear @p CORECFGR_ROM_LOOP_ACC afterwards and
 *          then restore the register before a new loop runs. Neither
 *          @p fence.i nor writing the same value again is enough.
 */
#define RISCV_QINGKE_CORECFGR_DEFAULT   0x0000002DU

/**
 * @brief   QingKe custom CSR addresses.
 */
#define CSR_GINTENR                 0x800   /* Mirror of MIE and MPIE       */
#define CSR_INTSYSCR                0x804   /* Interrupt system control     */
#define CSR_INESTCR                 0xBC1   /* Interrupt nesting control    */
#define CSR_CORECFGR                0xBC0   /* Core configuration           */

/**
 * @brief   INTSYSCR bit definitions.
 */
#define INTSYSCR_HWSTKEN            (1U << 0)   /* Hardware stacking        */
#define INTSYSCR_INESTEN            (1U << 1)   /* Interrupt nesting        */

/**
 * @brief   CORECFGR bit definitions.
 */
#define CORECFGR_FETCH_MODE1        (1U << 0)   /* Instruction prefetch     */
#define CORECFGR_ROM_JUMP_ACC       (1U << 2)   /* Flash jump acceleration  */
#define CORECFGR_ROM_LOOP_ACC       (1U << 3)   /* Flash loop acceleration  */
#define CORECFGR_IE_REMAP_EN        (1U << 5)   /* GINTENR writable         */

/* Standard RISC-V CSR addresses, MSTATUS/MIE/MCAUSE bit definitions are
   provided by riscv_csr.h (included above).*/

#endif /* RVPARAMS_H */

/** @} */
