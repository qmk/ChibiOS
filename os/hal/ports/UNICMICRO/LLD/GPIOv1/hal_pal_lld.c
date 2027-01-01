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
 * @brief   UM324xF Classic HAL PAL low level driver code.
 *
 * @addtogroup PAL
 * @{
 */

#include "hal.h"

#if HAL_USE_PAL || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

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

  um32_exti_reset_all();
  pal_events_enabled = 0U;

  for (i = 0U; i < UM32_EXTI_NUM_LINES; i++) {
    _pal_init_event(i);
  }
#endif
}

/**
 * @brief   Pads mode setup.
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
  bool valid;
  syssts_t sts;

  mask &= PAL_WHOLE_PORT;
  valid = um32_gpio_mode_is_valid(mode);
  osalDbgCheck(valid);
  if (!valid || (mask == 0U)) {
    return;
  }

  sts = osalSysGetStatusAndLockX();
  um32_gpio_apply_group_mode(port, mask, mode);
  osalSysRestoreStatusX(sts);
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
  uint32_t padmask;
  ioeventmode_t edges;
  bool valid;

  edges = mode & PAL_EVENT_MODE_EDGES_MASK;
  valid = um32_exti_valid_pad(port, pad) &&
          (edges != PAL_EVENT_MODE_DISABLED) &&
          ((mode & ~PAL_EVENT_MODE_EDGES_MASK) == 0U);
  osalDbgCheck(valid);
  if (!valid) {
    return;
  }

  padmask = 1U << pad;
  um32_exti_enable_pad(port,
                       pad,
                       edges == PAL_EVENT_MODE_BOTH_EDGES,
                       edges == PAL_EVENT_MODE_RISING_EDGE,
                       (pal_events_enabled & padmask) != 0U);
  pal_events_enabled |= padmask;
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

  osalDbgCheck(um32_exti_valid_pad(port, pad));
  if (!um32_exti_valid_pad(port, pad)) {
    return;
  }

  padmask = 1U << pad;
  if ((pal_events_enabled & padmask) != 0U) {
    bool owned = um32_exti_get_source(pad) == UM32_PORT_INDEX(port);

    osalDbgAssert(owned, "channel mapped on different port");
    if (!owned) {
      return;
    }
    port->IEN &= ~padmask;
    port->IC   = padmask;
    pal_events_enabled &= ~padmask;
  }
  _pal_clear_event(pad);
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

  if (!um32_exti_valid_pad(port, pad)) {
    return false;
  }
  return ((pal_events_enabled & padmask) != 0U) &&
         (um32_exti_get_source(pad) == UM32_PORT_INDEX(port));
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
      GPIO_TypeDef *port = UM32_INDEX_PORT(um32_exti_get_source(pad));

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
