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
 * @file    EFLv1/hal_efl_lld.c
 * @brief   CH32 Embedded Flash subsystem low level driver source.
 * @details The main memory is programmed in 256 bytes pages through the
 *          fast programming buffer and erased with the standard page
 *          erase, in 2kB sectors on the CH32V205 (reference manual
 *          sections 27.4.3 and 27.4.5) and in 1kB sectors on the CH32X035
 *          and CH32X033 (reference manual sections 20.4.3 and 20.4.5).
 *          The operations run from RAM with the interrupts disabled, the
 *          fast ones of the advanced mode included: what the core does
 *          when it fetches from the flash while the controller is busy is
 *          not documented.
 * @note    The section numbers in this file are those of the CH32V205
 *          reference manual. The procedures of the CH32X035 manual are the
 *          same (chapter 20), its status register also has the boot area
 *          selection, which the driver leaves as it is.
 * @note    The memory of a read protected part cannot be programmed or
 *          erased by code in RAM (reference manual section 27.2.2), the
 *          driver does not start on such a part.
 * @note    NMIs and exceptions are not masked during an operation and
 *          their handlers are fetched from the flash. An application that
 *          enables the clock security system or another NMI source accepts
 *          that an NMI during an operation fetches from a busy flash.
 * @note    The code in RAM is placed in the @p .ramtext section, which the
 *          linker places in a writable and executable segment: an
 *          application using this driver links with
 *          @p --no-warn-rwx-segments.
 * @note    The fast 256 bytes erase and the block erase of the control
 *          register bit 23, 64kB on the CH32V205 and 32kB on the CH32X035,
 *          are not used.
 *
 * @addtogroup HAL_EFL
 * @{
 */

#include <string.h>

#include "hal.h"

#if (HAL_USE_EFL == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define CH32_FLASH_KEY1                     0x45670123U
#define CH32_FLASH_KEY2                     0xCDEF89ABU

#define CH32_EFL_PAGE_WORDS                 (CH32_FLASH_PAGE_SIZE / 4U)

/* Results of the RAM sequences, as a bit mask.*/
#define CH32_EFL_RES_OK                     0U
#define CH32_EFL_RES_TIMEOUT                1U
#define CH32_EFL_RES_WRPRT                  2U

/* Block erase bit of FLASH_CTLR, bit 23 named after the block size.*/
#if defined(FLASH_CTLR_BER64) || defined(__DOXYGEN__)
#define CH32_EFL_CTLR_BER                   FLASH_CTLR_BER64
#else
#define CH32_EFL_CTLR_BER                   FLASH_CTLR_BER32
#endif

/* Operation bits of FLASH_CTLR, all cleared outside of an operation.*/
#define CH32_EFL_CTLR_OPS                                                   \
  (FLASH_CTLR_PER | FLASH_CTLR_MER | FLASH_CTLR_OBER | FLASH_CTLR_FTPG |    \
   FLASH_CTLR_FTER | CH32_EFL_CTLR_BER)

/* Status acknowledge: EOP and WRPRTERR are cleared by writing one,
   FWAKE_FLAG is cleared by writing zero and is left unchanged by the one
   written here (reference manual section 27.3.4).*/
#define CH32_EFL_STATR_CLEAR                                                \
  (FLASH_STATR_EOP | FLASH_STATR_WRPRTERR | FLASH_STATR_FWAKE_FLAG)
#define CH32_EFL_STATR_CLEAR_EOP                                            \
  (FLASH_STATR_EOP | FLASH_STATR_FWAKE_FLAG)

/* Boot area selection and its lock, writable bits of FLASH_STATR on the
   CH32X035 (its reference manual, section 20.3.4).*/
#if defined(FLASH_STATR_BOOT_MODE)
#define CH32_EFL_STATR_KEEP                                                 \
  (FLASH_STATR_BOOT_MODE | FLASH_STATR_BOOT_LOCK)
#endif

/* Time limits in counts of the platform counter, which runs on HCLK,
   rounded up. Constant expressions, computed by the compiler.*/
#define CH32_EFL_US2CNT(us)                                                 \
  ((uint32_t)((((uint64_t)CH32_HCLK * (uint64_t)(us)) + 999999U) /         \
              1000000U))
#define CH32_EFL_PROGRAM_LIMIT  CH32_EFL_US2CNT(CH32_EFL_PROGRAM_TIMEOUT_US)
#define CH32_EFL_ERASE_LIMIT    CH32_EFL_US2CNT(CH32_EFL_ERASE_TIMEOUT_US)

/* The options as the compiler evaluates them, which can differ from the
   preprocessor checks of the header for an expression that wraps.*/
_Static_assert(((CH32_EFL_PROGRAM_TIMEOUT_US) >= 1U) &&
               ((CH32_EFL_PROGRAM_TIMEOUT_US) <= 1000000U),
               "invalid CH32_EFL_PROGRAM_TIMEOUT_US value, 1 to 1000000");
_Static_assert(((CH32_EFL_ERASE_TIMEOUT_US) >= 1U) &&
               ((CH32_EFL_ERASE_TIMEOUT_US) <= 1000000U),
               "invalid CH32_EFL_ERASE_TIMEOUT_US value, 1 to 1000000");
_Static_assert(((((uint64_t)CH32_HCLK *
                  (uint64_t)(CH32_EFL_ERASE_TIMEOUT_US)) + 999999U) /
                1000000U) <= 0x7FFFFFFFU,
               "CH32_EFL_ERASE_TIMEOUT_US too large for HCLK");
_Static_assert(((((uint64_t)CH32_HCLK *
                  (uint64_t)(CH32_EFL_PROGRAM_TIMEOUT_US)) + 999999U) /
                1000000U) <= 0x7FFFFFFFU,
               "CH32_EFL_PROGRAM_TIMEOUT_US too large for HCLK");

/* Code that runs while the controller is busy: in RAM, never inlined or
   cloned into a caller in flash.*/
#define CH32_EFL_RAMFUNC                                                    \
  __attribute__((section(".ramtext"), noipa))

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   EFL1 driver identifier.
 */
hal_efl_driver_c EFLD1;

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

static const flash_descriptor_t efl_lld_descriptor = {
#if ((CH32_EFL_REWRITABLE) == TRUE) || defined(__DOXYGEN__)
  .attributes       = FLASH_ATTR_ERASED_IS_ONE |
                      FLASH_ATTR_MEMORY_MAPPED |
                      FLASH_ATTR_REWRITABLE,
#else
  .attributes       = FLASH_ATTR_ERASED_IS_ONE |
                      FLASH_ATTR_MEMORY_MAPPED,
#endif
  .page_size        = CH32_FLASH_PAGE_SIZE,
  .sectors_count    = CH32_FLASH_SIZE / CH32_FLASH_SECTOR_SIZE,
  .sectors          = NULL,
  .sectors_size     = CH32_FLASH_SECTOR_SIZE,
  .address          = (uint8_t *)CH32_FLASH_MEMORY_BASE,
  .size             = CH32_FLASH_SIZE
};

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Waits for the controller to be idle.
 * @details The wait goes on past the time limit, nothing in flash may run
 *          before the controller is idle, the limit only marks the result.
 * @note    Inlined in the RAM sequences.
 *
 * @param[in] flash     pointer to the flash controller
 * @param[in] start     counter value at the start of the operation
 * @param[in] limit     time limit in counter counts
 * @return              @p CH32_EFL_RES_TIMEOUT if the controller was busy
 *                      longer than the time limit.
 */
static inline __attribute__((always_inline))
uint32_t ch32_efl_wait_idle(FLASH_TypeDef *flash, uint32_t start,
                            uint32_t limit) {
  uint32_t res = CH32_EFL_RES_OK;

  while ((flash->STATR & FLASH_STATR_BSY) != 0U) {
    if ((uint32_t)((uint32_t)HAL_LLD_GET_CNT_VALUE() - start) > limit) {
      res = CH32_EFL_RES_TIMEOUT;
    }
  }

  return res;
}

/**
 * @brief   Acknowledges status flags.
 * @note    Inlined in the RAM sequences. Called with the interrupts
 *          disabled, nothing changes the boot area selection between the
 *          read and the write.
 *
 * @param[in] flash     pointer to the flash controller
 * @param[in] flags     value to be written to the flags
 */
static inline __attribute__((always_inline))
void ch32_efl_clear_status(FLASH_TypeDef *flash, uint32_t flags) {

#if defined(CH32_EFL_STATR_KEEP)
  flags |= flash->STATR & CH32_EFL_STATR_KEEP;
#endif
  flash->STATR = flags;
}

/**
 * @brief   Checks and acknowledges the operation status.
 * @note    Inlined in the RAM sequences.
 *
 * @param[in] flash     pointer to the flash controller
 * @return              @p CH32_EFL_RES_WRPRT if the operation hit a write
 *                      protected page.
 */
static inline __attribute__((always_inline))
uint32_t ch32_efl_end_status(FLASH_TypeDef *flash) {
  uint32_t statr = flash->STATR;

  ch32_efl_clear_status(flash, CH32_EFL_STATR_CLEAR);

  return (statr & FLASH_STATR_WRPRTERR) != 0U ? CH32_EFL_RES_WRPRT :
                                                 CH32_EFL_RES_OK;
}

/**
 * @brief   Programs a page through the fast programming buffer.
 * @details Reference manual section 27.4.5, steps 3 to 15. Runs from RAM
 *          with the interrupts disabled, the previous state of the global
 *          interrupt enable is restored on return.
 *
 * @param[in] flash     pointer to the flash controller
 * @param[in] dst       page address in the main memory
 * @param[in] src       page image, in RAM
 * @param[in] limit     time limit in counter counts
 * @return              A mask of @p CH32_EFL_RES_TIMEOUT and
 *                      @p CH32_EFL_RES_WRPRT.
 */
CH32_EFL_RAMFUNC
static uint32_t ch32_efl_ram_program_page(FLASH_TypeDef *flash,
                                          volatile uint32_t *dst,
                                          const uint32_t *src,
                                          uint32_t limit) {
  uint32_t mstatus, start, res;
  unsigned i;

  __asm__ volatile ("csrrci %0, mstatus, 8" __QINGKE_MASK_FENCE
                    : "=r" (mstatus) : : "memory");
  start = (uint32_t)HAL_LLD_GET_CNT_VALUE();

  /* No operation in progress, then the fast programming mode.*/
  res = ch32_efl_wait_idle(flash, start, limit);
  ch32_efl_clear_status(flash, CH32_EFL_STATR_CLEAR);
  flash->CTLR |= FLASH_CTLR_FTPG;

  /* Clearing the buffer.*/
  flash->CTLR |= FLASH_CTLR_BUFRST;
  res |= ch32_efl_wait_idle(flash, start, limit);
  ch32_efl_clear_status(flash, CH32_EFL_STATR_CLEAR_EOP);

  /* Loading the buffer, one word at a time at consecutive addresses.*/
  for (i = 0U; i < CH32_EFL_PAGE_WORDS; i++) {
    dst[i] = src[i];
    flash->CTLR |= FLASH_CTLR_BUFLOAD;
    res |= ch32_efl_wait_idle(flash, start, limit);
  }

  /* Programming the page.*/
  flash->ADDR = (uint32_t)dst;
  flash->CTLR |= FLASH_CTLR_STRT;
  res |= ch32_efl_wait_idle(flash, start, limit);
  res |= ch32_efl_end_status(flash);
  flash->CTLR &= ~FLASH_CTLR_FTPG;

  if ((mstatus & 8U) != 0U) {
    __asm__ volatile ("csrsi mstatus, 8" : : : "memory");
  }

  return res;
}

/**
 * @brief   Erases a sector with the standard page erase.
 * @details Reference manual section 27.4.3, steps 2 to 5 and 7. Runs from
 *          RAM with the interrupts disabled, the previous state of the
 *          global interrupt enable is restored on return. The verification
 *          of step 6 is done by the caller, after the erase mode is left.
 *
 * @param[in] flash     pointer to the flash controller
 * @param[in] address   sector address in the main memory
 * @param[in] limit     time limit in counter counts
 * @return              A mask of @p CH32_EFL_RES_TIMEOUT and
 *                      @p CH32_EFL_RES_WRPRT.
 */
CH32_EFL_RAMFUNC
static uint32_t ch32_efl_ram_erase_sector(FLASH_TypeDef *flash,
                                          uint32_t address,
                                          uint32_t limit) {
  uint32_t mstatus, start, res;

  __asm__ volatile ("csrrci %0, mstatus, 8" __QINGKE_MASK_FENCE
                    : "=r" (mstatus) : : "memory");
  start = (uint32_t)HAL_LLD_GET_CNT_VALUE();

  res = ch32_efl_wait_idle(flash, start, limit);
  ch32_efl_clear_status(flash, CH32_EFL_STATR_CLEAR);
  flash->CTLR |= FLASH_CTLR_PER;
  flash->ADDR = address;
  flash->CTLR |= FLASH_CTLR_STRT;
  res |= ch32_efl_wait_idle(flash, start, limit);
  res |= ch32_efl_end_status(flash);
  flash->CTLR &= ~FLASH_CTLR_PER;

  if ((mstatus & 8U) != 0U) {
    __asm__ volatile ("csrsi mstatus, 8" : : : "memory");
  }

  return res;
}

/**
 * @brief   Checks that a memory area is erased.
 *
 * @param[in] p         pointer to the area, word aligned
 * @param[in] n         size of the area in bytes, multiple of four
 * @return              @p true if every bit of the area is one.
 */
static bool ch32_efl_is_blank(const uint8_t *p, size_t n) {
  const uint32_t *wp = (const uint32_t *)p;
  size_t i;

  for (i = 0U; i < n / sizeof (uint32_t); i++) {
    if (wp[i] != 0xFFFFFFFFU) {
      return false;
    }
  }

  return true;
}

/**
 * @brief   Translates the result of a RAM sequence.
 *
 * @param[in] res       mask of @p CH32_EFL_RES_* bits
 * @return              @p FLASH_NO_ERROR or @p FLASH_ERROR_HW_FAILURE.
 */
static flash_error_t ch32_efl_result(uint32_t res) {

  return res == CH32_EFL_RES_OK ? FLASH_NO_ERROR : FLASH_ERROR_HW_FAILURE;
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level Embedded Flash driver initialization.
 *
 * @notapi
 */
void efl_lld_init(void) {

  eflObjectInit(&EFLD1);
  EFLD1.flash      = FLASH;
  EFLD1.descriptor = efl_lld_descriptor;
}

/**
 * @brief   Configures and activates the Embedded Flash peripheral.
 * @details Makes sure that the HSI runs, the controller needs it to
 *          program and erase, then unlocks the controller and the fast
 *          programming mode. The HSI is left on when the driver stops, as
 *          the reference manual recommends (section 3.3.2). Nothing is
 *          done for the HSI on the devices where it is the only system
 *          clock source. Each unlock sequence is only written to a
 *          locked layer: a wrong sequence locks the layer until the next
 *          reset.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @return                      The operation status.
 * @retval HAL_RET_SUCCESS      if the controller is ready.
 * @retval HAL_RET_HW_FAILURE   if the memory is read protected, if the HSI
 *                              is in its low power mode or does not start,
 *                              where it can be switched off, if an
 *                              operation started elsewhere does not
 *                              complete or if the controller could not be
 *                              unlocked. The controller is left locked in
 *                              the last case, the lock bits are left as
 *                              they were found in the others.
 *
 * @notapi
 */
msg_t efl_lld_start(hal_efl_driver_c *self) {
  FLASH_TypeDef *flash = self->flash;
  syssts_t sts;
  uint32_t mstatus;

  /* Code in RAM cannot program or erase a read protected memory
     (reference manual section 27.2.2).*/
  if ((flash->OBR & FLASH_OBR_RDPRT) != 0U) {
    return HAL_RET_HW_FAILURE;
  }

#if CH32_HSI_ALWAYS_ON == FALSE
  /* The controller needs the HSI to program and erase (reference manual
     section 27.2.2). The platform leaves it on and out of its 1MHz low
     power mode, which the driver does not support. The clock control
     register is shared with the platform, it is changed under lock.*/
  if ((RCC->CTLR & RCC_CTLR_HSILP) != 0U) {
    return HAL_RET_HW_FAILURE;
  }
  sts = chSysGetStatusAndLockX();
  RCC->CTLR |= RCC_CTLR_HSION;
  chSysRestoreStatusX(sts);
  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_HSIRDY,
                          CH32_CFG_OSCILLATORS_STARTUP_TIME, NULL)) {
    return HAL_RET_HW_FAILURE;
  }
#endif

  /* The controller can only be busy because of an operation started
     elsewhere, by a debugger for example, it is left alone.*/
  if (halRegWaitAllClear32X(&flash->STATR, FLASH_STATR_BSY,
                            CH32_EFL_ERASE_TIMEOUT_US, NULL)) {
    return HAL_RET_HW_FAILURE;
  }

  /* Each unlock sequence is two consecutive writes, nothing runs between
     them, fast interrupts included. The fast programming mode is only
     unlocked after the controller. The status flags are acknowledged here
     for the same protection.*/
  sts = chSysGetStatusAndLockX();
  __asm__ volatile ("csrrci %0, mstatus, 8" __QINGKE_MASK_FENCE
                    : "=r" (mstatus) : : "memory");
  if ((flash->CTLR & FLASH_CTLR_LOCK) != 0U) {
    flash->KEYR = CH32_FLASH_KEY1;
    flash->KEYR = CH32_FLASH_KEY2;
  }
  if ((flash->CTLR & (FLASH_CTLR_LOCK | FLASH_CTLR_FLOCK)) ==
      FLASH_CTLR_FLOCK) {
    flash->MODEKEYR = CH32_FLASH_KEY1;
    flash->MODEKEYR = CH32_FLASH_KEY2;
  }
  ch32_efl_clear_status(flash, CH32_EFL_STATR_CLEAR);
  if ((mstatus & 8U) != 0U) {
    __asm__ volatile ("csrsi mstatus, 8" : : : "memory");
  }
  chSysRestoreStatusX(sts);

  if ((flash->CTLR & FLASH_CTLR_LOCK) != 0U) {
    return HAL_RET_HW_FAILURE;
  }
  if ((flash->CTLR & FLASH_CTLR_FLOCK) != 0U) {
    flash->CTLR |= FLASH_CTLR_LOCK;
    return HAL_RET_HW_FAILURE;
  }

  flash->CTLR &= ~(CH32_EFL_CTLR_OPS | FLASH_CTLR_EOPIE | FLASH_CTLR_ERRIE);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the Embedded Flash peripheral.
 * @details Locks the fast programming mode and the controller.
 * @note    The driver is handed over and taken back with the controller
 *          idle. The wait for an operation started elsewhere, by a debugger
 *          for example, runs from the flash. The core of the CH32V205 was
 *          measured to stall on its fetch until the operation ends, so the
 *          erase time limit can only expire if the loop runs without a
 *          fetch; the CH32X035 was not measured. A controller still busy
 *          then is left as it is, unlocked.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 *
 * @notapi
 */
void efl_lld_stop(hal_efl_driver_c *self) {
  FLASH_TypeDef *flash = self->flash;

  /* Operations complete before the driver returns, the controller can
     only be busy because of an operation started elsewhere, which is left
     alone.*/
  if (halRegWaitAllClear32X(&flash->STATR, FLASH_STATR_BSY,
                            CH32_EFL_ERASE_TIMEOUT_US, NULL)) {
    return;
  }

  /* The control register can only be written while unlocked.*/
  if ((flash->CTLR & FLASH_CTLR_LOCK) == 0U) {
    flash->CTLR &= ~CH32_EFL_CTLR_OPS;
    flash->CTLR |= FLASH_CTLR_FLOCK;
    flash->CTLR |= FLASH_CTLR_LOCK;
  }
}

/**
 * @brief   Read operation.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @param[in]     offset        Offset within the flash address space.
 * @param[in]     n             Number of bytes to be read.
 * @param[out]    rp            Pointer to the data buffer.
 * @return                      An error code.
 * @retval FLASH_NO_ERROR       if the read operation succeeded.
 *
 * @notapi
 */
flash_error_t efl_lld_read(hal_efl_driver_c *self, flash_offset_t offset,
                           size_t n, uint8_t *rp) {

  chDbgCheck((self != NULL) && (rp != NULL) && (n > 0U));
  chDbgCheck((offset <= self->descriptor.size) &&
             (n <= self->descriptor.size - offset));
  chDbgAssert(self->state == FLASH_READ, "invalid state");

  memcpy(rp, self->descriptor.address + offset, n);

  return FLASH_NO_ERROR;
}

/**
 * @brief   Program operation.
 * @details The data is programmed one page at a time, the bytes of a page
 *          outside of the requested range are programmed as erased. A page
 *          whose image is all ones is not programmed, its content stays
 *          unchanged. Every page is read back, wholly or, when
 *          @p CH32_EFL_REWRITABLE is @p TRUE, over the requested bytes.
 * @note    Unless @p CH32_EFL_REWRITABLE is @p TRUE a page is only
 *          programmed when it is wholly erased: every page of the request
 *          is checked first and a request that meets a page which is not
 *          erased is refused with @p FLASH_ERROR_PROGRAM, leaving the
 *          memory unchanged.
 * @note    Each page is programmed with the interrupts disabled: the
 *          buffer reset and the 64 word loads, then the page program, up to
 *          2.5ms on the CH32V205 and 2.0ms on the CH32X035 (datasheet
 *          maximum). Measured, a page takes 2.15ms in all on a CH32V205 at
 *          144MHz and 1.85ms on a CH32X035 at 48MHz. The time limit marks
 *          an operation that lasts longer, the interrupts stay disabled
 *          until it ends.
 * @note    A page image of 256 bytes is built on the caller's stack.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @param[in]     offset        Offset within the flash address space.
 * @param[in]     n             Number of bytes to be programmed.
 * @param[in]     pp            Pointer to the data buffer.
 * @return                      An error code.
 * @retval FLASH_NO_ERROR       if the program operation succeeded.
 * @retval FLASH_ERROR_PROGRAM  if a page was not erased or if the data
 *                              read back differs.
 * @retval FLASH_ERROR_HW_FAILURE if the page is write protected or if the
 *                              controller exceeded its time limit.
 *
 * @notapi
 */
flash_error_t efl_lld_program(hal_efl_driver_c *self, flash_offset_t offset,
                              size_t n, const uint8_t *pp) {
  uint32_t page[CH32_EFL_PAGE_WORDS];
  flash_error_t err = FLASH_NO_ERROR;
#if (CH32_EFL_REWRITABLE) == FALSE
  flash_offset_t p, last;
#endif

  chDbgCheck((self != NULL) && (pp != NULL) && (n > 0U));
  chDbgCheck((offset <= self->descriptor.size) &&
             (n <= self->descriptor.size - offset));
  chDbgAssert(self->state == FLASH_PGM, "invalid state");

#if (CH32_EFL_REWRITABLE) == FALSE
  /* All the pages of the request are checked before any is programmed.*/
  p    = offset & ~(flash_offset_t)(CH32_FLASH_PAGE_SIZE - 1U);
  last = (offset + (flash_offset_t)n - 1U) &
         ~(flash_offset_t)(CH32_FLASH_PAGE_SIZE - 1U);
  while (true) {
    if (!ch32_efl_is_blank(self->descriptor.address + p,
                           CH32_FLASH_PAGE_SIZE)) {
      return FLASH_ERROR_PROGRAM;
    }
    if (p == last) {
      break;
    }
    p += CH32_FLASH_PAGE_SIZE;
  }
#endif

  while (n > 0U) {
    flash_offset_t page_base = offset &
                               ~(flash_offset_t)(CH32_FLASH_PAGE_SIZE - 1U);
    size_t page_offset = (size_t)(offset - page_base);
    size_t chunk = CH32_FLASH_PAGE_SIZE - page_offset;
    uint8_t *dst = self->descriptor.address + page_base;

    if (chunk > n) {
      chunk = n;
    }

    /* The page image is prepared before the interrupts are disabled.*/
    memset(page, 0xFF, sizeof page);
    memcpy((uint8_t *)page + page_offset, pp, chunk);

    /* An image of erased bytes only would not change the page.*/
    if (!ch32_efl_is_blank((const uint8_t *)page, CH32_FLASH_PAGE_SIZE)) {
      syssts_t sts;
      uint32_t res;

      sts = chSysGetStatusAndLockX();
      res = ch32_efl_ram_program_page(self->flash, (volatile uint32_t *)dst,
                                      page, CH32_EFL_PROGRAM_LIMIT);
      chSysRestoreStatusX(sts);

      err = ch32_efl_result(res);
      if (err != FLASH_NO_ERROR) {
        break;
      }
    }

    /* Read back, also when the page was not programmed.*/
#if (CH32_EFL_REWRITABLE) == FALSE
    /* The whole page was erased, the whole page is checked.*/
    if (memcmp(dst, page, CH32_FLASH_PAGE_SIZE) != 0) {
#else
    if (memcmp(dst + page_offset, pp, chunk) != 0) {
#endif
      err = FLASH_ERROR_PROGRAM;
      break;
    }

    offset += chunk;
    pp     += chunk;
    n      -= chunk;
  }

  return err;
}

/**
 * @brief   Starts a whole-device erase operation.
 * @note    Not supported, the flash also holds the firmware.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @return                      An error code.
 *
 * @notapi
 */
flash_error_t efl_lld_start_erase_all(hal_efl_driver_c *self) {

  (void)self;

  return FLASH_ERROR_UNIMPLEMENTED;
}

/**
 * @brief   Starts a sector erase operation.
 * @note    The erase completes inside this call, with the interrupts
 *          disabled for the sector erase, up to 7.5ms on the CH32V205 and
 *          3.3ms on the CH32X035 (datasheet maximum). Measured, the call
 *          takes 6.6ms on a CH32V205 at 144MHz and 3.35ms on a CH32X035 at
 *          48MHz. The time limit marks an operation that lasts longer, the
 *          interrupts stay disabled until it ends.
 *          The base class keeps the driver in the erase state until the
 *          following @p flashQueryErase().
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @param[in]     sector        Sector to be erased.
 * @return                      An error code.
 * @retval FLASH_NO_ERROR       if the sector has been erased.
 * @retval FLASH_ERROR_ERASE    if the sector reads back not erased.
 * @retval FLASH_ERROR_HW_FAILURE if the sector is write protected or if
 *                              the controller exceeded its time limit.
 *
 * @notapi
 */
flash_error_t efl_lld_start_erase_sector(hal_efl_driver_c *self,
                                         flash_sector_t sector) {
  uint8_t *address;
  syssts_t sts;
  uint32_t res;

  chDbgCheck(self != NULL);
  chDbgCheck(sector < self->descriptor.sectors_count);
  chDbgAssert(self->state == FLASH_ERASE, "invalid state");

  address = self->descriptor.address +
            ((flash_offset_t)sector * CH32_FLASH_SECTOR_SIZE);

  sts = chSysGetStatusAndLockX();
  res = ch32_efl_ram_erase_sector(self->flash, (uint32_t)address,
                                  CH32_EFL_ERASE_LIMIT);
  chSysRestoreStatusX(sts);

  if (res != CH32_EFL_RES_OK) {
    return ch32_efl_result(res);
  }

  if (!ch32_efl_is_blank(address, CH32_FLASH_SECTOR_SIZE)) {
    return FLASH_ERROR_ERASE;
  }

  return FLASH_NO_ERROR;
}

/**
 * @brief   Queries the erase operation progress.
 * @note    Erase operations complete inside
 *          @p efl_lld_start_erase_sector(), the first query after a
 *          successful erase reports completion.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @param[out]    msec          Suggested polling interval, not written,
 *                              can be @p NULL.
 * @return                      An error code.
 * @retval FLASH_NO_ERROR       if there is no erase operation in progress.
 *
 * @notapi
 */
flash_error_t efl_lld_query_erase(hal_efl_driver_c *self, unsigned *msec) {

  chDbgCheck(self != NULL);
  chDbgAssert(self->state == FLASH_ERASE, "invalid state");

  (void)msec;

  return FLASH_NO_ERROR;
}

/**
 * @brief   Returns the erase state of a sector.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @param[in]     sector        Sector to be verified.
 * @return                      An error code.
 * @retval FLASH_NO_ERROR       if the sector is erased.
 * @retval FLASH_ERROR_VERIFY   if the sector is not erased.
 *
 * @notapi
 */
flash_error_t efl_lld_verify_erase(hal_efl_driver_c *self,
                                   flash_sector_t sector) {

  chDbgCheck(self != NULL);
  chDbgCheck(sector < self->descriptor.sectors_count);
  chDbgAssert(self->state == FLASH_READ, "invalid state");

  if (!ch32_efl_is_blank(self->descriptor.address +
                         ((flash_offset_t)sector * CH32_FLASH_SECTOR_SIZE),
                         CH32_FLASH_SECTOR_SIZE)) {
    return FLASH_ERROR_VERIFY;
  }

  return FLASH_NO_ERROR;
}

#endif /* HAL_USE_EFL == TRUE */

/** @} */
