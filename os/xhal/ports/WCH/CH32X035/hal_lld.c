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
 * @file    CH32X035/hal_lld.c
 * @brief   CH32X035 HAL subsystem low level driver source.
 *
 * @addtogroup HAL
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   Flash settings used while the clock tree is being changed.
 * @note    Three wait states, enough for the maximum frequency.
 */
#define CH32_FLASH_SAFE_BITS                2U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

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

#if defined(CH32_DMA_REQUIRED)
  /* DMA subsystem initialization.*/
  dmaInit();
#endif
}

/**
 * @brief   CH32X035 clocks initialization.
 * @note    All the involved constants come from the file @p board.h and
 *          from @p xmcuconf.h.
 * @note    This function should be invoked just after the system reset,
 *          usually from @p __early_init().
 *
 * @special
 */
void ch32_clock_init(void) {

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

#if CH32_NO_INIT == FALSE
  /* The system clock is always the HSI, which cannot be stopped while it
     is in use: only the HB prescaler and the flash wait states are set.
     The wait states are at their maximum while the prescaler changes, the
     frequency can go either way. The clock calibration is preserved.*/
  FLASH->ACTLR = CH32_FLASH_SAFE_BITS;
  RCC->CFGR0   = (RCC->CFGR0 & ~RCC_CFGR0_HPRE_Msk) | CH32_HPRE;
  FLASH->ACTLR = CH32_FLASHBITS;
#endif
}

/** @} */
