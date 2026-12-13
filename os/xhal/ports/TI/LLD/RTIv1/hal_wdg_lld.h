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
 * @file    RTIv1/hal_wdg_lld.h
 * @brief   AM67 (J722S) MCU RTI windowed watchdog (DWWD) low level driver
 *          header.
 * @details The digital windowed watchdog (DWWD) of MCU_RTI0 counts
 *          RTICLK (@p AM67_MCU_RTI0_CLOCK). Its timeout is
 *          (RTIDWDPRLD + 1) * 2^13 / RTICLK, which limits it to about
 *          1.34 s at 25 MHz. Once enabled it cannot be disabled, only a
 *          reset stops it. No configurations array or default
 *          configuration exists: a timeout has no board-independent sane
 *          value.
 *
 * @addtogroup WDG
 * @{
 */

#ifndef HAL_WDG_LLD_H
#define HAL_WDG_LLD_H

#if (HAL_USE_WDG == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/* Register offsets, from TI's MCU+ SDK (cslr_rti.h).*/
#define RTI_DWDCTRL              0x90U
#define RTI_DWDPRLD              0x94U
#define RTI_WDSTATUS             0x98U
#define RTI_WDKEY                0x9CU
#define RTI_WWDRXNCTRL           0xA4U
#define RTI_WWDSIZECTRL          0xA8U

#define RTI_DWDCTRL_ENABLE       0xA98559DAU
#define RTI_WDKEY_FIRST          0x0000E51AU
#define RTI_WDKEY_SECOND         0x0000A35CU
#define RTI_WWDSIZE_100_PERCENT  0x00000005U
#define RTI_WWDRXN_RESET         0x00000005U
#define RTI_DWDPRLD_MAX          0x00000FFFU

/* RTIDWDPRLD granularity: the down-counter loads with
   (RTIDWDPRLD + 1) * 2^13 and decrements once per RTICLK tick.*/
#define RTI_DWD_PRESCALE         8192U

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @brief   WDGD1 driver enable switch.
 * @details If set to @p TRUE the support for MCU_RTI0 is included.
 */
#if !defined(AM67_WDG_USE_RTI0) || defined(__DOXYGEN__)
#define AM67_WDG_USE_RTI0    FALSE
#endif

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if (AM67_WDG_USE_RTI0 == TRUE) && (AM67_HAS_MCU_RTI0 == FALSE)
#error "MCU_RTI0 not present in the selected device"
#endif

#if AM67_WDG_USE_RTI0 == FALSE
#error "WDG driver activated but no RTI peripheral assigned"
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Low level fields of the WDG driver structure.
 */
#define wdg_lld_driver_fields                                               \
  /* RTI registers base address.*/                                          \
  uint32_t                  base

/**
 * @brief   Low level fields of the WDG configuration structure.
 */
#define wdg_lld_config_fields                                               \
  /* Watchdog timeout in milliseconds, rounded down to the 2^13 RTICLK      \
     granularity of the preload.*/                                          \
  uint32_t                  timeout_ms

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if (AM67_WDG_USE_RTI0 == TRUE) && !defined(__DOXYGEN__)
extern hal_wdg_driver_c WDGD1;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void wdg_lld_init(void);
  msg_t wdg_lld_start(hal_wdg_driver_c *wdgp);
  void wdg_lld_stop(hal_wdg_driver_c *wdgp);
  const hal_wdg_config_t *wdg_lld_setcfg(hal_wdg_driver_c *wdgp,
                                         const hal_wdg_config_t *config);
  const hal_wdg_config_t *wdg_lld_selcfg(hal_wdg_driver_c *wdgp,
                                         unsigned cfgnum);
  void wdg_lld_reset(hal_wdg_driver_c *wdgp);
  /* Diagnostics, not part of the generic WDG class contract. Returns the
     raw WDSTATUS register, the violation flags of the running watchdog.*/
  uint32_t wdg_lld_status(hal_wdg_driver_c *wdgp);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_WDG == TRUE */

#endif /* HAL_WDG_LLD_H */

/** @} */
