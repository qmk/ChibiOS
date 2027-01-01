/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    This file is part of ChibiOS.

    ChibiOS is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation version 3 of the License.

    ChibiOS is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/**
 * @file    RISCV-QINGKE/qingke.h
 * @brief   QingKe core peripherals support.
 * @details Provides the register definitions of the two peripherals that
 *          belong to the QingKe core, the PFIC interrupt controller and the
 *          SysTick, and the functions for controlling interrupt sources.
 *
 * @note    The definitions come from the CH32V205 and CH32H417 reference
 *          manuals and from the QingKe V3, V4 and V5 processor manuals. The
 *          register definitions are usable from assembly modules too.
 *
 * @addtogroup RISCV_QINGKE_IRQ
 * @{
 */

#ifndef QINGKE_H
#define QINGKE_H

#if !defined(_FROM_ASM_)
#include <stdint.h>
#endif

#include "rvparams.h"

/*===========================================================================*/
/* Module constants.                                                         */
/*===========================================================================*/

/* QingKe CSR addresses (CSR_INTSYSCR, CSR_CORECFGR, etc.) are defined in
   rvparams.h which is included above. */

/**
 * @name    PFIC registers
 * @{
 */
#define QINGKE_PFIC_BASE            0xE000E000  /**< PFIC base address      */
#define QINGKE_PFIC_ISR             0x000       /**< Enable status          */
#define QINGKE_PFIC_IPR             0x020       /**< Pending status         */
#define QINGKE_PFIC_ITHRESDR        0x040       /**< Priority threshold     */
#define QINGKE_PFIC_GISR            0x04C       /**< Global status          */
#define QINGKE_PFIC_VTFIDR          0x050       /**< VTF interrupt numbers  */
#define QINGKE_PFIC_VTFADDRR        0x060       /**< VTF addresses          */
#define QINGKE_PFIC_IENR            0x100       /**< Enable set             */
#define QINGKE_PFIC_IRER            0x180       /**< Enable clear           */
#define QINGKE_PFIC_IPSR            0x200       /**< Pending set            */
#define QINGKE_PFIC_IPRR            0x280       /**< Pending clear          */
#define QINGKE_PFIC_IACTR           0x300       /**< Active status          */
#define QINGKE_PFIC_IPRIOR          0x400       /**< Priorities, one byte   */
#define QINGKE_PFIC_SCTLR           0xD10       /**< System control         */
/** @} */

/**
 * @name    PFIC registers fields
 * @{
 */
#define QINGKE_PFIC_GISR_NESTSTA_MASK   0x000000FF  /**< Nesting status     */
#define QINGKE_PFIC_SCTLR_SYSRST        0x80000000  /**< System reset       */
/** @} */

/**
 * @name    SysTick registers
 * @{
 */
#if defined(RISCV_QINGKE_STK_INDEX) && (RISCV_QINGKE_STK_INDEX == 1)
/* Second SysTick of a dual core device. The status register is shared by
   the two counters and belongs to the block of the first one, the offset is
   negative.*/
#define QINGKE_STK_BASE             0xE000F080  /**< SysTick base address   */
#define QINGKE_STK_SR               0xFFFFFF84  /**< Status                 */
#else
#define QINGKE_STK_BASE             0xE000F000  /**< SysTick base address   */
#define QINGKE_STK_SR               0x04        /**< Status                 */
#endif
#define QINGKE_STK_CTLR             0x00        /**< Control                */
#define QINGKE_STK_CNT              0x08        /**< Counter, low word      */
#define QINGKE_STK_CNTH             0x0C        /**< Counter, high word     */
#define QINGKE_STK_CMP              0x10        /**< Compare, low word      */
#define QINGKE_STK_CMPH             0x14        /**< Compare, high word     */
/** @} */

/**
 * @name    SysTick registers fields
 * @{
 */
#define QINGKE_STK_CTLR_STE         0x01        /**< Counter enable         */
#define QINGKE_STK_CTLR_STIE        0x02        /**< Interrupt enable       */
#define QINGKE_STK_CTLR_STCLK       0x04        /**< 1 = HCLK, 0 = HCLK/8   */
#define QINGKE_STK_CTLR_STRE        0x08        /**< Auto reload            */
#define QINGKE_STK_CTLR_MODE        0x10        /**< 1 = down counting      */
#if defined(RISCV_QINGKE_STK_INDEX) && (RISCV_QINGKE_STK_INDEX == 1)
#define QINGKE_STK_SR_CNTIF         0x02        /**< Compare match flag     */
#else
#define QINGKE_STK_SR_CNTIF         0x01        /**< Compare match flag     */
#endif
/** @} */

/**
 * @name    Core interrupt numbers
 * @{
 */
#if defined(RISCV_QINGKE_STK_INDEX) && (RISCV_QINGKE_STK_INDEX == 1)
#define QINGKE_IRQ_SYSTICK          13          /**< SysTick interrupt      */
#define QINGKE_SYSTICK_HANDLER      Vector34    /**< SysTick vector name    */
#else
#define QINGKE_IRQ_SYSTICK          12          /**< SysTick interrupt      */
#define QINGKE_SYSTICK_HANDLER      Vector30    /**< SysTick vector name    */
#endif
#define QINGKE_IRQ_SOFTWARE         14          /**< Software interrupt     */
/** @} */

/*===========================================================================*/
/* Module pre-compile time settings.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Module data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Module macros.                                                            */
/*===========================================================================*/

/* The following code is not processed when the file is included from an
   asm module.*/
#if !defined(_FROM_ASM_)

/**
 * @name    Registers access macros
 * @{
 */
/**
 * @brief   Accesses a 32 bits register.
 *
 * @param[in] base      base address of the peripheral
 * @param[in] offset    offset of the register
 */
#define QINGKE_REG32(base, offset)                                          \
  (*(volatile uint32_t *)((uint32_t)(base) + (uint32_t)(offset)))

/**
 * @brief   Accesses an 8 bits register.
 *
 * @param[in] base      base address of the peripheral
 * @param[in] offset    offset of the register
 */
#define QINGKE_REG8(base, offset)                                           \
  (*(volatile uint8_t *)((uint32_t)(base) + (uint32_t)(offset)))

/**
 * @brief   Accesses a PFIC register.
 *
 * @param[in] offset    offset of the register
 */
#define QINGKE_PFIC(offset)         QINGKE_REG32(QINGKE_PFIC_BASE, offset)

/**
 * @brief   Accesses a SysTick register.
 *
 * @param[in] offset    offset of the register
 */
#define QINGKE_STK(offset)          QINGKE_REG32(QINGKE_STK_BASE, offset)

/**
 * @brief   Clears the SysTick compare match flag.
 * @note    On the dual core devices the flags of the two counters share the
 *          status register. Measured on the CH32H417: a flag is cleared by
 *          writing zero and is not changed by writing one, so a single write
 *          clears the flag of this core and cannot lose the other one. A
 *          read followed by a write could.
 */
#if defined(RISCV_QINGKE_STK_INDEX) || defined(__DOXYGEN__)
#define QINGKE_STK_CLEAR_CNTIF()                                            \
  (QINGKE_STK(QINGKE_STK_SR) = 0x03U & ~(uint32_t)QINGKE_STK_SR_CNTIF)
#else
#define QINGKE_STK_CLEAR_CNTIF()                                            \
  (QINGKE_STK(QINGKE_STK_SR) = QINGKE_STK(QINGKE_STK_SR) &                  \
                               ~QINGKE_STK_SR_CNTIF)
#endif
/** @} */

/**
 * @brief   Instruction appended to a global interrupt mask.
 */
#if (RISCV_QINGKE_MASK_FENCE == 1) || defined(__DOXYGEN__)
#define __QINGKE_MASK_FENCE         "\n\tfence.i"
#else
#define __QINGKE_MASK_FENCE         ""
#endif

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

/*===========================================================================*/
/* Module inline functions.                                                  */
/*===========================================================================*/

/**
 * @brief   Enable an interrupt.
 * @note    It is a compiler barrier: memory written before the call is
 *          visible to the handler, memory read after it is read again.
 *
 * @param[in] irq       IRQ number
 */
static inline void qingke_irq_enable(uint32_t irq) {

  __asm__ volatile ("" : : : "memory");
  QINGKE_PFIC(QINGKE_PFIC_IENR + ((irq >> 5) * 4U)) = 1U << (irq & 31U);
  __asm__ volatile ("" : : : "memory");
}

/**
 * @brief   Disable an interrupt.
 * @note    The QingKe V3, V4 and V5 processor manuals and the CH32V205
 *          reference manual ask for a @p fence.i after masking an interrupt
 *          through the PFIC.
 * @note    It is a compiler barrier: memory shared with the handler is not
 *          accessed before the interrupt is disabled.
 *
 * @param[in] irq       IRQ number
 */
static inline void qingke_irq_disable(uint32_t irq) {

  QINGKE_PFIC(QINGKE_PFIC_IRER + ((irq >> 5) * 4U)) = 1U << (irq & 31U);
  __asm__ volatile ("fence.i" : : : "memory");
}

/**
 * @brief   Set the priority of an interrupt.
 * @note    Only the bits from bit 7 down to bit
 *          8 - @p RISCV_PFIC_PRIORITY_BITS are implemented, lower values
 *          are more urgent.
 * @note    In the advanced kernel mode a priority of the fast class must
 *          only be given to an interrupt routed to its handler with
 *          @p qingke_irq_set_fast_vector().
 *
 * @param[in] irq       IRQ number
 * @param[in] priority  priority byte
 */
static inline void qingke_irq_set_priority(uint32_t irq, uint8_t priority) {

  QINGKE_REG8(QINGKE_PFIC_BASE, QINGKE_PFIC_IPRIOR + irq) = priority;
}

/**
 * @brief   Force an interrupt.
 * @note    It is a compiler barrier: memory written before the call is
 *          visible to the handler, memory read after it is read again.
 * @note    The handler can start some instructions after the call, code that
 *          needs its result has to wait for it.
 *
 * @param[in] irq       IRQ number
 */
static inline void qingke_irq_force(uint32_t irq) {

  __asm__ volatile ("" : : : "memory");
  QINGKE_PFIC(QINGKE_PFIC_IPSR + ((irq >> 5) * 4U)) = 1U << (irq & 31U);
  __asm__ volatile ("" : : : "memory");
}

/**
 * @brief   Routes an interrupt to a handler through a vector-table-free
 *          (VTF) channel.
 * @details The core jumps to the handler without reading the vector table.
 *          This is how handlers of the fast class are installed: they must
 *          never go through the common kernel interrupt entry.
 * @note    This is a configuration time operation: the interrupt must be
 *          disabled in the PFIC and the channel must not be serving another
 *          enabled interrupt. The channel is switched off while it is
 *          updated and all interrupts are masked for the duration, the four
 *          channels share one register.
 * @note    An interrupt routed this way must be given a priority of the fast
 *          class before being enabled, and an interrupt with a priority of
 *          the fast class must be routed this way: the kernel interrupt
 *          entry does not support being preempted by itself.
 * @note    For the advanced kernel mode only: in the compact mode
 *          @p PORT_FAST_IRQ_HANDLER() declares a plain C function, which a
 *          VTF channel would enter as a trap handler with hardware stacking
 *          off, saving nothing and returning with @p ret.
 *
 * @param[in] channel   VTF channel, 0..3
 * @param[in] irq       interrupt number
 * @param[in] handler   handler declared with @p PORT_FAST_IRQ_HANDLER()
 */
static inline void qingke_irq_set_fast_vector(uint32_t channel, uint32_t irq,
                                              void (*handler)(void)) {
  uint32_t idr, sts;

  channel &= 3U;
  __asm__ volatile ("csrrci %0, mstatus, 8" __QINGKE_MASK_FENCE
                    : "=r" (sts) : : "memory");
  QINGKE_PFIC(QINGKE_PFIC_VTFADDRR + (channel * 4U)) = 0U;
  idr  = QINGKE_PFIC(QINGKE_PFIC_VTFIDR);
  idr &= ~(0xFFU << (channel * 8U));
  idr |= (irq & 0xFFU) << (channel * 8U);
  QINGKE_PFIC(QINGKE_PFIC_VTFIDR) = idr;
  QINGKE_PFIC(QINGKE_PFIC_VTFADDRR + (channel * 4U)) = (uint32_t)handler | 1U;
  __asm__ volatile ("csrs mstatus, %0" : : "r" (sts & 8U) : "memory");
}

/**
 * @brief   Switches a vector-table-free (VTF) channel off.
 * @note    The interrupt it was serving must have been disabled first, it
 *          would otherwise reach the common kernel interrupt entry.
 *
 * @param[in] channel   VTF channel, 0..3
 */
static inline void qingke_irq_clear_fast_vector(uint32_t channel) {

  QINGKE_PFIC(QINGKE_PFIC_VTFADDRR + ((channel & 3U) * 4U)) = 0U;
}

/**
 * @brief   Clears a pending interrupt.
 *
 * @param[in] irq       interrupt number
 */
static inline void qingke_irq_force_clear(uint32_t irq) {

  QINGKE_PFIC(QINGKE_PFIC_IPRR + ((irq >> 5) * 4U)) = 1U << (irq & 31U);
}

/**
 * @brief   Arms the SysTick compare on a deadline of the counter low word.
 * @details With a 32 bits SysTick the deadline is written as it is. With a
 *          64 bits SysTick it is extended to the 64 bits value nearest to
 *          the current count, the deadline must be less than 2^31 cycles
 *          away from the counter. The high word of the compare is first set
 *          out of reach, then the low word is written, then the high word:
 *          the counter cannot match any of the intermediate values.
 * @note    The match only comes when the counter reaches the compare value.
 *          A deadline already behind the counter, or reached while it is
 *          written, gives no match: the caller samples the counter after
 *          this call and arms a later deadline when the counter is too
 *          close to, or past, this one.
 * @note    The caller must keep the SysTick interrupt from preempting
 *          this function, it is the only writer of the compare.
 * @note    With a 64 bits SysTick the high word of the counter must not be
 *          0xFFFFFFFF: the first write would make the old low word of the
 *          compare matchable. The port starts the counter from zero or
 *          adopts one already running, at HCLK the value is reached after
 *          thousands of years: only a deliberate write of the high word
 *          brings it.
 *
 * @param[in] deadline  counter low word value to be matched
 */
static inline void qingke_stk_set_compare(uint32_t deadline) {
#if RISCV_QINGKE_STK_64BIT == 1
  uint32_t hi, lo;

  /* Coherent snapshot of the 64 bits count.*/
  do {
    hi = QINGKE_STK(QINGKE_STK_CNTH);
    lo = QINGKE_STK(QINGKE_STK_CNT);
  } while (hi != QINGKE_STK(QINGKE_STK_CNTH));

  /* High word of the deadline: the one of the count, moved by the carry or
     borrow of the signed distance between the low words.*/
  if ((int32_t)(deadline - lo) >= 0) {
    if (deadline < lo) {
      hi++;
    }
  }
  else {
    if (deadline > lo) {
      hi--;
    }
  }

  QINGKE_STK(QINGKE_STK_CMPH) = 0xFFFFFFFFU;
  QINGKE_STK(QINGKE_STK_CMP)  = deadline;
  QINGKE_STK(QINGKE_STK_CMPH) = hi;
#else
  QINGKE_STK(QINGKE_STK_CMP) = deadline;
#endif
}

#endif /* !defined(_FROM_ASM_) */

#endif /* QINGKE_H */

/** @} */
