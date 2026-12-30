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
 * @file    ARMv6-M/chcore.h
 * @brief   ARMv6-M port macros and structures.
 *
 * @addtogroup ARMV6M_CORE
 * @{
 */

#ifndef CHCORE_H
#define CHCORE_H

/**
 * @brief   Registry debugger architecture and port ID.
 * @note    Identifiers are assigned in @ref registry_debug_abi.
 */
#define PORT_REGISTRY_ARCH              2U
#define PORT_REGISTRY_ID                1U

/* Inclusion of the Cortex-Mx implementation specific parameters.*/
#include "cmparams.h"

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

#elif defined(__ICCARM__)
#define PORT_COMPILER_NAME              "IAR"

#elif defined(__CC_ARM)
#define PORT_COMPILER_NAME              "RVCT"

#else
#error "unsupported compiler"
#endif

#endif /* !defined(_FROM_ASM_) */
/** @} */

/**
 * @name    Port Capabilities and Constants
 * @{
 */
#define PORT_SUPPORTS_RT                FALSE

/**
 * @brief   Natural alignment constant.
 * @note    It is the minimum alignment for pointer-size variables.
 */
#define PORT_NATURAL_ALIGN              sizeof (void *)

/**
 * @brief   Stack initial alignment constant.
 * @note    It is the alignment required for the initial stack pointer,
 *          must be a multiple of sizeof (port_stkline_t).
 */
#define PORT_STACK_ALIGN                8U

/**
 * @brief   Working Areas alignment constant.
 * @note    It is the alignment required for the initial stack pointer,
 *          must be a multiple of sizeof (port_stkline_t).
 */
#define PORT_WORKING_AREA_ALIGN         8U
/** @} */

/**
 * @name    Priority Ranges
 * @{
 */
/**
 * @brief   Disabled value for BASEPRI register.
 */
#define CORTEX_BASEPRI_DISABLED         0U

/**
 * @brief   Total priority levels.
 */
#define CORTEX_PRIORITY_LEVELS          (1U << CORTEX_PRIORITY_BITS)

/**
 * @brief   Minimum priority level.
 * @details This minimum priority level is calculated from the number of
 *          priority bits supported by the specific Cortex-Mx implementation.
 */
#define CORTEX_MINIMUM_PRIORITY         (CORTEX_PRIORITY_LEVELS - 1)

/**
 * @brief   Maximum priority level.
 * @details The maximum allowed priority level is always zero.
 */
#define CORTEX_MAXIMUM_PRIORITY         0U

/**
 * @brief   PendSV priority level.
 * @note    This priority is enforced to be equal to @p 0,
 *          this handler always has the highest priority that cannot preempt
 *          the kernel.
 */
#define CORTEX_PRIORITY_PENDSV          0

/**
 * @brief   Priority level to priority mask conversion macro.
 */
#define CORTEX_PRIO_MASK(n)                                                 \
  ((n) << (8U - (unsigned)CORTEX_PRIORITY_BITS))
/** @} */

/*===========================================================================*/
/* Module pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @brief   Stack size for the system idle thread.
 * @details This size depends on the idle thread implementation, usually
 *          the idle thread should take no more space than those reserved
 *          by @p PORT_INT_REQUIRED_STACK.
 * @note    In this port it is set to 64 because the idle thread does have
 *          a stack frame when compiling without optimizations and the
 *          post-IRQ @p chSchDoPreemption() call chain runs on the stack
 *          of the preempted idle thread. You may reduce this value to
 *          zero when compiling with optimizations.
 */
#if !defined(PORT_IDLE_THREAD_STACK_SIZE)
#define PORT_IDLE_THREAD_STACK_SIZE     64
#endif

/**
 * @brief   Per-thread stack overhead for interrupts servicing.
 * @details This constant is used in the calculation of the correct working
 *          area size.
 * @note    In this port this value is conservatively set to 80 because the
 *          post-IRQ @p chSchDoPreemption() call chain runs on the stack of
 *          the preempted thread and it is deeper with compiler optimizations
 *          disabled. The value can be reduced when compiler optimizations
 *          are enabled.
 */
#if !defined(PORT_INT_REQUIRED_STACK)
#define PORT_INT_REQUIRED_STACK         80
#endif

/**
 * @brief   Alternate preemption method.
 * @details Activating this option will make the Kernel use the PendSV
 *          handler for preemption instead of the NMI handler.
 */
#ifndef CORTEX_ALTERNATE_SWITCH
#define CORTEX_ALTERNATE_SWITCH         FALSE
#endif

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(CH_CUSTOMER_LIC_PORT_CM0)
  #error "CH_CUSTOMER_LIC_PORT_CM0 not defined"
#endif

#if CH_CUSTOMER_LIC_PORT_CM0 == FALSE
  #error "ChibiOS Cortex-M0 port not licensed"
#endif

/* Handling a GCC problem impacting ARMv6-M.*/
#if defined(__GNUC__) && !defined(PORT_IGNORE_GCC_VERSION_CHECK)
  #if (__GNUC__ > 5) && (__GNUC__ < 10)
    #define GCC_VERSION (__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__)
    #if (__GNUC__ == 7) && (GCC_VERSION >= 70500)
    #elif (__GNUC__ == 8) && (GCC_VERSION >= 80400)
    #elif (__GNUC__ == 9) && (GCC_VERSION >= 90300)
    #else
      #warning "This compiler has a know problem with Cortex-M0, see GCC bugs: 88167, 88656."
    #endif
  #endif
#endif

/* Inclusion of SMP support, if enabled.*/
#if (CH_CFG_SMP_MODE == TRUE) || defined(__DOXYGEN__)
#if !defined(_FROM_ASM_)
#if !defined(__CHIBIOS_RT__)
#error "SMP is supported in RT only"
#endif

#include "chcoresmp.h"

#if !defined(PORT_CORES_NUMBER)
#error "PORT_CORES_NUMBER not defined in chcoresmp.h"
#endif

#endif
#else /* CH_CFG_SMP_MODE != TRUE */
#endif /* CH_CFG_SMP_MODE != TRUE */

/**
 * @brief   Enables the use of the WFI instruction in the idle thread loop.
 * @note    The SMP support, included above, can have a different default.
 */
#if !defined(CORTEX_ENABLE_WFI_IDLE)
#define CORTEX_ENABLE_WFI_IDLE          FALSE
#endif

/**
 * @name    Architecture
 * @{
 */
/**
 * @brief   Macro defining a generic ARM architecture.
 */
#define PORT_ARCHITECTURE_ARM

/**
 * @brief   Macro defining the specific ARM architecture.
 */
#define PORT_ARCHITECTURE_ARM_V6M

/**
 * @brief   Name of the implemented architecture.
 */
#define PORT_ARCHITECTURE_NAME          "ARMv6-M"

#if ((CORTEX_MODEL == 0) && !defined(__CORE_CM0PLUS_H_DEPENDANT)) ||        \
    defined(__DOXYGEN__)

  /**
   * @brief   Name of the architecture variant.
   */
  #define PORT_CORE_VARIANT_NAME        "Cortex-M0"

#elif (CORTEX_MODEL == 0) && defined(__CORE_CM0PLUS_H_DEPENDANT)
  #define PORT_CORE_VARIANT_NAME        "Cortex-M0+"

#else
  #error "unknown ARMv6-M variant"
#endif

/**
 * @brief   Port-specific information string.
 */
#if (CH_CFG_SMP_MODE == TRUE) || defined(__DOXYGEN__)
  #if (CORTEX_ALTERNATE_SWITCH == FALSE) || defined(__DOXYGEN__)
    #define PORT_INFO                   "Preemption through NMI (SMP)"
  #else
    #define PORT_INFO                   "Preemption through PendSV (SMP)"
  #endif
#else
  #if (CORTEX_ALTERNATE_SWITCH == FALSE) || defined(__DOXYGEN__)
    #define PORT_INFO                   "Preemption through NMI"
  #else
    #define PORT_INFO                   "Preemption through PendSV"
  #endif
#endif
/** @} */

/**
 * @brief   Maximum usable priority for normal ISRs.
 */
#if (CORTEX_ALTERNATE_SWITCH == TRUE) || defined(__DOXYGEN__)
  #define CORTEX_MAX_KERNEL_PRIORITY    1
#else
  #define CORTEX_MAX_KERNEL_PRIORITY    0
#endif

/*===========================================================================*/
/* Module data structures and types.                                         */
/*===========================================================================*/

/* The following code is not processed when the file is included from an
   asm module.*/
#if !defined(_FROM_ASM_)

/**
 * @brief   Interrupt saved context.
 * @details This structure represents the stack frame saved during a
 *          preemption-capable interrupt handler.
 * @note    It is implemented to match the Cortex-Mx exception context.
 */
struct port_extctx {
  uint32_t      r0;
  uint32_t      r1;
  uint32_t      r2;
  uint32_t      r3;
  uint32_t      r12;
  uint32_t      lr_thd;
  uint32_t      pc;
  uint32_t      xpsr;
};

/**
 * @brief   System saved context.
 * @details This structure represents the inner stack frame during a context
 *          switch.
 */
struct port_intctx {
  uint32_t      r8;
  uint32_t      r9;
  uint32_t      r10;
  uint32_t      r11;
  uint32_t      r4;
  uint32_t      r5;
  uint32_t      r6;
  uint32_t      r7;
  uint32_t      lr;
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

/*===========================================================================*/
/* Module macros.                                                            */
/*===========================================================================*/

#if !defined(_FROM_ASM_) && defined(__CHIBIOS_RT__)
#if CH_CFG_USE_REGISTRY == TRUE

/**
 * @brief   Port fields appended to the RT8 registry descriptor.
 * @details Offsets and sizes count bytes. Absent offsets use
 *          CH_REGISTRY_OFFSET_NONE. The binary layout and context validity
 *          rules are specified in @ref registry_debug_abi.
 */
#define PORT_REGISTRY_HEADER                                                \
  struct {                                                                  \
    uint16_t flags;              /**< @brief FPU/MPU context enabled flags. */\
    uint16_t ctx_sp;             /**< @brief Saved stack pointer.           */\
    uint16_t ctx_regs;           /**< @brief Inline registers, else on stack.*/\
    uint16_t int_r4;             /**< @brief R4..R7 group.                  */\
    uint16_t int_r8;             /**< @brief R8..R11 group.                 */\
    uint16_t int_lr;             /**< @brief Software resume address.       */\
    uint16_t int_exc_return;     /**< @brief Exception return value.        */\
    uint16_t int_control;        /**< @brief CONTROL.                       */\
    uint16_t int_basepri;        /**< @brief BASEPRI.                       */\
    uint16_t int_psplim;         /**< @brief PSPLIM.                        */\
    uint16_t int_s16;            /**< @brief S16..S31 group.                */\
    uint16_t int_fpscr;          /**< @brief Software-saved FPSCR.          */\
    uint16_t extctxsize;         /**< @brief Maximum exception frame size. */\
    uint16_t ext_r0;             /**< @brief R0..R3 group.                  */\
    uint16_t ext_r12;            /**< @brief R12.                           */\
    uint16_t ext_lr;             /**< @brief Thread LR.                     */\
    uint16_t ext_pc;             /**< @brief Thread PC.                     */\
    uint16_t ext_xpsr;           /**< @brief Thread xPSR.                   */\
    uint16_t ext_s0;             /**< @brief S0..S15 group.                 */\
    uint16_t ext_fpscr;          /**< @brief Hardware-saved FPSCR.          */\
    uint16_t fpumode;            /**< @brief 0 disabled, 1 always, 2 active. */\
    uint16_t ctx_regions;        /**< @brief MPU table pointer in context.  */\
    uint16_t regionsnum;         /**< @brief Switched region count, 0 if none.*/\
    uint16_t regionsize;         /**< @brief Entry size, 0 if no regions.    */\
    uint16_t region_rbar;        /**< @brief RBAR offset within an entry.   */\
    uint16_t region_attr;        /**< @brief RASR/RLAR offset within entry.  */\
  } port;

/** @brief Constant initializer for the port registry fields. */
#define PORT_REGISTRY_INITIALIZER                                           \
  {                                                                         \
    .flags          = (uint16_t)0U,                                         \
    .ctx_sp         = (uint16_t)offsetof(struct port_context, sp),          \
    .ctx_regs       = (uint16_t)CH_REGISTRY_OFFSET_NONE,                    \
    .int_r4         = (uint16_t)offsetof(struct port_intctx, r4),           \
    .int_r8         = (uint16_t)offsetof(struct port_intctx, r8),           \
    .int_lr         = (uint16_t)offsetof(struct port_intctx, lr),           \
    .int_exc_return = (uint16_t)CH_REGISTRY_OFFSET_NONE,                    \
    .int_control    = (uint16_t)CH_REGISTRY_OFFSET_NONE,                    \
    .int_basepri    = (uint16_t)CH_REGISTRY_OFFSET_NONE,                    \
    .int_psplim     = (uint16_t)CH_REGISTRY_OFFSET_NONE,                    \
    .int_s16        = (uint16_t)CH_REGISTRY_OFFSET_NONE,                    \
    .int_fpscr      = (uint16_t)CH_REGISTRY_OFFSET_NONE,                    \
    .extctxsize     = (uint16_t)sizeof (struct port_extctx),                \
    .ext_r0         = (uint16_t)offsetof(struct port_extctx, r0),           \
    .ext_r12        = (uint16_t)offsetof(struct port_extctx, r12),          \
    .ext_lr         = (uint16_t)offsetof(struct port_extctx, lr_thd),       \
    .ext_pc         = (uint16_t)offsetof(struct port_extctx, pc),           \
    .ext_xpsr       = (uint16_t)offsetof(struct port_extctx, xpsr),         \
    .ext_s0         = (uint16_t)CH_REGISTRY_OFFSET_NONE,                    \
    .ext_fpscr      = (uint16_t)CH_REGISTRY_OFFSET_NONE,                    \
    .fpumode        = (uint16_t)0U,                                         \
    .ctx_regions    = (uint16_t)CH_REGISTRY_OFFSET_NONE,                    \
    .regionsnum     = (uint16_t)0U,                                         \
    .regionsize     = (uint16_t)0U,                                         \
    .region_rbar    = (uint16_t)CH_REGISTRY_OFFSET_NONE,                    \
    .region_attr    = (uint16_t)CH_REGISTRY_OFFSET_NONE                     \
  }

/* Every exported context offset must fit below the absent sentinel.*/
__CH_STATIC_ASSERT(port_registry_context_sizes,
  ((sizeof (struct port_extctx) <= (size_t)UINT16_MAX) &&
   (sizeof (struct port_intctx) <= (size_t)UINT16_MAX) &&
   (sizeof (struct port_context) <= (size_t)UINT16_MAX)));

#endif /* CH_CFG_USE_REGISTRY == TRUE */
#endif /* !defined(_FROM_ASM_) && defined(__CHIBIOS_RT__) */

/**
 * @brief   Priority level verification macro.
 */
#define PORT_IRQ_IS_VALID_PRIORITY(n)                                       \
  (((n) >= 0U) && ((n) < CORTEX_PRIORITY_LEVELS))

/**
 * @brief   Priority level verification macro.
 */
#define PORT_IRQ_IS_VALID_KERNEL_PRIORITY(n)                                \
  (((n) >= CORTEX_MAX_KERNEL_PRIORITY) && ((n) < CORTEX_PRIORITY_LEVELS))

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
                         ((size_t)(n)) + ((size_t)(PORT_INT_REQUIRED_STACK)))

/**
 * @brief   Debug check for the IRQ priority reservation.
 * @details Under the alternate (@p PendSV based) switch the priority level
 *          @p CORTEX_PRIORITY_PENDSV is reserved to @p PendSV. An IRQ
 *          running below @p CORTEX_MAX_KERNEL_PRIORITY would tie with
 *          @p PendSV and break the context switch atomicity. The running
 *          vector is taken from the @p IPSR, covering external interrupts
 *          and the settable system handlers (@p SysTick, @p SVCall).
 * @note    Effective only with assertions enabled and the alternate switch;
 *          compiled out otherwise. On failure the panic reports the
 *          offending handler name through @p chDbgAssert().
 */
#if (CORTEX_ALTERNATE_SWITCH == TRUE) || defined(__DOXYGEN__)
#define PORT_CHECK_IRQ_PRIORITY()                                           \
  chDbgAssert(NVIC_GetPriority((IRQn_Type)((int32_t)__get_IPSR() - 16)) >=  \
              (uint32_t)CORTEX_MAX_KERNEL_PRIORITY,                         \
              "IRQ priority reserved to PendSV")
#else
#define PORT_CHECK_IRQ_PRIORITY()
#endif

/**
 * @brief   IRQ prologue code.
 * @details This macro must be inserted at the start of all IRQ handlers
 *          enabled to invoke system APIs.
 * @note    On GCC/Clang/armclang the @p EXC_RETURN value (entry @p LR) is no
 *          longer captured here: it is delivered as the @p _saved_lr argument
 *          of the handler body by the trampoline emitted in
 *          @p PORT_IRQ_HANDLER(). See that macro for the rationale.
 */
#if defined(__GNUC__) || defined(__DOXYGEN__)
  #define PORT_IRQ_PROLOGUE()                                               \
    PORT_CHECK_IRQ_PRIORITY()
#elif defined(__ICCARM__)
  #define PORT_IRQ_PROLOGUE()                                               \
    uint32_t _saved_lr = (uint32_t)__get_LR();                              \
    PORT_CHECK_IRQ_PRIORITY()
#elif defined(__CC_ARM)
  #define PORT_IRQ_PROLOGUE()                                               \
    uint32_t _saved_lr = (uint32_t)__return_address();                      \
    PORT_CHECK_IRQ_PRIORITY()
#endif

/**
 * @brief   IRQ epilogue code.
 * @details This macro must be inserted at the end of all IRQ handlers
 *          enabled to invoke system APIs.
 */
#define PORT_IRQ_EPILOGUE() __port_irq_epilogue(_saved_lr)

/**
 * @brief   IRQ handler function declaration.
 * @note    @p id can be a function name or a vector number depending on the
 *          port implementation.
 * @details On GCC/Clang/armclang the vector is emitted as a tiny @p naked
 *          trampoline that captures the @p EXC_RETURN value from @p LR into
 *          the first argument and tail-branches (via @p BX, which leaves
 *          @p LR untouched) to the actual handler body. The body receives
 *          @p EXC_RETURN as the @p _saved_lr argument used by
 *          @p PORT_IRQ_EPILOGUE().
 *          @n@n
 *          Capturing @p LR in the very first instruction of the vector, in a
 *          dedicated non-foldable trampoline, makes the @p EXC_RETURN value
 *          immune to @p -fipa-icf (identical-code folding, on at @p -O2 /
 *          @p -Os). ICF can fold two byte-identical handler bodies and turn
 *          one vector into a @p "push @p {lr}; @p bl @p body; @p pop @p {pc}"
 *          thunk; the previous @p __builtin_return_address(0) capture then
 *          read an @p LR already clobbered by that @p bl, corrupting the
 *          outermost-ISR test in @p __port_irq_epilogue() and dropping a
 *          required reschedule on nested interrupts. The trampoline never
 *          uses @p bl and reads @p LR before anything can clobber it, so the
 *          captured value is correct even if the body (or the trampoline
 *          itself) is folded.
 *          @n@n
 *          The body is reached with @p "ldr/bx" rather than a plain @p b
 *          because the linker may place the body outside the @p +/-2KB range
 *          of the only unconditional Thumb branch available on ARMv6-M. The
 *          address literal is emitted immediately after the trampoline so the
 *          Thumb-1 literal load is independent of assembler pool placement.
 *          @n@n
 *          The body must have external linkage. The trampoline reaches it
 *          only through the assembler name in the @p ".word" literal, and a
 *          reference that lives inside inline assembly is invisible to the
 *          compiler and, critically, to the LTO partitioner. With a @p static
 *          body GCC is free to place the body and the trampoline in different
 *          @p ltrans partitions, or to privatise the local symbol under a new
 *          name; the literal then has nothing to bind to and the link fails
 *          with @p "undefined @p reference" as soon as an image grows large
 *          enough for @p -flto to split it.
 *          @p __attribute__((used)) only pins the body against dead-code
 *          elimination, it does not make the asm-only reference visible: do
 *          not re-add @p static here. @p PORT_IRQ_HANDLER_LINKAGE keeps the
 *          assembler name unmangled when a handler is compiled as C++.
 *          @n@n
 *          Because that linkage publishes one global symbol per handler, the
 *          body is deliberately named @p __port_irq_body_<id> rather than
 *          @p <id>_isr, keeping it in the implementation-reserved namespace
 *          already used by @p __port_irq_epilogue() and the other port
 *          internals so it cannot collide with an application symbol. The
 *          name is part of the macro contract: the forward declaration, the
 *          definition and the @p ".word" literal must be kept in step.
 */
#if defined(__GNUC__) || defined(__DOXYGEN__)
  #ifdef __cplusplus
    #define PORT_IRQ_HANDLER_LINKAGE extern "C"
  #else
    #define PORT_IRQ_HANDLER_LINKAGE
  #endif
  #define PORT_IRQ_HANDLER(id)                                              \
    PORT_IRQ_HANDLER_LINKAGE __attribute__((used))                         \
    void __port_irq_body_##id(uint32_t _saved_lr);                         \
    PORT_IRQ_HANDLER_LINKAGE __attribute__((naked, used))                  \
    void id(void) {                                                        \
      __asm volatile ("mov   r0, lr            \n\t"                       \
                      "ldr   r1, 1f            \n\t"                       \
                      "bx    r1                \n\t"                       \
                      ".balign 4               \n\t"                       \
                      "1: .word __port_irq_body_" #id "\n\t");             \
    }                                                                      \
    PORT_IRQ_HANDLER_LINKAGE __attribute__((used))                         \
    void __port_irq_body_##id(uint32_t _saved_lr)
#else /* IAR (__ICCARM__) / ARMCC5 (__CC_ARM): EXC_RETURN captured in the
         prologue via a compiler intrinsic; no trampoline.
         TODO: verify whether these toolchains' duplicate-function merging
         can produce the same EXC_RETURN hazard and, if so, add an
         equivalent trampoline. */
  #ifdef __cplusplus
    #define PORT_IRQ_HANDLER(id) extern "C" void id(void)
  #else
    #define PORT_IRQ_HANDLER(id) void id(void)
  #endif
#endif

/**
 * @brief   Fast IRQ handler function declaration.
 * @note    @p id can be a function name or a vector number depending on the
 *          port implementation.
 */
#ifdef __cplusplus
  #define PORT_FAST_IRQ_HANDLER(id) extern "C" void id(void)
#else
  #define PORT_FAST_IRQ_HANDLER(id) void id(void)
#endif

/**
 * @brief   Performs a context switch between two threads.
 * @details This is the most critical code in any port, this function
 *          is responsible for the context switch between 2 threads.
 * @note    The implementation of this code affects <b>directly</b> the context
 *          switch performance so optimize here as much as you can.
 *
 * @param[in] ntp       the thread to be switched in
 * @param[in] otp       the thread to be switched out
 */
#if (CH_DBG_ENABLE_STACK_CHECK == FALSE) || defined(__DOXYGEN__)
  #define port_switch(ntp, otp) __port_switch(ntp, otp)
#else
  #define port_switch(ntp, otp) do {                                        \
    struct port_intctx *r13 = (struct port_intctx *)__get_PSP();            \
    if (!MEM_IS_ALIGNED(r13, PORT_STACK_ALIGN)) {                           \
      chSysHalt("stack alignment");                                         \
    }                                                                       \
    if ((stkline_t *)(void *)(r13 - 1) < (otp)->wabase) {                   \
      chSysHalt("stack overflow");                                          \
    }                                                                       \
    __port_switch(ntp, otp);                                                \
  } while (false)
#endif

/**
 * @brief   Returns a word representing a critical section status.
 *
 * @return              The critical section status.
 */
#define port_get_lock_status() __port_get_irq_status()

/**
 * @brief   Determines if in a critical section.
 *
 * @param[in] sts       status word returned by @p port_get_lock_status()
 * @return              The current status.
 * @retval false        if running outside a critical section.
 * @retval true         if running within a critical section.
 */
#define port_is_locked(sts) !__port_irq_enabled(sts)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  void port_init(os_instance_t *oip);
  void __port_irq_epilogue(uint32_t lr);
  void __port_switch(thread_t *ntp, thread_t *otp);
  void __port_thread_start(void);
  void __port_switch_from_isr(void);
  void __port_exit_from_isr(void);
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

  return (syssts_t)__get_PRIMASK();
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

  return (sts & (syssts_t)1) == (syssts_t)0;
}

/**
 * @brief   Determines the current execution context.
 *
 * @return              The execution context.
 * @retval false        not running in ISR mode.
 * @retval true         running in ISR mode.
 */
static inline bool port_is_isr_context(void) {

  return (bool)((__get_IPSR() & 0x1FFU) != 0U);
}

/**
 * @brief   Kernel-lock action.
 * @details In this port this function disables interrupts globally.
 */
static inline void port_lock(void) {

  __disable_irq();
#if CH_CFG_SMP_MODE == TRUE
  port_spinlock_take();
#endif
}

/**
 * @brief   Kernel-unlock action.
 * @details In this port this function enables interrupts globally.
 */
static inline void port_unlock(void) {

#if CH_CFG_SMP_MODE == TRUE
  port_spinlock_release();
#endif
  __enable_irq();
}

/**
 * @brief   Kernel-lock action from an interrupt handler.
 * @details In this port this function disables interrupts globally.
 * @note    Same as @p port_lock() in this port.
 */
static inline void port_lock_from_isr(void) {

  port_lock();
}

/**
 * @brief   Kernel-unlock action from an interrupt handler.
 * @details In this port this function enables interrupts globally.
 * @note    Same as @p port_lock() in this port.
 */
static inline void port_unlock_from_isr(void) {

  port_unlock();
}

/**
 * @brief   Disables all the interrupt sources.
 */
static inline void port_disable(void) {

  __disable_irq();
}

/**
 * @brief   Disables the interrupt sources below kernel-level priority.
 */
static inline void port_suspend(void) {

  __disable_irq();
}

/**
 * @brief   Enables all the interrupt sources.
 */
static inline void port_enable(void) {

  __enable_irq();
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

#if CORTEX_ENABLE_WFI_IDLE == TRUE
  __WFI();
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
  ctxp->sp->r4 = (uint32_t)pf;
  ctxp->sp->r5 = (uint32_t)arg;
  ctxp->sp->lr = (uint32_t)__port_thread_start;
}

#endif /* !defined(_FROM_ASM_) */

/*===========================================================================*/
/* Module late inclusions.                                                   */
/*===========================================================================*/

#if !defined(_FROM_ASM_)

#if CH_CFG_ST_TIMEDELTA > 0
#if (CH_CFG_SMP_MODE == TRUE) && (PORT_CORES_NUMBER > 1)
#include "chcoresmp_timer.h"
#else
#include "chcore_timer.h"
#endif
#endif /* CH_CFG_ST_TIMEDELTA > 0 */

#endif /* !defined(_FROM_ASM_) */

#endif /* CHCORE_H */

/** @} */
