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
 * Setup for the WCH CH32V205 evaluation board fitted with a CH32V205RCT6.
 */

/*
 * Board identifier.
 */
#define BOARD_WCH_CH32V205R_EVT
#define BOARD_NAME                  "WCH CH32V205R EVT"

/*
 * Board frequencies, 8MHz and 32.768kHz crystals.
 */
#define CH32_LSECLK                 32768U
#define CH32_HSECLK                 8000000U

/*
 * MCU type, as defined in the hal_lld.h file.
 */
#define CH32V205RC

/*
 * IO pins assignments.
 * The LEDs and the key of the board are not wired to the MCU, they are
 * brought to a header. LED1 is expected on PA2, the pin used by the vendor
 * examples.
 */
#define GPIOA_LED1                  2U
#define GPIOA_USART1_TX             9U
#define GPIOA_USART1_RX             10U
#define GPIOA_USBFS_DM              11U
#define GPIOA_USBFS_DP              12U
#define GPIOA_SWDIO                 13U
#define GPIOA_SWCLK                 14U
#define GPIOB_USBHS_DP              6U
#define GPIOB_USBHS_DM              7U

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
 * and four alternate function selection bits in the AFLR or AFHR register
 * of the AFIO block. Please refer to the CH32V205 reference manual for
 * details.
 */

/*
 * Port A setup.
 * Everything input except:
 * PA2  - Push pull output             (LED1).
 * PA9  - Alternate push pull output   (USART1 TX, AF2).
 * PA10 - Input with pull-up           (USART1 RX, AF2).
 * PA13 - Input with pull-up           (SWDIO, reset state).
 * PA14 - Input with pull-down         (SWCLK, reset state).
 */
#define VAL_GPIOA_CFGLR             0x44444344U     /*  PA7...PA0 */
#define VAL_GPIOA_CFGHR             0x488448B4U     /* PA15...PA8 */
#define VAL_GPIOA_OUTDR             0x00002400U
#define VAL_GPIOA_AFLR              0x00000000U
#define VAL_GPIOA_AFHR              0x00000220U

/*
 * Port B setup.
 * Everything input.
 */
#define VAL_GPIOB_CFGLR             0x44444444U     /*  PB7...PB0 */
#define VAL_GPIOB_CFGHR             0x44444444U     /* PB15...PB8 */
#define VAL_GPIOB_OUTDR             0x00000000U
#define VAL_GPIOB_AFLR              0x00000000U
#define VAL_GPIOB_AFHR              0x00000000U

/*
 * Port C setup.
 * Everything input.
 */
#define VAL_GPIOC_CFGLR             0x44444444U     /*  PC7...PC0 */
#define VAL_GPIOC_CFGHR             0x44444444U     /* PC15...PC8 */
#define VAL_GPIOC_OUTDR             0x00000000U
#define VAL_GPIOC_AFLR              0x00000000U
#define VAL_GPIOC_AFHR              0x00000000U

/*
 * Port D setup.
 * PD0, PD1 - Input                    (crystal).
 * PD2      - Input.
 * PD3...15 - Input with pull-up       (not bonded in this package).
 */
#define VAL_GPIOD_CFGLR             0x88888444U     /*  PD7...PD0 */
#define VAL_GPIOD_CFGHR             0x88888888U     /* PD15...PD8 */
#define VAL_GPIOD_OUTDR             0x0000FFF8U
#define VAL_GPIOD_AFLR              0x00000000U
#define VAL_GPIOD_AFHR              0x00000000U

/*
 * Port E setup.
 * PE0      - Input.
 * PE1...15 - Input with pull-up       (not bonded in this package).
 */
#define VAL_GPIOE_CFGLR             0x88888884U     /*  PE7...PE0 */
#define VAL_GPIOE_CFGHR             0x88888888U     /* PE15...PE8 */
#define VAL_GPIOE_OUTDR             0x0000FFFEU
#define VAL_GPIOE_AFLR              0x00000000U
#define VAL_GPIOE_AFHR              0x00000000U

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
