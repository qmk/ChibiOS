/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    This file is part of ChibiOS.

    ChibiOS is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation version 3 of the License.

    ChibiOS is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/**
 * @file    RISCV-QINGKE/compilers/GCC/chcoreasm.S
 * @brief   RISC-V QingKe port low level code.
 *
 * @addtogroup RISCV_QINGKE_GCC_CORE
 * @{
 */

#if !defined(FALSE) || defined(__DOXYGEN__)
#define FALSE   0
#endif

#if !defined(TRUE) || defined(__DOXYGEN__)
#define TRUE    1
#endif

#define _FROM_ASM_
#include "chlicense.h"
#include "chconf.h"
#if defined(_CHIBIOS_RT_CONF_)
/* License-related restrictions are applied on top of chconf.h exactly as
   ch.h does, the options tested here must match those seen by C code.*/
#include "chrestrictions.h"
#endif
#include "chcore.h"

#if !defined(__DOXYGEN__)

                .text

/*--------------------------------------------------------------------------*
 * Performs a context switch between two threads.
 *
 * void __port_switch(thread_t *ntp, thread_t *otp)
 *
 * Arguments:
 *   a0 = ntp (new thread pointer)
 *   a1 = otp (old thread pointer)
 *--------------------------------------------------------------------------*/
                .balign 4
                .globl  __port_switch
                .type   __port_switch, @function
__port_switch:
                /* Save callee saved registers */
                addi    sp, sp, -PORT_INTCTX_SIZE
                sw      ra, PORT_INTCTX_RA_OFFSET(sp)
                sw      s0, PORT_INTCTX_S0_OFFSET(sp)
                sw      s1, PORT_INTCTX_S1_OFFSET(sp)
                sw      s2, PORT_INTCTX_S2_OFFSET(sp)
                sw      s3, PORT_INTCTX_S3_OFFSET(sp)
                sw      s4, PORT_INTCTX_S4_OFFSET(sp)
                sw      s5, PORT_INTCTX_S5_OFFSET(sp)
                sw      s6, PORT_INTCTX_S6_OFFSET(sp)
                sw      s7, PORT_INTCTX_S7_OFFSET(sp)
                sw      s8, PORT_INTCTX_S8_OFFSET(sp)
                sw      s9, PORT_INTCTX_S9_OFFSET(sp)
                sw      s10, PORT_INTCTX_S10_OFFSET(sp)
                sw      s11, PORT_INTCTX_S11_OFFSET(sp)

                /* Store current sp in old thread's context */
                sw      sp, PORT_CONTEXT_OFFSET(a1)

                /* Load new thread's sp from its context */
                lw      sp, PORT_CONTEXT_OFFSET(a0)

                /* Restore callee saved registers and return */
                lw      ra, PORT_INTCTX_RA_OFFSET(sp)
                lw      s0, PORT_INTCTX_S0_OFFSET(sp)
                lw      s1, PORT_INTCTX_S1_OFFSET(sp)
                lw      s2, PORT_INTCTX_S2_OFFSET(sp)
                lw      s3, PORT_INTCTX_S3_OFFSET(sp)
                lw      s4, PORT_INTCTX_S4_OFFSET(sp)
                lw      s5, PORT_INTCTX_S5_OFFSET(sp)
                lw      s6, PORT_INTCTX_S6_OFFSET(sp)
                lw      s7, PORT_INTCTX_S7_OFFSET(sp)
                lw      s8, PORT_INTCTX_S8_OFFSET(sp)
                lw      s9, PORT_INTCTX_S9_OFFSET(sp)
                lw      s10, PORT_INTCTX_S10_OFFSET(sp)
                lw      s11, PORT_INTCTX_S11_OFFSET(sp)
                addi    sp, sp, PORT_INTCTX_SIZE
                ret

                .size   __port_switch, . - __port_switch

/*--------------------------------------------------------------------------*
 * Start a thread by invoking its work function.
 *
 * Threads execution starts here, the code leaves the system critical zone
 * and then jumps into the thread function passed in register S0. The
 * register S1 contains the thread parameter. The function chThdExit() is
 * called on thread function return.
 *--------------------------------------------------------------------------*/
                .balign 4
                .globl  __port_thread_start
                .type   __port_thread_start, @function
__port_thread_start:
#if CH_DBG_SYSTEM_STATE_CHECK
                call    __dbg_check_unlock
#endif
#if CH_DBG_STATISTICS
                call    __stats_stop_measure_crit_thd
#endif
                /* Leaving the kernel critical zone the thread starts in */
#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE
                csrsi   mstatus, 0x8            /* Set MIE bit */
#else
                li      t0, QINGKE_PFIC_BASE
                sw      zero, QINGKE_PFIC_ITHRESDR(t0)
#endif

                /* Call thread function: pf(arg) where pf=s0, arg=s1 */
                mv      a0, s1                  /* arg */
                jalr    s0                      /* pf(arg) */

                /* Thread function returned exit thread */
                li      a0, 0                   /* MSG_OK */
                call    chThdExit

                /* Here be dragons: should never get here */
1:              j       1b

                .size   __port_thread_start, . - __port_thread_start

/*--------------------------------------------------------------------------*
 * Common interrupt entry.
 *
 * All the interrupt slots of the hardware vector table point here. The
 * handler is a plain C function looked up, by interrupt number, in the
 * software table _irq_vectors. Handlers run on the interrupt stack, whose
 * top is kept in MSCRATCH while a thread is running.
 * Compact mode: interrupts nesting is off, a handler cannot be preempted
 * by another maskable interrupt, there is exactly one interrupt level. The
 * QingKe V4 keeps MIE set in a handler, the PFIC does the masking, so MIE
 * is not a reliable indication of it.
 * Advanced mode: interrupts nesting is on. The interrupts dispatched here
 * are those of the kernel class, which do not preempt each other. Those of
 * the fast class must reach their handlers through the VTF channels, never
 * through this code, they can preempt it and the handlers it calls.
 *--------------------------------------------------------------------------*/
                .balign 4
                .globl  __port_irq_entry
                .type   __port_irq_entry, @function
#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE
__port_irq_entry:
                /* Save all caller saved registers, MEPC and MSTATUS in a
                   port_extctx frame on the interrupted stack */
                addi    sp, sp, -PORT_EXTCTX_SIZE
                sw      ra, PORT_EXTCTX_RA_OFFSET(sp)
                sw      t0, PORT_EXTCTX_T0_OFFSET(sp)
                sw      t1, PORT_EXTCTX_T1_OFFSET(sp)
                sw      t2, PORT_EXTCTX_T2_OFFSET(sp)
                sw      a0, PORT_EXTCTX_A0_OFFSET(sp)
                sw      a1, PORT_EXTCTX_A1_OFFSET(sp)
                sw      a2, PORT_EXTCTX_A2_OFFSET(sp)
                sw      a3, PORT_EXTCTX_A3_OFFSET(sp)
                sw      a4, PORT_EXTCTX_A4_OFFSET(sp)
                sw      a5, PORT_EXTCTX_A5_OFFSET(sp)
                sw      a6, PORT_EXTCTX_A6_OFFSET(sp)
                sw      a7, PORT_EXTCTX_A7_OFFSET(sp)
                sw      t3, PORT_EXTCTX_T3_OFFSET(sp)
                sw      t4, PORT_EXTCTX_T4_OFFSET(sp)
                sw      t5, PORT_EXTCTX_T5_OFFSET(sp)
                sw      t6, PORT_EXTCTX_T6_OFFSET(sp)
                csrr    t0, mepc
                sw      t0, PORT_EXTCTX_MEPC_OFFSET(sp)
                csrr    t0, mstatus
                sw      t0, PORT_EXTCTX_MSTATUS_OFFSET(sp)

                /* To the interrupt stack, MSCRATCH keeps the thread sp */
                csrrw   sp, mscratch, sp

                /* Handler lookup by interrupt number */
                csrr    t0, mcause
                andi    t0, t0, 0xFF
                slli    t0, t0, 2
                la      t1, _irq_vectors
                add     t1, t1, t0
                lw      t1, 0(t1)
                jalr    t1

                /* No other interrupt can be taken, the scheduler state
                   cannot change between this test and the final MRET */
                call    chSchIsPreemptionRequired

                /* Back to the thread stack, MSCRATCH holds the interrupt
                   stack top again */
                csrrw   sp, mscratch, sp
                bnez    a0, 1f

                /* No preemption: restore the frame and return. This is also
                   the final return of __port_switch_from_isr */
                .globl  __port_exit_from_isr
                .type   __port_exit_from_isr, @function
__port_exit_from_isr:
                /* MIE is restored by the MRET from MPIE. The QingKe V4
                   saves MSTATUS with MIE set: written back as it is, it
                   would open interrupts here on the return from
                   __port_switch_from_isr, in thread mode, and an interrupt
                   taken before the MRET would overwrite MEPC */
                lw      t0, PORT_EXTCTX_MSTATUS_OFFSET(sp)
                andi    t0, t0, ~MSTATUS_MIE
                csrw    mstatus, t0
                lw      t0, PORT_EXTCTX_MEPC_OFFSET(sp)
                csrw    mepc, t0
                lw      ra, PORT_EXTCTX_RA_OFFSET(sp)
                lw      t0, PORT_EXTCTX_T0_OFFSET(sp)
                lw      t1, PORT_EXTCTX_T1_OFFSET(sp)
                lw      t2, PORT_EXTCTX_T2_OFFSET(sp)
                lw      a0, PORT_EXTCTX_A0_OFFSET(sp)
                lw      a1, PORT_EXTCTX_A1_OFFSET(sp)
                lw      a2, PORT_EXTCTX_A2_OFFSET(sp)
                lw      a3, PORT_EXTCTX_A3_OFFSET(sp)
                lw      a4, PORT_EXTCTX_A4_OFFSET(sp)
                lw      a5, PORT_EXTCTX_A5_OFFSET(sp)
                lw      a6, PORT_EXTCTX_A6_OFFSET(sp)
                lw      a7, PORT_EXTCTX_A7_OFFSET(sp)
                lw      t3, PORT_EXTCTX_T3_OFFSET(sp)
                lw      t4, PORT_EXTCTX_T4_OFFSET(sp)
                lw      t5, PORT_EXTCTX_T5_OFFSET(sp)
                lw      t6, PORT_EXTCTX_T6_OFFSET(sp)
                addi    sp, sp, PORT_EXTCTX_SIZE
                mret

                /* A preemption is required. The interrupt is ended with an
                   MRET into __port_switch_from_isr, in thread mode and with
                   interrupts kept disabled (MPP = M, MPIE = 0), the saved
                   frame stays on the thread stack */
1:
                la      t0, __port_switch_from_isr
                csrw    mepc, t0
                li      t0, MSTATUS_MPP_M
                csrw    mstatus, t0
                mret

                .size   __port_irq_entry, . - __port_irq_entry

/*--------------------------------------------------------------------------*
 * Post-IRQ switch code.
 *
 * Interrupt handlers return here for context switching. This code runs in
 * thread mode with interrupts disabled, the PFIC considers the interrupt
 * finished. The second MRET, executed outside of any trap, resumes the
 * preempted thread from its saved frame.
 *--------------------------------------------------------------------------*/
                .balign 4
                .globl  __port_switch_from_isr
                .type   __port_switch_from_isr, @function
__port_switch_from_isr:
#if CH_DBG_STATISTICS
                call    __stats_start_measure_crit_thd
#endif
#if CH_DBG_SYSTEM_STATE_CHECK
                call    __dbg_check_lock
#endif
                /* Perform the context switch via scheduler */
                call    chSchDoPreemption
#if CH_DBG_SYSTEM_STATE_CHECK
                call    __dbg_check_unlock
#endif
#if CH_DBG_STATISTICS
                call    __stats_stop_measure_crit_thd
#endif
                j       __port_exit_from_isr

                .size   __port_switch_from_isr, . - __port_switch_from_isr

#else /* RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE */
__port_irq_entry:
                /* The hardware has already stacked the caller saved
                   registers. Interrupts of the fast class can preempt this
                   code at any point, they preserve every register and never
                   touch MSCRATCH. Measured on a CH32V205, the manuals do
                   not state it: after a nested interrupt MCAUSE is still
                   the one of this handler, MEPC and MSTATUS still hold
                   what this code has written */

                /* To the interrupt stack, MSCRATCH keeps the thread sp */
                csrrw   sp, mscratch, sp

                /* Handler lookup by interrupt number */
                csrr    t0, mcause
                andi    t0, t0, 0xFF
                slli    t0, t0, 2
                la      t1, _irq_vectors
                add     t1, t1, t0
                lw      t1, 0(t1)
                jalr    t1

                /* Interrupts of the kernel class cannot nest, the scheduler
                   state cannot change between this test and the MRET */
                call    chSchIsPreemptionRequired

                /* Back to the thread stack, MSCRATCH holds the interrupt
                   stack top again */
                csrrw   sp, mscratch, sp
                bnez    a0, 1f

                /* No preemption: the hardware restores the registers */
                mret

                /* A preemption is required. The frame is allocated on the
                   thread stack, the return address and the threshold of
                   the preempted thread are saved in it, the kernel lock is
                   taken, then the interrupt is ended with an MRET into
                   __port_switch_from_isr: the hardware restores the
                   registers of the preempted thread, which are saved there
                   by software.
                   The threshold of the preempted thread is not always zero:
                   an interrupt can still be taken in the two instruction
                   slots after the threshold write of port_lock(), the
                   thread then owns the kernel lock already and must find it
                   again when it is resumed */
1:
                addi    sp, sp, -PORT_EXTCTX_SIZE
                csrr    t0, mepc
                sw      t0, PORT_EXTCTX_MEPC_OFFSET(sp)
                li      t0, QINGKE_PFIC_BASE
                lw      t1, QINGKE_PFIC_ITHRESDR(t0)
                sw      t1, PORT_EXTCTX_ITHRESDR_OFFSET(sp)
                li      t1, RISCV_QINGKE_KERNEL_THRESHOLD
                sw      t1, QINGKE_PFIC_ITHRESDR(t0)
                la      t0, __port_switch_from_isr
                csrw    mepc, t0
                li      t0, 0x1888              /* MPP = M, MPIE, MIE */
                csrw    mstatus, t0
                mret
                .size   __port_irq_entry, . - __port_irq_entry

/*--------------------------------------------------------------------------*
 * Post-IRQ switch code, advanced mode.
 *
 * Runs in thread mode with the kernel lock held and the fast class
 * enabled. The registers are those of the preempted thread, just restored
 * by the hardware.
 *--------------------------------------------------------------------------*/
                .balign 4
                .globl  __port_switch_from_isr
                .type   __port_switch_from_isr, @function
__port_switch_from_isr:
                sw      ra, PORT_EXTCTX_RA_OFFSET(sp)
                sw      t0, PORT_EXTCTX_T0_OFFSET(sp)
                sw      t1, PORT_EXTCTX_T1_OFFSET(sp)
                sw      t2, PORT_EXTCTX_T2_OFFSET(sp)
                sw      a0, PORT_EXTCTX_A0_OFFSET(sp)
                sw      a1, PORT_EXTCTX_A1_OFFSET(sp)
                sw      a2, PORT_EXTCTX_A2_OFFSET(sp)
                sw      a3, PORT_EXTCTX_A3_OFFSET(sp)
                sw      a4, PORT_EXTCTX_A4_OFFSET(sp)
                sw      a5, PORT_EXTCTX_A5_OFFSET(sp)
                sw      a6, PORT_EXTCTX_A6_OFFSET(sp)
                sw      a7, PORT_EXTCTX_A7_OFFSET(sp)
                sw      t3, PORT_EXTCTX_T3_OFFSET(sp)
                sw      t4, PORT_EXTCTX_T4_OFFSET(sp)
                sw      t5, PORT_EXTCTX_T5_OFFSET(sp)
                sw      t6, PORT_EXTCTX_T6_OFFSET(sp)
#if CH_DBG_STATISTICS
                call    __stats_start_measure_crit_thd
#endif
#if CH_DBG_SYSTEM_STATE_CHECK
                call    __dbg_check_lock
#endif
                /* Perform the context switch via scheduler */
                call    chSchDoPreemption
#if CH_DBG_SYSTEM_STATE_CHECK
                call    __dbg_check_unlock
#endif
#if CH_DBG_STATISTICS
                call    __stats_stop_measure_crit_thd
#endif
                /* The threshold of the resumed thread is put back, which
                   releases the kernel lock unless that thread was preempted
                   while taking it, and the thread is resumed by an MRET
                   executed outside of any trap. Measured on a CH32V205, the
                   manuals do not state it: such an MRET does not pop the
                   hardware stack, the registers loaded here are kept.
                   MEPC and MSTATUS are not preserved across an interrupt
                   taken here, so all maskable interrupts are closed for
                   these few instructions and reopened by the MRET itself
                   (MPIE) */
                .globl  __port_exit_from_isr
                .type   __port_exit_from_isr, @function
__port_exit_from_isr:
                csrci   mstatus, 8
#if RISCV_QINGKE_MASK_FENCE == 1
                fence.i
#endif
                lw      t1, PORT_EXTCTX_ITHRESDR_OFFSET(sp)
                li      t0, QINGKE_PFIC_BASE
                sw      t1, QINGKE_PFIC_ITHRESDR(t0)
                lw      t0, PORT_EXTCTX_MEPC_OFFSET(sp)
                csrw    mepc, t0
                li      t0, 0x1880              /* MPP = M, MPIE */
                csrw    mstatus, t0
                lw      ra, PORT_EXTCTX_RA_OFFSET(sp)
                lw      t0, PORT_EXTCTX_T0_OFFSET(sp)
                lw      t1, PORT_EXTCTX_T1_OFFSET(sp)
                lw      t2, PORT_EXTCTX_T2_OFFSET(sp)
                lw      a0, PORT_EXTCTX_A0_OFFSET(sp)
                lw      a1, PORT_EXTCTX_A1_OFFSET(sp)
                lw      a2, PORT_EXTCTX_A2_OFFSET(sp)
                lw      a3, PORT_EXTCTX_A3_OFFSET(sp)
                lw      a4, PORT_EXTCTX_A4_OFFSET(sp)
                lw      a5, PORT_EXTCTX_A5_OFFSET(sp)
                lw      a6, PORT_EXTCTX_A6_OFFSET(sp)
                lw      a7, PORT_EXTCTX_A7_OFFSET(sp)
                lw      t3, PORT_EXTCTX_T3_OFFSET(sp)
                lw      t4, PORT_EXTCTX_T4_OFFSET(sp)
                lw      t5, PORT_EXTCTX_T5_OFFSET(sp)
                lw      t6, PORT_EXTCTX_T6_OFFSET(sp)
                addi    sp, sp, PORT_EXTCTX_SIZE
                mret
                .size   __port_switch_from_isr, . - __port_switch_from_isr
#endif /* RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE */

/*--------------------------------------------------------------------------*
 * Exceptions entry.
 *
 * All the exception slots of the hardware vector table point here.
 * Exceptions are not recoverable. The handler runs on the interrupt stack
 * so that a thread stack overflow can still be reported.
 *--------------------------------------------------------------------------*/
                .balign 4
                .globl  __port_exc_entry
                .type   __port_exc_entry, @function
__port_exc_entry:
                la      sp, __main_stack_end__
                csrr    a0, mcause
                csrr    a1, mepc
                csrr    a2, mtval
                call    __port_unhandled_exception

                /* Here be dragons: should never get here */
1:              j       1b

                .size   __port_exc_entry, . - __port_exc_entry

#endif /* !defined(__DOXYGEN__) */

/** @} */
