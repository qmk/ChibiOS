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
 * @file    UNICMICRO_UMDEMO47F_V03/board.h
 * @brief   Unicmicro UMDEMO47F_V03 (UM3247F) evaluation board header.
 */

#ifndef BOARD_H
#define BOARD_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*
 * Board identifier.
 */
#define BOARD_UNICMICRO_UMDEMO47F_V03
#define BOARD_NAME                  "Unicmicro UMDEMO47F_V03"

/*
 * MCU type as defined in the UM324xF header.
 */
#define UM3247F

/*
 * Board oscillators-related settings.
 */
#if !defined(UM32_XTHCLK)
#define UM32_XTHCLK                 8000000U
#endif

/*
 * IO pins assignments.
 */
#define GPIOA_UART1_RX              10U
#define GPIOA_USB_DM                11U
#define GPIOA_USB_DP                12U
#define GPIOA_SWDIO                 13U
#define GPIOA_SWCLK                 14U

#define GPIOB_LED1                  1U
#define GPIOB_LED0                  2U
#define GPIOB_UART1_TX              6U

/*
 * IO lines assignments.
 */
#define LINE_LED0                   PAL_LINE(GPIOB, 2U)
#define LINE_LED1                   PAL_LINE(GPIOB, 1U)
#define LINE_UART1_TX               PAL_LINE(GPIOB, 6U)
#define LINE_UART1_RX               PAL_LINE(GPIOA, 10U)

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
#endif /* !defined(_FROM_ASM_) */

#endif /* BOARD_H */
