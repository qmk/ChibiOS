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
 * Kernel-only test application for the RISCV-QINGKE port, NIL version, one
 * image per device, see make/.
 *
 * No HAL is used. The system tick comes from the core SysTick, left free
 * running by the port as the realtime counter: the tick handler moves the
 * compare value forward. The NIL and OSLIB test suites print into a RAM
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
#include "nil_test_root.h"
#include "oslib_test_root.h"

#include "testlog.h"

/* The device-specific portab.h defines the clock used by SysTick.*/
#define TICK_PERIOD             (HCLK_FREQUENCY / CH_CFG_ST_FREQUENCY)
#define TICK_MARGIN             16U

/* Test suites run by this image. On the devices with little flash the
   two suites can be built as two images.*/
#if !defined(TEST_RUN_NIL)
#define TEST_RUN_NIL            TRUE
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
 * Moves the SysTick counter close to the wrap of its low word, before the
 * system tick starts. The counter is stopped while it is written.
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

/*
 * System tick, SysTick compare interrupt.
 */
CH_IRQ_HANDLER(QINGKE_SYSTICK_HANDLER) {
  uint32_t cmp, cnt, late;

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
     the read and the write need no protection. On the V4 it is in the
     control register.*/
  QINGKE_STK_CLEAR_CNTIF();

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

  chSysLockFromISR();
  chSysTimerHandlerI();
  chSysUnlockFromISR();

  CH_IRQ_EPILOGUE();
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
  QINGKE_STK_CLEAR_CNTIF();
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

#if defined(TEST_WAKE_V5F)
/*
 * CH32H417: starts the V5F, whose image is at this address, while a shared
 * interrupt without a source is enabled here. The startup code of the V5F
 * must leave its enable and its priority as they are.
 */
#define GUARD_IRQ               100U
#define GUARD_PRIORITY          0x30U

/* SysTick of the V5F, only read here.*/
#define V5F_STK_CTLR            QINGKE_REG32(0xE000F080U, 0x00U)
#define V5F_STK_CMP             QINGKE_REG32(0xE000F080U, 0x10U)

static void v5f_start(void) {

  /* Its SysTick is stopped after a reset. A V5F that already runs would not
     take the new address and would pass for one started here.*/
  if ((V5F_STK_CTLR & QINGKE_STK_CTLR_STE) != 0U) {
    chSysHalt("the V5F is already running");
  }

  qingke_irq_set_priority(GUARD_IRQ, GUARD_PRIORITY);
  qingke_irq_enable(GUARD_IRQ);
  QINGKE_PFIC(0x724U) = TEST_WAKE_V5F;          /* WAKEIP1, start address.*/
  QINGKE_PFIC(QINGKE_PFIC_SCTLR) |= 1U << 5;    /* SETEVENT.*/
}

/*
 * The kernel of the V5F runs when its system tick moves the compare value.
 */
static bool v5f_alive_check(void) {
  uint32_t cmp = V5F_STK_CMP;

  chThdSleepMilliseconds(10);

  return ((V5F_STK_CTLR & (QINGKE_STK_CTLR_STE | QINGKE_STK_CTLR_STIE)) ==
          (QINGKE_STK_CTLR_STE | QINGKE_STK_CTLR_STIE)) &&
         (V5F_STK_CMP != cmp);
}

static bool v5f_guard_check(void) {

  return ((QINGKE_PFIC(0x000U + ((GUARD_IRQ >> 5) * 4U)) &
           (1U << (GUARD_IRQ & 31U))) != 0U) &&
         (QINGKE_REG8(QINGKE_PFIC_BASE,
                      QINGKE_PFIC_IPRIOR + GUARD_IRQ) == GUARD_PRIORITY);
}
#endif

/*
 * A thread that does nothing but sleep, at a priority above the tester: its
 * wake-ups preempt the test suites.
 */
static THD_WORKING_AREA(waSleeper, 256);
static THD_FUNCTION(Sleeper, arg) {

  (void)arg;

  while (true) {
    chThdSleepMilliseconds(7);
  }
}

/*
 * Tester thread.
 */
static THD_WORKING_AREA(waTester, 1024);
static THD_FUNCTION(Tester, arg) {

  (void)arg;

  /* Leaves time for a debug probe to finish talking to the chip after a
     reset before anything interesting happens.*/
  chThdSleepMilliseconds(500);

#if defined(TEST_WAKE_V5F)
  /* Checked before the tests: the V5F can be done and parked, without its
     system tick, when they end.*/
  if (!v5f_alive_check()) {
    chSysHalt("the V5F did not start");
  }
#endif

#if TEST_RUN_NIL == TRUE
  test_log.rt_failed    = (uint32_t)test_execute(&log_stream, &nil_test_suite);
#endif
#if TEST_RUN_OSLIB == TRUE
  test_log.oslib_failed = (uint32_t)test_execute(&log_stream,
                                                 &oslib_test_suite);
#endif

  /* Parked with interrupts disabled: a probe can read the log safely.*/
  chSysDisable();
  if (!stk_check(QINGKE_STK(QINGKE_STK_CNT))) {
    chSysHalt("SysTick wrap");
  }
#if defined(TEST_WAKE_V5F)
  if (!v5f_guard_check()) {
    chSysHalt("shared interrupt changed by the V5F");
  }
#endif
  test_log.status = 1U;
  while (true) {
  }
}

/*
 * Threads creation table, one entry per thread. The test suites create
 * threads at the priorities next to the one of the tester, those slots are
 * left free.
 */
THD_TABLE_BEGIN
  THD_TABLE_THREAD(0, "sleeper", waSleeper, Sleeper, NULL)
  THD_TABLE_THREAD(4, "tester",  waTester,  Tester,  NULL)
THD_TABLE_END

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
  for (i = 0U; i < (sizeof test_log.reserved / sizeof test_log.reserved[0]);
       i++) {
    test_log.reserved[i] = 0U;
  }

  /* The magic word is written last: a record that has it is the record of
     this run from its first field on.*/
  test_log.magic = LOG_MAGIC;

  /* The threads of the table run as soon as the kernel is initialized and
     this point is reached when all of them are sleeping: the tick that
     wakes them up is started here.*/
  chSysInit();
  stk_seed();
  tick_start();
#if defined(TEST_WAKE_V5F)
  v5f_start();
#endif

  /* This is now the idle thread loop.*/
  while (true) {
  }
}
