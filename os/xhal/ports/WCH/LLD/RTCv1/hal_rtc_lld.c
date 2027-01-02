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
 * @file    RTCv1/hal_rtc_lld.c
 * @brief   WCH RTC subsystem low level driver source.
 * @details The unit is a 32 bits counter with a prescaler and an alarm, it
 *          has no calendar. The date is converted by the HAL.
 *
 * @addtogroup RTC
 * @{
 */

#include "hal.h"

#if HAL_USE_RTC || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   RTC clock cycles kept free for a write before the second ends.
 * @note    This is the minimum. A write takes up to two cycles and must not
 *          end together with the second, one more cycle can pass before it
 *          starts.
 */
#define RTC_WRITE_CYCLES                    4U

/**
 * @brief   Flags cleared by writing zero, writing one has no effect.
 */
#define RTC_CTLRL_W0C_MASK                  (RTC_CTLRL_SECF | RTC_CTLRL_ALRF | \
                                             RTC_CTLRL_OWF | RTC_CTLRL_RSF)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   RTC driver identifier.
 */
hal_rtc_driver_c RTCD1;

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Last alarm value, the register is write only.
 */
static uint32_t rtc_alarm;

/**
 * @brief   Default configuration.
 */
static const hal_rtc_config_t rtc_default_config = {
  .cr                       = 0U,
  .prer                     = CH32_RTC_PRER_BITS
};

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Enters a critical zone where the registers can be written.
 * @details A write takes up to two RTC clock cycles to complete, about 60uS
 *          with a 32kHz clock, and the next one must not start before.
 *          The wait is done here, for the previous write, and outside of
 *          the critical zone unless the caller is already in one.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 * @return              The status to be restored on exit.
 *
 * @notapi
 */
static syssts_t rtc_lock_writable(hal_rtc_driver_c *rtcp) {

  while (true) {
    syssts_t sts = chSysGetStatusAndLockX();

    if ((rtcp->rtc->CTLRL & RTC_CTLRL_RTOFF) != 0U) {
      return sts;
    }
    chSysRestoreStatusX(sts);
  }
}

/**
 * @brief   Enters the configuration mode, the flags are not altered.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 *
 * @notapi
 */
static void rtc_enter_config(hal_rtc_driver_c *rtcp) {

  rtcp->rtc->CTLRL = RTC_CTLRL_W0C_MASK | RTC_CTLRL_CNF;
}

/**
 * @brief   Leaves the configuration mode, this starts the write.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 *
 * @notapi
 */
static void rtc_exit_config(hal_rtc_driver_c *rtcp) {

  rtcp->rtc->CTLRL = RTC_CTLRL_W0C_MASK;
}

/**
 * @brief   Reads the counter and the prescaler as a consistent pair.
 * @note    The prescaler is reloaded one RTC clock cycle before the counter
 *          is incremented. A pair read in that cycle is one second behind,
 *          it is read again until the cycle is over.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 * @param[in] prer      prescaler reload value, zero accepts any pair
 * @param[out] divp     remaining prescaler counts
 * @return              The counter value.
 *
 * @notapi
 */
static uint32_t rtc_read_counter(hal_rtc_driver_c *rtcp, uint32_t prer,
                                 uint32_t *divp) {
  uint32_t cnt, div, divh;

  do {
    syssts_t sts = chSysGetStatusAndLockX();

    do {
      cnt  = (rtcp->rtc->CNTH << 16) | rtcp->rtc->CNTL;
      divh = rtcp->rtc->DIVH;
      div  = (divh << 16) | rtcp->rtc->DIVL;
    } while ((divh != rtcp->rtc->DIVH) ||
             (cnt != ((rtcp->rtc->CNTH << 16) | rtcp->rtc->CNTL)));

    chSysRestoreStatusX(sts);
  } while ((div == prer) && (prer != 0U));

  *divp = div;

  return cnt;
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/**
 * @brief   Interrupt service routine.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 *
 * @notapi
 */
void rtc_lld_serve_interrupt(hal_rtc_driver_c *rtcp) {
  uint32_t flags;
  syssts_t sts;

  /* Only the enabled sources are served and acknowledged. The flags cannot
     be cleared while a write is in progress, its end is waited for.*/
  sts   = rtc_lock_writable(rtcp);
  flags = rtcp->rtc->CTLRL & rtcp->rtc->CTLRH &
          (RTC_CTLRL_SECF | RTC_CTLRL_ALRF | RTC_CTLRL_OWF);
  rtcp->rtc->CTLRL = RTC_CTLRL_W0C_MASK & ~flags;
  chSysRestoreStatusX(sts);

  if ((flags & RTC_CTLRL_ALRF) != 0U) {
    sts = chSysGetStatusAndLockX();
    rtcp->events |= RTC_FLAGS_ALARM_A;
    chSysRestoreStatusX(sts);

    if (rtcp->cb != NULL) {
      rtcp->cb(rtcp);
    }
  }
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level RTC driver initialization.
 *
 * @notapi
 */
void rtc_lld_init(void) {

  rtcObjectInit(&RTCD1);
  RTCD1.rtc = RTC;
}

/**
 * @brief   Activates the RTC peripheral.
 * @note    The clock source is selected by the platform clock setup. The
 *          time is retained if the backup domain is already initialized,
 *          the alarm is disabled and must be set again.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 * @return              The operation result.
 *
 * @notapi
 */
msg_t rtc_lld_start(hal_rtc_driver_c *rtcp) {
  const hal_rtc_config_t *cfg;
  syssts_t sts;

  cfg = (const hal_rtc_config_t *)rtcp->config;
  if (cfg == NULL) {
    cfg = rtc_lld_selcfg(rtcp, 0U);
  }
  if (cfg == NULL) {
    return HAL_RET_CONFIG_ERROR;
  }

  rtcp->config = cfg;
  rtcp->events = 0U;

  if ((RCC->BDCTLR & RCC_BDCTLR_RTCEN) == 0U) {
    /* First start after a reset of the backup domain.*/
    RCC->BDCTLR |= RCC_BDCTLR_RTCEN;

    sts = rtc_lock_writable(rtcp);
    rtc_enter_config(rtcp);
    rtcp->rtc->PSCRH = cfg->prer >> 16;
    rtcp->rtc->PSCRL = cfg->prer & 0xFFFFU;
    rtc_exit_config(rtcp);
    chSysRestoreStatusX(sts);
  }

  /* All interrupts initially disabled.*/
  sts = rtc_lock_writable(rtcp);
  rtcp->rtc->CTLRH = 0U;

  /* The bus side copy of the registers is not valid after a reset until the
     synchronization flag is set again.*/
  rtcp->rtc->CTLRL = RTC_CTLRL_W0C_MASK & ~RTC_CTLRL_RSF;
  chSysRestoreStatusX(sts);
  while ((rtcp->rtc->CTLRL & RTC_CTLRL_RSF) == 0U) {
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the RTC peripheral.
 * @note    The counter keeps running.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 *
 * @notapi
 */
void rtc_lld_stop(hal_rtc_driver_c *rtcp) {
  syssts_t sts;

  sts = rtc_lock_writable(rtcp);
  rtcp->rtc->CTLRH = 0U;
  rtcp->rtc->CTLRL = RTC_CTLRL_W0C_MASK & ~RTC_CTLRL_ALRF;
  chSysRestoreStatusX(sts);

  rtcp->cb     = NULL;
  rtcp->events = 0U;
}

/**
 * @brief   RTC configuration.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 * @param[in] config    pointer to the @p hal_rtc_config_t structure
 * @return              A pointer to the accepted configuration.
 * @retval NULL         if the configuration is not valid.
 *
 * @notapi
 */
const hal_rtc_config_t *rtc_lld_setcfg(hal_rtc_driver_c *rtcp,
                                       const hal_rtc_config_t *config) {

  if (config == NULL) {
    return rtc_lld_selcfg(rtcp, 0U);
  }

  if ((config->cr != 0U) || (config->prer > 0xFFFFFU)) {
    return NULL;
  }

  return config;
}

/**
 * @brief   Selects one of the pre-defined RTC configurations.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 * @param[in] cfgnum    driver configuration number
 * @return              The configuration pointer.
 * @retval NULL         if the configuration does not exist.
 *
 * @notapi
 */
const hal_rtc_config_t *rtc_lld_selcfg(hal_rtc_driver_c *rtcp,
                                       unsigned cfgnum) {

  (void)rtcp;

  if (cfgnum != 0U) {
    return NULL;
  }

  return &rtc_default_config;
}

/**
 * @brief   Driver callback change notification.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 * @param[in] cb        callback function
 *
 * @notapi
 */
void rtc_lld_set_callback(hal_rtc_driver_c *rtcp, drv_cb_t cb) {

  (void)rtcp;
  (void)cb;
}

/**
 * @brief   Sets the current date and time.
 * @note    The counter has a resolution of one second, the milliseconds
 *          fraction is ignored, the new second starts with the write. The
 *          daylight saving flag is not stored.
 * @note    The alarm stays enabled. It triggers when the new time gets to it,
 *          also if it has already triggered.
 * @note    For one RTC clock cycle during this function an interrupt handler
 *          or another thread can read the new second with the old fraction.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 * @param[in] timespec  pointer to the date and time
 * @return              The operation result.
 *
 * @notapi
 */
msg_t rtc_lld_set_datetime(hal_rtc_driver_c *rtcp,
                           const rtc_datetime_t *timespec) {
  const hal_rtc_config_t *cfg = (const hal_rtc_config_t *)rtcp->config;
  rtc_time64_t tv;
  uint32_t cnt, div;
  syssts_t sts;
  msg_t msg;

  msg = rtcConvertDateTimeToTime64(timespec, &tv);
  if (msg != HAL_RET_SUCCESS) {
    return msg;
  }
  tv.tv_sec -= CH32_RTC_EPOCH;
  if (tv.tv_sec > (int64_t)0xFFFFFFFFU) {
    return HAL_RET_CONFIG_ERROR;
  }
  cnt = (uint32_t)tv.tv_sec;

  /* A write ending together with the current second would be incremented,
     the last RTC clock cycles of a second are avoided. This is not possible
     if the prescaler is too small.*/
  while (true) {
    sts = rtc_lock_writable(rtcp);
    (void)rtc_read_counter(rtcp, 0U, &div);
    if ((div >= RTC_WRITE_CYCLES) || (cfg->prer < (2U * RTC_WRITE_CYCLES))) {
      break;
    }
    chSysRestoreStatusX(sts);
  }
  rtc_enter_config(rtcp);
  rtcp->rtc->CNTH = cnt >> 16;
  rtcp->rtc->CNTL = cnt & 0xFFFFU;
  rtc_exit_config(rtcp);
  chSysRestoreStatusX(sts);

  /* The new time is readable when the write is over and the prescaler is
     reloaded, this happens with the next RTC clock cycle.*/
  sts = rtc_lock_writable(rtcp);
  chSysRestoreStatusX(sts);
  if (cfg->prer != 0U) {
    div = rtcp->rtc->DIVL;
    while (rtcp->rtc->DIVL == div) {
    }
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Gets the current date and time.
 * @note    At the end of a second the function waits up to one RTC clock
 *          cycle.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 * @param[out] timespec pointer to the date and time
 * @return              The operation result.
 *
 * @notapi
 */
msg_t rtc_lld_get_datetime(hal_rtc_driver_c *rtcp, rtc_datetime_t *timespec) {
  const hal_rtc_config_t *cfg = (const hal_rtc_config_t *)rtcp->config;
  rtc_time64_t tv;
  uint32_t div;

  tv.tv_sec  = (int64_t)rtc_read_counter(rtcp, cfg->prer, &div) +
               CH32_RTC_EPOCH;
  tv.tv_nsec = 0U;
  if (div <= cfg->prer) {
    tv.tv_nsec = (((cfg->prer - div) * 1000U) / (cfg->prer + 1U)) * 1000000U;
  }

  return rtcConvertTime64ToDateTime(&tv, timespec);
}

/**
 * @brief   Sets an alarm.
 * @details The alarm triggers when the counter gets to the value of the
 *          field @p alrmr, see @p RTC_ALARM().
 * @note    An alarm that is not later than the current time does not trigger.
 *          The setting takes some RTC clock cycles, an alarm for the next
 *          second can be missed if that second starts in the meantime.
 * @note    The time must not be set by an interrupt handler or by another
 *          thread during this function, the old alarm could be taken for the
 *          new one.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 * @param[in] alarm     alarm index
 * @param[in] alarmspec pointer to the alarm, @p NULL disables it
 * @return              The operation result.
 *
 * @notapi
 */
msg_t rtc_lld_set_alarm(hal_rtc_driver_c *rtcp,
                        rtcalarm_t alarm,
                        const rtc_alarm_t *alarmspec) {
  uint32_t reg, before, div;
  syssts_t sts;

  if (alarm >= (rtcalarm_t)RTC_ALARMS) {
    return HAL_RET_CONFIG_ERROR;
  }

  /* Disabled while it changes.*/
  sts = rtc_lock_writable(rtcp);
  rtcp->rtc->CTLRH = 0U;
  if (alarmspec != NULL) {
    /* Contrary to the manual the event comes at the end of the second in the
       register, that is when the counter gets to the following value.*/
    reg    = alarmspec->alrmr - 1U;
    before = rtc_read_counter(rtcp, 0U, &div);

    rtc_enter_config(rtcp);
    rtcp->rtc->ALRMH = reg >> 16;
    rtcp->rtc->ALRML = reg & 0xFFFFU;

    /* The flag is cleared by the write that leaves the configuration mode,
       the new value is transferred after it.*/
    rtcp->rtc->CTLRL = RTC_CTLRL_W0C_MASK & ~RTC_CTLRL_ALRF;
    chSysRestoreStatusX(sts);

    /* Enabled when the new value is in place. The old alarm can still trigger
       during the transfer: the flag is only good if the counter got to the
       new alarm in the meantime.*/
    sts = rtc_lock_writable(rtcp);
    if (((rtcp->rtc->CTLRL & RTC_CTLRL_ALRF) != 0U) &&
        ((reg - before) >= (rtc_read_counter(rtcp, 0U, &div) - before))) {
      rtcp->rtc->CTLRL = RTC_CTLRL_W0C_MASK & ~RTC_CTLRL_ALRF;
    }
    rtcp->rtc->CTLRH = RTC_CTLRH_ALRIE;
    rtc_alarm = alarmspec->alrmr;
  }
  chSysRestoreStatusX(sts);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Gets an alarm.
 * @note    The alarm register is not readable. The returned value is the last
 *          one set since the system reset, also if the alarm is disabled. It
 *          is zero if there is none.
 *
 * @param[in] rtcp      pointer to the @p hal_rtc_driver_c object
 * @param[in] alarm     alarm index
 * @param[out] alarmspec pointer to the alarm
 * @return              The operation result.
 *
 * @notapi
 */
msg_t rtc_lld_get_alarm(hal_rtc_driver_c *rtcp,
                        rtcalarm_t alarm,
                        rtc_alarm_t *alarmspec) {

  (void)rtcp;

  if (alarm >= (rtcalarm_t)RTC_ALARMS) {
    return HAL_RET_CONFIG_ERROR;
  }

  alarmspec->alrmr = rtc_alarm;

  return HAL_RET_SUCCESS;
}

#endif /* HAL_USE_RTC */

/** @} */
