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
 * @file    RNGv1/hal_trng_lld.c
 * @brief   CH32 TRNG subsystem low level driver source.
 *
 * @addtogroup TRNG
 * @{
 */

#include "hal.h"

#if HAL_USE_TRNG || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/* Enable value. The reference manual describes bit 2 only, the WCH library
   sets bit 1 too. A word repeats much less often with both of them.*/
#define RNG_CR_ENABLE                       (RNG_CR_RNGEN | (1U << 1))

#define RNG_CR_DRIVER_MASK                  (RNG_CR_ENABLE | RNG_CR_IE)

/* Time in microseconds after an enable before the first word is used. The
   first words repeat those of earlier enables, less and less during about
   200us.*/
#define RNG_STARTUP_TIME                    500U

/* Words of the generator for each word of output. A word depends on those
   before it: with a clock of 400MHz 4096 combinations of the first 24 words
   after an enable still had 55 equal pairs, random ones have none. The
   number has a margin, it is not a proof of the quality.*/
#define RNG_WORDS                           128U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if CH32_TRNG_USE_RNG1 || defined(__DOXYGEN__)
TRNGDriver TRNGD1;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

static const TRNGConfig default_cfg = {
  .cr = 0U
};

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static void trng_apply_config(TRNGDriver *trngp, const TRNGConfig *config) {

  trngp->rng->CR = (config->cr & ~RNG_CR_DRIVER_MASK) | RNG_CR_ENABLE;
}

static const TRNGConfig *trng_validate_config(const TRNGConfig *config) {

  if (config == NULL) {
    return NULL;
  }

  return config;
}

/**
 * @brief   Waits for a generator just enabled, its first words are discarded.
 *
 * @param[in] trngp     pointer to the @p TRNGDriver object
 */
static void trng_wait_startup(TRNGDriver *trngp) {

  chSysPolledDelayX(US2RTC(CH32_HCLK, RNG_STARTUP_TIME));
  (void)trngp->rng->DR;
}

/**
 * @brief   Clears an error and restarts the generator.
 * @details A seed error stops the generation until the unit is initialized
 *          again. The word in the data register is discarded.
 *
 * @param[in] trngp     pointer to the @p TRNGDriver object
 */
static void trng_recover(TRNGDriver *trngp) {

  /* The manual does not say how the flags are cleared. Writing a zero does
     not clear SEIS, writing a one does. CEIS is assumed to be the same, a
     clock error has not been seen.*/
  trngp->rng->SR  = RNG_SR_CEIS | RNG_SR_SEIS;
  trngp->rng->CR &= ~RNG_CR_ENABLE;
  trngp->rng->CR |= RNG_CR_ENABLE;
  trng_wait_startup(trngp);
}

/**
 * @brief   Reads a word of the generator.
 * @details A word equal to the previous one is skipped, so a generator that
 *          returns a constant is reported as a failure.
 *
 * @param[in] trngp     pointer to the @p TRNGDriver object
 * @param[in,out] wp    pointer to the previous word, replaced by the new one
 * @param[in,out] rp    pointer to a flag, set if the generator has been
 *                      restarted: it is done once only, because it takes time
 * @return              The operation status.
 */
static msg_t trng_read(TRNGDriver *trngp, uint32_t *wp, bool *rp) {
  uint32_t tmo;

  for (tmo = CH32_TRNG_DATA_FETCH_ATTEMPTS; tmo > 0U; tmo--) {
    uint32_t sr = trngp->rng->SR;

    if ((sr & (RNG_SR_CECS | RNG_SR_SECS |
               RNG_SR_CEIS | RNG_SR_SEIS)) != 0U) {
      if (*rp) {
        break;
      }
      trng_recover(trngp);
      *rp = true;
    }
    else if ((sr & RNG_SR_DRDY) != 0U) {
      uint32_t w = trngp->rng->DR;

      if (w != *wp) {
        *wp = w;
        return HAL_RET_SUCCESS;
      }
    }
  }

  return HAL_RET_HW_FAILURE;
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level TRNG driver initialization.
 *
 * @notapi
 */
void trng_lld_init(void) {

#if CH32_TRNG_USE_RNG1
  trngObjectInit(&TRNGD1);
  TRNGD1.rng = RNG;
#endif
}

/**
 * @brief   Configures and activates the TRNG peripheral.
 *
 * @param[in,out] trngp         Pointer to the TRNG driver instance.
 * @return                      The operation status.
 *
 * @notapi
 */
msg_t trng_lld_start(TRNGDriver *trngp) {
  const TRNGConfig *config;

  chDbgCheck(trngp != NULL);

  config = (const TRNGConfig *)trngp->config;
  chDbgAssert(config != NULL, "config missing");

#if CH32_TRNG_USE_RNG1
  if (&TRNGD1 == trngp) {
    syssts_t sts;

    /* SYSCLK as clock of the generator, it is always running. The other
       source is one of the USBHS and Ethernet PLLs, which this driver does
       not start. The register is shared with other clock settings.*/
    sts = chSysGetStatusAndLockX();
    RCC->CFGR2 &= ~RCC_CFGR2_RNGSRC;
    chSysRestoreStatusX(sts);

    rccEnableRNG1(false);
  }
#endif

  trng_apply_config(trngp, config);
  trng_wait_startup(trngp);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the TRNG peripheral.
 *
 * @param[in,out] trngp         Pointer to the TRNG driver instance.
 *
 * @notapi
 */
void trng_lld_stop(TRNGDriver *trngp) {

  chDbgCheck(trngp != NULL);

  if (trngp->state != HAL_DRV_STATE_STOP) {
    trngp->rng->CR = 0U;

#if CH32_TRNG_USE_RNG1
    if (&TRNGD1 == trngp) {
      rccDisableRNG1();
    }
#endif
  }
}

/**
 * @brief   Applies a configuration.
 *
 * @param[in,out] trngp         Pointer to the TRNG driver instance.
 * @param[in]     config        Pointer to the configuration structure.
 * @return                      The accepted configuration or @p NULL.
 *
 * @notapi
 */
const TRNGConfig *trng_lld_setcfg(TRNGDriver *trngp,
                                  const TRNGConfig *config) {

  chDbgCheck(trngp != NULL);

  config = trng_validate_config(config);
  if (config == NULL) {
    return NULL;
  }

  if (trngp->state == HAL_DRV_STATE_READY) {
    trng_apply_config(trngp, config);
  }

  return config;
}

/**
 * @brief   Selects one of the predefined configurations.
 *
 * @param[in,out] trngp         Pointer to the TRNG driver instance.
 * @param[in]     cfgnum        Configuration selector.
 * @return                      The selected configuration or @p NULL.
 *
 * @notapi
 */
const TRNGConfig *trng_lld_selcfg(TRNGDriver *trngp, unsigned cfgnum) {

  chDbgCheck(trngp != NULL);
  (void)trngp;

  if (cfgnum == 0U) {
    return &default_cfg;
  }

  return NULL;
}

/**
 * @brief   True random numbers generator.
 * @note    The function is blocking and performs polled waiting inside the
 *          low level implementation.
 * @note    The words of the generator repeat far more often than random ones
 *          would. Each word of output is a combination of @p RNG_WORDS of
 *          them, this takes about 13us with a clock of 400MHz.
 * @note    The generator is restarted after the first clock or seed error of
 *          a call, a second one or a timeout ends the call.
 *
 * @param[in,out] trngp         Pointer to the TRNG driver instance.
 * @param[in]     size          Size of output buffer, zero is allowed and
 *                              generates nothing.
 * @param[out]    out           Output buffer.
 * @return                      The operation status.
 *
 * @notapi
 */
msg_t trng_lld_generate(TRNGDriver *trngp, size_t size, uint8_t *out) {
  uint32_t w = 0U;
  bool recovered = false;

  chDbgCheck((trngp != NULL) && (out != NULL));

  while (size > 0U) {
    uint32_t r = 0U;
    size_t i;

    for (i = 0U; i < RNG_WORDS; i++) {
      msg_t msg = trng_read(trngp, &w, &recovered);

      if (msg != HAL_RET_SUCCESS) {
        return msg;
      }

      r = ((r << 7) | (r >> 25)) ^ w;
    }

    for (i = 0U; (i < sizeof (uint32_t)) && (size > 0U); i++) {
      *out++ = (uint8_t)r;
      r >>= 8;
      size--;
    }
  }

  return HAL_RET_SUCCESS;
}

#endif /* HAL_USE_TRNG */

/** @} */
