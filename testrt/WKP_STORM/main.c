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

#include "ch.h"
#include "hal.h"
#include "chprintf.h"

#include "portab.h"

#define TEST_CYCLES 1000U

/* Unit of the realtime counter, a target whose counter does not count CPU
   cycles names its unit in portab.h.*/
#if !defined(PORTAB_TM_UNIT)
#define PORTAB_TM_UNIT              "cycles"
#endif

static time_measurement_t tm1, tm2;
static thread_reference_t tr;

/*
 * Flyback thread.
 */
static THD_WORKING_AREA(waThread1, 128);
static THD_FUNCTION(Thread1, arg) {

  (void)arg;

  chRegSetThreadName("flyback");

  while (true) {
    /* Waiting for wakeup from the test IRQ then stopping measurement.*/
    chSysLock();
    (void) chThdSuspendS(&tr);
    chTMStopMeasurementX(&tm2);
    chSysUnlock();
  }
}

/*
 * Test IRQ handler.
 */
CH_IRQ_HANDLER(PORTAB_TEST_IRQ_HANDLER) {

  CH_IRQ_PROLOGUE();

  chTMChainMeasurementToX(&tm1, &tm2);

  chSysLockFromISR();
  chThdResumeI(&tr, MSG_OK);
  chSysUnlockFromISR();

  CH_IRQ_EPILOGUE();
}

/*
 * Application entry point.
 */
int main(void) {
  BaseSequentialStream *chp;

  /*
   * System initializations.
   * - HAL initialization, this also initializes the configured device drivers
   *   and performs the board-specific initializations.
   * - Kernel initialization, the main() function becomes a thread and the
   *   RTOS is active.
   */
  halInit();
  chSysInit();

  /* Board-dependent setup.*/
  portab_setup();

#if defined(PORTAB_SIO1)
  /* Starting a serial I/O port for test report output.*/
  sioStart(&PORTAB_SIO1, NULL);
  chp = (BaseSequentialStream *)&PORTAB_SIO1;
#else
  /* Starting a serial port for test report output.*/
  sdStart(&PORTAB_SD1, NULL);
  chp = (BaseSequentialStream *)&PORTAB_SD1;
#endif

  /* Starting the flyback thread.*/
  tr = NULL;
  chThdCreateStatic(waThread1, sizeof(waThread1), NORMALPRIO + 1U, Thread1, NULL);

  /* Initializing a TM objects for measurement of latency.*/
  chTMObjectInit(&tm1);
  chTMObjectInit(&tm2);

  /* Setting up an IRQ for the latency test. Highest available priority
     is used.*/
  nvicEnableVector(PORTAB_TEST_IRQ_NUMBER, PORTAB_TEST_IRQ_PRIORITY);

  /* Printing banner.*/
  chprintf(chp, "\r\n*** ChibiOS/RT WKP-STORM benchmark and test\r\n***\r\n");
  chprintf(chp, "*** Kernel:       %s\r\n", CH_KERNEL_VERSION);
  chprintf(chp, "*** Compiled:     %s\r\n", __DATE__ " - " __TIME__);
#ifdef PORT_COMPILER_NAME
  chprintf(chp, "*** Compiler:     %s\r\n", PORT_COMPILER_NAME);
#endif
  chprintf(chp, "*** Architecture: %s\r\n", PORT_ARCHITECTURE_NAME);
#ifdef PORT_CORE_VARIANT_NAME
  chprintf(chp, "*** Core Variant: %s\r\n", PORT_CORE_VARIANT_NAME);
#endif
  chprintf(chp, "*** System Clock: %u\r\n", (unsigned)SystemCoreClock);
#ifdef PORT_INFO
  chprintf(chp, "*** Port Info:    %s\r\n", PORT_INFO);
#endif
#ifdef PLATFORM_NAME
  chprintf(chp, "*** Platform:     %s\r\n", PLATFORM_NAME);
#endif
#ifdef BOARD_NAME
  chprintf(chp, "*** Test Board:   %s\r\n", BOARD_NAME);
#endif
  chprintf(chp, "***\r\n\r\n");
  chThdSleepMilliseconds(500U);

  /* Test loop.*/
  for (unsigned i = 0U; i < TEST_CYCLES; i++) {
    /* Triggering the test IRQ, it will happen on the unlock.*/
    chSysLock();
    nvicSetPending(PORTAB_TEST_IRQ_NUMBER);
    chTMStartMeasurementX(&tm1);
    chSysUnlock();
    chThdSleepMilliseconds(1);
  }

  /* Printing results.*/
  chprintf(chp, "ISR activation time latency\r\n\r\n");
  chprintf(chp, "Iterations:        %8u\r\n", tm1.n);
  chprintf(chp, "Last measurement:  %8u " PORTAB_TM_UNIT "\r\n", tm1.last);
  chprintf(chp, "Best measurement:  %8u " PORTAB_TM_UNIT "\r\n", tm1.best);
  chprintf(chp, "Worst measurement: %8u " PORTAB_TM_UNIT "\r\n", tm1.worst);
  chprintf(chp, "Cumulative time:   %8u " PORTAB_TM_UNIT "\r\n\r\n", (uint32_t)tm1.cumulative);
  chprintf(chp, "Thread fly-back latency\r\n\r\n");
  chprintf(chp, "Iterations:        %8u\r\n", tm2.n);
  chprintf(chp, "Last measurement:  %8u " PORTAB_TM_UNIT "\r\n", tm2.last);
  chprintf(chp, "Best measurement:  %8u " PORTAB_TM_UNIT "\r\n", tm2.best);
  chprintf(chp, "Worst measurement: %8u " PORTAB_TM_UNIT "\r\n", tm2.worst);
  chprintf(chp, "Cumulative time:   %8u " PORTAB_TM_UNIT "\r\n\r\n", (uint32_t)tm2.cumulative);

  /*
   * Normal main() thread activity, does nothing but sleep.
   */
  while (true) {
    chThdSleepMilliseconds(500);
  }

  return 0;
}
