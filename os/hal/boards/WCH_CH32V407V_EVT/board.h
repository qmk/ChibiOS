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

#ifndef BOARD_H
#define BOARD_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*
 * Setup for the WCH CH32V407 evaluation board CH32V4x7V-R0 fitted with a
 * CH32V407VET6.
 */

/*
 * Board identifier.
 */
#define BOARD_WCH_CH32V407V_EVT
#define BOARD_NAME                  "WCH CH32V407V EVT"

/*
 * Board frequencies, 25MHz and 32.768kHz crystals.
 */
#define CH32_LSECLK                 32768U
#define CH32_HSECLK                 25000000U

/*
 * MCU type, as defined in the hal_lld.h file. The makefile can select a
 * CH32V467 instead, for boards with the same crystal and console.
 */
#if !defined(CH32V467RE) && !defined(CH32V467VE) && !defined(CH32V467WE)
#define CH32V407VE
#endif

/*
 * IO pins assignments.
 * The LEDs and the key of the board are not wired to the MCU, they are
 * brought to the header P1. LED1 is expected on PA0, the pin used by the
 * vendor examples, and is lit by a low level.
 */
#define GPIOA_LED1                  0U
#define GPIOA_USART1_TX             9U
#define GPIOA_USART1_RX             10U
#define GPIOA_USBHS1_DM             11U
#define GPIOA_USBHS1_DP             12U
#define GPIOA_SWDIO                 13U
#define GPIOA_SWCLK                 14U
#define GPIOB_USBHS2_DM             6U
#define GPIOB_USBHS2_DP             7U

/*
 * IO lines assignments.
 */
#define LINE_LED1                   PAL_LINE(GPIOA, GPIOA_LED1)

/*
 * I/O ports initial setup, this configuration is established soon after
 * reset in the initialization code.
 *
 * Each pad has four configuration bits in the CFGLR or CFGHR register:
 *   0 - Analog input.
 *   1 - Push pull output, medium speed.
 *   2 - Push pull output, low speed.
 *   3 - Push pull output, high speed.
 *   4 - Digital input.
 *   5 - Open drain output, medium speed.
 *   6 - Open drain output, low speed.
 *   7 - Open drain output, high speed.
 *   8 - Digital input with pull-up or pull-down depending on OUTDR.
 *   9 - Alternate push pull output, medium speed.
 *   A - Alternate push pull output, low speed.
 *   B - Alternate push pull output, high speed.
 *   D - Alternate open drain output, medium speed.
 *   E - Alternate open drain output, low speed.
 *   F - Alternate open drain output, high speed.
 * Please refer to the CH32V407 reference manual for details.
 */

/*
 * Port A setup.
 * Everything input except:
 * PA0  - Push pull output, high       (LED1, off).
 * PA9  - Alternate push pull output   (USART1 TX).
 * PA10 - Input with pull-up           (USART1 RX).
 * PA13 - Input with pull-up           (SWDIO).
 * PA14 - Input with pull-down         (SWCLK).
 */
#define VAL_GPIOA_CFGLR             0x44444443U     /*  PA7...PA0 */
#define VAL_GPIOA_CFGHR             0x488448B4U     /* PA15...PA8 */
#define VAL_GPIOA_OUTDR             0x00002401U

/*
 * Port B setup.
 * Everything input.
 */
#define VAL_GPIOB_CFGLR             0x44444444U     /*  PB7...PB0 */
#define VAL_GPIOB_CFGHR             0x44444444U     /* PB15...PB8 */
#define VAL_GPIOB_OUTDR             0x00000000U

/*
 * Port C setup.
 * Everything input.
 */
#define VAL_GPIOC_CFGLR             0x44444444U     /*  PC7...PC0 */
#define VAL_GPIOC_CFGHR             0x44444444U     /* PC15...PC8 */
#define VAL_GPIOC_OUTDR             0x00000000U

/*
 * Port D setup.
 * Everything input.
 */
#define VAL_GPIOD_CFGLR             0x44444444U     /*  PD7...PD0 */
#define VAL_GPIOD_CFGHR             0x44444444U     /* PD15...PD8 */
#define VAL_GPIOD_OUTDR             0x00000000U

/*
 * Port E setup.
 * Everything input.
 */
#define VAL_GPIOE_CFGLR             0x44444444U     /*  PE7...PE0 */
#define VAL_GPIOE_CFGHR             0x44444444U     /* PE15...PE8 */
#define VAL_GPIOE_OUTDR             0x00000000U

/*
 * Peripherals remapping, everything on the default pads.
 */
#define VAL_AFIO_PCFR1              0x00000000U
#define VAL_AFIO_PCFR2              0x00000000U

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if !defined(_FROM_ASM_)
#ifdef __cplusplus
extern "C" {
#endif
  void boardInit(void);
#ifdef __cplusplus
}
#endif
#endif /* _FROM_ASM_ */

#endif /* BOARD_H */
