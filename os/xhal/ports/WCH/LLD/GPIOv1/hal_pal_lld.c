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
 * @file    GPIOv1/hal_pal_lld.c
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

/* Fields of a pad configuration, four bits per pad.*/
#define CFG_ANALOG                      0x0U
#define CFG_INPUT_FLOATING              0x4U
#define CFG_INPUT_PULL                  0x8U
#define CFG_CNF_OPENDRAIN               0x4U
#define CFG_CNF_ALTERNATE               0x8U
#define CFG_MODE_HIGHEST                0x3U

/* Address of an alternate functions register. The AFIO block has a pair of
   registers per port, low and high pads, as consecutive words: the address
   is calculated from the offset of the first pair, the registers are not
   an array in the device header.*/
#define PAL_AFR(offset, portidx)                                            \
  ((volatile uint32_t *)((uintptr_t)AFIO + (offset) + ((portidx) * 8U)))

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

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
 * @note    The alternate function selector is always written, also for the
 *          modes that are not alternate ones: inputs of peripherals are
 *          pads in input mode with a function selected.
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
  __IO uint32_t *cfgr, *afr;
  uint32_t cfg, speed, altr, portidx, bit, shift;

  /* The alternate function registers are in the AFIO block, two words per
     port. Port index is obtained assuming that GPIO ports are placed at
     regular 0x400 intervals in memory space.*/
  portidx = ((uint32_t)port - (uint32_t)GPIOA) >> 10U;
  altr    = (mode & PAL_CH32_ALTERNATE_MASK) >> 7U;

  /* Configuration bits of each pad for the requested mode.*/
  speed = (mode & PAL_CH32_OSPEED_MASK) >> 3U;
  if (speed == 0U) {
    speed = CFG_MODE_HIGHEST;
  }
  switch (mode & PAL_CH32_MODE_MASK) {
  case PAL_CH32_MODE_INPUT:
    switch (mode & PAL_CH32_PUPDR_MASK) {
    case PAL_CH32_PUPDR_PULLUP:
      /* The pull direction is taken from the output latch.*/
      port->BSHR = mask & 0xFFFFU;
      cfg = CFG_INPUT_PULL;
      break;
    case PAL_CH32_PUPDR_PULLDOWN:
      port->BCR = mask & 0xFFFFU;
      cfg = CFG_INPUT_PULL;
      break;
    default:
      cfg = CFG_INPUT_FLOATING;
      break;
    }
    break;
  case PAL_CH32_MODE_OUTPUT:
    cfg = speed;
    if ((mode & PAL_CH32_OTYPE_MASK) == PAL_CH32_OTYPE_OPENDRAIN) {
      cfg |= CFG_CNF_OPENDRAIN;
    }
    break;
  case PAL_CH32_MODE_ALTERNATE:
    cfg = speed | CFG_CNF_ALTERNATE;
    if ((mode & PAL_CH32_OTYPE_MASK) == PAL_CH32_OTYPE_OPENDRAIN) {
      cfg |= CFG_CNF_OPENDRAIN;
    }
    break;
  default:
    cfg = CFG_ANALOG;
    break;
  }

  for (bit = 0U; bit < 16U; bit++) {
    if ((mask & (1U << bit)) != 0U) {
      shift = (bit & 7U) * 4U;
      if (bit < 8U) {
        cfgr = &port->CFGLR;
        afr  = PAL_AFR(offsetof(AFIO_TypeDef, GPIO_AFLR0), portidx);
      }
      else {
        cfgr = &port->CFGHR;
        afr  = PAL_AFR(offsetof(AFIO_TypeDef, GPIO_AFHR0), portidx);
      }
      if ((mode & PAL_CH32_MODE_MASK) == PAL_CH32_MODE_ALTERNATE) {
        /* If going in alternate mode then the alternate number is set
           before switching mode in order to avoid glitches.*/
        *afr  = (*afr & ~(15U << shift)) | (altr << shift);
        *cfgr = (*cfgr & ~(15U << shift)) | (cfg << shift);
      }
      else {
        /* If going into a non-alternate mode then the mode is switched
           before setting the alternate mode in order to avoid glitches.*/
        *cfgr = (*cfgr & ~(15U << shift)) | (cfg << shift);
        *afr  = (*afr & ~(15U << shift)) | (altr << shift);
      }
    }
  }
}

#endif /* HAL_USE_PAL */

/** @} */
