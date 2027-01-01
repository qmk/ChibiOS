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
 * @file    SDMMCv2/hal_sdc_lld.c
 * @brief   STM32 SDC subsystem low level driver source.
 *
 * @addtogroup SDC
 * @{
 */

#include "hal.h"

#if HAL_USE_SDC || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define SDMMC_ICR_ALL_FLAGS     0xFFFFFFFFU

#define MMCSD_BLOCK_SIZE        512U
#define MMCSD_R1_ERROR_MASK     0xFDFFE008U
#define MMCSD_STS_TRAN          4U
#define MMCSD_STS_DATA          5U
#define MMCSD_STS_RCV           6U
#define MMCSD_STS_PRG           7U
#define MMCSD_CMD_SEND_STATUS   13U
#define MMCSD_CMD_STOP_TRANSMISSION 12U
#define MMCSD_CMD_READ_SINGLE_BLOCK 17U
#define MMCSD_CMD_READ_MULTIPLE_BLOCK 18U
#define MMCSD_CMD_WRITE_BLOCK   24U
#define MMCSD_CMD_WRITE_MULTIPLE_BLOCK 25U

#define MMCSD_R1_ERROR(resp)    (((resp) & MMCSD_R1_ERROR_MASK) != 0U)

#define SDMMC_STA_ERROR_MASK                                                \
  (SDMMC_STA_CCRCFAIL | SDMMC_STA_DCRCFAIL |                                \
   SDMMC_STA_CTIMEOUT | SDMMC_STA_DTIMEOUT |                                \
   SDMMC_STA_TXUNDERR | SDMMC_STA_RXOVERR)

#if defined(STM32H5XX) || defined(STM32U3XX) || defined(STM32U5XX)
#define IDMABASE0 IDMABASER
#endif

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

#if STM32_SDC_USE_SDMMC1 || defined(__DOXYGEN__)
hal_sdc_driver_c SDCD1;
#endif

#if STM32_SDC_USE_SDMMC2 || defined(__DOXYGEN__)
hal_sdc_driver_c SDCD2;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

static const hal_sdc_config_t sdc_default_cfg = {
  SDC_MODE_4BIT,
  0U
};

#if STM32_SDC_USE_SDMMC1 || defined(__DOXYGEN__)
static uint8_t __nocache_sd1_buf[MMCSD_BLOCK_SIZE];
static uint32_t __nocache_sd1_wbuf[1];
#endif

#if STM32_SDC_USE_SDMMC2 || defined(__DOXYGEN__)
static uint8_t __nocache_sd2_buf[MMCSD_BLOCK_SIZE];
static uint32_t __nocache_sd2_wbuf[1];
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static uint32_t sdc_lld_clkdiv(hal_sdc_driver_c *sdcp, uint32_t f) {

#if defined(STM32_SDC_MAX_CLOCK)
  if (f > STM32_SDC_MAX_CLOCK) {
    f = STM32_SDC_MAX_CLOCK;
  }
#endif

  if (f >= sdcp->clkfreq) {
    return ((const hal_sdc_config_t *)sdcp->config)->slowdown;
  }

  return ((const hal_sdc_config_t *)sdcp->config)->slowdown +
         ((sdcp->clkfreq + (f * 2U) - 1U) / (f * 2U));
}

/* Checks if a timeout in milliseconds has elapsed. The elapsed time is
   accumulated across calls because it can exceed the system time range.*/
static bool sdc_lld_timed_out(systime_t *lastp, uint64_t *elapsedp,
                              uint32_t ms) {
  systime_t now = chVTGetSystemTimeX();

  *elapsedp += (uint64_t)chTimeDiffX(*lastp, now);
  *lastp = now;

  return (*elapsedp * 1000U) > ((uint64_t)ms * CH_CFG_ST_FREQUENCY);
}

static bool sdc_lld_wait_for_transfer_state(hal_sdc_driver_c *sdcp) {
  systime_t last = chVTGetSystemTimeX();
  uint64_t elapsed = 0U;
  uint32_t resp[1];
  bool expired;

  while (true) {
    expired = sdc_lld_timed_out(&last, &elapsed, SDC_TRANSFER_STATE_TIMEOUT);
    if (sdc_lld_send_cmd_short_crc(sdcp, MMCSD_CMD_SEND_STATUS, sdcp->rca,
                                   resp)) {
      return HAL_FAILED;
    }
    if (MMCSD_R1_ERROR(resp[0])) {
      return HAL_FAILED;
    }
    switch ((resp[0] >> 9U) & 0xFU) {
    case MMCSD_STS_TRAN:
      return HAL_SUCCESS;
    case MMCSD_STS_DATA:
    case MMCSD_STS_RCV:
    case MMCSD_STS_PRG:
      if (expired) {
        sdcp->errors |= SDC_DATA_TIMEOUT;
        return HAL_FAILED;
      }
#if SDC_NICE_WAITING == TRUE
      chThdSleepMilliseconds(1);
#endif
      continue;
    default:
      /* The card should have been initialized so any other state is not
         valid and is reported as an error.*/
      return HAL_FAILED;
    }
  }
}

__STATIC_FORCEINLINE uint32_t sdc_lld_get_timeout(hal_sdc_driver_c *sdcp,
                                                  uint32_t ms) {
  uint32_t div;

  /* The kernel clock is divided by CLKDIV * 2, zero means not divided.*/
  div = (sdcp->sdmmc->CLKCR & SDMMC_CLKCR_CLKDIV_Msk) * 2U;
  if (div == 0U) {
    div = 1U;
  }
  return (((sdcp->clkfreq / div) / 1000U) * ms);
}

static void sdc_lld_collect_errors(hal_sdc_driver_c *sdcp, uint32_t sta) {
  uint32_t errors = SDC_NO_ERROR;

  if ((sta & SDMMC_STA_CCRCFAIL) != 0U) {
    errors |= SDC_CMD_CRC_ERROR;
  }
  if ((sta & SDMMC_STA_DCRCFAIL) != 0U) {
    errors |= SDC_DATA_CRC_ERROR;
  }
  if ((sta & SDMMC_STA_CTIMEOUT) != 0U) {
    errors |= SDC_COMMAND_TIMEOUT;
  }
  if ((sta & SDMMC_STA_DTIMEOUT) != 0U) {
    errors |= SDC_DATA_TIMEOUT;
  }
  if ((sta & SDMMC_STA_TXUNDERR) != 0U) {
    errors |= SDC_TX_UNDERRUN;
  }
  if ((sta & SDMMC_STA_RXOVERR) != 0U) {
    errors |= SDC_RX_OVERRUN;
  }

  sdcp->errors |= errors;
}

static void sdc_lld_end_data_path(hal_sdc_driver_c *sdcp) {
  sdcp->sdmmc->IDMACTRL = 0U;
  sdcp->sdmmc->MASK     = 0U;
  sdcp->sdmmc->DCTRL    = 0U;
}

/* Sends the stop command again if the card is still transferring, it could
   have missed the first one. The command is not legal in the other states.
   Reading the status also clears the error bits left by the operation.*/
static void sdc_lld_check_stopped(hal_sdc_driver_c *sdcp) {
  uint32_t resp[1];
  uint32_t state;

  if (sdc_lld_send_cmd_short_crc(sdcp, MMCSD_CMD_SEND_STATUS, sdcp->rca,
                                 resp)) {
    return;
  }

  state = (resp[0] >> 9U) & 0xFU;
  if ((state == MMCSD_STS_DATA) || (state == MMCSD_STS_RCV)) {
    (void)sdc_lld_send_cmd_short_crc(sdcp, MMCSD_CMD_STOP_TRANSMISSION, 0U,
                                     resp);
  }
}

/* Returns the card and the data path to idle after an incomplete transfer.
   The data path can stay active after an error and its registers cannot be
   written in that state, the stop command aborts it. After a single block the
   card could be not transferring anymore and not respond to the command, so
   the errors of this sequence are not reported.*/
static void sdc_lld_abort_transfer(hal_sdc_driver_c *sdcp, uint32_t blocks,
                                   uint32_t *resp) {
  uint32_t errors = sdcp->errors;

  if ((blocks > 1U) || ((sdcp->sdmmc->STA & SDMMC_STA_DPSMACT) != 0U)) {
    (void)sdc_lld_send_cmd_short_crc(sdcp, MMCSD_CMD_STOP_TRANSMISSION, 0U,
                                     resp);
  }

  sdc_lld_end_data_path(sdcp);
  sdc_lld_check_stopped(sdcp);
  sdcp->errors = errors;
}

static bool sdc_lld_prepare_read_bytes(hal_sdc_driver_c *sdcp,
                                       uint8_t *buf, uint32_t bytes) {
  chDbgCheck(bytes < 0x1000000U);

  sdcp->sdmmc->DTIMER = sdc_lld_get_timeout(sdcp, STM32_SDC_SDMMC_READ_TIMEOUT);

  if (sdc_lld_wait_for_transfer_state(sdcp)) {
    return HAL_FAILED;
  }

  sdcp->sdmmc->IDMABASE0 = (uint32_t)buf;
  sdcp->sdmmc->IDMACTRL  = SDMMC_IDMA_IDMAEN;

  /* The transfer is polled, data interrupts are left disabled because the
     ISR would consume the flags being polled.*/
  sdcp->sdmmc->ICR   = SDMMC_ICR_ALL_FLAGS;
  sdcp->sdmmc->DLEN  = bytes;

  sdcp->sdmmc->DCTRL = SDMMC_DCTRL_DTDIR |
                       SDMMC_DCTRL_FIFORST |
                       SDMMC_DCTRL_DTMODE_0 |
                       SDMMC_DCTRL_DTEN;

  return HAL_SUCCESS;
}

static bool sdc_lld_prepare_read(hal_sdc_driver_c *sdcp, uint32_t startblk,
                                 uint32_t n, uint32_t *resp) {

  if ((sdcp->cardmode & SDC_MODE_HIGH_CAPACITY) == 0U) {
    startblk *= MMCSD_BLOCK_SIZE;
  }

  if (n > 1U) {
    if (sdc_lld_send_cmd_short_crc(sdcp, MMCSD_CMD_READ_MULTIPLE_BLOCK,
                                   startblk, resp) || MMCSD_R1_ERROR(resp[0])) {
      return HAL_FAILED;
    }
  }
  else {
    if (sdc_lld_send_cmd_short_crc(sdcp, MMCSD_CMD_READ_SINGLE_BLOCK,
                                   startblk, resp) || MMCSD_R1_ERROR(resp[0])) {
      return HAL_FAILED;
    }
  }

  return HAL_SUCCESS;
}

static bool sdc_lld_prepare_write(hal_sdc_driver_c *sdcp, uint32_t startblk,
                                  uint32_t n, uint32_t *resp) {

  if ((sdcp->cardmode & SDC_MODE_HIGH_CAPACITY) == 0U) {
    startblk *= MMCSD_BLOCK_SIZE;
  }

  if (n > 1U) {
    if (sdc_lld_send_cmd_short_crc(sdcp, MMCSD_CMD_WRITE_MULTIPLE_BLOCK,
                                   startblk, resp) || MMCSD_R1_ERROR(resp[0])) {
      return HAL_FAILED;
    }
  }
  else {
    if (sdc_lld_send_cmd_short_crc(sdcp, MMCSD_CMD_WRITE_BLOCK,
                                   startblk, resp) || MMCSD_R1_ERROR(resp[0])) {
      return HAL_FAILED;
    }
  }

  return HAL_SUCCESS;
}

static void sdc_lld_error_cleanup(hal_sdc_driver_c *sdcp,
                                  uint32_t blocks,
                                  uint32_t *resp) {
  uint32_t sta;

  sta = sdcp->sdmmc->STA;
  sdcp->sdmmc->ICR = sta;
  sdc_lld_end_data_path(sdcp);
  sdc_lld_collect_errors(sdcp, sta);
  sdc_lld_abort_transfer(sdcp, blocks, resp);
}

static bool sdc_lld_wait_transaction_end_poll(hal_sdc_driver_c *sdcp,
                                              uint32_t blocks,
                                              uint32_t *resp) {
  uint32_t sta;

  while (((sta = sdcp->sdmmc->STA) &
          (SDMMC_STA_DATAEND | SDMMC_STA_ERROR_MASK)) == 0U) {
  }

  sdc_lld_end_data_path(sdcp);

  if ((sta & SDMMC_STA_DATAEND) == 0U) {
    sdcp->sdmmc->ICR = sta;
    sdc_lld_collect_errors(sdcp, sta);
    return HAL_FAILED;
  }

  sdcp->sdmmc->ICR = SDMMC_ICR_ALL_FLAGS;

  if (blocks > 1U) {
    return sdc_lld_send_cmd_short_crc(sdcp, MMCSD_CMD_STOP_TRANSMISSION, 0U,
                                      resp);
  }

  return HAL_SUCCESS;
}

static msg_t sdc_lld_start_transfer(hal_sdc_driver_c *sdcp, uint32_t startblk,
                                    const uint8_t *buf, uint32_t blocks,
                                    bool readop) {
  uint32_t *resp = sdcp->resp;

  if ((((uintptr_t)buf) & 3U) != 0U) {
    return HAL_RET_CONFIG_ERROR;
  }

  chDbgCheck(blocks < 0x1000000U / MMCSD_BLOCK_SIZE);

  sdcp->sdmmc->DTIMER = sdc_lld_get_timeout(sdcp,
                                            readop ?
                                            STM32_SDC_SDMMC_READ_TIMEOUT :
                                            STM32_SDC_SDMMC_WRITE_TIMEOUT);

  if (sdc_lld_wait_for_transfer_state(sdcp)) {
    return HAL_RET_HW_FAILURE;
  }

  sdcp->sdmmc->IDMABASE0 = (uint32_t)buf;
  sdcp->sdmmc->IDMACTRL  = SDMMC_IDMA_IDMAEN;

  sdcp->sdmmc->ICR  = SDMMC_ICR_ALL_FLAGS;
  sdcp->sdmmc->DLEN = blocks * MMCSD_BLOCK_SIZE;
  if (readop) {
    sdcp->sdmmc->MASK = SDMMC_MASK_DCRCFAILIE |
                        SDMMC_MASK_DTIMEOUTIE |
                        SDMMC_MASK_RXOVERRIE |
                        SDMMC_MASK_DATAENDIE;
    if (sdc_lld_prepare_read(sdcp, startblk, blocks, resp)) {
      sdc_lld_error_cleanup(sdcp, blocks, resp);
      return HAL_RET_HW_FAILURE;
    }

    /* Written before the start because the ISR uses it.*/
    sdcp->transfer_blocks = blocks;
    sdcp->sdmmc->DCTRL = SDMMC_DCTRL_DTDIR |
                         SDMMC_DCTRL_FIFORST |
                         SDMMC_DCTRL_DBLOCKSIZE_3 |
                         SDMMC_DCTRL_DBLOCKSIZE_0 |
                         SDMMC_DCTRL_DTEN;
  }
  else {
    sdcp->sdmmc->MASK = SDMMC_MASK_DCRCFAILIE |
                        SDMMC_MASK_DTIMEOUTIE |
                        SDMMC_MASK_TXUNDERRIE |
                        SDMMC_MASK_DATAENDIE;
    if (sdc_lld_prepare_write(sdcp, startblk, blocks, resp)) {
      sdc_lld_error_cleanup(sdcp, blocks, resp);
      return HAL_RET_HW_FAILURE;
    }

    /* Written before the start because the ISR uses it.*/
    sdcp->transfer_blocks = blocks;
    sdcp->sdmmc->DCTRL = SDMMC_DCTRL_FIFORST |
                         SDMMC_DCTRL_DBLOCKSIZE_3 |
                         SDMMC_DCTRL_DBLOCKSIZE_0 |
                         SDMMC_DCTRL_DTEN;
  }

  return HAL_RET_SUCCESS;
}

static msg_t sdc_lld_finish_transfer(hal_sdc_driver_c *sdcp) {
  uint32_t sta;
  uint32_t blocks = sdcp->transfer_blocks;
  msg_t msg = HAL_RET_SUCCESS;

  sdc_lld_end_data_path(sdcp);

  sta = sdcp->sdmmc->STA;
  sdcp->sdmmc->ICR = SDMMC_ICR_ALL_FLAGS;

  if (((sta & SDMMC_STA_DATAEND) == 0U) ||
      ((sta & SDMMC_STA_ERROR_MASK) != 0U)) {
    sdc_lld_collect_errors(sdcp, sta);
    sdc_lld_abort_transfer(sdcp, blocks, sdcp->resp);
    msg = HAL_RET_HW_FAILURE;
  }
  else if (blocks > 1U) {
    if (sdc_lld_send_cmd_short_crc(sdcp, MMCSD_CMD_STOP_TRANSMISSION, 0U,
                                   sdcp->resp)) {
      sdc_lld_check_stopped(sdcp);
      msg = HAL_RET_HW_FAILURE;
    }
  }

  sdcp->transfer_blocks = 0U;
  return msg;
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

void sdc_lld_init(void) {

#if STM32_SDC_USE_SDMMC1
  sdcObjectInit(&SDCD1);
  SDCD1.sdmmc = SDMMC1;
  SDCD1.clkfreq = STM32_SDMMC1CLK;
  SDCD1.buf = __nocache_sd1_buf;
  SDCD1.resp = __nocache_sd1_wbuf;
  SDCD1.transfer_blocks = 0U;
#endif

#if STM32_SDC_USE_SDMMC2
  sdcObjectInit(&SDCD2);
  SDCD2.sdmmc = SDMMC2;
  SDCD2.clkfreq = STM32_SDMMC2CLK;
  SDCD2.buf = __nocache_sd2_buf;
  SDCD2.resp = __nocache_sd2_wbuf;
  SDCD2.transfer_blocks = 0U;
#endif
}

msg_t sdc_lld_start(hal_sdc_driver_c *sdcp) {
  const hal_sdc_config_t *config;

  config = (const hal_sdc_config_t *)sdcp->config;
  if (config == NULL) {
    config = sdc_lld_selcfg(sdcp, 0U);
    if (config == NULL) {
      config = &sdc_default_cfg;
    }
    sdcp->config = config;
  }

  {
#if STM32_SDC_USE_SDMMC1
    if (&SDCD1 == sdcp) {
      rccEnableSDMMC1(true);
    }
#endif
#if STM32_SDC_USE_SDMMC2
    if (&SDCD2 == sdcp) {
      rccEnableSDMMC2(true);
    }
#endif
  }

  sdcp->sdmmc->IDMACTRL = 0U;
  sdcp->sdmmc->DCTRL    = 0U;
  sdcp->sdmmc->POWER    = 0U;
  sdcp->sdmmc->CLKCR    = 0U;
  sdcp->sdmmc->DTIMER   = 0U;
  sdcp->sdmmc->ICR      = SDMMC_ICR_ALL_FLAGS;
  sdcp->transfer_blocks = 0U;

  return HAL_RET_SUCCESS;
}

void sdc_lld_stop(hal_sdc_driver_c *sdcp) {

  if (sdcp->state != HAL_DRV_STATE_STOP) {
    sdc_lld_end_data_path(sdcp);
    sdcp->sdmmc->POWER  = 0U;
    sdcp->sdmmc->CLKCR  = 0U;
    sdcp->sdmmc->DTIMER = 0U;
    sdcp->sdmmc->ICR    = SDMMC_ICR_ALL_FLAGS;
    sdcp->transfer_blocks = 0U;

#if STM32_SDC_USE_SDMMC1
    if (&SDCD1 == sdcp) {
      rccResetSDMMC1();
      rccDisableSDMMC1();
    }
#endif
#if STM32_SDC_USE_SDMMC2
    if (&SDCD2 == sdcp) {
      rccResetSDMMC2();
      rccDisableSDMMC2();
    }
#endif
  }
}

const hal_sdc_config_t *sdc_lld_setcfg(hal_sdc_driver_c *sdcp,
                                       const hal_sdc_config_t *config) {
  (void)sdcp;

  if (config == NULL) {
    return sdc_lld_selcfg(sdcp, 0U);
  }

  return config;
}

const hal_sdc_config_t *sdc_lld_selcfg(hal_sdc_driver_c *sdcp,
                                       unsigned cfgnum) {
  (void)sdcp;

#if SDC_USE_CONFIGURATIONS == TRUE
  extern const sdc_configurations_t sdc_configurations;

  if (cfgnum < sdc_configurations.cfgsnum) {
    return &sdc_configurations.cfgs[cfgnum];
  }
#else
  (void)cfgnum;
#endif

  return NULL;
}

void sdc_lld_set_callback(hal_sdc_driver_c *sdcp, drv_cb_t cb) {
  (void)sdcp;
  (void)cb;
}

void sdc_lld_start_clk(hal_sdc_driver_c *sdcp) {

  /* A data path left active by a busy timeout ignores the clock setting and
     the next transfer. All the settings are written again after the reset.*/
  if ((sdcp->sdmmc->STA & SDMMC_STA_DPSMACT) != 0U) {
    /* On some devices both units share a reset register.*/
    chSysLock();
#if STM32_SDC_USE_SDMMC1
    if (&SDCD1 == sdcp) {
      rccResetSDMMC1();
    }
#endif
#if STM32_SDC_USE_SDMMC2
    if (&SDCD2 == sdcp) {
      rccResetSDMMC2();
    }
#endif
    chSysUnlock();
  }

  /* The error flags of a busy timeout are not cleared by the commands, the
     first command with a long response would fail because of them.*/
  sdcp->sdmmc->ICR = SDMMC_ICR_ALL_FLAGS;

  sdcp->sdmmc->CLKCR  = sdc_lld_clkdiv(sdcp, 400000U);
  sdcp->sdmmc->POWER |= SDMMC_POWER_PWRCTRL_0 | SDMMC_POWER_PWRCTRL_1;

  /* The limit for the busy time after a command, it must be written before
     the command and it depends on the bus clock.*/
  sdcp->sdmmc->DTIMER = sdc_lld_get_timeout(sdcp,
                                            STM32_SDC_SDMMC_WRITE_TIMEOUT);
  chThdSleep(TIME_MS2I(STM32_SDC_SDMMC_CLOCK_DELAY));
}

void sdc_lld_set_data_clk(hal_sdc_driver_c *sdcp, sdcbusclk_t clk) {

  if (clk == SDC_CLK_50MHz) {
    sdcp->sdmmc->CLKCR = (sdcp->sdmmc->CLKCR & ~(SDMMC_CLKCR_PWRSAV_Msk |
                                                 SDMMC_CLKCR_CLKDIV_Msk)) |
#if STM32_SDC_SDMMC_PWRSAV
                         sdc_lld_clkdiv(sdcp, 50000000U) | SDMMC_CLKCR_PWRSAV;
#else
                         sdc_lld_clkdiv(sdcp, 50000000U);
#endif
  }
  else {
    sdcp->sdmmc->CLKCR = (sdcp->sdmmc->CLKCR & ~(SDMMC_CLKCR_PWRSAV_Msk |
                                                 SDMMC_CLKCR_CLKDIV_Msk)) |
#if STM32_SDC_SDMMC_PWRSAV
                         sdc_lld_clkdiv(sdcp, 25000000U) | SDMMC_CLKCR_PWRSAV;
#else
                         sdc_lld_clkdiv(sdcp, 25000000U);
#endif
  }

  /* The limit for the busy time after a command, it must be written before
     the command and it depends on the bus clock.*/
  sdcp->sdmmc->DTIMER = sdc_lld_get_timeout(sdcp,
                                            STM32_SDC_SDMMC_WRITE_TIMEOUT);
}

void sdc_lld_stop_clk(hal_sdc_driver_c *sdcp) {
  sdcp->sdmmc->CLKCR = 0U;
  sdcp->sdmmc->POWER = 0U;
}

void sdc_lld_set_bus_mode(hal_sdc_driver_c *sdcp, sdcbusmode_t mode) {
  uint32_t clk = sdcp->sdmmc->CLKCR & ~SDMMC_CLKCR_WIDBUS;

  switch (mode) {
  case SDC_MODE_1BIT:
    sdcp->sdmmc->CLKCR = clk;
    break;
  case SDC_MODE_4BIT:
    sdcp->sdmmc->CLKCR = clk | SDMMC_CLKCR_WIDBUS_0;
    break;
  case SDC_MODE_8BIT:
    sdcp->sdmmc->CLKCR = clk | SDMMC_CLKCR_WIDBUS_1;
    break;
  default:
    break;
  }
}

void sdc_lld_send_cmd_none(hal_sdc_driver_c *sdcp, uint8_t cmd, uint32_t arg) {

  sdcp->sdmmc->ARG = arg;
  sdcp->sdmmc->CMD = (uint32_t)cmd | SDMMC_CMD_CPSMEN;
  while ((sdcp->sdmmc->STA & SDMMC_STA_CMDSENT) == 0U) {
  }
  sdcp->sdmmc->ICR = SDMMC_ICR_CMDSENTC;
}

bool sdc_lld_send_cmd_short(hal_sdc_driver_c *sdcp, uint8_t cmd,
                            uint32_t arg, uint32_t *resp) {
  uint32_t sta;

  sdcp->sdmmc->ARG = arg;
  sdcp->sdmmc->CMD = (uint32_t)cmd | SDMMC_CMD_WAITRESP_0 | SDMMC_CMD_CPSMEN;
  while (((sta = sdcp->sdmmc->STA) & (SDMMC_STA_CMDREND | SDMMC_STA_CTIMEOUT |
                                      SDMMC_STA_CCRCFAIL)) == 0U) {
  }
  sdcp->sdmmc->ICR = sta & (SDMMC_STA_CMDREND | SDMMC_STA_CTIMEOUT |
                            SDMMC_STA_CCRCFAIL);
  if ((sta & SDMMC_STA_CTIMEOUT) != 0U) {
    sdc_lld_collect_errors(sdcp, sta);
    return HAL_FAILED;
  }
  *resp = sdcp->sdmmc->RESP1;
  return HAL_SUCCESS;
}

bool sdc_lld_send_cmd_short_crc(hal_sdc_driver_c *sdcp, uint8_t cmd,
                                uint32_t arg, uint32_t *resp) {
  uint32_t cmdr = (uint32_t)cmd | SDMMC_CMD_WAITRESP_0 | SDMMC_CMD_CPSMEN;
  uint32_t sta;

  /* The stop command also aborts the data path, if it is still active.*/
  if (cmd == MMCSD_CMD_STOP_TRANSMISSION) {
    cmdr |= SDMMC_CMD_CMDSTOP;
  }

  sdcp->sdmmc->ARG = arg;
  sdcp->sdmmc->CMD = cmdr;
  while (((sta = sdcp->sdmmc->STA) & (SDMMC_STA_CMDREND | SDMMC_STA_CTIMEOUT |
                                      SDMMC_STA_CCRCFAIL)) == 0U) {
  }
  sdcp->sdmmc->ICR = sta & (SDMMC_STA_CMDREND | SDMMC_STA_CTIMEOUT |
                            SDMMC_STA_CCRCFAIL);
  if ((sta & (SDMMC_STA_CTIMEOUT | SDMMC_STA_CCRCFAIL)) != 0U) {
    sdc_lld_collect_errors(sdcp, sta);
    return HAL_FAILED;
  }
  *resp = sdcp->sdmmc->RESP1;
  return HAL_SUCCESS;
}

bool sdc_lld_send_cmd_long_crc(hal_sdc_driver_c *sdcp, uint8_t cmd,
                               uint32_t arg, uint32_t *resp) {
  uint32_t sta;

  sdcp->sdmmc->ARG = arg;
  sdcp->sdmmc->CMD = (uint32_t)cmd | SDMMC_CMD_WAITRESP_0 |
                                    SDMMC_CMD_WAITRESP_1 |
                                    SDMMC_CMD_CPSMEN;
  while (((sta = sdcp->sdmmc->STA) & (SDMMC_STA_CMDREND | SDMMC_STA_CTIMEOUT |
                                      SDMMC_STA_CCRCFAIL)) == 0U) {
  }
  sdcp->sdmmc->ICR = sta & (SDMMC_STA_CMDREND | SDMMC_STA_CTIMEOUT |
                            SDMMC_STA_CCRCFAIL);
  if ((sta & SDMMC_STA_ERROR_MASK) != 0U) {
    sdc_lld_collect_errors(sdcp, sta);
    return HAL_FAILED;
  }
  *resp++ = sdcp->sdmmc->RESP4;
  *resp++ = sdcp->sdmmc->RESP3;
  *resp++ = sdcp->sdmmc->RESP2;
  *resp   = sdcp->sdmmc->RESP1;
  return HAL_SUCCESS;
}

bool sdc_lld_read_special(hal_sdc_driver_c *sdcp, uint8_t *buf, size_t bytes,
                          uint8_t cmd, uint32_t arg) {

  if (sdc_lld_prepare_read_bytes(sdcp, buf, bytes)) {
    goto error;
  }

  if (sdc_lld_send_cmd_short_crc(sdcp, cmd, arg, sdcp->resp) ||
      MMCSD_R1_ERROR(sdcp->resp[0])) {
    goto error;
  }

  if (sdc_lld_wait_transaction_end_poll(sdcp, 1U, sdcp->resp)) {
    goto error;
  }

  return HAL_SUCCESS;

error:
  sdc_lld_error_cleanup(sdcp, 1U, sdcp->resp);
  return HAL_FAILED;
}

msg_t sdc_lld_start_read(hal_sdc_driver_c *sdcp, uint32_t startblk,
                         uint8_t *buf, uint32_t blocks) {
  return sdc_lld_start_transfer(sdcp, startblk, buf, blocks, true);
}

msg_t sdc_lld_start_write(hal_sdc_driver_c *sdcp, uint32_t startblk,
                          const uint8_t *buf, uint32_t blocks) {
  return sdc_lld_start_transfer(sdcp, startblk, buf, blocks, false);
}

msg_t sdc_lld_stop_transfer(hal_sdc_driver_c *sdcp) {
  uint32_t blocks = sdcp->transfer_blocks;

  sdc_lld_end_data_path(sdcp);
  sdcp->sdmmc->ICR = SDMMC_ICR_ALL_FLAGS;
  sdc_lld_abort_transfer(sdcp, blocks, sdcp->resp);
  sdcp->transfer_blocks = 0U;

  return HAL_RET_SUCCESS;
}

bool sdc_lld_sync(hal_sdc_driver_c *sdcp) {
  (void)sdcp;
  return HAL_SUCCESS;
}

void sdc_lld_serve_interrupt(hal_sdc_driver_c *sdcp) {
  msg_t msg;

  chSysLockFromISR();
  if ((sdcp->state == SDC_READING) || (sdcp->state == SDC_WRITING)) {
    msg = sdc_lld_finish_transfer(sdcp);
    if (msg == HAL_RET_SUCCESS) {
      _sdc_isr_complete_code_i(sdcp);
    }
    else {
      _sdc_isr_error_code_i(sdcp);
    }
  }
  else {
    /* No transfer running, for example while stopping: the sources are
       disabled and the flags are left to the polled operations.*/
    sdcp->sdmmc->MASK = 0U;
  }
  chSysUnlockFromISR();
}

#endif /* HAL_USE_SDC */

/** @} */
