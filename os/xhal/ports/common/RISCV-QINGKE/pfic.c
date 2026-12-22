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
 * @file    RISCV-QINGKE/pfic.c
 * @brief   QingKe PFIC support code.
 *
 * @addtogroup RISCV_QINGKE_PFIC
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   First interrupt number that is not a core exception.
 */
#define PFIC_FIRST_IRQ                  12U

/**
 * @brief   Number of VTF channels.
 */
#define PFIC_VTF_CHANNELS               4U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local types.                                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

#if (RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE) || defined(__DOXYGEN__)
/**
 * @brief   Checks whether an interrupt is enabled in the PFIC.
 *
 * @param[in] n         the interrupt number
 * @return              The enable state.
 */
static inline bool pfic_is_enabled(uint32_t n) {

  return (bool)((QINGKE_PFIC(QINGKE_PFIC_ISR + ((n >> 5) * 4U)) &
                 (1U << (n & 31U))) != 0U);
}

/**
 * @brief   Checks whether a VTF channel is switched on.
 *
 * @param[in] channel   the VTF channel, 0..3
 * @return              The channel state.
 */
static inline bool pfic_vtf_is_on(uint32_t channel) {

  return (bool)((QINGKE_PFIC(QINGKE_PFIC_VTFADDRR + (channel * 4U)) &
                 1U) != 0U);
}

/**
 * @brief   Returns the interrupt number a VTF channel is routing.
 *
 * @param[in] channel   the VTF channel, 0..3
 * @return              The interrupt number.
 */
static inline uint32_t pfic_vtf_irq(uint32_t channel) {

  return (QINGKE_PFIC(QINGKE_PFIC_VTFIDR) >> (channel * 8U)) & 0xFFU;
}
#endif /* RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE */

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Sets the priority of an interrupt handler and enables it.
 * @note    The interrupt is served through the kernel interrupt entry, its
 *          handler is a regular one and the priority must be a kernel
 *          class priority.
 *
 * @param[in] n         the interrupt number
 * @param[in] prio      the interrupt priority level
 */
void pficEnableVector(uint32_t n, uint32_t prio) {

  chDbgCheck((n >= PFIC_FIRST_IRQ) && (n < (uint32_t)RISCV_NUM_INTERRUPTS) &&
             PORT_IRQ_IS_VALID_KERNEL_PRIORITY(prio));

  qingke_irq_set_priority(n, (uint8_t)PFIC_PRIORITY_MASK(prio));
  qingke_irq_force_clear(n);
  qingke_irq_enable(n);
}

/**
 * @brief   Disables an interrupt handler.
 *
 * @param[in] n         the interrupt number
 */
void pficDisableVector(uint32_t n) {

  chDbgCheck((n >= PFIC_FIRST_IRQ) && (n < (uint32_t)RISCV_NUM_INTERRUPTS));

  qingke_irq_disable(n);
  qingke_irq_force_clear(n);
  qingke_irq_set_priority(n, (uint8_t)RISCV_QINGKE_LOWEST_PRIORITY);
}

/**
 * @brief   Clears the pending request in the PFIC.
 * @note    A peripheral holding its request active can pend again.
 *          Acknowledge its flags as specified by the peripheral first.
 *
 * @param[in] n         the interrupt number
 */
void pficClearPending(uint32_t n) {

  chDbgCheck((n >= PFIC_FIRST_IRQ) && (n < (uint32_t)RISCV_NUM_INTERRUPTS));

  qingke_irq_force_clear(n);
}

/**
 * @brief   Sets a pending interrupt source.
 *
 * @param[in] n         the interrupt number
 */
void pficSetPending(uint32_t n) {

  chDbgCheck((n >= PFIC_FIRST_IRQ) && (n < (uint32_t)RISCV_NUM_INTERRUPTS));

  qingke_irq_force(n);
}

#if (RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE) || defined(__DOXYGEN__)
/**
 * @brief   Installs and enables a fast interrupt handler.
 * @details The interrupt is routed to its handler through a VTF channel and
 *          given a priority of the fast class in one operation: a fast
 *          priority without the routing, or the routing without a fast
 *          priority, are both invalid in the advanced kernel mode.
 * @note    Meant for initialization code, the interrupt must not be already
 *          enabled and the channel must be free.
 *
 * @param[in] channel   the VTF channel, 0..3
 * @param[in] n         the interrupt number
 * @param[in] prio      the interrupt priority level, a fast class one
 * @param[in] handler   handler declared with @p PORT_FAST_IRQ_HANDLER()
 */
void pficEnableFastVector(uint32_t channel, uint32_t n, uint32_t prio,
                          void (*handler)(void)) {

  chDbgCheck((channel < PFIC_VTF_CHANNELS) &&
             (n >= PFIC_FIRST_IRQ) && (n < (uint32_t)RISCV_NUM_INTERRUPTS) &&
             PORT_IRQ_IS_VALID_PRIORITY(prio) &&
             !PORT_IRQ_IS_VALID_KERNEL_PRIORITY(prio) &&
             (handler != NULL));
  chDbgAssert(!pfic_vtf_is_on(channel), "channel in use");
  chDbgAssert(!pfic_is_enabled(n), "interrupt enabled");

  qingke_irq_disable(n);
  qingke_irq_set_priority(n, (uint8_t)PFIC_PRIORITY_MASK(prio));
  qingke_irq_set_fast_vector(channel, n, handler);
  qingke_irq_force_clear(n);
  qingke_irq_enable(n);
}

/**
 * @brief   Disables a fast interrupt handler and frees its VTF channel.
 * @pre     The channel must be the one routing the interrupt.
 *
 * @param[in] channel   the VTF channel, 0..3
 * @param[in] n         the interrupt number
 */
void pficDisableFastVector(uint32_t channel, uint32_t n) {

  chDbgCheck((channel < PFIC_VTF_CHANNELS) &&
             (n >= PFIC_FIRST_IRQ) && (n < (uint32_t)RISCV_NUM_INTERRUPTS));
  chDbgAssert(pfic_vtf_is_on(channel) && (pfic_vtf_irq(channel) == n),
              "channel not routing this interrupt");

  qingke_irq_disable(n);
  qingke_irq_force_clear(n);
  qingke_irq_clear_fast_vector(channel);
  qingke_irq_set_priority(n, (uint8_t)RISCV_QINGKE_LOWEST_PRIORITY);
}
#endif /* RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE */

/** @} */
