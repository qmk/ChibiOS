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
 * @file    CH572/hal_lld.c
 * @brief   CH572 HAL subsystem low level driver source.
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
 * @details Uses a separate, short unlock window for each protected write.
 *          The instruction fence also prevents any fetch across a timing
 *          change.
 */
static inline __attribute__((always_inline)) void unlock_clock(void) {

  CH5_SAFE_ACCESS = 0x57U;
  CH5_SAFE_ACCESS = 0xA8U;
  asm volatile ("fence.i" : : : "memory");
}

/**
 * @brief   Applies the WCH run settings that reset leaves out.
 * @details The WCH clock setup sets these bits after each switch to the
 *          crystal or the PLL. After a power-on reset bits 3, 6 and 26 are
 *          clear. Bits 25 and 26 belong to the PLL configuration byte, the
 *          others are not documented.
 *
 * @return              The result of the readback.
 */
static inline __attribute__((always_inline)) bool set_misc_ctrl(void) {
  uint32_t misc = CH5_MISC_CTRL | CH5_MISC_CTRL_RUN;

  unlock_clock();
  CH5_MISC_CTRL = misc;
  CH5_SAFE_ACCESS = 0U;
  return (CH5_MISC_CTRL & CH5_MISC_CTRL_RUN) == CH5_MISC_CTRL_RUN;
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
  uint8_t source = CH5_CLK_SYS_CFG & CH5_CLK_SYS_MASK;

  /* A debugger can restart at the reset vector with the selected
     clock still running. Only accept the reset or configured source.
     Never change flash timing under an unknown, possibly faster HCLK.*/
  if ((CH5_CHIP_ID != CH5_EXPECTED_ID) ||
      ((source != 5U) && (source != CH5_CLK_SELECT))) {
    return false;
  }
#if (CH5_CLK_SELECT & CH5_CLK_PLL_SEL) != 0U
  /* The CH572 PLL runs at 600MHz. Set the FlashROM serial clock before
     raising HCLK and check each protected write from SRAM.*/
  if ((CH5_HFCK_PWR_CTRL & (CH5_CLK_HSE_PWR | CH5_CLK_PLL_PWR)) !=
      (CH5_CLK_HSE_PWR | CH5_CLK_PLL_PWR)) {
    return false;
  }
  if (source == CH5_CLK_SELECT) {
    return ((CH5_FLASH_SCK & CH5_FLASH_SCK_50M) != 0U) &&
           ((CH5_FLASH_CFG & 7U) == CH5_FLASH_TIMING) &&
           set_misc_ctrl();
  }
  unlock_clock();
  CH5_FLASH_SCK |= CH5_FLASH_SCK_50M;
  CH5_SAFE_ACCESS = 0U;
  if ((CH5_FLASH_SCK & CH5_FLASH_SCK_50M) == 0U) {
    return false;
  }
#endif
  unlock_clock();
  CH5_FLASH_CFG = CH5_FLASH_TIMING;
  CH5_SAFE_ACCESS = 0U;
  asm volatile ("fence.i" : : : "memory");
  if ((CH5_FLASH_CFG & 7U) != CH5_FLASH_TIMING) {
    return false;
  }
#if CH5_CLK_SELECT != 5U
  if (source == CH5_CLK_SELECT) {
    return set_misc_ctrl();
  }
  unlock_clock();
  CH5_CLK_SYS_CFG = CH5_CLK_SELECT;
  asm volatile ("nop\nnop\nnop\nnop" : : : "memory");
  CH5_SAFE_ACCESS = 0U;
  asm volatile ("fence.i" : : : "memory");
#endif
  return ((CH5_CLK_SYS_CFG & CH5_CLK_SYS_MASK) == CH5_CLK_SELECT) &&
         set_misc_ctrl();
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
#if defined(CH570D)
    chSysHalt("CH570 clock");
#else
    chSysHalt("CH572 clock");
#endif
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
