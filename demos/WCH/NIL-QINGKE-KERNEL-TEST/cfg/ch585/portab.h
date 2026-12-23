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
 * @brief   Application portability macros and structures, CH585.
 */

#ifndef PORTAB_H
#define PORTAB_H

/* Reset clock, the internal 16MHz oscillator divided by three.*/
#define HCLK_FREQUENCY          5333333U

/* Keep the verdicts of both suites and the first 24 title characters.*/
#define LOG_SIZE                8192U
#define LOG_TITLE_MAX           24U

#endif /* PORTAB_H */
