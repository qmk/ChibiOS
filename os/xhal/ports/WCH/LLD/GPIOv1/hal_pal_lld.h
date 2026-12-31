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
 * @file    GPIOv1/hal_pal_lld.h
 * @brief   WCH PAL low level driver header.
 * @details The GPIO block has the mode registers of the STM32F1 one, with
 *          four configuration bits per pad.
 *          Where @p CH32_GPIO_HAS_AFR is @p TRUE there is in addition a four
 *          bits alternate function selector per pad, which is located in the
 *          AFIO block. On the other devices the remapping fields of the AFIO
 *          block move whole peripherals: that is a board matter, see
 *          @p PCFR1 and @p PCFR2.
 *          The pad events use the EXTI lines 0 to 15. A line serves the pads
 *          of the same number of all the ports, one port at a time.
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

#define PAL_CH32_OTYPE_MASK             (1U << 2U)
#define PAL_CH32_OTYPE_PUSHPULL         (0U << 2U)
#define PAL_CH32_OTYPE_OPENDRAIN        (1U << 2U)

/* The values are those of the MODE field of the pad configuration, zero
   selects the highest speed.*/
#define PAL_CH32_OSPEED_MASK            (3U << 3U)
#define PAL_CH32_OSPEED_HIGHEST         (0U << 3U)
#define PAL_CH32_OSPEED_MID             (1U << 3U)
#define PAL_CH32_OSPEED_LOWEST          (2U << 3U)

#define PAL_CH32_PUPDR_MASK             (3U << 5U)
#define PAL_CH32_PUPDR_FLOATING         (0U << 5U)
#define PAL_CH32_PUPDR_PULLUP           (1U << 5U)
#define PAL_CH32_PUPDR_PULLDOWN         (2U << 5U)

#if (CH32_GPIO_HAS_AFR == TRUE) || defined(__DOXYGEN__)
#define PAL_CH32_ALTERNATE_MASK         (15U << 7U)
#define PAL_CH32_ALTERNATE(n)           ((n) << 7U)

/**
 * @brief   Alternate function output, push-pull.
 *
 * @param[in] n         alternate function selector, 0..7
 */
#define PAL_MODE_ALTERNATE(n)           (PAL_CH32_MODE_ALTERNATE |          \
                                         PAL_CH32_OTYPE_PUSHPULL |          \
                                         PAL_CH32_ALTERNATE(n))

/**
 * @brief   Alternate function output, open drain.
 *
 * @param[in] n         alternate function selector, 0..7
 */
#define PAL_MODE_ALTERNATE_OPENDRAIN(n) (PAL_CH32_MODE_ALTERNATE |          \
                                         PAL_CH32_OTYPE_OPENDRAIN |         \
                                         PAL_CH32_ALTERNATE(n))

/**
 * @brief   Alternate function input.
 * @details Inputs of an alternate function are pads in input mode with the
 *          function selected, a pull resistor can be added by combining
 *          this mode with @p PAL_CH32_PUPDR_PULLUP or
 *          @p PAL_CH32_PUPDR_PULLDOWN.
 *
 * @param[in] n         alternate function selector, 0..7
 */
#define PAL_MODE_ALTERNATE_INPUT(n)     (PAL_CH32_MODE_INPUT |              \
                                         PAL_CH32_ALTERNATE(n))

#else /* CH32_GPIO_HAS_AFR != TRUE */
/**
 * @brief   Alternate function output, push-pull.
 */
#define PAL_MODE_ALTERNATE_PUSHPULL     (PAL_CH32_MODE_ALTERNATE |          \
                                         PAL_CH32_OTYPE_PUSHPULL)

/**
 * @brief   Alternate function output, open drain.
 */
#define PAL_MODE_ALTERNATE_OPENDRAIN    (PAL_CH32_MODE_ALTERNATE |          \
                                         PAL_CH32_OTYPE_OPENDRAIN)

/**
 * @brief   Alternate function input.
 * @details Inputs of an alternate function are pads in input mode, a pull
 *          resistor can be added by combining this mode with
 *          @p PAL_CH32_PUPDR_PULLUP or @p PAL_CH32_PUPDR_PULLDOWN.
 */
#define PAL_MODE_ALTERNATE_INPUT        PAL_CH32_MODE_INPUT
#endif /* CH32_GPIO_HAS_AFR != TRUE */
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
#define PAL_MODE_OUTPUT_PUSHPULL        (PAL_CH32_MODE_OUTPUT |             \
                                         PAL_CH32_OTYPE_PUSHPULL)

/**
 * @brief   Open-drain output pad.
 */
#define PAL_MODE_OUTPUT_OPENDRAIN       (PAL_CH32_MODE_OUTPUT |             \
                                         PAL_CH32_OTYPE_OPENDRAIN)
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
#define PAL_IOPORTS_WIDTH 16

/**
 * @brief   Whole port mask.
 * @details This macro specifies all the valid bits into a port.
 */
#define PAL_WHOLE_PORT ((ioportmask_t)0xFFFF)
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
  ((GPIO_TypeDef *)(((uint32_t)(line)) & 0xFFFFFFF0U))

/**
 * @brief   Decodes a pad identifier from a line identifier.
 */
#define PAL_PAD(line)                                                       \
  ((uint32_t)((uint32_t)(line) & 0x0000000FU))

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

#if !defined(CH32_GPIO_HAS_AFR)
#error "CH32_GPIO_HAS_AFR not defined in registry"
#endif

#if ((PAL_USE_CALLBACKS == TRUE) || (PAL_USE_WAIT == TRUE)) &&              \
    !defined(CH32_EXTI0_HANDLER)
#error "PAL events are not supported on this device"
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

/**
 * @brief   GPIO port D identifier.
 */
#if CH32_HAS_GPIOD || defined(__DOXYGEN__)
#define IOPORT4         GPIOD
#endif

/**
 * @brief   GPIO port E identifier.
 */
#if CH32_HAS_GPIOE || defined(__DOXYGEN__)
#define IOPORT5         GPIOE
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
#define pal_lld_writeport(port, bits) ((port)->OUTDR = (uint32_t)(bits))

/**
 * @brief   Sets a bits mask on a I/O port.
 * @details This function is implemented by writing the GPIO BSHR register,
 *          the implementation has no side effects.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be ORed on the specified port
 *
 * @notapi
 */
#define pal_lld_setport(port, bits)                                         \
  ((port)->BSHR = (uint32_t)(bits) & 0xFFFFU)

/**
 * @brief   Clears a bits mask on a I/O port.
 * @details This function is implemented by writing the GPIO BCR register,
 *          the implementation has no side effects.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be cleared on the specified port
 *
 * @notapi
 */
#define pal_lld_clearport(port, bits)                                       \
  ((port)->BCR = (uint32_t)(bits) & 0xFFFFU)

/**
 * @brief   Writes a group of bits.
 * @details This function is implemented by writing the GPIO BSHR register
 *          with the bits to be set and those to be cleared in one access,
 *          which the device has been verified to honour: the operation is
 *          atomic.
 *
 * @param[in] port      port identifier
 * @param[in] mask      group mask
 * @param[in] offset    the group bit offset within the port
 * @param[in] bits      bits to be written. Values exceeding the group
 *                      width are masked.
 *
 * @notapi
 */
#define pal_lld_writegroup(port, mask, offset, bits) {                      \
  uint32_t w = ((~(uint32_t)(bits) & (uint32_t)(mask)) << (16U + (offset))) | \
               ((uint32_t)(bits) & (uint32_t)(mask)) << (offset);           \
  (port)->BSHR = w;                                                         \
}

/**
 * @brief   Toggles a bits mask on a I/O port.
 * @details The output latch is read once and the new state of the bits is
 *          written through the GPIO BSHR register: the other bits of the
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
  _pal_lld_setgroupmode(port, (uint32_t)(mask) << (offset), mode)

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

#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE) ||                \
    defined(__DOXYGEN__)
/**
 * @brief   Returns a PAL event structure associated to a pad.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 *
 * @notapi
 */
#define pal_lld_get_pad_event(port, pad)                                    \
  ((void)(port), &_pal_events[(pad) & 15U])

/**
 * @brief   Returns a PAL event structure associated to a line.
 *
 * @param[in] line      line identifier
 *
 * @notapi
 */
#define pal_lld_get_line_event(line) (&_pal_events[PAL_PAD(line)])

/**
 * @brief   Pad event enable.
 * @note    The pad is not configured here, its mode must be an input one.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 * @param[in] mode      pad event mode
 *
 * @notapi
 */
#define pal_lld_enablepadevent(port, pad, mode)                             \
  _pal_lld_enablepadevent(port, pad, mode)

/**
 * @brief   Pad event disable.
 * @details This function disables previously programmed event callbacks.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 *
 * @notapi
 */
#define pal_lld_disablepadevent(port, pad)                                  \
  _pal_lld_disablepadevent(port, pad)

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
#define pal_lld_ispadeventenabled(port, pad)                                \
  _pal_lld_ispadeventenabled(port, pad)
#endif

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if ((PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE)) &&              \
    !defined(__DOXYGEN__)
extern palevent_t _pal_events[16];
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void _pal_lld_init(void);
  void _pal_lld_setgroupmode(ioportid_t port,
                             ioportmask_t mask,
                             iomode_t mode);
#if (PAL_USE_WAIT == TRUE) || (PAL_USE_CALLBACKS == TRUE)
  void _pal_lld_enablepadevent(ioportid_t port,
                               iopadid_t pad,
                               ioeventmode_t mode);
  void _pal_lld_disablepadevent(ioportid_t port, iopadid_t pad);
  bool _pal_lld_ispadeventenabled(ioportid_t port, iopadid_t pad);
  void _pal_lld_serve_interrupt(uint32_t lines);
#endif
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Driver inline functions.                                                  */
/*===========================================================================*/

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
  uint32_t mask, odr;

  mask = (uint32_t)bits & 0xFFFFU;
  odr  = port->OUTDR & mask;
  port->BSHR = (odr << 16U) | (~odr & mask);
}

#endif /* HAL_USE_PAL */

#endif /* HAL_PAL_LLD_H */

/** @} */
