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
 * @file    CH582/hal_lld.c
 * @brief   CH582 HAL subsystem low level driver source.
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
 * @brief   Switches the system clock and the flash timing.
 * @details Runs entirely from SRAM. Both oscillators must already be
 *          powered, as they are after reset. Never try to start an absent
 *          source here.
 *
 * @return              The switch result.
 * @retval false        if the chip is not a CH582, the oscillators are not
 *                      powered or the new settings did not read back.
 * @retval true         if the clock has been switched.
 */
static __attribute__((noinline, section(".ramtext"))) bool switch_clock(void) {
  const uint8_t power = CH5_CLK_HSE_PWR | CH5_CLK_PLL_PWR;
  uint16_t old = CH5_CLK_SYS_CFG & CH5_CLK_SYS_MASK;
  uint8_t pll = CH5_PLL_CONFIG & ~(1U << 5);

  if ((CH5_CHIP_ID != 0x82U) || ((CH5_HFCK_PWR_CTRL & power) != power)) {
    return false;
  }
  unlock_clock();
  CH5_PLL_CONFIG = pll;
  CH5_SAFE_ACCESS = 0U;
  if ((CH5_PLL_CONFIG & (1U << 5)) != 0U) {
    return false;
  }

  unlock_clock();
  CH5_CLK_SYS_CFG = CH5_CLK_SELECT;
  asm volatile ("nop\nnop\nnop\nnop" : : : "memory");
  CH5_SAFE_ACCESS = 0U;

  /* The CH58x uses different flash timing for HSE and PLL operation.
     Keep the old timing if the clock did not change, the halt handler runs
     from flash. Set the flash I/O mode only after applying the new timing.*/
  if ((CH5_CLK_SYS_CFG & CH5_CLK_SYS_MASK) != CH5_CLK_SELECT) {
    return false;
  }
  unlock_clock();
  CH5_FLASH_CFG = CH5_FLASH_TIMING;
  CH5_SAFE_ACCESS = 0U;
  if (CH5_FLASH_CFG != CH5_FLASH_TIMING) {
    /* The old timing belongs to the old clock. Go back to that one before
       anything runs from flash, or stay here if that is refused too.*/
    unlock_clock();
    CH5_CLK_SYS_CFG = old;
    asm volatile ("nop\nnop\nnop\nnop" : : : "memory");
    CH5_SAFE_ACCESS = 0U;
    while ((CH5_CLK_SYS_CFG & CH5_CLK_SYS_MASK) != old) {
    }
    return false;
  }
  unlock_clock();
  CH5_PLL_CONFIG = pll | (1U << 7);
  CH5_SAFE_ACCESS = 0U;
  asm volatile ("fence.i" : : : "memory");

  return (CH5_PLL_CONFIG & (1U << 7)) != 0U;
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
    chSysHalt("CH582 clock");
  }

  /* The core SysTick is started free running on the HB clock, it is the
     timeouts counter of the HAL from now on and the kernel port adopts it
     as its realtime counter. Its 64 bits counter starts from zero and the
     compare is out of reach, as the kernel port's own start does it.*/
  QINGKE_STK(QINGKE_STK_CTLR) = 0U;
  QINGKE_STK(QINGKE_STK_SR)   = 0U;
  QINGKE_STK(QINGKE_STK_CMP)  = 0xFFFFFFFFU;
  QINGKE_STK(QINGKE_STK_CMPH) = 0xFFFFFFFFU;
  QINGKE_STK(QINGKE_STK_CNT)  = 0U;
  QINGKE_STK(QINGKE_STK_CNTH) = 0U;
  QINGKE_STK(QINGKE_STK_CTLR) = QINGKE_STK_CTLR_STE | QINGKE_STK_CTLR_STCLK;
}

/** @} */
