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
 * @file    RISCV-QINGKE/chcore.c
 * @brief   RISC-V QingKe port code.
 *
 * @addtogroup RISCV_QINGKE_CORE
 * @{
 */

#include <stddef.h>

#include "ch.h"

/*===========================================================================*/
/* Module local definitions.                                                 */
/*===========================================================================*/

/* Compile-time verification of all layouts shared with assembly code.*/
_Static_assert(sizeof (struct port_extctx) == PORT_EXTCTX_SIZE,
               "invalid external context size");
_Static_assert((PORT_EXTCTX_SIZE % PORT_STACK_ALIGN) == 0U,
               "external context size not stack aligned");
_Static_assert(offsetof(struct port_extctx, ra) == PORT_EXTCTX_RA_OFFSET,
               "invalid ra offset");
_Static_assert(offsetof(struct port_extctx, t0) == PORT_EXTCTX_T0_OFFSET,
               "invalid t0 offset");
_Static_assert(offsetof(struct port_extctx, t1) == PORT_EXTCTX_T1_OFFSET,
               "invalid t1 offset");
_Static_assert(offsetof(struct port_extctx, t2) == PORT_EXTCTX_T2_OFFSET,
               "invalid t2 offset");
_Static_assert(offsetof(struct port_extctx, a0) == PORT_EXTCTX_A0_OFFSET,
               "invalid a0 offset");
_Static_assert(offsetof(struct port_extctx, a7) == PORT_EXTCTX_A7_OFFSET,
               "invalid a7 offset");
_Static_assert(offsetof(struct port_extctx, t3) == PORT_EXTCTX_T3_OFFSET,
               "invalid t3 offset");
_Static_assert(offsetof(struct port_extctx, t6) == PORT_EXTCTX_T6_OFFSET,
               "invalid t6 offset");
_Static_assert(offsetof(struct port_extctx, mepc) == PORT_EXTCTX_MEPC_OFFSET,
               "invalid mepc offset");
_Static_assert(offsetof(struct port_extctx, mstatus) ==
               PORT_EXTCTX_MSTATUS_OFFSET, "invalid mstatus offset");
_Static_assert(offsetof(struct port_extctx, ithresdr) ==
               PORT_EXTCTX_ITHRESDR_OFFSET, "invalid ithresdr offset");
_Static_assert(offsetof(struct port_extctx, _pad) == PORT_EXTCTX_PAD_OFFSET,
               "invalid external context pad offset");
_Static_assert(sizeof (struct port_intctx) == PORT_INTCTX_SIZE,
               "invalid internal context size");
_Static_assert((PORT_INTCTX_SIZE % PORT_STACK_ALIGN) == 0U,
               "internal context size not stack aligned");
_Static_assert(offsetof(struct port_intctx, ra) == PORT_INTCTX_RA_OFFSET,
               "invalid internal ra offset");
_Static_assert(offsetof(struct port_intctx, s0) == PORT_INTCTX_S0_OFFSET,
               "invalid s0 offset");
_Static_assert(offsetof(struct port_intctx, s1) == PORT_INTCTX_S1_OFFSET,
               "invalid s1 offset");
_Static_assert(offsetof(struct port_intctx, s11) == PORT_INTCTX_S11_OFFSET,
               "invalid s11 offset");
_Static_assert(offsetof(struct port_intctx, _pad) == PORT_INTCTX_PAD_OFFSET,
               "invalid internal context pad offset");
_Static_assert(offsetof(struct port_context, sp) == 0U,
               "invalid port context layout");
_Static_assert(offsetof(thread_t, ctx) == PORT_CONTEXT_OFFSET,
               "invalid thread context offset");
_Static_assert(sizeof (port_stkline_t) == PORT_STACK_ALIGN,
               "invalid stack line size");

_Static_assert(offsetof(struct port_extctx, a1) == PORT_EXTCTX_A1_OFFSET,
               "invalid a1 offset");
_Static_assert(offsetof(struct port_extctx, a2) == PORT_EXTCTX_A2_OFFSET,
               "invalid a2 offset");
_Static_assert(offsetof(struct port_extctx, a3) == PORT_EXTCTX_A3_OFFSET,
               "invalid a3 offset");
_Static_assert(offsetof(struct port_extctx, a4) == PORT_EXTCTX_A4_OFFSET,
               "invalid a4 offset");
_Static_assert(offsetof(struct port_extctx, a5) == PORT_EXTCTX_A5_OFFSET,
               "invalid a5 offset");
_Static_assert(offsetof(struct port_extctx, a6) == PORT_EXTCTX_A6_OFFSET,
               "invalid a6 offset");
_Static_assert(offsetof(struct port_extctx, t4) == PORT_EXTCTX_T4_OFFSET,
               "invalid t4 offset");
_Static_assert(offsetof(struct port_extctx, t5) == PORT_EXTCTX_T5_OFFSET,
               "invalid t5 offset");
_Static_assert(offsetof(struct port_intctx, s2) == PORT_INTCTX_S2_OFFSET,
               "invalid s2 offset");
_Static_assert(offsetof(struct port_intctx, s3) == PORT_INTCTX_S3_OFFSET,
               "invalid s3 offset");
_Static_assert(offsetof(struct port_intctx, s4) == PORT_INTCTX_S4_OFFSET,
               "invalid s4 offset");
_Static_assert(offsetof(struct port_intctx, s5) == PORT_INTCTX_S5_OFFSET,
               "invalid s5 offset");
_Static_assert(offsetof(struct port_intctx, s6) == PORT_INTCTX_S6_OFFSET,
               "invalid s6 offset");
_Static_assert(offsetof(struct port_intctx, s7) == PORT_INTCTX_S7_OFFSET,
               "invalid s7 offset");
_Static_assert(offsetof(struct port_intctx, s8) == PORT_INTCTX_S8_OFFSET,
               "invalid s8 offset");
_Static_assert(offsetof(struct port_intctx, s9) == PORT_INTCTX_S9_OFFSET,
               "invalid s9 offset");
_Static_assert(offsetof(struct port_intctx, s10) == PORT_INTCTX_S10_OFFSET,
               "invalid s10 offset");

/*===========================================================================*/
/* Module exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   Cause, program counter and trap value of the last exception.
 * @note    Meant to be inspected with a debugger after a halt.
 */
volatile uint32_t __port_exception_info[3];

/**
 * @brief   Kernel lock state while in an interrupt handler.
 * @note    Handlers of the kernel class cannot preempt each other and change
 *          neither @p MIE nor the threshold, the hardware state cannot tell
 *          a locked handler from an unlocked one.
 */
bool __port_isr_locked;

/*===========================================================================*/
/* Module local types.                                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Module local variables.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Module local functions.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Module interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Module exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Port-related initialization code.
 * @details The core SysTick is started as a free running counter clocked by
 *          HCLK, it is the realtime counter. A counter already running in
 *          that same mode, for example started by a system tick driver, is
 *          left alone.
 *
 * @param[in, out] oip  pointer to the @p os_instance_t structure
 *
 * @notapi
 */
void port_init(os_instance_t *oip) {
  uint32_t ctlr;

  (void)oip;

  /* The thread start code is referred to from here as well: port_init() is
     always linked, an image that creates no thread is then also refused
     when C and assembly are built for different modes, see chcore.h.*/
  __asm__ volatile ("" : : "r" (__port_thread_start));

#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE
  /* Advanced mode: hardware stacking, one level of nesting, one preemption
     bit. Interrupts are still globally disabled here.*/
#if RISCV_QINGKE_HAS_INESTCR == 1
  __asm__ volatile ("csrw %0, %1" : : "i" (CSR_INESTCR), "r" (1U));
#endif
  __asm__ volatile ("csrw %0, %1"
                    : : "i" (CSR_INTSYSCR),
                        "r" (RISCV_QINGKE_INTSYSCR_ADVANCED));
#endif

  /* The kernel requires its own interrupts to be disabled during
     initialization.*/
  port_suspend();

  /* A SysTick already running free on HCLK, counting up without reload, is
     adopted as it is: a system tick driver may own its compare register.
     Any other setting would break the realtime counter and is replaced.*/
  ctlr = QINGKE_STK(QINGKE_STK_CTLR) &
         (QINGKE_STK_CTLR_STE | QINGKE_STK_CTLR_STCLK |
          QINGKE_STK_CTLR_STRE | QINGKE_STK_CTLR_MODE);
  if (ctlr != (QINGKE_STK_CTLR_STE | QINGKE_STK_CTLR_STCLK)) {
    QINGKE_STK(QINGKE_STK_CTLR) = 0U;
#if defined(RISCV_QINGKE_STK_INDEX)
    /* Dual core device, the register also holds the flag of the SysTick
       used by the other core.*/
    QINGKE_STK(QINGKE_STK_SR)   = QINGKE_STK(QINGKE_STK_SR) &
                                  ~QINGKE_STK_SR_CNTIF;
#else
    QINGKE_STK(QINGKE_STK_SR)   = 0U;
#endif
    QINGKE_STK(QINGKE_STK_CMP)  = 0xFFFFFFFFU;
    QINGKE_STK(QINGKE_STK_CNT)  = 0U;
#if RISCV_QINGKE_STK_64BIT == 1
    QINGKE_STK(QINGKE_STK_CMPH) = 0xFFFFFFFFU;
    QINGKE_STK(QINGKE_STK_CNTH) = 0U;
#endif
    QINGKE_STK(QINGKE_STK_CTLR) = QINGKE_STK_CTLR_STE | QINGKE_STK_CTLR_STCLK;
  }
}

/**
 * @brief   Unhandled exception handler.
 * @details Records the trap and stops the system.
 * @note    Called from @p __port_exc_entry on the interrupt stack.
 *
 * @param[in] mcause    the @p mcause CSR
 * @param[in] mepc      the @p mepc CSR
 * @param[in] mtval     the @p mtval CSR
 *
 * @notapi
 */
void __port_unhandled_exception(uint32_t mcause, uint32_t mepc,
                                uint32_t mtval) {

  __port_exception_info[0] = mcause;
  __port_exception_info[1] = mepc;
  __port_exception_info[2] = mtval;

  chSysHalt("unhandled exception");
}

/** @} */
