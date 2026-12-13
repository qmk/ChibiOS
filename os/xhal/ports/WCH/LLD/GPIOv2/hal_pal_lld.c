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

/**
 * @file    GPIOv2/hal_pal_lld.c
 * @brief   WCH PAL low level driver code.
 *
 * @addtogroup PAL
 * @{
 */

#include "hal.h"

#if HAL_USE_PAL || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/* Pad configurations, four bits per pad: CNF in bits 3:2, MODE in bits
   1:0. Any non-zero MODE is an output, there is a single output speed.*/
#define CFG_ANALOG                      0x0U
#define CFG_INPUT_FLOATING              0x4U
#define CFG_INPUT_PULL                  0x8U
#define CFG_OUTPUT_PUSHPULL             0x1U
#define CFG_ALTERNATE_PUSHPULL          0x9U

/* Chip identification word, not in the reference manual: WCH's library
   reads it at this address (DBGMCU_GetCHIPID()), bits 7:4 are the silicon
   revision.*/
#define PAL_CHIPID      (*(const volatile uint32_t *)0x1FFFF704U)
#define PAL_CHIPID_REV_MASK             0x000000F0U

/* Pads with a pull-down resistor, RM chapter 8: PA0-PA15 and PC16-PC17.*/
#define PAL_PULLDOWN_PADS_A             0x0000FFFFU
#define PAL_PULLDOWN_PADS_C             0x00030000U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/* Last value written to the CFGHR of each port. WCH's library never reads
   CFGHR back on the revision 0 silicon, it updates the pads 8-15 from a
   copy of the last value written; this driver does the same on that
   revision. The copy is written by the board's early initialization,
   before the C runtime initializes the data sections, so it is in a
   section the runtime leaves alone.*/
CC_SECTION(".noinit") static uint32_t pal_cfghr[3];

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static uint32_t *pal_cfghr_copy(ioportid_t port) {

  return &pal_cfghr[((uint32_t)port - (uint32_t)GPIOA) / 0x400U];
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Writes the configuration of the pads 8-15 of a port.
 * @note    The board's initialization must write @p CFGHR through this
 *          function: on the revision 0 silicon the driver changes pads
 *          8-15 from the value written here, the register is not read.
 * @note    Callable before the C runtime initialization.
 *
 * @param[in] port      the port identifier
 * @param[in] cfghr     the @p CFGHR value
 *
 * @notapi
 */
void _pal_lld_writecfghr(ioportid_t port, uint32_t cfghr) {

  *pal_cfghr_copy(port) = cfghr;
  port->CFGHR = cfghr;
}

/**
 * @brief   PAL driver initialization.
 * @note    The clocks of the GPIO ports and of the AFIO block are enabled,
 *          the initial pads setup is a board matter.
 *
 * @notapi
 */
void _pal_lld_init(void) {

  rccEnableGPIO(true);
}

/**
 * @brief   Pads mode setup.
 * @details This function programs a pads group belonging to the same port
 *          with the specified mode.
 * @note    The pull direction of an input with a pull resistor is the
 *          state of the output latch, the latch is written for those modes.
 *
 * @param[in] port      the port identifier
 * @param[in] mask      the group mask
 * @param[in] mode      the mode
 *
 * @notapi
 */
void _pal_lld_setgroupmode(ioportid_t port,
                           ioportmask_t mask,
                           iomode_t mode) {
  uint32_t cfg, bit, shift;

  mask &= PAL_WHOLE_PORT;

  /* Configuration bits of each pad for the requested mode.*/
  switch (mode & PAL_CH32_MODE_MASK) {
  case PAL_CH32_MODE_INPUT:
    switch (mode & PAL_CH32_PUPDR_MASK) {
    case PAL_CH32_PUPDR_PULLUP:
      __pal_lld_setport(port, mask);
      cfg = CFG_INPUT_PULL;
      break;
    case PAL_CH32_PUPDR_PULLDOWN:
      /* The pads without a pull-down resistor are left as they are.*/
      if (port == GPIOA) {
        mask &= PAL_PULLDOWN_PADS_A;
      }
      else if (port == GPIOC) {
        mask &= PAL_PULLDOWN_PADS_C;
      }
      else {
        mask = 0U;
      }
      port->BCR = mask;
      cfg = CFG_INPUT_PULL;
      break;
    default:
      cfg = CFG_INPUT_FLOATING;
      break;
    }
    break;
  case PAL_CH32_MODE_OUTPUT:
    cfg = CFG_OUTPUT_PUSHPULL;
    break;
  case PAL_CH32_MODE_ALTERNATE:
    cfg = CFG_ALTERNATE_PUSHPULL;
    break;
  default:
    cfg = CFG_ANALOG;
    break;
  }

  for (bit = 0U; bit < 24U; bit++) {
    if ((mask & (1U << bit)) != 0U) {
      shift = (bit & 7U) * 4U;
      if (bit < 8U) {
        port->CFGLR = (port->CFGLR & ~(15U << shift)) | (cfg << shift);
      }
      else if (bit < 16U) {
        uint32_t *copyp = pal_cfghr_copy(port);
        uint32_t cfghr;

        if ((PAL_CHIPID & PAL_CHIPID_REV_MASK) == 0U) {
          cfghr = *copyp;
        }
        else {
          cfghr = port->CFGHR;
        }
        cfghr = (cfghr & ~(15U << shift)) | (cfg << shift);
        *copyp = cfghr;
        port->CFGHR = cfghr;
      }
      else {
        port->CFGXR = (port->CFGXR & ~(15U << shift)) | (cfg << shift);
      }
    }
  }
}

#endif /* HAL_USE_PAL */

/** @} */
