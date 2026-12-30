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
 * @file    crt0_qingke.S
 * @brief   Generic RISC-V QingKe startup file for ChibiOS.
 *
 * @addtogroup RISCV_QINGKE_GCC_STARTUP
 * @{
 */

#define _FROM_ASM_
#include "rvparams.h"

/*===========================================================================*/
/* Module constants.                                                         */
/*===========================================================================*/

#if !defined(FALSE) || defined(__DOXYGEN__)
#define FALSE                               0
#endif

#if !defined(TRUE) || defined(__DOXYGEN__)
#define TRUE                                1
#endif

/*===========================================================================*/
/* Module pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @brief   Core initialization switch.
 */
#if !defined(CRT0_INIT_CORE) || defined(__DOXYGEN__)
#define CRT0_INIT_CORE                      TRUE
#endif

/**
 * @brief   Value written in the core configuration CSR.
 * @note    The default is the device's, see
 *          @p RISCV_QINGKE_CORECFGR_DEFAULT in @p rvparams.h.
 */
#if !defined(CRT0_CORECFGR_INIT) || defined(__DOXYGEN__)
#define CRT0_CORECFGR_INIT                  RISCV_QINGKE_CORECFGR_DEFAULT
#endif

/**
 * @brief   Value written in the interrupt system control CSR.
 * @note    Zero: hardware stacking off, interrupts nesting off.
 */
#if !defined(CRT0_INTSYSCR_INIT) || defined(__DOXYGEN__)
#define CRT0_INTSYSCR_INIT                  0
#endif

/**
 * @brief   Value written in the interrupt nesting control CSR.
 * @note    Only on the cores that have that CSR.
 */
#if !defined(CRT0_INESTCR_INIT) || defined(__DOXYGEN__)
#define CRT0_INESTCR_INIT                   0
#endif

/* The kernel port starts in the baseline mode, hardware stacking and nesting
   off; its initialization switches them on in the advanced mode.*/
#if (CRT0_INTSYSCR_INIT != 0) || (CRT0_INESTCR_INIT != 0)
#error "RISCV-QINGKE port requires CRT0_INTSYSCR_INIT == 0 and CRT0_INESTCR_INIT == 0"
#endif

/* The core parameters come from the rvparams.h of the device, a missing one
   would be read as 0 and select the V3B behaviour without a warning.*/
#if !defined(RISCV_NUM_INTERRUPTS) ||                                       \
    !defined(RISCV_PFIC_PRIORITY_BITS) ||                                   \
    !defined(RISCV_QINGKE_CORECFGR_DEFAULT) ||                              \
    !defined(RISCV_QINGKE_HAS_INESTCR) ||                                   \
    !defined(RISCV_QINGKE_MASK_FENCE)
#error "rvparams.h of the device lacks a QingKe core parameter"
#endif

/* The predictor of the V5F is enabled by its option only, which has checks.*/
#if defined(RISCV_QINGKE_BRANCH_PREDICTOR)
#if (RISCV_QINGKE_BRANCH_PREDICTOR != 1) &&                                 \
    ((CRT0_CORECFGR_INIT & 0x8000) != 0)
#error "CRT0_CORECFGR_INIT enables the predictor, use USE_BRANCH_PREDICTOR"
#endif
#endif

/* The PFIC enable and pending masks written at startup cover the interrupt
   numbers from 12 to RISCV_NUM_INTERRUPTS - 1, in up to five words.*/
#if (RISCV_NUM_INTERRUPTS <= 32) || (RISCV_NUM_INTERRUPTS > 160)
#error "unsupported RISCV_NUM_INTERRUPTS value"
#endif

/* Masks of the numbers 12 to 31, 32 to 63, 64 to 95, 96 to 127 and 128 to
   159 that exist.*/
#define CRT0_PFIC_MASK1                     0xFFFFF000
#if RISCV_NUM_INTERRUPTS >= 64
#define CRT0_PFIC_MASK2                     0xFFFFFFFF
#else
#define CRT0_PFIC_MASK2                     ((1 << (RISCV_NUM_INTERRUPTS - 32)) - 1)
#endif
#if RISCV_NUM_INTERRUPTS >= 96
#define CRT0_PFIC_MASK3                     0xFFFFFFFF
#elif RISCV_NUM_INTERRUPTS > 64
#define CRT0_PFIC_MASK3                     ((1 << (RISCV_NUM_INTERRUPTS - 64)) - 1)
#endif
#if RISCV_NUM_INTERRUPTS >= 128
#define CRT0_PFIC_MASK4                     0xFFFFFFFF
#elif RISCV_NUM_INTERRUPTS > 96
#define CRT0_PFIC_MASK4                     ((1 << (RISCV_NUM_INTERRUPTS - 96)) - 1)
#endif
#if RISCV_NUM_INTERRUPTS >= 160
#define CRT0_PFIC_MASK5                     0xFFFFFFFF
#elif RISCV_NUM_INTERRUPTS > 128
#define CRT0_PFIC_MASK5                     ((1 << (RISCV_NUM_INTERRUPTS - 128)) - 1)
#endif

/* On the second core of a dual core device the interrupts from number 32 on
   can already be in use by the first core, which has initialized them: their
   enable, pending and priority registers are shared and are left alone.*/
#if defined(RISCV_QINGKE_SHARED_PFIC) && (RISCV_QINGKE_SHARED_PFIC == 1)
#define CRT0_SHARED_PFIC                    TRUE
#define CRT0_PFIC_PRIO_WORDS                8
#else
#define CRT0_SHARED_PFIC                    FALSE
#define CRT0_PFIC_PRIO_WORDS                ((RISCV_NUM_INTERRUPTS + 3) / 4)
#endif

/* The lowest priority level, in every byte of a word.*/
#define CRT0_PFIC_LOWEST                                                    \
  ((0xFF & ~(0xFF >> RISCV_PFIC_PRIORITY_BITS)) * 0x01010101)

/**
 * @brief   Stack initialization switch.
 */
#if !defined(CRT0_INIT_STACKS) || defined(__DOXYGEN__)
#define CRT0_INIT_STACKS                    TRUE
#endif

/**
 * @brief   Stack fill pattern.
 */
#if !defined(CRT0_STACKS_FILL_PATTERN) || defined(__DOXYGEN__)
#define CRT0_STACKS_FILL_PATTERN            0x55555555
#endif

/**
 * @brief   DATA segment initialization switch.
 */
#if !defined(CRT0_INIT_DATA) || defined(__DOXYGEN__)
#define CRT0_INIT_DATA                      TRUE
#endif

/**
 * @brief   BSS segment initialization switch.
 */
#if !defined(CRT0_INIT_BSS) || defined(__DOXYGEN__)
#define CRT0_INIT_BSS                       TRUE
#endif

/**
 * @brief   Constructors invocation switch.
 */
#if !defined(CRT0_CALL_CONSTRUCTORS) || defined(__DOXYGEN__)
#define CRT0_CALL_CONSTRUCTORS              TRUE
#endif

/**
 * @brief   Destructors invocation switch.
 */
#if !defined(CRT0_CALL_DESTRUCTORS) || defined(__DOXYGEN__)
#define CRT0_CALL_DESTRUCTORS               TRUE
#endif

/*===========================================================================*/
/* Code section.                                                             */
/*===========================================================================*/

#if !defined(__DOXYGEN__)

                .section .init, "ax", @progbits
                .balign 4
                .globl  _crt0_entry
                .type   _crt0_entry, @function
_crt0_entry:
                /* Entered in thread mode, at the address the image is
                   linked for. The nesting state of the PFIC cannot be
                   written: an entry from inside an interrupt handler is
                   not undone here. */

                /* Disable interrupts globally */
                csrci   mstatus, 0x8            /* Clear MIE bit */
#if RISCV_QINGKE_MASK_FENCE == 1
                fence.i
#endif

                /* Set up the global pointer gp for linker relaxation. */
                .option push
                .option norelax
                la      gp, __global_pointer$
                .option pop

                /* Set up the stack pointer sp */
                la      sp, __process_stack_end__

                /* Core setup, the reset values of the QingKe custom CSRs
                   are never relied upon. */
                li      t0, CRT0_CORECFGR_INIT
                csrw    CSR_CORECFGR, t0
                li      t0, CRT0_INTSYSCR_INIT
                csrw    CSR_INTSYSCR, t0
#if RISCV_QINGKE_HAS_INESTCR == 1
                li      t0, CRT0_INESTCR_INIT
                csrw    CSR_INESTCR, t0
#endif

#if defined(RISCV_QINGKE_CACHE_STRATEGY)
                /* Instruction cache strategy. The reset does not
                   invalidate it: the lines of the image that was running
                   before are still there and would be executed. */
                li      t0, RISCV_QINGKE_CACHE_SIZE
1:
                addi    t0, t0, -RISCV_QINGKE_CACHE_LINE_SIZE
                ori     t1, t0, RISCV_QINGKE_CACHE_INVALIDATE
                csrw    CSR_OPCACHE, t1
                bnez    t0, 1b
                fence.i
                li      t0, RISCV_QINGKE_CACHE_STRATEGY
                csrw    CSR_CACHE_STRTG, t0
                fence.i
#endif

                /* Machine mode, interrupts disabled. */
                li      t0, MSTATUS_MPP_M
                csrw    mstatus, t0

                /* Set up the trap vector (mode=3: vectored, the table
                   holds absolute addresses). */
                la      t0, _vectors
                ori     t0, t0, 3
                csrw    mtvec, t0

                /* Initialize mscratch with the ISR stack top, it lives
                   there while a thread is running. */
                la      t0, __main_stack_end__
                csrw    mscratch, t0

                /* No interrupt threshold, as after a reset: a boot loader
                   could have left one. */
                li      t0, 0xE000E040          /* PFIC ITHRESDR */
                sw      zero, 0(t0)

                /* No sleep on interrupt return, no deep sleep, no WFE mode
                   for WFI and no event on a pending interrupt, as after a
                   reset: a boot loader could have left one set. Writing
                   zero to the reset bit has no effect. */
                li      t0, 0xE000ED10          /* PFIC SCTLR */
                sw      zero, 0(t0)

                /* No interrupt source enabled or pending and no VTF channel
                   in use, as after a reset: a boot loader could have left
                   some. The entries below number 12 are not touched. The
                   reference manual asks for a fence.i after masking
                   interrupts through the PFIC. */
                li      t0, 0xE000E000          /* PFIC */
                li      t1, CRT0_PFIC_MASK1     /* Numbers 12 to 31 */
                sw      t1, 0x180(t0)           /* IRER1 */
                sw      t1, 0x280(t0)           /* IPRR1 */
#if CRT0_SHARED_PFIC == FALSE
                li      t1, CRT0_PFIC_MASK2     /* Numbers 32 to 63 */
                sw      t1, 0x184(t0)           /* IRER2 */
                sw      t1, 0x284(t0)           /* IPRR2 */
#if defined(CRT0_PFIC_MASK3)
                li      t1, CRT0_PFIC_MASK3     /* Numbers 64 to 95 */
                sw      t1, 0x188(t0)           /* IRER3 */
                sw      t1, 0x288(t0)           /* IPRR3 */
#endif
#if defined(CRT0_PFIC_MASK4)
                li      t1, CRT0_PFIC_MASK4     /* Numbers 96 to 127 */
                sw      t1, 0x18C(t0)           /* IRER4 */
                sw      t1, 0x28C(t0)           /* IPRR4 */
#endif
#if defined(CRT0_PFIC_MASK5)
                li      t1, CRT0_PFIC_MASK5     /* Numbers 128 and up */
                sw      t1, 0x190(t0)           /* IRER5 */
                sw      t1, 0x290(t0)           /* IPRR5 */
#endif
#endif /* CRT0_SHARED_PFIC == FALSE */
                sw      zero, 0x060(t0)         /* VTFADDRR0 */
                sw      zero, 0x064(t0)         /* VTFADDRR1 */
                sw      zero, 0x068(t0)         /* VTFADDRR2 */
                sw      zero, 0x06C(t0)         /* VTFADDRR3 */
                fence.i

                /* All programmable interrupt priorities default to the
                   lowest level, the reset value is the highest one. The
                   reference manual gives the priorities of the entries
                   2, 3, 5, 8 and 9 as fixed. */
                li      t0, 0xE000E400          /* PFIC priority bytes */
                li      t1, CRT0_PFIC_LOWEST
                li      t2, CRT0_PFIC_PRIO_WORDS
.Lprioloop:
                sw      t1, 0(t0)
                addi    t0, t0, 4
                addi    t2, t2, -1
                bnez    t2, .Lprioloop

#if defined(RISCV_QINGKE_HAS_ITCM) && (RISCV_QINGKE_HAS_ITCM == 1)
                /* Code of the instruction RAM, copied before any function is
                   called: all of them can be there. */
                la      t0, __textitcm_base__
                la      t1, __itcm_base__
                la      t2, __itcm_end__
.Litcmloop:
                bgeu    t1, t2, .Litcmloop_done
                lw      t3, 0(t0)
                sw      t3, 0(t1)
                addi    t0, t0, 4
                addi    t1, t1, 4
                j       .Litcmloop
.Litcmloop_done:
                fence.i
#endif

#if CRT0_INIT_CORE == TRUE
                /* Architecture-dependent core initialization. */
                call    __cpu_init
#endif /* CRT0_INIT_CORE == TRUE */

                /* Board code can access registers here. Stack filling,
                   data and RAM code copies and BSS clearing still follow.
                   Keep any state needed across that work in .noinit. */
                call    __early_init

#if CRT0_INIT_STACKS == TRUE
                /* Main Stack initialization */
                li      t0, CRT0_STACKS_FILL_PATTERN
                la      t1, __main_stack_base__
                la      t2, __main_stack_end__
.Lmsloop:
                bgeu    t1, t2, .Lmsloop_done
                sw      t0, 0(t1)
                addi    t1, t1, 4
                j       .Lmsloop
.Lmsloop_done:

                /* Process Stack initialization. */
                la      t1, __process_stack_base__
                la      t2, __process_stack_end__
.Lpsloop:
                bgeu    t1, t2, .Lpsloop_done
                sw      t0, 0(t1)
                addi    t1, t1, 4
                j       .Lpsloop
.Lpsloop_done:
#endif /* CRT0_INIT_STACKS == TRUE */

#if CRT0_INIT_DATA == TRUE
                /* Data segment initialization from flash to RAM.
                   Note: Assumes size is a multiple of 4 bytes. */
                la      t0, __textdata_base__   /* Source in flash */
                la      t1, __data_base__       /* Destination start */
                la      t2, __data_end__        /* Destination end */
.Ldloop:
                bgeu    t1, t2, .Ldloop_done
                lw      t3, 0(t0)
                sw      t3, 0(t1)
                addi    t0, t0, 4
                addi    t1, t1, 4
                j       .Ldloop
.Ldloop_done:
                /* The data segment can contain code meant to run from RAM,
                   the instruction stream is synchronized after the copy.*/
                fence.i
#endif /* CRT0_INIT_DATA == TRUE */

#if CRT0_INIT_BSS == TRUE
                /* Zero fill BSS segment initialization */
                la      t0, __bss_base__
                la      t1, __bss_end__
.Lbloop:
                bgeu    t0, t1, .Lbloop_done
                sw      zero, 0(t0)
                addi    t0, t0, 4
                j       .Lbloop
.Lbloop_done:
#endif /* CRT0_INIT_BSS == TRUE */

                /* RAM code is now executable. Boards that must change
                   flash timing from SRAM do so here, before constructors. */
                call    __late_init

#if CRT0_CALL_CONSTRUCTORS == TRUE
                /* Pre-initialization functions invocation. */
                la      s0, __preinit_array_base__
                la      s1, __preinit_array_end__
.Lpreinitloop:
                bgeu    s0, s1, .Lpreinitloop_done
                lw      t0, 0(s0)
                jalr    t0
                addi    s0, s0, 4
                j       .Lpreinitloop
.Lpreinitloop_done:

                /* Constructors invocation. */
                la      s0, __init_array_base__
                la      s1, __init_array_end__
.Linitloop:
                bgeu    s0, s1, .Linitloop_done
                lw      t0, 0(s0)
                jalr    t0
                addi    s0, s0, 4
                j       .Linitloop
.Linitloop_done:
#endif /* CRT0_CALL_CONSTRUCTORS == TRUE */

                /* Call main program. Return value is in a0. */
                call    main

#if CRT0_CALL_DESTRUCTORS == TRUE
                /* Destructors invocation, the array is walked backward so
                   destructors run in reverse order of constructors. */
                la      s0, __fini_array_base__
                la      s1, __fini_array_end__
.Lfiniloop:
                bgeu    s0, s1, .Lfiniloop_done
                addi    s1, s1, -4
                lw      t0, 0(s1)
                jalr    t0
                j       .Lfiniloop
.Lfiniloop_done:
#endif /* CRT0_CALL_DESTRUCTORS == TRUE */

                /* Exit handler */
#if defined(RISCV_QINGKE_HAS_ITCM) && (RISCV_QINGKE_HAS_ITCM == 1)
                tail    __default_exit          /* Can be far, in the ITCM */
#else
                j       __default_exit
#endif

                .size   _crt0_entry, . - _crt0_entry

/*===========================================================================*/
/* Default weak handlers.                                                    */
/*===========================================================================*/

                .section .text, "ax", @progbits

                /* Default __cpu_init - can be overridden by the port. */
                .weak   __cpu_init
                .type   __cpu_init, @function
__cpu_init:
                ret
                .size   __cpu_init, . - __cpu_init

                /* Default __early_init - can be overridden by board code. */
                .weak   __early_init
                .type   __early_init, @function
__early_init:
                ret
                .size   __early_init, . - __early_init

                /* Default __late_init - can be overridden by board code. */
                .weak   __late_init
                .type   __late_init, @function
__late_init:
                ret
                .size   __late_init, . - __late_init

                /* Default exit handler - infinite loop. */
                .weak   __default_exit
                .type   __default_exit, @function
__default_exit:
                j       __default_exit
                .size   __default_exit, . - __default_exit

#endif /* !defined(__DOXYGEN__) */

/** @} */
