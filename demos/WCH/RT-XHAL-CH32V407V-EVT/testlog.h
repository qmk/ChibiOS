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

#define LOG_SIZE                12288U
#define LOG_MAGIC               0x4C4F4732U     /* "LOG2" */

/* Read back through a debug probe by an external tool, keep the layout:
   32 header words then the text. The unused words keep the offsets of the
   kernel test demo's log, which the same tools read.*/
struct test_log {
  uint32_t                  magic;
  uint32_t                  status;             /* 0 run, 1 done, 2 halted.*/
  uint32_t                  rt_failed;
  uint32_t                  oslib_failed;
  uint32_t                  length;             /* Text bytes kept.*/
  uint32_t                  dropped;            /* Lines not kept.*/
  uint32_t                  unused1;
  const char                *halt_reason;
  uint32_t                  unused2[17];
  uint32_t                  rx_idle_result;     /* See check_sio_rx_idle().*/
  uint32_t                  unused3[2];
  uint32_t                  rx_error_reads;     /* Reads with an error.*/
  uint32_t                  rx_checksum;        /* Of the bytes received.*/
  uint32_t                  rx_flags;           /* Console events seen.*/
  uint32_t                  rx_count;           /* Bytes received.*/
  char                      text[LOG_SIZE];
};

extern volatile struct test_log test_log;

#endif /* TESTLOG_H */
