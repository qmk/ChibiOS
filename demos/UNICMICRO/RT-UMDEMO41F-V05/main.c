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
#include "rt_test_root.h"
#include "oslib_test_root.h"

/*
 * Status LED blinker thread, times are in milliseconds.
 */
static THD_WORKING_AREA(waThread1, 128);
static THD_FUNCTION(Thread1, arg) {

  (void)arg;
  chRegSetThreadName("blinker");
  while (true) {
    palToggleLine(LINE_LED0);
    chThdSleepMilliseconds(500);
  }
}

/*
 * Application entry point.
 */
int main(void) {
  BaseSequentialStream *stream;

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
   * Starting UART1 SIO driver (115200 8N1 on PB6 TX / PA10 RX) and obtaining
   * its sequential stream interface.
   */
  if (sioStart(&SIOD1, NULL) != HAL_RET_SUCCESS) {
    osalSysHalt("SIO failure");
  }
  stream = (BaseSequentialStream *)&SIOD1;

  /*
   * Creates the blinker thread.
   */
  chThdCreateStatic(waThread1, sizeof(waThread1), NORMALPRIO, Thread1, NULL);

  /*
   * Execute ChibiOS/RT and OSLIB test suites once on boot, and re-run them
   * whenever a character is received on UART1.
   */
  chThdSleepMilliseconds(100);
  test_execute(stream, &rt_test_suite);
  test_execute(stream, &oslib_test_suite);

  while (true) {
    if (chnGetTimeout((BaseChannel *)&SIOD1, TIME_MS2I(500)) != STM_TIMEOUT) {
      test_execute(stream, &rt_test_suite);
      test_execute(stream, &oslib_test_suite);
    }
  }
}
