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
 * Test application for the CH32V407 XHAL port: clocks, PAL, system tick
 * and SIO, then the RT and OSLIB test suites, then the receiver idle check,
 * which needs one byte from the host, then a console echo.
 *
 * Everything is printed on USART1 (PA9 TX, PA10 RX, 115200-8-N-1) and also
 * kept in a RAM buffer, which is read back with a debug probe once the
 * application has parked itself, see the "status" word. The checks print
 * their results in lines starting with "+++", "+++ done" is the last one.
 */

#include <string.h>

#include "ch.h"
#include "hal.h"

#include "ch_test.h"
#include "rt_test_root.h"
#include "oslib_test_root.h"

#include "testlog.h"

volatile struct test_log test_log __attribute__((section(".noinit"), used));

static hal_buffered_sio_c bsio1;
static uint8_t rxbuf[32];
static uint8_t txbuf[64];
static BaseSequentialStream *console;
static event_listener_t console_listener;

/*
 * RAM log stream. The suites print far more than fits in RAM, so the stream
 * works line by line and keeps only the lines that carry a verdict: test
 * case and sequence titles, results, and anything mentioning a failure.
 */
static char log_line[128];
static size_t log_line_len;

static bool log_line_is_wanted(void) {
  static const char * const keep[] = {
    "--- Test Case", "--- Result", "=== Test Sequence", "Final result",
    "*** ChibiOS", "*** Compiled", "--- Port Info", "--- Core Variant", "--- Compiler", "--- Platform",
    "+++ "
  };
  size_t i, j;

  for (i = 0; i < sizeof keep / sizeof keep[0]; i++) {
    for (j = 0; keep[i][j] != '\0'; j++) {
      if ((j >= log_line_len) || (log_line[j] != keep[i][j])) {
        break;
      }
    }
    if (keep[i][j] == '\0') {
      return true;
    }
  }
  for (i = 0; i + 4 <= log_line_len; i++) {
    if ((log_line[i] == 'F') && (log_line[i + 1] == 'A') &&
        (log_line[i + 2] == 'I') && (log_line[i + 3] == 'L')) {
      return true;
    }
  }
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
    if (test_log.length + log_line_len + 1U <= LOG_SIZE) {
      for (i = 0; i < log_line_len; i++) {
        test_log.text[test_log.length++] = log_line[i];
      }
      test_log.text[test_log.length++] = '\n';
    }
    else {
      test_log.dropped++;
    }
  }
  log_line_len = 0;
}

/*
 * Stream writing on both the RAM log and the serial console.
 */
static size_t tee_write(void *ip, const uint8_t *bp, size_t n) {
  size_t i, done;

  (void)ip;
  for (i = 0; i < n; i++) {
    log_char(bp[i]);
  }

  /* A write on the buffered console transfers what fits in its buffer and
     returns, waiting only when nothing fits: it is repeated until everything
     has been taken.*/
  i = 0;
  while (i < n) {
    done = stmWrite(console, bp + i, n - i);
    if (done == 0U) {
      break;
    }
    i += done;
  }
  return i;
}

static size_t tee_read(void *ip, uint8_t *bp, size_t n) {

  (void)ip;
  return stmRead(console, bp, n);
}

static int tee_put(void *ip, uint8_t b) {

  (void)ip;
  log_char(b);
  return stmPut(console, b);
}

static int tee_get(void *ip) {

  (void)ip;
  return stmGet(console);
}

static int tee_unget(void *ip, int b) {

  (void)ip;
  return stmUnget(console, b);
}

static const struct sequential_stream_vmt tee_vmt = {
  (size_t)0, tee_write, tee_read, tee_put, tee_get, tee_unget
};

static BaseSequentialStream tee_stream = {&tee_vmt};

static void print(const char *s) {

  stmWrite(&tee_stream, (const uint8_t *)s, strlen(s));
}

static void print_u(uint32_t value) {
  char buf[10];
  size_t i;

  i = sizeof buf;
  do {
    i--;
    buf[i] = (char)('0' + (char)(value % 10U));
    value = value / 10U;
  } while (value > 0U);
  stmWrite(&tee_stream, (const uint8_t *)&buf[i], sizeof buf - i);
}

static void print_result(bool ok) {

  print(ok ? " PASS\r\n" : " FAIL\r\n");
}

/*
 * Clock tree: the system must be running from the configured source.
 */
static void check_clock(void) {
  uint32_t sws;

  sws = (RCC->CFGR0 & RCC_CFGR0_SWS_Msk) >> RCC_CFGR0_SWS_Pos;
  print("+++ clock: sysclk ");
  print_u(halClockGetPointX(CLK_SYSCLK));
  print(" hclk ");
  print_u(halClockGetPointX(CLK_HCLK));
  print(" pclk1 ");
  print_u(halClockGetPointX(CLK_PCLK1));
  print(" pclk2 ");
  print_u(halClockGetPointX(CLK_PCLK2));
  print(" source ");
  print_u(sws);
  print(" flash divider ");
  print_u((FLASH->CTLR & FLASH_CTLR_SCKMOD_Msk) >> FLASH_CTLR_SCKMOD_Pos);
  print_result((sws == (CH32_SW >> RCC_CFGR0_SW_Pos)) &&
               ((FLASH->CTLR & FLASH_CTLR_SCKMOD_Msk) == CH32_FLASHBITS));
}

/*
 * Memory split selected by the option bytes, the image must not be linked
 * for more RAM than the device has.
 */
extern uint8_t __ram0_size__[], __flash0_size__[];

static void check_memory(void) {
  uint32_t ram, flash;

  if ((FLASH->OBR & FLASH_OBR_RAM_CODE_MOD_Msk) ==
      FLASH_OBR_RAM_CODE_MOD_C576_R136) {
    flash = 576U;
    ram   = 136U;
  }
  else {
    flash = 512U;
    ram   = 200U;
  }
  print("+++ memory: OBR ");
  print_u(FLASH->OBR);
  print(" device ");
  print_u(flash);
  print(" + ");
  print_u(ram);
  print(" linked ");
  print_u((uint32_t)__flash0_size__ / 1024U);
  print(" + ");
  print_u((uint32_t)__ram0_size__ / 1024U);
  print_result((uint32_t)__ram0_size__ <= (ram * 1024U));
}

/*
 * Timer clock against the internal low speed oscillator, which is routed
 * to the capture input of TIM5 channel 4. The oscillator is a 40kHz RC with
 * a wide tolerance, 25kHz to 60kHz: enough to tell whether the clock tree
 * really runs at the configured frequency, it is the only clock on the chip
 * that does not come from the one under test.
 */
static void check_lsi(void) {
  uint32_t i, c0, c1, total, lsi;
  halcnt_t start;
  bool ok;

  RCC->RSTSCKR |= RCC_RSTSCKR_LSION;
  ok = !halRegWaitAllSet32X(&RCC->RSTSCKR, RCC_RSTSCKR_LSIRDY, 100000U, NULL);

  rccEnablePB1(RCC_PB1PCENR_TIM5EN, true);
  AFIO->PCFR1 |= AFIO_PCFR1_TIM5CH4_RM;
  TIM5->CTLR1           = 0U;
  TIM5->PSC             = 0U;
  TIM5->ATRLR           = 0xFFFFU;
  TIM5->CHCTLR_Input[1] = 1U << 8;          /* CC4 is an input on TI4.*/
  TIM5->CCER            = 1U << 12;         /* Capture on rising edges.*/
  TIM5->SWEVGR          = 1U;
  TIM5->CTLR1           = 1U;

  /* Sixteen periods, the first capture is thrown away.*/
  total = 0U;
  c0    = 0U;
  for (i = 0U; ok && (i < 17U); i++) {
    start = halSftGetCounterX();
    while ((TIM5->INTFR & (1U << 4)) == 0U) {
      if (!halSftIsCounterWithinX(start, start +
                                  HAL_SFT_US2CNT(halSftGetCounterFrequencyX(),
                                                 10000U))) {
        ok = false;
        break;
      }
    }
    c1 = TIM5->CHCVR3;
    if (i > 0U) {
      total += (c1 - c0) & 0xFFFFU;
    }
    c0 = c1;
  }
  TIM5->CTLR1 = 0U;
  TIM5->CCER  = 0U;
  AFIO->PCFR1 &= ~AFIO_PCFR1_TIM5CH4_RM;
  rccDisablePB1(RCC_PB1PCENR_TIM5EN);

  lsi = 0U;
  if (ok && (total > 0U)) {
    lsi = (uint32_t)(((uint64_t)halClockGetPointX(CLK_PCLK1TIM) * 16U) / total);
  }
  print("+++ lsi: ");
  print_u(total / 16U);
  print(" timer counts per period, ");
  print_u(lsi);
  print(" Hz if the timer clock is ");
  print_u(halClockGetPointX(CLK_PCLK1TIM));
  print(", expected 25000..60000");
  print_result(ok && (lsi >= 25000U) && (lsi <= 60000U));
}

/*
 * System tick against the realtime counter.
 */
static void check_tick(void) {
  uint32_t t0, t1, expected;
  bool ok;

  chThdSleepMilliseconds(1);
  t0 = chSysGetRealtimeCounterX();
  chThdSleepMilliseconds(100);
  t1 = chSysGetRealtimeCounterX();
  expected = halClockGetPointX(CLK_HCLK) / 10U;
  ok = ((t1 - t0) > (expected - (expected / 50U))) &&
       ((t1 - t0) < (expected + (expected / 50U)));
  print("+++ tick: 100ms sleep took ");
  print_u(t1 - t0);
  print(" cycles, expected about ");
  print_u(expected);
  print_result(ok);
}

/*
 * PAL on a spare pad, PB9: pull resistors, output modes, port writes, the
 * alternate function mode and the edge events, made by switching the pull
 * resistor. The pad must be left open.
 */
static volatile uint32_t pal_events_count;

static void pal_event_cb(void *arg) {

  (void)arg;
  pal_events_count++;
}

static void check_pal(void) {
  ioline_t line = PAL_LINE(GPIOB, 9U);
  uint32_t fails, i;

  fails = 0U;
  palSetLineMode(line, PAL_MODE_INPUT_PULLUP);
  chThdSleepMilliseconds(2);
  if (palReadLine(line) != PAL_HIGH) {
    fails |= 1U;
  }
  palSetLineMode(line, PAL_MODE_INPUT_PULLDOWN);
  chThdSleepMilliseconds(2);
  if (palReadLine(line) != PAL_LOW) {
    fails |= 2U;
  }
  palSetLine(line);
  palSetLineMode(line, PAL_MODE_OUTPUT_PUSHPULL);
  chThdSleepMilliseconds(1);
  if ((palReadLine(line) != PAL_HIGH) ||
      ((palReadLatch(GPIOB) & (1U << 9)) == 0U)) {
    fails |= 4U;
  }
  palClearLine(line);
  chThdSleepMilliseconds(1);
  if (palReadLine(line) != PAL_LOW) {
    fails |= 8U;
  }
  palToggleLine(line);
  chThdSleepMilliseconds(1);
  if (palReadLine(line) != PAL_HIGH) {
    fails |= 16U;
  }
  palWriteGroup(GPIOB, 1U, 9U, 0U);
  chThdSleepMilliseconds(1);
  if (palReadLine(line) != PAL_LOW) {
    fails |= 32U;
  }
  palSetLineMode(line, PAL_MODE_ALTERNATE_PUSHPULL);
  if (((GPIOB->CFGHR >> 4) & 15U) != 11U) {
    fails |= 64U;
  }
  palSetLineMode(line, PAL_MODE_INPUT);
  if (((GPIOB->CFGHR >> 4) & 15U) != 4U) {
    fails |= 128U;
  }

  /* Four rising and four falling edges, then none when disabled.*/
  palSetLineMode(line, PAL_MODE_INPUT_PULLDOWN);
  chThdSleepMilliseconds(2);
  pal_events_count = 0U;
  palSetLineCallback(line, pal_event_cb, NULL);
  palEnableLineEvent(line, PAL_EVENT_MODE_BOTH_EDGES);
  for (i = 0U; i < 4U; i++) {
    palSetLineMode(line, PAL_MODE_INPUT_PULLUP);
    chThdSleepMilliseconds(2);
    palSetLineMode(line, PAL_MODE_INPUT_PULLDOWN);
    chThdSleepMilliseconds(2);
  }
  if (pal_events_count != 8U) {
    fails |= 256U;
  }
  palDisableLineEvent(line);
  palSetLineMode(line, PAL_MODE_INPUT_PULLUP);
  chThdSleepMilliseconds(2);
  if (pal_events_count != 8U) {
    fails |= 512U;
  }
  palSetLineMode(line, PAL_MODE_INPUT);
  print("+++ pal: failed checks mask ");
  print_u(fails);
  print_result(fails == 0U);
}

/*
 * SIO transmit path and baud rate on USART2, which is not connected to any
 * pad: a burst of frames is sent using the driver events and the time it
 * takes is compared with the configured rate. The receive path needs a
 * signal on a pad, it is exercised by the echo loop at the end of main().
 */
#define SIO_CHECK_FRAMES            64U
#define SIO_CHECK_BAUD              115200U

static void check_sio_tx(void) {
  static const SIOConfig txcfg = {
    .baud  = SIO_CHECK_BAUD,
    .ctlr1 = 0U,
    .ctlr2 = 0U,
    .ctlr3 = 0U
  };
  uint32_t i, sent, timeouts, t0, t1, expected;
  msg_t msg;
  bool ok;

  sent = timeouts = 0U;
  t0 = t1 = 0U;
  msg = drvStart(&SIOD2, &txcfg);
  if (msg == HAL_RET_SUCCESS) {
    sioWriteEnableFlags(&SIOD2, SIO_EV_TX_NOTFULL | SIO_EV_TX_END);
    for (i = 0U; i < SIO_CHECK_FRAMES; i++) {
      if (sioSynchronizeTX(&SIOD2, TIME_MS2I(50)) != MSG_OK) {
        timeouts++;
        continue;
      }
      chSysLock();
      if (i == 0U) {
        t0 = chSysGetRealtimeCounterX();
      }
      sioPutX(&SIOD2, (uint_fast16_t)(0x55U ^ i));
      chSysUnlock();
      sent++;
    }
    if (sioSynchronizeTXEnd(&SIOD2, TIME_MS2I(50)) != MSG_OK) {
      timeouts++;
    }
    t1 = chSysGetRealtimeCounterX();
    drvStop(&SIOD2);
  }

  /* Ten bits per frame, frames sent back to back.*/
  expected = (uint32_t)(((uint64_t)halClockGetPointX(CLK_HCLK) *
                         SIO_CHECK_FRAMES * 10U) / SIO_CHECK_BAUD);
  ok = (msg == HAL_RET_SUCCESS) && (sent == SIO_CHECK_FRAMES) &&
       (timeouts == 0U) &&
       ((t1 - t0) > (expected - (expected / 33U))) &&
       ((t1 - t0) < (expected + (expected / 33U)));
  print("+++ sio tx: sent ");
  print_u(sent);
  print(" timeouts ");
  print_u(timeouts);
  print(" took ");
  print_u(t1 - t0);
  print(" cycles, expected about ");
  print_u(expected);
  print_result(ok);
}

/*
 * SIO events on USART2: the transmission end is reported once and leaves
 * the transmitter idle, a configuration change keeps the interrupt sources
 * of the enabled events.
 */
static void check_sio_events(void) {
  static const SIOConfig cfg1 = {
    .baud  = SIO_CHECK_BAUD,
    .ctlr1 = 0U,
    .ctlr2 = 0U,
    .ctlr3 = 0U
  };
  static const SIOConfig cfg2 = {
    .baud  = SIO_CHECK_BAUD / 2U,
    .ctlr1 = 0U,
    .ctlr2 = 0U,
    .ctlr3 = 0U
  };
  uint32_t fails, brr;
  msg_t msg;

  fails = 0U;
  msg = drvStart(&SIOD2, &cfg1);
  if (msg == HAL_RET_SUCCESS) {
    sioWriteEnableFlags(&SIOD2, SIO_EV_TX_END | SIO_EV_PARITY_ERR);
    chThdSleepMilliseconds(2);

    /* Nothing sent yet: no transmission and no end to report.*/
    if (sioIsTXOngoingX(&SIOD2)) {
      fails |= 1U;
    }
    if ((sioGetAndClearEventsX(&SIOD2, SIO_EV_TX_END) & SIO_EV_TX_END) != 0U) {
      fails |= 2U;
    }

    /* One frame.*/
    chSysLock();
    sioPutX(&SIOD2, 0x5AU);
    if (!sioIsTXOngoingX(&SIOD2)) {
      fails |= 4U;
    }
    chSysUnlock();
    if (sioSynchronizeTXEnd(&SIOD2, TIME_MS2I(50)) != MSG_OK) {
      fails |= 8U;
    }

    /* The end is reported once, then the transmitter is idle and waiting
       for the end again returns at once.*/
    if ((sioGetAndClearEventsX(&SIOD2, SIO_EV_TX_END) & SIO_EV_TX_END) == 0U) {
      fails |= 16U;
    }
    if ((sioGetAndClearEventsX(&SIOD2, SIO_EV_TX_END) & SIO_EV_TX_END) != 0U) {
      fails |= 32U;
    }
    if (sioIsTXOngoingX(&SIOD2)) {
      fails |= 64U;
    }
    if (sioSynchronizeTXEnd(&SIOD2, TIME_MS2I(50)) != MSG_OK) {
      fails |= 128U;
    }

    /* Configuration change while running.*/
    if ((USART2->CTLR1 & USART_CTLR1_PEIE) == 0U) {
      fails |= 256U;
    }
    msg = drvStart(&SIOD2, &cfg2);
    brr = (halClockGetPointX(CLK_PCLK1) + (cfg2.baud / 2U)) / cfg2.baud;
    if ((msg != HAL_RET_SUCCESS) || (USART2->BRR != brr)) {
      fails |= 512U;
    }
    if ((USART2->CTLR1 & USART_CTLR1_PEIE) == 0U) {
      fails |= 1024U;
    }
    drvStop(&SIOD2);
  }
  else {
    fails |= 0x80000000U;
  }

  print("+++ sio events: failed checks mask ");
  print_u(fails);
  print_result(fails == 0U);
}

/*
 * Transmit notification on the console USART, without the buffering layer:
 * each write must be followed by one callback when the data register is
 * empty again, also when the frame leaves the register at once because the
 * shift register is idle. The frames go out on the console line, the
 * results are printed when the console has been restarted.
 * - Probe: the first status read after a data write on an idle transmitter
 *   from which the data register is found empty, and which of the first
 *   four reads found it empty (a mask, bit 0 is the first read).
 * - Case A: the thread puts the first frame of a line, the callback puts
 *   one more frame for each notification.
 * - Case B: a line sent as messages of one frame. The thread writes the
 *   first one, each of the others is started by the thread enabling the
 *   event and is written by the callback, which disables the event again.
 * - Case C: a callback that enables the event again without writing is not
 *   called again.
 * The driver start enables all the events and the empty data register is
 * notified at once, before a callback can be set: enabling the event does
 * not notify it again, a transmission is started by writing.
 */
#define SIO_NOTIFY_FRAMES           64U
#define SIO_NOTIFY_PROBE_LIMIT      100000U
#define SIO_NOTIFY_CALLS_LIMIT      1000U

static const char sio_notify_line_a[] =
  "A:0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwx\r\n";
static const char sio_notify_line_b[] =
  "B:0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwx\r\n";

static volatile struct {
  const uint8_t             *next;              /* Next frame to write.*/
  uint32_t                  left;               /* Frames to write.*/
  uint32_t                  written;            /* Frames written.*/
  uint32_t                  calls;              /* Callbacks served.*/
} sio_notify;

static void sio_notify_put(hal_sio_driver_c *siop) {

  if ((sio_notify.left > 0U) && !sioIsTXFullX(siop)) {
    sioPutX(siop, (uint_fast16_t)*sio_notify.next);
    sio_notify.next++;
    sio_notify.left--;
    sio_notify.written++;
  }
}

static void sio_notify_put_cb(void *ip) {

  sio_notify.calls++;
  sio_notify_put((hal_sio_driver_c *)ip);
}

static void sio_notify_write_cb(void *ip) {
  hal_sio_driver_c *siop = (hal_sio_driver_c *)ip;
  size_t n;

  sio_notify.calls++;
  n = sioAsyncWriteX(siop, sio_notify.next, (size_t)sio_notify.left);
  sio_notify.next    += n;
  sio_notify.left    -= (uint32_t)n;
  sio_notify.written += (uint32_t)n;
  if (sio_notify.left == 0U) {
    sioClearEnableFlagsX(siop, SIO_EV_TX_NOTFULL);
  }
}

static void sio_notify_idle_cb(void *ip) {
  hal_sio_driver_c *siop = (hal_sio_driver_c *)ip;

  /* The limit ends the check if the callback is called over and over.*/
  sio_notify.calls++;
  if (sio_notify.calls < SIO_NOTIFY_CALLS_LIMIT) {
    sioSetEnableFlagsX(siop, SIO_EV_TX_NOTFULL);
  }
}

static void check_sio_tx_notify(void) {
  static const uint8_t eol[2] = {(uint8_t)'\r', (uint8_t)'\n'};
  uint32_t i, t0, reads, cycles, mask, first[4];
  uint32_t a_written, a_calls, b_written, b_calls, c_calls;
  size_t n;
  msg_t msg;
  bool started;

  reads = cycles = mask = 0U;
  a_written = a_calls = b_written = b_calls = c_calls = 0U;

  /* The console sends what it has buffered, then it is stopped.*/
  chThdSleepMilliseconds(20);
  drvStop(&bsio1);
  started = (bool)(drvStart(&SIOD1, NULL) == HAL_RET_SUCCESS);
  if (started) {

    /* No events, and the idle frame sent after the start is over: the
       transmitter is idle and the data register is empty.*/
    sioWriteEnableFlags(&SIOD1, SIO_EV_NONE);
    chThdSleepMilliseconds(2);

    /* Probe. The registers are accessed directly, the driver would put its
       own code between the write and the reads: the first four reads follow
       the write one after the other, then the register is polled. The line
       feed ends what is on the console line.*/
    chSysLock();
    t0 = chSysGetRealtimeCounterX();
    USART1->DATAR = (uint32_t)'\n';
    first[0] = USART1->STATR;
    first[1] = USART1->STATR;
    first[2] = USART1->STATR;
    first[3] = USART1->STATR;
    reads = 5U;
    while (((USART1->STATR & USART_STATR_TXE) == 0U) &&
           (reads < SIO_NOTIFY_PROBE_LIMIT)) {
      reads++;
    }
    cycles = chSysGetRealtimeCounterX() - t0;
    chSysUnlock();

    /* The read reported is the first one from which all the reads found
       the register empty: an earlier read that found it empty, followed by
       one that found it full, saw the state from before the write. The
       first four reads are reported as they are too, bit 0 is the first.*/
    if (reads == 5U) {
      while ((reads > 1U) &&
             ((first[reads - 2U] & USART_STATR_TXE) != 0U)) {
        reads--;
      }
    }
    for (i = 0U; i < 4U; i++) {
      if ((first[i] & USART_STATR_TXE) != 0U) {
        mask |= 1U << i;
      }
    }
    chThdSleepMilliseconds(2);

    /* Case A. The frame put here goes to the idle shift register.*/
    sio_notify.next    = (const uint8_t *)sio_notify_line_a;
    sio_notify.left    = SIO_NOTIFY_FRAMES;
    sio_notify.written = 0U;
    sio_notify.calls   = 0U;
    drvSetCallbackX(&SIOD1, sio_notify_put_cb);
    sioWriteEnableFlags(&SIOD1, SIO_EV_TX_NOTFULL);
    chSysLock();
    sio_notify_put(&SIOD1);
    chSysUnlock();
    chThdSleepMilliseconds(20);
    a_written = sio_notify.written;
    a_calls   = sio_notify.calls;

    /* Case B. The transmitter is idle before each message, 2ms are more
       than ten frames.*/
    sioWriteEnableFlags(&SIOD1, SIO_EV_NONE);
    drvSetCallbackX(&SIOD1, sio_notify_write_cb);
    sio_notify.left    = 0U;
    sio_notify.calls   = 0U;
    sio_notify.written = (uint32_t)sioAsyncWriteX(
                           &SIOD1, (const uint8_t *)sio_notify_line_b, 1U);
    for (i = 1U; i < SIO_NOTIFY_FRAMES; i++) {
      chThdSleepMilliseconds(2);
      sio_notify.next = (const uint8_t *)&sio_notify_line_b[i];
      sio_notify.left = 1U;
      sioSetEnableFlags(&SIOD1, SIO_EV_TX_NOTFULL);
    }
    chThdSleepMilliseconds(2);
    b_written = sio_notify.written;
    b_calls   = sio_notify.calls;

    /* Case C. The frames written here make the next empty data register
       a new event, which is notified when the event is enabled.*/
    sioWriteEnableFlags(&SIOD1, SIO_EV_NONE);
    drvSetCallbackX(&SIOD1, sio_notify_idle_cb);
    n = sioAsyncWriteX(&SIOD1, eol, sizeof eol);
    chThdSleepMilliseconds(2);
    if (n < sizeof eol) {
      (void)sioAsyncWriteX(&SIOD1, &eol[n], sizeof eol - n);
      chThdSleepMilliseconds(2);
    }
    sio_notify.calls = 0U;
    sioWriteEnableFlags(&SIOD1, SIO_EV_TX_NOTFULL);
    chThdSleepMilliseconds(10);
    c_calls = sio_notify.calls;
    drvStop(&SIOD1);
  }
  msg = drvStart(&bsio1, NULL);
  chDbgAssert(msg == HAL_RET_SUCCESS, "buffered SIO restart failed");

  /* The line fits in the RAM log line, verdict included.*/
  print("\r\n+++ sio tx notify probe: register empty from status read ");
  print_u(reads);
  print(", first four reads mask ");
  print_u(mask);
  print(", the reads took ");
  print_u(cycles);
  print(" cycles");
  print_result(started && (reads < SIO_NOTIFY_PROBE_LIMIT));
  print("+++ sio tx notify A: frames ");
  print_u(a_written);
  print(" callbacks ");
  print_u(a_calls);
  print(", expected ");
  print_u(SIO_NOTIFY_FRAMES);
  print(" and ");
  print_u(SIO_NOTIFY_FRAMES);
  print_result((a_written == SIO_NOTIFY_FRAMES) &&
               (a_calls == SIO_NOTIFY_FRAMES));
  print("+++ sio tx notify B: frames ");
  print_u(b_written);
  print(" callbacks ");
  print_u(b_calls);
  print(", expected ");
  print_u(SIO_NOTIFY_FRAMES);
  print(" and ");
  print_u(SIO_NOTIFY_FRAMES - 1U);
  print_result((b_written == SIO_NOTIFY_FRAMES) &&
               (b_calls == (SIO_NOTIFY_FRAMES - 1U)));
  print("+++ sio tx notify C: callbacks ");
  print_u(c_calls);
  print(" with nothing written, expected 1");
  print_result(c_calls == 1U);
}

/*
 * Ticks served late: the tick interrupt is held off for five and a half
 * periods, the system time must not fall behind the realtime counter.
 */
static void check_tick_late(void) {
  uint32_t period, c0, c1, ticks, periods;
  systime_t t0, t1;

  period = halClockGetPointX(CLK_HCLK) / CH_CFG_ST_FREQUENCY;
  chThdSleep(1);
  chSysLock();
  t0 = chVTGetSystemTimeX();
  c0 = chSysGetRealtimeCounterX();
  while ((chSysGetRealtimeCounterX() - c0) < ((period * 11U) / 2U)) {
  }
  chSysUnlock();
  chThdSleep(10);
  chSysLock();
  t1 = chVTGetSystemTimeX();
  c1 = chSysGetRealtimeCounterX();
  chSysUnlock();

  ticks   = (uint32_t)chTimeDiffX(t0, t1);
  periods = (c1 - c0) / period;
  print("+++ late tick: ");
  print_u(ticks);
  print(" ticks in ");
  print_u(periods);
  print(" tick periods");
  print_result((ticks == periods) || ((ticks + 1U) == periods) ||
               (ticks == (periods + 1U)));
}

/*
 * Receiver idle notification on the console USART, without the buffering
 * layer: a thread waits for the line to go idle with nobody reading, the
 * first byte sent by the test tool after the prompt line must wake it up
 * when the line is quiet again. The byte is then echoed and the console
 * restarted. The result word, also in the log header: bit 7 check run,
 * bit 0 woken, bit 1 timed out, bit 2 a byte was read, bits 8 to 15 the
 * byte.
 */
static void check_sio_rx_idle(void) {
  uint32_t result;
  msg_t msg;

  print("+++ sio rx idle: send one byte within 10 s\r\n");
  chThdSleepMilliseconds(20);
  drvStop(&bsio1);
  result = 0x80U;
  if (drvStart(&SIOD1, NULL) == HAL_RET_SUCCESS) {
    msg = sioSynchronizeRXIdle(&SIOD1, TIME_S2I(10));
    result |= (msg == MSG_OK) ? 1U : 2U;
    if (msg == MSG_OK) {
      chSysLock();
      if (!sioIsRXEmptyX(&SIOD1)) {
        uint8_t c = (uint8_t)sioGetX(&SIOD1);

        result |= 4U | ((uint32_t)c << 8);
        test_log.rx_count++;
        test_log.rx_checksum = (test_log.rx_checksum * 31U) + (uint32_t)c;
        sioPutX(&SIOD1, (uint_fast16_t)c);
      }
      chSysUnlock();
      (void)sioSynchronizeTXEnd(&SIOD1, TIME_MS2I(20));
    }
    drvStop(&SIOD1);
  }
  test_log.rx_idle_result = result;
  msg = drvStart(&bsio1, NULL);
  chDbgAssert(msg == HAL_RET_SUCCESS, "buffered SIO restart failed");

  if ((result & 2U) != 0U) {
    print("\r\n+++ sio rx idle: no byte from the host, not checked\r\n");
  }
  else {
    print("\r\n+++ sio rx idle: woken by the first byte, byte read");
    print_result((result & 5U) == 5U);
  }
}

/*
 * LED blinker thread.
 */
static THD_WORKING_AREA(waThread1, 256);
static THD_FUNCTION(Thread1, arg) {

  (void)arg;
  chRegSetThreadName("blinker");
  while (true) {
    palToggleLine(LINE_LED1);
    chThdSleepMilliseconds(250);
  }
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
  msg_t msg;

  memset((void *)&test_log, 0, 128U);
  test_log.magic = LOG_MAGIC;

  /*
   * System initializations.
   * - HAL initialization, this also initializes the configured device drivers
   *   and performs the board-specific initializations.
   * - Kernel initialization, the main() function becomes a thread and the
   *   RTOS is active.
   */
  halInit();
  chSysInit();

  /*
   * Activates the console buffered SIO driver using the default
   * configuration.
   */
  bsioObjectInit(&bsio1, &SIOD1, rxbuf, sizeof rxbuf, txbuf, sizeof txbuf);
  msg = drvStart(&bsio1, NULL);
  chDbgAssert(msg == HAL_RET_SUCCESS, "buffered SIO start failed");
  console = (BaseSequentialStream *)&bsio1.chn;

  /* Leaves time for a debug probe to finish talking to the chip after a
     reset before anything interesting happens.*/
  chThdSleepMilliseconds(500);

  print("\r\n+++ " BOARD_NAME " -- " PLATFORM_NAME " -- ChibiOS/RT "
        CH_KERNEL_VERSION "\r\n");
  check_memory();
  check_clock();
  check_lsi();
  check_tick();
  check_pal();
  check_sio_tx();
  check_sio_events();
  check_sio_tx_notify();
  check_tick_late();

  chThdCreateStatic(waThread1, sizeof waThread1, NORMALPRIO + 1, Thread1,
                    NULL);

  /* The test suites, skipped when DEMO_QUICK is defined at build time in
     order to get to the echo loop at once.*/
#if !defined(DEMO_QUICK)
  test_log.rt_failed    = (uint32_t)test_execute(&tee_stream, &rt_test_suite);
  test_log.oslib_failed = (uint32_t)test_execute(&tee_stream,
                                                 &oslib_test_suite);
#endif
  check_sio_rx_idle();
  print("+++ done\r\n");
  chThdSleepMilliseconds(100);

  /* The log is complete, a probe can read it from now on: reading it
     disturbs the program, which only matters to the echo loop below.*/
  test_log.status = 1U;

  /* Echo of whatever is received on the console. The event flags of the
     console, receive errors among them, are accumulated for a test tool
     that sends malformed frames on purpose.*/
  chEvtRegisterMaskWithFlags(&bsio1.event, &console_listener, EVENT_MASK(0),
                             (eventflags_t)-1);
  while (true) {
    eventflags_t flags;
    uint8_t c;

    if (stmRead(console, &c, 1U) == 1U) {
      flags = chEvtGetAndClearFlags(&console_listener);
      test_log.rx_flags |= (uint32_t)flags;
      if ((flags & (CHN_FL_PARITY_ERR | CHN_FL_FRAMING_ERR | CHN_FL_NOISE_ERR |
                    CHN_FL_OVERRUN_ERR | CHN_FL_RX_BREAK)) != 0U) {
        test_log.rx_error_reads++;
      }
      /* Count and order-sensitive checksum of what was received, for a
         test tool to compare with what it sent.*/
      test_log.rx_count++;
      test_log.rx_checksum = (test_log.rx_checksum * 31U) + (uint32_t)c;
      (void)stmPut(console, c);
    }
  }
}
