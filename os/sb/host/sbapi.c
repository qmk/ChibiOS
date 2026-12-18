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
 * @file    sb/host/sbhost.c
 * @brief   ARM SandBox host API code.
 *
 * @addtogroup ARM_SANDBOX_HOSTAPI
 * @{
 */

#include "ch.h"
#include "sb.h"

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

static thread_t *sb_msg_wait_timeout_s(sysinterval_t timeout) {
  thread_t *currtp = chThdGetSelfX();
  thread_t *tp;

  chDbgCheckClassS();

  /* The sender thread could have timed out in sbSendMessageTimeout() so
     repeating the wait if it did.*/
  do {
    if (!chMsgIsPendingI(currtp)) {
      if (chSchGoSleepTimeoutS(CH_STATE_WTMSG, timeout) != MSG_OK) {
        return NULL;
      }
    }
  } while (ch_queue_isempty(&currtp->msgqueue));

  /* Returning the first sender, it remains queued until release.*/
  tp = threadref(currtp->msgqueue.next);

  return tp;
}

/*===========================================================================*/
/* Module exported functions.                                                */
/*===========================================================================*/

void sb_fastc_nop(sb_class_t *sbp, struct port_extctx *ectxp) {

  (void)sbp;

  ectxp->r0 = (uint32_t)CH_RET_SUCCESS;
}

void sb_fastc_get_systime(sb_class_t *sbp, struct port_extctx *ectxp) {

  (void)sbp;

  ectxp->r0 = (uint32_t)chVTGetSystemTimeX();
}

void sb_fastc_get_frequency(sb_class_t *sbp, struct port_extctx *ectxp) {

  (void)sbp;

  ectxp->r0 = (uint32_t)CH_CFG_ST_FREQUENCY;
}

void sb_fastc_get_pid(sb_class_t *sbp, struct port_extctx *ectxp) {

  ectxp->r0 = (uint32_t)sbp->pid;
}

void sb_sysc_nop(sb_class_t *sbp, struct port_extctx *ectxp) {

  (void)sbp;

  ectxp->r0 = (uint32_t)CH_RET_SUCCESS;
}

void sb_sysc_exit(sb_class_t *sbp, struct port_extctx *ectxp) {

  chSysLock();
  chDbgAssert(sbp->state == SB_STATE_RUNNING, "invalid lifecycle state");
  sbp->state = SB_STATE_STOPPING;
#if SB_CFG_ENABLE_VRQ == TRUE
  chVTResetI(&sbp->vrq.alarm_vt);
#endif
  chSysUnlock();

#if SB_CFG_ENABLE_VFS == TRUE
  __sb_io_cleanup(sbp);
#endif
#if SB_CFG_ENABLE_VIO == TRUE
  __sb_vio_cleanup(sbp);
#endif

  chSysLock();
#if CH_CFG_USE_EVENTS == TRUE
  chEvtBroadcastI(&sb.termination_es);
#endif
#if CH_CFG_USE_MESSAGES == TRUE
  sbp->base.msg_tp = NULL;
  chMsgReleaseAllI();
#endif
  chThdExitS((msg_t)ectxp->r0);
  chSysUnlock();

  /* Cannot get here.*/
  ectxp->r0 = CH_RET_ENOSYS;
}

void sb_sysc_sleep(sb_class_t *sbp, struct port_extctx *ectxp) {
  sysinterval_t interval = (sysinterval_t)ectxp->r0;

  (void)sbp;

  if (interval != TIME_IMMEDIATE) {
    chThdSleep(interval);
  }

  ectxp->r0 = CH_RET_SUCCESS;
}

void sb_sysc_sleep_until_windowed(sb_class_t *sbp, struct port_extctx *ectxp) {

  (void)sbp;

  chThdSleepUntilWindowed((systime_t)ectxp->r0, (systime_t)ectxp->r1);

  ectxp->r0 = CH_RET_SUCCESS;
}

void sb_sysc_wait_message(sb_class_t *sbp, struct port_extctx *ectxp) {
#if CH_CFG_USE_MESSAGES == TRUE

  chSysLock();

  if (sbp->base.msg_tp == NULL) {
    sbp->base.msg_tp = sb_msg_wait_timeout_s(TIME_INFINITE);
    if (sbp->base.msg_tp != NULL) {
      ectxp->r0 = (uint32_t)chMsgGet(sbp->base.msg_tp);
    }
    else {
      ectxp->r0 = MSG_RESET;
    }
  }
  else {
    thread_t *tp = sbp->base.msg_tp;
    sbp->base.msg_tp = NULL;
    if ((tp->state == CH_STATE_SNDMSGQ) &&
        (tp->u.wtobjp == (void *)&chThdGetSelfX()->msgqueue)) {
      chMsgReleaseS(tp, MSG_RESET);
    }
    ectxp->r0 = MSG_RESET;
  }

  chSysUnlock();
#else
  (void)sbp;

  ectxp->r0 = CH_RET_ENOSYS;
#endif
}

void sb_sysc_reply_message(sb_class_t *sbp, struct port_extctx *ectxp) {
#if CH_CFG_USE_MESSAGES == TRUE

  chSysLock();

  if (sbp->base.msg_tp != NULL) {
    thread_t *tp = sbp->base.msg_tp;
    sbp->base.msg_tp = NULL;
    if ((tp->state == CH_STATE_SNDMSGQ) &&
        (tp->u.wtobjp == (void *)&chThdGetSelfX()->msgqueue)) {
      chMsgReleaseS(tp, (msg_t)ectxp->r0);
      ectxp->r0 = CH_RET_SUCCESS;
    }
    else {
      ectxp->r0 = MSG_RESET;
    }
  }
  else {
    ectxp->r0 = MSG_RESET;
  }

  chSysUnlock();
#else
  (void)sbp;

  ectxp->r0 = CH_RET_ENOSYS;
#endif
}

void sb_sysc_wait_one_timeout(sb_class_t *sbp, struct port_extctx *ectxp) {
#if CH_CFG_USE_EVENTS == TRUE
  eventmask_t events = (eventmask_t)ectxp->r0;

  (void)sbp;

  /* No events can be served from an empty mask.*/
  if (events == (eventmask_t)0) {
    ectxp->r0 = (uint32_t)0;
    return;
  }

  ectxp->r0 = (uint32_t)chEvtWaitOneTimeout(events, (sysinterval_t)ectxp->r1);
#else
  (void)sbp;

  ectxp->r0 =  CH_RET_ENOSYS;
#endif
}

void sb_sysc_wait_any_timeout(sb_class_t *sbp, struct port_extctx *ectxp) {
#if CH_CFG_USE_EVENTS == TRUE
  eventmask_t events = (eventmask_t)ectxp->r0;

  (void)sbp;

  /* No events can be served from an empty mask.*/
  if (events == (eventmask_t)0) {
    ectxp->r0 = (uint32_t)0;
    return;
  }

  ectxp->r0 = (uint32_t)chEvtWaitAnyTimeout(events, (sysinterval_t)ectxp->r1);
#else
  (void)sbp;

  ectxp->r0 =  CH_RET_ENOSYS;
#endif
}

void sb_sysc_wait_all_timeout(sb_class_t *sbp, struct port_extctx *ectxp) {
#if CH_CFG_USE_EVENTS == TRUE
  eventmask_t events = (eventmask_t)ectxp->r0;

  (void)sbp;

  /* No events can be served from an empty mask.*/
  if (events == (eventmask_t)0) {
    ectxp->r0 = (uint32_t)0;
    return;
  }

  ectxp->r0 = (uint32_t)chEvtWaitAllTimeout(events, (sysinterval_t)ectxp->r1);
#else
  (void)sbp;

  ectxp->r0 =  CH_RET_ENOSYS;
#endif
}

void sb_fastc_broadcast_flags(sb_class_t *sbp, struct port_extctx *ectxp) {
#if CH_CFG_USE_EVENTS == TRUE

  /* IRQ-like fastcall: a non-blocking event broadcast that may wake waiters.
     The wakeup itself is the completion, so there is nothing to block on; the
     deferred reschedule is handled by the epilogue.*/
  CH_IRQ_PROLOGUE();
  chSysLockFromISR();
  chEvtBroadcastFlagsI(&sbp->base.es, (eventflags_t)ectxp->r0);
  chSysUnlockFromISR();
  CH_IRQ_EPILOGUE();

  ectxp->r0 = CH_RET_SUCCESS;
#else
  (void)sbp;

  ectxp->r0 = CH_RET_ENOSYS;
#endif
}

void sb_sysc_loadelf(sb_class_t *sbp, struct port_extctx *ectxp) {
#if (SB_CFG_ENABLE_VFS == TRUE) || defined(__DOXYGEN__)
  const char *fname = (const char *)ectxp->r0;
  uint8_t *buf = (uint8_t *)ectxp->r1;
  size_t size = (size_t)ectxp->r2;
  vfs_shared_buffer_t *shbuf;
  vfs_file_node_c *fnp;
  msg_t ret;

  if (sbGetRoot(sbp) == NULL) {
    ectxp->r0 = CH_RET_ENOSYS;
    return;
  }

  if (!MEM_IS_ALIGNED(buf, MEM_NATURAL_ALIGN) ||
      !MEM_IS_ALIGNED(size, MEM_NATURAL_ALIGN) ||
      !sb_is_valid_write_range(sbp, buf, size)) {
    ectxp->r0 = CH_RET_EFAULT;
    return;
  }

  /* The path is only required for opening the file, its buffer is released
     before loading the image.*/
  ret = __sb_io_path_take(sbp, fname, &shbuf);
  if (!CH_RET_IS_ERROR(ret)) {
    ret = vfsFSOpenFile(sbGetRoot(sbp), shbuf->paths.path1, VO_RDONLY, &fnp);
    __sb_io_path_release(shbuf);
  }

  if (!CH_RET_IS_ERROR(ret)) {
    memory_area_t ma = {buf, size};
    const sb_memory_region_t *ncrp;

    /* The coherent data section, if present in the image, is mapped onto
       the discoverable non-cacheable region, images requiring it are
       rejected if no such region is configured. Note, writable memory
       regions are zeroed on load, only one loaded image at a time can use
       coherent data within a sandbox.*/
    ncrp = sbGetDiscoverableRegion(sbp, SB_REG_ATTR_CACHEABLE, 0U);
    ret = sbElfLoad(fnp, &ma, ncrp);
    vfsNodeClose(fnp);
  }

  ectxp->r0 = (uint32_t)ret;
#else
  (void)sbp;

  ectxp->r0 = CH_RET_ENOSYS;
#endif
}

/* Handlers bound to their codes.*/
SB_SVC_HANDLER(SB_FASTC_GET_SYSTIME, sb_fastc_get_systime);
SB_SVC_HANDLER(SB_FASTC_GET_FREQUENCY, sb_fastc_get_frequency);
SB_SVC_HANDLER(SB_FASTC_GET_PID, sb_fastc_get_pid);
SB_SVC_HANDLER(SB_FASTC_EVENT_BROADCAST, sb_fastc_broadcast_flags);
SB_SVC_HANDLER(SB_FASTC_NOP, sb_fastc_nop);
SB_SVC_HANDLER(SB_SYSC_EXIT, sb_sysc_exit);
SB_SVC_HANDLER(SB_SYSC_SLEEP, sb_sysc_sleep);
SB_SVC_HANDLER(SB_SYSC_SLEEP_UNTIL, sb_sysc_sleep_until_windowed);
SB_SVC_HANDLER(SB_SYSC_MESSAGE_WAIT, sb_sysc_wait_message);
SB_SVC_HANDLER(SB_SYSC_MESSAGE_REPLY, sb_sysc_reply_message);
SB_SVC_HANDLER(SB_SYSC_EVENT_WAIT_ONE, sb_sysc_wait_one_timeout);
SB_SVC_HANDLER(SB_SYSC_EVENT_WAIT_ANY, sb_sysc_wait_any_timeout);
SB_SVC_HANDLER(SB_SYSC_EVENT_WAIT_ALL, sb_sysc_wait_all_timeout);
SB_SVC_HANDLER(SB_SYSC_LOADELF, sb_sysc_loadelf);
SB_SVC_HANDLER(SB_SYSC_NOP, sb_sysc_nop);

/** @} */
