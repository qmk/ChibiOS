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
 * @file    RTCv1/hal_rtc_lld.h
 * @brief   WCH RTC subsystem low level driver header.
 *
 * @addtogroup RTC
 * @{
 */

#ifndef HAL_RTC_LLD_H
#define HAL_RTC_LLD_H

#if HAL_USE_RTC || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    Implementation capabilities
 * @{
 */
/**
 * @brief   Number of alarms available.
 */
#define RTC_ALARMS                          1

/**
 * @brief   Presence of a periodic wakeup unit.
 */
#define RTC_SUPPORTS_PERIODIC_WAKEUP        FALSE
/** @} */

/**
 * @brief   Time of the zero value of the counter, in seconds since the UNIX
 *          epoch.
 * @details The counter holds the seconds elapsed since 1980-01-01, which is
 *          the first date that the HAL can represent.
 */
#define CH32_RTC_EPOCH                      315532800

/**
 * @brief   Alarm specification from a time in seconds since the UNIX epoch.
 * @note    This driver uses @p rtc_alarm_t for the value of the seconds
 *          counter that triggers the alarm. It is an absolute time, it does
 *          not repeat and it must be later than the current time.
 */
#define RTC_ALARM(sec)                      ((uint32_t)((sec) - CH32_RTC_EPOCH))

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(CH32_HAS_RTC)
#error "CH32_HAS_RTC not defined in registry"
#endif

#if CH32_HAS_RTC == FALSE
#error "RTC not present in the selected device"
#endif

#if CH32_RTCCLK == 0U
#error "RTC has no clock source selected"
#endif

#if !defined(CH32_RTC_BUS_CLOCK)
#error "CH32_RTC_BUS_CLOCK not defined in registry"
#endif

#if CH32_RTC_BUS_CLOCK < (CH32_RTCCLK * 3U)
#error "CH32_RTC_BUS_CLOCK frequency is too low for RTC"
#endif

#if CH32_RTCCLK > 0x100000U
#error "CH32_RTCCLK frequency exceeds the range of the RTC prescaler"
#endif

/**
 * @brief   Prescaler value giving a count per second.
 */
#define CH32_RTC_PRER_BITS                  (CH32_RTCCLK - 1U)

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the RTC driver structure.
 */
#define rtc_lld_driver_fields                                               \
  /* Pointer to the RTC registers block.*/                                  \
  RTC_TypeDef               *rtc

/**
 * @brief   Low level fields of the RTC configuration structure.
 * @note    The common field @p cr is not used and must be zero, @p prer is
 *          the value of the PSCR register. It is loaded only when the
 *          backup domain is not already initialized but it must always
 *          match the running prescaler, which is not readable.
 */
#define rtc_lld_config_fields

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  void rtc_lld_init(void);
  msg_t rtc_lld_start(hal_rtc_driver_c *rtcp);
  void rtc_lld_stop(hal_rtc_driver_c *rtcp);
  const hal_rtc_config_t *rtc_lld_setcfg(hal_rtc_driver_c *rtcp,
                                         const hal_rtc_config_t *config);
  const hal_rtc_config_t *rtc_lld_selcfg(hal_rtc_driver_c *rtcp,
                                         unsigned cfgnum);
  void rtc_lld_set_callback(hal_rtc_driver_c *rtcp, drv_cb_t cb);
  void rtc_lld_serve_interrupt(hal_rtc_driver_c *rtcp);
  msg_t rtc_lld_set_datetime(hal_rtc_driver_c *rtcp,
                             const rtc_datetime_t *timespec);
  msg_t rtc_lld_get_datetime(hal_rtc_driver_c *rtcp,
                             rtc_datetime_t *timespec);
  msg_t rtc_lld_set_alarm(hal_rtc_driver_c *rtcp,
                          rtcalarm_t alarm,
                          const rtc_alarm_t *alarmspec);
  msg_t rtc_lld_get_alarm(hal_rtc_driver_c *rtcp,
                          rtcalarm_t alarm,
                          rtc_alarm_t *alarmspec);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_RTC */

#endif /* HAL_RTC_LLD_H */

/** @} */
