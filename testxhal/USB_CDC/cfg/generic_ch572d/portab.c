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

#include "portab.h"

/* USBFS reserves 64 bytes each for EP1 IN, EP1 OUT and EP2 IN.*/
#if CH5_USB_USBFS_BUFFERS_SIZE < (3U * 64U)
#error "CDC requires at least 192 bytes of USBFS endpoint buffers"
#endif
#if !CH5_USB_USBFS_SOF_NOTIFY
#error "CDC requires SOF notifications to flush short replies"
#endif

/*
 * Tells whether D- is low with nothing driving it, which means that the
 * 15 kOhm pull-down of a USB host is on the line. The line is charged
 * through the pull-up of the pad and released: a host empties it at once,
 * with nothing connected it stays high. The debug interface is left off if
 * the line is low and turned on again otherwise.
 */
static bool usb_dm_is_low(void) {
  rtcnt_t us10 = US2RTC(halClockGetPointX(CLK_HCLK), 10U);
  bool low;

  /* With the line high a debug probe loses the chip for 60 us only.*/
  chSysLock();
  CH5_PIN_ALTERNATE &= ~CH5_PIN_DEBUG_EN;
  palSetLineMode(LINE_USB_DM, PAL_MODE_INPUT_PULLUP);
  chSysPolledDelayX(5U * us10);
  palSetLineMode(LINE_USB_DM, PAL_MODE_INPUT);
  chSysPolledDelayX(us10);
  low = palReadLine(LINE_USB_DM) == PAL_LOW;
  if (!low) {
    CH5_PIN_ALTERNATE |= CH5_PIN_DEBUG_EN;
  }
  chSysUnlock();

  return low;
}

/*
 * Leaves the debug interface on for a probe until a USB host is connected or
 * the time is over. The interface pulls D- up, a host takes that for a
 * low-speed device, and the port of some hosts then hangs until the cable is
 * unplugged. Hosts wait 100 ms before they act on a new device, so the line
 * is looked at more often than that. A probe that is sending also drives
 * the line low, but not every time.
 */
static void debug_window(uint32_t ms) {
  unsigned n = 0U;

  while ((ms > 0U) && (n < 5U)) {
    if (usb_dm_is_low()) {
      n++;
      chThdSleepMilliseconds(1);
    }
    else {
      n = 0U;
      chThdSleepMilliseconds(PORTAB_DEBUG_WINDOW_POLL_MS);
      ms -= PORTAB_DEBUG_WINDOW_POLL_MS;
    }
  }
}

void portab_setup(void) {

  /* The pad of the blinker is not connected to an LED, it stays an input.*/
  palSetLineMode(PORTAB_BLINK_LED1, PAL_MODE_INPUT);

  /* USB takes the debug pins when it starts. Without a USB host a debug
     probe can halt the device in this time after a power-up.*/
  debug_window(PORTAB_DEBUG_WINDOW_MS);
}
