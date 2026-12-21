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
 * @file    GENERIC_CH572D/board.h
 * @brief   Generic CH572D or CH570D board with the same pin routing.
 */

#ifndef BOARD_H
#define BOARD_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*
 * Board identifier.
 */
#if defined(CH5_TARGET_CH570D)
#define BOARD_GENERIC_CH570D
#define BOARD_NAME                  "Generic CH570D"
#define CH570D
#else
#define BOARD_GENERIC_CH572D
#define BOARD_NAME                  "Generic CH572D"
#define CH572D
#endif

/*
 * Board oscillators-related settings.
 */
#define CH5_HSECLK                  32000000U

/*
 * IO lines assignments.
 */
#define LINE_UART1_RX               PAL_LINE(GPIOA, 2U)
#define LINE_UART1_TX               PAL_LINE(GPIOA, 3U)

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
