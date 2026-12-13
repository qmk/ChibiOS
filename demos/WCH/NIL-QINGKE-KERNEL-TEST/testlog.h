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

/* Read back through a debug probe by an external tool, keep the layout,
   which is the one of the RT kernel test application: 32 header words then
   the text.*/
struct test_log {
  uint32_t                  magic;
  uint32_t                  status;             /* 0 run, 1 done, 2 halted.*/
  uint32_t                  rt_failed;          /* The NIL suite here.*/
  uint32_t                  oslib_failed;
  uint32_t                  length;
  uint32_t                  dropped;
  uint32_t                  ticks;
  const char                *halt_reason;
  uint32_t                  max_tick_late;      /* In cycles.*/
  uint32_t                  ticks_rescheduled;
  uint32_t                  reserved[22];
  char                      text[LOG_SIZE];
};

extern volatile struct test_log test_log;

#endif /* TESTLOG_H */
