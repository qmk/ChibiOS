/*
    T3 Gemstone - Copyright (C) 2026 T3 Foundation (https://t3vakfi.org).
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
 * @file    RTIv1/hal_wdg_lld.c
 * @brief   AM67 (J722S) MCU RTI windowed watchdog (DWWD) low level driver
 *          source.
 * @details Hardware: the DWWD of MCU_RTI0 at @p AM67_MCU_RTI0_BASE,
 *          compatible ti,j7-rti-wdt. Its device-tree status is "reserved",
 *          so no Linux driver binds it and this driver owns the module.
 *
 * @par Enable sequence
 *      The preload, window size and reaction are written while the
 *      watchdog is still disabled, then the enable key is written. Writing
 *      the disable key and the service keys before the enable key makes
 *      the hardware refuse the enable, WDSTATUS then reports a start time
 *      and a window violation (0x28).
 *
 * @par Stopping
 *      Once enabled, the DWWD ignores the disable key and keeps counting
 *      until a reset. @p drvStop() therefore leaves it running: unless the
 *      application keeps servicing it, the reaction follows within one
 *      timeout. A later @p drvStart() accepts only the timeout already
 *      programmed.
 *
 * @par Expiry
 *      Measured on the T3 Gemstone O1 (stock Linux image, reaction 0x5):
 *      when the servicing stops, WDSTATUS reads 0x32 within one timeout,
 *      but no reset follows. The R5F keeps running and neither the MCU
 *      domain nor the SoC is reset, Linux does not notice. Where the reset
 *      reaction is routed is outside this driver.
 *
 * @addtogroup WDG
 * @{
 */

#include "hal.h"

#if (HAL_USE_WDG == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if (AM67_WDG_USE_RTI0 == TRUE) || defined(__DOXYGEN__)
hal_wdg_driver_c WDGD1;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static inline uint32_t rti_get(hal_wdg_driver_c *wdgp, uint32_t off) {

  return *(volatile uint32_t *)(wdgp->base + off);
}

static inline void rti_put(hal_wdg_driver_c *wdgp, uint32_t off,
                           uint32_t value) {

  *(volatile uint32_t *)(wdgp->base + off) = value;
}

/**
 * @brief   Converts a timeout into preload units.
 * @details The timeout is (RTIDWDPRLD + 1) * 2^13 / RTICLK, this returns
 *          RTIDWDPRLD + 1. It is rounded down, the watchdog never waits
 *          longer than requested.
 *
 * @param[in] timeout_ms    timeout in milliseconds
 * @return                  The preload units, zero if the timeout cannot
 *                          be expressed.
 */
static uint32_t wdg_timeout_to_units(uint32_t timeout_ms) {
  uint64_t units;

  units = ((uint64_t)timeout_ms * (uint64_t)AM67_MCU_RTI0_CLOCK) /
          (1000ULL * (uint64_t)RTI_DWD_PRESCALE);
  if (units > ((uint64_t)RTI_DWDPRLD_MAX + 1ULL)) {
    return 0U;
  }

  return (uint32_t)units;
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level WDG driver initialization.
 *
 * @notapi
 */
void wdg_lld_init(void) {

#if AM67_WDG_USE_RTI0 == TRUE
  wdgObjectInit(&WDGD1);
  WDGD1.base = AM67_MCU_RTI0_BASE;
#endif
}

/**
 * @brief   Configures and enables the watchdog.
 * @details If the watchdog is already running, from an earlier start in
 *          this boot, its configuration cannot be changed: the start
 *          succeeds only if the configuration asks for the programmed
 *          timeout and the window and reaction are the driver's (100%
 *          window, reset), and then services it.
 *
 * @param[in] wdgp      pointer to the @p hal_wdg_driver_c object
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the watchdog is running.
 * @retval HAL_RET_CONFIG_ERROR if the watchdog is already running with a
 *                              different timeout, window or reaction.
 * @retval HAL_RET_HW_FAILURE   if the hardware refused the enable.
 *
 * @notapi
 */
msg_t wdg_lld_start(hal_wdg_driver_c *wdgp) {
  const hal_wdg_config_t *config = (const hal_wdg_config_t *)wdgp->config;
  uint32_t prld;

  chDbgAssert(config != NULL, "config missing");

  /* Validated by wdg_lld_setcfg(), the units are not zero.*/
  prld = wdg_timeout_to_units(config->timeout_ms) - 1U;

  if (rti_get(wdgp, RTI_DWDCTRL) == RTI_DWDCTRL_ENABLE) {
    if ((rti_get(wdgp, RTI_DWDPRLD) != prld) ||
        (rti_get(wdgp, RTI_WWDSIZECTRL) != RTI_WWDSIZE_100_PERCENT) ||
        (rti_get(wdgp, RTI_WWDRXNCTRL) != RTI_WWDRXN_RESET)) {
      return HAL_RET_CONFIG_ERROR;
    }
    wdg_lld_reset(wdgp);

    return HAL_RET_SUCCESS;
  }

  rti_put(wdgp, RTI_DWDPRLD, prld);

  /* 100% window: servicing at any point in the period is accepted.*/
  rti_put(wdgp, RTI_WWDSIZECTRL, RTI_WWDSIZE_100_PERCENT);
  rti_put(wdgp, RTI_WWDRXNCTRL, RTI_WWDRXN_RESET);

  /* The enable key comes last, see the file header.*/
  rti_put(wdgp, RTI_DWDCTRL, RTI_DWDCTRL_ENABLE);
  if (rti_get(wdgp, RTI_DWDCTRL) != RTI_DWDCTRL_ENABLE) {
    return HAL_RET_HW_FAILURE;
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Stops the driver.
 * @note    The watchdog keeps running, see the file header.
 *
 * @param[in] wdgp      pointer to the @p hal_wdg_driver_c object
 *
 * @notapi
 */
void wdg_lld_stop(hal_wdg_driver_c *wdgp) {

  (void)wdgp;
}

/**
 * @brief   WDG configuration.
 * @details Accepted only while starting, the timeout of a running
 *          watchdog cannot be changed.
 *
 * @param[in] wdgp      pointer to the @p hal_wdg_driver_c object
 * @param[in] config    pointer to the @p hal_wdg_config_t structure
 * @return              The configuration pointer, or @p NULL if invalid.
 *
 * @notapi
 */
const hal_wdg_config_t *wdg_lld_setcfg(hal_wdg_driver_c *wdgp,
                                       const hal_wdg_config_t *config) {

  if (wdgp->state != HAL_DRV_STATE_STARTING) {
    return NULL;
  }

  if ((config == NULL) || (wdg_timeout_to_units(config->timeout_ms) == 0U)) {
    return NULL;
  }

  return config;
}

/**
 * @brief   Selects one of the pre-defined WDG configurations.
 * @details Always fails, there is no default timeout.
 *
 * @param[in] wdgp      pointer to the @p hal_wdg_driver_c object
 * @param[in] cfgnum    driver configuration number
 * @return              @p NULL, always.
 *
 * @notapi
 */
const hal_wdg_config_t *wdg_lld_selcfg(hal_wdg_driver_c *wdgp,
                                       unsigned cfgnum) {
  (void)wdgp;
  (void)cfgnum;

  return NULL;
}

/**
 * @brief   Reloads the watchdog counter.
 *
 * @param[in] wdgp      pointer to the @p hal_wdg_driver_c object
 *
 * @notapi
 */
void wdg_lld_reset(hal_wdg_driver_c *wdgp) {

  rti_put(wdgp, RTI_WDKEY, RTI_WDKEY_FIRST);
  rti_put(wdgp, RTI_WDKEY, RTI_WDKEY_SECOND);
}

/**
 * @brief   Reads the raw WDSTATUS register.
 * @details Reports the violation flags of the running watchdog, it
 *          reads zero while the servicing is in order. Whether the value
 *          survives the reset caused by an expiry is not verified.
 *
 * @param[in] wdgp      pointer to the @p hal_wdg_driver_c object
 * @return              The raw WDSTATUS register value.
 *
 * @notapi
 */
uint32_t wdg_lld_status(hal_wdg_driver_c *wdgp) {

  return rti_get(wdgp, RTI_WDSTATUS);
}

#endif /* HAL_USE_WDG == TRUE */

/** @} */
