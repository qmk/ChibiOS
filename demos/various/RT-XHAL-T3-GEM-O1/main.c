/*
    T3 Gemstone - Copyright (C) 2026 T3 Foundation (https://t3vakfi.org).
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

#include <string.h>

#include "ch.h"
#include "hal.h"

#include "trace.h"

/*
 * SIO configuration for the console. The default configuration would do,
 * it is stated here so the demo shows what a board actually selects.
 */
static const SIOConfig sio_config = {
  .baud                 = 115200U,
  .lcr                  = TI_UART_LCR_8N1,
  .fcr                  = TI_UART_FCR_FIFOEN | TI_UART_FCR_RXTRIGGER_8
};

/*
 * SPI configuration for the ICM-20948 on MCSPI0 channel 3 (SPI0_CS3). Mode 3
 * (CPOL=1, CPHA=1) and a conservative 1 MHz -- the datasheet allows up to
 * 7 MHz, but this demo exercises the driver's paths, it is not a throughput
 * test.
 */
static const SPIConfig spi_icm20948_config = {
  .mode                 = SPI_MODE_FSIZE_8,
  .speed                = 1000000U,
  .clock_mode           = 3U,
  .cs_channel           = 3U
};

/*
 * I2C configuration for MCU_I2C0, the 40-pin header instance (pins 3/5).
 * Standard mode: no sensor is wired to this bus on the Gemstone O1 (both
 * onboard sensors are on SPI), so this is a bus-level smoke test only.
 */
static const I2CConfig i2c0_config = {
  .frequency            = 100000U
};

/*
 * PWM configuration for EPWM0: 1 MHz ticks (1 tick = 1 us) and a 20 ms,
 * 50 Hz period, the usual servo timing. Both outputs are driven, at
 * different widths (see pwm_probe_servo()): they share the time base, so
 * different pulses show that CMPB is independent of CMPA. The prescaler
 * cannot reach 1 MHz exactly, the driver rescales the ticks to the
 * 976.5625 kHz it reaches.
 */
static const PWMConfig pwm0_config = {
  .frequency            = 1000000U,
  .period               = 20000U,
  .enabled_events       = 0U,
  .channels             = {
    {.mode = PWM_OUTPUT_ACTIVE_HIGH},
    {.mode = PWM_OUTPUT_ACTIVE_HIGH}
  }
};

/*
 * PWM configuration for ECAP0 (PWMD3) in APWM mode, same 50 Hz period as
 * EPWM0. eCAP has no prescaler, the frequency must be AM67_ECAP_CLOCK: the
 * period and the width are 125 MHz ticks, not microseconds.
 */
static const PWMConfig pwm_ecap0_config = {
  .frequency            = AM67_ECAP_CLOCK,
  .period               = 2500000U,
  .enabled_events       = 0U,
  .channels             = {
    {.mode = PWM_OUTPUT_ACTIVE_HIGH},
    {.mode = PWM_OUTPUT_DISABLED}
  }
};

/*
 * WDG configuration: 1.3 s timeout, close to the 1.34 s limit of the RTI
 * at 25 MHz, serviced every 500 ms by the heartbeat thread.
 */
static const WDGConfig wdg_config = {
  .timeout_ms           = 1300U
};

/*
 * Writes a string to the console, blocking until the last character has
 * left the transmitter.
 */
static void console_write(const char *s) {
  size_t n = strlen(s);

  while (n > 0U) {
    size_t wr = sioAsyncWriteX(&SIOD1, (const uint8_t *)s, n);

    s += wr;
    n -= wr;

    if (n > 0U) {
      /* TX FIFO full, let something else run before trying again.*/
      chThdSleepMilliseconds(1);
    }
  }
}

/*
 * SPI self-test against the onboard ICM-20948 on MCSPI0 channel 3.
 *
 * The device answers a fixed, documented value on WHO_AM_I, which is what
 * makes it usable as a test: a driver that shifts the transaction by one
 * frame, truncates the last one or leaves a word behind in the receive
 * register returns something other than 0xEA rather than nothing at all.
 *
 * Three paths, because they fail differently:
 *
 *   - the polled exchange, which is the bring-up path and touches neither
 *     the interrupt nor the transfer state machine;
 *   - the interrupt-driven exchange, immediately followed by an unselect.
 *     The chip select must not drop until the last frame has left the shift
 *     register, and receive-register-full happens before that;
 *   - an aborted transfer followed immediately by a new one. The frame in
 *     flight when the abort lands has to be accounted for, otherwise it
 *     turns up as the first word of the next transaction and every word
 *     after it reads one position late. Repeated, because what it is
 *     guarding against is a race and one pass through it proves little.
 *
 * Like the SIO self-test below, this requires the peripheral to belong to
 * this firmware alone, and for the same reason: the interrupt is shared. A
 * host OS with a driver bound to the same McSPI instance in its device tree
 * -- on the T3 Gemstone O1 image that is 4b00000.spi with spidev on every
 * chip select -- services this interrupt too, and Linux's omap2-mcspi
 * handler answers it by writing MCSPI_IRQENABLE, a module-global register,
 * to zero. That silently disarms the transfer in progress here, which then
 * stalls with its frames unreceived; measured at 7 stalls in 20 attempts.
 * The polled path raises no interrupt and is immune, so a passing polled
 * probe says nothing about this. Unbind the host driver, or reserve the node
 * for the firmware, before drawing conclusions from a stall.
 *
 * Returns the name of the failing step, NULL if the bus passed.
 */
#define ICM20948_READ           0x80U
#define ICM20948_WHO_AM_I       0x00U
#define ICM20948_WHO_AM_I_VALUE 0xEAU

/* Frames started and then abandoned by the abort step. Long enough that the
   abort certainly lands while a frame is still shifting -- 16 frames at
   1 MHz take ~128us, and stopping the transfer takes microseconds -- and
   short enough to remain an ordinary register burst for the device.*/
#define SPI_ABORT_FRAMES        16U

/* Abort-and-resume attempts. The frame left in flight by an abort is only
   mishandled some of the time, so one attempt can pass on a driver that
   loses it.*/
#define SPI_ABORT_ROUNDS        8U

/* Bound on the wait for an interrupt-driven transfer. Two frames at 1 MHz
   are ~16us, so this is not a tight deadline; it exists so that a peripheral
   that stops answering -- see the shared-interrupt note above -- fails the
   test instead of blocking the demo forever.*/
#define SPI_SELFTEST_TIMEOUT    TIME_MS2I(50)

/*
 * Runs one interrupt-driven exchange and waits for it, bounded. Returns the
 * synchronization result, with the transfer stopped on timeout so that the
 * driver is left idle either way.
 */
static msg_t spi_exchange_bounded(size_t n, const void *txbuf, void *rxbuf) {
  msg_t msg;

  msg = spiStartExchange(&SPID1, n, txbuf, rxbuf);
  if (msg != HAL_RET_SUCCESS) {
    return msg;
  }

  msg = spiSynchronizeState(&SPID1, HAL_DRV_STATE_COMPLETE,
                            SPI_SELFTEST_TIMEOUT);
  if (msg != MSG_OK) {
    (void)spiStopTransfer(&SPID1, NULL);
  }

  return msg;
}

static const char *spi_selftest(void) {
  static const uint8_t whoami_tx[2] = {ICM20948_READ | ICM20948_WHO_AM_I,
                                       0xFFU};
  static const uint8_t burst_tx[SPI_ABORT_FRAMES] = {
    ICM20948_READ | ICM20948_WHO_AM_I
  };
  uint8_t burst_rx[SPI_ABORT_FRAMES];
  uint8_t rx[2];
  size_t remaining;
  uint8_t whoami;
  unsigned round;

  /* Polled path first: it is the one that works with the least of the driver
     behind it, so a failure here says the bus itself is wrong.*/
  spiSelectX(&SPID1);
  (void)spi_lld_polled_exchange(&SPID1, ICM20948_READ | ICM20948_WHO_AM_I);
  whoami = (uint8_t)spi_lld_polled_exchange(&SPID1, 0xFFU);
  spiUnselectX(&SPID1);

  /* A polled exchange returns 0 on timeout, which is what xfer_timeout is
     for: without it a dead bus is indistinguishable from a device that
     answered 0x00.*/
  if (SPID1.xfer_timeout) {
    return "polled-timeout";
  }
  trace_printf("SPI polled WHO_AM_I = 0x%02x\n", whoami);
  if (whoami != ICM20948_WHO_AM_I_VALUE) {
    return "polled-whoami";
  }

  /* Interrupt-driven, and the unselect follows the completion with nothing
     in between.*/
  spiSelectX(&SPID1);
  if (spi_exchange_bounded(sizeof whoami_tx, whoami_tx, rx) != MSG_OK) {
    spiUnselectX(&SPID1);
    return "irq-exchange";
  }
  spiUnselectX(&SPID1);

  trace_printf("SPI irq WHO_AM_I = 0x%02x\n", rx[1]);
  if (rx[1] != ICM20948_WHO_AM_I_VALUE) {
    return "irq-whoami";
  }

  for (round = 0U; round < SPI_ABORT_ROUNDS; round++) {

    /* A burst is started and stopped while it is still running.*/
    spiSelectX(&SPID1);
    if (spiStartExchange(&SPID1, sizeof burst_tx, burst_tx,
                         burst_rx) != HAL_RET_SUCCESS) {
      spiUnselectX(&SPID1);
      return "abort-start";
    }
    if (spiStopTransfer(&SPID1, &remaining) != HAL_RET_SUCCESS) {
      spiUnselectX(&SPID1);
      return "abort-stop";
    }
    spiUnselectX(&SPID1);

    /* Nothing left to transfer means the burst had already finished and the
       round tested nothing, which is a failed test rather than a passed
       one.*/
    if (remaining == 0U) {
      return "abort-count";
    }

    /* The transfer right behind the abort is the actual check: if the frame
       that was in flight went unaccounted for, it surfaces here as rx[0] and
       the WHO_AM_I lands one position late.*/
    spiSelectX(&SPID1);
    if (spi_exchange_bounded(sizeof whoami_tx, whoami_tx, rx) != MSG_OK) {
      spiUnselectX(&SPID1);
      return "abort-exchange";
    }
    spiUnselectX(&SPID1);

    if (rx[1] != ICM20948_WHO_AM_I_VALUE) {
      trace_printf("SPI post-abort WHO_AM_I = 0x%02x\n", rx[1]);
      return "abort-shift";
    }
  }

  trace_printf("SPI post-abort WHO_AM_I = 0x%02x, %u rounds\n", rx[1],
               (unsigned)SPI_ABORT_ROUNDS);

  return NULL;
}

/*
 * Brings the bus up and runs the self-test, reporting to the trace buffer
 * and the console.
 */
static void spi_probe_icm20948(void) {
  const char *fail;

  /* The board owns the pads: it is the one that knows SPI0_CS3 costs
     MCU_MCAN0_TX on this design.*/
  if (!board_spi0_pinmux(spi_icm20948_config.cs_channel)) {
    trace_printf("SPI chip select %u not available on this board\n",
                 (unsigned)spi_icm20948_config.cs_channel);
    console_write("SPI pinmux FAILED\r\n");
    return;
  }

  board_imu_enable();

  if (drvStart(&SPID1, &spi_icm20948_config) != HAL_RET_SUCCESS) {
    /* The usual cause is the module clock still belonging to Linux, and the
       reads below would then fault rather than return anything.*/
    trace_printf("SPI start failed\n");
    console_write("SPI start FAILED\r\n");
    return;
  }

  fail = spi_selftest();
  trace_printf("SPI selftest %s%s\n", fail == NULL ? "passed" : "FAILED at ",
               fail == NULL ? "" : fail);
  if (fail == NULL) {
    console_write("SPI selftest passed\r\n");
  }
  else {
    console_write("SPI selftest FAILED at ");
    console_write(fail);
    console_write("\r\n");
  }
}

/*
 * Interrupt-driven RX/TX synchronization test.
 *
 * Runs over the internal loopback, so it needs no external wiring and no
 * second port: MCR.LPBK ties the serializer to the deserializer inside the
 * peripheral and leaves the pins alone, the frames are still shifted at the
 * configured baud rate. That is what makes this worth running, a polling
 * loopback check passes on a driver whose interrupt path is dead:
 *
 *   - sioSynchronizeTXEnd() only returns once the shift register has really
 *     drained, which the THRE interrupt alone cannot report.
 *   - the second pass reads while the frames are still on the wire, so the
 *     receiver interrupt and the character timeout are what release it, and
 *     the tail of the pattern is shorter than the FIFO trigger level.
 *
 * The test requires the UART to belong to this firmware alone. A host OS
 * holding the same port, which on a K3 device means a driver bound to it in
 * the device tree, services the same interrupt: reading IIR from that side
 * consumes the character timeout and reading RBR consumes the frames, and
 * this test then fails at "rx-sync" with frames missing. Reserve the port
 * for the firmware before drawing conclusions about the driver.
 *
 * Returns the name of the failing step, NULL if the port passed.
 */
#define SELFTEST_PATTERN        "AM67 SIO selftest pattern"
#define SELFTEST_TIMEOUT        TIME_MS2I(100)
#define SELFTEST_PURGE_LIMIT    256U

/* Shorter than the receive FIFO trigger level, so a burst of this size is
   reported by the character timeout rather than by a receiver interrupt.
   That is the state the driver masks the shared vector in, which is what
   the later passes are about.*/
#define SELFTEST_SHORT          4U

/* Bounded spin used where the test has to sample a window between frames
   arriving and the timeout that follows them.*/
#define SELFTEST_SPIN_LIMIT     2000000U

/* Break length, comfortably longer than the frame time the receiver needs
   to see the line held low before it calls it a break.*/
#define SELFTEST_BREAK_MS       2U

/* More frames than the receiver holds, sent with nothing reading them, so
   the ones past the end of the FIFO are overruns.*/
#define SELFTEST_OVERRUN        (TI_UART_TX_FIFO_DEPTH + 8U)

/* Bound on the loop that fills the transmitter, so a TX-full bit that never
   sets is reported rather than spinning forever.*/
#define SELFTEST_FILL_LIMIT     256U

/*
 * Drains the receiver and drops whatever the line left behind, bounded so
 * that a stuck DR bit is reported rather than hanging the demo.
 */
static bool selftest_purge(void) {
  unsigned i = 0U;

  while (!sioIsRXEmptyX(&SIOD1)) {
    if (i >= SELFTEST_PURGE_LIMIT) {
      return false;
    }
    (void)sioGetX(&SIOD1);
    i++;
  }
  (void)sioGetAndClearEventsX(&SIOD1, SIO_EV_ALL_EVENTS);
  (void)sioGetAndClearErrorsX(&SIOD1);

  return true;
}

/*
 * Waits, without interrupts, for the receiver to hold at least one frame.
 * Used where the test has to observe the receiver between the arrival of a
 * burst and its own timeout.
 */
static bool selftest_wait_rx(void) {
  unsigned i;

  for (i = 0U; i < SELFTEST_SPIN_LIMIT; i++) {
    if (!sioIsRXEmptyX(&SIOD1)) {
      return true;
    }
  }

  return false;
}

/*
 * Reads exactly n frames, synchronizing on the receiver, and discards them.
 */
static const char *selftest_drain(size_t n) {
  uint8_t buf[16];
  size_t left = n;
  unsigned i;

  /* Read in chunks and thrown away, so the amount drained is not bounded by
     the size of anything on this stack.*/
  for (i = 0U; (i < (unsigned)n) && (left > 0U); i++) {
    size_t chunk = (left < sizeof (buf)) ? left : sizeof (buf);

    if (sioSynchronizeRX(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
      return "drain-sync";
    }
    left -= sioAsyncReadX(&SIOD1, buf, chunk);
  }

  return (left > 0U) ? "drain-short" : NULL;
}

/*
 * Reads back the pattern, one synchronization at a time, and verifies it.
 * Bounded by frame count so that a receiver which never completes is
 * reported instead of blocking the demo.
 */
static const char *selftest_readback(const char *pass, const uint8_t *pattern,
                                    size_t n) {
  uint8_t rxbuf[sizeof (SELFTEST_PATTERN)];
  size_t rd = 0U;
  unsigned i;

  for (i = 0U; (i < (unsigned)n) && (rd < n); i++) {
    if (sioSynchronizeRX(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
      trace_printf("  %s: rx stalled with %u of %u frames\n",
                   pass, (unsigned)rd, (unsigned)n);
      return "rx-sync";
    }
    rd += sioAsyncReadX(&SIOD1, &rxbuf[rd], n - rd);
  }

  if (rd < n) {
    return "rx-short";
  }
  if (memcmp(rxbuf, pattern, n) != 0) {
    return "rx-payload";
  }

  return NULL;
}

/*
 * Line errors and the recovery that has to follow them.
 *
 * Both conditions are produced on the port itself, no external stimulus is
 * needed: a break is transmitted and, with the loopback closed, received as
 * one, and an overrun is produced by putting more frames on the wire than
 * the receiver holds with nothing reading them. Reporting them is only half
 * of it. The handler masks the receiver sources when it latches an error,
 * because neither the error nor the frame behind it clears by itself on a
 * level-sensitive line, so it is the acknowledgement and the drain that have
 * to bring reception back; a driver that reports the error and then stops
 * receiving passes a test that only looks at the event mask.
 */
static const char *selftest_errors(void) {
  static const uint8_t pattern[] = SELFTEST_PATTERN;
  const size_t n = sizeof (pattern);
  sioevents_t errors;
  const char *fail;
  unsigned i;

  /* Break: the line is held low for longer than a frame and looped back
     into the receiver, which reports it as a break and pushes one null
     frame behind it.*/
  SIOD1.uart->LCR |= TI_UART_LCR_BRK;
  chThdSleepMilliseconds(SELFTEST_BREAK_MS);
  SIOD1.uart->LCR &= ~TI_UART_LCR_BRK;
  chThdSleepMilliseconds(1);

  /* The synchronization API is the one that has to notice, a pending error
     must come back from it rather than being left for a poll.*/
  if (sioSynchronizeRX(&SIOD1, SELFTEST_TIMEOUT) != SIO_MSG_ERRORS) {
    return "break-unreported";
  }
  errors = sioGetAndClearErrorsX(&SIOD1);
  trace_printf("  pass6: break errors=%02x\n", (unsigned)errors);
  if ((errors & SIO_EV_RX_BREAK) == 0U) {
    return "break-event";
  }
  if (!selftest_purge()) {
    return "break-stuck";
  }

  /* Consumed for good. The line status bits behind a framing error, a
     parity error or a break belong to the frame at the head of the
     receiver and come back as each such frame reaches it, so this is
     asked once the receiver has been emptied and not before.*/
  if (sioGetAndClearErrorsX(&SIOD1) != (sioevents_t)0) {
    return "break-sticky";
  }

  /* A break is reported as an error but classified as a status event, so an
     application can ask for it without asking for any of the error events.
     The line status interrupt has to follow that request, otherwise the
     break is only ever found by a poll and a thread waiting on the port
     sleeps through it. Read from the driver's own register shadow, there is
     no interface that exposes it.*/
  sioWriteEnableFlagsX(&SIOD1, SIO_EV_RX_BREAK);
  if ((SIOD1.ier & TI_UART_IER_ELSI) == 0U) {
    trace_printf("  pass6: break-only ier=%02x\n", (unsigned)SIOD1.ier);
    sioWriteEnableFlagsX(&SIOD1, SIO_EV_ALL_EVENTS);
    return "break-enable";
  }
  sioWriteEnableFlagsX(&SIOD1, SIO_EV_ALL_EVENTS);

  /* Overrun: written a frame at a time, so that the transmitter has to be
     waited on once its FIFO is full, which is the case below.*/
  for (i = 0U; i < SELFTEST_OVERRUN; i++) {
    if (sioIsTXFullX(&SIOD1) &&
        (sioSynchronizeTX(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK)) {
      return "overrun-tx";
    }
    sioPutX(&SIOD1, (uint_fast16_t)'O');
  }
  if (sioSynchronizeTXEnd(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "overrun-txend";
  }

  errors = sioGetAndClearErrorsX(&SIOD1);
  trace_printf("  pass6: overrun errors=%02x\n", (unsigned)errors);
  if ((errors & SIO_EV_OVERRUN_ERR) == 0U) {
    return "overrun-event";
  }

  /* The receiver is full and the vector is masked for it. Draining it is
     the only thing that can lift the mask, and interrupt-driven reception
     has to work immediately afterwards.*/
  if (!selftest_purge()) {
    return "overrun-stuck";
  }
  if (sioAsyncWriteX(&SIOD1, pattern, n) != n) {
    return "tx-write6";
  }

  fail = selftest_readback("pass6", pattern, n);
  if (fail != NULL) {
    return fail;
  }

  return NULL;
}

/*
 * Stop and restart.
 *
 * Performed from the state the driver has the most standing in: the
 * receiver unread, the vector masked for it and the polling timer running.
 * Stopping has to take all of that down, and starting again has to put a
 * working port back rather than one that inherited half of the previous
 * session.
 */
static const char *selftest_restart(void) {
  static const uint8_t pattern[] = SELFTEST_PATTERN;
  const size_t n = sizeof (pattern);

  if (sioAsyncWriteX(&SIOD1, pattern, SELFTEST_SHORT) != SELFTEST_SHORT) {
    return "tx-short5";
  }
  if (!selftest_wait_rx()) {
    return "short-lost5";
  }
  if (sioSynchronizeRXIdle(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "rx-idle-stop";
  }

  drvStop(&SIOD1);
  if (drvStart(&SIOD1, &sio_config) != HAL_RET_SUCCESS) {
    return "restart";
  }

  /* The loopback bit lives in MCR, which neither path touches, but the test
     states what it depends on instead of assuming it survived.*/
  SIOD1.uart->MCR |= TI_UART_MCR_LPBK;

  if (!selftest_purge()) {
    return "restart-stuck";
  }
  if (sioAsyncWriteX(&SIOD1, pattern, n) != n) {
    return "tx-write7";
  }

  return selftest_readback("pass7", pattern, n);
}

/*
 * Transmitter space synchronization, both ways round.
 *
 * First with the vector live, where the transmitter interrupt reports the
 * space, and then with it masked for an unread receiver, where the
 * interrupt cannot run at all and the polling timer is the only thing that
 * can release the waiter. The second one is the case a driver that only
 * carries the end of a transmission through the mask fails.
 */
static const char *selftest_txspace(void) {
  static const uint8_t pattern[] = SELFTEST_PATTERN;
  const size_t n = sizeof (pattern);
  unsigned i;

  for (i = 0U; (i < SELFTEST_FILL_LIMIT) && !sioIsTXFullX(&SIOD1); i++) {
    sioPutX(&SIOD1, (uint_fast16_t)'F');
  }
  if (!sioIsTXFullX(&SIOD1)) {
    return "tx-fill";
  }
  if (sioSynchronizeTX(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "tx-space";
  }
  if (sioSynchronizeTXEnd(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "tx-space-end";
  }
  if (!selftest_purge()) {
    return "tx-space-stuck";
  }

  /* Same again with the vector masked. The short burst below the trigger
     level puts the mask up, then the transmitter is filled behind it.*/
  if (sioAsyncWriteX(&SIOD1, pattern, SELFTEST_SHORT) != SELFTEST_SHORT) {
    return "tx-short6";
  }
  if (!selftest_wait_rx()) {
    return "short-lost6";
  }
  if (sioSynchronizeRXIdle(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "rx-idle-txspace";
  }

  for (i = 0U; (i < SELFTEST_FILL_LIMIT) && !sioIsTXFullX(&SIOD1); i++) {
    sioPutX(&SIOD1, (uint_fast16_t)'F');
  }
  if (!sioIsTXFullX(&SIOD1)) {
    return "tx-fill2";
  }
  if (sioSynchronizeTX(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "tx-space-masked";
  }
  if (sioSynchronizeTXEnd(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "tx-space-end2";
  }

  /* The receiver took more than it holds while the mask was up, so it is
     drained and the port checked once more before the console gets it.*/
  if (!selftest_purge()) {
    return "tx-space-stuck2";
  }
  if (sioAsyncWriteX(&SIOD1, pattern, n) != n) {
    return "tx-write8";
  }

  return selftest_readback("pass8", pattern, n);
}

/*
 * Test body, run with the loopback already closed.
 */
static const char *selftest_body(void) {
  static const uint8_t pattern[] = SELFTEST_PATTERN;
  const size_t n = sizeof (pattern);
  const char *fail;

  if (!selftest_purge()) {
    return "rx-stuck";
  }

  /* First pass, the pattern is shorter than either FIFO so it goes out in
     one write and cannot overrun the receiver while nobody reads it.*/
  if (sioAsyncWriteX(&SIOD1, pattern, n) != n) {
    return "tx-write";
  }

  /* TX end, this is what a driver assuming that THRE and TEMT become true
     together never reports.*/
  if (sioSynchronizeTXEnd(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "tx-end";
  }
  if (sioIsTXOngoingX(&SIOD1)) {
    return "tx-ongoing";
  }

  fail = selftest_readback("pass1", pattern, n);
  if (fail != NULL) {
    return fail;
  }

  /* Second pass, this time the reader does not wait for the transmission to
     complete, so the receiver interrupt is what releases it.*/
  if (sioAsyncWriteX(&SIOD1, pattern, n) != n) {
    return "tx-write2";
  }

  fail = selftest_readback("pass2", pattern, n);
  if (fail != NULL) {
    return fail;
  }

  /* The receiver has been drained, so it must report itself idle, and a
     clean loopback must not have produced a single line error.*/
  if (!sioIsRXIdleX(&SIOD1)) {
    return "rx-idle";
  }
  if (sioGetAndClearErrorsX(&SIOD1) != (sioevents_t)0) {
    return "rx-errors";
  }

  /* Third pass: a transmission started while the receiver is unread. The
     short burst below the trigger level is reported by the character
     timeout, which masks the shared vector; the longer transmission that
     follows is then waited on before anything is read back. Nothing but the
     polling timer can report its end, so this is where a driver that stops
     the transmitter along with the receiver hangs.*/
  if (sioAsyncWriteX(&SIOD1, pattern, SELFTEST_SHORT) != SELFTEST_SHORT) {
    return "tx-short";
  }
  if (!selftest_wait_rx()) {
    return "short-lost";
  }
  if (sioSynchronizeRXIdle(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "rx-idle-masked";
  }
  if (sioAsyncWriteX(&SIOD1, pattern, n) != n) {
    return "tx-write3";
  }
  if (sioSynchronizeTXEnd(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "tx-end-masked";
  }

  /* Acknowledging events with the transmitter idle must not put a
     transmitter interrupt back on an empty FIFO. Repeated, because the
     failure mode is a source that re-raises immediately.*/
  {
    unsigned i;

    for (i = 0U; i < 8U; i++) {
      (void)sioGetAndClearEventsX(&SIOD1, SIO_EV_ALL_EVENTS);
    }
  }

  fail = selftest_drain(SELFTEST_SHORT + n);
  if (fail != NULL) {
    return fail;
  }

  /* Fourth pass: configuration applied while the receiver is unread and the
     vector therefore masked. Reconfiguration resets the FIFOs, which
     destroys what the mask existed for, so interrupt-driven reception has to
     work immediately afterwards.*/
  if (sioAsyncWriteX(&SIOD1, pattern, SELFTEST_SHORT) != SELFTEST_SHORT) {
    return "tx-short2";
  }
  if (!selftest_wait_rx()) {
    return "short-lost2";
  }
  if (sioSynchronizeRXIdle(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "rx-idle-masked2";
  }
  if (drvSetCfgX(&SIOD1, &sio_config) != HAL_RET_SUCCESS) {
    return "setcfg";
  }
  if (sioAsyncWriteX(&SIOD1, pattern, n) != n) {
    return "tx-write4";
  }
  fail = selftest_readback("pass4", pattern, n);
  if (fail != NULL) {
    return fail;
  }

  /* Fifth pass: two receive cycles, the first one's idle event deliberately
     left unconsumed. The second burst is sampled as soon as a frame has
     arrived and before its own timeout, where a receiver that inherited the
     previous cycle's state would wrongly claim to be idle.*/
  if (sioAsyncWriteX(&SIOD1, pattern, SELFTEST_SHORT) != SELFTEST_SHORT) {
    return "tx-short3";
  }
  if (!selftest_wait_rx()) {
    return "short-lost3";
  }
  if (sioSynchronizeRXIdle(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "rx-idle-cycle1";
  }
  fail = selftest_drain(SELFTEST_SHORT);
  if (fail != NULL) {
    return fail;
  }

  if (sioAsyncWriteX(&SIOD1, pattern, SELFTEST_SHORT) != SELFTEST_SHORT) {
    return "tx-short4";
  }
  if (!selftest_wait_rx()) {
    return "short-lost4";
  }
  if (sioIsRXIdleX(&SIOD1)) {
    return "rx-idle-stale";
  }
  if (sioSynchronizeRXIdle(&SIOD1, SELFTEST_TIMEOUT) != MSG_OK) {
    return "rx-idle-cycle2";
  }
  fail = selftest_drain(SELFTEST_SHORT);
  if (fail != NULL) {
    return fail;
  }

  /* Sixth pass: line errors and the recovery behind them.*/
  fail = selftest_errors();
  if (fail != NULL) {
    return fail;
  }

  /* Seventh pass: the driver stopped and started again.*/
  fail = selftest_restart();
  if (fail != NULL) {
    return fail;
  }

  /* Eighth pass: waiting for transmitter space, masked and unmasked.*/
  return selftest_txspace();
}

static const char *sio_selftest(void) {
  const char *fail;

  /* Internal loopback on, the console pins stay quiet for the duration.*/
  SIOD1.uart->MCR |= TI_UART_MCR_LPBK;

  fail = selftest_body();

  /* Loopback off and back to a known state for the console.*/
  SIOD1.uart->MCR &= ~TI_UART_MCR_LPBK;
  (void)selftest_purge();

  return fail;
}

/*
 * Attempts a 1-byte read from address 0x50 (common EEPROM address) on
 * MCU_I2C0. Nothing is wired up, so a clean NACK (I2C_ACK_FAILURE) is the
 * expected -- and fine -- outcome; it still proves the async
 * start/interrupt/complete path runs end to end. A hang or an unexpected
 * MSG_RESET without I2C_ACK_FAILURE would flag a driver bug.
 */
static void i2c_probe_bus(void) {
  uint8_t data;
  msg_t msg;

  /* The board owns the pads and decides on their pull-ups.*/
  board_i2c0_pinmux();

  if (drvStart(&I2CD1, &i2c0_config) != HAL_RET_SUCCESS) {
    trace_printf("I2C start failed\n");
    console_write("I2C start FAILED\r\n");
    return;
  }

  msg = i2cMasterReceiveTimeout(&I2CD1, 0x50U, &data, 1U, TIME_MS2I(50));
  if (msg == MSG_OK) {
    trace_printf("I2C probe: got 0x%02x from 0x50\n", data);
  }
  else {
    trace_printf("I2C probe: msg=%d errors=0x%02x (NACK expected)\n",
                 (int)msg, (unsigned)i2cGetAndClearErrorsX(&I2CD1));
  }
  console_write("I2C probe done\r\n");
}

/* 1500 us at AM67_ECAP_CLOCK (125 MHz).*/
#define PWM_ECAP0_WIDTH_1500US  187500U

/*
 * Mailbox: the Linux k3-r5 remoteproc driver asks the core to stop and
 * pings it through the cluster 1 doorbell, see board.h. The values are the
 * out-of-band messages of its omap_remoteproc.h. Without the shutdown
 * acknowledgement `remoteproc stop` waits for its timeout and fails.
 */
#define RP_MBOX_ECHO_REQUEST    0xFFFFFF03U
#define RP_MBOX_ECHO_REPLY      0xFFFFFF04U
#define RP_MBOX_SHUTDOWN        0xFFFFFF14U
#define RP_MBOX_SHUTDOWN_ACK    0xFFFFFF15U

static const MailboxConfig mailbox_config = {
  .user                 = AM67_MAILBOX_USER,
  .rx_fifos             = (1U << AM67_MAILBOX_RX_FIFO)
};

/*
 * The kernel stops a core by posting RP_MBOX_SHUTDOWN, waiting for the
 * acknowledgement and then expecting the core to be in WFI within 2 ms,
 * otherwise `remoteproc stop` fails with -ETIMEDOUT. The acknowledgement
 * alone is not enough. The callback only wakes this thread, which
 * acknowledges and then parks the core, interrupts masked.
 */
static thread_reference_t shutdown_tr;
static THD_WORKING_AREA(waShutdown, 512);
static THD_FUNCTION(shutdown_thread, arg) {

  (void)arg;

  chSysLock();
  (void)chThdSuspendS(&shutdown_tr);
  chSysUnlock();

  trace_printf("MAILBOX: shutdown requested\n");
  (void)mboxPostX(&MAILBOXD1, AM67_MAILBOX_TX_FIFO, RP_MBOX_SHUTDOWN_ACK);

  chSysDisable();
  for (;;) {
    __asm volatile ("wfi");
  }
}

/*
 * Runs in the interrupt handler, out of any lock: it drains the receive
 * FIFO and answers on the transmit one. A full transmit FIFO drops the
 * reply, Linux repeats a request it did not see answered.
 */
static void mailbox_cb(void *ip) {
  uint32_t msg;

  while (mboxFetchX(ip, AM67_MAILBOX_RX_FIFO, &msg) == HAL_RET_SUCCESS) {
    if (msg == RP_MBOX_SHUTDOWN) {
      chSysLockFromISR();
      chThdResumeI(&shutdown_tr, MSG_OK);
      chSysUnlockFromISR();
    }
    else if (msg == RP_MBOX_ECHO_REQUEST) {
      (void)mboxPostX(ip, AM67_MAILBOX_TX_FIFO, RP_MBOX_ECHO_REPLY);
    }
    else {
      /* Virtqueue kicks and anything else are not used by this demo.*/
    }
  }
}

/*
 * Starts EPWM0 with a 1500 us pulse on output A and 1200 us on output B,
 * and ECAP0 with 1500 us, all at 50 Hz. The channels are enabled once, and
 * only on an instance that started. The pads, the module power and the
 * clocks come from the A53 side, and no Linux user may drive the modules
 * while the firmware owns them, see board.h: without the clocks the
 * registers are programmed but no pin moves.
 */
static void pwm_probe_servo(void) {
  msg_t msg;

  /* A refused configuration is reported, the probe does not claim a
     start.*/
  msg = drvStart(&PWMD1, &pwm0_config);
  if (msg == HAL_RET_SUCCESS) {
    pwmEnableChannel(&PWMD1, 0U, 1500U);
    pwmEnableChannel(&PWMD1, 1U, 1200U);
    trace_printf("PWM: EPWM0 ch A 1500 us, ch B 1200 us, both @ 50 Hz\n");
  }
  else {
    trace_printf("PWM: EPWM0 drvStart failed, msg=%d\n", (int)msg);
  }

  msg = drvStart(&PWMD3, &pwm_ecap0_config);
  if (msg == HAL_RET_SUCCESS) {
    pwmEnableChannel(&PWMD3, 0U, PWM_ECAP0_WIDTH_1500US);
    trace_printf("PWM: ECAP0 started, 1500 us @ 50 Hz\n");
  }
  else {
    trace_printf("PWM: ECAP0 drvStart failed, msg=%d\n", (int)msg);
  }

  console_write("PWM probe done\r\n");
}

/*
 * Set once by main() before the heartbeat thread starts.
 */
static bool wdg_armed;

/*
 * Arms the watchdog, the heartbeat thread services it only if the start
 * succeeded. Once armed it cannot be stopped.
 */
static bool wdg_probe_arm(void) {
  msg_t msg = drvStart(&WDGD1, &wdg_config);

  if (msg == HAL_RET_SUCCESS) {
    trace_printf("WDG: armed, %u ms timeout, WDSTATUS = 0x%08x\n",
                 (unsigned)wdg_config.timeout_ms,
                 (unsigned)wdg_lld_status(&WDGD1));
  }
  else {
    trace_printf("WDG: NOT ARMED, drvStart failed msg=%d\n", (int)msg);
  }
  console_write("WDG probe done\r\n");

  return msg == HAL_RET_SUCCESS;
}

/*
 * Blinker thread, proves the scheduler preempts and the tick advances.
 */
static THD_WORKING_AREA(waHeartbeat, 512);
static THD_FUNCTION(heartbeat, arg) {
  unsigned n = 0U;

  (void)arg;

  chRegSetThreadName("heartbeat");

  while (true) {
    trace_printf("heartbeat %u t=%u ms\n", n, (unsigned)chVTGetSystemTimeX());
    console_write("heartbeat\r\n");
    if (wdg_armed) {
      wdgReset(&WDGD1);
    }
    chThdSleepMilliseconds(500);
    if (wdg_armed) {
      wdgReset(&WDGD1);
    }
    n++;
    chThdSleepMilliseconds(500);
  }
}

/*
 * Echo loop, proves the receive path and the SIO synchronization API.
 */
static void echo_loop(void) {
  uint8_t c;

  while (true) {
    msg_t msg = sioSynchronizeRX(&SIOD1, TIME_MS2I(1000));

    if (msg == MSG_OK) {
      while (sioAsyncReadX(&SIOD1, &c, 1U) == 1U) {
        (void)sioAsyncWriteX(&SIOD1, &c, 1U);
      }
    }
    else if (msg == SIO_MSG_ERRORS) {
      /* An overrun, framing/parity error or break was latched. Neither the
         error nor the frame behind it clears on its own, see
         selftest_errors() above, so without acknowledging the error and
         draining the receiver here sioSynchronizeRX() would keep returning
         SIO_MSG_ERRORS immediately and echo would stop for good. The data
         behind a line error is not trustworthy, so it is discarded rather
         than echoed back.*/
      (void)sioGetAndClearErrorsX(&SIOD1);
      while (sioAsyncReadX(&SIOD1, &c, 1U) == 1U) {
        /* Discarded.*/
      }
    }
  }
}

int main(void) {
  const char *fail;

  /* Tracing comes up before anything else. The buffer lives in DDR and a
     warm reset does not clear it, so a firmware that dies during init would
     otherwise leave the previous boot's log in place and be read as having
     got that far.*/
  trace_init();
  trace_printf("RT-XHAL-T3-GEM-O1 starting\n");

  /* System initializations:
     - HAL initialization, this also initializes the configured device
       drivers and performs the board-specific initializations.
     - Kernel initialization, the main() function becomes a thread and the
       RTOS is active.*/
  halInit();
  chSysInit();

  /* Console up.*/
  drvStart(&SIOD1, &sio_config);

  /* Port exercised over the internal loopback before it is handed to the
     console, the outcome goes to the trace buffer as well because a broken
     port cannot report its own failure over itself.*/
  fail = sio_selftest();
  trace_printf("SIO selftest %s%s\n", fail == NULL ? "passed" : "FAILED at ",
               fail == NULL ? "" : fail);

  console_write("\r\n"
                "ChibiOS/RT on " PLATFORM_NAME "\r\n"
                "board: " BOARD_NAME "\r\n");
  if (fail == NULL) {
    console_write("SIO selftest passed\r\n");
  }
  else {
    console_write("SIO selftest FAILED at ");
    console_write(fail);
    console_write("\r\n");
  }
  console_write("type characters to have them echoed back\r\n");

  spi_probe_icm20948();
  i2c_probe_bus();
  pwm_probe_servo();
  wdg_armed = wdg_probe_arm();

  /* The callback is set before the start so that a request already waiting
     is not delivered to nobody.*/
  chThdCreateStatic(waShutdown, sizeof (waShutdown),
                    HIGHPRIO, shutdown_thread, NULL);
  drvSetCallbackX(&MAILBOXD1, mailbox_cb);
  if (drvStart(&MAILBOXD1, &mailbox_config) != HAL_RET_SUCCESS) {
    trace_printf("MAILBOX: drvStart failed\n");
  }
  else {
    trace_printf("MAILBOX: started, user %u, rx fifo %u\n",
                 (unsigned)mailbox_config.user,
                 (unsigned)AM67_MAILBOX_RX_FIFO);
  }

  chThdCreateStatic(waHeartbeat, sizeof (waHeartbeat),
                    NORMALPRIO + 1, heartbeat, NULL);

  echo_loop();
}
