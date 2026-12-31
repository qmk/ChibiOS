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

#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#if TEST_OOP
#include "oop_chprintf.h"
#else
#include "chprintf.h"
#endif

static void check_format(const char *expected, const char *fmt, ...) {
  char buf[96];
  va_list ap;
  int n;

  va_start(ap, fmt);
  n = chvsnprintf(buf, sizeof buf, fmt, ap);
  va_end(ap);
  assert(n == (int)strlen(expected));
  assert(strcmp(buf, expected) == 0);
}

int main(void) {
  char expected[96];
  void *ptr = expected;
#if CHPRINTF_USE_LONGLONG
  char buf[5];
  unsigned i;
  int n;
#endif

  /* The host's long may be either 32 or 64 bits.*/
  snprintf(expected, sizeof expected, "%d %ld %lu %lo",
           INT_MIN, LONG_MIN, ULONG_MAX, ULONG_MAX);
  check_format(expected, "%d %ld %lu %lo",
               INT_MIN, LONG_MIN, ULONG_MAX, ULONG_MAX);
  check_format("-00042 +00017 ABCD", "%06i %+06D %X", -42, 17L, 0xABCDUL);
  check_format("-123 456", "%Ld %U", -123L, 456UL);

  /* Pointers use uppercase hexadecimal digits without a prefix.*/
  snprintf(expected, sizeof expected, "%lX", (unsigned long)(uintptr_t)ptr);
  check_format(expected, "%p", ptr);
  check_format(expected, "%P", ptr);
  check_format(expected, "%lp", ptr);
  check_format("0000 AB", "%04p %x", (void *)0, 0xABU);

#if CHPRINTF_USE_LONGLONG
  check_format("0 0 0", "%llu %llo %llX", 0ULL, 0ULL, 0ULL);
  check_format("-9223372036854775808", "%lld", LLONG_MIN);
  check_format("+9223372036854775807", "%+lli", LLONG_MAX);
  check_format("18446744073709551615", "%llu", ULLONG_MAX);
  check_format("1777777777777777777777", "%llo", ULLONG_MAX);
  check_format("FFFFFFFFFFFFFFFF", "%llx", ULLONG_MAX);
  check_format("0123456789ABCDEF", "%016llX", 0x0123456789ABCDEFULL);
  check_format("7 -0004294967296 123   9", "%d %0*lld %-5llu %ld",
               7, 14, -4294967296LL, 123ULL, 9L);

  /* Check carries across all four 16-bit words against the host library.*/
  for (i = 0U; i < 64U; i++) {
    unsigned long long value = 1ULL << i;

    snprintf(expected, sizeof expected, "%llu %llo %llX", value, value, value);
    check_format(expected, "%llu %llo %llX", value, value, value);
  }

  n = chsnprintf(buf, sizeof buf, "%llu", ULLONG_MAX);
  assert(n == 20);
  assert(strcmp(buf, "1844") == 0);
  n = chsnprintf(NULL, 0U, "%lld", LLONG_MIN);
  assert(n == 20);
#endif

#if CHPRINTF_USE_FLOAT
  check_format("-0002.25 +0.000000000", "%08.2f %+f", -2.25, 0.0);
#if CHPRINTF_USE_LONGLONG
  check_format("1.50 4294967296 2.25", "%.2f %llu %.2f",
               1.5, 4294967296ULL, 2.25);
#endif
#endif

  puts("chprintf tests passed");
  return 0;
}
