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

#if (CH32_GPIO_HAS_AFR == TRUE) || defined(__DOXYGEN__)
/* Address of an alternate functions register. The AFIO block has a pair of
   registers per port, low and high pads, as consecutive words: the address
   is calculated from the offset of the first pair, the registers are not
   an array in the device header.*/
#define PAL_AFR(offset, portidx)                                            \
  ((volatile uint32_t *)((uintptr_t)AFIO + (offset) + ((portidx) * 8U)))
#endif

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE) ||                \
    defined(__DOXYGEN__)
/**
 * @brief   Event records for the 16 GPIO EXTI channels.
 */
palevent_t _pal_events[16];
#endif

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

#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE)
  unsigned i;

  for (i = 0U; i < 16U; i++) {
    _pal_init_event(i);
  }
#endif

  rccEnableGPIO(true);
}

/**
 * @brief   Pads mode setup.
 * @details This function programs a pads group belonging to the same port
 *          with the specified mode.
 * @note    The pull direction of an input with a pull resistor is the
 *          state of the output latch, the latch is written for those modes.
 * @note    The alternate function selector, where there is one, is always
 *          written, also for the modes that are not alternate ones: inputs
 *          of peripherals are pads in input mode with a function selected.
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
  __IO uint32_t *cfgr;
  uint32_t cfg, speed, bit, shift;
#if CH32_GPIO_HAS_AFR == TRUE
  __IO uint32_t *afr;
  uint32_t altr, portidx;

  /* The alternate function registers are in the AFIO block, two words per
     port. Port index is obtained assuming that GPIO ports are placed at
     regular 0x400 intervals in memory space.*/
  portidx = ((uint32_t)port - (uint32_t)GPIOA) >> 10U;
  altr    = (mode & PAL_CH32_ALTERNATE_MASK) >> 7U;
#endif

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
#if CH32_GPIO_HAS_AFR == TRUE
        afr  = PAL_AFR(offsetof(AFIO_TypeDef, GPIO_AFLR0), portidx);
#endif
      }
      else {
        cfgr = &port->CFGHR;
#if CH32_GPIO_HAS_AFR == TRUE
        afr  = PAL_AFR(offsetof(AFIO_TypeDef, GPIO_AFHR0), portidx);
#endif
      }
#if CH32_GPIO_HAS_AFR == TRUE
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
#else
      *cfgr = (*cfgr & ~(15U << shift)) | (cfg << shift);
#endif
    }
  }
}

#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE) ||                \
    defined(__DOXYGEN__)
/**
 * @brief   Pad event enable.
 * @note    An EXTI line cannot be mapped on more than one port: the event
 *          of a pad must be disabled before enabling the one of the pad of
 *          the same number in another port.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 * @param[in] mode      pad event mode
 *
 * @notapi
 */
void _pal_lld_enablepadevent(ioportid_t port,
                             iopadid_t pad,
                             ioeventmode_t mode) {
  uint32_t padmask, portidx, crshift;

  chDbgCheck(pad < PAL_IOPORTS_WIDTH);

  padmask = 1U << pad;
  chDbgAssert(((EXTI->RTENR | EXTI->FTENR) & padmask) == 0U,
              "channel already in use");

  /* Port index is obtained assuming that GPIO ports are placed at regular
     0x400 intervals in memory space.*/
  portidx = ((uint32_t)port - (uint32_t)GPIOA) >> 10U;
  crshift = (pad & 3U) * 4U;
  AFIO->EXTICR[pad >> 2U] = (AFIO->EXTICR[pad >> 2U] & ~(15U << crshift)) |
                            (portidx << crshift);

  /* Programming edges.*/
  if ((mode & PAL_EVENT_MODE_RISING_EDGE) != 0U) {
    EXTI->RTENR |= padmask;
  }
  else {
    EXTI->RTENR &= ~padmask;
  }
  if ((mode & PAL_EVENT_MODE_FALLING_EDGE) != 0U) {
    EXTI->FTENR |= padmask;
  }
  else {
    EXTI->FTENR &= ~padmask;
  }

  /* An edge seen while the line was being programmed is discarded.*/
  EXTI->INTFR   = padmask;
  EXTI->INTENR |= padmask;
}

/**
 * @brief   Pad event disable.
 * @details This function disables previously programmed event callbacks.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 *
 * @notapi
 */
void _pal_lld_disablepadevent(ioportid_t port, iopadid_t pad) {
  uint32_t padmask, portidx, crshift;

  chDbgCheck(pad < PAL_IOPORTS_WIDTH);

  padmask = 1U << pad;
  if (((EXTI->RTENR | EXTI->FTENR) & padmask) != 0U) {
    portidx = ((uint32_t)port - (uint32_t)GPIOA) >> 10U;
    crshift = (pad & 3U) * 4U;
    chDbgAssert(((AFIO->EXTICR[pad >> 2U] >> crshift) & 15U) == portidx,
                "channel mapped on different port");
    (void)portidx;
    (void)crshift;

    /* Disabling the channel.*/
    EXTI->INTENR &= ~padmask;
    EXTI->RTENR  &= ~padmask;
    EXTI->FTENR  &= ~padmask;
    EXTI->INTFR   = padmask;

    /* Callback cleared and/or thread reset.*/
    _pal_clear_event(pad);
  }
}

/**
 * @brief   Returns the enable state of a pad event.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 * @return              The pad event enable state.
 * @retval false        if the pad event is disabled.
 * @retval true         if the pad event is enabled.
 *
 * @notapi
 */
bool _pal_lld_ispadeventenabled(ioportid_t port, iopadid_t pad) {
  uint32_t portidx;

  portidx = ((uint32_t)port - (uint32_t)GPIOA) >> 10U;

  return ((EXTI->INTENR & (1U << pad)) != 0U) &&
         (((AFIO->EXTICR[pad >> 2U] >> ((pad & 3U) * 4U)) & 15U) == portidx);
}

/**
 * @brief   Serves the pending EXTI lines of a vector.
 *
 * @param[in] lines     mask of the lines that share the vector
 *
 * @notapi
 */
void _pal_lld_serve_interrupt(uint32_t lines) {
  uint32_t pending, i;

  pending     = EXTI->INTFR & EXTI->INTENR & lines;
  EXTI->INTFR = pending;

  for (i = 0U; pending != 0U; i++) {
    if ((pending & 1U) != 0U) {
      _pal_isr_code(i);
    }
    pending >>= 1U;
  }
}
#endif /* (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE) */

#endif /* HAL_USE_PAL */

/** @} */
