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
 * @file    portab.h
 * @brief   Application portability macros and structures, CH570 and CH572.
 */

#ifndef PORTAB_H
#define PORTAB_H

/* The demo selects the 600 MHz PLL divided by six. Diagnostic
   builds can override the clock used by both startup and SysTick.*/
#if !defined(HCLK_FREQUENCY)
#define HCLK_FREQUENCY          100000000U
#endif

/* One byte per case and suite leaves space for the kernel on 12k parts.*/
#define TEST_COMPACT_LOG        TRUE
#define LOG_SIZE                256U
#define LOG_TITLE_MAX           0U

#if !defined(TEST_CH57X_ID) || ((TEST_CH57X_ID != 0x70U) &&                 \
                                (TEST_CH57X_ID != 0x72U))
#error "Select CH570 or CH572 using the corresponding makefile"
#endif
#define TEST_CHIP_MATCH()       (*(volatile const uint8_t *)0x40001041U ==  \
                                 TEST_CH57X_ID)

#endif /* PORTAB_H */
