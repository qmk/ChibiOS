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
 * @brief   Application portability macros and structures, CH32V407.
 */

#ifndef PORTAB_H
#define PORTAB_H

/* Core clock after reset: the 20MHz HSI, no prescaler.*/
#define HCLK_FREQUENCY          20000000U

/* RAM log size, and characters kept of each test case title, zero for
   all: the whole line.*/
#define LOG_SIZE                12288U
#define LOG_TITLE_MAX           0U

/* TIM2, used raw: there is no HAL in this application. Update interrupt
   through the TIM2 global vector.*/
#define RCC_PB1PCENR            (*(volatile uint32_t *)0x4002101CU)
#define TIM2_CTLR1              (*(volatile uint32_t *)0x40000000U)
#define TIM2_DMAINTENR          (*(volatile uint32_t *)0x4000000CU)
#define TIM2_INTFR              (*(volatile uint32_t *)0x40000010U)
#define TIM2_CNT                (*(volatile uint32_t *)0x40000024U)
#define TIM2_PSC                (*(volatile uint32_t *)0x40000028U)
#define TIM2_ATRLR              (*(volatile uint32_t *)0x4000002CU)
#define TIM2_IRQ                44U
#define TIM2_IRQ_HANDLER        VectorB0

/* Four spare interrupt lines pended by software by the priority matrix
   test, two of the fast class routed through VTF channels and two of the
   kernel class served through their vectors. MX_F2 is the first interrupt
   of the fourth PFIC registers word, MX_K2 the last one of the device.*/
#define MX_F1                   18U         /* Index 0, VTF channel 1.*/
#define MX_F2                   96U         /* Index 1, VTF channel 2.*/
#define MX_K1                   16U         /* Index 2.*/
#define MX_K2                   103U        /* Index 3.*/
#define MX_K1_HANDLER           Vector40
#define MX_K2_HANDLER           Vector19C

#endif /* PORTAB_H */
