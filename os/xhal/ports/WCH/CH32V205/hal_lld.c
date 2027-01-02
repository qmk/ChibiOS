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
 * @file    CH32V205/hal_lld.c
 * @brief   CH32V205 HAL subsystem low level driver source.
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
 */
#define CH32_FLASH_SAFE_BITS                (4U | FLASH_ACTLR_PFEN)

/**
 * @brief   Time allowed to a system clock switch, in microseconds.
 */
#define CH32_SYSCLK_SWITCH_TIME             1000U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Number of users of the USBHS PLL.
 */
static uint8_t usbhs_pll_users;

/**
 * @brief   The USBHS PLL was found running by its first user.
 * @details It has been started by code that does not go through this
 *          module, it is never stopped.
 */
static bool usbhs_pll_foreign;

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Timeout, in microseconds, of a wait performed while the system
 *          runs from the HSI during the clock setup.
 * @details The HAL converts timeouts using the final frequency of the
 *          counter, which in that phase is clocked by the HSI through the
 *          final bus prescaler. The wait is longer than asked when the
 *          final system clock is faster than the HSI, which is harmless,
 *          and is stretched here when it is slower.
 */
#if (CH32_SYSCLK >= CH32_HSICLK) || defined(__DOXYGEN__)
#define CH32_SETUP_TIME(us)                 (us)
#else
#define CH32_SETUP_TIME(us)                                                 \
  ((us) * ((CH32_HSICLK + CH32_SYSCLK - 1U) / CH32_SYSCLK))
#endif

/**
 * @brief   Timeout, in microseconds, of a wait performed before the final
 *          bus prescaler is installed.
 * @details The clock tree is whatever the previous program left, a
 *          bootloader for example: the counter can run at up to the
 *          maximum system clock. The wait is stretched for that case, it
 *          is longer than asked in the others.
 */
#define CH32_ENTRY_TIME(us)                                                 \
  ((us) * ((CH32_SYSCLK_MAX + CH32_HCLK - 1U) / CH32_HCLK))

/* The longest wait, counted at the final HCLK, must stay within the half
   range of the timeout counter.*/
#if ((CH32_HCLK + 999999U) / 1000000U) *                                    \
    CH32_ENTRY_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME) > 0x7FFFFFFFU
#error "CH32_CFG_OSCILLATORS_STARTUP_TIME too large for this HCLK"
#endif
#if ((CH32_HCLK + 999999U) / 1000000U) * CH32_CFG_LSE_STARTUP_TIME >        \
    0x7FFFFFFFU
#error "CH32_CFG_LSE_STARTUP_TIME too large for this HCLK"
#endif

#if (CH32_NO_INIT == FALSE) || defined(__DOXYGEN__)
/**
 * @brief   Configures the clock tree as specified in @p xmcuconf.h.
 *
 * @return              The operation result.
 * @retval false        if the clock tree has been configured.
 * @retval true         if an oscillator, the PLL or the clock switch did
 *                      not respond in time, the clock tree is left as it
 *                      is at that point and the caller halts the system,
 *                      as the STM32 platforms do.
 */
static bool hal_lld_clock_configure(void) {
  uint32_t cfgr0;

  /* Worst case flash settings while the frequency is not settled.*/
  FLASH->ACTLR = CH32_FLASH_SAFE_BITS;

  /* The HSI is always on and the system runs from it while the rest of
     the clock tree is stopped and set up again. Its low power mode, which
     a previous program could have left enabled, makes it a 1MHz clock: it
     is switched off, the trimming is preserved.*/
  RCC->CTLR = (RCC->CTLR & ~RCC_CTLR_HSILP) | RCC_CTLR_HSION;
  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_HSIRDY,
                          CH32_ENTRY_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                          NULL)) {
    return true;
  }
  RCC->CFGR0 &= ~RCC_CFGR0_SW_Msk;
  if (halRegWaitMatch32X(&RCC->CFGR0, RCC_CFGR0_SWS_Msk,
                         RCC_CFGR0_SW_HSI << RCC_CFGR0_SWS_Pos,
                         CH32_ENTRY_TIME(CH32_SYSCLK_SWITCH_TIME), NULL)) {
    return true;
  }
  RCC->CTLR &= ~(RCC_CTLR_PLLON | RCC_CTLR_CSSON);
  if (halRegWaitAllClear32X(&RCC->CTLR, RCC_CTLR_PLLRDY,
                            CH32_ENTRY_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                            NULL)) {
    return true;
  }
  RCC->CTLR &= ~RCC_CTLR_HSEON;
  if (halRegWaitAllClear32X(&RCC->CTLR, RCC_CTLR_HSERDY,
                            CH32_ENTRY_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                            NULL)) {
    return true;
  }

  /* Bus prescalers, set while running at the lowest frequency.*/
  cfgr0  = RCC->CFGR0;
  cfgr0 &= ~(RCC_CFGR0_HPRE_Msk   | RCC_CFGR0_PPRE1_Msk    |
             RCC_CFGR0_PPRE2_Msk  | RCC_CFGR0_PLLSRC_Msk   |
             RCC_CFGR0_PLLXTPRE_Msk | RCC_CFGR0_PLLMUL_Msk);
  cfgr0 |= CH32_HPRE | CH32_PPRE1 | CH32_PPRE2;
  RCC->CFGR0 = cfgr0;

#if CH32_HSE_ENABLED == TRUE
  /* HSE activation, the bypass setting can only change while it is off.*/
#if defined(CH32_HSE_BYPASS)
  RCC->CTLR |= RCC_CTLR_HSEBYP;
#else
  RCC->CTLR &= ~RCC_CTLR_HSEBYP;
#endif
  RCC->CTLR |= RCC_CTLR_HSEON;
  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_HSERDY,
                          CH32_SETUP_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                          NULL)) {
    return true;
  }
#endif

#if CH32_ACTIVATE_PLL == TRUE
  /* PLL setup and activation. The divider of the HSI entering the PLL is
     in the EXTEN block, it is set for an undivided clock.*/
#if CH32_PLLSRC == CH32_PLLSRC_HSI
#if CH32_PLLPRE_VALUE == 1
  EXTEND->CTR0 |= EXTEND_CTR0_HSIPRE;
#else
  EXTEND->CTR0 &= ~EXTEND_CTR0_HSIPRE;
#endif
#else /* CH32_PLLSRC == CH32_PLLSRC_HSE */
#if CH32_PLLPRE_VALUE == 2
  cfgr0 |= RCC_CFGR0_PLLXTPRE;
#endif
#endif /* CH32_PLLSRC == CH32_PLLSRC_HSE */
  cfgr0 |= CH32_PLLSRC | CH32_PLLMUL;
  RCC->CFGR0 = cfgr0;
  RCC->CTLR |= RCC_CTLR_PLLON;
  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_PLLRDY,
                          CH32_SETUP_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                          NULL)) {
    return true;
  }
#endif /* CH32_ACTIVATE_PLL == TRUE */

  /* Flash settings for the final frequency, then the switch. More wait
     states than required are harmless before it.*/
  FLASH->ACTLR = CH32_FLASHBITS;
#if CH32_SW != CH32_SW_HSI
  RCC->CFGR0 = cfgr0 | CH32_SW;
  if (halRegWaitMatch32X(&RCC->CFGR0, RCC_CFGR0_SWS_Msk,
                         CH32_SW << RCC_CFGR0_SWS_Pos,
                         CH32_SETUP_TIME(CH32_SYSCLK_SWITCH_TIME), NULL)) {
    return true;
  }
#endif

  return false;
}

/**
 * @brief   Starts the low speed clocks and selects the RTC one.
 * @details The access to the backup domain is left open if it is used.
 *
 * @return              The operation result.
 * @retval false        if the operation succeeded.
 * @retval true         if a timeout occurred.
 */
static bool hal_lld_low_speed_clocks_configure(void) {

#if CH32_LSI_ENABLED == TRUE
  RCC->RSTSCKR |= RCC_RSTSCKR_LSION;
  if (halRegWaitAllSet32X(&RCC->RSTSCKR, RCC_RSTSCKR_LSIRDY,
                          CH32_CFG_OSCILLATORS_STARTUP_TIME, NULL)) {
    return true;
  }
#endif

#if (CH32_LSE_ENABLED == TRUE) || (CH32_RTCSEL != CH32_RTCSEL_NOCLOCK)
  rccEnablePWR(true);
  rccEnableBKP(true);
  PWR->CTLR |= PWR_CTLR_DBP;

#if CH32_RTCSEL != CH32_RTCSEL_NOCLOCK
  /* The clock source can only be changed by a reset of the domain.*/
  if (((RCC->BDCTLR & RCC_BDCTLR_RTCSEL_Msk) != CH32_RTCSEL) &&
      ((RCC->BDCTLR & RCC_BDCTLR_RTCSEL_Msk) != CH32_RTCSEL_NOCLOCK)) {
    RCC->BDCTLR = RCC_BDCTLR_BDRST;
    RCC->BDCTLR = 0U;
  }
#endif

#if CH32_LSE_ENABLED == TRUE
  if ((RCC->BDCTLR & RCC_BDCTLR_LSEON) == 0U) {
#if defined(CH32_LSE_BYPASS)
    RCC->BDCTLR |= RCC_BDCTLR_LSEBYP;
#endif
    RCC->BDCTLR |= RCC_BDCTLR_LSEON;
  }
  if (halRegWaitAllSet32X(&RCC->BDCTLR, RCC_BDCTLR_LSERDY,
                          CH32_CFG_LSE_STARTUP_TIME, NULL)) {
    return true;
  }
#endif

#if CH32_RTCSEL != CH32_RTCSEL_NOCLOCK
  /* No effect if already selected.*/
  RCC->BDCTLR |= CH32_RTCSEL;
#endif
#endif

  return false;
}
#endif /* CH32_NO_INIT == FALSE */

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
     Measured on the CH32V205 with an image entered a second time without
     a reset, from thread mode, with the controller left in use.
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
 * @brief   CH32V205 clocks initialization.
 * @note    All the involved constants come from the file @p board.h and
 *          from @p xmcuconf.h.
 * @note    This function should be invoked just after the system reset,
 *          usually from @p __early_init(). It runs before the kernel is
 *          initialized, a failure ends in @p halSftFail().
 *
 * @special
 */
void ch32_clock_init(void) {

  /* The core SysTick is started free running on the HB clock, it is the
     timeouts counter of the HAL from now on and the kernel port adopts it
     as its realtime counter.*/
  QINGKE_STK(QINGKE_STK_CTLR) = 0U;
  QINGKE_STK(QINGKE_STK_SR)   = 0U;
  QINGKE_STK(QINGKE_STK_CMP)  = 0xFFFFFFFFU;
  QINGKE_STK(QINGKE_STK_CNT)  = 0U;
  QINGKE_STK(QINGKE_STK_CTLR) = QINGKE_STK_CTLR_STE | QINGKE_STK_CTLR_STCLK;

#if CH32_NO_INIT == FALSE
  halSftFailOnError(hal_lld_clock_configure(), "clkinit");
  halSftFailOnError(hal_lld_low_speed_clocks_configure(), "lsclkinit");
#endif
}

/**
 * @brief   Starts the 480MHz PLL of the USBHS controller.
 * @details The PLL is shared: it can clock the USBHS controller, the USBFS
 *          controller and the ADC. It is started for its first user and
 *          stopped when the last one calls @p ch32_usbhs_pll_disable().
 * @note    The PLL settings can only be written while the PLL is off, a PLL
 *          found running by its first user is never stopped and is used
 *          only if its settings are the required ones.
 *
 * @return              The operation result.
 * @retval false        if the PLL is running and locked, the caller is one
 *                      of its users.
 * @retval true         if the PLL reference is not a supported frequency, a
 *                      required oscillator is not running, or the PLL did
 *                      not lock in time. The caller is not one of its
 *                      users.
 *
 * @special
 */
bool ch32_usbhs_pll_enable(void) {

#if CH32_USBHSPLL_AVAILABLE == TRUE
  syssts_t sts;

  sts = chSysGetStatusAndLockX();
  if (usbhs_pll_users == 0U) {
    usbhs_pll_foreign = (bool)((RCC->CTLR & RCC_CTLR_USBHS_PLLON) != 0U);
    if (usbhs_pll_foreign) {
      /* Started by someone else: it is used as it is, if it is set up as
         required, and left alone otherwise.*/
      if ((RCC->CFGR2 & (RCC_CFGR2_USBHSPLLSRC_Msk |
                         RCC_CFGR2_USBHSPLLDIV_Msk |
                         RCC_CFGR2_USBHSPLL_REFSEL_Msk)) !=
          (CH32_USBHSPLLSRC | CH32_USBHSPLLDIV | CH32_USBHSPLL_REFSEL)) {
        chSysRestoreStatusX(sts);
        return true;
      }
    }
    else {
#if CH32_USBHSPLLSRC == CH32_USBHSPLLSRC_HSE
      if ((RCC->CTLR & RCC_CTLR_HSERDY) == 0U) {
        chSysRestoreStatusX(sts);
        return true;
      }
#endif
      RCC->CFGR2 = (RCC->CFGR2 & ~(RCC_CFGR2_USBHSPLLSRC_Msk |
                                   RCC_CFGR2_USBHSPLLDIV_Msk |
                                   RCC_CFGR2_USBHSPLL_REFSEL_Msk)) |
                   CH32_USBHSPLLSRC | CH32_USBHSPLLDIV | CH32_USBHSPLL_REFSEL;
      RCC->CTLR |= RCC_CTLR_USBHS_PLLON;
    }
  }
  usbhs_pll_users++;
  chSysRestoreStatusX(sts);

  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_USBHS_PLLRDY,
                          CH32_CFG_OSCILLATORS_STARTUP_TIME, NULL)) {
    ch32_usbhs_pll_disable();
    return true;
  }

  return false;
#else
  return true;
#endif
}

/**
 * @brief   Releases the 480MHz PLL of the USBHS controller.
 * @details The PLL is stopped when its last user releases it.
 * @pre     Called once for each @p ch32_usbhs_pll_enable() that succeeded.
 *
 * @special
 */
void ch32_usbhs_pll_disable(void) {
  syssts_t sts;

  sts = chSysGetStatusAndLockX();
  chDbgAssert(usbhs_pll_users > 0U, "unbalanced USBHS PLL release");
  usbhs_pll_users--;
  if ((usbhs_pll_users == 0U) && !usbhs_pll_foreign) {
    RCC->CTLR &= ~RCC_CTLR_USBHS_PLLON;
  }
  chSysRestoreStatusX(sts);
}

/** @} */
