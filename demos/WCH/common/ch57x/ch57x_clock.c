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

#include "ch.h"
#include "portab.h"

/* CH572/CH570 V1.1, system clock and FlashROM registers.*/
#define CH5_CLK_SYS_CFG     (*(volatile uint8_t *)0x40001008U)
#define CH5_HFCK_PWR_CTRL   (*(volatile uint8_t *)0x4000100AU)
#define CH5_SAFE_ACCESS     (*(volatile uint8_t *)0x40001040U)
#define CH5_FLASH_SCK       (*(volatile uint8_t *)0x40001805U)
#define CH5_FLASH_CFG       (*(volatile uint8_t *)0x40001807U)
#define CH5_CLK_PLL_SEL     (1U << 6)
#define CH5_CLK_PLL_PWR     (1U << 4)
#define CH5_CLK_HSE_PWR     (1U << 2)
#define CH5_FLASH_SCK_50M   (1U << 4)

#if !defined(TEST_CH57X_NO_CLOCK_LOG)
/* Read back with the test log after stopping the core. */
volatile uint32_t ch57x_debug_clock[3];
#endif

#if (HCLK_FREQUENCY == 60000000U) || (HCLK_FREQUENCY == 100000000U)
#define CLOCK_SELECT            (CH5_CLK_PLL_SEL | (600000000U / HCLK_FREQUENCY))
#define FLASH_TIMING            1U
#elif (HCLK_FREQUENCY == 6400000U) || (HCLK_FREQUENCY == 16000000U)
#define CLOCK_SELECT            (32000000U / HCLK_FREQUENCY)
#define FLASH_TIMING            2U
#else
#error "Unsupported CH57x kernel test clock"
#endif

static inline __attribute__((always_inline)) void unlock_clock(void) {

  CH5_SAFE_ACCESS = 0x57U;
  CH5_SAFE_ACCESS = 0xA8U;
  asm volatile ("fence.i" : : : "memory");
}

/* Set flash timing before increasing HCLK. CRT0 has copied .ramtext
   and interrupts are disabled.*/
__attribute__((section(".ramtext"))) void __late_init(void) {
#if (CLOCK_SELECT & CH5_CLK_PLL_SEL) != 0U
  const uint8_t sources = CH5_CLK_HSE_PWR | CH5_CLK_PLL_PWR;
#endif

  /* This test expects the 32MHz crystal divided by five at entry.
     After a bootloader changes that divider the switch is skipped and
     HCLK_FREQUENCY may no longer describe the running counter.*/
  if (!TEST_CHIP_MATCH() || (CH5_CLK_SYS_CFG != 5U)) {
    return;
  }

#if (CLOCK_SELECT & CH5_CLK_PLL_SEL) != 0U
  /* Use the already powered 600 MHz PLL and the EVT flash clock. */
  if ((CH5_HFCK_PWR_CTRL & sources) != sources) {
    while (true) {
    }
  }
  unlock_clock();
  CH5_FLASH_SCK |= CH5_FLASH_SCK_50M;
  CH5_SAFE_ACCESS = 0U;
  if ((CH5_FLASH_SCK & CH5_FLASH_SCK_50M) == 0U) {
    while (true) {
    }
  }
#endif

  unlock_clock();
  CH5_FLASH_CFG = FLASH_TIMING;
  CH5_SAFE_ACCESS = 0U;
  asm volatile ("fence.i" : : : "memory");
  if ((CH5_FLASH_CFG & 7U) != FLASH_TIMING) {
    while (true) {
    }
  }

#if CLOCK_SELECT != 5U
  /* Increase HCLK only after verifying flash timing. */
  unlock_clock();
  CH5_CLK_SYS_CFG = CLOCK_SELECT;
  asm volatile ("nop\nnop\nnop\nnop" : : : "memory");
  CH5_SAFE_ACCESS = 0U;
  asm volatile ("fence.i" : : : "memory");
  if (CH5_CLK_SYS_CFG != CLOCK_SELECT) {
    while (true) {
    }
  }
#endif

#if !defined(TEST_CH57X_NO_CLOCK_LOG)
  ch57x_debug_clock[0] = CH5_CLK_SYS_CFG;
  ch57x_debug_clock[1] = CH5_FLASH_CFG & 7U;
  ch57x_debug_clock[2] = CH_CFG_ST_FREQUENCY;
#endif
}
