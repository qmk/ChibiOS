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
 * @file    GPIOv3/hal_pal_lld.h
 * @brief   CH5xx port and pad low level driver.
 * @note    On an event input the output latch selects interrupt polarity.
 *          Exclude these pads from port writes and toggles. Where the
 *          hardware cannot arm both edges the ISR samples the input and
 *          arms the opposite edge. Closely spaced changes can coalesce.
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

/* These ports have no hardware open drain output. Analog input selection
   belongs to the corresponding analog peripheral.*/
#undef PAL_MODE_OUTPUT_OPENDRAIN
#undef PAL_MODE_INPUT_ANALOG

/**
 * @name    CH5-specific I/O mode and event flags
 * @{
 */
/**
 * @brief   Push-pull output pad with high drive strength.
 */
#define PAL_CH5_OUTPUT_HIGH_DRIVE       8U

/**
 * @brief   Low level event mode.
 * @note    The event is disabled after it fires, it has to be enabled
 *          again with @p palEnablePadEvent().
 */
#define PAL_CH5_EVENT_LEVEL_LOW         4U

/**
 * @brief   High level event mode.
 * @note    The event is disabled after it fires, it has to be enabled
 *          again with @p palEnablePadEvent().
 */
#define PAL_CH5_EVENT_LEVEL_HIGH        8U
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
#if defined(CH5_GPIOB_MASK)
#define PAL_IOPORTS_WIDTH               24
#else
#define PAL_IOPORTS_WIDTH               12
#endif

/**
 * @brief   Whole port mask.
 * @details This macro specifies all the valid bits into a port.
 */
#if defined(CH5_GPIOB_MASK)
#define PAL_WHOLE_PORT                  0xFFFFFFU
#else
#define PAL_WHOLE_PORT                  CH5_GPIOA_MASK
#endif

/**
 * @brief   Number of GPIO interrupt lines, 16 per port.
 */
#if defined(CH5_GPIOB_MASK)
#define PAL_CH5_EVENT_COUNT             32U
#else
#define PAL_CH5_EVENT_COUNT             16U
#endif

/**
 * @brief   Mask of the pads bonded out on a port.
 */
#if defined(CH5_GPIOB_MASK)
#define PAL_CH5_PAD_MASK(port)                                              \
  ((port) == GPIOA ? CH5_GPIOA_MASK : CH5_GPIOB_MASK)
#else
#define PAL_CH5_PAD_MASK(port)          CH5_GPIOA_MASK
#endif
/** @} */

/**
 * @name    Line handling macros
 * @{
 */
/**
 * @brief   Forms a line identifier.
 * @details A port/pad pair are encoded into an @p ioline_t type. Each port
 *          is aligned on a 32-byte boundary.
 */
#define PAL_LINE(port, pad)             ((ioline_t)(port) | (pad))

/**
 * @brief   Decodes a port identifier from a line identifier.
 */
#define PAL_PORT(line)                  ((ioportid_t)((line) & ~31U))

/**
 * @brief   Decodes a pad identifier from a line identifier.
 */
#define PAL_PAD(line)                   ((line) & 31U)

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
typedef CH5_GPIO_TypeDef * ioportid_t;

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

/* Registry checks for robustness.*/
#if !defined(CH5_GPIO_HAS_SET)
#error "CH5_GPIO_HAS_SET not defined in registry"
#endif

#if !defined(CH5_GPIO_SOFT_EDGES)
#error "CH5_GPIO_SOFT_EDGES not defined in registry"
#endif

/*===========================================================================*/
/* I/O Ports Identifiers.                                                    */
/*===========================================================================*/

/**
 * @brief   GPIO port A identifier.
 */
#define IOPORT1                         GPIOA

/**
 * @brief   GPIO port B identifier.
 */
#if defined(CH5_GPIOB_MASK)
#define IOPORT2                         GPIOB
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
#define pal_lld_readport(port)          ((port)->PIN)

/**
 * @brief   Reads the output latch.
 *
 * @param[in] port      port identifier
 * @return              The latched logical states.
 *
 * @notapi
 */
#define pal_lld_readlatch(port)         ((port)->OUT)

/**
 * @brief   Writes on a I/O port.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be written on the specified port
 *
 * @notapi
 */
#define pal_lld_writeport(port, bits)   ((port)->OUT = (bits) & PAL_WHOLE_PORT)

/**
 * @brief   Sets a bits mask on a I/O port.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be ORed on the specified port
 *
 * @notapi
 */
#if (CH5_GPIO_HAS_SET == TRUE) || defined(__DOXYGEN__)
#define pal_lld_setport(port, bits)     ((port)->SET = (bits) & PAL_WHOLE_PORT)
#else
#define pal_lld_setport(port, bits)                                         \
  __pal_lld_writegroup(port, bits, PAL_WHOLE_PORT)
#endif

/**
 * @brief   Clears a bits mask on a I/O port.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be cleared on the specified port
 *
 * @notapi
 */
#define pal_lld_clearport(port, bits)   ((port)->CLR = (bits) & PAL_WHOLE_PORT)

/**
 * @brief   Toggles a bits mask on a I/O port.
 *
 * @param[in] port      port identifier
 * @param[in] bits      bits to be XORed on the specified port
 *
 * @notapi
 */
#define pal_lld_toggleport(port, bits)   __pal_lld_toggleport(port, bits)

/**
 * @brief   Writes a group of bits.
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
 * @brief   Writes a logical state on an output pad.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 * @param[in] bit       logical value, the value must be @p PAL_LOW or
 *                      @p PAL_HIGH
 *
 * @notapi
 */
#define pal_lld_writepad(port, pad, bit) pal_lld_writegroup(port, 1U, pad, bit)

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
  (&_pal_events[__pal_lld_event(port, pad)])

/**
 * @brief   Returns a PAL event structure associated to a line.
 *
 * @param[in] line      line identifier
 *
 * @notapi
 */
#define pal_lld_get_line_event(line)                                        \
  pal_lld_get_pad_event(PAL_PORT(line), PAL_PAD(line))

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
 * @brief   Returns the enable state of a pad event.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 * @return              The pad event enable state.
 *
 * @notapi
 */
#define pal_lld_ispadeventenabled(port, pad)                                \
  _pal_lld_ispadeventenabled(port, pad)
#endif

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if PAL_USE_WAIT || PAL_USE_CALLBACKS
extern palevent_t _pal_events[PAL_CH5_EVENT_COUNT];
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void _pal_lld_init(void);
  void _pal_lld_setgroupmode(ioportid_t port, ioportmask_t mask,
                             iomode_t mode);
#if PAL_USE_WAIT || PAL_USE_CALLBACKS
  void _pal_lld_enablepadevent(ioportid_t port, iopadid_t pad,
                              ioeventmode_t mode);
  void _pal_lld_disablepadevent(ioportid_t port, iopadid_t pad);
  bool _pal_lld_ispadeventenabled(ioportid_t port, iopadid_t pad);
  void _pal_lld_serve_interrupt(ioportid_t port);
#endif
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Driver inline functions.                                                  */
/*===========================================================================*/

#if PAL_USE_WAIT || PAL_USE_CALLBACKS || defined(__DOXYGEN__)
/**
 * @brief   Returns the interrupt line index of a pad.
 * @note    On CH582F and CH592F, PB22 and PB23 occupy interrupt slots 8
 *          and 9.
 *
 * @param[in] port      port identifier
 * @param[in] pad       pad number within the port
 * @return              The interrupt line index, 0-15 for port A and
 *                      16-31 for port B when present.
 *
 * @notapi
 */
#if defined(CH5_GPIOB_MASK)
static inline uint32_t __pal_lld_event(ioportid_t port, iopadid_t pad) {

  chDbgCheck((pad < PAL_IOPORTS_WIDTH) &&
             (((port == GPIOA) && ((CH5_GPIOA_MASK & (1U << pad)) != 0U)) ||
              ((port == GPIOB) && ((CH5_GPIOB_MASK & (1U << pad)) != 0U))));
#if defined(CH5_GPIOB_IRQ_MASK)
  /* PB8 and PB9 own event lines 8 and 9 with the default routing.
     The CH585 upper pads are available for IO only in this profile.*/
  chDbgCheck((port != GPIOB) || ((CH5_GPIOB_IRQ_MASK & (1U << pad)) != 0U));
  return (port == GPIOA ? 0U : 16U) + (pad & 15U);
#else
  return (port == GPIOA ? 0U : 16U) + ((pad >= 22U ? pad - 14U : pad) & 15U);
#endif
}
#else
static inline uint32_t __pal_lld_event(ioportid_t port, iopadid_t pad) {

  chDbgCheck((port == GPIOA) && (pad < PAL_IOPORTS_WIDTH));
  (void)port;
  return pad;
}
#endif
#endif

/**
 * @brief   Writes the bits of a mask on a I/O port.
 * @details Write-only aliases preserve unrelated pins without a port read.
 *          Devices without a SET register update the output latch in a
 *          critical section instead.
 * @note    With write-only aliases the selected pins can change in two
 *          steps when some rise and others fall.
 * @note    The critical section follows the kernel rules, an interrupt
 *          handler enters its prologue before writing pads.
 *
 * @param[in] port      port identifier
 * @param[in] mask      bits to be written
 * @param[in] bits      new state of the bits, bits outside of the mask are
 *                      ignored
 *
 * @notapi
 */
static inline void __pal_lld_writegroup(ioportid_t port, uint32_t mask,
                                        uint32_t bits) {
#if CH5_GPIO_HAS_SET == TRUE

  mask &= PAL_CH5_PAD_MASK(port);
  port->CLR = mask & ~bits;
  port->SET = mask & bits;
#else
  syssts_t sts;

  mask &= PAL_CH5_PAD_MASK(port);
  sts = chSysGetStatusAndLockX();
  port->OUT = (port->OUT & ~mask) | (bits & mask);
  chSysRestoreStatusX(sts);
#endif
}

/**
 * @brief   Toggles a bits mask on a I/O port.
 *
 * @param[in] port      port identifier
 * @param[in] mask      bits to be XORed on the specified port
 *
 * @notapi
 */
static inline void __pal_lld_toggleport(ioportid_t port, uint32_t mask) {
#if CH5_GPIO_HAS_SET == TRUE

  __pal_lld_writegroup(port, mask, ~port->OUT);
#else
  syssts_t sts;

  mask &= PAL_CH5_PAD_MASK(port);
  sts = chSysGetStatusAndLockX();
  port->OUT ^= mask;
  chSysRestoreStatusX(sts);
#endif
}

#endif /* HAL_USE_PAL */
#endif /* HAL_PAL_LLD_H */

/** @} */
