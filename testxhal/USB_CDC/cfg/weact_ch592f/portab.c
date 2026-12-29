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

void portab_setup(void) {

  /* The pad of the blinker is not connected to an LED, it stays an input.*/
  palSetLineMode(PORTAB_BLINK_LED1, PAL_MODE_INPUT);
}
