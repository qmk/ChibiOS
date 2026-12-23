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
 * @file    CH585/hal_lld.c
 * @brief   CH585 HAL subsystem low level driver source.
 *
 * @addtogroup HAL
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Opens the safe access window.
 * @details The caller groups the two clock writes in one safe window.
 *          The instruction fence also prevents any fetch across a timing
 *          change.
 */
static inline __attribute__((always_inline)) void unlock_clock(void) {

  CH5_SAFE_ACCESS = 0x57U;
  CH5_SAFE_ACCESS = 0xA8U;
  asm volatile ("fence.i" : : : "memory");
}

/**
 * @brief   Switches the system clock and the flash timing.
 * @details Runs entirely from SRAM. Both oscillators must already be
 *          powered, as they are after reset. Never try to start an absent
 *          source here.
 *
 * @return              The switch result.
 * @retval false        if the oscillators are not powered or the new
 *                      settings did not read back.
 * @retval true         if the clock has been switched.
 */
static __attribute__((noinline, section(".ramtext"))) bool switch_clock(void) {
  const uint8_t power = CH5_CLK_HSE_PWR | CH5_CLK_PLL_PWR;
  uint8_t mode, tune;

  /* CH585M resets at HSI / 3. Only switch from a powered crystal
     and PLL. Never turn off HSI under an attached debugger.*/
  if ((CH5_CHIP_ID != 0x93U) || ((CH5_HFCK_PWR_CTRL & power) != power)) {
    return false;
  }

  /* A warm reload can retain the previous program's crystal setting.
     Apply the board load and the rated bias current on HSI before
     selecting the HSE-driven PLL. Reset selects 150% of that current,
     the WCH startup code lowers it too. Preserve the reserved bits.
     Close this window separately from the clock and flash writes. */
  tune = (CH5_XT32M_TUNE & ~(CH5_XT32M_C_LOAD | CH5_XT32M_I_BIAS)) |
         CH5_HSE_CAP_BITS | CH5_XT32M_I_RATED;
  unlock_clock();
  CH5_XT32M_TUNE = tune;
  CH5_SAFE_ACCESS = 0U;
  if (CH5_XT32M_TUNE != tune) {
    return false;
  }

  /* Select the 312 MHz XROM source first. Temporarily suspend safe
     access auto-close for the paired 16-bit writes. Interrupts are
     masked by the caller and this function executes entirely in SRAM.*/
  mode = CH5_SAFE_MODE | CH5_XROM_312M;
  CH5_SAFE_MODE = mode & ~CH5_SAFE_AUTO;
  unlock_clock();
  CH5_FLASH_SCK &= ~CH5_FLASH_SCK_SEL;
  CH5_FLASH_CFG = CH5_FLASH_TIMING;
  /* Pass through the 32 kHz source while changing the PLL reference.
     Preserve the two writes even though the second replaces the first.*/
  CH5_CLK_SYS_CFG = CH5_CLK_SELECT | CH5_CLK_MODE_MASK;
  CH5_CLK_SYS_CFG = CH5_CLK_SELECT;
  CH5_SAFE_MODE = mode;
  CH5_SAFE_ACCESS = 0U;
  asm volatile ("fence.i" : : : "memory");

  return ((CH5_CLK_SYS_CFG & CH5_CLK_SYS_MASK) == CH5_CLK_SELECT) &&
         ((CH5_FLASH_CFG & 7U) == CH5_FLASH_TIMING) &&
         ((CH5_FLASH_SCK & CH5_FLASH_SCK_SEL) == 0U) &&
         ((CH5_SAFE_MODE & CH5_XROM_312M) != 0U);
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level HAL driver initialization.
 *
 * @notapi
 */
void hal_lld_init(void) {

  /* The interrupt controller is not initialized here: the start-up code
     of the port (crt0_qingke.S) disables every source, clears what is
     pending and sets the lowest priority, no threshold and no VTF channel.
     The start-up code cannot retire an interrupt that is being served,
     and a peripheral left requesting pends again: code that enters this
     image without a reset does it from thread mode with its interrupt
     sources quiet.*/

  /* IRQ subsystem initialization.*/
  irqInit();
}

/**
 * @brief   Selects the board clock and starts the free running time base.
 * @pre     Called by __late_init() after copying .ramtext, before the OS.
 *
 * @special
 */
void ch5_clock_init(void) {
  uint32_t saved;
  bool ok;

  asm volatile ("csrrci %0, mstatus, 8\nfence.i" : "=r" (saved) : : "memory");
  ok = switch_clock();
  asm volatile ("csrs mstatus, %0" : : "r" (saved & 8U) : "memory");
  if (!ok) {
    chSysHalt("CH585 clock");
  }

  /* The V3C has a 32-bit counter. The kernel adopts the running counter
     and the system timer moves the compare at each tick.*/
  QINGKE_STK(QINGKE_STK_CTLR) = 0U;
  QINGKE_STK(QINGKE_STK_SR)   = 0U;
  QINGKE_STK(QINGKE_STK_CMP)  = 0xFFFFFFFFU;
  QINGKE_STK(QINGKE_STK_CNT)  = 0U;
  QINGKE_STK(QINGKE_STK_CTLR) = QINGKE_STK_CTLR_STE | QINGKE_STK_CTLR_STCLK;
}

/** @} */
