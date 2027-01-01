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
 * @file    common/UM324xF/um32_clocks.c
 * @brief   UM324xF RCM, PLL0 and Flash cache initialization.
 *
 * @addtogroup HAL
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   RCM write-protection unlock key.
 */
#define UM32_RCM_UNLOCK_KEY                 0xA5A55A5AU

/**
 * @brief   Conservative maximum EFC timing used across clock transitions.
 */
#define UM32_EFC_TIME_MAX                   ((0xA5U << EFC_TIME_REGWE_Pos) | \
                                             (6U << EFC_TIME_RWAITCYC_Pos) | \
                                             (335U << EFC_TIME_FREQ_Pos))

/**
 * @brief   PLL lock-time counter window (500 us on 24 MHz RCH/2).
 */
#define UM32_PLLTSR_DEFAULT                 (RCM_PLLTSR_PLL_LT_EN | 12000U)

/**
 * @brief   Bounded poll limit for oscillator and PLL stabilization.
 */
#define UM32_CLOCK_POLL_LIMIT               2000000U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   CMSIS system core clock variable.
 */
uint32_t SystemCoreClock = UM32_HCLK;

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

#if !UM32_NO_INIT || defined(__DOXYGEN__)
/**
 * @brief   Waits until a masked status register matches an expected value.
 *
 * @param[in] regp      pointer to the volatile 32-bit status register
 * @param[in] mask      status bit mask
 * @param[in] expected  expected masked value
 * @return              The wait result.
 * @retval true         if the status matched within the poll limit.
 * @retval false        if the poll limit expired.
 */
static bool wait_reg32(volatile const uint32_t *regp,
                       uint32_t mask,
                       uint32_t expected) {
  uint32_t polls;

  for (polls = UM32_CLOCK_POLL_LIMIT; polls > 0U; polls--) {
    if ((*regp & mask) == expected) {
      return true;
    }
  }
  return false;
}

/**
 * @brief   Enables a Flash instruction or data cache with line prefetch.
 *
 * @param[in] cachep    pointer to the @p CACHE_TypeDef block
 */
static void enable_flash_cache(CACHE_TypeDef *cachep) {

  cachep->CTRL &= ~CACHE_CTRL_CACHE_EN;
  (void)wait_reg32(&cachep->STATUS, CACHE_STATUS_CACHE_STATUS, 0U);
  cachep->CTRL |= CACHE_CTRL_PREFETCH;
  cachep->CTRL |= CACHE_CTRL_CACHE_EN;
  (void)wait_reg32(&cachep->STATUS,
                   CACHE_STATUS_CACHE_STATUS,
                   CACHE_STATUS_CACHE_STATUS_1);
}
#endif /* !UM32_NO_INIT */

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Verifies that PLL0 is selected as the active SYSCLK source.
 *
 * @return              The clock status.
 * @retval true         if PLL0 is selected or clock init is disabled.
 * @retval false        if SYSCLK failed to switch to PLL0.
 *
 * @notapi
 */
bool um32_clock_is_ready(void) {

#if !UM32_NO_INIT
  return (bool)((RCM->CFGR0 & RCM_CFGR0_SYS_SWS) == RCM_CFGR0_SYS_SWS_1);
#else
  return true;
#endif
}

/**
 * @brief   UM324xF clocks and PLL initialization.
 * @note    All the involved constants come from @p board.h and
 *          @p mcuconf.h / @p xmcuconf.h.
 * @note    This function runs from @p __early_init() before @p .data and
 *          @p .bss are initialized.
 *
 * @special
 */
void um32_clock_init(void) {

  /* DWT cycle counter enabled for safety timeouts and realtime counter.*/
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CYCCNT = 0U;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

  /* Unlock RCM registers (RCMPR resets locked; left unlocked for peripheral
     clock gates and resets even when UM32_NO_INIT is TRUE).*/
  RCM->RCMPR = UM32_RCM_UNLOCK_KEY;

#if !UM32_NO_INIT
  RCM->CIER  = 0U;

  /* Ensure RCH is running and switch SYSCLK back to RCH before touching PLL0.*/
  RCM->CR0 |= RCM_CR0_RCH_EN;
  if (!wait_reg32(&RCM->CR0, RCM_CR0_RCH_STB, RCM_CR0_RCH_STB)) {
    return;
  }
  RCM->CFGR0 &= ~RCM_CFGR0_SYS_SW;
  if (!wait_reg32(&RCM->CFGR0, RCM_CFGR0_SYS_SWS, 0U)) {
    return;
  }
  RCM->CR0 &= ~RCM_CR0_PLL0EN;
  if (!wait_reg32(&RCM->CR0, RCM_CR0_PLL0STB, 0U)) {
    return;
  }

  /* Select integer PLL mode with spread-spectrum disabled; COUNT = 2
     (RCM_PLL0CFGR2_COUNT_1, reset value) keeps dither disabled
     (COUNT[0] = 0) and holds the fractional modulator logic in reset
     (COUNT[1] = 1).*/
  RCM->PLL0CFGR1 = (0U << RCM_PLL0CFGR1_SSC_MODE_Pos) |
                   (0U << RCM_PLL0CFGR1_SLOPE_Pos);
  RCM->PLL0CFGR2 = (0U << RCM_PLL0CFGR2_MODE_Pos) |
                   (0U << RCM_PLL0CFGR2_FRAC_Pos) |
                   RCM_PLL0CFGR2_COUNT_1;

  /* Set maximum Flash wait states before raising HCLK.*/
  EFC->TIME = UM32_EFC_TIME_MAX;

#if (UM32_ALLOW_OVERCLOCK == TRUE) && (UM32_SYSCLK > 288000000U)
  /* Enable analog boost mode trim (vendor SystemInit sequence for errata B0,
     raising internal analog/regulator margin for >288 MHz operation).*/
  ANALOG->BOOSTKEY  = ANALOG_BOOSTKEY_UNLOCK;
  ANALOG->UNLOCK    = ANALOG_UNLOCK_KEY;
  ANALOG->BOOSTTRIM = (ANALOG->BOOSTTRIM & ~ANALOG_BOOSTTRIM_TRIM) |
                      ANALOG_BOOSTTRIM_TRIM_BOOST;
  ANALOG->BOOSTKEY  = ANALOG_BOOSTKEY_LOCK;
  ANALOG->UNLOCK    = ANALOG_UNLOCK_LOCK;
  __DSB();
#endif

  /* Route PH0 and PH1 to analog mode without pulls for the XTH crystal.*/
  RCM->AHB1CKENR |= RCM_AHB1CKENR_GPIOHEN;
  RCM->AHB1RSTR &= ~RCM_AHB1RSTR_GPIOHRST;
  GPIOH->PULL &= ~((3U << 16U) | 3U);
  GPIOH->MODE |= 0xFU;

  /* Start external crystal oscillator XTH.*/
  RCM->CR0 = (RCM->CR0 & ~(RCM_CR0_XTH_BYP | RCM_CR0_XTH_SFRB |
                           RCM_CR0_XTHSS | RCM_CR0_XTH_SF)) |
             RCM_CR0_XTHSS | UM32_XTH_SF;
  RCM->CR0 |= RCM_CR0_XTH_EN;
  if (!wait_reg32(&RCM->CR0, RCM_CR0_XTH_STB, RCM_CR0_XTH_STB)) {
    return;
  }

  /* Configure and lock PLL0 from XTH.*/
  RCM->PLLTSR = UM32_PLLTSR_DEFAULT;
  RCM->CR0 |= RCM_CR0_PLLSRC_XTH;
  RCM->PLL0CFGR0 = (UM32_PLL0_DM << RCM_PLL0CFGR0_PLL0_DM_Pos) |
                   (UM32_PLL0_DN << RCM_PLL0CFGR0_PLL0_DN_Pos) |
                   (UM32_PLL0_DP << RCM_PLL0CFGR0_PLL0_DP_Pos);
  RCM->PLL0CFGR0 |= RCM_PLL0CFGR0_PLL0_CFGEN;
  RCM->CR0 |= RCM_CR0_PLL0EN;
  if (!wait_reg32(&RCM->CR0, RCM_CR0_PLL0STB, RCM_CR0_PLL0STB)) {
    return;
  }

  /* Configure bus dividers, timer clock selections and USB/SDIO prescaler,
     then switch SYSCLK to PLL0.*/
  RCM->CFGR0 = (RCM->CFGR0 & ~(RCM_CFGR0_AHB_DIV | RCM_CFGR0_APB0_DIV |
                               RCM_CFGR0_APB1_DIV | RCM_CFGR0_APB2_DIV |
                               RCM_CFGR0_APB3_DIV)) |
               UM32_HPRE | UM32_PPRE0 | UM32_PPRE1 | UM32_PPRE2 | UM32_PPRE3;
  RCM->CFGR1 = (RCM->CFGR1 & ~(RCM_CFGR1_USB_SDIO_DIV |
                               RCM_CFGR1_TIM_CLK_SEL1 |
                               RCM_CFGR1_TIM_CLK_SEL2)) |
               ((UM32_USB_DIV - 1U) << RCM_CFGR1_USB_SDIO_DIV_Pos) |
               UM32_TIM_CLK_SEL1 | UM32_TIM_CLK_SEL2;
  RCM->CFGR0 = (RCM->CFGR0 & ~RCM_CFGR0_SYS_SW) | RCM_CFGR0_SYS_SW_1;
  if (!wait_reg32(&RCM->CFGR0, RCM_CFGR0_SYS_SWS, RCM_CFGR0_SYS_SWS_1)) {
    return;
  }

  /* Set target Flash wait states and enable instruction and data caches.*/
  EFC->TIME = UM32_EFC_TIME;
  enable_flash_cache(ICACHE);
  enable_flash_cache(DCACHE);
#endif /* !UM32_NO_INIT */
}

/** @} */
