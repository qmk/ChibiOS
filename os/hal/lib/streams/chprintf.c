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

/*
   Concepts and parts of this file have been contributed by Fabio Utzig,
   chvprintf() added by Brent Roman.
 */

/**
 * @file    chprintf.c
 * @brief   Mini printf-like functionality.
 *
 * @addtogroup HAL_CHPRINTF
 * @details Mini printf-like functionality.
 * @{
 */

#include <limits.h>
#include <stdint.h>

#include "hal.h"
#include "chprintf.h"
#include "memstreams.h"

#if UINTPTR_MAX > ULONG_MAX
#error "Pointer formatting requires uintptr_t to fit in unsigned long"
#endif

/* Maximum number of octal digits, excluding the sign.*/
#define LONG_DIGITS ((sizeof(unsigned long) * CHAR_BIT + 2U) / 3U)
#define LONGLONG_DIGITS 22U
#define FLOAT_PRECISION 9

static char digit_to_char(unsigned digit) {

  return (char)(digit < 10U ? '0' + digit : 'A' + digit - 10U);
}

/* Write digits backwards and return the start of the number. A nonzero
   divisor specifies the digit count for the fractional part of a float.*/
static char *ch_ultoa(char *p, unsigned long num, unsigned radix,
                      unsigned long divisor) {

  if (divisor == 0UL) {
    divisor = num;
  }
  do {
    *--p = digit_to_char((unsigned)(num % radix));
    num /= radix;
  } while ((divisor /= radix) != 0UL);

  return p;
}

#if CHPRINTF_USE_LONGLONG
static char *ch_ulltoa(char *p, unsigned long long num, unsigned radix) {
  uint16_t parts[4] = {
    (uint16_t)(num >> 48), (uint16_t)(num >> 32),
    (uint16_t)(num >> 16), (uint16_t)num
  };
  unsigned first = 0U;

  /* Divide the four words from most to least significant. The remainder
     is less than the radix, so each division fits in 32 bits.*/
  do {
    uint32_t rem = 0U;
    unsigned i;

    for (i = first; i < 4U; i++) {
      uint32_t value = (rem << 16) | parts[i];

      parts[i] = (uint16_t)(value / radix);
      rem = value % radix;
    }
    *--p = digit_to_char((unsigned)rem);
    while ((first < 4U) && (parts[first] == 0U)) {
      first++;
    }
  } while (first < 4U);

  return p;
}
#endif

#if CHPRINTF_USE_FLOAT
static char *ftoa(char *p, double num, unsigned long precision) {
  static const long chpow10[FLOAT_PRECISION] = {
    10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000
  };
  long l, fraction;

  if ((precision == 0) || (precision > FLOAT_PRECISION)) {
    precision = FLOAT_PRECISION;
  }
  precision = chpow10[precision - 1];

  l = (long)num;
  fraction = (long)((num - l) * precision);
  p = ch_ultoa(p, (unsigned long)fraction, 10U, precision / 10U);
  *--p = '.';

  return ch_ultoa(p, (unsigned long)l, 10U, 0UL);
}
#endif

/*
 * Writes a block of characters to a stream. A stream can accept only
 * part of the block, so the write is looped until the whole block is
 * transferred; a stream whose write method returns zero falls back to
 * byte puts, the primitive chvprintf() used before block writes.
 */
static void write_block(BaseSequentialStream *chp, const char *bp, size_t n) {
  size_t wr;

  while (n > 0) {
    wr = streamWrite(chp, (const uint8_t *)bp, n);
    if (wr == 0) {
      do {
        streamPut(chp, (uint8_t)*bp);
        bp++;
        n--;
      } while (n > 0);
      break;
    }
    bp += wr;
    n -= wr;
  }
}

/**
 * @brief   System formatted output function.
 * @details This function implements a minimal @p vprintf()-like functionality
 *          with output on a @p BaseSequentialStream.
 *          The general format is %[-][+][0][width|*][.precision|.*][l|L|ll]p.
 *          The following parameter types (p) are supported:
 *          - <b>x</b> hexadecimal integer.
 *          - <b>X</b> hexadecimal long.
 *          - <b>p</b>, <b>P</b> void pointer in uppercase hexadecimal.
 *          - <b>o</b> octal integer.
 *          - <b>O</b> octal long.
 *          - <b>d</b>, <b>i</b> decimal signed integer.
 *          - <b>D</b>, <b>I</b> decimal signed long.
 *          - <b>u</b> decimal unsigned integer.
 *          - <b>U</b> decimal unsigned long.
 *          - <b>c</b> character.
 *          - <b>s</b> string.
 *          .
 *          With @p CHPRINTF_USE_LONGLONG enabled, @p %lld and @p %lli take
 *          a signed long long. @p %llu, @p %llo, @p %llx and @p %llX take
 *          an unsigned long long. Both hexadecimal forms use uppercase digits.
 *
 * @param[in] chp       pointer to a @p BaseSequentialStream implementing object
 * @param[in] fmt       formatting string
 * @param[in] ap        list of parameters
 * @return              The number of bytes that would have been
 *                      written to @p chp if no stream error occurs
 *
 * @api
 */
int chvprintf(BaseSequentialStream *chp, const char *fmt, va_list ap) {
  char *p, *s, c, filler;
  int i, precision, width;
  int n = 0;
  enum { LEN_INT, LEN_LONG, LEN_LONGLONG } length;
  bool left_align, do_sign, negative;
#if CHPRINTF_USE_FLOAT
  float f;
  char tmpbuf[2U * LONG_DIGITS + 1U];
#elif CHPRINTF_USE_LONGLONG
  char tmpbuf[LONGLONG_DIGITS + 1U];
#else
  char tmpbuf[LONG_DIGITS + 1U];
#endif

  while (true) {
    c = *fmt;
    if (c == 0) {
      return n;
    }

    if (c != '%') {
      /* Literal run: one stream write for the whole run.*/
      const char *run;

      run = fmt;
      do {
        fmt++;
      } while ((*fmt != 0) && (*fmt != '%'));
      write_block(chp, run, (size_t)(fmt - run));
      n += (int)(fmt - run);
      continue;
    }
    fmt++;

    /* Assemble conversions backwards in the range [s, p).*/
    p = tmpbuf + sizeof tmpbuf;
    s = p;

    /* Alignment mode.*/
    left_align = false;
    if (*fmt == '-') {
      fmt++;
      left_align = true;
    }

    /* Sign mode.*/
    do_sign = false;
    if (*fmt == '+') {
      fmt++;
      do_sign = true;
    }

    /* Filler mode.*/
    filler = ' ';
    if (*fmt == '0') {
      fmt++;
      filler = '0';
    }

    /* Width modifier.*/
    if (*fmt == '*') {
      width = va_arg(ap, int);
      ++fmt;
      c = *fmt++;
    }
    else {
      width = 0;
      while (true) {
        c = *fmt++;
        if (c == 0) {
          return n;
        }
        if (c >= '0' && c <= '9') {
          c -= '0';
          width = width * 10 + c;
        }
        else {
          break;
        }
      }
    }

    /* Precision modifier.*/
    precision = 0;
    if (c == '.') {
      c = *fmt++;
      if (c == 0) {
        return n;
      }
      if (c == '*') {
        precision = va_arg(ap, int);
        c = *fmt++;
      }
      else {
        while (c >= '0' && c <= '9') {
          c -= '0';
          precision = precision * 10 + c;
          c = *fmt++;
          if (c == 0) {
            return n;
          }
        }
      }
    }

    /* Uppercase conversions imply long unless a length was specified.*/
    if ((c == 'l') || (c == 'L')) {
      length = LEN_LONG;
#if CHPRINTF_USE_LONGLONG
      if ((c == 'l') && (*fmt == 'l')) {
        length = LEN_LONGLONG;
        fmt++;
      }
#endif
      c = *fmt++;
      if (c == 0) {
        return n;
      }
    }
    else {
      length = ((c >= 'A') && (c <= 'Z')) ? LEN_LONG : LEN_INT;
    }

    /* Command decoding.*/
    switch (c) {
    case 'c':
      filler = ' ';
      *--s = (char)va_arg(ap, int);
      break;
    case 's':
      filler = ' ';
      if ((s = va_arg(ap, char *)) == 0) {
        s = "(null)";
      }
      if (precision == 0) {
        precision = 32767;
      }
      for (p = s; *p && (--precision >= 0); p++)
        ;
      break;
    case 'D':
    case 'd':
    case 'I':
    case 'i':
      /* Negate in the unsigned type so the minimum value is representable.*/
#if CHPRINTF_USE_LONGLONG
      if (length == LEN_LONGLONG) {
        long long value = va_arg(ap, long long);
        unsigned long long magnitude = (unsigned long long)value;

        negative = value < 0;
        s = ch_ulltoa(p, negative ? 0ULL - magnitude : magnitude, 10U);
      }
      else
#endif
      {
        long value = length == LEN_LONG ? va_arg(ap, long) : va_arg(ap, int);
        unsigned long magnitude = (unsigned long)value;

        negative = value < 0;
        s = ch_ultoa(p, negative ? 0UL - magnitude : magnitude, 10U, 0UL);
      }
#if CHPRINTF_USE_FLOAT
      goto signed_common;
    case 'f':
      f = (float)va_arg(ap, double);
      negative = f < 0;
      s = ftoa(p, negative ? -f : f, precision);
signed_common:
#endif
      if (negative) {
        *--s = '-';
      }
      else if (do_sign) {
        *--s = '+';
      }
      break;
    case 'P':
    case 'p':
      s = ch_ultoa(p, (unsigned long)(uintptr_t)va_arg(ap, void *), 16U, 0UL);
      break;
    case 'X':
    case 'x':
      c = 16;
      goto unsigned_common;
    case 'U':
    case 'u':
      c = 10;
      goto unsigned_common;
    case 'O':
    case 'o':
      c = 8;
unsigned_common:
#if CHPRINTF_USE_LONGLONG
      if (length == LEN_LONGLONG) {
        s = ch_ulltoa(p, va_arg(ap, unsigned long long), c);
        break;
      }
#endif
      if (length == LEN_LONG) {
        s = ch_ultoa(p, va_arg(ap, unsigned long), c, 0UL);
      }
      else {
        s = ch_ultoa(p, va_arg(ap, unsigned int), c, 0UL);
      }
      break;
    default:
      *--s = c;
      break;
    }
    i = (int)(p - s);
    if ((width -= i) < 0) {
      width = 0;
    }
    if (left_align == false) {
      width = -width;
    }
    if (width < 0) {
      if ((*s == '-' || *s == '+') && filler == '0') {
        streamPut(chp, (uint8_t)*s++);
        n++;
        i--;
      }
      do {
        streamPut(chp, (uint8_t)filler);
        n++;
      } while (++width != 0);
    }
    /* Field body: one stream write.*/
    if (i > 0) {
      write_block(chp, s, (size_t)i);
      n += i;
    }

    while (width) {
      streamPut(chp, (uint8_t)filler);
      n++;
      width--;
    }
  }
}

/**
 * @brief   System formatted output function.
 * @details This function implements a minimal @p printf() like functionality
 *          with output on a @p BaseSequentialStream.
 *          See @ref chvprintf for the supported format specifiers.
 *
 * @param[in] chp       pointer to a @p BaseSequentialStream implementing object
 * @param[in] fmt       formatting string
 * @return              The number of bytes that would have been
 *                      written to @p chp if no stream error occurs
 *
 * @api
 */
int chprintf(BaseSequentialStream *chp, const char *fmt, ...) {
  va_list ap;
  int formatted_bytes;

  va_start(ap, fmt);
  formatted_bytes = chvprintf(chp, fmt, ap);
  va_end(ap);

  return formatted_bytes;
}

/**
 * @brief   System formatted output function.
 * @details This function implements a minimal @p snprintf()-like functionality.
 *          See @ref chvprintf for the supported format specifiers.
 * @post    @p str is NUL-terminated, unless @p size is 0.
 *
 * @param[in] str       pointer to a buffer
 * @param[in] size      maximum size of the buffer
 * @param[in] fmt       formatting string
 * @return              The number of characters (excluding the
 *                      terminating NUL byte) that would have been
 *                      stored in @p str if there was room.
 *
 * @api
 */
int chsnprintf(char *str, size_t size, const char *fmt, ...) {
  va_list ap;
  int retval;

  /* Performing the print operation.*/
  va_start(ap, fmt);
  retval = chvsnprintf(str, size, fmt, ap);
  va_end(ap);

  /* Return number of bytes that would have been written.*/
  return retval;
}

/**
 * @brief   System formatted output function.
 * @details This function implements a minimal @p vsnprintf()-like functionality.
 *          See @ref chvprintf for the supported format specifiers.
 * @post    @p str is NUL-terminated, unless @p size is 0.
 *
 * @param[in] str       pointer to a buffer
 * @param[in] size      maximum size of the buffer
 * @param[in] fmt       formatting string
 * @param[in] ap        list of parameters
 * @return              The number of characters (excluding the
 *                      terminating NUL byte) that would have been
 *                      stored in @p str if there was room.
 *
 * @api
 */
int chvsnprintf(char *str, size_t size, const char *fmt, va_list ap) {
  MemoryStream ms;
  BaseSequentialStream *chp;
  size_t size_wo_nul;
  int retval;

  if (size > 0)
    size_wo_nul = size - 1;
  else
    size_wo_nul = 0;

  /* Memory stream object to be used as a string writer, reserving one
     byte for the final zero.*/
  msObjectInit(&ms, (uint8_t *)str, size_wo_nul, 0);

  /* Performing the print operation using the common code.*/
  chp = (BaseSequentialStream *)(void *)&ms;
  retval = chvprintf(chp, fmt, ap);

  /* Terminate with a zero, unless size==0.*/
  if (ms.eos < size) {
    str[ms.eos] = 0;
  }

  /* Return number of bytes that would have been written.*/
  return retval;
}

/** @} */
