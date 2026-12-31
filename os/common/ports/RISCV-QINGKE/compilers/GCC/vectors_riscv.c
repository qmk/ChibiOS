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
 * @file    RISCV-QINGKE/compilers/GCC/vectors_riscv.c
 * @brief   Software vector table for the QingKe PFIC.
 * @details 135 weak VectorXX symbols (ARM NVIC naming for HAL compatibility,
 *          XX is four times the interrupt number in hexadecimal) and the
 *          dispatch table used by the common interrupt entry
 *          @p __port_irq_entry in chcoreasm.S.
 *
 * @addtogroup RISCV_QINGKE_VECTORS
 * @{
 */

#include <stdbool.h>
#include <stdint.h>

#include "rvparams.h"

/*===========================================================================*/
/* Module constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Module pre-compile time settings.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/* The table below ends at one of the vector counts of the supported
   devices.*/
#if (RISCV_NUM_INTERRUPTS != 36) && (RISCV_NUM_INTERRUPTS != 40) &&         \
    (RISCV_NUM_INTERRUPTS != 55) && (RISCV_NUM_INTERRUPTS != 85) &&         \
    (RISCV_NUM_INTERRUPTS != 104) && (RISCV_NUM_INTERRUPTS != 149)
#error "unsupported RISCV_NUM_INTERRUPTS value"
#endif

/*===========================================================================*/
/* Module data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Module local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   Default handler for unhandled interrupts.
 * @note    It is weak, an application can define its own. It has to be a plain
 *          C function, as those written with @p CH_IRQ_HANDLER(), without an
 *          interrupt attribute: the common interrupt entry calls it on the
 *          interrupt stack. It can return, @p mcause holds the number of the
 *          interrupt.
 */
__attribute__((weak))
void _unhandled_irq(void) {

  while (true) {
  }
}

/**
 * @brief   Target of the vectors without a handler.
 * @details An alias is resolved in this file, to the function defined here:
 *          the vectors are aliased to this call and not to
 *          @p _unhandled_irq, or they would ignore a definition of it in
 *          another file.
 */
static void vector_default(void) {

  _unhandled_irq();
}

/*===========================================================================*/
/* Weak VectorXX declarations.                                               */
/* Each is aliased to vector_default so HAL drivers can override them.       */
/*===========================================================================*/

/* IRQ 12 */ void Vector30(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 13 */ void Vector34(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 14 */ void Vector38(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 16 */ void Vector40(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 17 */ void Vector44(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 18 */ void Vector48(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 19 */ void Vector4C(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 20 */ void Vector50(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 21 */ void Vector54(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 22 */ void Vector58(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 23 */ void Vector5C(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 24 */ void Vector60(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 25 */ void Vector64(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 26 */ void Vector68(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 27 */ void Vector6C(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 28 */ void Vector70(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 29 */ void Vector74(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 30 */ void Vector78(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 31 */ void Vector7C(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 32 */ void Vector80(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 33 */ void Vector84(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 34 */ void Vector88(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 35 */ void Vector8C(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 36 */ void Vector90(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 37 */ void Vector94(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 38 */ void Vector98(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 39 */ void Vector9C(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 40 */ void VectorA0(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 41 */ void VectorA4(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 42 */ void VectorA8(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 43 */ void VectorAC(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 44 */ void VectorB0(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 45 */ void VectorB4(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 46 */ void VectorB8(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 47 */ void VectorBC(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 48 */ void VectorC0(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 49 */ void VectorC4(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 50 */ void VectorC8(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 51 */ void VectorCC(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 52 */ void VectorD0(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 53 */ void VectorD4(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 54 */ void VectorD8(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 55 */ void VectorDC(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 56 */ void VectorE0(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 57 */ void VectorE4(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 58 */ void VectorE8(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 59 */ void VectorEC(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 60 */ void VectorF0(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 61 */ void VectorF4(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 62 */ void VectorF8(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 63 */ void VectorFC(void)  __attribute__((weak, alias("vector_default")));
/* IRQ 64 */ void Vector100(void) __attribute__((weak, alias("vector_default")));
/* IRQ 65 */ void Vector104(void) __attribute__((weak, alias("vector_default")));
/* IRQ 66 */ void Vector108(void) __attribute__((weak, alias("vector_default")));
/* IRQ 67 */ void Vector10C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 68 */ void Vector110(void) __attribute__((weak, alias("vector_default")));
/* IRQ 69 */ void Vector114(void) __attribute__((weak, alias("vector_default")));
/* IRQ 70 */ void Vector118(void) __attribute__((weak, alias("vector_default")));
/* IRQ 71 */ void Vector11C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 72 */ void Vector120(void) __attribute__((weak, alias("vector_default")));
/* IRQ 73 */ void Vector124(void) __attribute__((weak, alias("vector_default")));
/* IRQ 74 */ void Vector128(void) __attribute__((weak, alias("vector_default")));
/* IRQ 75 */ void Vector12C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 76 */ void Vector130(void) __attribute__((weak, alias("vector_default")));
/* IRQ 77 */ void Vector134(void) __attribute__((weak, alias("vector_default")));
/* IRQ 78 */ void Vector138(void) __attribute__((weak, alias("vector_default")));
/* IRQ 79 */ void Vector13C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 80 */ void Vector140(void) __attribute__((weak, alias("vector_default")));
/* IRQ 81 */ void Vector144(void) __attribute__((weak, alias("vector_default")));
/* IRQ 82 */ void Vector148(void) __attribute__((weak, alias("vector_default")));
/* IRQ 83 */ void Vector14C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 84 */ void Vector150(void) __attribute__((weak, alias("vector_default")));
/* IRQ 85 */ void Vector154(void) __attribute__((weak, alias("vector_default")));
/* IRQ 86 */ void Vector158(void) __attribute__((weak, alias("vector_default")));
/* IRQ 87 */ void Vector15C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 88 */ void Vector160(void) __attribute__((weak, alias("vector_default")));
/* IRQ 89 */ void Vector164(void) __attribute__((weak, alias("vector_default")));
/* IRQ 90 */ void Vector168(void) __attribute__((weak, alias("vector_default")));
/* IRQ 91 */ void Vector16C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 92 */ void Vector170(void) __attribute__((weak, alias("vector_default")));
/* IRQ 93 */ void Vector174(void) __attribute__((weak, alias("vector_default")));
/* IRQ 94 */ void Vector178(void) __attribute__((weak, alias("vector_default")));
/* IRQ 95 */ void Vector17C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 96 */ void Vector180(void) __attribute__((weak, alias("vector_default")));
/* IRQ 97 */ void Vector184(void) __attribute__((weak, alias("vector_default")));
/* IRQ 98 */ void Vector188(void) __attribute__((weak, alias("vector_default")));
/* IRQ 99 */ void Vector18C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 100 */ void Vector190(void) __attribute__((weak, alias("vector_default")));
/* IRQ 101 */ void Vector194(void) __attribute__((weak, alias("vector_default")));
/* IRQ 102 */ void Vector198(void) __attribute__((weak, alias("vector_default")));
/* IRQ 103 */ void Vector19C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 104 */ void Vector1A0(void) __attribute__((weak, alias("vector_default")));
/* IRQ 105 */ void Vector1A4(void) __attribute__((weak, alias("vector_default")));
/* IRQ 106 */ void Vector1A8(void) __attribute__((weak, alias("vector_default")));
/* IRQ 107 */ void Vector1AC(void) __attribute__((weak, alias("vector_default")));
/* IRQ 108 */ void Vector1B0(void) __attribute__((weak, alias("vector_default")));
/* IRQ 109 */ void Vector1B4(void) __attribute__((weak, alias("vector_default")));
/* IRQ 110 */ void Vector1B8(void) __attribute__((weak, alias("vector_default")));
/* IRQ 111 */ void Vector1BC(void) __attribute__((weak, alias("vector_default")));
/* IRQ 112 */ void Vector1C0(void) __attribute__((weak, alias("vector_default")));
/* IRQ 113 */ void Vector1C4(void) __attribute__((weak, alias("vector_default")));
/* IRQ 114 */ void Vector1C8(void) __attribute__((weak, alias("vector_default")));
/* IRQ 115 */ void Vector1CC(void) __attribute__((weak, alias("vector_default")));
/* IRQ 116 */ void Vector1D0(void) __attribute__((weak, alias("vector_default")));
/* IRQ 117 */ void Vector1D4(void) __attribute__((weak, alias("vector_default")));
/* IRQ 118 */ void Vector1D8(void) __attribute__((weak, alias("vector_default")));
/* IRQ 119 */ void Vector1DC(void) __attribute__((weak, alias("vector_default")));
/* IRQ 120 */ void Vector1E0(void) __attribute__((weak, alias("vector_default")));
/* IRQ 121 */ void Vector1E4(void) __attribute__((weak, alias("vector_default")));
/* IRQ 122 */ void Vector1E8(void) __attribute__((weak, alias("vector_default")));
/* IRQ 123 */ void Vector1EC(void) __attribute__((weak, alias("vector_default")));
/* IRQ 124 */ void Vector1F0(void) __attribute__((weak, alias("vector_default")));
/* IRQ 125 */ void Vector1F4(void) __attribute__((weak, alias("vector_default")));
/* IRQ 126 */ void Vector1F8(void) __attribute__((weak, alias("vector_default")));
/* IRQ 127 */ void Vector1FC(void) __attribute__((weak, alias("vector_default")));
/* IRQ 128 */ void Vector200(void) __attribute__((weak, alias("vector_default")));
/* IRQ 129 */ void Vector204(void) __attribute__((weak, alias("vector_default")));
/* IRQ 130 */ void Vector208(void) __attribute__((weak, alias("vector_default")));
/* IRQ 131 */ void Vector20C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 132 */ void Vector210(void) __attribute__((weak, alias("vector_default")));
/* IRQ 133 */ void Vector214(void) __attribute__((weak, alias("vector_default")));
/* IRQ 134 */ void Vector218(void) __attribute__((weak, alias("vector_default")));
/* IRQ 135 */ void Vector21C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 136 */ void Vector220(void) __attribute__((weak, alias("vector_default")));
/* IRQ 137 */ void Vector224(void) __attribute__((weak, alias("vector_default")));
/* IRQ 138 */ void Vector228(void) __attribute__((weak, alias("vector_default")));
/* IRQ 139 */ void Vector22C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 140 */ void Vector230(void) __attribute__((weak, alias("vector_default")));
/* IRQ 141 */ void Vector234(void) __attribute__((weak, alias("vector_default")));
/* IRQ 142 */ void Vector238(void) __attribute__((weak, alias("vector_default")));
/* IRQ 143 */ void Vector23C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 144 */ void Vector240(void) __attribute__((weak, alias("vector_default")));
/* IRQ 145 */ void Vector244(void) __attribute__((weak, alias("vector_default")));
/* IRQ 146 */ void Vector248(void) __attribute__((weak, alias("vector_default")));
/* IRQ 147 */ void Vector24C(void) __attribute__((weak, alias("vector_default")));
/* IRQ 148 */ void Vector250(void) __attribute__((weak, alias("vector_default")));

/*===========================================================================*/
/* Software vector table.                                                    */
/*===========================================================================*/

/**
 * @brief   Interrupt vector table.
 * @details Indexed by interrupt number, the numbers below 16 belong
 *          to the core: 12 is the SysTick, 13 is the second
 *          SysTick of the dual core devices, 14 is the software interrupt.
 *          Each entry points to a VectorXX handler function. HAL drivers
 *          provide strong overrides via OSAL_IRQ_HANDLER(VectorXX).
 */
void (* const _irq_vectors[RISCV_NUM_INTERRUPTS])(void) = {
  _unhandled_irq, _unhandled_irq, _unhandled_irq, _unhandled_irq,  /*  0- 3 */
  _unhandled_irq, _unhandled_irq, _unhandled_irq, _unhandled_irq,  /*  4- 7 */
  _unhandled_irq, _unhandled_irq, _unhandled_irq, _unhandled_irq,  /*  8-11 */
  Vector30,       Vector34,       Vector38,       _unhandled_irq,  /* 12-15 */
  Vector40,       Vector44,       Vector48,       Vector4C,        /* 16-19 */
  Vector50,       Vector54,       Vector58,       Vector5C,        /* 20-23 */
  Vector60,       Vector64,       Vector68,       Vector6C,        /* 24-27 */
  Vector70,       Vector74,       Vector78,       Vector7C,        /* 28-31 */
  Vector80,       Vector84,       Vector88,       Vector8C,        /* 32-35 */
#if RISCV_NUM_INTERRUPTS > 36
  Vector90,       Vector94,       Vector98,       Vector9C,        /* 36-39 */
#endif
#if RISCV_NUM_INTERRUPTS > 40
  VectorA0,       VectorA4,       VectorA8,       VectorAC,        /* 40-43 */
  VectorB0,       VectorB4,       VectorB8,       VectorBC,        /* 44-47 */
  VectorC0,       VectorC4,       VectorC8,       VectorCC,        /* 48-51 */
  VectorD0,       VectorD4,       VectorD8,                        /* 52-54 */
#endif
#if RISCV_NUM_INTERRUPTS > 55
  VectorDC,                                                        /*    55 */
  VectorE0,       VectorE4,       VectorE8,       VectorEC,        /* 56-59 */
  VectorF0,       VectorF4,       VectorF8,                        /* 60-62 */
#if RISCV_NUM_INTERRUPTS > 63
  VectorFC,                                                        /*    63 */
  Vector100,      Vector104,      Vector108,      Vector10C,       /* 64-67 */
  Vector110,      Vector114,                                       /* 68-69 */
#if RISCV_NUM_INTERRUPTS > 70
  Vector118,      Vector11C,                                       /* 70-71 */
  Vector120,      Vector124,      Vector128,      Vector12C,       /* 72-75 */
  Vector130,      Vector134,      Vector138,      Vector13C,       /* 76-79 */
  Vector140,      Vector144,      Vector148,      Vector14C,       /* 80-83 */
  Vector150,                                                       /*    84 */
#if RISCV_NUM_INTERRUPTS > 85
  Vector154,      Vector158,      Vector15C,                       /* 85-87 */
  Vector160,      Vector164,      Vector168,      Vector16C,       /* 88-91 */
  Vector170,      Vector174,      Vector178,      Vector17C,       /* 92-95 */
  Vector180,      Vector184,      Vector188,      Vector18C,       /* 96-99 */
  Vector190,      Vector194,      Vector198,      Vector19C,       /* 100-103 */
#if RISCV_NUM_INTERRUPTS > 104
  Vector1A0,      Vector1A4,      Vector1A8,      Vector1AC,       /* 104-107 */
  Vector1B0,      Vector1B4,      Vector1B8,      Vector1BC,       /* 108-111 */
  Vector1C0,      Vector1C4,      Vector1C8,      Vector1CC,       /* 112-115 */
  Vector1D0,      Vector1D4,      Vector1D8,      Vector1DC,       /* 116-119 */
  Vector1E0,      Vector1E4,      Vector1E8,      Vector1EC,       /* 120-123 */
  Vector1F0,      Vector1F4,      Vector1F8,      Vector1FC,       /* 124-127 */
  Vector200,      Vector204,      Vector208,      Vector20C,       /* 128-131 */
  Vector210,      Vector214,      Vector218,      Vector21C,       /* 132-135 */
  Vector220,      Vector224,      Vector228,      Vector22C,       /* 136-139 */
  Vector230,      Vector234,      Vector238,      Vector23C,       /* 140-143 */
  Vector240,      Vector244,      Vector248,      Vector24C,       /* 144-147 */
  Vector250,                                                       /*   148 */
#endif
#endif
#endif
#endif
#endif
};

/** @} */
