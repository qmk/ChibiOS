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
 * @file    CH32V407/hal_lld.c
 * @brief   CH32V407 HAL subsystem low level driver source.
 *
 * @addtogroup HAL
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   System PLL source selection, the PLL configured by this module.
 */
#define CH32_SYSPLLSRC_PLL                  (6U << RCC_CFGR2_SYSPLLSRC_Pos)

/**
 * @brief   Flash unlock sequence, the same keys unlock both the standard
 *          and the fast mode registers.
 */
#define CH32_FLASH_KEY1                     0x45670123U
#define CH32_FLASH_KEY2                     0xCDEF89ABU

/**
 * @brief   End of the RAM when 64kB of it are used as zero wait flash.
 */
#define CH32_RAM136K_END                    0x20022000U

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

/* End of the RAM the image has been linked for, from the linker script.*/
extern uint8_t __ram0_end__[];

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Checks that the RAM assumed by the linker script exists.
 * @details An option bit gives 64kB of the RAM to the zero wait flash. An
 *          image linked for the whole RAM would start on such a device and
 *          fail when it gets to the missing part.
 * @note    The opposite mismatch is not an error: the image runs with less
 *          RAM than available, and what it has above 512kB of flash is
 *          slower than expected.
 *
 * @return              The operation result.
 * @retval false        if the RAM is there.
 * @retval true         if the image is linked for more RAM than available.
 */
static bool hal_lld_ram_check(void) {

  return (bool)(((FLASH->OBR & FLASH_OBR_RAM_CODE_MOD_Msk) ==
                 FLASH_OBR_RAM_CODE_MOD_C576_R136) &&
                ((uint32_t)__ram0_end__ > CH32_RAM136K_END));
}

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
 *          maximum HB frequency. The wait is stretched for that case, it
 *          is longer than asked in the others.
 */
#define CH32_ENTRY_TIME(us)                                                 \
  ((us) * ((CH32_HCLK_MAX + CH32_HCLK - 1U) / CH32_HCLK))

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
 * @brief   Sets the divider of the flash clock.
 * @details The field is writable with both the standard and the fast mode
 *          locks open, they are closed again on return.
 *
 * @return              The operation result.
 * @retval false        if the divider has been set.
 * @retval true         if the divider does not read back as written.
 */
static bool hal_lld_flash_configure(void) {

  if ((FLASH->CTLR & FLASH_CTLR_LOCK) != 0U) {
    FLASH->KEYR = CH32_FLASH_KEY1;
    FLASH->KEYR = CH32_FLASH_KEY2;
  }
  if ((FLASH->CTLR & FLASH_CTLR_FLOCK) != 0U) {
    FLASH->MODEKEYR = CH32_FLASH_KEY1;
    FLASH->MODEKEYR = CH32_FLASH_KEY2;
  }
  FLASH->CTLR  = (FLASH->CTLR & ~FLASH_CTLR_SCKMOD_Msk) | CH32_FLASHBITS;
  FLASH->CTLR |= FLASH_CTLR_LOCK | FLASH_CTLR_FLOCK;

  return (bool)((FLASH->CTLR & FLASH_CTLR_SCKMOD_Msk) != CH32_FLASHBITS);
}

/**
 * @brief   Configures the clock tree as specified in @p xmcuconf.h.
 *
 * @return              The operation result.
 * @retval false        if the clock tree has been configured.
 * @retval true         if an oscillator, the PLL, the flash divider or
 *                      the clock switch did not respond, the clock tree
 *                      is left as it is at that point and the caller halts
 *                      the system, as the STM32 platforms do.
 */
static bool hal_lld_clock_configure(void) {

  /* The HSI is always on and the system runs from it while the rest of
     the clock tree is stopped and set up again. The HSI is
     within the limit of the flash clock with any divider setting, the
     one found is good until the final one is installed.*/
  RCC->CTLR |= RCC_CTLR_HSION;
  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_HSIRDY,
                          CH32_ENTRY_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                          NULL)) {
    return true;
  }
  RCC->CFGR0 = (RCC->CFGR0 & ~RCC_CFGR0_SW_Msk) | CH32_SW_HSI;
  if (halRegWaitMatch32X(&RCC->CFGR0, RCC_CFGR0_SWS_Msk,
                         CH32_SW_HSI << RCC_CFGR0_SWS_Pos,
                         CH32_ENTRY_TIME(CH32_SYSCLK_SWITCH_TIME), NULL)) {
    return true;
  }

  /* All the PLLs are stopped, any of them could have been the source of
     the system clock. The gate must be closed for changing the source.*/
  RCC->CFGR2 &= ~(RCC_CFGR2_SYSPLL_GATE | RCC_CFGR2_UTMI1ON |
                  RCC_CFGR2_UTMI2ON);
  RCC->CTLR  &= ~(RCC_CTLR_PLLON | RCC_CTLR_USBHS_PLLON |
                  RCC_CTLR_ETH_PLLON | RCC_CTLR_CSSON);
  if (halRegWaitAllClear32X(&RCC->CTLR,
                            RCC_CTLR_PLLRDY | RCC_CTLR_USBHS_PLLRDY |
                            RCC_CTLR_ETH_PLLRDY,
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
  RCC->CFGR0 = (RCC->CFGR0 & ~(RCC_CFGR0_HPRE_Msk   | RCC_CFGR0_PPRE1_Msk |
                               RCC_CFGR0_PPRE2_Msk  | RCC_CFGR0_PLLSRC_Msk |
                               RCC_CFGR0_PLLMUL_Msk)) |
               CH32_HPRE | CH32_PPRE1 | CH32_PPRE2;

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
  /* PLL setup and routing to the system clock switch with the gate still
     closed, then its activation.*/
  RCC->CFGR0 |= CH32_PLLSRC | CH32_PLLMUL;
  RCC->CFGR2 = (RCC->CFGR2 & ~(RCC_CFGR2_SYSPLLSRC_Msk |
                               RCC_CFGR2_SYSPLLDIV_Msk)) |
               CH32_SYSPLLSRC_PLL | CH32_SYSPLLDIV;
  if (halRegWaitMatch32X(&RCC->CFGR2,
                         RCC_CFGR2_SYSPLLSRC_Msk | RCC_CFGR2_SYSPLLDIV_Msk,
                         CH32_SYSPLLSRC_PLL | CH32_SYSPLLDIV,
                         CH32_SETUP_TIME(CH32_SYSCLK_SWITCH_TIME), NULL)) {
    return true;
  }
  RCC->CTLR |= RCC_CTLR_PLLON;
  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_PLLRDY,
                          CH32_SETUP_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                          NULL)) {
    return true;
  }
#endif /* CH32_ACTIVATE_PLL == TRUE */

  /* Flash divider for the final frequency, then the switch.*/
  if (hal_lld_flash_configure()) {
    return true;
  }
#if CH32_SW != CH32_SW_HSI
#if CH32_ACTIVATE_PLL == TRUE
  RCC->CFGR2 |= RCC_CFGR2_SYSPLL_GATE;
#endif
  RCC->CFGR0 |= CH32_SW;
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
 * @brief   CH32V407 clocks initialization.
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
#endif

  /* After the clocks because the flash clock is known to be valid and the
     timeouts are exact from here.*/
  halSftFailOnError(hal_lld_ram_check(), "ramsize");

#if CH32_NO_INIT == FALSE
  halSftFailOnError(hal_lld_low_speed_clocks_configure(), "lsclkinit");
#endif

#if CH32_PSRAM_ENABLED == TRUE
  halSftFailOnError(ch32_psram_start(), "psram");
#endif
}

/**
 * @brief   Starts the 480MHz PLL of the USBHS controllers.
 * @details The PLL is shared: it can clock the USBHS controllers, the I2S
 *          units and the ADC. It is started for its first user and stopped when the
 *          last one calls @p ch32_usbhs_pll_disable(). The UTMI clocks of
 *          both the PHYs are enabled with it.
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
                         RCC_CFGR2_USBHSPLLCLK_Msk)) !=
          (CH32_USBHSPLLSRC | CH32_USBHSPLLCLK)) {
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
                                   RCC_CFGR2_USBHSPLLCLK_Msk)) |
                   CH32_USBHSPLLSRC | CH32_USBHSPLLCLK;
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

  /* The UTMI clocks are enabled when the PLL is stable. The manual and the
     vendor header disagree on which bit belongs to which controller, both
     are set.*/
  sts = chSysGetStatusAndLockX();
  RCC->CFGR2 |= RCC_CFGR2_UTMI1ON | RCC_CFGR2_UTMI2ON;
  chSysRestoreStatusX(sts);

  return false;
#else
  return true;
#endif
}

/**
 * @brief   Releases the 480MHz PLL of the USBHS controllers.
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
    RCC->CFGR2 &= ~(RCC_CFGR2_UTMI1ON | RCC_CFGR2_UTMI2ON);
    RCC->CTLR  &= ~RCC_CTLR_USBHS_PLLON;
  }
  chSysRestoreStatusX(sts);
}

/**
 * @brief   Starts the PLL of the Ethernet unit.
 * @details The PLL multiplies the HSE clock by 20, the PHY requires an HSE
 *          clock of 25MHz.
 * @note    The HSE frequency is not checked here, a driver has to check
 *          @p CH32_ETHPLL_AVAILABLE at build time.
 * @note    The Ethernet driver is the only user of this PLL.
 *
 * @return              The operation status.
 * @retval false        if the PLL is stable.
 * @retval true         if the HSE is not active or the PLL did not start.
 *
 * @api
 */
bool ch32_eth_pll_enable(void) {
  syssts_t sts;

  if ((RCC->CTLR & RCC_CTLR_HSERDY) == 0U) {
    return true;
  }

  sts = chSysGetStatusAndLockX();
  RCC->CTLR |= RCC_CTLR_ETH_PLLON;
  chSysRestoreStatusX(sts);

  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_ETH_PLLRDY,
                          CH32_CFG_OSCILLATORS_STARTUP_TIME, NULL)) {
    ch32_eth_pll_disable();
    return true;
  }

  return false;
}

/**
 * @brief   Stops the PLL of the Ethernet unit.
 *
 * @api
 */
void ch32_eth_pll_disable(void) {
  syssts_t sts;

  sts = chSysGetStatusAndLockX();
  RCC->CTLR &= ~RCC_CTLR_ETH_PLLON;
  chSysRestoreStatusX(sts);
}

/**
 * @brief   Selects and starts the clock of an I2S unit.
 * @details The source is the one selected with @p CH32_I2S2SRC and
 *          @p CH32_I2S3SRC.
 *
 * @param[in] unit      I2S unit number, 2 or 3
 * @return              The operation status.
 * @retval false        if the clock is running.
 * @retval true         if the USBHS PLL is required and did not start.
 *
 * @special
 */
bool ch32_i2s_clock_enable(unsigned unit) {
  uint32_t mask = (unit == 2U) ? RCC_CFGR2_I2S2SRC : RCC_CFGR2_I2S3SRC;
  uint32_t src  = (unit == 2U) ? CH32_I2S2SRC : CH32_I2S3SRC;
  syssts_t sts;

  if (src == CH32_I2SSRC_USBHSPLL) {
    if (ch32_usbhs_pll_enable()) {
      return true;
    }
    sts = chSysGetStatusAndLockX();
    RCC->CFGR2 = (RCC->CFGR2 & ~RCC_CFGR2_I2SPLLSRC) | mask;
    chSysRestoreStatusX(sts);
  }
  else {
    sts = chSysGetStatusAndLockX();
    RCC->CFGR2 &= ~mask;
    chSysRestoreStatusX(sts);
  }

  return false;
}

/**
 * @brief   Releases the clock of an I2S unit.
 * @pre     Called once for each @p ch32_i2s_clock_enable() that succeeded.
 *
 * @param[in] unit      I2S unit number, 2 or 3
 *
 * @special
 */
void ch32_i2s_clock_disable(unsigned unit) {
  uint32_t mask = (unit == 2U) ? RCC_CFGR2_I2S2SRC : RCC_CFGR2_I2S3SRC;
  uint32_t src  = (unit == 2U) ? CH32_I2S2SRC : CH32_I2S3SRC;

  if (src == CH32_I2SSRC_USBHSPLL) {
    syssts_t sts;

    sts = chSysGetStatusAndLockX();
    RCC->CFGR2 &= ~mask;
    chSysRestoreStatusX(sts);
    ch32_usbhs_pll_disable();
  }
}

/** @} */
