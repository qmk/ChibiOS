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
 * Setup for a minimal board fitted with a CH32X035F8U6 (QFN20), all the
 * pads brought to headers.
 */

/*
 * Board identifier.
 */
#define BOARD_WCH_CH32X035F8U6
#define BOARD_NAME                  "WCH CH32X035F8U6"

/*
 * MCU type, as defined in the hal_lld.h file.
 */
#define CH32X035F8

/*
 * IO pins assignments.
 * The 19 pads bonded out in this package: PA0-PA7, PB0, PB1, PB3, PB11,
 * PB12, PC14-PC19.
 */
#define GPIOA_USART2_TX             2U
#define GPIOA_USART2_RX             3U
#define GPIOC_USBPD_CC1             14U
#define GPIOC_USBPD_CC2             15U
#define GPIOC_USBFS_DM              16U
#define GPIOC_USBFS_DP              17U
#define GPIOC_SWDIO                 18U
#define GPIOC_SWCLK                 19U

/*
 * IO lines assignments.
 */
#define LINE_USART2_TX              PAL_LINE(GPIOA, GPIOA_USART2_TX)
#define LINE_USART2_RX              PAL_LINE(GPIOA, GPIOA_USART2_RX)

/*
 * I/O ports initial setup, this configuration is established soon after
 * reset in the initialization code.
 *
 * Each pad has four configuration bits in the CFGLR (pads 0-7), CFGHR
 * (pads 8-15) or CFGXR (pads 16-23) register:
 *   0 - Analog input.
 *   1 - Push pull output.
 *   4 - Digital input.
 *   8 - Digital input with pull-up or pull-down depending on OUTDR.
 *   9 - Alternate push pull output.
 * The alternate functions are routed to the pads by the remapping fields
 * of the AFIO PCFR1 register. Please refer to the CH32X035 reference
 * manual for details.
 *
 * The pads not bonded out are inputs with pull-up, as the vendor start-up
 * code leaves them for this package: PC10, PC11 and PC21-PC23 are left in
 * their reset state as it does.
 */

/*
 * AFIO remapping and debug port: all the functions on their default pads,
 * SWD enabled. USART2 is on PA2 (TX) and PA3 (RX).
 */
#define VAL_AFIO_PCFR1              0x00000000U

/*
 * Port A setup.
 * Everything input except:
 * PA2      - Alternate push pull output   (USART2 TX).
 * PA3      - Input with pull-up           (USART2 RX).
 * PA8-23   - Input with pull-up           (not bonded).
 */
#define VAL_GPIOA_CFGLR             0x44448944U     /*  PA7...PA0 */
#define VAL_GPIOA_CFGHR             0x88888888U     /* PA15...PA8 */
#define VAL_GPIOA_CFGXR             0x88888888U     /* PA23...PA16 */
#define VAL_GPIOA_OUTDR             0x00FFFF08U

/*
 * Port B setup.
 * PB0, PB1, PB3, PB11, PB12 - Input.
 * Others                    - Input with pull-up   (not bonded).
 */
#define VAL_GPIOB_CFGLR             0x88884844U     /*  PB7...PB0 */
#define VAL_GPIOB_CFGHR             0x88844888U     /* PB15...PB8 */
#define VAL_GPIOB_CFGXR             0x88888888U     /* PB23...PB16 */
#define VAL_GPIOB_OUTDR             0x00FFE7F4U

/*
 * Port C setup.
 * PC14, PC15 - Input                (USB PD CC1, CC2).
 * PC16, PC17 - Input                (USB DM, DP).
 * PC18, PC19 - Input                (SWDIO, SWCLK).
 * PC0-PC9, PC12, PC13, PC20 - Input with pull-up   (not bonded).
 * PC10, PC11, PC21-PC23     - Input                (reset state).
 */
#define VAL_GPIOC_CFGLR             0x88888888U     /*  PC7...PC0 */
#define VAL_GPIOC_CFGHR             0x44884488U     /* PC15...PC8 */
#define VAL_GPIOC_CFGXR             0x44484444U     /* PC23...PC16 */
#define VAL_GPIOC_OUTDR             0x001033FFU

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
