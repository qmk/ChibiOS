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

/* EP1 uses 64 bytes in each direction and EP2 IN uses 8 bytes.*/
#if CH32_USB_USBHS_BUFFERS_SIZE < (64U + 64U + 8U)
#error "CDC requires at least 136 bytes of USBHS endpoint buffers"
#endif

void portab_setup(void) {

  /*
   * The USBHS1 controller uses dedicated functions of PA11 (D-) and
   * PA12 (D+), no GPIO setup is required. The LED line is set up by the
   * board files.
   */
}
