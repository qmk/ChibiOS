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
 * @brief   UM324xF PAL low level driver header.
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
/* UM324xF GPIO ports have no hardware open-drain output stage.*/
#undef PAL_MODE_OUTPUT_OPENDRAIN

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

/**
 * @brief   Alternate function.
 *
 * @param[in] n         alternate function selector (0..15)
 */
#define PAL_MODE_ALTERNATE(n)           (PAL_UM32_MODE_ALTERNATE |          \
                                         PAL_UM32_DS_8MA |                  \
                                         PAL_UM32_ALTERNATE(n))
/** @} */

/**
 * @name    Standard I/O mode flags
 * @{
 */
/**
 * @brief   Implemented as floating digital input.
 */
#define PAL_MODE_RESET                  PAL_UM32_MODE_INPUT

/**
 * @brief   Implemented as input with weak pull-up.
 */
#define PAL_MODE_UNCONNECTED            PAL_MODE_INPUT_PULLUP

/**
 * @brief   Regular input high-Z pad.
 */
#define PAL_MODE_INPUT                  PAL_UM32_MODE_INPUT

/**
 * @brief   Input pad with weak pull-up resistor.
 */
#define PAL_MODE_INPUT_PULLUP           (PAL_UM32_MODE_INPUT |              \
                                         PAL_UM32_PUPDR_PULLUP)

/**
 * @brief   Input pad with weak pull-down resistor.
 */
#define PAL_MODE_INPUT_PULLDOWN         (PAL_UM32_MODE_INPUT |              \
                                         PAL_UM32_PUPDR_PULLDOWN)

/**
 * @brief   Analog input mode.
 */
#define PAL_MODE_INPUT_ANALOG           PAL_UM32_MODE_ANALOG

/**
 * @brief   Push-pull output pad (8 mA default drive).
 */
#define PAL_MODE_OUTPUT_PUSHPULL        (PAL_UM32_MODE_OUTPUT |             \
                                         PAL_UM32_DS_8MA)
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
#define PAL_IOPORTS_WIDTH               16U

/**
 * @brief   Whole port mask.
 * @details This macro specifies all the valid bits into a port.
 */
#define PAL_WHOLE_PORT                  ((ioportmask_t)0xFFFFU)
/** @} */

/**
 * @name    Line handling macros
 * @{
 */
/**
 * @brief   Forms a line identifier.
 * @details A port/pad pair is encoded into an @p ioline_t type. Each GPIO
 *          port base address on UM324xF is 0x400-byte aligned.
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
 */
typedef GPIO_TypeDef * ioportid_t;

/**
 * @brief   Type of a pad identifier.
 */
typedef uint32_t iopadid_t;

/*===========================================================================*/
/* I/O Ports Identifiers.                                                    */
/*===========================================================================*/

/**
 * @brief   GPIO port A identifier.
 */
#if UM32_HAS_GPIOA || defined(__DOXYGEN__)
#define IOPORT1                         GPIOA
#endif

/**
 * @brief   GPIO port B identifier.
 */
#if UM32_HAS_GPIOB || defined(__DOXYGEN__)
#define IOPORT2                         GPIOB
#endif

/**
 * @brief   GPIO port C identifier.
 */
#if UM32_HAS_GPIOC || defined(__DOXYGEN__)
#define IOPORT3                         GPIOC
#endif

/**
 * @brief   GPIO port D identifier.
 */
#if UM32_HAS_GPIOD || defined(__DOXYGEN__)
#define IOPORT4                         GPIOD
#endif

/**
 * @brief   GPIO port E identifier.
 */
#if UM32_HAS_GPIOE || defined(__DOXYGEN__)
#define IOPORT5                         GPIOE
#endif

/**
 * @brief   GPIO port H identifier.
 */
#if UM32_HAS_GPIOH || defined(__DOXYGEN__)
#define IOPORT8                         GPIOH
#endif

/*===========================================================================*/
/* Implementation.                                                           */
/*===========================================================================*/

/**
 * @brief   GPIO ports subsystem initialization.
 *
 * @notapi
 */
#define pal_lld_init()                  _pal_lld_init()

/**
 * @brief   Reads an I/O port.
 *
 * @param[in] port      port identifier
 * @return              The port bits.
 *
 * @notapi
 */
#define pal_lld_readport(port)          ((ioportmask_t)((port)->IDATA &     \
                                                        PAL_WHOLE_PORT))

/**
 * @brief   Reads the output latch.
 *
 * @param[in] port      port identifier
 * @return              The latched logical states.
 *
 * @notapi
 */
#define pal_lld_readlatch(port)         ((ioportmask_t)((port)->ODATA &     \
                                                        PAL_WHOLE_PORT))

/**
 * @brief   Writes on an I/O port.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be written on the specified port
 *
 * @notapi
 */
#define pal_lld_writeport(port, bits)   ((port)->ODATA = (uint32_t)(bits) & \
                                                         PAL_WHOLE_PORT)

/**
 * @brief   Sets a bits mask on an I/O port.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be ORed on the specified port
 *
 * @notapi
 */
#define pal_lld_setport(port, bits)     ((port)->SET = (uint32_t)(bits) &   \
                                                       PAL_WHOLE_PORT)

/**
 * @brief   Clears a bits mask on an I/O port.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be cleared on the specified port
 *
 * @notapi
 */
#define pal_lld_clearport(port, bits)   ((port)->CLR = (uint32_t)(bits) &   \
                                                       PAL_WHOLE_PORT)

/**
 * @brief   Toggles a bits mask on an I/O port.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be XORed on the specified port
 *
 * @notapi
 */
#define pal_lld_toggleport(port, bits)  __pal_lld_toggleport(port, bits)

/**
 * @brief   Writes a group of bits.
 *
 * @param[in] port      port identifier
 * @param[in] mask      group mask
 * @param[in] offset    the group bit offset within the port
 * @param[in] bits      bits to be written
 *
 * @notapi
 */
#define pal_lld_writegroup(port, mask, offset, bits)                        \
  __pal_lld_writegroup(port, (uint32_t)(mask) << (offset),                  \
                       (uint32_t)(bits) << (offset))

/**
 * @brief   Pads group mode setup.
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
 * @param[in] bit       logical value, @p PAL_LOW or @p PAL_HIGH
 *
 * @notapi
 */
#define pal_lld_writepad(port, pad, bit)                                    \
  pal_lld_writegroup(port, 1U, pad, bit)

#if PAL_USE_WAIT || PAL_USE_CALLBACKS || defined(__DOXYGEN__)
/**
 * @brief   Returns a PAL event structure associated to a pad.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 *
 * @notapi
 */
#define pal_lld_get_pad_event(port, pad)                                    \
  ((void)(port), &_pal_events[pad])

/**
 * @brief   Returns a PAL event structure associated to a line.
 *
 * @param[in] line      line identifier
 *
 * @notapi
 */
#define pal_lld_get_line_event(line)                                        \
  (&_pal_events[PAL_PAD(line)])

/**
 * @brief   Pad event enable.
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
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 *
 * @notapi
 */
#define pal_lld_disablepadevent(port, pad)                                  \
  _pal_lld_disablepadevent(port, pad)

/**
 * @brief   Pad event enable check.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 * @return              Pad event status.
 *
 * @notapi
 */
#define pal_lld_ispadeventenabled(port, pad)                                \
  _pal_lld_ispadeventenabled(port, pad)
#endif /* PAL_USE_WAIT || PAL_USE_CALLBACKS */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if (PAL_USE_WAIT || PAL_USE_CALLBACKS) && !defined(__DOXYGEN__)
extern palevent_t _pal_events[UM32_EXTI_NUM_LINES];
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void _pal_lld_init(void);
  void _pal_lld_setgroupmode(ioportid_t port,
                             ioportmask_t mask,
                             iomode_t mode);
#if PAL_USE_WAIT || PAL_USE_CALLBACKS
  void _pal_lld_enablepadevent(ioportid_t port,
                               iopadid_t pad,
                               ioeventmode_t mode);
  void _pal_lld_disablepadevent(ioportid_t port, iopadid_t pad);
  bool _pal_lld_ispadeventenabled(ioportid_t port, iopadid_t pad);
  void _pal_lld_serve_interrupt(uint32_t mask);
#endif
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Driver inline functions.                                                  */
/*===========================================================================*/

/**
 * @brief   Writes the bits of a mask on an I/O port using SET/CLR aliases.
 *
 * @param[in] port      port identifier
 * @param[in] mask      bits to be written
 * @param[in] bits      new state of the bits
 *
 * @notapi
 */
static inline void __pal_lld_writegroup(ioportid_t port,
                                        uint32_t mask,
                                        uint32_t bits) {

  mask &= PAL_WHOLE_PORT;
  port->CLR = mask & ~bits;
  port->SET = mask & bits;
}

/**
 * @brief   Toggles a bits mask on an I/O port.
 *
 * @param[in] port      port identifier
 * @param[in] mask      bits to be XORed on the specified port
 *
 * @notapi
 */
static inline void __pal_lld_toggleport(ioportid_t port, uint32_t mask) {

  __pal_lld_writegroup(port, mask, ~port->ODATA);
}

#endif /* HAL_USE_PAL */

#endif /* HAL_PAL_LLD_H */

/** @} */
