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
 * Generic CH582F. Leave PA8 open. Its internal pulls exercise the edge
 * detector. UART0 on PB7/PB4 echoes at 115200 baud after the self-test.
 */

#include "ch.h"
#include "hal.h"

#define LINE_TEST                   PAL_LINE(GPIOA, 8U)

static volatile unsigned edges;

static void edge_cb(void *arg) {

  (void)arg;
  edges++;
}

#define WAIT_TIME                   TIME_MS2I(100)
/* Output latch of port A apart from LINE_TEST. All its pads are inputs.*/
#define LATCH_MASK                  0xFEFFU
#define LATCH_TEST                  0x5AA5U
#define STRINGIFY_(x)               #x
#define STRINGIFY(x)                STRINGIFY_(x)

static bool send_bytes(const uint8_t *data, size_t n) {

  while (n != 0U) {
    size_t sent = chnWriteTimeout(&SIOD0.chn, data, n, WAIT_TIME);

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
         (sioSynchronizeTXEnd(&SIOD0, WAIT_TIME) == MSG_OK);
}

/* Use the last eight bytes of the clock marker to fill the TX FIFO on
   PB7. With all notifications masked and loopback off, only the TX end
   waiter needs the completion interrupt.*/
static bool test_tx_end(void) {
  static const uint8_t tail[] = " CLOCK\r\n";
  const size_t n = sizeof tail - 1U;
  sioevents_t enabled = sioGetEnableFlagsX(&SIOD0);
  bool ok;

  if (!print_line("CH582F")) {
    return false;
  }
  sioWriteEnableFlags(&SIOD0, SIO_EV_NONE);
  ok = (sioAsyncWriteX(&SIOD0, tail, n) == n) &&
       sioIsTXOngoingX(&SIOD0) &&
       (sioSynchronizeTXEnd(&SIOD0, WAIT_TIME) == MSG_OK) &&
       !sioIsTXOngoingX(&SIOD0);
  sioWriteEnableFlags(&SIOD0, enabled);
  return ok;
}

static void end_loopback(virtual_timer_t *vtp, void *arg) {

  (void)vtp;
  (void)arg;
  UART0->MCR = CH5_UART_MCR_INT_OE;
}

/* UART0 has an internal loopback. Exercise the full FIFO, then deliberately
   overrun it and prove the next good frame can still be received. OUT2
   loops back to DCD in this mode. Allow the frames to arrive at 9600
   baud, then leave loopback before waiting for the interrupt.*/
static unsigned test_fifo(void) {
  static const SIOConfig slow = { .baud = 9600U, .lcr = CH5_UART_LCR_8N1 };
  static const SIOConfig invalid = { .baud = 0U, .lcr = CH5_UART_LCR_8N1 };
  static const uint8_t data[] = {0U, 255U, 1U, 2U, 3U, 4U, 5U, 6U};
  static virtual_timer_t loopback_vt;
  uint8_t rx[sizeof data];
  size_t i;

  if ((drvSetCfgX(&SIOD0, &slow) != HAL_RET_SUCCESS) ||
      (drvSetCfgX(&SIOD0, &invalid) != HAL_RET_CONFIG_ERROR) ||
      (drvSelectCfgX(&SIOD0, 1U) != NULL) ||
      (SIOD0.config != &slow)) {
    return 1U;
  }
  UART0->MCR |= CH5_UART_MCR_LOOP;
  if (sioAsyncWriteX(&SIOD0, data, sizeof data) != sizeof data) {
    return 2U;
  }
  chThdSleepMilliseconds(13);
  UART0->MCR = CH5_UART_MCR_INT_OE;
  if (sioSynchronizeRX(&SIOD0, WAIT_TIME) != MSG_OK) {
    return 3U;
  }
  if (sioSynchronizeTXEnd(&SIOD0, WAIT_TIME) != MSG_OK) {
    return 4U;
  }
  if (sioIsTXOngoingX(&SIOD0) ||
      (sioGetAndClearEventsX(&SIOD0, SIO_EV_TX_END) != SIO_EV_TX_END) ||
      (sioGetAndClearEventsX(&SIOD0, SIO_EV_TX_END) != 0U)) {
    return 5U;
  }
  if ((sioSynchronizeRXIdle(&SIOD0, WAIT_TIME) != MSG_OK) ||
      (sioAsyncReadX(&SIOD0, rx, sizeof rx) != sizeof rx) ||
      !sioIsRXEmptyX(&SIOD0) || sioHasRXErrorsX(&SIOD0)) {
    return 6U;
  }
  for (i = 0U; i < sizeof rx; i++) {
    if (rx[i] != data[i]) {
      return 7U;
    }
  }

  UART0->MCR |= CH5_UART_MCR_LOOP;
  if (!send_bytes(data, sizeof data)) {
    return 8U;
  }
  chThdSleepMilliseconds(12);
  if (!send_bytes(data, 2U)) {
    return 8U;
  }
  chThdSleepMilliseconds(5);
  UART0->MCR = CH5_UART_MCR_INT_OE;
  if ((sioSynchronizeRX(&SIOD0, WAIT_TIME) != SIO_MSG_ERRORS) ||
      (sioGetAndClearErrorsX(&SIOD0) != SIO_EV_OVERRUN_ERR) ||
      (sioGetAndClearErrorsX(&SIOD0) != 0U) ||
      (sioAsyncReadX(&SIOD0, rx, sizeof rx) != sizeof rx)) {
    return 9U;
  }

  /* The receiver is still empty when the wait starts. The timer leaves
     loopback after the frame and the interrupt has to wake the thread.*/
  chVTObjectInit(&loopback_vt);
  UART0->MCR |= CH5_UART_MCR_LOOP;
  chVTSet(&loopback_vt, TIME_MS2I(5), end_loopback, NULL);
  sioPutX(&SIOD0, 0xA5U);
  if (!sioIsRXEmptyX(&SIOD0) ||
      (sioSynchronizeRX(&SIOD0, WAIT_TIME) != MSG_OK) ||
      (sioGetX(&SIOD0) != 0xA5) ||
      (sioSynchronizeTXEnd(&SIOD0, WAIT_TIME) != MSG_OK)) {
    return 10U;
  }
  return 0U;
}

/* The UART baud divider is rounded. Buffer the difference between the
   host and board rates during bursts, particularly at the reset clock.
   The ring belongs to the UART callback only.*/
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

int main(void) {
  halcnt_t start, elapsed;
  ioportmask_t latch;
  unsigned stage;
  bool ok;

  halInit();
  chSysInit();

  if (drvStart(&SIOD0, NULL) != HAL_RET_SUCCESS) {
    chSysHalt("UART0");
  }
  stage = test_fifo();
  drvStop(&SIOD0);
  if (drvStart(&SIOD0, NULL) != HAL_RET_SUCCESS) {
    chSysHalt("UART0 restart");
  }

  ok = print_line(BOARD_NAME " RT/XHAL " __DATE__ " " __TIME__
                  " " STRINGIFY(CH5_SYSCLK) "\r\n");
  ok = ok && (CH5_CHIP_ID == 0x82U) &&
       ((CH5_CLK_SYS_CFG & CH5_CLK_SYS_MASK) == CH5_CLK_SELECT);
  latch = palReadLatch(GPIOA);
  palWritePort(GPIOA, LATCH_TEST);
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

  /* The polarity of an event is in the output latch. The other latches of
     the port must not have changed.*/
  palToggleLine(LINE_TEST);
  palToggleLine(LINE_TEST);
  ok = ok && ((palReadLatch(GPIOA) & LATCH_MASK) == (LATCH_TEST & LATCH_MASK));
  palWritePort(GPIOA, latch);
  palSetLineMode(LINE_TEST, PAL_MODE_RESET);
  if (stage != 0U) {
    char failure[] = "FIFO 0\r\n";

    failure[5] = "0123456789ABCDEF"[stage];
    (void)print_line(failure);
    ok = false;
  }
  ok = test_tx_end() && ok;
  chThdSleepMilliseconds(1000);
  (void)print_line(ok ? "CH582F PASS\r\n" : "CH582F FAIL\r\n");

  /* The drvStart() call enabled all the events. Clear them while the
     callback is installed, enabling RX_NOTEMPTY again then serves the data
     still pending in the FIFO, whatever the SIO driver did with it. Data
     beyond the FIFO depth is lost to overrun.*/
  sioWriteEnableFlags(&SIOD0, 0U);
  drvSetCallbackX(&SIOD0, echo_cb);
  sioWriteEnableFlags(&SIOD0, SIO_EV_RX_NOTEMPTY | SIO_EV_ALL_ERRORS |
                      SIO_EV_RX_BREAK);
  while (true) {
    chThdSleepMilliseconds(1000);
  }
}
