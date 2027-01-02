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
 * @file    hal_efl_lld.c
 * @brief   STM32L4+ Embedded Flash subsystem low level driver source.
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

#define STM32_FLASH_LINE_MASK               (STM32_FLASH_LINE_SIZE - 1U)

#define FLASH_KEY1                          0x45670123U
#define FLASH_KEY2                          0xCDEF89ABU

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

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static inline void stm32_flash_lock(hal_efl_driver_c *self) {

  self->flash->CR |= FLASH_CR_LOCK;
}

static inline void stm32_flash_unlock(hal_efl_driver_c *self) {

  self->flash->KEYR = FLASH_KEY1;
  self->flash->KEYR = FLASH_KEY2;
}

static inline void stm32_flash_enable_pgm(hal_efl_driver_c *self) {

  self->flash->CR |= FLASH_CR_PG;
}

static inline void stm32_flash_disable_pgm(hal_efl_driver_c *self) {

  self->flash->CR &= ~FLASH_CR_PG;
}

static inline void stm32_flash_clear_status(hal_efl_driver_c *self) {

  self->flash->SR = 0x0000FFFFU;
}

static inline void stm32_flash_wait_busy(hal_efl_driver_c *self) {

  while ((self->flash->SR & FLASH_SR_BSY) != 0U) {
  }
}

static inline uint32_t stm32_flash_get_size_kb(void) {

  return (uint32_t)*(const volatile uint16_t *)STM32_FLASH_SIZE_REGISTER;
}

static inline bool stm32_flash_dual_bank(hal_efl_driver_c *self) {
  uint32_t mask;

  /* The dual bank mode is controlled by DBANK in devices with the maximum
     flash size and by DB1M (DB512K) in devices with half that size, the
     other bit has no meaning and must be ignored.*/
  if (stm32_flash_get_size_kb() == STM32_FLASH_MAX_SIZE_KB) {
    mask = FLASH_OPTR_DBANK;
  }
  else {
    mask = FLASH_OPTR_DB1M;
  }

  return (self->flash->OPTR & mask) != 0U;
}

/* Disables the data cache, returns its previous enable bit.*/
static uint32_t stm32_flash_disable_dcache(hal_efl_driver_c *self) {
  uint32_t acr;
  syssts_t sts;

  /* FLASH_ACR is shared with the clock initialization and switching code.*/
  sts = chSysGetStatusAndLockX();
  acr = self->flash->ACR;
  self->flash->ACR = acr & ~FLASH_ACR_DCEN;
  chSysRestoreStatusX(sts);

  return acr & FLASH_ACR_DCEN;
}

/* Flushes and enables the caches specified as a mask of FLASH_ACR_ICEN and
   FLASH_ACR_DCEN, the caches can only be reset while disabled.*/
static void stm32_flash_flush_caches(hal_efl_driver_c *self, uint32_t caches) {
  uint32_t acr, reset;
  syssts_t sts;

  reset = 0U;
  if ((caches & FLASH_ACR_ICEN) != 0U) {
    reset |= FLASH_ACR_ICRST;
  }
  if ((caches & FLASH_ACR_DCEN) != 0U) {
    reset |= FLASH_ACR_DCRST;
  }

  sts = chSysGetStatusAndLockX();
  acr = self->flash->ACR & ~caches;
  self->flash->ACR = acr;
  self->flash->ACR = acr | reset;
  self->flash->ACR = acr;
  self->flash->ACR = acr | caches;
  chSysRestoreStatusX(sts);
}

static inline flash_error_t stm32_flash_check_errors(hal_efl_driver_c *self) {
  uint32_t sr = self->flash->SR;

  self->flash->SR = sr & 0x0000FFFFU;

  chDbgAssert((sr & (FLASH_SR_FASTERR |
                       FLASH_SR_MISERR |
                       FLASH_SR_SIZERR)) == 0U, "unexpected flash error");

  if ((sr & FLASH_SR_WRPERR) != 0U) {
    return FLASH_ERROR_HW_FAILURE;
  }

  if ((sr & (FLASH_SR_PGAERR | FLASH_SR_PROGERR | FLASH_SR_OPERR)) != 0U) {
    return self->state == FLASH_PGM ? FLASH_ERROR_PROGRAM : FLASH_ERROR_ERASE;
  }

  return FLASH_NO_ERROR;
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
  uint32_t size_kb, sector_size;

  size_kb = stm32_flash_get_size_kb();
  chDbgAssert((size_kb == STM32_FLASH_MAX_SIZE_KB) ||
              (size_kb == (STM32_FLASH_MAX_SIZE_KB / 2U)),
              "unexpected flash size");

  eflObjectInit(&EFLD1);
  EFLD1.flash = FLASH;

  /* The size of the sectors depends on the bank mode.*/
  if (stm32_flash_dual_bank(&EFLD1)) {
    sector_size = STM32_FLASH_SECTOR_SIZE_DUAL;
  }
  else {
    sector_size = STM32_FLASH_SECTOR_SIZE_SINGLE;
  }

  EFLD1.descriptor.attributes    = FLASH_ATTR_ERASED_IS_ONE |
                                   FLASH_ATTR_MEMORY_MAPPED |
                                   FLASH_ATTR_ECC_CAPABLE   |
                                   FLASH_ATTR_ECC_ZERO_LINE_CAPABLE;
  EFLD1.descriptor.page_size     = STM32_FLASH_LINE_SIZE;
  EFLD1.descriptor.sectors_count = (size_kb * 1024U) / sector_size;
  EFLD1.descriptor.sectors       = NULL;
  EFLD1.descriptor.sectors_size  = sector_size;
  EFLD1.descriptor.address       = (uint8_t *)FLASH_BASE;
  EFLD1.descriptor.size          = size_kb * 1024U;
}

/**
 * @brief   Configures and activates the Embedded Flash peripheral.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @return                      The operation status.
 *
 * @notapi
 */
msg_t efl_lld_start(hal_efl_driver_c *self) {

  stm32_flash_unlock(self);
  self->flash->CR = 0x00000000U;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the Embedded Flash peripheral.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 *
 * @notapi
 */
void efl_lld_stop(hal_efl_driver_c *self) {

  stm32_flash_lock(self);
}

/**
 * @brief   Read operation.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @param[in]     offset        Offset within the flash address space.
 * @param[in]     n             Number of bytes to be read.
 * @param[out]    rp            Pointer to the data buffer.
 * @return                      An error code.
 *
 * @notapi
 */
flash_error_t efl_lld_read(hal_efl_driver_c *self, flash_offset_t offset,
                           size_t n, uint8_t *rp) {
  flash_error_t err = FLASH_NO_ERROR;

  chDbgCheck((self != NULL) && (rp != NULL) && (n > 0U));
  chDbgCheck((size_t)offset + n <= (size_t)self->descriptor.size);
  chDbgAssert(self->state == FLASH_READ, "invalid state");

  stm32_flash_clear_status(self);
  memcpy((void *)rp, (const void *)(self->descriptor.address + offset), n);

  if ((self->flash->SR & FLASH_SR_RDERR) != 0U) {
    err = FLASH_ERROR_READ;
  }

  return err;
}

/**
 * @brief   Program operation.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @param[in]     offset        Offset within the flash address space.
 * @param[in]     n             Number of bytes to be programmed.
 * @param[in]     pp            Pointer to the data buffer.
 * @return                      An error code.
 *
 * @notapi
 */
flash_error_t efl_lld_program(hal_efl_driver_c *self, flash_offset_t offset,
                              size_t n, const uint8_t *pp) {
  flash_error_t err = FLASH_NO_ERROR;
  uint32_t dcen;

  chDbgCheck((self != NULL) && (pp != NULL) && (n > 0U));
  chDbgCheck((size_t)offset + n <= (size_t)self->descriptor.size);
  chDbgAssert(self->state == FLASH_PGM, "invalid state");

  stm32_flash_clear_status(self);

  /* The data cache must be disabled while programming, it could be corrupted
     by reads from the other bank, see erratum ES0393, 2.2.2.*/
  dcen = stm32_flash_disable_dcache(self);

  stm32_flash_enable_pgm(self);

  while (n > 0U) {
    volatile uint32_t *address;
    uintptr_t address_value;
    union {
      uint32_t  w[STM32_FLASH_LINE_SIZE / sizeof(uint32_t)];
      uint8_t   b[STM32_FLASH_LINE_SIZE / sizeof(uint8_t)];
    } line;
    unsigned i;

    for (i = 0U; i < (unsigned)(STM32_FLASH_LINE_SIZE / sizeof(uint32_t)); i++) {
      line.w[i] = 0xFFFFFFFFU;
    }

    address_value = (uintptr_t)self->descriptor.address +
                    (uintptr_t)(offset & ~STM32_FLASH_LINE_MASK);
    chDbgAssert((address_value & (uintptr_t)(sizeof(uint32_t) - 1U)) == 0U,
                  "unaligned flash line");
    address = (volatile uint32_t *)address_value;

    do {
      line.b[offset & STM32_FLASH_LINE_MASK] = *pp;
      offset++;
      n--;
      pp++;
    } while ((n > 0U) && ((offset & STM32_FLASH_LINE_MASK) != 0U));

    for (i = 0U; i < (unsigned)(STM32_FLASH_LINE_SIZE / sizeof(uint32_t)); i++) {
      address[i] = line.w[i];
    }

    stm32_flash_wait_busy(self);
    err = stm32_flash_check_errors(self);
    if (err != FLASH_NO_ERROR) {
      break;
    }
  }

  stm32_flash_disable_pgm(self);

  /* Data cache enabled again, if it was, after a flush.*/
  stm32_flash_flush_caches(self, dcen);

  return err;
}

/**
 * @brief   Starts a whole-device erase operation.
 * @note    Only bank 2 is erased, and only in dual bank mode, bank 1 is
 *          normally where the program is located.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @return                      An error code.
 *
 * @notapi
 */
flash_error_t efl_lld_start_erase_all(hal_efl_driver_c *self) {

  chDbgCheck(self != NULL);
  chDbgAssert(self->state == FLASH_ERASE, "invalid state");

  if (stm32_flash_dual_bank(self)) {
    stm32_flash_clear_status(self);
    self->flash->CR |= FLASH_CR_MER2;
    self->flash->CR |= FLASH_CR_STRT;
    return FLASH_NO_ERROR;
  }

  return FLASH_ERROR_UNIMPLEMENTED;
}

/**
 * @brief   Starts a sector erase operation.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @param[in]     sector        Sector to be erased.
 * @return                      An error code.
 *
 * @notapi
 */
flash_error_t efl_lld_start_erase_sector(hal_efl_driver_c *self,
                                         flash_sector_t sector) {

  chDbgCheck(self != NULL);
  chDbgCheck(sector < self->descriptor.sectors_count);
  chDbgAssert(self->state == FLASH_ERASE, "invalid state");

  stm32_flash_clear_status(self);
  self->flash->CR |= FLASH_CR_PER;

  /* Bank selection, the bit must be zero in single bank mode.*/
  self->flash->CR &= ~FLASH_CR_BKER;
  if (stm32_flash_dual_bank(self) &&
      (sector >= (self->descriptor.sectors_count / 2U))) {
    sector -= (self->descriptor.sectors_count / 2U);
    self->flash->CR |= FLASH_CR_BKER;
  }

  self->flash->CR &= ~FLASH_CR_PNB;
  self->flash->CR |= sector << FLASH_CR_PNB_Pos;
  self->flash->CR |= FLASH_CR_STRT;

  return FLASH_NO_ERROR;
}

/**
 * @brief   Queries the driver for erase operation progress.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @param[out]    msec          Recommended delay before polling again.
 * @return                      An error code.
 *
 * @notapi
 */
flash_error_t efl_lld_query_erase(hal_efl_driver_c *self, unsigned *msec) {

  chDbgCheck(self != NULL);
  chDbgAssert(self->state == FLASH_ERASE, "invalid state");

  if ((self->flash->SR & FLASH_SR_BSY) == 0U) {
    self->flash->CR &= ~(FLASH_CR_MER1 | FLASH_CR_MER2 | FLASH_CR_PER);

    /* The caches could still hold the previous content.*/
    stm32_flash_flush_caches(self, self->flash->ACR &
                                   (FLASH_ACR_ICEN | FLASH_ACR_DCEN));

    return stm32_flash_check_errors(self);
  }

  if (msec != NULL) {
    *msec = (unsigned)STM32_FLASH_WAIT_TIME_MS;
  }

  return FLASH_BUSY_ERASING;
}

/**
 * @brief   Returns the erase state of a sector.
 *
 * @param[in,out] self          Pointer to an EFL driver instance.
 * @param[in]     sector        Sector to be verified.
 * @return                      An error code.
 *
 * @notapi
 */
flash_error_t efl_lld_verify_erase(hal_efl_driver_c *self,
                                   flash_sector_t sector) {
  uint32_t *address;
  uintptr_t address_value;
  flash_error_t err = FLASH_NO_ERROR;
  uint32_t sector_size;
  unsigned i;

  chDbgCheck(self != NULL);
  chDbgCheck(sector < self->descriptor.sectors_count);
  chDbgAssert(self->state == FLASH_READ, "invalid state");

  address_value = (uintptr_t)self->descriptor.address +
                  (uintptr_t)flashGetSectorOffset(self, sector);
  chDbgAssert((address_value & (uintptr_t)(sizeof(uint32_t) - 1U)) == 0U,
                "unaligned flash sector");
  address = (uint32_t *)address_value;
  sector_size = flashGetSectorSize(self, sector);

  for (i = 0U; i < (unsigned)(sector_size / sizeof(uint32_t)); i++) {
    if (*address != 0xFFFFFFFFU) {
      err = FLASH_ERROR_VERIFY;
      break;
    }
    address++;
  }

  return err;
}

#endif /* HAL_USE_EFL == TRUE */

/** @} */
