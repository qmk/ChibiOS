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
 * @brief   UM324xF PAL low level driver code.
 * @details External interrupts on UM324xF route pin n through
 *          @p SYSCFG->EXTICR[n >> 2] while edge polarity, masking, pending
 *          status and acknowledgement reside in the selected GPIO port
 *          registers (@p IEN, @p IS, @p IBE, @p IEV, @p MIS, @p IC).
 *
 * @addtogroup PAL
 * @{
 */

#include "hal.h"

#if HAL_USE_PAL || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   Returns the SYSCFG port index (0..4 for A..E, 7 for H).
 */
#define UM32_PORT_INDEX(port)                                               \
  ((((uint32_t)(port)) - GPIOA_BASE) >> 10U)

/**
 * @brief   Returns the GPIO port pointer from a SYSCFG port index.
 */
#define UM32_INDEX_PORT(idx)                                                \
  ((GPIO_TypeDef *)(GPIOA_BASE + (((uint32_t)(idx)) << 10U)))

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if PAL_USE_WAIT || PAL_USE_CALLBACKS || defined(__DOXYGEN__)
/**
 * @brief   Event records for the 16 GPIO EXTI channels.
 */
palevent_t _pal_events[UM32_EXTI_NUM_LINES];
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

#if PAL_USE_WAIT || PAL_USE_CALLBACKS || defined(__DOXYGEN__)
/**
 * @brief   Bitmask of currently enabled EXTI lines (0..15).
 */
static uint32_t pal_events_enabled;
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

#if PAL_USE_WAIT || PAL_USE_CALLBACKS || defined(__DOXYGEN__)
/**
 * @brief   Reads the SYSCFG port selector of an EXTI line.
 *
 * @param[in] pad       EXTI line number (0..15)
 * @return              The 4-bit SYSCFG port code.
 */
static uint32_t exti_get_source(iopadid_t pad) {
  uint32_t shift = (pad & 3U) << 2U;

  return (SYSCFG->EXTICR[pad >> 2U] >> shift) & 0xFU;
}

/**
 * @brief   Sets the SYSCFG port selector of an EXTI line.
 *
 * @param[in] pad       EXTI line number (0..15)
 * @param[in] idx       SYSCFG port code
 */
static void exti_set_source(iopadid_t pad, uint32_t idx) {
  uint32_t reg_idx = pad >> 2U;
  uint32_t shift = (pad & 3U) << 2U;

  SYSCFG->EXTICR[reg_idx] = (SYSCFG->EXTICR[reg_idx] & ~(0xFU << shift)) |
                            ((idx & 0xFU) << shift);
}

/**
 * @brief   Validates that a port/pad pair supports external interrupts.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 * @return              Validation status.
 */
static bool valid_exti_pad(ioportid_t port, iopadid_t pad) {

  if (pad >= PAL_IOPORTS_WIDTH) {
    return false;
  }
  if ((port == GPIOA) || (port == GPIOB) || (port == GPIOC) ||
      (port == GPIOD) || (port == GPIOE)) {
    return true;
  }
  if ((port == GPIOH) && (pad < 2U)) {
    return true;
  }
  return false;
}
#endif /* PAL_USE_WAIT || PAL_USE_CALLBACKS */

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   PAL driver initialization.
 *
 * @notapi
 */
void _pal_lld_init(void) {

#if PAL_USE_WAIT || PAL_USE_CALLBACKS
  unsigned i;

  GPIOA->IEN = 0U;
  GPIOB->IEN = 0U;
  GPIOC->IEN = 0U;
  GPIOD->IEN = 0U;
  GPIOE->IEN = 0U;
  GPIOH->IEN = 0U;
  GPIOA->IC  = PAL_WHOLE_PORT;
  GPIOB->IC  = PAL_WHOLE_PORT;
  GPIOC->IC  = PAL_WHOLE_PORT;
  GPIOD->IC  = PAL_WHOLE_PORT;
  GPIOE->IC  = PAL_WHOLE_PORT;
  GPIOH->IC  = PAL_WHOLE_PORT;
  pal_events_enabled = 0U;

  for (i = 0U; i < UM32_EXTI_NUM_LINES; i++) {
    _pal_init_event(i);
  }
#endif
}

/**
 * @brief   Pads mode setup.
 * @details Programs a pads group belonging to the same port with the
 *          specified mode, updating pulls, slew rate, input buffer, drive
 *          strength and alternate function before switching @p MODE.
 *
 * @param[in] port      port identifier
 * @param[in] mask      group mask
 * @param[in] mode      group mode
 *
 * @notapi
 */
void _pal_lld_setgroupmode(ioportid_t port,
                           ioportmask_t mask,
                           iomode_t mode) {
  uint32_t gmode, pupdr, sr, ds, af;
  uint32_t pull_clr, pull_set;
  uint32_t mode_msk, mode_val, ds_msk, ds_val;
  uint32_t afl_msk, afl_val, afh_msk, afh_val;
  uint32_t i, bit;
  bool valid;
  syssts_t sts;

  mask &= PAL_WHOLE_PORT;
  pupdr = mode & PAL_UM32_PUPDR_MASK;
  valid = ((mode & ~PAL_UM32_VALID_MASK) == 0U) &&
          (pupdr != PAL_UM32_PUPDR_MASK);
  chDbgCheck(valid);
  if (!valid || (mask == 0U)) {
    return;
  }

  gmode = (mode & PAL_UM32_MODE_MASK) >> 0U;
  sr    = (mode & PAL_UM32_SR_MASK) >> 4U;
  ds    = (mode & PAL_UM32_DS_MASK) >> 5U;
  af    = (mode & PAL_UM32_ALTERNATE_MASK) >> 7U;

  pull_clr = (mask << 16U) | mask;
  if (pupdr == PAL_UM32_PUPDR_PULLUP) {
    pull_set = (mask << 16U) | mask;
  }
  else if (pupdr == PAL_UM32_PUPDR_PULLDOWN) {
    pull_set = mask << 16U;
  }
  else {
    pull_set = 0U;
  }

  mode_msk = 0U;
  mode_val = 0U;
  ds_msk   = 0U;
  ds_val   = 0U;
  afl_msk  = 0U;
  afl_val  = 0U;
  afh_msk  = 0U;
  afh_val  = 0U;

  for (i = 0U; i < PAL_IOPORTS_WIDTH; i++) {
    bit = 1U << i;
    if ((mask & bit) != 0U) {
      uint32_t sh2 = i * 2U;

      mode_msk |= 3U << sh2;
      mode_val |= gmode << sh2;
      ds_msk   |= 3U << sh2;
      ds_val   |= ds << sh2;
      if (i < 8U) {
        uint32_t sh4 = i * 4U;

        afl_msk |= 0xFU << sh4;
        afl_val |= af << sh4;
      }
      else {
        uint32_t sh4 = (i - 8U) * 4U;

        afh_msk |= 0xFU << sh4;
        afh_val |= af << sh4;
      }
    }
  }

  sts = chSysGetStatusAndLockX();

  port->PULL = (port->PULL & ~pull_clr) | pull_set;
  if (sr != 0U) {
    port->SR |= mask;
  }
  else {
    port->SR &= ~mask;
  }
  if (gmode == 3U) {
    port->IM &= ~mask;
  }
  else {
    port->IM |= mask;
  }
  port->DS = (port->DS & ~ds_msk) | ds_val;
  if (afl_msk != 0U) {
    port->AFL = (port->AFL & ~afl_msk) | afl_val;
  }
  if (afh_msk != 0U) {
    port->AFH = (port->AFH & ~afh_msk) | afh_val;
  }
  port->MODE = (port->MODE & ~mode_msk) | mode_val;

  chSysRestoreStatusX(sts);
}

#if PAL_USE_WAIT || PAL_USE_CALLBACKS || defined(__DOXYGEN__)
/**
 * @brief   Pad event enable.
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
  uint32_t padmask, port_idx, prev_idx;
  ioeventmode_t edges;
  bool valid;

  edges = mode & PAL_EVENT_MODE_EDGES_MASK;
  valid = valid_exti_pad(port, pad) &&
          (edges != PAL_EVENT_MODE_DISABLED) &&
          ((mode & ~PAL_EVENT_MODE_EDGES_MASK) == 0U);
  chDbgCheck(valid);
  if (!valid) {
    return;
  }

  padmask  = 1U << pad;
  port_idx = UM32_PORT_INDEX(port);

  /* Mask any previous owner port before switching the SYSCFG mux.*/
  if ((pal_events_enabled & padmask) != 0U) {
    prev_idx = exti_get_source(pad);
    UM32_INDEX_PORT(prev_idx)->IEN &= ~padmask;
    UM32_INDEX_PORT(prev_idx)->IC   = padmask;
  }
  port->IEN &= ~padmask;

  exti_set_source(pad, port_idx);
  port->IS &= ~padmask;

  if (edges == PAL_EVENT_MODE_BOTH_EDGES) {
    port->IBE |= padmask;
  }
  else {
    port->IBE &= ~padmask;
    if (edges == PAL_EVENT_MODE_RISING_EDGE) {
      port->IEV |= padmask;
    }
    else {
      port->IEV &= ~padmask;
    }
  }

  port->IC = padmask;
  pal_events_enabled |= padmask;
  port->IEN |= padmask;
}

/**
 * @brief   Pad event disable.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 *
 * @notapi
 */
void _pal_lld_disablepadevent(ioportid_t port, iopadid_t pad) {
  uint32_t padmask;

  chDbgCheck(valid_exti_pad(port, pad));
  if (!valid_exti_pad(port, pad)) {
    return;
  }

  padmask = 1U << pad;
  if ((pal_events_enabled & padmask) != 0U) {
    chDbgAssert(exti_get_source(pad) == UM32_PORT_INDEX(port),
                "channel mapped on different port");
    port->IEN &= ~padmask;
    port->IC   = padmask;
    pal_events_enabled &= ~padmask;
    _pal_clear_event(pad);
  }
}

/**
 * @brief   Returns the enable state of a pad event.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 * @return              The pad event enable state.
 *
 * @notapi
 */
bool _pal_lld_ispadeventenabled(ioportid_t port, iopadid_t pad) {
  uint32_t padmask = 1U << pad;

  if (!valid_exti_pad(port, pad)) {
    return false;
  }
  return ((pal_events_enabled & padmask) != 0U) &&
         (exti_get_source(pad) == UM32_PORT_INDEX(port));
}

/**
 * @brief   Serves an EXTI vector group.
 *
 * @param[in] mask      bitmask of EXTI lines owned by the vector
 *
 * @notapi
 */
void _pal_lld_serve_interrupt(uint32_t mask) {
  uint32_t active = mask & pal_events_enabled;
  uint32_t pad = 0U;

  while (active != 0U) {
    if ((active & 1U) != 0U) {
      uint32_t bit = 1U << pad;
      GPIO_TypeDef *port = UM32_INDEX_PORT(exti_get_source(pad));

      if ((port->MIS & bit) != 0U) {
        port->IC = bit;
        _pal_isr_code(pad);
      }
    }
    active >>= 1U;
    pad++;
  }
}
#endif /* PAL_USE_WAIT || PAL_USE_CALLBACKS */

#endif /* HAL_USE_PAL */

/** @} */
