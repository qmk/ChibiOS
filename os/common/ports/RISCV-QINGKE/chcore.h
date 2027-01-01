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
 * @file    RISCV-QINGKE/chcore.h
 * @brief   RISC-V QingKe port macros and structures.
 * @details Port for the WCH QingKe V3B, V3C, V3F, V3V, V4A, V4C and V5F cores
 *          and their PFIC interrupt controller. The core parameters come from
 *          the @p rvparams.h of the device.
 *          The port has two modes, see @p RISCV_QINGKE_SIMPLIFIED_PRIORITY.
 *          In the compact mode hardware stacking and interrupts nesting are
 *          off and the kernel lock is the @p MIE bit of @p mstatus. In the
 *          advanced mode both are on, the kernel lock is the PFIC priority
 *          threshold and there is a fast interrupts class above the kernel.
 *          The advanced mode is available only on the cores where it was
 *          measured, see @p RISCV_QINGKE_ADVANCED_SUPPORTED.
 *
 * @addtogroup RISCV_QINGKE_CORE
 * @{
 */

#ifndef CHCORE_H
#define CHCORE_H

/* Registry debugger identity, see the RT8 debugger interface.*/
#define PORT_REGISTRY_ARCH              3U
#define PORT_REGISTRY_ID                2U

/* Inclusion of the RISC-V QingKe implementation specific parameters.*/
#include "rvparams.h"

/* Inclusion of the QingKe core peripherals definitions.*/
#include "qingke.h"

/*===========================================================================*/
/* Module constants.                                                         */
/*===========================================================================*/

/* The following code is not processed when the file is included from an
   asm module because those intrinsic macros are not necessarily defined
   by the assembler too.*/
#if !defined(_FROM_ASM_)

/**
 * @brief   Compiler name and version.
 */
#if defined(__GNUC__) || defined(__DOXYGEN__)
#define PORT_COMPILER_NAME              "GCC " __VERSION__

#else
#error "unsupported compiler"
#endif

#endif /* !defined(_FROM_ASM_) */

/*===========================================================================*/
/* Module pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @brief   Stack size for the system idle thread.
 * @details This size depends on the idle thread implementation, usually
 *          the idle thread should take no more space than those reserved
 *          by @p PORT_INT_REQUIRED_STACK.
 */
#if !defined(PORT_IDLE_THREAD_STACK_SIZE) || defined(__DOXYGEN__)
#define PORT_IDLE_THREAD_STACK_SIZE     64
#endif

/**
 * @brief   Per-thread stack overhead for interrupts servicing.
 * @details This constant is used in the calculation of the correct working
 *          area size.
 * @note    Regular interrupt handlers run on a dedicated stack, a thread
 *          only has to hold the interrupt frame, which is accounted
 *          separately, and the calls made while rescheduling after an
 *          interrupt. The deepest chain takes 208 bytes at @p -O0 with the
 *          debug options enabled, it has this value and the
 *          @p PORT_INTCTX_SIZE bytes of the switch context for it.
 * @note    In the advanced mode the handlers of the fast class run on the
 *          stack that is current when they are taken, which can be any
 *          thread stack or the interrupt stack. Their registers are saved
 *          by the hardware, not on the stack, but the stack used by their
 *          code must be added to this value and to the interrupt stack
 *          size.
 */
#if !defined(PORT_INT_REQUIRED_STACK) || defined(__DOXYGEN__)
#define PORT_INT_REQUIRED_STACK         160
#endif

/**
 * @brief   Enables the use of the WFI instruction in the idle thread loop.
 * @note    An interrupt does not wake the core up from @p wfi while the
 *          @p MIE bit of @p mstatus is clear, the idle loop executes the
 *          instruction with interrupts enabled.
 * @note    Measured on one CH32V205 started by a debug probe: a
 *          timer-paced DMA channel keeps transferring while the core
 *          sleeps and the SysTick keeps counting, with the SLEEP bit of
 *          the debug configuration register clear or set, and with this
 *          option enabled a high speed interrupt endpoint of the USBHS
 *          device controller was polled 8000 times a second by one host.
 *          The reference manual gives the peripherals as running in sleep
 *          mode (2.3) but also HCLK as off in it unless that bit is set
 *          (28.2.1), the latter was not observed. A start without a probe
 *          and the interrupt latency out of @p wfi were not measured.
 */
#if !defined(RISCV_ENABLE_WFI_IDLE)
#define RISCV_ENABLE_WFI_IDLE           FALSE
#endif

/**
 * @brief   Simplified priority handling flag.
 * @details When @p TRUE the port runs in its compact mode: hardware stacking
 *          and interrupts nesting are off, the kernel lock is the global
 *          interrupt enable and there is no interrupt class above the
 *          kernel.<br>
 *          When @p FALSE the port runs in its advanced mode: hardware
 *          stacking and nesting are on, the kernel lock is the PFIC priority
 *          threshold and the interrupts of the fast class are not masked by
 *          it. The port closes them in two places only: the few instructions
 *          that restore the context of a thread at the end of a preemption
 *          and the update of a VTF channel. @p port_disable() closes them
 *          as well.
 * @note    The setting is tested by C and by assembly modules: define it in
 *          @p chconf.h or pass it to both, in @p UDEFS and in @p UADEFS.
 */
#if !defined(RISCV_QINGKE_SIMPLIFIED_PRIORITY) || defined(__DOXYGEN__)
#define RISCV_QINGKE_SIMPLIFIED_PRIORITY TRUE
#endif

/**
 * @brief   Uses the WCH compiler interrupt attribute for fast handlers.
 * @details The attribute makes the compiler emit a handler without register
 *          saving and ending in MRET, relying on hardware stacking. It only
 *          exists in the WCH GCC, any other compiler stops with an error when
 *          this is @p TRUE. When @p FALSE an equivalent stub is used, which
 *          works with any GCC.
 */
#if !defined(RISCV_QINGKE_USE_WCH_INTERRUPT_ATTRIBUTE) || defined(__DOXYGEN__)
#define RISCV_QINGKE_USE_WCH_INTERRUPT_ATTRIBUTE FALSE
#endif

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if defined(CH_CFG_SMP_MODE) && (CH_CFG_SMP_MODE != FALSE)
#error "SMP not supported by this port"
#endif

/* The core parameters come from the rvparams.h of the device, a missing one
   would be read as 0 and select the V3B behaviour without a warning.*/
#if !defined(RISCV_QINGKE_HAS_INESTCR) ||                                   \
    !defined(RISCV_QINGKE_STK_64BIT) ||                                     \
    !defined(RISCV_QINGKE_MASK_FENCE) ||                                    \
    !defined(RISCV_QINGKE_LRSC_ATOMIC) ||                                   \
    !defined(RISCV_QINGKE_ADVANCED_SUPPORTED) ||                            \
    !defined(RISCV_QINGKE_INTSYSCR_ADVANCED) ||                             \
    !defined(RISCV_QINGKE_CORECFGR_DEFAULT) ||                              \
    !defined(RISCV_PFIC_PRIORITY_BITS) || !defined(RISCV_NUM_INTERRUPTS)
#error "rvparams.h of the device lacks a QingKe core parameter"
#endif

/* The advanced mode relies on hardware stacking and nesting behaviour that
   has to be measured on each core. RISCV_QINGKE_ADVANCED_UNVERIFIED lets a
   test application be built for the measurement.*/
#if (RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE) &&                          \
    (RISCV_QINGKE_ADVANCED_SUPPORTED == 0) &&                               \
    !defined(RISCV_QINGKE_ADVANCED_UNVERIFIED)
#error "the advanced mode is not supported on this QingKe core"
#endif

/* An application built with the LR and SC instructions would use them for
   its atomic operations. RISCV_QINGKE_ALLOW_LRSC lets a test application
   that probes the instructions be built, it has to be defined for the C
   and for the assembly modules (UDEFS and UADEFS). The compilers older
   than the Zaamo and Zalrsc names define __riscv_a or __riscv_atomic for
   the whole A extension. A Zaamo setting on a core without the A
   extension (V3B, V3C) is not checked.*/
#if (defined(__riscv_zalrsc) || defined(__riscv_a) ||                       \
     (defined(__riscv_atomic) && !defined(__riscv_zaamo))) &&               \
    (RISCV_QINGKE_LRSC_ATOMIC == 0) && !defined(RISCV_QINGKE_ALLOW_LRSC)
#error "no atomic LR/SC on this QingKe core, remove A and Zalrsc from -march"
#endif

/* The vector registers are not saved by the interrupt code nor by the
   context switch. All the vector extensions include Zve32x.*/
#if defined(__riscv_zve32x) || defined(__riscv_vector)
#error "vector state not saved by this port, remove V and Zve* from -march"
#endif

/* The thread start code is named after the port mode. The mode option is
   tested by C and by assembly modules, which take their definitions from
   UDEFS and from UADEFS: built for different modes they would still link,
   into an image that cannot work. With the name depending on the mode that
   link fails with an undefined reference to the thread start code, which
   port_init() refers to as well, for an image that creates no thread.*/
#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE
#define __port_thread_start             __port_thread_start_compact
#else
#define __port_thread_start             __port_thread_start_advanced
#endif

/**
 * @name    Port Capabilities and Constants
 * @{
 */
/**
 * @brief   This port supports a realtime counter.
 * @note    The counter is the core SysTick, free running at HCLK.
 */
#define PORT_SUPPORTS_RT                TRUE

/**
 * @brief   Natural alignment constant.
 * @note    It is the minimum alignment for pointer-size variables.
 */
#define PORT_NATURAL_ALIGN              sizeof (void *)

/**
 * @brief   Stack initial alignment constant.
 * @note    It is the alignment required for the initial stack pointer,
 *          must be a multiple of sizeof (port_stkline_t).
 * @note    RISC-V ABI requires 16-byte stack alignment.
 */
#define PORT_STACK_ALIGN                16U

/**
 * @brief   Working Areas alignment constant.
 * @note    It is the alignment to be enforced for thread working areas,
 *          must be a multiple of sizeof (port_stkline_t).
 */
#define PORT_WORKING_AREA_ALIGN         16U

/**
 * @brief   Mask of the implemented bits of an interrupt priority.
 * @note    Lower values are more urgent.
 */
#define RISCV_QINGKE_PRIORITY_MASK                                          \
  (0xFFU & ~(0xFFU >> RISCV_PFIC_PRIORITY_BITS))

/**
 * @name    Context frame layout shared with assembly code
 * @{
 */
#define PORT_EXTCTX_SIZE                80
#define PORT_EXTCTX_RA_OFFSET           0
#define PORT_EXTCTX_T0_OFFSET           4
#define PORT_EXTCTX_T1_OFFSET           8
#define PORT_EXTCTX_T2_OFFSET           12
#define PORT_EXTCTX_A0_OFFSET           16
#define PORT_EXTCTX_A1_OFFSET           20
#define PORT_EXTCTX_A2_OFFSET           24
#define PORT_EXTCTX_A3_OFFSET           28
#define PORT_EXTCTX_A4_OFFSET           32
#define PORT_EXTCTX_A5_OFFSET           36
#define PORT_EXTCTX_A6_OFFSET           40
#define PORT_EXTCTX_A7_OFFSET           44
#define PORT_EXTCTX_T3_OFFSET           48
#define PORT_EXTCTX_T4_OFFSET           52
#define PORT_EXTCTX_T5_OFFSET           56
#define PORT_EXTCTX_T6_OFFSET           60
#define PORT_EXTCTX_MEPC_OFFSET         64
#define PORT_EXTCTX_MSTATUS_OFFSET      68
#define PORT_EXTCTX_ITHRESDR_OFFSET     72
#define PORT_EXTCTX_PAD_OFFSET          76

#define PORT_INTCTX_SIZE                64
#define PORT_INTCTX_RA_OFFSET           0
#define PORT_INTCTX_S0_OFFSET           4
#define PORT_INTCTX_S1_OFFSET           8
#define PORT_INTCTX_S2_OFFSET           12
#define PORT_INTCTX_S3_OFFSET           16
#define PORT_INTCTX_S4_OFFSET           20
#define PORT_INTCTX_S5_OFFSET           24
#define PORT_INTCTX_S6_OFFSET           28
#define PORT_INTCTX_S7_OFFSET           32
#define PORT_INTCTX_S8_OFFSET           36
#define PORT_INTCTX_S9_OFFSET           40
#define PORT_INTCTX_S10_OFFSET          44
#define PORT_INTCTX_S11_OFFSET          48
#define PORT_INTCTX_PAD_OFFSET          52

#if defined(_CHIBIOS_RT_CONF_)
#define PORT_CONTEXT_OFFSET             12
#elif defined(_CHIBIOS_NIL_CONF_)
#define PORT_CONTEXT_OFFSET             0
#else
#error "invalid chconf.h"
#endif
/** @} */

/**
 * @brief   Converts an interrupt priority level into the value of a PFIC
 *          priority register.
 * @note    Priority levels go from zero, the most urgent, to
 *          (1 << @p RISCV_PFIC_PRIORITY_BITS) - 1.
 *
 * @param[in] n         the priority level
 * @return              The priority register value.
 */
#define RISCV_QINGKE_PRIORITY_BYTE(n)                                       \
  ((n) << (8U - RISCV_PFIC_PRIORITY_BITS))

/**
 * @brief   Checks if a priority level is valid for interrupts.
 *
 * @param[in] n         the priority level
 * @return              The validity check result.
 * @retval false        invalid priority.
 * @retval true         valid priority.
 */
#define PORT_IRQ_IS_VALID_PRIORITY(n)                                       \
  ((n) < (1U << RISCV_PFIC_PRIORITY_BITS))

/**
 * @brief   Checks if a priority level is valid for kernel-level interrupts.
 * @note    In the compact mode there is no interrupt class above the kernel,
 *          all the levels are kernel-level priorities. In the advanced mode
 *          the more urgent half of the levels is the fast class.
 *
 * @param[in] n         the priority level
 * @return              The validity check result.
 * @retval false        invalid priority.
 * @retval true         valid priority.
 */
#if (RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE) || defined(__DOXYGEN__)
#define PORT_IRQ_IS_VALID_KERNEL_PRIORITY(n)                                \
  PORT_IRQ_IS_VALID_PRIORITY(n)
#else
#define PORT_IRQ_IS_VALID_KERNEL_PRIORITY(n)                                \
  (PORT_IRQ_IS_VALID_PRIORITY(n) &&                                         \
   (RISCV_QINGKE_PRIORITY_BYTE(n) >= RISCV_QINGKE_KERNEL_THRESHOLD))
#endif

/**
 * @brief   PFIC threshold used as kernel lock in the advanced mode.
 * @details Bit 7 of the priority is the preemption bit: the priorities from
 *          0x80 up form the kernel class, masked by this threshold, the
 *          priorities below 0x80 form the fast class, which preempts the
 *          kernel class and is not masked by the kernel lock.
 */
#define RISCV_QINGKE_KERNEL_THRESHOLD   0x80

/**
 * @brief   Lowest priority, default of the interrupts after startup.
 * @note    0xC0 with two priority bits, 0xE0 with three, 0xF0 with four.
 */
#define RISCV_QINGKE_LOWEST_PRIORITY    RISCV_QINGKE_PRIORITY_MASK

/** @} */

/**
 * @name    Architecture
 * @{
 */
/**
 * @brief   Macro defining the specific RISC-V architecture.
 */
#define PORT_ARCHITECTURE_RISCV_QINGKE

/**
 * @brief   Name of the implemented architecture.
 */
#define PORT_ARCHITECTURE_NAME          "RISC-V QingKe"

/**
 * @brief   Macro defining a generic RISC-V architecture.
 */
#define PORT_ARCHITECTURE_RISCV

/**
 * @brief   Name of the architecture variant.
 */
#define PORT_CORE_VARIANT_NAME          "QingKe " RISCV_QINGKE_MODEL

/**
 * @brief   Port-specific information string.
 */
#if (RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE) || defined(__DOXYGEN__)
#define PORT_INFO                       "Compact kernel mode"
#else
#define PORT_INFO                       "Advanced kernel mode"
#endif
/** @} */

/*===========================================================================*/
/* Module data structures and types.                                         */
/*===========================================================================*/

/* The following code is not processed when the file is included from an
   asm module.*/
#if !defined(_FROM_ASM_)

/**
 * @brief   Interrupt saved context.
 * @details This structure represents the stack frame saved during an
 *          interrupt handler.
 * @note    Caller-saved regs + mepc/mstatus. GP and TP are not saved
 *          because those are assumed to be immutable during the system
 *          life cycle.
 * @note    In the advanced mode the frame also holds the PFIC threshold of
 *          the preempted thread, @p mstatus is not used.
 */
struct port_extctx {
  uint32_t              ra;
  uint32_t              t0;
  uint32_t              t1;
  uint32_t              t2;
  uint32_t              a0;
  uint32_t              a1;
  uint32_t              a2;
  uint32_t              a3;
  uint32_t              a4;
  uint32_t              a5;
  uint32_t              a6;
  uint32_t              a7;
  uint32_t              t3;
  uint32_t              t4;
  uint32_t              t5;
  uint32_t              t6;
  uint32_t              mepc;
  uint32_t              mstatus;
  uint32_t              ithresdr;
  uint32_t              _pad[1];  /* Pad to 20 words (80 bytes, 16-byte aligned) */
};

/**
 * @brief   System saved context.
 * @details This structure represents the inner stack frame during a context
 *          switch. It contains callee-saved registers.
 * @note    RISC-V calling convention: callee saved registers are s0-s11 and ra.
 */
struct port_intctx {
  uint32_t              ra;
  uint32_t              s0;
  uint32_t              s1;
  uint32_t              s2;
  uint32_t              s3;
  uint32_t              s4;
  uint32_t              s5;
  uint32_t              s6;
  uint32_t              s7;
  uint32_t              s8;
  uint32_t              s9;
  uint32_t              s10;
  uint32_t              s11;
  uint32_t              _pad[3];  /* Pad to 16 words (64 bytes, 16-byte aligned) */
};

/**
 * @brief   Platform dependent part of the @p thread_t structure.
 * @details In this port the structure just holds a pointer to the
 *          @p port_intctx structure representing the stack pointer
 *          at context switch time.
 */
struct port_context {
  struct port_intctx    *sp;
};

#endif /* !defined(_FROM_ASM_) */

/*===========================================================================*/
/* Module macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Optimized thread function declaration macro.
 */
#define PORT_THD_FUNCTION(tname, arg) void tname(void *arg)

/**
 * @brief   Computes the thread working area global size.
 * @note    There is no need to perform alignments in this macro.
 */
#define PORT_WA_SIZE(n) (sizeof (struct port_intctx) +                      \
                         sizeof (struct port_extctx) +                      \
                         (size_t)(n) +                                      \
                         (size_t)PORT_INT_REQUIRED_STACK)

/**
 * @brief   IRQ prologue code.
 * @details This macro must be inserted at the start of all IRQ handlers
 *          enabled to invoke system APIs.
 * @note    The common interrupt entry does all the work.
 */
#define PORT_IRQ_PROLOGUE()

/**
 * @brief   IRQ epilogue code.
 * @details This macro must be inserted at the end of all IRQ handlers
 *          enabled to invoke system APIs.
 * @note    The common interrupt exit tests for a required preemption.
 */
#define PORT_IRQ_EPILOGUE()

/**
 * @brief   IRQ handler function declaration.
 * @note    @p id is a vector name, handlers are plain C functions called
 *          by the common interrupt entry.
 */
#ifdef __cplusplus
  #define PORT_IRQ_HANDLER(id) extern "C" void id(void)

#else
  #define PORT_IRQ_HANDLER(id) void id(void)
#endif

/**
 * @brief   Fast IRQ handler function declaration.
 * @details In the compact mode there is no interrupt class above the kernel,
 *          fast handlers are dispatched like the others.<br>
 *          In the advanced mode the handler is entered directly by the
 *          hardware and returns with @p MRET, it must be installed with
 *          @p qingke_irq_set_fast_vector() and given a priority of the fast
 *          class, it must not be named like a vector.
 * @note    Advanced mode restrictions. A fast handler preempts the kernel
 *          lock zones, so it must not invoke any API that takes or tests the
 *          kernel lock, @p chSysGetStatusAndLockX() and the functions built
 *          on it included: reading the realtime counter is allowed. Work for
 *          the kernel is passed to a regular interrupt, for example by
 *          pending one with @p qingke_irq_force(). The handler must not
 *          change @p mscratch and must return with the stack pointer it
 *          found. The stack it uses is that of whatever it preempted, see
 *          @p PORT_INT_REQUIRED_STACK.
 * @note    @p RISCV_QINGKE_USE_WCH_INTERRUPT_ATTRIBUTE requires the WCH
 *          compiler. Other compilers would only warn about the attribute and
 *          generate a handler that cannot work, so the macro declares the
 *          handler once with that warning turned into an error.
 */
#if (RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE) || defined(__DOXYGEN__)
#ifdef __cplusplus
  #define PORT_FAST_IRQ_HANDLER(id) extern "C" void id(void)

#else
  #define PORT_FAST_IRQ_HANDLER(id) void id(void)
#endif

#elif RISCV_QINGKE_USE_WCH_INTERRUPT_ATTRIBUTE == TRUE
/* Hardware stacking saves the caller-saved registers, the compiler emits no
   register saving and returns with MRET. The first declaration makes any
   compiler that does not know the attribute stop with an error.*/
#ifdef __cplusplus
  #define PORT_FAST_IRQ_HANDLER(id)                                         \
    _Pragma("GCC diagnostic push")                                          \
    _Pragma("GCC diagnostic error \"-Wattributes\"")                        \
    extern "C" __attribute__((interrupt("WCH-Interrupt-fast")))             \
    void id(void);                                                          \
    _Pragma("GCC diagnostic pop")                                           \
    extern "C" __attribute__((interrupt("WCH-Interrupt-fast"))) void id(void)

#else
  #define PORT_FAST_IRQ_HANDLER(id)                                         \
    _Pragma("GCC diagnostic push")                                          \
    _Pragma("GCC diagnostic error \"-Wattributes\"")                        \
    __attribute__((interrupt("WCH-Interrupt-fast"))) void id(void);         \
    _Pragma("GCC diagnostic pop")                                           \
    __attribute__((interrupt("WCH-Interrupt-fast"))) void id(void)
#endif

#else
/* Same result with any GCC: a stub calls the handler body and returns with
   MRET, hardware stacking saves the caller-saved registers.*/
#ifdef __cplusplus
  #define PORT_FAST_IRQ_HANDLER(id)                                         \
    extern "C" __attribute__((used)) void id##_body(void);                 \
    extern "C" __attribute__((naked, used, aligned(4))) void id(void) {    \
      __asm__ ("call    " #id "_body\n\tmret");                          \
    }                                                                       \
    extern "C" void id##_body(void)

#else
  #define PORT_FAST_IRQ_HANDLER(id)                                         \
    __attribute__((used)) void id##_body(void);                            \
    __attribute__((naked, used, aligned(4))) void id(void) {               \
      __asm__ ("call    " #id "_body\n\tmret");                          \
    }                                                                       \
    void id##_body(void)
#endif
#endif

/**
 * @brief   Performs a context switch between two threads.
 * @details This is the most critical code in any port, this function
 *          is responsible for the context switch between 2 threads.
 * @note    The implementation of this code affects <b>directly</b> the context
 *          switch performance so optimize here as much as you can.
 * @note    The stack check is a software check of the stack pointer
 *          against the working area base of the thread being switched
 *          out, the port does not use the PMP of the cores that have one.
 *
 * @param[in] ntp       the thread to be switched in
 * @param[in] otp       the thread to be switched out
 */
#if (CH_DBG_ENABLE_STACK_CHECK == FALSE) || defined(__DOXYGEN__)
  #define port_switch(ntp, otp) __port_switch(ntp, otp)

#else
  #define port_switch(ntp, otp) do {                                        \
    uintptr_t _sp, _base;                                                   \
    __asm__ volatile ("mv %0, sp" : "=r"(_sp));                            \
    _base = (uintptr_t)(otp)->wabase;                                       \
    if ((_sp & (uintptr_t)(PORT_STACK_ALIGN - 1U)) != (uintptr_t)0) {       \
      chSysHalt("stack misaligned");                                       \
    }                                                                       \
    if ((_sp < _base) || ((_sp - _base) < (uintptr_t)PORT_INTCTX_SIZE)) {   \
      chSysHalt("stack overflow");                                         \
    }                                                                       \
    __port_switch(ntp, otp);                                               \
  } while (false)
#endif

/**
 * @brief   Returns a word representing a critical section status.
 *
 * @return              The critical section status.
 */
#define port_get_lock_status() __port_get_lock_status()

/**
 * @brief   Determines if in a critical section.
 *
 * @param[in] sts       status word returned by @p port_get_lock_status()
 * @return              The current status.
 * @retval false        if running outside a critical section.
 * @retval true         if running within a critical section.
 */
#if (RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE) || defined(__DOXYGEN__)
#define port_is_locked(sts) !__port_irq_enabled(sts)
#else
#define port_is_locked(sts) ((sts) != (syssts_t)0)
#endif

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if !defined(_FROM_ASM_)

extern bool __port_isr_locked;

#ifdef __cplusplus
extern "C" {
#endif
  void port_init(os_instance_t *oip);
  void __port_switch(thread_t *ntp, thread_t *otp);
  void __port_thread_start(void);
  void __port_switch_from_isr(void);
  void __port_exit_from_isr(void);
  void __port_irq_entry(void);
  void __port_exc_entry(void);
  void __port_unhandled_exception(uint32_t mcause, uint32_t mepc,
                                  uint32_t mtval);
#ifdef __cplusplus
}
#endif

/*===========================================================================*/
/* Module inline functions.                                                  */
/*===========================================================================*/

/**
 * @brief   Returns a word encoding the current interrupts status.
 *
 * @return              The interrupts status.
 */
static inline syssts_t __port_get_irq_status(void) {
  syssts_t sts;

  __asm__ volatile ("csrr %0, mstatus" : "=r"(sts));

  return sts;
}

/**
 * @brief   Checks the interrupt status.
 *
 * @param[in] sts       the interrupt status word
 *
 * @return              The interrupt status.
 * @retval false        the word specified a disabled interrupts status.
 * @retval true         the word specified an enabled interrupts status.
 */
static inline bool __port_irq_enabled(syssts_t sts) {

  return (sts & MSTATUS_MIE) != 0U;
}

/**
 * @brief   Determines the current execution context.
 * @note    The PFIC reports the interrupts nesting status, it is zero in
 *          thread context, the post-interrupt rescheduling code included.
 *
 * @return              The execution context.
 * @retval false        not running in ISR mode.
 * @retval true         running in ISR mode.
 */
static inline bool port_is_isr_context(void) {

  return (QINGKE_PFIC(QINGKE_PFIC_GISR) &
          QINGKE_PFIC_GISR_NESTSTA_MASK) != 0U;
}

/**
 * @brief   Kernel-lock action.
 * @details Compact mode: interrupts are disabled globally.<br>
 *          Advanced mode: the PFIC threshold is raised to the kernel level,
 *          the fast class stays enabled.
 * @note    Compact mode: the reference manual asks for a @p fence.i after
 *          masking the interrupts through a CSR. It is used on the cores
 *          that set @p RISCV_QINGKE_MASK_FENCE. On the CH32V205 and on the
 *          CH32V407 it is not: measured with an interrupt swept in single
 *          cycle steps across the instruction, from RAM and from flash, at
 *          8 and at 192MHz on the first and at 200MHz on the second, no
 *          interrupt is taken after it.
 */
static inline void port_lock(void) {

#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE
  __asm__ volatile ("csrci mstatus, 8" __QINGKE_MASK_FENCE : : : "memory");
#else
  /* Measured on a CH32V205: a pending interrupt of the kernel class can
     still be taken during the two instruction slots that follow the
     threshold write, the padding makes that equivalent to an interrupt
     arrived just before the lock. The same on a CH32V407 at 200MHz, from
     RAM and from flash: one instruction at most is executed between the
     write and the interrupt, two if peripheral accesses precede the write.
     Handlers never change the threshold and the reschedule code saves and
     restores the one of the preempted thread, which is already raised in
     that case.*/
  QINGKE_PFIC(QINGKE_PFIC_ITHRESDR) = RISCV_QINGKE_KERNEL_THRESHOLD;
  __asm__ volatile ("nop\n\tnop" : : : "memory");
#endif
}

/**
 * @brief   Kernel-unlock action.
 * @details Compact mode: interrupts are enabled globally.<br>
 *          Advanced mode: the PFIC threshold is cleared.
 */
static inline void port_unlock(void) {

#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE
  __asm__ volatile ("csrsi mstatus, 8" : : : "memory");
#else
  __asm__ volatile ("" : : : "memory");
  QINGKE_PFIC(QINGKE_PFIC_ITHRESDR) = 0U;
#endif
}

/**
 * @brief   Returns a word representing a critical section status.
 * @details Compact mode: in thread context the status is the @p mstatus
 *          register. Handlers cannot be preempted whether or not they hold
 *          the kernel lock, there the lock state is the one tracked by
 *          @p port_lock_from_isr() and it is reported in the MIE
 *          position.<br>
 *          Advanced mode: in thread context the status is the PFIC
 *          threshold, with bit zero set when interrupts are globally
 *          disabled, which is reported as locked like the compact mode
 *          does. In regular handlers it is the tracked lock state.
 *
 * @return              The critical section status.
 */
static inline syssts_t __port_get_lock_status(void) {
  syssts_t sts;

#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE
  sts = __port_get_irq_status();
  if (port_is_isr_context()) {
    if (__port_isr_locked) {
      sts &= ~(syssts_t)MSTATUS_MIE;
    }
    else {
      sts |= (syssts_t)MSTATUS_MIE;
    }
  }
#else
  if (port_is_isr_context()) {
    sts = __port_isr_locked ? (syssts_t)RISCV_QINGKE_KERNEL_THRESHOLD :
                              (syssts_t)0;
  }
  else {
    sts = (syssts_t)QINGKE_PFIC(QINGKE_PFIC_ITHRESDR);
    if (!__port_irq_enabled(__port_get_irq_status())) {
      sts |= (syssts_t)1;
    }
  }
#endif

  return sts;
}

/**
 * @brief   Kernel-lock action from an interrupt handler.
 * @details Handlers of the kernel class never preempt each other: in the
 *          compact mode interrupts nesting is off, in the advanced mode
 *          they share one preemption level. Only the logical lock state is
 *          recorded.
 * @note    A handler must change neither @p MIE nor the threshold.
 */
static inline void port_lock_from_isr(void) {

  __port_isr_locked = true;
  __asm__ volatile ("" : : : "memory");
}

/**
 * @brief   Kernel-unlock action from an interrupt handler.
 * @details Nothing changes in the hardware until the handler returns.
 */
static inline void port_unlock_from_isr(void) {

  __asm__ volatile ("" : : : "memory");
  __port_isr_locked = false;
}

/**
 * @brief   Disables all the interrupt sources.
 * @note    In this port it disables all the interrupt sources by clearing
 *          the MIE bit in mstatus.
 */
static inline void port_disable(void) {

  __asm__ volatile ("csrci mstatus, 8" __QINGKE_MASK_FENCE : : : "memory");
}

/**
 * @brief   Disables the interrupt sources below kernel-level priority.
 * @note    Compact mode: there is no interrupt class above the kernel, this
 *          is identical to @p port_disable().<br>
 *          Advanced mode: the threshold is raised and @p MIE is set, the
 *          fast class is enabled.
 */
static inline void port_suspend(void) {

#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == TRUE
  __asm__ volatile ("csrci mstatus, 8" __QINGKE_MASK_FENCE : : : "memory");
#else
  QINGKE_PFIC(QINGKE_PFIC_ITHRESDR) = RISCV_QINGKE_KERNEL_THRESHOLD;
  __asm__ volatile ("nop\n\tnop\n\tcsrsi mstatus, 8" : : : "memory");
#endif
}

/**
 * @brief   Enables all the interrupt sources.
 * @note    In this port it enables all the interrupt sources by setting
 *          the MIE bit in mstatus, in the advanced mode after clearing the
 *          PFIC threshold.
 */
static inline void port_enable(void) {

#if RISCV_QINGKE_SIMPLIFIED_PRIORITY == FALSE
  /* From the suspended state this write is what lets the kernel class in,
     everything done before it must be in memory.*/
  __asm__ volatile ("" : : : "memory");
  QINGKE_PFIC(QINGKE_PFIC_ITHRESDR) = 0U;
#endif
  __asm__ volatile ("csrsi mstatus, 8" : : : "memory");
}

/**
 * @brief   Enters an architecture-dependent IRQ-waiting mode.
 * @details The function is meant to return when an interrupt becomes pending.
 *          The simplest implementation is an empty function or macro but this
 *          would not take advantage of architecture-specific power saving
 *          modes.
 * @note    Implemented as an inlined @p WFI instruction.
 */
static inline void port_wait_for_interrupt(void) {

#if RISCV_ENABLE_WFI_IDLE == TRUE
  __asm__ volatile ("wfi");
#endif
}

/**
 * @brief   Initialization of the base part of a thread context.
 * @details This function initializes those context fields which must be
 *          valid also for thread objects representing already-running
 *          execution flows (the boot thread of each instance), which do
 *          not go through the full creation path. Only fields which are
 *          read before being ever written by a context switch belong
 *          here.
 * @note    It is also invoked by @p port_setup_context() as part of the
 *          full context initialization.
 *
 * @param[out] ctxp     pointer to the port-dependent context structure
 */
static inline void port_setup_context_base(struct port_context *ctxp) {

  (void)ctxp;
}

/**
 * @brief   Platform dependent thread context setup.
 * @details This function is invoked by the thread creation APIs in order
 *          to initialize the port-dependent part of the thread context.
 *
 * @param[out] ctxp     pointer to the port-dependent context structure
 * @param[in] wbase     working area base address
 * @param[in] wtop      working area top address
 * @param[in] pf        thread function pointer
 * @param[in] arg       thread function argument
 */
static inline void port_setup_context(struct port_context *ctxp,
                                      void *wbase, void *wtop,
                                      void (*pf)(void *), void *arg) {

  port_setup_context_base(ctxp);

  (void)wbase;

  ctxp->sp = (struct port_intctx *)(void *)((uint8_t *)wtop -
                                            sizeof (struct port_intctx));
  ctxp->sp->s0 = (uint32_t)pf;
  ctxp->sp->s1 = (uint32_t)arg;
  ctxp->sp->ra = (uint32_t)__port_thread_start;
}

/**
 * @brief   Returns the current value of the realtime counter.
 * @note    The counter is the core SysTick, started by @p port_init().
 *
 * @return              The realtime counter value.
 */
#if !defined(port_rt_get_counter_value)
static inline rtcnt_t port_rt_get_counter_value(void) {

  return (rtcnt_t)QINGKE_STK(QINGKE_STK_CNT);
}
#endif

#endif /* !defined(_FROM_ASM_) */

/*===========================================================================*/
/* Module late inclusions.                                                   */
/*===========================================================================*/

#if !defined(_FROM_ASM_)

#if CH_CFG_ST_TIMEDELTA > 0
#include "chcore_timer.h"
#endif /* CH_CFG_ST_TIMEDELTA > 0 */

#endif /* !defined(_FROM_ASM_) */

#endif /* CHCORE_H */

/** @} */
