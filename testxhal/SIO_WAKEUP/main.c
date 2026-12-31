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
 * SIO wakeup test: a thread waits for the end of a transmission or for the
 * receiver to go idle while the driver callback, called for the received
 * frame, consumes data and events. The wait must end however long the callback
 * takes. Whether it must also end when the callback clears SIO_EV_RX_IDLE is
 * left to the port, see sioSynchronizeRXIdle(): there the driver must still
 * resume the thread, that it then sleeps again is only reported.
 *
 * The test is for the ports that use the WCH USARTv1 driver, it reads registers
 * and a field of that driver.
 *
 * No wire is needed and nothing must be connected to the RX pad, see portab.h.
 * It is a GPIO output that is still routed to the receiver: holding it low for
 * one to four bit times is the start bit and the low bits of a frame. In each
 * trial one frame is received that way, two in the cases from IDLE_ERROR on,
 * together with one sent when the case is about the transmission end. The
 * first reception calls the callback, which spins for a given number of cycles
 * and then does what the case says. The event waited for is due about one bit
 * (transmission end) or one frame (idle line) after the reception, so the
 * delay moves it across the callback.
 *
 * The results are left in RAM, in "wakeup_log", for a debugger:
 * - "status" is 1 at the end of the run, which takes up to one minute. Read it
 *   only then, a debug access to a running CH32V205 can disturb the program. If
 *   it is 2 the kernel has halted, "halt_reason" says why.
 * - "result" is 1 if the test has passed. If it is 2 then "failure" says why
 *   and "bad_row" is the first row concerned, see judge_row().
 * - The record is not cleared by the startup code. Clear "magic" before each
 *   run: if it is still zero afterwards the image has not reached its main().
 */

#include <string.h>

#include "ch.h"
#include "hal.h"

#include "portab.h"

#define WLOG_MAGIC                  0x574B5532U     /* "WKU2" */
#define WLOG_ROWS                   182U
#define TRIALS                      50U
#define FINE_TRIALS                 1600U
#define WAIT_TIMEOUT                TIME_MS2I(5)
#define LONG_WAIT_TIMEOUT           TIME_S2I(2)

/* The driver does not see an idle flag raised between its reads of the status
   and of the data register, see usart_get_frame(): at most this many trials,
   within this many cycles, in a row with one cycle steps.*/
#define UNSEEN_TRIALS               16U
#define UNSEEN_SPAN                 32U

/* Those cycles are less than this many before the idle flag. The rows with a
   fixed delay keep away from there, all their trials could end that way.*/
#define UNSEEN_MARGIN               500U

/* What the callback does and what the thread waits for.*/
#define CASE_TXEND_ALL              0U  /* Read, clear all the events.*/
#define CASE_TXEND_KEEP             1U  /* Control: all but TX end.*/
#define CASE_IDLE_READ              2U  /* Read only.*/
#define CASE_IDLE_ALL               3U  /* Read, clear all but TX end.*/
#define CASE_IDLE_LEAVE             4U  /* Control: nothing consumed.*/
#define CASE_IDLE_KEEP              5U  /* Read, clear all but RX idle.*/
#define CASES                       6U
#define CASE_IDLE_ERROR             6U  /* Read, then a bad frame comes.*/
#define CASE_IDLE_NEXT              7U  /* Read, then a good frame comes.*/
#define CASE_IDLE_NOREAD            8U  /* Overrun, only errors cleared.*/
#define CASE_IDLE_STALE             9U  /* As IDLE_READ, with the flag of an
                                           older idle time still set.*/

struct wakeup_row {
  uint32_t                  test;       /* CASE_xxx.*/
  uint32_t                  baud;
  uint32_t                  delay;      /* Cycles spent in the callback.*/
  uint32_t                  trials;
  uint32_t                  asleep;     /* Thread waiting at the callback.*/
  uint32_t                  woken;
  uint32_t                  lost;       /* Timeouts with the event passed, or
                                           woken by a later one only.*/
  uint32_t                  unexplained;/* Timeouts without it, a fault of the
                                           test except for UNSEEN_TRIALS.*/
  uint32_t                  errors;     /* Other results of the wait.*/
  uint32_t                  badrx;      /* Frame not received or wrong.*/
  uint32_t                  stale;      /* Event pending before the trial.*/
  uint32_t                  cbcycles;   /* Longest first callback.*/
  uint32_t                  early;      /* Transmission over and thread woken
                                           already at the callback. With an
                                           older flag set: idle flag up again
                                           after the data read.*/
  uint32_t                  resumed;    /* Lost, but the driver had resumed
                                           the thread. In the cases from
                                           IDLE_ERROR on also woken, but not
                                           by the first resume.*/
  uint32_t                  busy;       /* Transmitting before the wait. With
                                           an older flag set: it is there at
                                           the callback.*/
  uint32_t                  first;      /* Shortest delay of the unexplained.
                                           With an older flag set: time from
                                           the data read to the idle flag.*/
  uint32_t                  last;       /* The longest one.*/
};

struct wakeup_log {
  uint32_t                  magic;
  uint32_t                  status;     /* 0 run, 1 done, 2 halted.*/
  const char                *halt_reason;
  uint32_t                  rows;
  uint32_t                  hclk;
  uint32_t                  gap_txend;  /* Callback to TC, 115200, cycles.*/
  uint32_t                  gap_idle;   /* Callback to IDLE, 115200, cycles.*/
  uint32_t                  long_msg;   /* Result of the two seconds wait.*/
  uint32_t                  long_ms;    /* Its duration.*/
  uint32_t                  long_flags; /* 1 TC set, 2 TCIE set.*/
  uint32_t                  start_msg;
  uint32_t                  long_asleep;/* Thread waiting at its callback.*/
  uint32_t                  result;     /* 1 passed, 2 failed.*/
  const char                *failure;
  uint32_t                  bad_row;    /* WLOG_ROWS if not about a row.*/
  struct wakeup_row         row[WLOG_ROWS];
};

volatile struct wakeup_log wakeup_log __attribute__((section(".noinit"), used));

static volatile struct {
  uint32_t                  test;
  uint32_t                  delay;
  uint32_t                  calls;
  uint32_t                  asleep;
  uint32_t                  received;
  uint32_t                  data;
  uint32_t                  cycles;
  uint32_t                  early;
  uint32_t                  busy;
  uint32_t                  again;      /* Data read to idle flag, cycles.*/
  uint32_t                  wakeups;    /* Switches to the waiting thread.*/
  uint32_t                  mark;       /* When the second frame was in.*/
  uint32_t                  wake;       /* From there to the first switch.*/
  sioevents_t               taken;      /* Events returned to the callback.*/
  bool                      calibrate;
} trial;

/*
 * Records why the system stopped, see CH_CFG_SYSTEM_HALT_HOOK in chconf.h.
 */
void test_halt_hook(const char *reason);
void test_halt_hook(const char *reason) {

  wakeup_log.halt_reason = reason;
  wakeup_log.status      = 2U;
}

/*
 * Counts the times the waiting thread runs again, see
 * CH_CFG_CONTEXT_SWITCH_HOOK in chconf.h. A wait that times out ends with one
 * switch, another before it means that the driver had resumed the thread.
 */
void test_switch_hook(thread_t *ntp);
void test_switch_hook(thread_t *ntp) {

  if (ntp == &ch0.mainthread) {
    if (trial.wakeups == 0U) {
      trial.wake = (uint32_t)chSysGetRealtimeCounterX() - trial.mark;
    }
    trial.wakeups++;
  }
}

/*
 * Cycles from the callback to the two flags, polled.
 */
static void calibrate(hal_sio_driver_c *siop) {
  rtcnt_t start, now;

  start = chSysGetRealtimeCounterX();
  do {
    now = chSysGetRealtimeCounterX();
    if ((wakeup_log.gap_txend == 0U) &&
        ((siop->usart->STATR & USART_STATR_TC) != 0U)) {
      wakeup_log.gap_txend = (uint32_t)(now - start);
    }
    if ((wakeup_log.gap_idle == 0U) &&
        ((siop->usart->STATR & USART_STATR_IDLE) != 0U)) {
      wakeup_log.gap_idle = (uint32_t)(now - start);
    }
  } while ((now - start) < 100000U);
}

static void rx_frame(uint32_t lowbits);

/*
 * Stops the test if a flag polled since "start" is not up after ten
 * milliseconds: the frames do not reach the receiver.
 */
static void check_time(rtcnt_t start) {

  if ((chSysGetRealtimeCounterX() - start) > (wakeup_log.hclk / 100U)) {
    chSysHalt("no frame");
  }
}

static void wait_status(hal_sio_driver_c *siop, uint32_t mask) {
  rtcnt_t start = chSysGetRealtimeCounterX();

  while ((siop->usart->STATR & mask) == 0U) {
    check_time(start);
  }
}

static void wait_frame(hal_sio_driver_c *siop) {
  rtcnt_t start = chSysGetRealtimeCounterX();

  while (sioIsRXEmptyX(siop)) {
    check_time(start);
  }
}

/*
 * The cases with a second frame, all within the first callback. The next time
 * the handler finds it together with the idle time taken before it. The thread
 * must run again at once: the line goes idle once more a frame later, and a
 * thread woken by that has missed the first idle time.
 */
static void second_frame(hal_sio_driver_c *siop) {

  if (trial.test == CASE_IDLE_NOREAD) {
    /* The frame before this one is still in the data register.*/
    rx_frame(1U);
    wait_status(siop, USART_STATR_ORE);
    chSysPolledDelayX((rtcnt_t)trial.delay);
    trial.taken |= sioGetAndClearErrorsX(siop);
  }
  else {
    /* Ten bits low is a frame without its stop bit.*/
    rx_frame((trial.test == CASE_IDLE_ERROR) ? 10U : 1U);
    wait_frame(siop);
  }
  trial.mark = (uint32_t)chSysGetRealtimeCounterX();
}

static void sio_callback(void *ip) {
  hal_sio_driver_c *siop = (hal_sio_driver_c *)ip;
  rtcnt_t start, read;

  start = chSysGetRealtimeCounterX();
  if (trial.calibrate) {
    trial.calibrate = false;
    calibrate(siop);
  }
  if (trial.calls == 0U) {
    trial.asleep = ((siop->sync_txend != NULL) ||
                    (siop->sync_rxidle != NULL)) ? 1U : 0U;
    trial.early  = ((trial.asleep == 0U) && (trial.test <= CASE_TXEND_KEEP) &&
                    !sioIsTXOngoingX(siop)) ? 1U : 0U;
  }
  if ((trial.test == CASE_IDLE_STALE) && (trial.calls == 0U)) {
    trial.busy = (((siop->usart->STATR & USART_STATR_IDLE) != 0U) &&
                  ((siop->taken & USART_STATR_IDLE) != 0U)) ? 1U : 0U;
  }
  /* With a second frame only the first callback is slow, the next idle time
     would come within the second one otherwise.*/
  if ((trial.delay > 0U) &&
      ((trial.calls == 0U) || (trial.test < CASE_IDLE_ERROR))) {
    chSysPolledDelayX((rtcnt_t)trial.delay);
  }
  if ((trial.test != CASE_IDLE_LEAVE) && (trial.test != CASE_IDLE_NOREAD)) {
    while (!sioIsRXEmptyX(siop)) {
      trial.data = (uint32_t)sioGetX(siop);
      trial.received++;
    }
  }
  if ((trial.test == CASE_IDLE_STALE) && (trial.calls == 0U)) {
    read = chSysGetRealtimeCounterX();
    while (((siop->usart->STATR & USART_STATR_IDLE) == 0U) &&
           ((chSysGetRealtimeCounterX() - read) < 40000U)) {
    }
    trial.again = (uint32_t)(chSysGetRealtimeCounterX() - read);
    trial.early = ((siop->usart->STATR & USART_STATR_IDLE) != 0U) ? 1U : 0U;
  }
  if ((trial.test >= CASE_IDLE_ERROR) && (trial.test <= CASE_IDLE_NOREAD) &&
      (trial.calls == 0U)) {
    second_frame(siop);
  }
  else if (trial.test == CASE_IDLE_ERROR) {
    trial.taken |= sioGetAndClearEventsX(siop, SIO_EV_ALL_EVENTS &
                                               ~SIO_EV_TX_END);
  }
  else if (trial.test == CASE_TXEND_ALL) {
    trial.taken |= sioGetAndClearEventsX(siop, SIO_EV_ALL_EVENTS);
  }
  else if ((trial.test == CASE_TXEND_KEEP) || (trial.test == CASE_IDLE_ALL)) {
    trial.taken |= sioGetAndClearEventsX(siop, SIO_EV_ALL_EVENTS &
                                               ~SIO_EV_TX_END);
  }
  else if (trial.test == CASE_IDLE_KEEP) {
    trial.taken |= sioGetAndClearEventsX(siop, SIO_EV_ALL_EVENTS &
                                               ~(SIO_EV_TX_END |
                                                 SIO_EV_RX_IDLE));
  }
  if (trial.calls == 0U) {
    trial.cycles = (uint32_t)(chSysGetRealtimeCounterX() - start);
  }
  trial.calls++;
}

/*
 * Puts a frame on the RX pad: low for the start bit and the first bits.
 */
static void rx_frame(uint32_t lowbits) {
  rtcnt_t start, width;

  width = (rtcnt_t)((lowbits * wakeup_log.hclk) / portab_siocfg.baud);
  start = chSysGetRealtimeCounterX();
  palClearPad(PORTAB_RX_PORT, PORTAB_RX_PAD);
  while ((chSysGetRealtimeCounterX() - start) < width) {
  }
  palSetPad(PORTAB_RX_PORT, PORTAB_RX_PAD);
}

/*
 * One trial: a frame is received, and one is sent if its end is waited for,
 * then the thread waits for the event of the case. The low time of the pad
 * is spent with the interrupts masked, well before the reception.
 */
static msg_t run_trial(uint32_t test, uint32_t delay, uint32_t lowbits,
                       sysinterval_t timeout, bool *stalep) {
  hal_sio_driver_c *siop = &PORTAB_SIO;
  bool txend = (bool)((test == CASE_TXEND_ALL) || (test == CASE_TXEND_KEEP));

  /* Everything left by the previous trial is discarded, the data read also
     clears an idle flag taken already.*/
  chSysLock();
  do {
    (void)sioGetX(siop);
  } while (!sioIsRXEmptyX(siop));
  if (test == CASE_IDLE_STALE) {
    /* A frame is read at once and the line goes idle after it. The event is
       cleared below with no data read, the flag stays in the register.*/
    sioWriteEnableFlagsX(siop, (sioevents_t)0);
    rx_frame(1U);
    wait_frame(siop);
    (void)sioGetX(siop);
    wait_status(siop, USART_STATR_IDLE);
  }
  (void)sioGetAndClearEventsX(siop, SIO_EV_ALL_EVENTS);
  *stalep = (bool)(sioIsRXIdleX(siop) || sioIsTXOngoingX(siop));
  if (test == CASE_IDLE_STALE) {
    sioWriteEnableFlagsX(siop, SIO_EV_RX_NOTEMPTY | SIO_EV_RX_IDLE);
  }

  trial.test     = test;
  trial.delay    = delay;
  trial.calls    = 0U;
  trial.asleep   = 0U;
  trial.received = 0U;
  trial.data     = 0U;
  trial.cycles   = 0U;
  trial.early    = 0U;
  trial.wakeups  = 0U;
  trial.taken    = (sioevents_t)0;
  if (txend) {
    sioPutX(siop, (uint_fast16_t)0x55U);
  }
  rx_frame(lowbits);
  trial.busy = sioIsTXOngoingX(siop) ? 1U : 0U;
  chSysUnlock();

  if (txend) {
    return sioSynchronizeTXEnd(siop, timeout);
  }

  return sioSynchronizeRXIdle(siop, timeout);
}

/*
 * The event waited for has happened: the flag is up, or the driver or the
 * callback have it. A timeout without it is not a lost wakeup: the driver has
 * not seen the flag, see UNSEEN_TRIALS, or the test is at fault.
 */
static bool event_passed(uint32_t test) {
  hal_sio_driver_c *siop = &PORTAB_SIO;

  if ((test == CASE_TXEND_ALL) || (test == CASE_TXEND_KEEP)) {
    return !sioIsTXOngoingX(siop);
  }

  return (bool)(sioIsRXIdleX(siop) || ((trial.taken & SIO_EV_RX_IDLE) != 0U));
}

/*
 * One row of results, the delay of the callback grows by "step" cycles at each
 * trial.
 */
static void run_row(uint32_t test, uint32_t baud, uint32_t delay,
                    uint32_t trials, uint32_t step) {
  volatile struct wakeup_row *rp;
  uint32_t i, lowbits, data, frames;
  bool stale;
  msg_t msg, expected;

  if (wakeup_log.rows >= WLOG_ROWS) {
    chSysHalt("rows");
  }
  rp = &wakeup_log.row[wakeup_log.rows];
  memset((void *)rp, 0, sizeof *rp);
  rp->test  = test;
  rp->baud  = baud;
  rp->delay = delay;

  sioWriteEnableFlags(&PORTAB_SIO, SIO_EV_RX_NOTEMPTY |
                              (((test == CASE_TXEND_ALL) ||
                                (test == CASE_TXEND_KEEP)) ? SIO_EV_TX_END :
                                                             SIO_EV_RX_IDLE));
  expected = (test == CASE_IDLE_ERROR) ? SIO_MSG_ERRORS : MSG_OK;
  frames   = ((test == CASE_IDLE_ERROR) || (test == CASE_IDLE_NEXT)) ? 2U : 1U;
  for (i = 0U; i < trials; i++) {
    lowbits = 1U + (i % 4U);
    data    = (0xFFU << (lowbits - 1U)) & 0xFFU;
    if (frames == 2U) {
      data = (test == CASE_IDLE_ERROR) ? 0U : 0xFFU;
    }
    msg     = run_trial(test, delay + (i * step), lowbits, WAIT_TIMEOUT,
                        &stale);
    rp->trials++;
    if ((msg == expected) && (test >= CASE_IDLE_ERROR) &&
        (test <= CASE_IDLE_NOREAD) &&
        (trial.wake > (wakeup_log.gap_idle / 2U))) {
      rp->lost++;
    }
    else if (msg == expected) {
      rp->woken++;
      if (test >= CASE_IDLE_ERROR) {
        rp->resumed += (trial.wakeups > 1U) ? 1U : 0U;
      }
    }
    else if (msg != MSG_TIMEOUT) {
      rp->errors++;
    }
    else if (event_passed(test)) {
      rp->lost++;
      rp->resumed += (trial.wakeups > 1U) ? 1U : 0U;
    }
    else {
      if (rp->unexplained == 0U) {
        rp->first = trial.delay;
      }
      rp->last = trial.delay;
      rp->unexplained++;
    }

    /* The line goes quiet and the callback is over before the checks.*/
    chThdSleepMilliseconds(1);
    if ((test == CASE_IDLE_LEAVE) || (test == CASE_IDLE_NOREAD)) {
      chSysLock();
      if (!sioIsRXEmptyX(&PORTAB_SIO)) {
        trial.data = (uint32_t)sioGetX(&PORTAB_SIO);
        trial.received++;
      }
      chSysUnlock();
    }
    rp->asleep += trial.asleep;
    rp->early  += trial.early;
    rp->busy   += trial.busy;
    if (test == CASE_IDLE_STALE) {
      if ((i == 0U) || (trial.again < rp->first)) {
        rp->first = trial.again;
      }
      if (trial.again > rp->last) {
        rp->last = trial.again;
      }
    }
    if ((trial.received != frames) || (trial.data != data)) {
      rp->badrx++;
    }
    if (stale) {
      rp->stale++;
    }
    if (trial.cycles > rp->cbcycles) {
      rp->cbcycles = trial.cycles;
    }
  }
  wakeup_log.rows++;
}

static void set_baud(uint32_t baud) {
  msg_t msg;

  if (PORTAB_SIO.state == HAL_DRV_STATE_READY) {
    drvStop(&PORTAB_SIO);
  }
  portab_siocfg.baud = baud;
  msg = drvStart(&PORTAB_SIO, &portab_siocfg);
  if (msg != HAL_RET_SUCCESS) {
    wakeup_log.start_msg = (uint32_t)msg;
    chSysHalt("start");
  }
  drvSetCallbackX(&PORTAB_SIO, sio_callback);
  chThdSleepMilliseconds(2);
}

/*
 * Delay for the idle line rows, moved if it is just before the idle flag.
 */
static uint32_t idle_delay(uint32_t delay) {

  if ((delay < wakeup_log.gap_idle) &&
      ((delay + UNSEEN_MARGIN) > wakeup_log.gap_idle)) {
    delay = wakeup_log.gap_idle - UNSEEN_MARGIN;
  }

  return delay;
}

/*
 * What is wrong with a row, NULL if nothing. In CASE_IDLE_ALL the callback
 * clears the event: a thread that was resumed and went back to sleep is left
 * to the port there and is not a failure. In CASE_IDLE_STALE the wait can end
 * one frame late, with the idle flag raised again after the data read.
 */
static const char *judge_row(volatile const struct wakeup_row *rp) {
  bool txend = (bool)(rp->test <= CASE_TXEND_KEEP);
  uint32_t lost = rp->lost;
  uint32_t resumed = rp->resumed;

  if ((rp->badrx != 0U) || (rp->stale != 0U) ||
      ((txend || (rp->test == CASE_IDLE_STALE)) && (rp->busy != rp->trials))) {
    return "test not sound";
  }
  if ((rp->unexplained != 0U) &&
      (txend || (rp->trials != FINE_TRIALS) ||
       (rp->unexplained > UNSEEN_TRIALS) ||
       ((rp->last - rp->first) >= UNSEEN_SPAN))) {
    return "timeout without the event";
  }
  if ((rp->asleep + (txend ? rp->early : 0U)) != rp->trials) {
    return "thread not waiting";
  }
  if (rp->errors != 0U) {
    return "wrong result of the wait";
  }
  if (rp->test == CASE_IDLE_ALL) {
    lost   -= resumed;
    resumed = 0U;
  }
  if ((lost != 0U) || (resumed != 0U)) {
    return "wakeup lost";
  }

  return NULL;
}

/*
 * The verdict. A thread that was not waiting cannot lose a wakeup: half of the
 * trials for the transmission end at 115200 baud must have it waiting. At the
 * highest rates none has, those rows prove nothing for the transmission end.
 */
static void judge(void) {
  uint32_t i, trials = 0U, asleep = 0U;
  const char *failure = NULL;

  for (i = 0U; (i < wakeup_log.rows) && (failure == NULL); i++) {
    volatile const struct wakeup_row *rp = &wakeup_log.row[i];

    failure = judge_row(rp);
    wakeup_log.bad_row = i;
    if ((rp->test == CASE_TXEND_ALL) && (rp->baud == 115200U)) {
      trials += rp->trials;
      asleep += rp->asleep;
    }
  }
  if (failure == NULL) {
    wakeup_log.bad_row = WLOG_ROWS;
    if ((asleep * 2U) < trials) {
      failure = "thread waiting in too few trials";
    }
    else if (wakeup_log.long_asleep == 0U) {
      failure = "thread not in the long wait";
    }
    else if (wakeup_log.long_msg != (uint32_t)MSG_OK) {
      failure = "long wait lost";
    }
  }
  wakeup_log.failure = failure;
  wakeup_log.result  = (failure == NULL) ? 1U : 2U;
}

int main(void) {
  static const uint32_t bauds[] = {
    57600U, 115200U, 230400U, 250000U, 256000U, 460800U, 500000U, 576000U,
    750000U, 800000U, 921600U, 1000000U
  };
  uint32_t i, j;
  systime_t start;
  bool stale;

  memset((void *)&wakeup_log, 0, offsetof(struct wakeup_log, row));
  wakeup_log.magic = WLOG_MAGIC;

  halInit();
  chSysInit();
  wakeup_log.hclk = halClockGetPointX(CLK_HCLK);

  /* Leaves time for the debug probe to finish after the reset.*/
  chThdSleepMilliseconds(500);

  portab_setup();
  set_baud(115200U);

  /* Distance of the two events from the callback.*/
  sioWriteEnableFlags(&PORTAB_SIO, SIO_EV_RX_NOTEMPTY);
  trial.calibrate = true;
  (void)run_trial(CASE_TXEND_KEEP, 0U, 1U, WAIT_TIMEOUT, &stale);
  chThdSleepMilliseconds(2);
  if (wakeup_log.gap_idle <= (FINE_TRIALS / 2U)) {
    chSysHalt("no frame");
  }

  /* Delay sweep at a fixed rate. With HCLK at 144MHz a bit is 1250 cycles and
     a frame is 12500 cycles.*/
  for (i = 0U; i <= 3200U; i += 200U) {
    run_row(CASE_TXEND_ALL, 115200U, i, TRIALS, 0U);
    run_row(CASE_TXEND_KEEP, 115200U, i, TRIALS, 0U);
  }
  for (i = 0U; i <= 16000U; i += 1000U) {
    run_row(CASE_IDLE_READ, 115200U, idle_delay(i), TRIALS, 0U);
    run_row(CASE_IDLE_ALL, 115200U, idle_delay(i), TRIALS, 0U);
    run_row(CASE_IDLE_LEAVE, 115200U, idle_delay(i), TRIALS, 0U);
    run_row(CASE_IDLE_KEEP, 115200U, idle_delay(i), TRIALS, 0U);
  }

  /* Cycle by cycle around the two events, for the time between the register
     reads of the driver. Then the cases with a second frame, in error or not,
     an overrun and an older idle flag, all with the idle time over.*/
  run_row(CASE_TXEND_ALL, 115200U, 0U, FINE_TRIALS, 1U);
  run_row(CASE_IDLE_READ, 115200U, wakeup_log.gap_idle - (FINE_TRIALS / 2U),
          FINE_TRIALS, 1U);
  run_row(CASE_IDLE_KEEP, 115200U, wakeup_log.gap_idle - (FINE_TRIALS / 2U),
          FINE_TRIALS, 1U);
  for (i = CASE_IDLE_ERROR; i <= CASE_IDLE_STALE; i++) {
    run_row(i, 115200U, 16000U, TRIALS, 0U);
  }

  /* A wait that has been lost does not end by itself: the same as above
     with a timeout four hundred times longer.*/
  sioWriteEnableFlags(&PORTAB_SIO, SIO_EV_RX_NOTEMPTY | SIO_EV_TX_END);
  i = 0U;
  do {
    /* Again if the end came before the callback, that proves nothing.*/
    chThdSleepMilliseconds(1);
    start = chVTGetSystemTimeX();
    wakeup_log.long_msg = (uint32_t)run_trial(CASE_TXEND_ALL, 3200U, 1U,
                                              LONG_WAIT_TIMEOUT, &stale);
    i++;
  } while ((trial.asleep == 0U) && (i < TRIALS));
  wakeup_log.long_ms    = (uint32_t)TIME_I2MS(chVTTimeElapsedSinceX(start));
  wakeup_log.long_asleep = trial.asleep;
  wakeup_log.long_flags =
    (((PORTAB_SIO.usart->STATR & USART_STATR_TC) != 0U) ? 1U : 0U) |
    (((PORTAB_SIO.usart->CTLR1 & USART_CTLR1_TCIE) != 0U) ? 2U : 0U);

  /* No delay added, the rate moves the events instead.*/
  for (i = 0U; i < (sizeof bauds / sizeof bauds[0]); i++) {
    set_baud(bauds[i]);
    for (j = 0U; j < CASES; j++) {
      run_row(j, bauds[i], 0U, TRIALS, 0U);
    }
  }
  drvStop(&PORTAB_SIO);

  judge();

  /* Parked with the interrupts off, a debugger can read the results.*/
  wakeup_log.status = 1U;
  chSysDisable();
  while (true) {
  }
}
