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
 * @file    vectors_qingke.S
 * @brief   RISC-V QingKe hardware vector table for ChibiOS.
 * @details The table is used in vectored mode with absolute addresses
 *          (mtvec mode=3). The exception and interrupt entry points are
 *          provided by the RISC-V QingKe port, the interrupt handlers are
 *          dispatched in software from there. For IRQ n the common
 *          entry looks up _irq_vectors[n]. The Vector suffix is the
 *          byte offset in hex, for example IRQ 12 uses Vector30.
 *          Device IRQ numbers already include the core slots.
 *
 * @addtogroup RISCV_QINGKE_GCC_VECTORS
 * @{
 */

#define _FROM_ASM_
#include "rvparams.h"

/*===========================================================================*/
/* Module constants.                                                         */
/*===========================================================================*/

/* Number of the interrupt vectors belonging to the core. */
#define QINGKE_CORE_VECTORS         16

/*===========================================================================*/
/* Vector table (vectored mode, absolute addresses).                         */
/*===========================================================================*/

#if !defined(__DOXYGEN__)

                .section .vectors, "ax", @progbits
                .globl  _vectors
                .type   _vectors, @object

/*
 * Each entry holds the address of an handler except the first one.
 *
 * IMPORTANT: The core resets to address zero, where the table is placed,
 * so the entry zero is a 4-byte J instruction to the startup code (norvc
 * forces no compression). On the QingKe V3 cores the mtvec base must be
 * aligned to 1024 bytes.
 */
                .option push
                .option norelax
                .option norvc
                .balign 4

_vectors:
                j       _crt0_entry             /*  0: Reset                */
                .word   0                       /*  1: (reserved)           */
                .word   __port_exc_entry        /*  2: NMI                  */
                .word   __port_exc_entry        /*  3: Hard fault           */
                .word   0                       /*  4: (reserved)           */
                .word   __port_exc_entry        /*  5: Ecall, M mode        */
                .word   0                       /*  6: (reserved)           */
                .word   0                       /*  7: (reserved)           */
                .word   __port_exc_entry        /*  8: Ecall, U mode        */
                .word   __port_exc_entry        /*  9: Breakpoint           */
                .word   0                       /* 10: (reserved)           */
                .word   0                       /* 11: (reserved)           */
                .word   __port_irq_entry        /* 12: SysTick              */
#if defined(RISCV_QINGKE_STK_INDEX)
                .word   __port_irq_entry        /* 13: SysTick 1, dual core */
#else
                .word   0                       /* 13: (reserved)           */
#endif
                .word   __port_irq_entry        /* 14: Software interrupt   */
                .word   0                       /* 15: (reserved)           */

                /* Peripheral interrupts. */
                .rept   RISCV_NUM_INTERRUPTS - QINGKE_CORE_VECTORS
                .word   __port_irq_entry
                .endr

                .option pop

                .size   _vectors, . - _vectors

#endif /* !defined(__DOXYGEN__) */

/** @} */
