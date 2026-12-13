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

#ifndef TESTLOG_H
#define TESTLOG_H

#include "portab.h"

#define LOG_MAGIC               0x4C4F4732U     /* "LOG2" */

/* Span of the kernel interrupt entry and exit code watched by the coverage
   map, one bit per halfword.*/
#define COVER_WORDS             8U
#define COVER_SPAN              (COVER_WORDS * 32U * 2U)

/* Read back through a debug probe by an external tool, keep the layout:
   32 header words then the text.*/
struct test_log {
  uint32_t                  magic;
  uint32_t                  status;             /* 0 run, 1 done, 2 halted.*/
  uint32_t                  rt_failed;
  uint32_t                  oslib_failed;
  uint32_t                  length;
  uint32_t                  dropped;
  uint32_t                  ticks;
  const char                *halt_reason;
  uint32_t                  max_tick_late;      /* In cycles.*/
  uint32_t                  ticks_rescheduled;
  uint32_t                  fast_count;         /* Fast interrupts served.*/
  uint32_t                  fast_max_latency;   /* In cycles.*/
  uint32_t                  fast_missed;        /* Timer updates not served.*/
  uint32_t                  cover_base;         /* Address of bit zero.*/
  uint32_t                  cover[COVER_WORDS]; /* PCs preempted by fast.*/
  uint32_t                  selftest_step;      /* Progress marker.*/
  uint32_t                  lockwin_hits;       /* Suspend << 16 | lock.*/
  uint32_t                  lockwin_lost;       /* Suspend << 16 | lock.*/
  uint32_t                  matrix_nested;      /* Bit active * 4 + pended.*/
  uint32_t                  matrix_served;      /* Same, both were served.*/
  uint32_t                  thr_ran;            /* Masked | unmasked << 4.*/
  uint32_t                  pend_order;         /* Nibbles, first is low.*/
  uint32_t                  csr_flags;
  uint32_t                  nest_levels;
  uint32_t                  lockwin_spread;     /* After << 16 | before.*/
  char                      text[LOG_SIZE];
};

extern volatile struct test_log test_log;

#ifdef __cplusplus
extern "C" {
#endif
  bool port_selftest(void);
#ifdef __cplusplus
}
#endif

#endif /* TESTLOG_H */
