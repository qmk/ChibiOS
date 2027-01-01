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
 * Test of the PSRAM of the CH32V467. The memory is started by the clocks
 * initialization, reaching main() means that it answered. The results go to
 * the console, SIOD1 at 115200 8N1, and to the psram_test_* variables.
 */

#include "ch.h"
#include "hal.h"
#include "oop_chprintf.h"

#define PSRAM_WORDS                 (CH32_PSRAM_SIZE / sizeof (uint32_t))
#define PSRAM_ALLOCATION            (64U * 1024U)

volatile uint32_t psram_test_failures = 0U;
volatile uint32_t psram_test_done     = 0U;

static hal_buffered_sio_c bsio1;
static uint8_t rxbuf[16];
static uint8_t txbuf[64];
static BaseSequentialStream *console;
static memory_heap_t psram_heap;

static uint32_t *const psram = (uint32_t *)CH32_PSRAM_MEMORY_BASE;

static void report(const char *name, uint32_t errors) {

  chprintf(console, "+++ %s: %lu errors, %s\r\n", name, errors,
           errors == 0U ? "PASS" : "FAIL");
  if (errors != 0U) {
    psram_test_failures++;
  }
}

static uint32_t kb_per_second(sysinterval_t time) {
  uint32_t ms = (uint32_t)TIME_I2MS(time);

  return ms == 0U ? 0U : ((CH32_PSRAM_SIZE / 1024U) * 1000U) / ms;
}

/*
 * Every word holds its own index, or its complement: finds address lines
 * and capacity errors, then data lines stuck at any level.
 */
static void test_words(const char *name, uint32_t mask) {
  volatile uint32_t *p = psram;
  uint32_t i, errors = 0U;
  systime_t start;
  sysinterval_t write_time, read_time;

  start = chVTGetSystemTime();
  for (i = 0U; i < PSRAM_WORDS; i++) {
    p[i] = i ^ mask;
  }
  write_time = chVTTimeElapsedSinceX(start);

  start = chVTGetSystemTime();
  for (i = 0U; i < PSRAM_WORDS; i++) {
    if (p[i] != (i ^ mask)) {
      errors++;
    }
  }
  read_time = chVTTimeElapsedSinceX(start);

  report(name, errors);
  chprintf(console, "    write %lu kB/s, read %lu kB/s\r\n",
           kb_per_second(write_time), kb_per_second(read_time));
}

/*
 * The contents must survive without accesses, the memory refreshes itself.
 */
static void test_retention(uint32_t mask) {
  volatile uint32_t *p = psram;
  uint32_t i, errors = 0U;

  chThdSleepSeconds(5);
  for (i = 0U; i < PSRAM_WORDS; i++) {
    if (p[i] != (i ^ mask)) {
      errors++;
    }
  }
  report("retention", errors);
}

/*
 * Bytes and halfwords, each write must leave its neighbours alone. Lots with
 * a zero as fifth last character of the lot number are expected to fail, they
 * do not support byte writes.
 */
static void test_narrow(void) {
  volatile uint8_t *p8 = (volatile uint8_t *)psram;
  volatile uint16_t *p16 = (volatile uint16_t *)psram;
  uint32_t i, errors = 0U;

  for (i = 0U; i < 4096U; i += 2U) {
    p8[i] = (uint8_t)i;
  }
  for (i = 1U; i < 4096U; i += 2U) {
    p8[i] = (uint8_t)~i;
  }
  for (i = 0U; i < 4096U; i++) {
    if (p8[i] != (uint8_t)((i & 1U) == 0U ? i : ~i)) {
      errors++;
    }
  }
  report("bytes", errors);

  errors = 0U;
  for (i = 0U; i < 2048U; i += 2U) {
    p16[i] = (uint16_t)i;
  }
  for (i = 1U; i < 2048U; i += 2U) {
    p16[i] = (uint16_t)~i;
  }
  for (i = 0U; i < 2048U; i++) {
    if (p16[i] != (uint16_t)((i & 1U) == 0U ? i : ~i)) {
      errors++;
    }
  }
  report("halfwords", errors);
}

/*
 * The way an application is expected to use the memory.
 */
static void test_heap(void) {
  size_t free_before, free_after;
  uint32_t errors = 0U;
  void *a, *b;

  chHeapObjectInit(&psram_heap, psram, CH32_PSRAM_SIZE);
  (void)chHeapStatus(&psram_heap, &free_before, NULL);
  a = chHeapAlloc(&psram_heap, PSRAM_ALLOCATION);
  b = chHeapAlloc(&psram_heap, PSRAM_ALLOCATION);
  if ((a == NULL) || (b == NULL) || (a == b)) {
    errors++;
  }
  if (a != NULL) {
    chHeapFree(a);
  }
  if (b != NULL) {
    chHeapFree(b);
  }
  (void)chHeapStatus(&psram_heap, &free_after, NULL);
  if (free_after != free_before) {
    errors++;
  }
  report("heap", errors);
}

int main(void) {
  msg_t msg;

  halInit();
  chSysInit();

  bsioObjectInit(&bsio1, &SIOD1, rxbuf, sizeof rxbuf, txbuf, sizeof txbuf);
  msg = drvStart(&bsio1, NULL);
  chDbgAssert(msg == HAL_RET_SUCCESS, "buffered SIO start failed");
  console = (BaseSequentialStream *)&bsio1.chn;

  chprintf(console, "\r\n+++ " PLATFORM_NAME " PSRAM, %lu kB at %lu Hz\r\n",
           (uint32_t)(CH32_PSRAM_SIZE / 1024U), (uint32_t)CH32_PSRAMCLK);

  test_words("words", 0U);
  test_words("complemented words", 0xFFFFFFFFU);
  test_retention(0xFFFFFFFFU);
  test_narrow();
  test_heap();

  chprintf(console, "+++ done, %lu tests failed\r\n", psram_test_failures);
  psram_test_done = 1U;

  while (true) {
    palToggleLine(LINE_LED1);
    chThdSleepMilliseconds(psram_test_failures == 0U ? 500 : 100);
  }
}
