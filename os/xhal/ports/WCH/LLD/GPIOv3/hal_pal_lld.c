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
 * @file    GPIOv3/hal_pal_lld.c
 * @brief   CH5xx port and pad low level driver.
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

#if PAL_USE_CALLBACKS || PAL_USE_WAIT || defined(__DOXYGEN__)
/**
 * @brief   Event records for the implemented GPIO interrupt banks.
 */
palevent_t _pal_events[PAL_CH5_EVENT_COUNT];
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

#if PAL_USE_CALLBACKS || PAL_USE_WAIT || defined(__DOXYGEN__)
/**
 * @brief   Lines configured for both edges, one word per port.
 */
static uint16_t both_edges[PAL_CH5_EVENT_COUNT / 16U];
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

#if PAL_USE_CALLBACKS || PAL_USE_WAIT || defined(__DOXYGEN__)
/**
 * @brief   Returns the interrupt registers block of a port.
 *
 * @param[in] port      port identifier
 * @return              Pointer to the interrupt registers block.
 */
static CH5_GPIOIRQ_TypeDef *gpio_irq(ioportid_t port) {

#if defined(CH5_GPIOB_MASK)
  return port == GPIOA ? GPIOA_IRQ : GPIOB_IRQ;
#else
  (void)port;
  return GPIOA_IRQ;
#endif
}

/**
 * @brief   Arms both-edges lines for the level opposite to the sampled one.
 * @details The CH592F can read EDGE_TYPE back as zero after a write. For
 *          those lines select the polarity opposite to the sampled level.
 * @note    Transitions faster than the interrupt can be serviced may
 *          coalesce.
 * @note    The flags must be cleared before calling this function, not
 *          after it. If a pad changes after it is sampled then writing the
 *          polarity sets its flag, clearing that loses the next edge.
 *
 * @param[in] port      port identifier
 * @param[in] flags     interrupt line bits to be armed
 */
static void arm_opposite(ioportid_t port, uint32_t flags) {
#if defined(CH5_GPIOB_MASK)
  uint32_t pads = flags;

#if !defined(CH5_GPIOB_IRQ_MASK)
  if (port == GPIOB) {
    /* Interrupt bits 8 and 9 are PB22 and PB23. */
    pads = (flags & ~0x300U) | ((flags & 0x300U) << 14);
  }
#endif
  __pal_lld_writegroup(port, pads, ~port->PIN);
#else
  __pal_lld_writegroup(port, flags, ~port->PIN);
#endif
}
#endif

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   PAL driver initialization.
 * @details Disables all the GPIO interrupt lines and initializes the event
 *          records.
 *
 * @notapi
 */
void _pal_lld_init(void) {

#if PAL_USE_CALLBACKS || PAL_USE_WAIT
  unsigned i;

  GPIOA_IRQ->EN = 0U;
  both_edges[0] = 0U;
#if defined(CH5_GPIOB_MASK)
  GPIOB_IRQ->EN = 0U;
  both_edges[1] = 0U;
#endif
  for (i = 0U; i < PAL_CH5_EVENT_COUNT; i++) {
    _pal_init_event(i);
  }
#endif
}

/**
 * @brief   Pads mode setup.
 * @details This function programs a pads group belonging to the same port
 *          with the specified mode, without changing the output latch.
 * @note    The pull-down bit selects drive strength in output mode.
 * @note    Unsupported modes fail the parameter check, with checks
 *          disabled they are ignored and the pads are left unchanged.
 *
 * @param[in] port      port identifier
 * @param[in] mask      group mask
 * @param[in] mode      group mode
 *
 * @notapi
 */
void _pal_lld_setgroupmode(ioportid_t port, ioportmask_t mask,
                           iomode_t mode) {
  bool output, valid;
  syssts_t sts;

  mask &= PAL_CH5_PAD_MASK(port);
  output = (mode == PAL_MODE_OUTPUT_PUSHPULL) ||
           (mode == PAL_CH5_OUTPUT_HIGH_DRIVE);
  valid = output || (mode == PAL_MODE_RESET) ||
          (mode == PAL_MODE_UNCONNECTED) || (mode == PAL_MODE_INPUT) ||
          (mode == PAL_MODE_INPUT_PULLUP) ||
          (mode == PAL_MODE_INPUT_PULLDOWN);
  chDbgCheck(valid);
  if (!valid) {
    return;
  }

  sts = chSysGetStatusAndLockX();
  if (!output) {
    port->DIR &= ~mask;
  }
  port->PU &= ~mask;
  port->PD_DRV &= ~mask;
  if ((mode == PAL_MODE_INPUT_PULLUP) || (mode == PAL_MODE_UNCONNECTED)) {
    port->PU |= mask;
  }
  if ((mode == PAL_MODE_INPUT_PULLDOWN) ||
      (mode == PAL_CH5_OUTPUT_HIGH_DRIVE)) {
    port->PD_DRV |= mask;
  }
  if (output) {
    port->DIR |= mask;
  }
  chSysRestoreStatusX(sts);
}

#if PAL_USE_CALLBACKS || PAL_USE_WAIT || defined(__DOXYGEN__)

/**
 * @brief   Pad event enable.
 * @details Configures GPIO polarity and edge detection for an input.
 * @note    Interrupt polarity shares the pad output latch.
 * @note    Unsupported modes fail the parameter check, with checks
 *          disabled they are ignored and the pad event is left unchanged.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 * @param[in] mode      pad event mode
 *
 * @notapi
 */
void _pal_lld_enablepadevent(ioportid_t port, iopadid_t pad,
                            ioeventmode_t mode) {
  CH5_GPIOIRQ_TypeDef *irq = gpio_irq(port);
  uint32_t index = __pal_lld_event(port, pad);
  unsigned bank = index >> 4;
  uint32_t bit = 1U << (index & 15U);
  bool valid;

  valid = (mode == PAL_EVENT_MODE_RISING_EDGE) ||
          (mode == PAL_EVENT_MODE_FALLING_EDGE) ||
          (mode == PAL_EVENT_MODE_BOTH_EDGES) ||
          (mode == PAL_CH5_EVENT_LEVEL_LOW) ||
          (mode == PAL_CH5_EVENT_LEVEL_HIGH);
  chDbgCheck(valid);
  if (!valid) {
    return;
  }
  chDbgAssert((port->DIR & (1U << pad)) == 0U, "not an input");
  irq->EN &= ~bit;
  if ((mode & PAL_EVENT_MODE_EDGES_MASK) != 0U) {
    irq->MODE |= bit;
  }
  else {
    irq->MODE &= ~bit;
  }
  if (mode == PAL_EVENT_MODE_BOTH_EDGES) {
    both_edges[bank] |= bit;
#if CH5_GPIO_SOFT_EDGES == FALSE
    irq->EDGE_TYPE |= bit;
#endif
  }
  else {
    both_edges[bank] &= ~bit;
#if CH5_GPIO_SOFT_EDGES == FALSE
    irq->EDGE_TYPE &= ~bit;
#endif
    if ((mode == PAL_EVENT_MODE_RISING_EDGE) ||
        (mode == PAL_CH5_EVENT_LEVEL_HIGH)) {
      pal_lld_setport(port, 1U << pad);
    }
    else {
      port->CLR = 1U << pad;
    }
  }
  irq->IF = bit;
#if CH5_GPIO_SOFT_EDGES == TRUE
  /* CH582 and CH585 have no EDGE_TYPE register. Arm the opposite polarity
     on each service instead of touching the reserved offsets.*/
  if (mode == PAL_EVENT_MODE_BOTH_EDGES) {
#else
  if ((mode == PAL_EVENT_MODE_BOTH_EDGES) &&
      ((irq->EDGE_TYPE & bit) == 0U)) {
#endif
    arm_opposite(port, bit);
  }
  irq->EN |= bit;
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
  CH5_GPIOIRQ_TypeDef *irq = gpio_irq(port);
  uint32_t index = __pal_lld_event(port, pad);
  uint32_t bit = 1U << (index & 15U);

  irq->EN &= ~bit;
  both_edges[index >> 4] &= ~bit;
  irq->IF = bit;
  _pal_clear_event(index);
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
  uint32_t bit = 1U << (__pal_lld_event(port, pad) & 15U);

  return (gpio_irq(port)->EN & bit) != 0U;
}

/**
 * @brief   Serves a GPIO port interrupt.
 * @details Dispatches active lines, masking level sources until rearmed.
 *
 * @param[in] port      port identifier
 *
 * @notapi
 */
void _pal_lld_serve_interrupt(ioportid_t port) {
  CH5_GPIOIRQ_TypeDef *irq = gpio_irq(port);
#if defined(CH5_GPIOB_MASK)
  unsigned index = port == GPIOA ? 0U : 16U;
#else
  unsigned index = 0U;
#endif
  uint32_t pending = irq->IF & irq->EN;
#if CH5_GPIO_SOFT_EDGES == TRUE
  uint32_t rearm = pending & both_edges[index >> 4];
#else
  uint32_t rearm = pending & both_edges[index >> 4] & ~irq->EDGE_TYPE;
#endif

  irq->EN &= ~(pending & ~irq->MODE);
  irq->IF = pending;
  if (rearm != 0U) {
    arm_opposite(port, rearm);
  }
  while (pending != 0U) {
    if ((pending & 1U) != 0U) {
      _pal_isr_code(index);
    }
    pending >>= 1;
    index++;
  }
}
#endif /* PAL_USE_CALLBACKS || PAL_USE_WAIT */

#endif /* HAL_USE_PAL */

/** @} */
