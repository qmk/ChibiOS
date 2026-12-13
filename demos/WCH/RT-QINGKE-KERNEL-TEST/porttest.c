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

/*
 * Checks of the advanced kernel mode which the generic test suites cannot
 * make: they need an interrupt placed at an exact instruction or a given
 * combination of interrupt priorities. The results go in the log header and
 * are compared with the expected values at the end, a difference halts the
 * system.
 */

#include "ch.h"

#include "testlog.h"

#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE

#define NOPS8()                                                             \
  __asm__ volatile ("nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop")

#define PFIC_THRESHOLD          QINGKE_PFIC(QINGKE_PFIC_ITHRESDR)

/*===========================================================================*/
/* Kernel interrupt swept across the lock primitives.                        */
/*===========================================================================*/

/*
 * A pending kernel interrupt can still be taken in the two instruction slots
 * after the threshold write of port_lock() and port_suspend(). When that
 * interrupt wakes a higher priority thread, the interrupted thread must get
 * its threshold back once resumed. A one-shot timer interrupt is moved one
 * cycle at a time across the primitive, its handler wakes a higher priority
 * thread and records the threshold it found.
 * An interrupt that found the threshold raised is a hit of the window. The
 * lock is counted as lost on a hit when the interrupted thread, back in its
 * critical zone, does not read the kernel threshold, when the interrupt was
 * taken after the first statement of the critical zone, or when the woken
 * thread has not run before the interrupted one goes on.
 */
#define LW_SWEEP_FIRST          2U
#define LW_SWEEP_LAST           160U

static semaphore_t lw_sem;
static volatile uint32_t lw_irq_thr;
static volatile uint32_t lw_phase;
static volatile uint32_t lw_irq_phase;
static volatile uint32_t lw_woken;
static volatile bool lw_done;
static volatile bool lw_active;
static THD_WORKING_AREA(lw_wa, 256);

static THD_FUNCTION(lw_thread, arg) {

  (void)arg;

  while (!lw_done) {
    chSemWait(&lw_sem);
    lw_woken++;
  }
}

/* TIM2 through the kernel interrupt entry. Once the fast interrupt storm is
   running the timer is routed to its fast handler and must never get here.*/
CH_IRQ_HANDLER(TIM2_IRQ_HANDLER) {

  CH_IRQ_PROLOGUE();

  if (!lw_active) {
    chSysHalt("TIM2 served through the kernel entry");
  }
  TIM2_INTFR   = 0U;
  lw_irq_phase = lw_phase;
  lw_irq_thr   = PFIC_THRESHOLD;

  chSysLockFromISR();
  chSemSignalI(&lw_sem);
  chSysUnlockFromISR();

  CH_IRQ_EPILOGUE();
}

static void lw_arm(uint32_t delay) {

  lw_irq_thr = 0xFFFFFFFFU;
  lw_phase   = 0U;
  TIM2_CTLR1 = 0U;
  TIM2_CNT   = 0U;
  TIM2_ATRLR = delay;
  TIM2_INTFR = 0U;
  TIM2_CTLR1 = 0x9U;                        /* One pulse, counter enable.*/
}

static void lw_wait(void) {

  while (lw_irq_thr == 0xFFFFFFFFU) {
  }
}

static void lockwin_test(void) {
  thread_t *tp;
  uint32_t delay, thr, woken, hits, lost, before, after;

  chSemObjectInit(&lw_sem, 0);
  lw_woken  = 0U;
  lw_done   = false;
  lw_active = true;
  tp = chThdCreateStatic(lw_wa, sizeof lw_wa, NORMALPRIO + 1, lw_thread, NULL);

  RCC_PB1PCENR  |= 1U;                      /* TIM2 clock enable.*/
  TIM2_PSC       = 0U;
  TIM2_DMAINTENR = 1U;                      /* Update interrupt.*/
  qingke_irq_enable(TIM2_IRQ);

  /* Sweep of chSysLock(). The padding puts the primitive in the middle of the
     sweep: the count of interrupts served before it and after the unlock
     shows that the sweep went across.*/
  hits   = 0U;
  lost   = 0U;
  before = 0U;
  after  = 0U;
  for (delay = LW_SWEEP_FIRST; delay <= LW_SWEEP_LAST; delay++) {
    woken = lw_woken;
    lw_arm(delay);
    NOPS8();
    NOPS8();
    NOPS8();
    chSysLock();
    lw_phase = 1U;
    thr = PFIC_THRESHOLD;
    woken = lw_woken - woken;
    chSysUnlock();
    lw_wait();
    if (lw_irq_thr == (uint32_t)RISCV_QINGKE_KERNEL_THRESHOLD) {
      hits++;
      if ((thr != (uint32_t)RISCV_QINGKE_KERNEL_THRESHOLD) ||
          (lw_irq_phase != 0U) || (woken == 0U)) {
        lost++;
      }
    }
    else if (lw_irq_phase == 0U) {
      before++;
    }
    else {
      after++;
    }
  }
  test_log.lockwin_hits   = hits;
  test_log.lockwin_lost   = lost;
  test_log.lockwin_spread = before | (after << 16);

  /* Sweep of chSysSuspend().*/
  hits = 0U;
  lost = 0U;
  for (delay = LW_SWEEP_FIRST; delay <= LW_SWEEP_LAST; delay++) {
    woken = lw_woken;
    lw_arm(delay);
    NOPS8();
    NOPS8();
    NOPS8();
    chSysSuspend();
    lw_phase = 1U;
    thr = PFIC_THRESHOLD;
    woken = lw_woken - woken;
    chSysEnable();
    lw_wait();
    if (lw_irq_thr == (uint32_t)RISCV_QINGKE_KERNEL_THRESHOLD) {
      hits++;
      if ((thr != (uint32_t)RISCV_QINGKE_KERNEL_THRESHOLD) ||
          (lw_irq_phase != 0U) || (woken == 0U)) {
        lost++;
      }
    }
  }
  test_log.lockwin_hits |= hits << 16;
  test_log.lockwin_lost |= lost << 16;

  qingke_irq_disable(TIM2_IRQ);
  TIM2_CTLR1     = 0U;
  TIM2_DMAINTENR = 0U;
  TIM2_INTFR     = 0U;
  qingke_irq_force_clear(TIM2_IRQ);

  lw_done = true;
  chSemSignal(&lw_sem);
  (void)chThdWait(tp);
  lw_active = false;
}

/*===========================================================================*/
/* Priorities, preemption and CSR preservation.                              */
/*===========================================================================*/

/* The four spare interrupt lines MX_F1, MX_F2, MX_K1 and MX_K2 are given
   by portab.h.*/
#define MX_SW_MEPC              0x00001234U

static const uint8_t mx_irq[4]  = {MX_F1, MX_F2, MX_K1, MX_K2};
static const uint8_t mx_prio[4] = {0x00U, 0x40U, 0x80U, 0xC0U};

static volatile struct {
  uint32_t                  active;         /* Index pending the other + 1.*/
  uint32_t                  pend_irq;
  uint32_t                  seq;            /* Service order, nibbles.*/
  uint32_t                  nserved;
  uint32_t                  inner_seen;
  uint32_t                  nest[4];        /* Nesting status at entry.*/
  uint32_t                  csr_test;
  uint32_t                  csr_flags;
} mx;

static void mx_service(uint32_t idx) {
  uint32_t before, c0, c1, e0, e1, s0, s1;

  mx.nest[idx] = QINGKE_PFIC(QINGKE_PFIC_GISR) & QINGKE_PFIC_GISR_NESTSTA_MASK;
  mx.seq |= (idx + 1U) << (4U * mx.nserved);
  mx.nserved++;

  if (mx.active == idx + 1U) {
    before = mx.nserved;
    if (mx.csr_test != 0U) {
      /* The handler interrupted here is a kernel one: does a nested fast
         interrupt preserve its cause, and the return address and status it
         has written by software like the reschedule code does?*/
      __asm__ volatile ("csrr %0, mcause" : "=r" (c0));
      __asm__ volatile ("csrr %0, mepc" : "=r" (e0));
      __asm__ volatile ("csrr %0, mstatus" : "=r" (s0));
      __asm__ volatile ("csrw mepc, %0" : : "r" (MX_SW_MEPC));
      __asm__ volatile ("csrw mstatus, %0" : : "r" (s0 & ~0x80U));
      qingke_irq_force(mx.pend_irq);
      NOPS8();
      NOPS8();
      __asm__ volatile ("csrr %0, mcause" : "=r" (c1));
      __asm__ volatile ("csrr %0, mepc" : "=r" (e1));
      __asm__ volatile ("csrr %0, mstatus" : "=r" (s1));
      __asm__ volatile ("csrw mepc, %0" : : "r" (e0));
      __asm__ volatile ("csrw mstatus, %0" : : "r" (s0));
      mx.csr_flags |= 0x10U;
      if (mx.nserved != before) {
        mx.csr_flags |= 0x20U;              /* The interrupt did nest.*/
      }
      if (c1 != c0) {
        mx.csr_flags |= 0x01U;
      }
      if (e1 != MX_SW_MEPC) {
        mx.csr_flags |= 0x02U;
      }
      if (s1 != (s0 & ~0x80U)) {
        mx.csr_flags |= 0x04U;
      }
    }
    else {
      qingke_irq_force(mx.pend_irq);
      NOPS8();
      NOPS8();
    }
    if (mx.nserved != before) {
      mx.inner_seen = 1U;
    }
  }
}

PORT_FAST_IRQ_HANDLER(mx_f1_handler) {

  mx_service(0U);
}

PORT_FAST_IRQ_HANDLER(mx_f2_handler) {

  mx_service(1U);
}

CH_IRQ_HANDLER(MX_K1_HANDLER) {

  CH_IRQ_PROLOGUE();
  mx_service(2U);
  CH_IRQ_EPILOGUE();
}

CH_IRQ_HANDLER(MX_K2_HANDLER) {

  CH_IRQ_PROLOGUE();
  mx_service(3U);
  CH_IRQ_EPILOGUE();
}

static void mx_reset(void) {

  mx.active     = 0U;
  mx.seq        = 0U;
  mx.nserved    = 0U;
  mx.inner_seen = 0U;
  mx.csr_test   = 0U;
}

static void mx_wait(uint32_t n) {
  uint32_t i;

  for (i = 0U; (i < 100000U) && (mx.nserved < n); i++) {
  }
}

static void matrix_test(void) {
  uint32_t a, p, ai, pi, i, bit;

  qingke_irq_set_priority(MX_F1, 0x00U);
  qingke_irq_set_priority(MX_F2, 0x40U);
  qingke_irq_set_fast_vector(1U, MX_F1, mx_f1_handler);
  qingke_irq_set_fast_vector(2U, MX_F2, mx_f2_handler);
  for (i = 0U; i < 4U; i++) {
    qingke_irq_enable(mx_irq[i]);
  }

  /* An interrupt of each priority is active, an interrupt of each priority
     is pended from within its handler: which ones preempt?*/
  for (a = 0U; a < 4U; a++) {
    for (p = 0U; p < 4U; p++) {
      test_log.selftest_step = 0x100U + (a * 4U) + p;
      ai  = (a < 2U) ? 0U : 2U;             /* F1 or K1.*/
      pi  = (p < 2U) ? 1U : 3U;             /* F2 or K2.*/
      bit = 1U << ((a * 4U) + p);
      qingke_irq_set_priority(mx_irq[ai], mx_prio[a]);
      qingke_irq_set_priority(mx_irq[pi], mx_prio[p]);
      mx_reset();
      mx.pend_irq = mx_irq[pi];
      mx.csr_test = ((a >= 2U) && (p < 2U)) ? 1U : 0U;
      mx.active   = ai + 1U;
      qingke_irq_force(mx_irq[ai]);
      mx_wait(2U);
      if (mx.nserved == 2U) {
        test_log.matrix_served |= bit;
      }
      if (mx.inner_seen != 0U) {
        test_log.matrix_nested |= bit;
      }
      if ((a == 0U) && (p == 0U)) {
        test_log.nest_levels |= mx.nest[0];
      }
      if ((a == 2U) && (p == 0U)) {
        test_log.nest_levels |= (mx.nest[2] << 8) | (mx.nest[1] << 16);
      }
    }
  }
  test_log.csr_flags = mx.csr_flags;

  /* One interrupt of each priority, pended under the kernel threshold and
     then with the threshold removed.*/
  test_log.selftest_step = 0x200U;
  for (i = 0U; i < 4U; i++) {
    qingke_irq_set_priority(mx_irq[i], mx_prio[i]);
  }
  mx_reset();
  PFIC_THRESHOLD = RISCV_QINGKE_KERNEL_THRESHOLD;
  NOPS8();
  for (i = 0U; i < 4U; i++) {
    qingke_irq_force(mx_irq[3U - i]);
  }
  NOPS8();
  NOPS8();
  NOPS8();
  for (i = 0U; i < mx.nserved; i++) {
    test_log.thr_ran |= 1U << (((mx.seq >> (4U * i)) & 15U) - 1U);
  }
  PFIC_THRESHOLD = 0U;
  mx_wait(4U);
  for (i = 0U; i < mx.nserved; i++) {
    test_log.thr_ran |= 16U << (((mx.seq >> (4U * i)) & 15U) - 1U);
  }

  /* All four pending at once: service order.*/
  test_log.selftest_step = 0x300U;
  mx_reset();
  __asm__ volatile ("csrci mstatus, 8" __QINGKE_MASK_FENCE : : : "memory");
  for (i = 0U; i < 4U; i++) {
    qingke_irq_force(mx_irq[3U - i]);
  }
  NOPS8();
  __asm__ volatile ("csrsi mstatus, 8" : : : "memory");
  mx_wait(4U);
  test_log.pend_order = mx.seq;

  for (i = 0U; i < 4U; i++) {
    qingke_irq_disable(mx_irq[i]);
    qingke_irq_force_clear(mx_irq[i]);
  }
  qingke_irq_clear_fast_vector(1U);
  qingke_irq_clear_fast_vector(2U);
  for (i = 0U; i < 4U; i++) {
    qingke_irq_set_priority(mx_irq[i], RISCV_QINGKE_LOWEST_PRIORITY);
  }
}

/*===========================================================================*/
/* Entry point.                                                              */
/*===========================================================================*/

bool port_selftest(void) {

  test_log.selftest_step = 1U;
  lockwin_test();
  test_log.selftest_step = 2U;
  matrix_test();
  test_log.selftest_step = 0xFFFFU;

  /* The record as this core must give it. Both lock sweeps met the
     interrupt inside the window and never lost the lock, by the conditions
     given above lockwin_test(). In the matrix both interrupts were always
     served and the pended one preempted only as a fast one over a kernel
     one. Under the kernel threshold only the fast class ran, then all four.
     Pending together, the four were served in priority order. The nested
     fast interrupt ran and changed none of the checked CSRs.*/
  return (test_log.lockwin_lost == 0U) &&
         ((test_log.lockwin_hits & 0xFFFFU) != 0U) &&
         ((test_log.lockwin_hits >> 16) != 0U) &&
         (test_log.matrix_served == 0xFFFFU) &&
         (test_log.matrix_nested == 0x3300U) &&
         (test_log.thr_ran == 0xF3U) &&
         (test_log.pend_order == 0x4321U) &&
         (test_log.csr_flags == 0x30U);
}

#else /* RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE */

bool port_selftest(void) {

  test_log.selftest_step = 0xFFFFU;

  return true;
}

#endif /* RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE */
