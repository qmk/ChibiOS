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
 * @file    RT-XHAL-CH572D/main.c
 * @brief   CH572D and CH570D clock, PAL and SIO test.
 * @details Leave PA8 open on CH572D or PA9 open on CH570D.
 *          Its internal pulls exercise both GPIO edges.
 *          After the self-test the UART1 interrupt callback echoes data
 *          on PA3 (TX) and PA2 (RX) at 115200 baud, 8N1. Keep PA0
 *          and PA1 available for the debugger.
 * @note    Use 60 MHz under load. At 6.4 and 16 MHz, unrelated IRQs
 *          can overrun the FIFO at 115200 baud. The elapsed count tests
 *          tick consistency. Time CLOCK to PASS externally for frequency.
 */

#include "ch.h"
#include "hal.h"

/* Leave the test pin open. PA8 can be held high by the CH570D board. */
#if defined(CH570D)
#define LINE_TEST                   PAL_LINE(GPIOA, 9U)
#else
#define LINE_TEST                   PAL_LINE(GPIOA, 8U)
#endif

static volatile unsigned edges;

/**
 * @brief   Counts callbacks on the unconnected test line.
 *
 * @param[in] arg       unused callback argument
 *
 * @isr
 */
static void edge_cb(void *arg) {

  (void)arg;
  edges++;
}

#define WAIT_TIME                   TIME_MS2I(100)
#define STRINGIFY_(x)               #x
#define STRINGIFY(x)                STRINGIFY_(x)

static bool send_bytes(const uint8_t *data, size_t n) {

  while (n != 0U) {
    size_t sent = chnWriteTimeout(&SIOD1.chn, data, n, WAIT_TIME);

    if (sent == 0U) {
      return false;
    }
    data += sent;
    n -= sent;
  }
  return true;
}

static bool print_line(const char *line) {
  size_t n = 0U;

  while (line[n] != '\0') {
    n++;
  }
  return send_bytes((const uint8_t *)line, n) &&
         (sioSynchronizeTXEnd(&SIOD1, WAIT_TIME) == MSG_OK);
}

/* Use the last eight bytes of the clock marker to fill the TX FIFO on
   PA3. With all notifications masked, only the TX end waiter needs the
   completion interrupt.*/
static bool test_tx_end(void) {
  static const uint8_t tail[] = " CLOCK\r\n";
  const size_t n = sizeof tail - 1U;
  sioevents_t enabled = sioGetEnableFlagsX(&SIOD1);
  bool ok;

  if (!print_line(PLATFORM_NAME)) {
    return false;
  }
  sioWriteEnableFlags(&SIOD1, SIO_EV_NONE);
  ok = (sioAsyncWriteX(&SIOD1, tail, n) == n) &&
       sioIsTXOngoingX(&SIOD1) &&
       (sioSynchronizeTXEnd(&SIOD1, WAIT_TIME) == MSG_OK) &&
       !sioIsTXOngoingX(&SIOD1);
  sioWriteEnableFlags(&SIOD1, enabled);
  return ok;
}

/* Exercise live configuration without relying on UART modem loopback.*/
static bool test_config(void) {
  static const SIOConfig slow = { .baud = 9600U, .lcr = CH5_UART_LCR_8N1 };
  static const SIOConfig invalid = { .baud = 0U, .lcr = CH5_UART_LCR_8N1 };

  return (drvSetCfgX(&SIOD1, &slow) == HAL_RET_SUCCESS) &&
         (drvSetCfgX(&SIOD1, &invalid) == HAL_RET_CONFIG_ERROR) &&
         (drvSelectCfgX(&SIOD1, 1U) == NULL) && (SIOD1.config == &slow);
}

/* The UART baud divider is rounded. Buffer the difference between the
   host and board rates during bursts, particularly at the reset clock.
   The ring belongs to the UART callback only.*/
/**
 * @brief   Moves bytes between the UART FIFOs and the private ring.
 * @details Runs without the system lock. Requests TX space events only
 *          while the ring holds bytes. No thread shares its indices.
 *
 * @param[in] arg       pointer to the UART1 driver
 *
 * @isr
 */
static __attribute__((section(".ramtext"))) void echo_cb(void *arg) {
  static uint8_t queue[256];
  static size_t head, tail, used;
  SIODriver *siop = arg;
  size_t n;

  while (!sioIsRXEmptyX(siop) && (used < sizeof queue)) {
    n = sizeof queue - tail;
    if (n > sizeof queue - used) {
      n = sizeof queue - used;
    }
    n = sioAsyncReadX(siop, &queue[tail], n);
    tail = (tail + n) % sizeof queue;
    used += n;
  }
  while ((used > 0U) && !sioIsTXFullX(siop)) {
    n = sizeof queue - head;
    if (n > used) {
      n = used;
    }
    n = sioAsyncWriteX(siop, &queue[head], n);
    head = (head + n) % sizeof queue;
    used -= n;
  }
  if (sioHasRXErrorsX(siop)) {
    (void)sioGetAndClearErrorsX(siop);
  }
  if ((sioGetEnableFlagsX(siop) & SIO_EV_TX_NOTFULL) != 0U) {
    if (used == 0U) {
      sioClearEnableFlagsX(siop, SIO_EV_TX_NOTFULL);
    }
  }
  else if (used > 0U) {
    sioSetEnableFlagsX(siop, SIO_EV_TX_NOTFULL);
  }
}

/**
 * @brief   Checks device ID, clock, timer, SIO restart and GPIO edges.
 * @return              This function does not return.
 */
int main(void) {
  halcnt_t start, elapsed;
  bool ok;

  halInit();
  chSysInit();

  if (drvStart(&SIOD1, NULL) != HAL_RET_SUCCESS) {
    chSysHalt("UART1");
  }
  ok = test_config();
  drvStop(&SIOD1);
  if (drvStart(&SIOD1, NULL) != HAL_RET_SUCCESS) {
    chSysHalt("UART1 restart");
  }

  ok = ok && print_line(BOARD_NAME " RT/XHAL " __DATE__ " " __TIME__
                        " " STRINGIFY(CH5_SYSCLK) "\r\n");
  ok = ok && (CH5_CHIP_ID == CH5_EXPECTED_ID) &&
       ((CH5_CLK_SYS_CFG & CH5_CLK_SYS_MASK) == CH5_CLK_SELECT);
  palSetLineMode(LINE_TEST, PAL_MODE_INPUT_PULLDOWN);
  chThdSleepMilliseconds(2);
  ok = ok && (palReadLine(LINE_TEST) == PAL_LOW);
  palSetLineCallback(LINE_TEST, edge_cb, NULL);
  palEnableLineEvent(LINE_TEST, PAL_EVENT_MODE_BOTH_EDGES);
  start = HAL_LLD_GET_CNT_VALUE();
  palSetLineMode(LINE_TEST, PAL_MODE_INPUT_PULLUP);
  chThdSleepMilliseconds(100);
  elapsed = HAL_LLD_GET_CNT_VALUE() - start;
  ok = ok && (elapsed > CH5_HCLK / 11U) && (elapsed < CH5_HCLK / 9U) &&
       (palReadLine(LINE_TEST) == PAL_HIGH) && (edges == 1U);
  palSetLineMode(LINE_TEST, PAL_MODE_INPUT_PULLDOWN);
  chThdSleepMilliseconds(2);
  palDisableLineEvent(LINE_TEST);
  ok = ok && (edges == 2U) && (palReadLine(LINE_TEST) == PAL_LOW);
  palSetLineMode(LINE_TEST, PAL_MODE_RESET);
  ok = test_tx_end() && ok;
  chThdSleepMilliseconds(1000);
  (void)print_line(ok ? PLATFORM_NAME " PASS\r\n" :
                        PLATFORM_NAME " FAIL\r\n");

  /* The drvStart() call enabled all the events. Clear them while the
     callback is installed, enabling RX_NOTEMPTY again then serves the data
     still pending in the FIFO, whatever the SIO driver did with it. Data
     beyond the FIFO depth is lost to overrun.*/
  sioWriteEnableFlags(&SIOD1, 0U);
  drvSetCallbackX(&SIOD1, echo_cb);
  sioWriteEnableFlags(&SIOD1, SIO_EV_RX_NOTEMPTY | SIO_EV_ALL_ERRORS |
                      SIO_EV_RX_BREAK);

  /* The callback owns the echo path. Sleep without a virtual timer so
     the tick handler has less work at 6.4 MHz. A one-second timer here
     produced occasional RX overruns at 115200 baud in full duplex.*/
  while (true) {
    chThdSleep(TIME_INFINITE);
  }
}
