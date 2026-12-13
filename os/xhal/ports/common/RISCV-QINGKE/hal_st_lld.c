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
 * @note    The counter must already run free on HCLK, as the platform's
 *          clock initialization leaves it: it is not touched here. A
 *          counter left for @p port_init() to start would be started after
 *          this driver, the compare armed here would be lost.
 *
 * @notapi
 */
void st_lld_init(void) {

  /* First deadline one period from now. As in the interrupt handler, the
     compare value is good when the counter, sampled after writing it, has
     not reached it yet.*/
  st_deadline = QINGKE_STK(QINGKE_STK_CNT) + ST_PERIOD;
  QINGKE_STK(QINGKE_STK_SR)  = QINGKE_STK(QINGKE_STK_SR) & ~ST_SR_CNTIF;
  QINGKE_STK(QINGKE_STK_CMP) = st_deadline;
  while ((int32_t)(st_deadline - QINGKE_STK(QINGKE_STK_CNT)) <=
         (int32_t)QINGKE_ST_COMPARE_MARGIN) {
    st_deadline += ST_PERIOD;
    QINGKE_STK(QINGKE_STK_CMP) = st_deadline;
  }

  /* Compare interrupt enabled.*/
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
     handler could set it between the read and the write.*/
#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE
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
     do.*/
  ticks = 0U;
  while ((int32_t)(st_deadline - QINGKE_STK(QINGKE_STK_CNT)) <=
         (int32_t)QINGKE_ST_COMPARE_MARGIN) {
    st_deadline += ST_PERIOD;
    QINGKE_STK(QINGKE_STK_CMP) = st_deadline;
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
