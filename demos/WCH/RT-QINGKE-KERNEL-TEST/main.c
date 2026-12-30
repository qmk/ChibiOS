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
 * Kernel-only test application for the RISCV-QINGKE port, one image per
 * device, see make/.
 *
 * No HAL is used. The system tick comes from the core SysTick, left free
 * running by the port as the realtime counter: the tick handler moves the
 * compare value forward. The RT and OSLIB test suites print into a RAM
 * buffer which is read back with a debug probe once the application has
 * parked itself, see the "status" word.
 *
 * The buffer is in a section that the start-up code does not clear and
 * main() is the first to write it: after a reset without a power cycle an
 * image that does not reach main() leaves the record of the previous run
 * in place. Clear the "magic" word through the probe, or remove power,
 * before starting a run whose record is to be trusted.
 */

#include "ch.h"
#include "hal.h"

#include "ch_test.h"
#include "rt_test_root.h"
#include "oslib_test_root.h"

#include "testlog.h"

/* The device-specific portab.h defines the clock used by SysTick.*/
#define TICK_PERIOD             (HCLK_FREQUENCY / CH_CFG_ST_FREQUENCY)
#define TICK_MARGIN             16U

/* Test suites run by this image. On the devices with little flash the
   two suites are built as two images.*/
#if !defined(TEST_RUN_RT)
#define TEST_RUN_RT             TRUE
#endif
#if !defined(TEST_RUN_OSLIB)
#define TEST_RUN_OSLIB          TRUE
#endif

/* The SysTick counter is set to this value before the system tick starts,
   its low word wraps about 2^20 cycles later, early in the test run.*/
#if !defined(TEST_STK_SEED)
#define TEST_STK_SEED           TRUE
#endif
#define STK_SEED_VALUE          0xFFF00000U

/* Negative control of the SysTick wrap check, 64 bits SysTick only: the
   high word of the compare is set to zero once and never updated, the tick
   must stop when the counter low word wraps.*/
#if defined(TEST_STK_FREEZE_CMPH) && (RISCV_QINGKE_STK_64BIT == 0)
#error "TEST_STK_FREEZE_CMPH needs a 64 bits SysTick"
#endif
#if defined(TEST_STK_FREEZE_CMPH) && (TEST_STK_SEED == FALSE)
#error "TEST_STK_FREEZE_CMPH needs TEST_STK_SEED, the ticks stop at the wrap"
#endif

volatile struct test_log test_log __attribute__((section(".noinit"), used));

/*
 * RAM log stream. The suites print far more than fits in RAM, so the stream
 * works line by line and keeps only the lines that carry a verdict: test
 * case and sequence titles, results, and anything mentioning a failure.
 */
static char log_line[128];
static size_t log_line_len;

/* With TEST_COMPACT_LOG each case takes one byte (+/-), followed by
   one suite result (P/F). Other targets retain the text log.*/
static bool log_line_is_wanted(void) {
  static const char * const keep[] = {
#if defined(TEST_COMPACT_LOG)
    "--- Result: ", "Final result: "
#else
    "--- Test Case", "--- Result", "=== Test Sequence", "Final result",
    "*** ChibiOS", "*** Compiled", "--- Port Info", "--- Core Variant",
    "--- Compiler", "--- SysTick"
#endif
  };
  size_t i, j;

  for (i = 0; i < sizeof keep / sizeof keep[0]; i++) {
    for (j = 0; keep[i][j] != '\0'; j++) {
      if ((j >= log_line_len) || (log_line[j] != keep[i][j])) {
        break;
      }
    }
    if (keep[i][j] == '\0') {
#if defined(TEST_COMPACT_LOG)
      /* One case verdict or a terminating suite verdict. Unrecognized
         verdicts count as failures.*/
      static const char success[] = "SUCCESS";
      size_t k;
      bool passed;

      for (k = 0; (k < sizeof success - 1U) && (j < log_line_len); k++, j++) {
        if (log_line[j] != success[k]) {
          break;
        }
      }
      passed = (k == sizeof success - 1U) && (j == log_line_len);

      log_line[0] = (i == 0U) ? (passed ? '+' : '-') : (passed ? 'P' : 'F');
      log_line_len = 1U;
#endif
      return true;
    }
  }
#if !defined(TEST_COMPACT_LOG)
  for (i = 0; i + 4 <= log_line_len; i++) {
    if ((log_line[i] == 'F') && (log_line[i + 1] == 'A') &&
        (log_line[i + 2] == 'I') && (log_line[i + 3] == 'L')) {
      return true;
    }
  }
#endif
  return false;
}

static void log_char(uint8_t b) {
  size_t i;

  if (b == (uint8_t)'\r') {
    return;
  }
  if (b != (uint8_t)'\n') {
    if (log_line_len < sizeof log_line) {
      log_line[log_line_len++] = (char)b;
    }
    return;
  }
  if (log_line_is_wanted()) {
    /* On the devices with little RAM the test case titles are cut short,
       the reader only counts them.*/
    if ((LOG_TITLE_MAX > 0U) && (log_line_len > LOG_TITLE_MAX) &&
        (log_line[0] == '-') && (log_line[4] == 'T')) {
      log_line_len = LOG_TITLE_MAX;
    }
    if (test_log.length + log_line_len + 1U <= LOG_SIZE) {
      for (i = 0; i < log_line_len; i++) {
        test_log.text[test_log.length++] = log_line[i];
      }
#if !defined(TEST_COMPACT_LOG)
      test_log.text[test_log.length++] = '\n';
#endif
    }
    else {
      test_log.dropped++;
    }
  }
  log_line_len = 0;
}

static size_t log_write(void *ip, const uint8_t *bp, size_t n) {
  size_t i;

  (void)ip;
  for (i = 0; i < n; i++) {
    log_char(bp[i]);
  }
  return n;
}

static size_t log_read(void *ip, uint8_t *bp, size_t n) {

  (void)ip;
  (void)bp;
  (void)n;
  return 0;
}

static msg_t log_put(void *ip, uint8_t b) {

  (void)ip;
  log_char(b);
  return MSG_OK;
}

static msg_t log_get(void *ip) {

  (void)ip;
  return MSG_RESET;
}

static const struct BaseSequentialStreamVMT log_vmt = {
  (size_t)0, log_write, log_read, log_put, log_get
};

static BaseSequentialStream log_stream = {&log_vmt};

static uint32_t stk_seed_cnt;

/*
 * Arms the SysTick compare.
 */
static inline void tick_set_compare(uint32_t cmp) {

#if defined(TEST_STK_FREEZE_CMPH)
  QINGKE_STK(QINGKE_STK_CMP) = cmp;
#else
  qingke_stk_set_compare(cmp);
#endif
}

/*
 * Writes an unsigned number in decimal to the log stream.
 */
static void log_u32(uint32_t n) {
  char buf[10];
  size_t i = sizeof (buf);

  do {
    buf[--i] = (char)('0' + (n % 10U));
    n /= 10U;
  } while (n != 0U);
  streamWrite(&log_stream, (const uint8_t *)&buf[i], sizeof (buf) - i);
}

static void log_str(const char *str) {
  size_t n = 0U;

  while (str[n] != '\0') {
    n++;
  }
  streamWrite(&log_stream, (const uint8_t *)str, n);
}

/*
 * System tick, SysTick compare interrupt.
 */
CH_IRQ_HANDLER(QINGKE_SYSTICK_HANDLER) {
  uint32_t cmp, cnt, late;
  syssts_t sts;

  CH_IRQ_PROLOGUE();

  cmp  = QINGKE_STK(QINGKE_STK_CMP);
  late = QINGKE_STK(QINGKE_STK_CNT) - cmp;
  if (late > test_log.max_tick_late) {
    test_log.max_tick_late = late;
  }

  /* The match that caused this interrupt is acknowledged before the next
     one is armed, so that a match on the new compare value is never
     cleared. On the V3B the software interrupt request is in the same
     register and is left as it is: nothing in this application sets it,
     the read and the write need no protection from the fast class. On the
     V4 it is in the control register.*/
  QINGKE_STK(QINGKE_STK_SR) = QINGKE_STK(QINGKE_STK_SR) & ~QINGKE_STK_SR_CNTIF;

  /* The compare is equality-only on a free running counter. After writing
     the next deadline the counter is sampled again. A deadline that is
     still ahead of the counter is never replaced: its match could come
     between the check and the new value, and the next interrupt would then
     find a compare value it does not belong to. One that is too close to
     be sure of the match, TICK_MARGIN counts ahead or less, is waited for
     until the counter has passed it. A deadline that is behind the counter
     is moved forward unless the match flag shows that it has been seen.*/
  cmp += TICK_PERIOD;
  while (true) {
    tick_set_compare(cmp);
    do {
      cnt = QINGKE_STK(QINGKE_STK_CNT);
    } while ((cmp - cnt) <= TICK_MARGIN);
    if ((int32_t)(cmp - cnt) > 0) {
      break;
    }
    if ((QINGKE_STK(QINGKE_STK_SR) & QINGKE_STK_SR_CNTIF) != 0U) {
      break;
    }
    cmp = cnt + TICK_PERIOD;
    test_log.ticks_rescheduled++;
  }
  test_log.ticks++;

  /* Deliberately through the status-saving API, which must take the kernel
     lock from an unlocked handler.*/
  sts = chSysGetStatusAndLockX();
  chSysTimerHandlerI();
  chSysRestoreStatusX(sts);

  CH_IRQ_EPILOGUE();
}

#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE
/*
 * Fast interrupt storm: TIM2 update interrupt at about 20kHz, fast class,
 * routed through VTF channel 0. The handler shares nothing with the kernel.
 *
 * The period is a prime number of cycles, so the storm drifts across the
 * system tick instead of locking to it. Latency is measured against the
 * SysTick, which runs from the same clock: the time of the last timer update
 * is the SysTick count less the timer count, and updates are expected one
 * period apart. An update served late by more than a period, or not served
 * at all, shows as a slip of whole periods: it is counted and added to the
 * latency. The program counter preempted by each interrupt is recorded when
 * it falls in the kernel interrupt entry and exit code.
 */
#define FAST_PERIOD             397U

/* Slack, in periods, allowed between the fast interrupts served and the
   periods elapsed when the storm is judged, see fast_storm_check().*/
#define FAST_COUNT_SLACK        4U

static uint32_t fast_expected;
static uint32_t fast_started;
static bool fast_running;

PORT_FAST_IRQ_HANDLER(tim2_fast_handler) {
  uint32_t now, latency, edge, pc;
  int32_t slip;

  now     = QINGKE_STK(QINGKE_STK_CNT);
  latency = TIM2_CNT;
  TIM2_INTFR = 0U;

  edge = now - latency;
  if (fast_running) {
    slip = (int32_t)(edge - fast_expected);
    while (slip > (int32_t)(FAST_PERIOD / 2U)) {
      slip    -= (int32_t)FAST_PERIOD;
      latency += FAST_PERIOD;
      test_log.fast_missed++;
    }
  }
  fast_running  = true;
  fast_expected = edge + FAST_PERIOD;
  if (latency > test_log.fast_max_latency) {
    test_log.fast_max_latency = latency;
  }
  test_log.fast_count++;

  __asm__ volatile ("csrr %0, mepc" : "=r" (pc));
  pc -= (uint32_t)__port_irq_entry;
  if (pc < COVER_SPAN) {
    test_log.cover[pc >> 6] |= 1U << ((pc >> 1) & 31U);
  }
}

static void fast_storm_start(void) {

  RCC_PB1PCENR  |= 1U;                      /* TIM2 clock enable.*/
  TIM2_CTLR1     = 0U;
  TIM2_PSC       = 0U;
  TIM2_ATRLR     = FAST_PERIOD - 1U;
  TIM2_CNT       = 0U;
  TIM2_INTFR     = 0U;
  TIM2_DMAINTENR = 1U;                      /* Update interrupt.*/
  qingke_irq_set_priority(TIM2_IRQ, 0x00U);
  qingke_irq_set_fast_vector(0U, TIM2_IRQ, tim2_fast_handler);
  qingke_irq_enable(TIM2_IRQ);

  /* The start time is taken with the kernel interrupts masked: a tick
     served between the sample and the counter enable would be counted as
     periods of a timer that was not running yet.*/
  chSysLock();
  fast_started   = QINGKE_STK(QINGKE_STK_CNT);
  TIM2_CTLR1     = 1U;                      /* Counter enable.*/
  chSysUnlock();
}

/*
 * The storm is judged once the application has closed all interrupts. No
 * timer update was served out of its period, and the handler ran once for
 * each period elapsed on the SysTick since the timer was started: the first
 * update comes one period after the start and the last one can still be
 * pending, so the count is that of the whole periods or up to two less. A
 * storm that never started, stopped or ran twice for an update is far off.
 * The end is sampled with all interrupts closed, a few instructions after
 * the last update that could be served.
 * The latency of an update served within its period is only recorded, in
 * fast_max_latency, it is not judged.
 * The SysTick wraps after 536 seconds at 8MHz, the application runs for
 * about one minute.
 */
static void fast_storm_check(void) {
  uint32_t periods;

  periods = (QINGKE_STK(QINGKE_STK_CNT) - fast_started) / FAST_PERIOD;
  if (test_log.fast_missed != 0U) {
    chSysHalt("fast storm: period missed");
  }
  if ((periods - test_log.fast_count + FAST_COUNT_SLACK) >
      (2U * FAST_COUNT_SLACK)) {
    chSysHalt("fast storm: wrong count");
  }
}
#endif /* RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE */

/*
 * Moves the SysTick counter close to the wrap of its low word, before the
 * system tick starts. The counter is stopped while it is written. The
 * realtime counter jumps, nothing measures with it yet.
 */
static void stk_seed(void) {

#if TEST_STK_SEED == TRUE
  QINGKE_STK(QINGKE_STK_CTLR) = QINGKE_STK(QINGKE_STK_CTLR) &
                                ~QINGKE_STK_CTLR_STE;
  QINGKE_STK(QINGKE_STK_CNT)  = STK_SEED_VALUE;
#if RISCV_QINGKE_STK_64BIT == 1
  QINGKE_STK(QINGKE_STK_CNTH) = 0U;
#endif
  QINGKE_STK(QINGKE_STK_CTLR) = QINGKE_STK(QINGKE_STK_CTLR) |
                                QINGKE_STK_CTLR_STE;
#endif
  stk_seed_cnt = QINGKE_STK(QINGKE_STK_CNT);
}

/*
 * Judges the system tick over the counter wrap: the low word of the counter
 * has wrapped, into the high word on a 64 bits SysTick, and the ticks
 * served match the time elapsed.
 */
static bool stk_check(uint32_t cnt) {
  uint32_t hi, elapsed, expected;
  bool wrapped;

  elapsed  = cnt - stk_seed_cnt;
  expected = elapsed / TICK_PERIOD;
#if RISCV_QINGKE_STK_64BIT == 1
  hi       = QINGKE_STK(QINGKE_STK_CNTH);
  wrapped  = hi != 0U;
#else
  hi       = 0U;
  wrapped  = cnt < STK_SEED_VALUE;
#endif
#if TEST_STK_SEED == TRUE
  /* A seed that did not take leaves the counter low, below the seed.*/
  wrapped  = wrapped && (stk_seed_cnt >= STK_SEED_VALUE);
#else
  wrapped  = true;
#endif

  log_str("--- SysTick wrap: high word ");
  log_u32(hi);
  log_str(", ticks ");
  log_u32(test_log.ticks);
  log_str(", rescheduled ");
  log_u32(test_log.ticks_rescheduled);
  log_str(", expected ");
  log_u32(expected);
  log_str("\r\n");

  /* A deadline found already passed is re-armed one period later and
     counted, it is rare: a run that reschedules often is not judged
     good.*/
  return wrapped &&
         (test_log.ticks <= expected + 1U) &&
         (test_log.ticks + test_log.ticks_rescheduled + 2U >= expected) &&
         (test_log.ticks_rescheduled <= (expected / 64U) + 2U);
}

static void tick_start(void) {
  uint32_t cmp, cnt;

  /* The SysTick can come running from the code that started this image,
     with a compare value, a match and an interrupt request of its own. Its
     request is closed and its compare value replaced first: the match flag
     and the request latched in the PFIC, cleared after that, cannot be set
     again by the old compare value.*/
  QINGKE_STK(QINGKE_STK_CTLR) = QINGKE_STK(QINGKE_STK_CTLR) &
                                ~QINGKE_STK_CTLR_STIE;
#if defined(TEST_STK_FREEZE_CMPH)
  QINGKE_STK(QINGKE_STK_CMPH) = 0U;
#endif
  cmp = QINGKE_STK(QINGKE_STK_CNT) + TICK_PERIOD;
  tick_set_compare(cmp);
  QINGKE_STK(QINGKE_STK_SR)  = QINGKE_STK(QINGKE_STK_SR) &
                                ~QINGKE_STK_SR_CNTIF;
  qingke_irq_force_clear(QINGKE_IRQ_SYSTICK);

  /* As in the handler, the first deadline is good when the counter, sampled
     after writing it, has not reached it yet or the match flag shows that
     it has been seen, and one that is close is waited for.*/
  while (true) {
    do {
      cnt = QINGKE_STK(QINGKE_STK_CNT);
    } while ((cmp - cnt) <= TICK_MARGIN);
    if ((int32_t)(cmp - cnt) > 0) {
      break;
    }
    if ((QINGKE_STK(QINGKE_STK_SR) & QINGKE_STK_SR_CNTIF) != 0U) {
      break;
    }
    cmp = cnt + TICK_PERIOD;
    tick_set_compare(cmp);
  }
  QINGKE_STK(QINGKE_STK_CTLR) = QINGKE_STK(QINGKE_STK_CTLR) |
                                QINGKE_STK_CTLR_STIE;
  qingke_irq_enable(QINGKE_IRQ_SYSTICK);
}

/*
 * Records why the system stopped, called by chSysHalt() through the
 * CH_CFG_SYSTEM_HALT_HOOK defined in chconf.h.
 */
void test_halt_hook(const char *reason) {

  test_log.halt_reason = reason;
  test_log.status = 2U;
}

/*
 * Application entry point.
 */
int main(void) {
  uint32_t i;

#if defined(TEST_CHIP_MATCH)
  if (!TEST_CHIP_MATCH()) {
    test_log.magic = 0U;
    while (true) {
    }
  }
#endif

  test_log.status       = 0U;
  test_log.rt_failed    = 0U;
  test_log.oslib_failed = 0U;
  test_log.length       = 0U;
  test_log.dropped      = 0U;
  test_log.ticks        = 0U;
  test_log.halt_reason  = NULL;
  test_log.max_tick_late     = 0U;
  test_log.ticks_rescheduled = 0U;
  test_log.fast_count        = 0U;
  test_log.fast_max_latency  = 0U;
  test_log.fast_missed       = 0U;
  test_log.cover_base        = (uint32_t)__port_irq_entry;
  for (i = 0U; i < COVER_WORDS; i++) {
    test_log.cover[i] = 0U;
  }
  test_log.selftest_step     = 0U;
  test_log.lockwin_hits      = 0U;
  test_log.lockwin_lost      = 0U;
  test_log.matrix_nested     = 0U;
  test_log.matrix_served     = 0U;
  test_log.thr_ran           = 0U;
  test_log.pend_order        = 0U;
  test_log.csr_flags         = 0U;
  test_log.nest_levels       = 0U;
  test_log.lockwin_spread    = 0U;

  /* The magic word is written last: a record that has it is the record of
     this run from its first field on.*/
  test_log.magic             = LOG_MAGIC;

  chSysInit();
  stk_seed();
  tick_start();

  /* Checks specific to the port, before the fast interrupt storm starts. A
     result other than the expected one stops the application here.*/
  if (!port_selftest()) {
    chSysHalt("port self-test");
  }
#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE
  fast_storm_start();
#endif

  /* Leaves time for a debug probe to finish talking to the chip after a
     reset before the test suites start.*/
  chThdSleepMilliseconds(500);

#if TEST_RUN_RT == TRUE
  test_log.rt_failed    = (uint32_t)test_execute(&log_stream, &rt_test_suite);
#endif
#if TEST_RUN_OSLIB == TRUE
  test_log.oslib_failed = (uint32_t)test_execute(&log_stream,
                                                 &oslib_test_suite);
#endif

#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE
  /* Twenty seconds of a thread woken by every tick over the idle thread:
     each wake up goes through the reschedule code of the interrupt exit
     while the fast interrupt storm drifts across it.*/
  for (i = 0U; i < 20000U; i++) {
    chThdSleep(1);
  }
#endif

  /* Parked with interrupts disabled: a probe can read the log safely. The
     fast interrupt storm is judged first, the application halts there if
     it was not served as expected.*/
  chSysDisable();
  i = QINGKE_STK(QINGKE_STK_CNT);
#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE
  fast_storm_check();
#endif
  if (!stk_check(i)) {
    chSysHalt("SysTick wrap");
  }
  test_log.status = 1U;
  while (true) {
  }
}
