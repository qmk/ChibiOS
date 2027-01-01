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
 * @file    common/LLD/um32_gpio.h
 * @brief   UM324xF GPIO and EXTI low-level helpers.
 *
 * @addtogroup PAL
 * @{
 */

#ifndef UM32_GPIO_H
#define UM32_GPIO_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    UM32-specific I/O mode flags
 * @{
 */
#define PAL_UM32_MODE_MASK              (3U << 0U)
#define PAL_UM32_MODE_INPUT             (0U << 0U)
#define PAL_UM32_MODE_OUTPUT            (1U << 0U)
#define PAL_UM32_MODE_ALTERNATE         (2U << 0U)
#define PAL_UM32_MODE_ANALOG            (3U << 0U)

#define PAL_UM32_PUPDR_MASK             (3U << 2U)
#define PAL_UM32_PUPDR_FLOATING         (0U << 2U)
#define PAL_UM32_PUPDR_PULLUP           (1U << 2U)
#define PAL_UM32_PUPDR_PULLDOWN         (2U << 2U)

#define PAL_UM32_SR_MASK                (1U << 4U)
#define PAL_UM32_SR_FAST                (0U << 4U)
#define PAL_UM32_SR_SLOW                (1U << 4U)

#define PAL_UM32_DS_MASK                (3U << 5U)
#define PAL_UM32_DS_2MA                 (0U << 5U)
#define PAL_UM32_DS_4MA                 (1U << 5U)
#define PAL_UM32_DS_8MA                 (2U << 5U)
#define PAL_UM32_DS_12MA                (3U << 5U)

#define PAL_UM32_ALTERNATE_MASK         (15U << 7U)
#define PAL_UM32_ALTERNATE(n)           (((uint32_t)(n) & 15U) << 7U)

#define PAL_UM32_VALID_MASK             0x07FFU
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @name    SYSCFG EXTI port index helpers
 * @{
 */
#define UM32_PORT_INDEX(port)                                               \
  ((((uint32_t)(port)) - GPIOA_BASE) >> 10U)

#define UM32_INDEX_PORT(idx)                                                \
  ((GPIO_TypeDef *)(GPIOA_BASE + (((uint32_t)(idx)) << 10U)))
/** @} */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

/*===========================================================================*/
/* Driver inline functions.                                                  */
/*===========================================================================*/

/**
 * @brief   Checks whether an encoded @p PAL_UM32_* mode word is valid.
 *
 * @param[in] mode      encoded pad mode
 * @return              Validation status.
 *
 * @notapi
 */
static inline bool um32_gpio_mode_is_valid(uint32_t mode) {
  uint32_t pupdr = mode & PAL_UM32_PUPDR_MASK;

  return ((mode & ~PAL_UM32_VALID_MASK) == 0U) &&
         (pupdr != PAL_UM32_PUPDR_MASK);
}

/**
 * @brief   Applies a @p PAL_UM32_* mode to a masked group of pads on one port.
 * @note    Must be invoked within a critical section.
 *
 * @param[in] port      GPIO port register block
 * @param[in] mask      16-bit pad mask
 * @param[in] mode      validated @p PAL_UM32_* mode word
 *
 * @notapi
 */
static inline void um32_gpio_apply_group_mode(GPIO_TypeDef *port,
                                              uint32_t mask,
                                              uint32_t mode) {
  uint32_t gmode, pupdr, sr, ds, af;
  uint32_t pull_clr, pull_set;
  uint32_t mode_msk, mode_val, ds_msk, ds_val;
  uint32_t afl_msk, afl_val, afh_msk, afh_val;
  uint32_t i, bit;

  pupdr = mode & PAL_UM32_PUPDR_MASK;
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

  for (i = 0U; i < 16U; i++) {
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
}

/**
 * @brief   Reads the SYSCFG port selector of an EXTI line.
 *
 * @param[in] pad       EXTI line number (0..15)
 * @return              The 4-bit SYSCFG port code.
 *
 * @notapi
 */
static inline uint32_t um32_exti_get_source(uint32_t pad) {
  uint32_t shift = (pad & 3U) << 2U;

  return (SYSCFG->EXTICR[pad >> 2U] >> shift) & 0xFU;
}

/**
 * @brief   Sets the SYSCFG port selector of an EXTI line.
 *
 * @param[in] pad       EXTI line number (0..15)
 * @param[in] idx       SYSCFG port code
 *
 * @notapi
 */
static inline void um32_exti_set_source(uint32_t pad, uint32_t idx) {
  uint32_t reg_idx = pad >> 2U;
  uint32_t shift = (pad & 3U) << 2U;

  SYSCFG->EXTICR[reg_idx] = (SYSCFG->EXTICR[reg_idx] & ~(0xFU << shift)) |
                            ((idx & 0xFU) << shift);
}

/**
 * @brief   Validates that a port/pad pair supports external interrupts.
 *
 * @param[in] port      GPIO port register block
 * @param[in] pad       pad number within the port
 * @return              Validation status.
 *
 * @notapi
 */
static inline bool um32_exti_valid_pad(const GPIO_TypeDef *port, uint32_t pad) {

  if (pad >= 16U) {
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

/**
 * @brief   Masks and clears all GPIO interrupt lines across ports A..E and H.
 *
 * @notapi
 */
static inline void um32_exti_reset_all(void) {

  GPIOA->IEN = 0U;
  GPIOB->IEN = 0U;
  GPIOC->IEN = 0U;
  GPIOD->IEN = 0U;
  GPIOE->IEN = 0U;
  GPIOH->IEN = 0U;
  GPIOA->IC  = 0xFFFFU;
  GPIOB->IC  = 0xFFFFU;
  GPIOC->IC  = 0xFFFFU;
  GPIOD->IC  = 0xFFFFU;
  GPIOE->IC  = 0xFFFFU;
  GPIOH->IC  = 0xFFFFU;
}

/**
 * @brief   Routes and unmasks an EXTI pad on the given GPIO port.
 *
 * @param[in] port          GPIO port register block
 * @param[in] pad           pad number (0..15)
 * @param[in] both_edges    @p true for dual-edge trigger
 * @param[in] rising_edge   @p true for rising edge when @p !both_edges
 * @param[in] was_enabled   @p true if the EXTI line had a previous owner
 *
 * @notapi
 */
static inline void um32_exti_enable_pad(GPIO_TypeDef *port,
                                        uint32_t pad,
                                        bool both_edges,
                                        bool rising_edge,
                                        bool was_enabled) {
  uint32_t padmask = 1U << pad;
  uint32_t port_idx = UM32_PORT_INDEX(port);

  if (was_enabled) {
    uint32_t prev_idx = um32_exti_get_source(pad);

    UM32_INDEX_PORT(prev_idx)->IEN &= ~padmask;
    UM32_INDEX_PORT(prev_idx)->IC   = padmask;
  }
  port->IEN &= ~padmask;

  um32_exti_set_source(pad, port_idx);
  port->IS &= ~padmask;

  if (both_edges) {
    port->IBE |= padmask;
  }
  else {
    port->IBE &= ~padmask;
    if (rising_edge) {
      port->IEV |= padmask;
    }
    else {
      port->IEV &= ~padmask;
    }
  }

  port->IC   = padmask;
  port->IEN |= padmask;
}

#endif /* UM32_GPIO_H */

/** @} */
