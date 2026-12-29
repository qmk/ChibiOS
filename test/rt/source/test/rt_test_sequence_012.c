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

#include "hal.h"
#include "rt_test_root.h"

/**
 * @file    rt_test_sequence_012.c
 * @brief   Test Sequence 012 code.
 *
 * @page rt_test_sequence_012 [12] Benchmarks
 *
 * File: @ref rt_test_sequence_012.c
 *
 * <h2>Description</h2>
 * This module implements a series of system benchmarks. The benchmarks
 * are useful as a stress test and as a reference when comparing
 * ChibiOS/RT with similar systems.<br> Objective of the test sequence
 * is to provide a performance index for the most critical system
 * subsystems. The performance numbers allow to discover performance
 * regressions between successive ChibiOS/RT releases.
 *
 * <h2>Test Cases</h2>
 * - @subpage rt_test_012_001
 * - @subpage rt_test_012_002
 * - @subpage rt_test_012_003
 * - @subpage rt_test_012_004
 * - @subpage rt_test_012_005
 * - @subpage rt_test_012_006
 * - @subpage rt_test_012_007
 * - @subpage rt_test_012_008
 * - @subpage rt_test_012_009
 * - @subpage rt_test_012_010
 * - @subpage rt_test_012_011
 * - @subpage rt_test_012_012
 * - @subpage rt_test_012_013
 * - @subpage rt_test_012_014
 * - @subpage rt_test_012_015
 * .
 */

/*===========================================================================*/
/* Shared code.                                                              */
/*===========================================================================*/

#if CH_CFG_USE_SEMAPHORES || defined(__DOXYGEN__)
static CH_MEM_GLOBAL_COHERENT_BSS semaphore_t sem1;
#endif
#if CH_CFG_USE_MUTEXES || defined(__DOXYGEN__)
static CH_MEM_GLOBAL_COHERENT_BSS mutex_t mtx1;
#endif

static void tmo(virtual_timer_t *vtp, void *param) {

  (void)vtp;
  (void)param;
}

static CH_MEM_GLOBAL_COHERENT_BSS virtual_timer_t vt1, vt2;
static CH_MEM_GLOBAL_COHERENT_BSS volatile uint32_t vt_counter;

static void vt_continuous_cb(virtual_timer_t *vtp, void *param) {

  (void)vtp;
  (void)param;

  vt_counter++;
}

static void vt_continuous_rearm_cb(virtual_timer_t *vtp, void *param) {

  (void)param;

  vt_counter++;
  if (vt_counter == 1U) {
    chSysLockFromISR();
    chVTSetContinuousI(vtp, TIME_MS2I(10), vt_continuous_rearm_cb, NULL);
    chSysUnlockFromISR();
  }
}

static void vt_continuous_rearm_reset_cb(virtual_timer_t *vtp, void *param) {

  (void)param;

  vt_counter++;
  chSysLockFromISR();
  chVTSetContinuousI(vtp, TIME_MS2I(10),
                     vt_continuous_rearm_reset_cb, NULL);
  chVTResetI(vtp);
  chSysUnlockFromISR();
}

static void vt_continuous_reset_cb(virtual_timer_t *vtp, void *param) {

  (void)param;

  vt_counter++;
  chSysLockFromISR();
  chVTResetI(vtp);
  chSysUnlockFromISR();
}

static void vt_oneshot_count_cb(virtual_timer_t *vtp, void *param) {

  (void)vtp;
  (void)param;

  vt_counter++;
}

static void vt_continuous_to_oneshot_cb(virtual_timer_t *vtp, void *param) {

  (void)param;

  vt_counter++;
  chSysLockFromISR();
  chVTSetI(vtp, TIME_MS2I(10), vt_oneshot_count_cb, NULL);
  chSysUnlockFromISR();
}

static void vt_oneshot_to_continuous_cb(virtual_timer_t *vtp, void *param) {

  (void)param;

  vt_counter++;
  if (vt_counter == 1U) {
    chVTSetReloadIntervalX(vtp, TIME_MS2I(10));
  }
  else {
    chVTSetReloadIntervalX(vtp, (sysinterval_t)0);
  }
}

#if CH_CFG_USE_MESSAGES
static THD_FUNCTION(bmk_thread1, p) {
  thread_t *tp;
  msg_t msg;

  (void)p;
  do {
    tp = chMsgWait();
    msg = chMsgGet(tp);
    chMsgRelease(tp, msg);
  } while (msg);
}

NOINLINE static unsigned int msg_loop_test(thread_t *tp) {
  systime_t start, end;

  uint32_t n = 0;
  start = test_wait_tick();
  end = chTimeAddX(start, TIME_MS2I(1000));
  do {
    (void)chMsgSend(tp, 1);
    n++;
#if defined(SIMULATOR)
    _sim_check_for_interrupts();
#endif
  } while (chVTIsSystemTimeWithinX(start, end));
  (void)chMsgSend(tp, 0);
  return n;
}
#endif

static THD_FUNCTION(bmk_thread3, p) {

  chThdExit((msg_t)p);
}

static THD_FUNCTION(bmk_thread4, p) {
  msg_t msg;
  thread_t *self = chThdGetSelfX();

  (void)p;
  chSysLock();
  do {
    chSchGoSleepS(CH_STATE_SUSPENDED);
    msg = self->u.rdymsg;
  } while (msg == MSG_OK);
  chSysUnlock();
}

#if CH_CFG_USE_SEMAPHORES
static THD_FUNCTION(bmk_thread7, p) {

  (void)p;
  while (!chThdShouldTerminateX())
    chSemWait(&sem1);
}
#endif

static THD_FUNCTION(bmk_thread8, p) {

  do {
    chThdYield();
    chThdYield();
    chThdYield();
    chThdYield();
    (*(uint32_t *)p) += 4;
#if defined(SIMULATOR)
    _sim_check_for_interrupts();
#endif
  } while(!chThdShouldTerminateX());
}

/*===========================================================================*/
/* Test cases.                                                               */
/*===========================================================================*/

#if (CH_CFG_USE_MESSAGES == TRUE) || defined(__DOXYGEN__)
/**
 * @page rt_test_012_001 [12.1] Messages performance #1
 *
 * <h2>Description</h2>
 * A message server thread is created with a lower priority than the
 * client thread, the messages throughput per second is measured and
 * the result printed on the output log.
 *
 * <h2>Conditions</h2>
 * This test is only executed if the following preprocessor condition
 * evaluates to true:
 * - CH_CFG_USE_MESSAGES == TRUE
 * .
 *
 * <h2>Test Steps</h2>
 * - [12.1.1] The messenger thread is started at a lower priority than
 *   the current thread.
 * - [12.1.2] The number of messages exchanged is counted in a one
 *   second time window.
 * - [12.1.3] Score is printed.
 * .
 */

static void rt_test_012_001_execute(void) {
  uint32_t n;

  /* [12.1.1] The messenger thread is started at a lower priority than
     the current thread.*/
  test_set_step(1);
  {
    threads[0] = chThdCreateStatic(wa[0], WA_SIZE, chThdGetPriorityX()-1, bmk_thread1, NULL);
  }
  test_end_step(1);

  /* [12.1.2] The number of messages exchanged is counted in a one
     second time window.*/
  test_set_step(2);
  {
    n = msg_loop_test(threads[0]);
    test_wait_threads();
  }
  test_end_step(2);

  /* [12.1.3] Score is printed.*/
  test_set_step(3);
  {
    test_print("--- Score : ");
    test_printn(n);
    test_print(" msgs/S, ");
    test_printn(n << 1);
    test_println(" ctxswc/S");
  }
  test_end_step(3);
}

static const testcase_t rt_test_012_001 = {
  "Messages performance #1",
  NULL,
  NULL,
  rt_test_012_001_execute
};
#endif /* CH_CFG_USE_MESSAGES == TRUE */

#if (CH_CFG_USE_MESSAGES == TRUE) || defined(__DOXYGEN__)
/**
 * @page rt_test_012_002 [12.2] Messages performance #2
 *
 * <h2>Description</h2>
 * A message server thread is created with an higher priority than the
 * client thread, the messages throughput per second is measured and
 * the result printed on the output log.
 *
 * <h2>Conditions</h2>
 * This test is only executed if the following preprocessor condition
 * evaluates to true:
 * - CH_CFG_USE_MESSAGES == TRUE
 * .
 *
 * <h2>Test Steps</h2>
 * - [12.2.1] The messenger thread is started at an higher priority
 *   than the current thread.
 * - [12.2.2] The number of messages exchanged is counted in a one
 *   second time window.
 * - [12.2.3] Score is printed.
 * .
 */

static void rt_test_012_002_execute(void) {
  uint32_t n;

  /* [12.2.1] The messenger thread is started at an higher priority
     than the current thread.*/
  test_set_step(1);
  {
    threads[0] = chThdCreateStatic(wa[0], WA_SIZE, chThdGetPriorityX()+1, bmk_thread1, NULL);
  }
  test_end_step(1);

  /* [12.2.2] The number of messages exchanged is counted in a one
     second time window.*/
  test_set_step(2);
  {
    n = msg_loop_test(threads[0]);
    test_wait_threads();
  }
  test_end_step(2);

  /* [12.2.3] Score is printed.*/
  test_set_step(3);
  {
    test_print("--- Score : ");
    test_printn(n);
    test_print(" msgs/S, ");
    test_printn(n << 1);
    test_println(" ctxswc/S");
  }
  test_end_step(3);
}

static const testcase_t rt_test_012_002 = {
  "Messages performance #2",
  NULL,
  NULL,
  rt_test_012_002_execute
};
#endif /* CH_CFG_USE_MESSAGES == TRUE */

#if (CH_CFG_USE_MESSAGES == TRUE) || defined(__DOXYGEN__)
/**
 * @page rt_test_012_003 [12.3] Messages performance #3
 *
 * <h2>Description</h2>
 * A message server thread is created with an higher priority than the
 * client thread, four lower priority threads crowd the ready list, the
 * messages throughput per second is measured while the ready list and
 * the result printed on the output log.
 *
 * <h2>Conditions</h2>
 * This test is only executed if the following preprocessor condition
 * evaluates to true:
 * - CH_CFG_USE_MESSAGES == TRUE
 * .
 *
 * <h2>Test Steps</h2>
 * - [12.3.1] The messenger thread is started at an higher priority
 *   than the current thread.
 * - [12.3.2] Four threads are started at a lower priority than the
 *   current thread.
 * - [12.3.3] The number of messages exchanged is counted in a one
 *   second time window.
 * - [12.3.4] Score is printed.
 * .
 */

static void rt_test_012_003_execute(void) {
  uint32_t n;

  /* [12.3.1] The messenger thread is started at an higher priority
     than the current thread.*/
  test_set_step(1);
  {
    threads[0] = chThdCreateStatic(wa[0], WA_SIZE, chThdGetPriorityX()+1, bmk_thread1, NULL);
  }
  test_end_step(1);

  /* [12.3.2] Four threads are started at a lower priority than the
     current thread.*/
  test_set_step(2);
  {
    threads[1] = chThdCreateStatic(wa[1], WA_SIZE, chThdGetPriorityX()-2, bmk_thread3, NULL);
    threads[2] = chThdCreateStatic(wa[2], WA_SIZE, chThdGetPriorityX()-3, bmk_thread3, NULL);
    threads[3] = chThdCreateStatic(wa[3], WA_SIZE, chThdGetPriorityX()-4, bmk_thread3, NULL);
    threads[4] = chThdCreateStatic(wa[4], WA_SIZE, chThdGetPriorityX()-5, bmk_thread3, NULL);
  }
  test_end_step(2);

  /* [12.3.3] The number of messages exchanged is counted in a one
     second time window.*/
  test_set_step(3);
  {
    n = msg_loop_test(threads[0]);
    test_wait_threads();
  }
  test_end_step(3);

  /* [12.3.4] Score is printed.*/
  test_set_step(4);
  {
    test_print("--- Score : ");
    test_printn(n);
    test_print(" msgs/S, ");
    test_printn(n << 1);
    test_println(" ctxswc/S");
  }
  test_end_step(4);
}

static const testcase_t rt_test_012_003 = {
  "Messages performance #3",
  NULL,
  NULL,
  rt_test_012_003_execute
};
#endif /* CH_CFG_USE_MESSAGES == TRUE */

/**
 * @page rt_test_012_004 [12.4] Context Switch performance
 *
 * <h2>Description</h2>
 * A thread is created that just performs a @p chSchGoSleepS() into a
 * loop, the thread is awakened as fast is possible by the tester
 * thread.<br> The Context Switch performance is calculated by
 * measuring the number of iterations after a second of continuous
 * operations.
 *
 * <h2>Test Steps</h2>
 * - [12.4.1] Starting the target thread at an higher priority level.
 * - [12.4.2] Waking up the thread as fast as possible in a one second
 *   time window.
 * - [12.4.3] Stopping the target thread.
 * - [12.4.4] Score is printed.
 * .
 */

static void rt_test_012_004_execute(void) {
  thread_t *tp;
  uint32_t n;

  /* [12.4.1] Starting the target thread at an higher priority level.*/
  test_set_step(1);
  {
    tp = threads[0] = chThdCreateStatic(wa[0], WA_SIZE, chThdGetPriorityX()+1,
                                        bmk_thread4, NULL);
  }
  test_end_step(1);

  /* [12.4.2] Waking up the thread as fast as possible in a one second
     time window.*/
  test_set_step(2);
  {
    systime_t start, end;

    n = 0;
    start = test_wait_tick();
    end = chTimeAddX(start, TIME_MS2I(1000));
    do {
      chSysLock();
      chSchWakeupS(tp, MSG_OK);
      chSchWakeupS(tp, MSG_OK);
      chSchWakeupS(tp, MSG_OK);
      chSchWakeupS(tp, MSG_OK);
      chSysUnlock();
      n += 4;
#if defined(SIMULATOR)
      _sim_check_for_interrupts();
#endif
    } while (chVTIsSystemTimeWithinX(start, end));
  }
  test_end_step(2);

  /* [12.4.3] Stopping the target thread.*/
  test_set_step(3);
  {
    chSysLock();
    chSchWakeupS(tp, MSG_TIMEOUT);
    chSysUnlock();
    test_wait_threads();
  }
  test_end_step(3);

  /* [12.4.4] Score is printed.*/
  test_set_step(4);
  {
    test_print("--- Score : ");
    test_printn(n * 2);
    test_println(" ctxswc/S");
  }
  test_end_step(4);
}

static const testcase_t rt_test_012_004 = {
  "Context Switch performance",
  NULL,
  NULL,
  rt_test_012_004_execute
};

/**
 * @page rt_test_012_005 [12.5] Threads performance, full cycle
 *
 * <h2>Description</h2>
 * Threads are continuously created and terminated into a loop. A full
 * chThdCreateStatic() / @p chThdExit() / @p chThdWait() cycle is
 * performed in each iteration.<br> The performance is calculated by
 * measuring the number of iterations after a second of continuous
 * operations.
 *
 * <h2>Test Steps</h2>
 * - [12.5.1] A thread is created at a lower priority level and its
 *   termination detected using @p chThdWait(). The operation is
 *   repeated continuously in a one-second time window.
 * - [12.5.2] Score is printed.
 * .
 */

static void rt_test_012_005_execute(void) {
  uint32_t n;
  tprio_t prio = chThdGetPriorityX() - 1;
  systime_t start, end;

  /* [12.5.1] A thread is created at a lower priority level and its
     termination detected using @p chThdWait(). The operation is
     repeated continuously in a one-second time window.*/
  test_set_step(1);
  {
    n = 0;
    start = test_wait_tick();
    end = chTimeAddX(start, TIME_MS2I(1000));
    do {
      chThdWait(chThdCreateStatic(wa[0], WA_SIZE, prio, bmk_thread3, NULL));
      n++;
#if defined(SIMULATOR)
      _sim_check_for_interrupts();
#endif
    } while (chVTIsSystemTimeWithinX(start, end));
  }
  test_end_step(1);

  /* [12.5.2] Score is printed.*/
  test_set_step(2);
  {
    test_print("--- Score : ");
    test_printn(n);
    test_println(" threads/S");
  }
  test_end_step(2);
}

static const testcase_t rt_test_012_005 = {
  "Threads performance, full cycle",
  NULL,
  NULL,
  rt_test_012_005_execute
};

/**
 * @page rt_test_012_006 [12.6] Threads performance, create/exit only
 *
 * <h2>Description</h2>
 * Threads are continuously created and terminated into a loop. A
 * partial @p chThdCreateStatic() / @p chThdExit() cycle is performed
 * in each iteration, the @p chThdWait() is not necessary because the
 * thread is created at an higher priority so there is no need to wait
 * for it to terminate.<br> The performance is calculated by measuring
 * the number of iterations after a second of continuous operations.
 *
 * <h2>Test Steps</h2>
 * - [12.6.1] A thread is created at an higher priority level and let
 *   terminate immediately. The operation is repeated continuously in a
 *   one-second time window.
 * - [12.6.2] Score is printed.
 * .
 */

static void rt_test_012_006_execute(void) {
  uint32_t n;
  tprio_t prio = chThdGetPriorityX() + 1;
  systime_t start, end;

  /* [12.6.1] A thread is created at an higher priority level and let
     terminate immediately. The operation is repeated continuously in a
     one-second time window.*/
  test_set_step(1);
  {
    n = 0;
    start = test_wait_tick();
    end = chTimeAddX(start, TIME_MS2I(1000));
    do {
#if CH_CFG_USE_REGISTRY
      chThdRelease(chThdCreateStatic(wa[0], WA_SIZE, prio, bmk_thread3, NULL));
#else
      chThdCreateStatic(wa[0], WA_SIZE, prio, bmk_thread3, NULL);
#endif
      n++;
#if defined(SIMULATOR)
      _sim_check_for_interrupts();
#endif
    } while (chVTIsSystemTimeWithinX(start, end));
  }
  test_end_step(1);

  /* [12.6.2] Score is printed.*/
  test_set_step(2);
  {
    test_print("--- Score : ");
    test_printn(n);
    test_println(" threads/S");
  }
  test_end_step(2);
}

static const testcase_t rt_test_012_006 = {
  "Threads performance, create/exit only",
  NULL,
  NULL,
  rt_test_012_006_execute
};

#if (CH_CFG_USE_SEMAPHORES == TRUE) || defined(__DOXYGEN__)
/**
 * @page rt_test_012_007 [12.7] Mass reschedule performance
 *
 * <h2>Description</h2>
 * Five threads are created and atomically rescheduled by resetting the
 * semaphore where they are waiting on. The operation is performed into
 * a continuous loop.<br> The performance is calculated by measuring
 * the number of iterations after a second of continuous operations.
 *
 * <h2>Conditions</h2>
 * This test is only executed if the following preprocessor condition
 * evaluates to true:
 * - CH_CFG_USE_SEMAPHORES == TRUE
 * .
 *
 * <h2>Test Steps</h2>
 * - [12.7.1] Five threads are created at higher priority that
 *   immediately enqueue on a semaphore.
 * - [12.7.2] The semaphore is reset waking up the five threads. The
 *   operation is repeated continuously in a one-second time window.
 * - [12.7.3] The five threads are terminated.
 * - [12.7.4] The score is printed.
 * .
 */

static void rt_test_012_007_setup(void) {
  chSemObjectInit(&sem1, 0);
}

static void rt_test_012_007_execute(void) {
  uint32_t n;

  /* [12.7.1] Five threads are created at higher priority that
     immediately enqueue on a semaphore.*/
  test_set_step(1);
  {
    threads[0] = chThdCreateStatic(wa[0], WA_SIZE, chThdGetPriorityX()+5, bmk_thread7, NULL);
    threads[1] = chThdCreateStatic(wa[1], WA_SIZE, chThdGetPriorityX()+4, bmk_thread7, NULL);
    threads[2] = chThdCreateStatic(wa[2], WA_SIZE, chThdGetPriorityX()+3, bmk_thread7, NULL);
    threads[3] = chThdCreateStatic(wa[3], WA_SIZE, chThdGetPriorityX()+2, bmk_thread7, NULL);
    threads[4] = chThdCreateStatic(wa[4], WA_SIZE, chThdGetPriorityX()+1, bmk_thread7, NULL);
  }
  test_end_step(1);

  /* [12.7.2] The semaphore is reset waking up the five threads. The
     operation is repeated continuously in a one-second time window.*/
  test_set_step(2);
  {
    systime_t start, end;

    n = 0;
    start = test_wait_tick();
    end = chTimeAddX(start, TIME_MS2I(1000));
    do {
      chSemReset(&sem1, 0);
      n++;
#if defined(SIMULATOR)
      _sim_check_for_interrupts();
#endif
    } while (chVTIsSystemTimeWithinX(start, end));
  }
  test_end_step(2);

  /* [12.7.3] The five threads are terminated.*/
  test_set_step(3);
  {
    test_terminate_threads();
    chSemReset(&sem1, 0);
    test_wait_threads();
  }
  test_end_step(3);

  /* [12.7.4] The score is printed.*/
  test_set_step(4);
  {
    test_print("--- Score : ");
    test_printn(n);
    test_print(" reschedules/S, ");
    test_printn(n * 6);
    test_println(" ctxswc/S");
  }
  test_end_step(4);
}

static const testcase_t rt_test_012_007 = {
  "Mass reschedule performance",
  rt_test_012_007_setup,
  NULL,
  rt_test_012_007_execute
};
#endif /* CH_CFG_USE_SEMAPHORES == TRUE */

/**
 * @page rt_test_012_008 [12.8] Round-Robin voluntary reschedule
 *
 * <h2>Description</h2>
 * Five threads are created at equal priority, each thread just
 * increases a variable and yields.<br> The performance is calculated
 * by measuring the number of iterations after a second of continuous
 * operations.
 *
 * <h2>Test Steps</h2>
 * - [12.8.1] The five threads are created at lower priority. The
 *   threds have equal priority and start calling @p chThdYield()
 *   continuously.
 * - [12.8.2] Waiting one second then terminating the 5 threads.
 * - [12.8.3] The score is printed.
 * .
 */

static void rt_test_012_008_execute(void) {
  uint32_t n;

  /* [12.8.1] The five threads are created at lower priority. The
     threds have equal priority and start calling @p chThdYield()
     continuously.*/
  test_set_step(1);
  {
    n = 0;
    test_wait_tick();threads[0] = chThdCreateStatic(wa[0], WA_SIZE, chThdGetPriorityX()-1, bmk_thread8, (void *)&n);

    threads[1] = chThdCreateStatic(wa[1], WA_SIZE, chThdGetPriorityX()-1, bmk_thread8, (void *)&n);
    threads[2] = chThdCreateStatic(wa[2], WA_SIZE, chThdGetPriorityX()-1, bmk_thread8, (void *)&n);
    threads[3] = chThdCreateStatic(wa[3], WA_SIZE, chThdGetPriorityX()-1, bmk_thread8, (void *)&n);
    threads[4] = chThdCreateStatic(wa[4], WA_SIZE, chThdGetPriorityX()-1, bmk_thread8, (void *)&n);
  }
  test_end_step(1);

  /* [12.8.2] Waiting one second then terminating the 5 threads.*/
  test_set_step(2);
  {
    chThdSleepSeconds(1);
    test_terminate_threads();
    test_wait_threads();
  }
  test_end_step(2);

  /* [12.8.3] The score is printed.*/
  test_set_step(3);
  {
    test_print("--- Score : ");
    test_printn(n);
    test_println(" ctxswc/S");
  }
  test_end_step(3);
}

static const testcase_t rt_test_012_008 = {
  "Round-Robin voluntary reschedule",
  NULL,
  NULL,
  rt_test_012_008_execute
};

/**
 * @page rt_test_012_009 [12.9] Virtual Timer object lifecycle
 *
 * <h2>Description</h2>
 * Virtual timer objects are explicitly initialized, armed, queried for
 * remaining intervals, reset and disposed.
 *
 * <h2>Test Steps</h2>
 * - [12.9.1] The initialized timer is verified to be disarmed.
 * - [12.9.2] Two timers are armed, the second timer's remaining
 *   interval is queried, then both timers are reset.
 * .
 */

static void rt_test_012_009_setup(void) {
  chVTObjectInit(&vt1);
  chVTObjectInit(&vt2);
}

static void rt_test_012_009_teardown(void) {
  chVTReset(&vt1);
  chVTReset(&vt2);
  chVTObjectDispose(&vt1);
  chVTObjectDispose(&vt2);
}

static void rt_test_012_009_execute(void) {
  sysinterval_t remaining;
  bool armed;

  /* [12.9.1] The initialized timer is verified to be disarmed.*/
  test_set_step(1);
  {
    test_assert(chVTIsArmed(&vt1) == false, "timer armed");
  }
  test_end_step(1);

  /* [12.9.2] Two timers are armed, the second timer's remaining
     interval is queried, then both timers are reset.*/
  test_set_step(2);
  {
    chSysLock();
    chVTDoSetI(&vt1, TIME_MS2I(100), tmo, NULL);
    chVTDoSetI(&vt2, TIME_MS2I(200), tmo, NULL);
    armed = chVTIsArmedI(&vt1) && chVTIsArmedI(&vt2);
    remaining = chVTGetRemainingIntervalI(&vt2);
    chVTDoResetI(&vt2);
    chVTDoResetI(&vt1);
    chSysUnlock();

    test_assert(armed, "timer not armed");
    test_assert(remaining > (sysinterval_t)0, "no remaining interval");
    test_assert(chVTIsArmed(&vt1) == false, "timer still armed");
    test_assert(chVTIsArmed(&vt2) == false, "timer still armed");
  }
  test_end_step(2);
}

static const testcase_t rt_test_012_009 = {
  "Virtual Timer object lifecycle",
  rt_test_012_009_setup,
  rt_test_012_009_teardown,
  rt_test_012_009_execute
};

/**
 * @page rt_test_012_010 [12.10] Continuous Virtual Timer
 *
 * <h2>Description</h2>
 * A continuous virtual timer is armed, allowed to fire multiple times,
 * then reset and checked for inactivity. Callback replacement with
 * continuous and one-shot timers, explicit reset after continuous
 * replacement, and one-shot conversion to a continuous timer are also
 * verified.
 *
 * <h2>Test Steps</h2>
 * - [12.10.1] The continuous timer is armed and its remaining interval
 *   is queried.
 * - [12.10.2] The timer is allowed to reload and fire multiple times.
 * - [12.10.3] The timer is reset and verified not to fire again.
 * - [12.10.4] The callback continuously rearms its own timer once. The
 *   explicit replacement is verified to remain armed and to fire
 *   repeatedly without duplicate insertion.
 * - [12.10.5] The continuous callback replaces its timer with a
 *   one-shot timer. The one-shot is verified to fire exactly once and
 *   remain disarmed.
 * - [12.10.6] The continuous callback rearms its timer continuously
 *   and then resets that replacement. The explicit reset is verified
 *   to cancel automatic reload.
 * - [12.10.7] A one-shot callback selects a nonzero reload, then
 *   clears it from the second callback. The timer is verified to fire
 *   exactly twice and remain disarmed.
 * - [12.10.8] The continuous callback resets its own timer, not armed
 *   at that time, without rearming it. The timer is verified to fire
 *   exactly once and remain disarmed.
 * .
 */

static void rt_test_012_010_setup(void) {
  chVTObjectInit(&vt2);
  vt_counter = 0;
}

static void rt_test_012_010_teardown(void) {
  chVTReset(&vt2);
  chVTObjectDispose(&vt2);
}

static void rt_test_012_010_execute(void) {
  sysinterval_t remaining;
  sysinterval_t reload;
  uint32_t count;
  bool armed;

  /* [12.10.1] The continuous timer is armed and its remaining interval
     is queried.*/
  test_set_step(1);
  {
    chSysLock();
    chVTDoSetContinuousI(&vt2, TIME_MS2I(10), vt_continuous_cb, NULL);
    armed = chVTIsArmedI(&vt2);
    remaining = chVTGetRemainingIntervalI(&vt2);
    chSysUnlock();

    test_assert(armed, "timer not armed");
    test_assert(remaining > (sysinterval_t)0, "no remaining interval");
#if (CH_DBG_ENABLE_ASSERTS != FALSE) && (PORT_CORES_NUMBER > 1)
    test_assert(vt2.owner == currcore, "timer owner not assigned");
#endif
  }
  test_end_step(1);

  /* [12.10.2] The timer is allowed to reload and fire multiple
     times.*/
  test_set_step(2);
  {
    chThdSleepMilliseconds(50);
    count = vt_counter;
    test_assert(count >= 2U, "timer not reloaded");
  }
  test_end_step(2);

  /* [12.10.3] The timer is reset and verified not to fire again.*/
  test_set_step(3);
  {
    chSysLock();
    chVTDoResetI(&vt2);
    armed = chVTIsArmedI(&vt2);
    reload = chVTGetReloadIntervalX(&vt2);
    chSysUnlock();

    test_assert(!armed, "timer still armed");
    test_assert(reload == (sysinterval_t)0, "reload not cleared");
#if (CH_DBG_ENABLE_ASSERTS != FALSE) && (PORT_CORES_NUMBER > 1)
    test_assert(vt2.owner == NULL, "timer owner not released");
#endif
    count = vt_counter;
    chThdSleepMilliseconds(30);
    test_assert(vt_counter == count, "timer still running");
  }
  test_end_step(3);

  /* [12.10.4] The callback continuously rearms its own timer once. The
     explicit replacement is verified to remain armed and to fire
     repeatedly without duplicate insertion.*/
  test_set_step(4);
  {
    vt_counter = 0;
    chVTSetContinuous(&vt2, TIME_MS2I(10), vt_continuous_rearm_cb, NULL);
    chThdSleepMilliseconds(50);
    chSysLock();
    armed = chVTIsArmedI(&vt2);
    chVTResetI(&vt2);
    chSysUnlock();
    count = vt_counter;

    test_assert(armed, "replacement timer not armed");
    test_assert(count >= 2U, "replacement timer not reloaded");
  }
  test_end_step(4);

  /* [12.10.5] The continuous callback replaces its timer with a
     one-shot timer. The one-shot is verified to fire exactly once and
     remain disarmed.*/
  test_set_step(5);
  {
    vt_counter = 0;
    chVTSetContinuous(&vt2, TIME_MS2I(10), vt_continuous_to_oneshot_cb, NULL);
    chThdSleepMilliseconds(50);
    chSysLock();
    armed = chVTIsArmedI(&vt2);
    chSysUnlock();
    count = vt_counter;

    test_assert(!armed, "one-shot replacement still armed");
    test_assert(count == 2U, "one-shot replacement count");
  }
  test_end_step(5);

  /* [12.10.6] The continuous callback rearms its timer continuously
     and then resets that replacement. The explicit reset is verified
     to cancel automatic reload.*/
  test_set_step(6);
  {
    vt_counter = 0;
    chVTSetContinuous(&vt2, TIME_MS2I(10),
                      vt_continuous_rearm_reset_cb, NULL);
    chThdSleepMilliseconds(50);
    chSysLock();
    armed = chVTIsArmedI(&vt2);
    reload = chVTGetReloadIntervalX(&vt2);
    chSysUnlock();
    count = vt_counter;

    test_assert(!armed, "reset replacement still armed");
    test_assert(reload == (sysinterval_t)0, "reset reload not cleared");
    test_assert(count == 1U, "reset replacement reloaded");
  }
  test_end_step(6);

  /* [12.10.7] A one-shot callback selects a nonzero reload, then
     clears it from the second callback. The timer is verified to fire
     exactly twice and remain disarmed.*/
  test_set_step(7);
  {
    vt_counter = 0;
    chVTSet(&vt2, TIME_MS2I(10), vt_oneshot_to_continuous_cb, NULL);
    chThdSleepMilliseconds(50);
    chSysLock();
    armed = chVTIsArmedI(&vt2);
    reload = chVTGetReloadIntervalX(&vt2);
    chSysUnlock();
    count = vt_counter;

    test_assert(!armed, "converted one-shot still armed");
    test_assert(reload == (sysinterval_t)0, "converted reload not cleared");
    test_assert(count == 2U, "converted one-shot callback count");
  }
  test_end_step(7);

  /* [12.10.8] The continuous callback resets its own timer, not armed
     at that time, without rearming it. The timer is verified to fire
     exactly once and remain disarmed.*/
  test_set_step(8);
  {
    vt_counter = 0;
    chVTSetContinuous(&vt2, TIME_MS2I(10), vt_continuous_reset_cb, NULL);
    chThdSleepMilliseconds(50);
    chSysLock();
    armed = chVTIsArmedI(&vt2);
    reload = chVTGetReloadIntervalX(&vt2);
    chSysUnlock();
    count = vt_counter;

    test_assert(!armed, "callback-reset timer still armed");
    test_assert(reload == (sysinterval_t)0, "callback-reset reload not cleared");
    test_assert(count == 1U, "callback-reset timer reloaded");
  }
  test_end_step(8);
}

static const testcase_t rt_test_012_010 = {
  "Continuous Virtual Timer",
  rt_test_012_010_setup,
  rt_test_012_010_teardown,
  rt_test_012_010_execute
};

#if (CH_CFG_USE_TIMESTAMP == TRUE) || defined(__DOXYGEN__)
/**
 * @page rt_test_012_011 [12.11] Timestamp reset
 *
 * <h2>Description</h2>
 * The timestamp counter is reset and verified to remain usable and
 * monotonic.
 *
 * <h2>Conditions</h2>
 * This test is only executed if the following preprocessor condition
 * evaluates to true:
 * - CH_CFG_USE_TIMESTAMP == TRUE
 * .
 *
 * <h2>Test Steps</h2>
 * - [12.11.1] The timestamp counter is reset from system-locked
 *   context.
 * - [12.11.2] A later timestamp is verified to be monotonic.
 * .
 */

static void rt_test_012_011_execute(void) {
  systimestamp_t stamp1, stamp2;

  /* [12.11.1] The timestamp counter is reset from system-locked
     context.*/
  test_set_step(1);
  {
    chSysLock();
    chVTResetTimeStampI();
    stamp1 = chVTGetTimeStampI();
    chSysUnlock();
  }
  test_end_step(1);

  /* [12.11.2] A later timestamp is verified to be monotonic.*/
  test_set_step(2);
  {
    chThdSleep(1);
    stamp2 = chVTGetTimeStamp();
    test_assert(stamp1 <= stamp2, "not monotonic");
  }
  test_end_step(2);
}

static const testcase_t rt_test_012_011 = {
  "Timestamp reset",
  NULL,
  NULL,
  rt_test_012_011_execute
};
#endif /* CH_CFG_USE_TIMESTAMP == TRUE */

/**
 * @page rt_test_012_012 [12.12] Virtual Timers set/reset performance
 *
 * <h2>Description</h2>
 * A virtual timer is set and immediately reset into a continuous
 * loop.<br> The performance is calculated by measuring the number of
 * iterations after a second of continuous operations.
 *
 * <h2>Test Steps</h2>
 * - [12.12.1] Two timers are set then reset without waiting for their
 *   counter to elapse. The operation is repeated continuously in a
 *   one-second time window.
 * - [12.12.2] The score is printed.
 * .
 */

static void rt_test_012_012_execute(void) {
  static CH_MEM_GLOBAL_COHERENT_BSS virtual_timer_t vt1, vt2;
  uint32_t n;

  /* [12.12.1] Two timers are set then reset without waiting for their
     counter to elapse. The operation is repeated continuously in a
     one-second time window.*/
  test_set_step(1);
  {
    systime_t start, end;

    n = 0;
    start = test_wait_tick();
    end = chTimeAddX(start, TIME_MS2I(1000));
    do {
      chSysLock();
      chVTDoSetI(&vt1, 1, tmo, NULL);
      chVTDoSetI(&vt2, 10000, tmo, NULL);
      chVTDoResetI(&vt1);
      chVTDoResetI(&vt2);
      chSysUnlock();
      n++;
#if defined(SIMULATOR)
      _sim_check_for_interrupts();
#endif
    } while (chVTIsSystemTimeWithinX(start, end));
  }
  test_end_step(1);

  /* [12.12.2] The score is printed.*/
  test_set_step(2);
  {
    test_print("--- Score : ");
    test_printn(n * 2);
    test_println(" timers/S");
  }
  test_end_step(2);
}

static const testcase_t rt_test_012_012 = {
  "Virtual Timers set/reset performance",
  NULL,
  NULL,
  rt_test_012_012_execute
};

#if (CH_CFG_USE_SEMAPHORES == TRUE) || defined(__DOXYGEN__)
/**
 * @page rt_test_012_013 [12.13] Semaphores wait/signal performance
 *
 * <h2>Description</h2>
 * A counting semaphore is taken/released into a continuous loop, no
 * Context Switch happens because the counter is always non
 * negative.<br> The performance is calculated by measuring the number
 * of iterations after a second of continuous operations.
 *
 * <h2>Conditions</h2>
 * This test is only executed if the following preprocessor condition
 * evaluates to true:
 * - CH_CFG_USE_SEMAPHORES == TRUE
 * .
 *
 * <h2>Test Steps</h2>
 * - [12.13.1] A semaphore is teken and released. The operation is
 *   repeated continuously in a one-second time window.
 * - [12.13.2] The score is printed.
 * .
 */

static void rt_test_012_013_setup(void) {
  chSemObjectInit(&sem1, 1);
}

static void rt_test_012_013_execute(void) {
  uint32_t n;

  /* [12.13.1] A semaphore is teken and released. The operation is
     repeated continuously in a one-second time window.*/
  test_set_step(1);
  {
    systime_t start, end;

    n = 0;
    start = test_wait_tick();
    end = chTimeAddX(start, TIME_MS2I(1000));
    do {
      chSemWait(&sem1);
      chSemSignal(&sem1);
      chSemWait(&sem1);
      chSemSignal(&sem1);
      chSemWait(&sem1);
      chSemSignal(&sem1);
      chSemWait(&sem1);
      chSemSignal(&sem1);
      n++;
#if defined(SIMULATOR)
      _sim_check_for_interrupts();
#endif
    } while (chVTIsSystemTimeWithinX(start, end));
  }
  test_end_step(1);

  /* [12.13.2] The score is printed.*/
  test_set_step(2);
  {
    test_print("--- Score : ");
    test_printn(n * 4);
    test_println(" wait+signal/S");
  }
  test_end_step(2);
}

static const testcase_t rt_test_012_013 = {
  "Semaphores wait/signal performance",
  rt_test_012_013_setup,
  NULL,
  rt_test_012_013_execute
};
#endif /* CH_CFG_USE_SEMAPHORES == TRUE */

#if (CH_CFG_USE_MUTEXES == TRUE) || defined(__DOXYGEN__)
/**
 * @page rt_test_012_014 [12.14] Mutexes lock/unlock performance
 *
 * <h2>Description</h2>
 * A mutex is locked/unlocked into a continuous loop, no Context Switch
 * happens because there are no other threads asking for the mutex.<br>
 * The performance is calculated by measuring the number of iterations
 * after a second of continuous operations.
 *
 * <h2>Conditions</h2>
 * This test is only executed if the following preprocessor condition
 * evaluates to true:
 * - CH_CFG_USE_MUTEXES == TRUE
 * .
 *
 * <h2>Test Steps</h2>
 * - [12.14.1] A mutex is locked and unlocked. The operation is
 *   repeated continuously in a one-second time window.
 * - [12.14.2] The score is printed.
 * .
 */

static void rt_test_012_014_setup(void) {
  chMtxObjectInit(&mtx1);
}

static void rt_test_012_014_execute(void) {
  uint32_t n;

  /* [12.14.1] A mutex is locked and unlocked. The operation is
     repeated continuously in a one-second time window.*/
  test_set_step(1);
  {
    systime_t start, end;

    n = 0;
    start = test_wait_tick();
    end = chTimeAddX(start, TIME_MS2I(1000));
    do {
      chMtxLock(&mtx1);
      chMtxUnlock(&mtx1);
      chMtxLock(&mtx1);
      chMtxUnlock(&mtx1);
      chMtxLock(&mtx1);
      chMtxUnlock(&mtx1);
      chMtxLock(&mtx1);
      chMtxUnlock(&mtx1);
      n++;
#if defined(SIMULATOR)
      _sim_check_for_interrupts();
#endif
    } while (chVTIsSystemTimeWithinX(start, end));
  }
  test_end_step(1);

  /* [12.14.2] The score is printed.*/
  test_set_step(2);
  {
    test_print("--- Score : ");
    test_printn(n * 4);
    test_println(" lock+unlock/S");
  }
  test_end_step(2);
}

static const testcase_t rt_test_012_014 = {
  "Mutexes lock/unlock performance",
  rt_test_012_014_setup,
  NULL,
  rt_test_012_014_execute
};
#endif /* CH_CFG_USE_MUTEXES == TRUE */

/**
 * @page rt_test_012_015 [12.15] RAM Footprint
 *
 * <h2>Description</h2>
 * The memory size of the various kernel objects is printed.
 *
 * <h2>Test Steps</h2>
 * - [12.15.1] The size of the system area is printed.
 * - [12.15.2] The size of a thread structure is printed.
 * - [12.15.3] The size of a virtual timer structure is printed.
 * - [12.15.4] The size of a semaphore structure is printed.
 * - [12.15.5] The size of a mutex is printed.
 * - [12.15.6] The size of a condition variable is printed.
 * - [12.15.7] The size of an event source is printed.
 * - [12.15.8] The size of an event listener is printed.
 * - [12.15.9] The size of a mailbox is printed.
 * .
 */

static void rt_test_012_015_execute(void) {

  /* [12.15.1] The size of the system area is printed.*/
  test_set_step(1);
  {
    test_print("--- OS    : ");
    test_printn(sizeof(os_instance_t));
    test_println(" bytes");
  }
  test_end_step(1);

  /* [12.15.2] The size of a thread structure is printed.*/
  test_set_step(2);
  {
    test_print("--- Thread: ");
    test_printn(sizeof(thread_t));
    test_println(" bytes");
  }
  test_end_step(2);

  /* [12.15.3] The size of a virtual timer structure is printed.*/
  test_set_step(3);
  {
    test_print("--- Timer : ");
    test_printn(sizeof(virtual_timer_t));
    test_println(" bytes");
  }
  test_end_step(3);

  /* [12.15.4] The size of a semaphore structure is printed.*/
  test_set_step(4);
  {
#if CH_CFG_USE_SEMAPHORES || defined(__DOXYGEN__)
    test_print("--- Semaph: ");
    test_printn(sizeof(semaphore_t));
    test_println(" bytes");
#endif
  }
  test_end_step(4);

  /* [12.15.5] The size of a mutex is printed.*/
  test_set_step(5);
  {
#if CH_CFG_USE_MUTEXES || defined(__DOXYGEN__)
    test_print("--- Mutex : ");
    test_printn(sizeof(mutex_t));
    test_println(" bytes");
#endif
  }
  test_end_step(5);

  /* [12.15.6] The size of a condition variable is printed.*/
  test_set_step(6);
  {
#if CH_CFG_USE_CONDVARS || defined(__DOXYGEN__)
    test_print("--- CondV.: ");
    test_printn(sizeof(condition_variable_t));
    test_println(" bytes");
#endif
  }
  test_end_step(6);

  /* [12.15.7] The size of an event source is printed.*/
  test_set_step(7);
  {
#if CH_CFG_USE_EVENTS || defined(__DOXYGEN__)
    test_print("--- EventS: ");
    test_printn(sizeof(event_source_t));
    test_println(" bytes");
#endif
  }
  test_end_step(7);

  /* [12.15.8] The size of an event listener is printed.*/
  test_set_step(8);
  {
#if CH_CFG_USE_EVENTS || defined(__DOXYGEN__)
    test_print("--- EventL: ");
    test_printn(sizeof(event_listener_t));
    test_println(" bytes");
#endif
  }
  test_end_step(8);

  /* [12.15.9] The size of a mailbox is printed.*/
  test_set_step(9);
  {
#if CH_CFG_USE_MAILBOXES || defined(__DOXYGEN__)
    test_print("--- MailB.: ");
    test_printn(sizeof(mailbox_t));
    test_println(" bytes");
#endif
  }
  test_end_step(9);
}

static const testcase_t rt_test_012_015 = {
  "RAM Footprint",
  NULL,
  NULL,
  rt_test_012_015_execute
};

/*===========================================================================*/
/* Exported data.                                                            */
/*===========================================================================*/

/**
 * @brief   Array of test cases.
 */
const testcase_t * const rt_test_sequence_012_array[] = {
#if (CH_CFG_USE_MESSAGES == TRUE) || defined(__DOXYGEN__)
  &rt_test_012_001,
#endif
#if (CH_CFG_USE_MESSAGES == TRUE) || defined(__DOXYGEN__)
  &rt_test_012_002,
#endif
#if (CH_CFG_USE_MESSAGES == TRUE) || defined(__DOXYGEN__)
  &rt_test_012_003,
#endif
  &rt_test_012_004,
  &rt_test_012_005,
  &rt_test_012_006,
#if (CH_CFG_USE_SEMAPHORES == TRUE) || defined(__DOXYGEN__)
  &rt_test_012_007,
#endif
  &rt_test_012_008,
  &rt_test_012_009,
  &rt_test_012_010,
#if (CH_CFG_USE_TIMESTAMP == TRUE) || defined(__DOXYGEN__)
  &rt_test_012_011,
#endif
  &rt_test_012_012,
#if (CH_CFG_USE_SEMAPHORES == TRUE) || defined(__DOXYGEN__)
  &rt_test_012_013,
#endif
#if (CH_CFG_USE_MUTEXES == TRUE) || defined(__DOXYGEN__)
  &rt_test_012_014,
#endif
  &rt_test_012_015,
  NULL
};

/**
 * @brief   Benchmarks.
 */
const testsequence_t rt_test_sequence_012 = {
  "Benchmarks",
  rt_test_sequence_012_array
};
