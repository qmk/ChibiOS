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
 * Timers list time base checks. The alarm can be reprogrammed any number of
 * times before it triggers, the time passed since the list time base must
 * never exceed the range of the physical counter. The expected deadlines are
 * kept in 64 bits by the test and do not depend on the counter size.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ch.h"

#define TIMERS_NUMBER       8U
#define RANDOM_STEPS        50000U

/* Range of the physical counter.*/
#define TIME_RANGE          ((uint64_t)1 << CH_CFG_ST_RESOLUTION)

/* More than the headroom left by VT_MAX_DELAY.*/
#define AGE                 ((TIME_RANGE - VT_MAX_DELAY) * 2U)

os_instance_t test_instance;
os_instance_t test_foreign_instance;
os_instance_t *test_currcore = &test_instance;
systime_t test_time;
systime_t test_alarm;
sysinterval_t test_alarm_latency;
bool test_alarm_active;
unsigned test_alarm_programs;
unsigned test_alarm_starts;
unsigned test_alarm_sets;

typedef struct {
  virtual_timer_t vt;
  uint64_t deadline;
  uint64_t reload;
  bool armed;
  unsigned callbacks;
} test_timer_t;

static test_timer_t timers[TIMERS_NUMBER];
static uint64_t abs_time;
static uint64_t abs_alarm;
static uint64_t irq_latency;
static uint64_t random_state;
static bool random_callbacks;
static const char *test_name;

static void expect(bool condition, const char *msg) {

  if (!condition) {
    fprintf(stderr, "VT time base mock failure (%u/%u bits, %s): %s\n",
            (unsigned)CH_CFG_ST_RESOLUTION, (unsigned)CH_CFG_INTERVALS_SIZE,
            test_name, msg);
    exit(1);
  }
}

void testDbgAssert(bool condition, const char *reason) {

  expect(condition, reason);
}

void chRFCUCollectFaultsI(uint32_t mask) {

  (void)mask;
  expect(false, "unexpected fault");
}

static uint64_t random_bits(unsigned bits) {

  /* The low bits of the generator have a short period, not used.*/
  random_state = (random_state * 6364136223846793005U) + 1442695040888963407U;

  return (random_state >> 16) & (((uint64_t)1 << bits) - 1U);
}

/* Random interval, all the orders of magnitude have the same probability.*/
static uint64_t random_interval(void) {
  unsigned bits;

#if CH_CFG_INTERVALS_SIZE > CH_CFG_ST_RESOLUTION
  bits = (unsigned)(random_bits(16) % (CH_CFG_ST_RESOLUTION + 3U));
#else
  bits = (unsigned)(random_bits(16) % (CH_CFG_ST_RESOLUTION - 1U));
#endif

  return random_bits(bits) + 1U;
}

static void set_time(uint64_t time) {

  expect(time >= abs_time, "time moved backward");
  abs_time  = time;
  test_time = (systime_t)time;
}

/* To be called after each operation, the alarm is always in the future when
   it is programmed.*/
static void track_alarm(void) {

  if (test_alarm_programs > 0U) {
    abs_alarm = abs_time + (uint64_t)chTimeDiffX(test_time, test_alarm);
    test_alarm_programs = 0U;
  }
}

/* The minimum delta can postpone a timer.*/
static uint64_t latest_callback(const test_timer_t *ttp) {

  return ttp->deadline + (uint64_t)CH_CFG_ST_TIMEDELTA + irq_latency;
}

static void check_timers(void) {
  unsigned i;

  for (i = 0U; i < TIMERS_NUMBER; i++) {
    test_timer_t *ttp = &timers[i];

    expect(chVTIsArmedI(&ttp->vt) == ttp->armed, "wrong timer state");
    if (ttp->armed) {
      uint64_t remaining = 0U;

      expect(abs_time <= latest_callback(ttp), "deadline missed");
      if (ttp->deadline > abs_time) {
        remaining = ttp->deadline - abs_time;
      }
      expect((uint64_t)chVTGetRemainingIntervalI(&ttp->vt) == remaining,
             "wrong remaining interval");
    }
  }
}

static void timer_cb(virtual_timer_t *vtp, void *par);

static void arm(unsigned i, uint64_t delay, bool continuous) {
  test_timer_t *ttp = &timers[i];

  ttp->deadline = abs_time + delay;
  ttp->reload   = continuous ? delay : 0U;
  ttp->armed    = true;
  if (continuous) {
    chVTSetContinuousI(&ttp->vt, (sysinterval_t)delay, timer_cb, ttp);
  }
  else {
    chVTSetI(&ttp->vt, (sysinterval_t)delay, timer_cb, ttp);
  }
}

static void cancel(unsigned i) {

  timers[i].armed = false;
  chVTResetI(&timers[i].vt);
}

static void random_operation(void) {
  unsigned i = (unsigned)random_bits(3);

  if (random_bits(2) == 0U) {
    cancel(i);
  }
  else {
    uint64_t delay  = random_interval();
    bool continuous = random_bits(2) == 0U;

    /* The reload must be longer than the maximum callback delay.*/
    arm(i, continuous ? delay + 64U : delay, continuous);
  }
}

static void timer_cb(virtual_timer_t *vtp, void *par) {
  test_timer_t *ttp = par;

  expect(vtp == &ttp->vt, "wrong callback parameter");
  expect(ttp->armed, "unexpected callback");
  expect(abs_time >= ttp->deadline, "early callback");
  expect(abs_time <= latest_callback(ttp), "late callback");

  ttp->callbacks++;
  if (ttp->reload > 0U) {
    ttp->deadline += ttp->reload;
  }
  else {
    ttp->armed = false;
  }

  /* Timer operations from callbacks see a list base in the past.*/
  if (random_callbacks && (random_bits(2) == 0U)) {
    random_operation();
  }
}

/* Moves the time forward, serving the alarm interrupts on the way.*/
static void advance(uint64_t time) {

  while (test_alarm_active && (abs_alarm + irq_latency <= time)) {
    set_time(abs_alarm + irq_latency);
    chVTDoTickI();
    track_alarm();
    check_timers();
  }

  set_time(time);
  check_timers();
}

static void start_test(const char *name, uint64_t start, uint64_t latency) {
  unsigned i;

  memset(&test_instance, 0, sizeof test_instance);
  memset(&timers, 0, sizeof timers);
  ch_dlist_init(&test_instance.vtlist.dlist);
  test_instance.vtlist.lastdelta = (sysinterval_t)CH_CFG_ST_TIMEDELTA;
  for (i = 0U; i < TIMERS_NUMBER; i++) {
    chVTObjectInit(&timers[i].vt);
  }
  test_alarm_active   = false;
  test_alarm_programs = 0U;
  test_alarm_latency  = (sysinterval_t)0;
  test_name           = name;
  irq_latency         = latency;
  random_callbacks    = false;
  abs_time            = 0U;
  set_time(start);
}

static void test_arm(unsigned i, uint64_t delay) {

  arm(i, delay, false);
  track_alarm();
  check_timers();
}

static void test_cancel(unsigned i) {

  cancel(i);
  track_alarm();
  check_timers();
}

/*
 * The first timer is cancelled, the next one is almost one counter revolution
 * after the old time base.
 */
static void test_cancel_near_range(uint64_t start, uint64_t latency) {

  start_test("cancel near range", start, latency);
  test_arm(0U, AGE);
  test_arm(1U, TIME_RANGE - 2U);
  test_arm(2U, TIME_RANGE - 1U);
  advance(start + AGE - 1U);
  test_cancel(0U);

  advance(start + (TIME_RANGE * 2U));
  expect(timers[0].callbacks == 0U, "cancelled timer triggered");
  expect(timers[1].callbacks == 1U, "first timer callbacks");
  expect(timers[2].callbacks == 1U, "second timer callbacks");
  expect(!test_alarm_active, "alarm still active");
}

/*
 * A timer is inserted in front of another one, its deadline is almost one
 * counter revolution after the old time base.
 */
static void test_insert_near_range(uint64_t start, uint64_t latency) {

  start_test("insert near range", start, latency);
  test_arm(0U, TIME_RANGE - 1U);
  advance(start + AGE);
  test_arm(1U, TIME_RANGE - 2U - AGE);

  advance(start + (TIME_RANGE * 2U));
  expect(timers[0].callbacks == 1U, "next timer callbacks");
  expect(timers[1].callbacks == 1U, "inserted timer callbacks");
  expect(!test_alarm_active, "alarm still active");
}

#if CH_CFG_INTERVALS_SIZE > CH_CFG_ST_RESOLUTION
/*
 * Intervals longer than the counter range, no interrupt latency is required
 * in order to exceed the range from the old time base.
 */
static void test_cancel_over_range(uint64_t start) {

  start_test("cancel over range", start, 0U);
  test_arm(0U, TIME_RANGE / 32U);
  test_arm(1U, TIME_RANGE + (TIME_RANGE / 2U));
  advance(start + (TIME_RANGE / 64U));
  test_cancel(0U);

  advance(start + (TIME_RANGE * 4U));
  expect(timers[0].callbacks == 0U, "cancelled timer triggered");
  expect(timers[1].callbacks == 1U, "long timer callbacks");
}

static void test_insert_over_range(uint64_t start) {

  start_test("insert over range", start, 0U);
  test_arm(0U, TIME_RANGE + (TIME_RANGE / 2U));
  advance(start + (TIME_RANGE / 2U));
  test_arm(1U, (TIME_RANGE / 8U) * 5U);

  advance(start + (TIME_RANGE * 4U));
  expect(timers[0].callbacks == 1U, "long timer callbacks");
  expect(timers[1].callbacks == 1U, "inserted timer callbacks");
}

/*
 * A timeout is started and cancelled in a loop, the alarm is always moved
 * forward before it triggers.
 */
static void test_repeated_timeouts(uint64_t start) {
  uint64_t end = start + (TIME_RANGE * 3U);

  start_test("repeated timeouts", start, 0U);
  test_arm(0U, TIME_RANGE * 2U);
  while (abs_time < end) {
    test_arm(1U, TIME_RANGE / 4U);
    advance(abs_time + (TIME_RANGE / 8U));
    test_cancel(1U);
    advance(abs_time + 1U);
  }

  expect(timers[0].callbacks == 1U, "long timer callbacks");
  expect(timers[1].callbacks == 0U, "cancelled timer triggered");
}
#endif

/*
 * Random operations compared with the expected deadlines.
 */
static void test_random(uint64_t seed, uint64_t latency) {
  unsigned i;

  random_state = seed;
  start_test("random operations", random_bits(CH_CFG_ST_RESOLUTION), latency);
  random_callbacks = true;
  for (i = 0U; i < RANDOM_STEPS; i++) {
    advance(abs_time + random_interval() - 1U);
    random_operation();
    track_alarm();
    check_timers();
  }
}

int main(void) {
  static const uint64_t starts[] = {0U, 1000U, TIME_RANGE - 1U};
  unsigned i;

  for (i = 0U; i < (unsigned)(sizeof starts / sizeof starts[0]); i++) {
    uint64_t latency;

    for (latency = 0U; latency <= 8U; latency++) {
      test_cancel_near_range(starts[i], latency);
      test_insert_near_range(starts[i], latency);
    }
#if CH_CFG_INTERVALS_SIZE > CH_CFG_ST_RESOLUTION
    test_cancel_over_range(starts[i]);
    test_insert_over_range(starts[i]);
    test_repeated_timeouts(starts[i]);
#endif
  }
  test_random(1U, 0U);
  test_random(2U, 5U);
  printf("VT time base passed (time=%u, intervals=%u)\n",
         (unsigned)CH_CFG_ST_RESOLUTION, (unsigned)CH_CFG_INTERVALS_SIZE);

  return 0;
}
