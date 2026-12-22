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
 * @file    GPIOv2/hal_pal_lld.h
 * @brief   WCH PAL low level driver header.
 * @details GPIO ports of 24 pads, as on the CH32X035: four configuration
 *          bits per pad in three registers, pads 0-15 set and cleared
 *          through BSHR, pads 16-23 through BSXR. There is no open drain
 *          output and one output speed. The alternate functions are routed
 *          to the pads by the remapping fields of the AFIO block, not
 *          selected per pad: that is a board matter.
 *
 * @addtogroup PAL
 * @{
 */

#ifndef HAL_PAL_LLD_H
#define HAL_PAL_LLD_H

#if HAL_USE_PAL || defined(__DOXYGEN__)

/*===========================================================================*/
/* Unsupported modes and specific modes                                      */
/*===========================================================================*/

/* Specifies palInit() without parameter, required until all platforms will
   be updated to the new style.*/
#define PAL_NEW_INIT

/* The open drain output is not implemented by the GPIO, the mode is left
   undefined so that its use is an error.*/
#undef PAL_MODE_RESET
#undef PAL_MODE_UNCONNECTED
#undef PAL_MODE_INPUT
#undef PAL_MODE_INPUT_PULLUP
#undef PAL_MODE_INPUT_PULLDOWN
#undef PAL_MODE_INPUT_ANALOG
#undef PAL_MODE_OUTPUT_PUSHPULL
#undef PAL_MODE_OUTPUT_OPENDRAIN

/**
 * @name    CH32-specific I/O mode flags
 * @{
 */
#define PAL_CH32_MODE_MASK              (3U << 0U)
#define PAL_CH32_MODE_INPUT             (0U << 0U)
#define PAL_CH32_MODE_OUTPUT            (1U << 0U)
#define PAL_CH32_MODE_ALTERNATE         (2U << 0U)
#define PAL_CH32_MODE_ANALOG            (3U << 0U)

/* The pull-down resistor is only implemented on some pads, PA0-PA15 and
   PC16-PC17 on the CH32X035: a pull-down request leaves the other pads
   unchanged.*/
#define PAL_CH32_PUPDR_MASK             (3U << 5U)
#define PAL_CH32_PUPDR_FLOATING         (0U << 5U)
#define PAL_CH32_PUPDR_PULLUP           (1U << 5U)
#define PAL_CH32_PUPDR_PULLDOWN         (2U << 5U)

/**
 * @brief   Alternate function output, push-pull.
 * @note    The I2C pads are switched to open drain by the peripheral.
 */
#define PAL_MODE_ALTERNATE_PUSHPULL     PAL_CH32_MODE_ALTERNATE

/**
 * @brief   Alternate function input.
 * @details Inputs of an alternate function are pads in input mode, a pull
 *          resistor can be added by combining this mode with
 *          @p PAL_CH32_PUPDR_PULLUP or @p PAL_CH32_PUPDR_PULLDOWN.
 */
#define PAL_MODE_ALTERNATE_INPUT        PAL_CH32_MODE_INPUT
/** @} */

/**
 * @name    Standard I/O mode flags
 * @{
 */
/**
 * @brief   Implemented as input.
 */
#define PAL_MODE_RESET                  PAL_CH32_MODE_INPUT

/**
 * @brief   Implemented as input with pull-up.
 */
#define PAL_MODE_UNCONNECTED            PAL_MODE_INPUT_PULLUP

/**
 * @brief   Regular input high-Z pad.
 */
#define PAL_MODE_INPUT                  PAL_CH32_MODE_INPUT

/**
 * @brief   Input pad with weak pull up resistor.
 */
#define PAL_MODE_INPUT_PULLUP           (PAL_CH32_MODE_INPUT |              \
                                         PAL_CH32_PUPDR_PULLUP)

/**
 * @brief   Input pad with weak pull down resistor.
 * @note    On CH32X035 only PA0..PA15 and PC16..PC17 implement this
 *          resistor. The driver leaves other pads unchanged.
 */
#define PAL_MODE_INPUT_PULLDOWN         (PAL_CH32_MODE_INPUT |              \
                                         PAL_CH32_PUPDR_PULLDOWN)

/**
 * @brief   Analog input mode.
 */
#define PAL_MODE_INPUT_ANALOG           PAL_CH32_MODE_ANALOG

/**
 * @brief   Push-pull output pad.
 */
#define PAL_MODE_OUTPUT_PUSHPULL        PAL_CH32_MODE_OUTPUT
/** @} */

/*===========================================================================*/
/* I/O Ports Types and constants.                                            */
/*===========================================================================*/

/**
 * @name    Port related definitions
 * @{
 */
/**
 * @brief   Width, in bits, of an I/O port.
 */
#define PAL_IOPORTS_WIDTH 24

/**
 * @brief   Whole port mask.
 * @details This macro specifies all the valid bits into a port.
 */
#define PAL_WHOLE_PORT ((ioportmask_t)0xFFFFFF)
/** @} */

/**
 * @name    Line handling macros
 * @{
 */
/**
 * @brief   Forms a line identifier.
 * @details A port/pad pair are encoded into an @p ioline_t type. The pad
 *          number is placed in the least significant bits of the GPIO
 *          address, which are guaranteed to be zero.
 */
#define PAL_LINE(port, pad)                                                 \
  ((ioline_t)((uint32_t)(port)) | ((uint32_t)(pad)))

/**
 * @brief   Decodes a port identifier from a line identifier.
 */
#define PAL_PORT(line)                                                      \
  ((GPIO_TypeDef *)(((uint32_t)(line)) & 0xFFFFFFE0U))

/**
 * @brief   Decodes a pad identifier from a line identifier.
 */
#define PAL_PAD(line)                                                       \
  ((uint32_t)((uint32_t)(line) & 0x0000001FU))

/**
 * @brief   Value identifying an invalid line.
 */
#define PAL_NOLINE                      0U
/** @} */

/**
 * @brief   Type of digital I/O port sized unsigned integer.
 */
typedef uint32_t ioportmask_t;

/**
 * @brief   Type of digital I/O modes.
 */
typedef uint32_t iomode_t;

/**
 * @brief   Type of an I/O line.
 */
typedef uint32_t ioline_t;

/**
 * @brief   Type of an event mode.
 */
typedef uint32_t ioeventmode_t;

/**
 * @brief   Type of a port Identifier.
 * @details This type can be a scalar or some kind of pointer, do not make
 *          any assumption about it, use the provided macros when populating
 *          variables of this type.
 */
typedef GPIO_TypeDef * ioportid_t;

/**
 * @brief   Type of an pad identifier.
 */
typedef uint32_t iopadid_t;

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if (PAL_USE_CALLBACKS == TRUE) || (PAL_USE_WAIT == TRUE)
#error "PAL events are not implemented by this driver"
#endif

/*===========================================================================*/
/* I/O Ports Identifiers.                                                    */
/*===========================================================================*/

/**
 * @brief   GPIO port A identifier.
 */
#if CH32_HAS_GPIOA || defined(__DOXYGEN__)
#define IOPORT1         GPIOA
#endif

/**
 * @brief   GPIO port B identifier.
 */
#if CH32_HAS_GPIOB || defined(__DOXYGEN__)
#define IOPORT2         GPIOB
#endif

/**
 * @brief   GPIO port C identifier.
 */
#if CH32_HAS_GPIOC || defined(__DOXYGEN__)
#define IOPORT3         GPIOC
#endif

/*===========================================================================*/
/* Implementation.                                                           */
/*===========================================================================*/

/**
 * @brief   GPIO ports subsystem initialization.
 *
 * @notapi
 */
#define pal_lld_init() _pal_lld_init()

/**
 * @brief   Reads an I/O port.
 * @details This function is implemented by reading the GPIO INDR register,
 *          the implementation has no side effects.
 *
 * @param[in] port      port identifier
 * @return              The port bits.
 *
 * @notapi
 */
#define pal_lld_readport(port) ((ioportmask_t)((port)->INDR))

/**
 * @brief   Reads the output latch.
 * @details This function is implemented by reading the GPIO OUTDR register,
 *          the implementation has no side effects.
 *
 * @param[in] port      port identifier
 * @return              The latched logical states.
 *
 * @notapi
 */
#define pal_lld_readlatch(port) ((ioportmask_t)((port)->OUTDR))

/**
 * @brief   Writes on a I/O port.
 * @details This function is implemented by writing the GPIO OUTDR register,
 *          the implementation has no side effects.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be written on the specified port
 *
 * @notapi
 */
#define pal_lld_writeport(port, bits)                                       \
  ((port)->OUTDR = (uint32_t)(bits) & 0xFFFFFFU)

/**
 * @brief   Sets a bits mask on a I/O port.
 * @details This function is implemented by writing the GPIO BSHR register
 *          for pads 0-15 and the BSXR register for pads 16-23, a register
 *          is written only if it has bits to set.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be ORed on the specified port
 *
 * @notapi
 */
#define pal_lld_setport(port, bits) __pal_lld_setport(port, bits)

/**
 * @brief   Clears a bits mask on a I/O port.
 * @details This function is implemented by writing the GPIO BCR register,
 *          which covers the 24 pads, the implementation has no side
 *          effects.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be cleared on the specified port
 *
 * @notapi
 */
#define pal_lld_clearport(port, bits)                                       \
  ((port)->BCR = (uint32_t)(bits) & 0xFFFFFFU)

/**
 * @brief   Writes a group of bits.
 * @details This function is implemented by writing the bits to be set and
 *          those to be cleared in one access, BSHR for pads 0-15 and BSXR
 *          for pads 16-23: the operation is atomic for a group that lies
 *          within one of the two ranges. A group across pad 15 and pad 16
 *          is written in two accesses.
 *
 * @param[in] port      port identifier
 * @param[in] mask      group mask
 * @param[in] offset    the group bit offset within the port
 * @param[in] bits      bits to be written. Values exceeding the group
 *                      width are masked.
 *
 * @notapi
 */
#define pal_lld_writegroup(port, mask, offset, bits)                        \
  __pal_lld_writegroup(port, (uint32_t)(mask) << (offset),                  \
                       (uint32_t)(bits) << (offset))

/**
 * @brief   Toggles a bits mask on a I/O port.
 * @details The output latch is read once and the new state of the bits is
 *          written through the set/reset registers: the other bits of the
 *          port are not written, a concurrent change of those is not
 *          undone.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be XORed on the specified port
 *
 * @notapi
 */
#define pal_lld_toggleport(port, bits) __pal_lld_toggleport(port, bits)

/**
 * @brief   Pads group mode setup.
 * @details This function programs a pads group belonging to the same port
 *          with the specified mode.
 *
 * @param[in] port      port identifier
 * @param[in] mask      group mask
 * @param[in] offset    group bit offset within the port
 * @param[in] mode      group mode
 *
 * @notapi
 */
#define pal_lld_setgroupmode(port, mask, offset, mode)                      \
  _pal_lld_setgroupmode(port, (mask) << (offset), mode)

/**
 * @brief   Writes a logical state on an output pad.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 * @param[in] bit       logical value, the value must be @p PAL_LOW or
 *                      @p PAL_HIGH
 *
 * @notapi
 */
#define pal_lld_writepad(port, pad, bit) pal_lld_writegroup(port, 1, pad, bit)

#ifdef __cplusplus
extern "C" {
#endif
  void _pal_lld_init(void);
  void _pal_lld_writecfghr(ioportid_t port, uint32_t cfghr);
  void _pal_lld_setgroupmode(ioportid_t port,
                             ioportmask_t mask,
                             iomode_t mode);
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Driver inline functions.                                                  */
/*===========================================================================*/

/**
 * @brief   Sets a bits mask on a I/O port.
 * @note    A function, the arguments are used more than once.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be ORed on the specified port
 *
 * @notapi
 */
static inline void __pal_lld_setport(ioportid_t port, ioportmask_t bits) {

  if (((uint32_t)bits & 0xFFFFU) != 0U) {
    port->BSHR = (uint32_t)bits & 0xFFFFU;
  }
  if (((uint32_t)bits & 0xFF0000U) != 0U) {
    port->BSXR = ((uint32_t)bits >> 16U) & 0xFFU;
  }
}

/**
 * @brief   Writes the bits of a mask on a I/O port.
 * @details The bits of @p mask are set or cleared as the corresponding
 *          bits of @p bits. Each set/reset register is written only if the
 *          mask has bits in its range.
 *
 * @param[in] port      port identifier
 * @param[in] mask      bits to be written
 * @param[in] bits      new state of the bits, bits outside of the mask are
 *                      ignored
 *
 * @notapi
 */
static inline void __pal_lld_writegroup(ioportid_t port,
                                        uint32_t mask,
                                        uint32_t bits) {
  uint32_t set, clr;

  set = bits & mask;
  clr = ~bits & mask;
  if ((mask & 0xFFFFU) != 0U) {
    port->BSHR = ((clr & 0xFFFFU) << 16U) | (set & 0xFFFFU);
  }
  if ((mask & 0xFF0000U) != 0U) {
    port->BSXR = (clr & 0xFF0000U) | ((set >> 16U) & 0xFFU);
  }
}

/**
 * @brief   Toggles a bits mask on a I/O port.
 * @note    A function, the arguments are used more than once.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be XORed on the specified port
 *
 * @notapi
 */
static inline void __pal_lld_toggleport(ioportid_t port, ioportmask_t bits) {

  __pal_lld_writegroup(port, (uint32_t)bits & 0xFFFFFFU, ~port->OUTDR);
}

#endif /* HAL_USE_PAL */

#endif /* HAL_PAL_LLD_H */

/** @} */
