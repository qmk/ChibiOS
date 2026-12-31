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

/*
 * Configuration of the USART, the rate is changed by the test.
 */
SIOConfig portab_siocfg = {
  .baud  = 115200U,
  .ctlr1 = 0U,
  .ctlr2 = 0U,
  .ctlr3 = 0U
};

/*
 * The RX pad becomes an output, high as an idle line, that stays routed to the
 * receiver.
 */
void portab_setup(void) {

  palSetPad(PORTAB_RX_PORT, PORTAB_RX_PAD);
  palSetPadMode(PORTAB_RX_PORT, PORTAB_RX_PAD,
                PAL_MODE_OUTPUT_PUSHPULL | PAL_CH32_ALTERNATE(2U));
}
