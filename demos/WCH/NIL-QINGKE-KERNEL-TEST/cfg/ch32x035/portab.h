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
 * @brief   Application portability macros and structures, CH32X035 and
 *          CH32X033.
 */

#ifndef PORTAB_H
#define PORTAB_H

/* Core clock after reset: the 48MHz HSI divided by six.*/
#define HCLK_FREQUENCY          8000000U

/* RAM log size, and characters kept of each test case title, zero for
   all: the first 24 characters.*/
#define LOG_SIZE                6144U
#define LOG_TITLE_MAX           24U

#endif /* PORTAB_H */
