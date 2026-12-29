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
 * @file    WEACT_CH592F/board.h
 * @brief   WeAct Studio CH592F core board.
 */

#ifndef BOARD_H
#define BOARD_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*
 * Board identifier.
 */
#define BOARD_WEACT_CH592F
#define BOARD_NAME                  "WeAct CH592F"

/*
 * MCU type, as defined in the hal_lld.h file.
 */
#define CH592F

/*
 * Board oscillators-related settings.
 */
#define CH5_HSECLK                  32000000U

/*
 * IO lines assignments.
 */
#define LINE_UART0_RX               PAL_LINE(GPIOB, 4U)
#define LINE_UART0_TX               PAL_LINE(GPIOB, 7U)
#define LINE_USB_DM                 PAL_LINE(GPIOB, 10U)
#define LINE_USB_DP                 PAL_LINE(GPIOB, 11U)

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
