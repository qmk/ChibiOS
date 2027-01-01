/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    This file is part of ChibiOS.

    ChibiOS is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation version 3 of the License.

    ChibiOS is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/**
 * @file    rt/src/chvt.c
 * @brief   Time and Virtual Timers module code.
 *
 * @addtogroup time
 * @details Time and Virtual Timers related APIs and services.
 * @{
 */

#include <string.h>

#include "ch.h"

/*===========================================================================*/
/* Module local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Module exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Module local types.                                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Module local variables.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Module local functions.                                                   */
/*===========================================================================*/

#if (CH_DBG_ENABLE_ASSERTS != FALSE) && (PORT_CORES_NUMBER > 1)
static inline void vt_assert_access(const virtual_timer_t *vtp) {

  chDbgAssert((vtp->owner == NULL) || (vtp->owner == currcore),
              "invalid core");
}

static inline void vt_assert_owner(const virtual_timer_t *vtp) {

  chDbgAssert(vtp->owner == currcore, "invalid core");
}

static inline void vt_claim(virtual_timer_t *vtp) {

  vtp->owner = currcore;
}

static inline void vt_release(virtual_timer_t *vtp) {

  vtp->owner = NULL;
}
#else /* VT ownership checks disabled */
#define vt_assert_access(vtp)               ((void)0)
#define vt_assert_owner(vtp)                ((void)0)
#define vt_claim(vtp)                       ((void)0)
#define vt_release(vtp)                     ((void)0)
#endif /* VT ownership checks disabled */

#if (CH_CFG_ST_TIMEDELTA > 0) || defined(__DOXYGEN__)
/**
 * @brief   Alarm time setup.
 * @note    An RFCU fault is registered if the system time skips past
 *          <tt>(now + delay)</tt>, the deadline is skipped forward
 *          in order to compensate for the event.
 *
 * @param[in] vtlp      pointer to a @p virtual_timers_list_t structure
 * @param[in] now       last known system time
 * @param[in] delay     delay over @p now
 */
static void vt_set_alarm(virtual_timers_list_t *vtlp,
                         systime_t now,
                         sysinterval_t delay) {
  sysinterval_t currdelta;

  /* Initial delta is what is configured statically.*/
  currdelta = vtlp->lastdelta;

  if (delay < currdelta) {
    /* We need to avoid that the system time goes past the alarm we are
       going to set before the alarm is actually set.*/
    delay = currdelta;
  }
  else if (unlikely(delay > VT_MAX_DELAY)) {
    /* The delta does not fit in the physical timer or it leaves too little
       headroom: a timer driver could take an alarm that far away for one
       that has just been missed. The remaining time is programmed when the
       alarm triggers.*/
    delay = VT_MAX_DELAY;
  }

  /* Deadline skip detection and correction loop.*/
  while (true) {
    sysinterval_t nowdelta;
    systime_t newnow;

    /* Setting up the alarm on the next deadline.*/
    port_timer_set_alarm(chTimeAddX(now, delay));

    /* Check on current time, we need to detect the error condition where
       current time skipped past the calculated deadline.
       Note that the "<" condition is intentional, we want to make sure
       that the alarm is set before the deadline is reached because the
       comparison could happen on the transition depending on the timer
       architecture.*/
    newnow = chVTGetSystemTimeX();
    nowdelta = chTimeDiffX(now, newnow);
    if (likely(nowdelta < delay)) {
      break;
    }

    /* Trying again with a more relaxed minimum delta.*/
    currdelta += (sysinterval_t)1;

    /* Current time becomes the new "base" time.*/
    now = newnow;
    delay = currdelta;
  }

  /* Checking if a skip occurred.*/
  if (currdelta > vtlp->lastdelta) {
    vtlp->lastdelta = currdelta;
#if CH_CFG_USE_RFCU == TRUE
    chRFCUCollectFaultsI(CH_RFCU_VT_INSUFFICIENT_DELTA);
#else
    /* Assertions as fallback.*/
    chDbgAssert(false, "insufficient delta");
#endif
  }
}

/**
 * @brief   Inserts a timer as first element in a delta list.
 * @note    This is the special case when the delta list is initially empty.
 *
 * @param[in] vtlp      pointer to a @p virtual_timers_list_t structure
 * @param[in] vtp       pointer to a @p virtual_timer_t object
 * @param[in] now       last known system time
 * @param[in] delay     delay over @p now
 */
static void vt_insert_first(virtual_timers_list_t *vtlp,
                            virtual_timer_t *vtp,
                            systime_t now,
                            sysinterval_t delay) {
  sysinterval_t currdelta;

  /* The delta list is empty, the current time becomes the new
     delta list base time, the timer is inserted.*/
  vtlp->lasttime = now;
  ch_dlist_insert_after(&vtlp->dlist, &vtp->dlist, delay);

  /* Initial delta is what is configured statically.*/
  currdelta = vtlp->lastdelta;

  /* If the requested delay is lower than the minimum safe delta then it
     is raised to the minimum safe value.*/
  if (delay < currdelta) {
    /* We need to avoid that the system time goes past the alarm we are
       going to set before the alarm is actually set.*/
    delay = currdelta;
  }
  else if (unlikely(delay > VT_MAX_DELAY)) {
    /* The delta does not fit in the physical timer or it leaves too little
       headroom: a timer driver could take an alarm that far away for one
       that has just been missed. The remaining time is programmed when the
       alarm triggers.*/
    delay = VT_MAX_DELAY;
  }

  /* Being the first element inserted in the list the alarm timer
     is started.*/
  port_timer_start_alarm(chTimeAddX(vtlp->lasttime, delay));

  /* Deadline skip detection and correction loop.*/
  while (true) {
    systime_t newnow;

    /* Check on current time, we need to detect the error condition where
       current time skipped past the calculated deadline.
       Note that the "<" condition is intentional, we want to make sure
       that the alarm is set before the deadline is reached because the
       comparison could happen on the transition depending on the timer
       architecture.*/
    newnow = chVTGetSystemTimeX();
    if (likely(chTimeDiffX(now, newnow) < delay)) {
      break;
    }

    /* Trying again with a more relaxed minimum delta.*/
    currdelta += (sysinterval_t)1;

    /* Current time becomes the new "base" time.*/
    now = newnow;
    delay = currdelta;

    /* Programming and checking the alarm must use the same time base.*/
    port_timer_set_alarm(chTimeAddX(now, delay));
  }

  /* Checking if a skip occurred.*/
  if (currdelta > vtlp->lastdelta) {
    vtlp->lastdelta = currdelta;
#if CH_CFG_USE_RFCU == TRUE
    chRFCUCollectFaultsI(CH_RFCU_VT_INSUFFICIENT_DELTA);
#else
    /* Assertions as fallback.*/
    chDbgAssert(false, "insufficient delta");
#endif
  }
}

/**
 * @brief   Converts a delay to a delta-list coordinate.
 * @note    An RFCU fault is registered if the addition is not representable,
 *          the result is saturated to the furthest representable deadline.
 *
 * @param[in] nowdelta  delta between the list base and current time
 * @param[in] delay     delay over current time
 * @return              The delta from the list base.
 */
static sysinterval_t vt_add_delta(sysinterval_t nowdelta,
                                  sysinterval_t delay) {

  if (unlikely(delay > (TIME_INFINITE - nowdelta))) {
#if CH_CFG_USE_RFCU == TRUE
    chRFCUCollectFaultsI(CH_RFCU_VT_INTERVAL_OVERFLOW);
#else
    chDbgAssert(false, "interval overflow");
#endif

    return TIME_INFINITE;
  }

  return nowdelta + delay;
}
#endif /* CH_CFG_ST_TIMEDELTA > 0 */

/**
 * @brief   Enqueues a virtual timer in a virtual timers list.
 *
 * @param[in] vtlp      pointer to a @p virtual_timers_list_t structure
 * @param[in] vtp       pointer to a @p virtual_timer_t object
 * @param[in] delay     delay over current system time
 */
static void vt_enqueue(virtual_timers_list_t *vtlp,
                       virtual_timer_t *vtp,
                       sysinterval_t delay) {
  sysinterval_t delta;

#if CH_CFG_ST_TIMEDELTA > 0
  {
    sysinterval_t nowdelta;
    systime_t now = chVTGetSystemTimeX();
    ch_delta_list_t *first = ch_dlist_next(&vtlp->dlist);

    /* Special case where the timers list is empty.*/
    if (first == &vtlp->dlist) {

      vt_insert_first(vtlp, vtp, now, delay);

      return;
    }

    /* Delay as delta from 'lasttime'.*/
    nowdelta = chTimeDiffX(vtlp->lasttime, now);
    delta    = vt_add_delta(nowdelta, delay);

    /* Checking if this timer would become the first in the delta list, this
       requires changing the current alarm setting.*/
    if (delta < first->delta) {

      /* The list base time is moved to the current time together with the
         alarm. The alarm can be reprogrammed again before it triggers, the
         time elapsed from an old base could exceed the systime_t range.*/
      vtlp->lasttime = now;
      first->delta -= delta;
      ch_dlist_insert_after(&vtlp->dlist, &vtp->dlist, delay);

      vt_set_alarm(vtlp, now, delay);

      return;
    }
  }
#else /* CH_CFG_ST_TIMEDELTA == 0 */

  /* Delta is initially equal to the specified delay.*/
  delta = delay;
#endif /* CH_CFG_ST_TIMEDELTA == 0 */

  ch_dlist_insert(&vtlp->dlist, &vtp->dlist, delta);
}

/*===========================================================================*/
/* Module exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Initializes a @p virtual_timer_t object.
 * @note    Explicit initialization is not required before calling
 *          @p chVTDoSetI() or @p chVTDoSetContinuousI() because those
 *          functions initialize a disarmed object before inserting it.
 * @note    A fully disarmed timer has no instance affinity.
 * @note    The replacing forms @p chVTSetI(), @p chVTSet(),
 *          @p chVTSetContinuousI(), and @p chVTSetContinuous() require an
 *          initialized object because they first check and reset it if armed.
 *
 * @param[out] vtp      pointer to a @p virtual_timer_t object
 *
 * @init
 */
void chVTObjectInit(virtual_timer_t *vtp) {

  vtp->dlist.next = NULL;
  vt_release(vtp);
}

/**
 * @brief   Disposes a virtual timer.
 * @pre     The timer must not be armed.
 * @note    A callback-active timer is still bound to its owning OS instance.
 * @note    Objects disposing does not involve freeing memory but just
 *          performing checks that make sure that the object is in a
 *          state compatible with operations stop.
 * @note    If the option @p CH_CFG_HARDENING_LEVEL is greater than zero then
 *          the object is also cleared, attempts to use the object would likely
 *          result in a clean memory access violation because dereferencing
 *          of @p NULL pointers rather than dereferencing previously valid
 *          pointers.
 *
 * @param[in] vtp       pointer to a @p virtual_timer_t object
 *
 * @dispose
 */
void chVTObjectDispose(virtual_timer_t *vtp) {

  chDbgCheck(vtp != NULL);

  vt_assert_access(vtp);

  /* A disarmed timer uses a null sentinel, it is not a circular queue.*/
  chDbgAssert(vtp->dlist.next == NULL, "object in use");

#if CH_CFG_HARDENING_LEVEL > 0
  memset((void *)vtp, 0, sizeof (virtual_timer_t));
#endif
}

/**
 * @brief   Enables a one-shot virtual timer.
 * @details The timer is enabled and programmed to trigger after the delay
 *          specified as parameter.
 * @pre     The timer must not be already armed before calling this function.
 * @note    The callback function is invoked from interrupt context.
 * @note    A callback-active timer may only be rearmed from its owning OS
 *          instance. A fully disarmed timer may be armed on any instance.
 * @note    In tickless mode, a delay that cannot be represented relative to
 *          the current timer-list base reports
 *          @p CH_RFCU_VT_INTERVAL_OVERFLOW and saturates the deadline at
 *          @p TIME_INFINITE from that base.
 *          If VT RFCU collection is disabled, a debug assertion is used
 *          instead.
 *
 * @param[out] vtp      pointer to a @p virtual_timer_t object
 * @param[in] delay     the number of ticks before the operation times out, the
 *                      special values are handled as follows:
 *                      - @a TIME_INFINITE is allowed but interpreted as a
 *                        normal time specification.
 *                      - @a TIME_IMMEDIATE this value is not allowed.
 * @param[in] vtfunc    the timer callback function. After invoking the
 *                      callback the timer is disabled and the structure can
 *                      be disposed or reused.
 * @param[in] par       a parameter that will be passed to the callback
 *                      function
 *
 * @iclass
 */
void chVTDoSetI(virtual_timer_t *vtp, sysinterval_t delay,
                vtfunc_t vtfunc, void *par) {
  virtual_timers_list_t *vtlp = &currcore->vtlist;

  chDbgCheckClassI();
  chDbgCheck((vtp != NULL) && (vtfunc != NULL) && (delay != TIME_IMMEDIATE));

  /* Claiming the timer for this instance.*/
  vt_claim(vtp);

  /* Timer initialization.*/
  vtp->par     = par;
  vtp->func    = vtfunc;
  vtp->reload  = (sysinterval_t)0;

  /* Inserting the timer in the delta list.*/
  vt_enqueue(vtlp, vtp, delay);
}

/**
 * @brief   Enables a continuous virtual timer.
 * @details The timer is enabled and programmed to trigger after the delay
 *          specified as parameter.
 * @pre     The timer must not be already armed before calling this function.
 * @note    The callback function is invoked from interrupt context.
 * @note    A callback-active timer may only be rearmed from its owning OS
 *          instance. A fully disarmed timer may be armed on any instance.
 * @note    In tickless mode, a delay that cannot be represented relative to
 *          the current timer-list base reports
 *          @p CH_RFCU_VT_INTERVAL_OVERFLOW and saturates the deadline at
 *          @p TIME_INFINITE from that base.
 *          If VT RFCU collection is disabled, a debug assertion is used
 *          instead.
 *
 * @param[out] vtp      pointer to a @p virtual_timer_t object
 * @param[in] delay     the number of ticks before the operation times out, the
 *                      special values are handled as follows:
 *                      - @a TIME_INFINITE is allowed but interpreted as a
 *                        normal time specification.
 *                      - @a TIME_IMMEDIATE this value is not allowed.
 * @param[in] vtfunc    the timer callback function. After invoking the
 *                      callback the timer is restarted.
 * @param[in] par       a parameter that will be passed to the callback
 *                      function
 *
 * @iclass
 */
void chVTDoSetContinuousI(virtual_timer_t *vtp, sysinterval_t delay,
                          vtfunc_t vtfunc, void *par) {
  virtual_timers_list_t *vtlp = &currcore->vtlist;

  chDbgCheckClassI();
  chDbgCheck((vtp != NULL) && (vtfunc != NULL) && (delay != TIME_IMMEDIATE));

  /* Claiming the timer for this instance.*/
  vt_claim(vtp);

  /* Timer initialization.*/
  vtp->par     = par;
  vtp->func    = vtfunc;
  vtp->reload  = delay;

  /* Inserting the timer in the delta list.*/
  vt_enqueue(vtlp, vtp, delay);
}

/**
 * @brief   Disables a Virtual Timer.
 * @pre     The timer must be in armed state before calling this function.
 * @pre     The timer must be owned by the current OS instance.
 * @post    The timer reload interval is cleared.
 *
 * @param[in] vtp       pointer to a @p virtual_timer_t object
 *
 * @iclass
 */
void chVTDoResetI(virtual_timer_t *vtp) {
  virtual_timers_list_t *vtlp = &currcore->vtlist;
  ch_delta_list_t *next;
#if CH_CFG_ST_TIMEDELTA > 0
  systime_t now;
  sysinterval_t nowdelta, delta;
#endif

  chDbgCheckClassI();
  chDbgCheck(vtp != NULL);
  chDbgAssert(chVTIsArmedI(vtp), "timer not armed");

  vt_assert_owner(vtp);

  /* Fetching the successor while the timer is still linked.*/
  next = ch_dlist_next(&vtp->dlist);

  /* An explicit reset also cancels any pending automatic reload.*/
  vtp->reload = (sysinterval_t)0;
  vt_release(vtp);

#if CH_CFG_ST_TIMEDELTA == 0

  /* The delta of the timer is added to the next timer.*/
  next->delta += vtp->dlist.delta;

  /* Removing the element from the delta list, marking it as not armed.*/
  (void) ch_dlist_dequeue(&vtp->dlist);
  vtp->dlist.next = NULL;

  /* The above code changes the value in the header when the removed element
     is the last of the list, restoring it.*/
  vtlp->dlist.delta = (sysinterval_t)-1;
#else /* CH_CFG_ST_TIMEDELTA > 0 */

  /* If the timer is not the first of the list then it is simply unlinked
     else the operation is more complex.*/
  if (!ch_dlist_isfirst(&vtlp->dlist, &vtp->dlist)) {

    /* Removing the element from the delta list.*/
    (void) ch_dlist_dequeue(&vtp->dlist);

    /* Adding delta to the next element, if it is not the last one.*/
    next->delta += vtp->dlist.delta;

    /* Marking timer as not armed.*/
    vtp->dlist.next = NULL;

    /* Special case when the removed element from the last position in the list,
       the value in the header must be restored, just doing it is faster than
       checking then doing.*/
    vtlp->dlist.delta = (sysinterval_t)-1;

    return;
  }

  /* Removing the first timer from the list, marking it as not armed.*/
  ch_dlist_remove_first(&vtlp->dlist);
  vtp->dlist.next = NULL;

  /* If the list become empty then the alarm timer is stopped and done.*/
  if (next == &vtlp->dlist) {

    port_timer_stop_alarm();

    return;
  }

  /* The delta of the removed timer is added to the new first timer.*/
  next->delta += vtp->dlist.delta;

  /* Distance in ticks between the last alarm event and current time.*/
  now = chVTGetSystemTimeX();
  nowdelta = chTimeDiffX(vtlp->lasttime, now);

  /* If the current time surpassed the time of the next element in list
     then the event interrupt is already pending, just return.*/
  if (nowdelta >= next->delta) {
    return;
  }

  /* Distance from the next scheduled event and now, the list base time is
     moved to the current time together with the alarm. The time elapsed from
     an old base could exceed the systime_t range when the alarm triggers.*/
  delta = next->delta - nowdelta;
  next->delta = delta;
  vtlp->lasttime = now;

  /* Setting up the alarm.*/
  vt_set_alarm(vtlp, now, delta);
#endif /* CH_CFG_ST_TIMEDELTA > 0 */
}

/**
 * @brief   Returns the remaining time interval before next timer trigger.
 * @note    This function can be called while the timer is active.
 * @pre     The timer must be owned by the current OS instance.
 *
 * @param[in] vtp       pointer to a @p virtual_timer_t object
 * @return              The remaining time interval.
 *
 * @iclass
 */
sysinterval_t chVTGetRemainingIntervalI(virtual_timer_t *vtp) {
  virtual_timers_list_t *vtlp = &currcore->vtlist;
  sysinterval_t delta;
  ch_delta_list_t *dlp;

  chDbgCheckClassI();

  vt_assert_owner(vtp);

  delta = (sysinterval_t)0;
  dlp = ch_dlist_next(&vtlp->dlist);
  do {
    delta += dlp->delta;
    if (dlp == &vtp->dlist) {
#if CH_CFG_ST_TIMEDELTA > 0
      systime_t now = chVTGetSystemTimeX();
      sysinterval_t nowdelta = chTimeDiffX(vtlp->lasttime, now);
      if (nowdelta > delta) {
        return (sysinterval_t)0;
      }
      return delta - nowdelta;
#else
      return delta;
#endif
    }
    dlp = ch_dlist_next(dlp);
  } while (dlp != &vtlp->dlist);

  chDbgAssert(false, "timer not in list");

  return (sysinterval_t)-1;
}

/**
 * @brief   Virtual timers ticker.
 * @note    The system lock is released before entering the callback and
 *          re-acquired immediately after. It is callback's responsibility
 *          to acquire the lock if needed. This is done in order to reduce
 *          interrupts jitter when many timers are in use.
 *
 * @iclass
 */
void chVTDoTickI(void) {
  virtual_timers_list_t *vtlp = &currcore->vtlist;
#if CH_CFG_ST_TIMEDELTA == 0
  ch_delta_list_t *dlp;
#else
  virtual_timer_t *vtp;
  vtfunc_t func;
  void *par;
  sysinterval_t nowdelta;
  systime_t now;
#endif

  chDbgCheckClassI();

#if CH_CFG_ST_TIMEDELTA == 0
  vtlp->systime++;
  dlp = ch_dlist_next(&vtlp->dlist);
  if (dlp != &vtlp->dlist) {
    /* The list is not empty, processing elements on top.*/
    --dlp->delta;
    while (dlp->delta == (sysinterval_t)0) {
      virtual_timer_t *vtp;
      vtfunc_t func;
      void *par;

      /* Triggered timer.*/
      vtp = (virtual_timer_t *)dlp;

      vt_assert_owner(vtp);

      /* Preserving callback information while still protected.*/
      func = vtp->func;
      par  = vtp->par;

      /* Removing the element from the delta list, marking it as not armed.*/
      (void) ch_dlist_dequeue(&vtp->dlist);
      vtp->dlist.next = NULL;

      chSysUnlockFromISR();
      func(vtp, par);
      chSysLockFromISR();

      /* If a reload is defined and the callback left the timer disarmed then
         it needs to be restarted.*/
      if ((vtp->reload > (sysinterval_t)0) && !chVTIsArmedI(vtp)) {
        vt_assert_owner(vtp);
        ch_dlist_insert(&vtlp->dlist, &vtp->dlist, vtp->reload);
      }
#if (CH_DBG_ENABLE_ASSERTS != FALSE) && (PORT_CORES_NUMBER > 1)
      else if (!chVTIsArmedI(vtp)) {
        vt_release(vtp);
      }
#endif
      /* The callback and reload processing can change the first timer.*/
      dlp = ch_dlist_next(&vtlp->dlist);
    }
  }
#else /* CH_CFG_ST_TIMEDELTA > 0 */

  /* Looping through timers consuming all timers with deltas lower or equal
     than the interval between "now" and "lasttime".*/
  while (true) {
    systime_t lasttime;

    /* First timer in the delta list.*/
    vtp = (virtual_timer_t *)ch_dlist_next(&vtlp->dlist);

    /* Delta between current time and last execution time.*/
    now = chVTGetSystemTimeX();
    nowdelta = chTimeDiffX(vtlp->lasttime, now);

    /* Loop break condition.
       Note that the list scan is limited by the delta list header having
       "vtlp->dlist.delta == (sysinterval_t)-1" which is greater than all
       deltas*/
    if (nowdelta < vtp->dlist.delta) {
      break;
    }

    vt_assert_owner(vtp);

    /* Last time deadline is updated to the next timer's time.*/
    lasttime = chTimeAddX(vtlp->lasttime, vtp->dlist.delta);
    vtlp->lasttime = lasttime;

    /* Preserving callback information while still protected.*/
    func = vtp->func;
    par  = vtp->par;

    /* Removing the timer from the list, marking it as not armed.*/
    (void) ch_dlist_dequeue(&vtp->dlist);
    vtp->dlist.next = NULL;

    /* If the list becomes empty then the alarm is disabled.*/
    if (ch_dlist_isempty(&vtlp->dlist)) {
      port_timer_stop_alarm();
    }

    /* The callback is invoked outside the kernel critical section, it
       is re-entered on the callback return. Note that "lasttime" can be
       modified within the callback if some timer function is called.*/
    chSysUnlockFromISR();

    func(vtp, par);

    chSysLockFromISR();

    /* If a reload is defined and the callback left the timer disarmed then
       it needs to be restarted.*/
    if (unlikely((vtp->reload > (sysinterval_t)0) && !chVTIsArmedI(vtp))) {
      sysinterval_t basedelta, delay, delta, elapsed;
      bool postponed;

      vt_assert_owner(vtp);

      /* Refreshing the elapsed time after spending time in the callback for
         a more accurate detection of too fast reloads.*/
      now = chVTGetSystemTimeX();
      elapsed = chTimeDiffX(lasttime, now);

#if CH_CFG_USE_RFCU == TRUE
      /* Checking if the required reload is feasible.*/
      if (elapsed > vtp->reload) {
        /* System time is already past the deadline, logging the fault and
           proceeding with a minimum delay.*/
        chRFCUCollectFaultsI(CH_RFCU_VT_SKIPPED_DEADLINE);
      }
#else /* CH_CFG_USE_RFCU == FALSE */
      /* Assertions as fallback.*/
      chDbgAssert(elapsed <= vtp->reload, "skipped deadline");
#endif /* CH_CFG_USE_RFCU == TRUE */

      /* A reached or skipped phase deadline is deferred by the physical
         minimum delta. The ticker returns after insertion so the callback
         cannot be invoked repeatedly from the same interrupt.*/
      postponed = elapsed >= vtp->reload;
      if (postponed) {
        delay = vtlp->lastdelta;
      }
      else {
        delay = vtp->reload - elapsed;
      }

      /* Special case where the timers list is empty.*/
      if (ch_dlist_isempty(&vtlp->dlist)) {

        vt_insert_first(vtlp, vtp, now, delay);

        return;
      }

      /* Delay as delta from the current list base, which could have been
         replaced by timer operations performed within the callback.*/
      basedelta = chTimeDiffX(vtlp->lasttime, now);
      delta = vt_add_delta(basedelta, delay);

      /* Insert into delta list. */
      ch_dlist_insert(&vtlp->dlist, &vtp->dlist, delta);

      /* Deferred reloads give all due timers another interrupt opportunity.*/
      if (postponed) {
        vt_set_alarm(vtlp, now, delay);

        return;
      }
    }
#if (CH_DBG_ENABLE_ASSERTS != FALSE) && (PORT_CORES_NUMBER > 1)
    else if (!chVTIsArmedI(vtp)) {
      vt_release(vtp);
    }
#endif
  }

  /* If the list is empty, nothing else to do.*/
  if (ch_dlist_isempty(&vtlp->dlist)) {
    return;
  }

  /* The "unprocessed nowdelta" time slice is added to "last time"
     and subtracted to next timer's delta.*/
  vtlp->lasttime += nowdelta;
  vtp->dlist.delta -= nowdelta;

  /* Update alarm time to next timer.*/
  vt_set_alarm(vtlp, now, vtp->dlist.delta);
#endif /* CH_CFG_ST_TIMEDELTA > 0 */
}

#if (CH_CFG_USE_TIMESTAMP == TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Generates a monotonic time stamp.
 * @details This function generates a monotonic time stamp synchronized with
 *          the system time. The time stamp has the same resolution of
 *          system time.
 * @note    There is an assumption, this function must be called at
 *          least once before the system time wraps back to zero or
 *          synchronization is lost. You may use a periodic virtual timer with
 *          a very large interval in order to keep time stamps synchronized
 *          by calling this function.
 *
 * @return              The time stamp.
 *
 * @iclass
 */
systimestamp_t chVTGetTimeStampI(void) {
  os_instance_t * oip = currcore;
  systimestamp_t last, stamp;
  systime_t now;

  chDbgCheckClassI();

  /* Current system time.*/
  now = chVTGetSystemTimeX();

  /* Last time stamp generated.*/
  last = oip->vtlist.laststamp;

  /* Interval between the last time stamp and current time used for a new
     time stamp. Note that this fails if the interval is larger than a
     systime_t type.*/
  stamp = last + (systimestamp_t)chTimeDiffX((systime_t)last, now);

  chDbgAssert(oip->vtlist.laststamp <= stamp, "wrapped");

  /* Storing the new stamp.*/
  oip->vtlist.laststamp = stamp;

  return stamp;
}

/**
 * @brief   Resets and re-synchronizes the time stamps monotonic counter.
 *
 * @iclass
 */
void chVTResetTimeStampI(void) {

  chDbgCheckClassI();

  currcore->vtlist.laststamp = (systimestamp_t)chVTGetSystemTimeX();
}

#endif /* CH_CFG_USE_TIMESTAMP == TRUE */

/** @} */
