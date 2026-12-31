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

const spi_configurations_t spi_configurations = {
  .cfgsnum          = 4U,
  .cfgs = {
    /*
     * Circular SPI configuration (12.5MHz, CPHA=0, CPOL=0, MSb first).
     */
    [SPI_CFG_CIRCULAR] = {
      .mode         = SPI_MODE_FSIZE_8 | SPI_MODE_CIRCULAR,
      .ssline       = PAL_LINE(GPIOB, 12U),
      .ctlr1        = SPI_CTLR1_BR_DIV_16,
      .ctlr2        = 0U,
      .hscr         = 0U
    },
    /*
     * High speed SPI configuration (25MHz, CPHA=0, CPOL=0, MSb first).
     */
    [SPI_CFG_HIGH_SPEED] = {
      .mode         = SPI_MODE_FSIZE_8,
      .ssline       = PAL_LINE(GPIOB, 12U),
      .ctlr1        = SPI_CTLR1_BR_DIV_8,
      .ctlr2        = 0U,
      .hscr         = 0U
    },
    /*
     * Low speed SPI configuration (781kHz, CPHA=0, CPOL=0, MSb first).
     */
    [SPI_CFG_LOW_SPEED] = {
      .mode         = SPI_MODE_FSIZE_8,
      .ssline       = PAL_LINE(GPIOB, 12U),
      .ctlr1        = SPI_CTLR1_BR_DIV_256,
      .ctlr2        = 0U,
      .hscr         = 0U
    },
    /*
     * Slave SPI configuration (CPHA=0, CPOL=0, MSb first).
     */
    [SPI_CFG_SLAVE] = {
      .mode         = SPI_MODE_FSIZE_8 | SPI_MODE_SLAVE,
      .ssline       = PAL_LINE(GPIOB, 12U),
      .ctlr1        = 0U,
      .ctlr2        = 0U,
      .hscr         = 0U
    }
  }
};

void portab_setup(void) {

  palSetLineMode(PORTAB_LINE_BUTTON, PAL_MODE_INPUT_PULLDOWN);

  /* SPI2 I/O pins setup.*/
  palSetPad(GPIOB, 12U);
  palSetPadMode(GPIOB, 12U, PAL_MODE_OUTPUT_PUSHPULL);       /* SPI2 CS.     */
  palSetPadMode(GPIOB, 13U, PAL_MODE_ALTERNATE_PUSHPULL);    /* SPI2 SCK.    */
  palSetPadMode(GPIOB, 14U, PAL_MODE_INPUT_PULLUP);          /* SPI2 MISO.   */
  palSetPadMode(GPIOB, 15U, PAL_MODE_ALTERNATE_PUSHPULL);    /* SPI2 MOSI.   */

  /* SPI3 I/O pins setup, slave mode.*/
  palSetPadMode(GPIOA, 15U, PAL_MODE_INPUT_PULLUP);          /* SPI3 NSS.    */
  palSetPadMode(GPIOB, 3U, PAL_MODE_INPUT);                  /* SPI3 SCK.    */
  palSetPadMode(GPIOB, 4U, PAL_MODE_ALTERNATE_PUSHPULL);     /* SPI3 MISO.   */
  palSetPadMode(GPIOB, 5U, PAL_MODE_INPUT);                  /* SPI3 MOSI.   */
}
