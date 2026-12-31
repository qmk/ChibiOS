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
 * Setup for the MoriAteliers CH32V407RE board, rev. 1.0, fitted with a
 * CH32V407RET6 in the LQFP64 package.
 */

/*
 * Board identifier.
 */
#define BOARD_MORIATELIERS_CH32V407RE
#define BOARD_NAME                  "MoriAteliers CH32V407RE"

/*
 * Board frequencies, 25MHz crystal. The 32.768kHz crystal is not fitted, its
 * pads PC14 and PC15 are on the header JP2.
 */
#define CH32_LSECLK                 0U
#define CH32_HSECLK                 25000000U

/*
 * MCU type, as defined in the hal_lld.h file.
 */
#define CH32V407RE

/*
 * IO pins assignments.
 * The only LEDs driven by the MCU are the ones of the Ethernet connector, lit
 * by a low level. There are no user buttons. BOOT0, BOOT1 and NRST are not on
 * the headers.
 */
#define GPIOA_USART1_TX             9U
#define GPIOA_USART1_RX             10U
#define GPIOA_USBHS1_DM             11U
#define GPIOA_USBHS1_DP             12U
#define GPIOA_SWDIO                 13U
#define GPIOA_SWCLK                 14U
#define GPIOD_ETH_LED_YELLOW        14U
#define GPIOD_ETH_LED_GREEN         15U

/*
 * IO lines assignments.
 */
#define LINE_ETH_LED_YELLOW         PAL_LINE(GPIOD, GPIOD_ETH_LED_YELLOW)
#define LINE_ETH_LED_GREEN          PAL_LINE(GPIOD, GPIOD_ETH_LED_GREEN)
#define LINE_LED1                   LINE_ETH_LED_GREEN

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
 * PA9  - Alternate push pull output   (USART1 TX).
 * PA10 - Input with pull-up           (USART1 RX).
 * PA13 - Input with pull-up           (SWDIO).
 * PA14 - Input with pull-down         (SWCLK).
 */
#define VAL_GPIOA_CFGLR             0x44444444U     /*  PA7...PA0 */
#define VAL_GPIOA_CFGHR             0x488448B4U     /* PA15...PA8 */
#define VAL_GPIOA_OUTDR             0x00002400U

/*
 * Port B setup.
 * Everything input except:
 * PB2  - Input with pull-down         (not on the package).
 */
#define VAL_GPIOB_CFGLR             0x44444844U     /*  PB7...PB0 */
#define VAL_GPIOB_CFGHR             0x44444444U     /* PB15...PB8 */
#define VAL_GPIOB_OUTDR             0x00000000U

/*
 * Port C setup.
 * Everything input except:
 * PC6...PC9 - Input with pull-down    (not on the package).
 */
#define VAL_GPIOC_CFGLR             0x88444444U     /*  PC7...PC0 */
#define VAL_GPIOC_CFGHR             0x44444488U     /* PC15...PC8 */
#define VAL_GPIOC_OUTDR             0x00000000U

/*
 * Port D setup.
 * Everything input except:
 * PD3...PD7, PD9...PD13 - Input with pull-down (not on the package).
 * PD14 - Push pull output, high       (yellow LED, off).
 * PD15 - Push pull output, high       (green LED, off).
 */
#define VAL_GPIOD_CFGLR             0x88888444U     /*  PD7...PD0 */
#define VAL_GPIOD_CFGHR             0x22888884U     /* PD15...PD8 */
#define VAL_GPIOD_OUTDR             0x0000C000U

/*
 * Port E setup.
 * Input with pull-down, the port is not on the package.
 */
#define VAL_GPIOE_CFGLR             0x88888888U     /*  PE7...PE0 */
#define VAL_GPIOE_CFGHR             0x88888888U     /* PE15...PE8 */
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
