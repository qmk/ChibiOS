/*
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
 * @file    RISCV-QINGKE/hal_st_lld.c
 * @brief   QingKe SysTick ST Driver subsystem low level driver code.
 *
 * @addtogroup ST
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   Tick period in SysTick cycles.
 */
#define ST_PERIOD                           (ST_LLD_CLOCK / CH_CFG_ST_FREQUENCY)

/**
 * @brief   Compare match flag in the SysTick status register.
 * @note    Cleared by writing zero, the other bits are read/write.
 */
#define ST_SR_CNTIF                         1U

#if (RISCV_QINGKE_STK_64BIT == 1) || defined(__DOXYGEN__)
/**
 * @brief   Lag of an interrupt after the armed deadline, in cycles, beyond
 *          which the ticks are no longer caught up.
 * @details Well inside the 2^31 cycles the 32 bits deadline arithmetic can
 *          tell apart.
 */
#define ST_RESYNC_LAG                       (1U << 30)
#endif

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local types.                                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Counter value of the next tick.
 * @details The ticks are on a fixed grid, one period apart, whatever the
 *          time at which each one is served.
 */
static uint32_t st_deadline;

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if !defined(QINGKE_ST_SUPPRESS_ISR)
/**
 * @brief   SysTick interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(Vector30) {

  CH_IRQ_PROLOGUE();

  st_lld_serve_interrupt();

  CH_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level ST driver initialization.
 * @pre     The board clock hook has started a free-running up-counter
 *          on HCLK with reload disabled.
 * @note    This driver arms the compare before @p port_init() runs.
 *          If the port has to restart the counter, it resets the compare
 *          and clears STIE. Kernel time then stops.
 *
 * @notapi
 */
void st_lld_init(void) {

  /* First deadline one period from now. As in the interrupt handler, the
     compare value is good when the counter, sampled after writing it, has
     not reached it yet.*/
  st_deadline = QINGKE_STK(QINGKE_STK_CNT) + ST_PERIOD;
#if RISCV_QINGKE_STK_64BIT == 1
  /* The match flag is the only bit of this register.*/
  QINGKE_STK(QINGKE_STK_SR) = 0U;
#else
  QINGKE_STK(QINGKE_STK_SR) = QINGKE_STK(QINGKE_STK_SR) & ~ST_SR_CNTIF;
#endif
  qingke_stk_set_compare(st_deadline);
  while ((int32_t)(st_deadline - QINGKE_STK(QINGKE_STK_CNT)) <=
         (int32_t)QINGKE_ST_COMPARE_MARGIN) {
    st_deadline += ST_PERIOD;
    qingke_stk_set_compare(st_deadline);
  }

  /* Compare interrupt enabled. This runs before the kernel enables the
     interrupts, no handler can change the software interrupt request bit,
     which is in this register on the cores with a 64 bits SysTick, during
     the read-modify-write.*/
  QINGKE_STK(QINGKE_STK_CTLR) = QINGKE_STK(QINGKE_STK_CTLR) |
                                QINGKE_STK_CTLR_STIE;
  pficEnableVector(QINGKE_IRQ_SYSTICK, QINGKE_ST_IRQ_PRIORITY);
}

/**
 * @brief   IRQ handling code.
 */
void st_lld_serve_interrupt(void) {
  uint32_t ticks;

  /* The match is acknowledged before the next one is armed, so that a
     match on the new compare value is never cleared. The other bits of
     the register are not owned by this driver: the software interrupt
     request is one of them, and in the advanced mode a fast interrupt
     handler could set it between the read and the write. On the cores
     with a 64 bits SysTick the software interrupt request is in CTLR and
     the match flag is the only bit of SR, which is written directly.*/
#if RISCV_QINGKE_STK_64BIT == 1
  QINGKE_STK(QINGKE_STK_SR) = 0U;
#elif RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE
  {
    uint32_t mstatus;

    __asm__ volatile ("csrrci %0, mstatus, 8" : "=r" (mstatus) : : "memory");
    QINGKE_STK(QINGKE_STK_SR) = QINGKE_STK(QINGKE_STK_SR) & ~ST_SR_CNTIF;
    __asm__ volatile ("csrs mstatus, %0" : : "r" (mstatus & 8U) : "memory");
  }
#else
  QINGKE_STK(QINGKE_STK_SR) = QINGKE_STK(QINGKE_STK_SR) & ~ST_SR_CNTIF;
#endif

  /* Every deadline that is behind the counter, or too close to it to be
     sure of the match, is a tick to be served now. The loop is left with
     a compare value that the counter, sampled after writing it, has not
     reached yet. An interrupt served late serves all the ticks it has
     missed and the next one is on the original grid again. A match on a
     deadline skipped here requests an interrupt which finds nothing to
     do.
     A good deadline is at most one period and the margin ahead of the
     counter. Anything else is behind it, by up to a whole counter wrap: a
     signed comparison would take a deadline missed by 2^31 cycles or more
     for one ahead of the counter.*/
  ticks = 0U;
#if RISCV_QINGKE_STK_64BIT == 1
  {
    uint32_t hi, lo;
    uint64_t lag;

    /* An interrupt late by nearly a whole wrap of the lower word, or by
       some of them, after a debug halt with the counter running for
       example, can find a 32 bits deadline that looks ahead of the
       counter, and the 64 bits compare left behind it would not match
       again: the lag is measured on 64 bits against the armed compare and,
       beyond the bound, one tick is served and the grid restarts one
       period after the counter. The missed ticks are lost.*/
    do {
      hi = QINGKE_STK(QINGKE_STK_CNTH);
      lo = QINGKE_STK(QINGKE_STK_CNT);
    } while (hi != QINGKE_STK(QINGKE_STK_CNTH));
    lag = (((uint64_t)hi << 32) | lo) -
          (((uint64_t)QINGKE_STK(QINGKE_STK_CMPH) << 32) |
           QINGKE_STK(QINGKE_STK_CMP));
    if ((lag >= (uint64_t)ST_RESYNC_LAG) && (lag < ((uint64_t)1U << 63))) {
      st_deadline = lo + ST_PERIOD;
      qingke_stk_set_compare(st_deadline);
      ticks = 1U;
    }
  }
#endif
  while ((st_deadline - QINGKE_STK(QINGKE_STK_CNT) -
          (QINGKE_ST_COMPARE_MARGIN + 1U)) >= ST_PERIOD) {
    st_deadline += ST_PERIOD;
    qingke_stk_set_compare(st_deadline);
    ticks++;
  }

  chSysLockFromISR();
  while (ticks > 0U) {
    chSysTimerHandlerI();
    ticks--;
  }
  chSysUnlockFromISR();
}

/** @} */
