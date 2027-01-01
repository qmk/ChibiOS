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
 * @file    PSRAMv1/ch32_psram.c
 * @brief   PSRAM controller driver code.
 *
 * @addtogroup HAL
 * @{
 */

#include "hal.h"

#if (CH32_PSRAM_ENABLED == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/* CTLR register.*/
#define PSRAM_CTLR_CAPCFG_32M               (1U << 8)
#define PSRAM_CTLR_CAPCFG_64M               (3U << 8)
#define PSRAM_CTLR_EXIT_LPMD                (1U << 16)

/* TIMING register.*/
#define PSRAM_TIMING_TRC(n)                 ((uint32_t)(n) << 0)
#define PSRAM_TIMING_TCPH(n)                ((uint32_t)(n) << 16)
#define PSRAM_TIMING_TXLPD(n)               ((uint32_t)(n) << 24)

/* ADDR register, it starts the accesses to the registers of the memory.*/
#define PSRAM_ADDR_BUSY                     (1U << 0)
#define PSRAM_ADDR_MW                       (1U << 1)
#define PSRAM_ADDR_CMD(n)                   ((uint32_t)(n) << 8)
#define PSRAM_ADDR_MR(n)                    ((uint32_t)(n) << 16)

/* Register write command, the reset value of the field in CMD1_CFG.*/
#define PSRAM_CMD_MREGW                     0xC0U

/* LATENCY register.*/
#define PSRAM_LATENCY_READ(n)               ((uint32_t)(n) << 0)
#define PSRAM_LATENCY_WRITE(n)              ((uint32_t)(n) << 8)

/* Latency fields of the registers of the memory. The other fields are left
   at zero: variable read latency, full array refresh.*/
#define PSRAM_MR0_READ_LATENCY(n)           ((uint32_t)(n) << 2)
#define PSRAM_MR4_WRITE_LATENCY(n)          ((uint32_t)(n) << 5)

/* Latency in clock cycles and its codes in the registers of the memory.*/
#if CH32_PSRAMCLK <= 133000000U
#define PSRAM_LATENCY_CYCLES                5U
#define PSRAM_MR0_CODE                      2U
#define PSRAM_MR4_CODE                      2U
#elif CH32_PSRAMCLK <= 166000000U
#define PSRAM_LATENCY_CYCLES                6U
#define PSRAM_MR0_CODE                      3U
#define PSRAM_MR4_CODE                      6U
#elif CH32_PSRAMCLK <= 200000000U
#define PSRAM_LATENCY_CYCLES                7U
#define PSRAM_MR0_CODE                      4U
#define PSRAM_MR4_CODE                      1U
#elif CH32_PSRAMCLK <= 225000000U
#define PSRAM_LATENCY_CYCLES                8U
#define PSRAM_MR0_CODE                      5U
#define PSRAM_MR4_CODE                      5U
#elif CH32_PSRAMCLK <= 250000000U
#define PSRAM_LATENCY_CYCLES                9U
#define PSRAM_MR0_CODE                      6U
#define PSRAM_MR4_CODE                      3U
#else
#define PSRAM_LATENCY_CYCLES                11U
#define PSRAM_MR0_CODE                      7U
#define PSRAM_MR4_CODE                      7U
#endif

/* Longest time with the chip enable low, 4us in clock cycles. The memory
   refreshes itself while it is high.*/
#define PSRAM_CECFG_CELPW                   ((CH32_PSRAMCLK / 1000000U) * 4U)

/* Capacity.*/
#if CH32_PSRAM_SIZE == (4U * 1024U * 1024U)
#define PSRAM_CTLR_CAPCFG                   PSRAM_CTLR_CAPCFG_32M
#elif CH32_PSRAM_SIZE == (8U * 1024U * 1024U)
#define PSRAM_CTLR_CAPCFG                   PSRAM_CTLR_CAPCFG_64M
#else
#error "invalid CH32_PSRAM_SIZE in registry"
#endif

/* Time given to the memory after its supply and its clock, and longest
   time of an access to its registers, both in microseconds.*/
#define PSRAM_STARTUP_TIME                  1000U
#define PSRAM_COMMAND_TIME                  1000U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   PSRAM controller registers, not in the device header.
 */
typedef struct {
  volatile uint32_t     CTLR;
  volatile uint32_t     TIMING;
  volatile uint32_t     DATA;
  volatile uint32_t     ADDR;
  volatile uint32_t     CMD0_CFG;
  volatile uint32_t     CMD1_CFG;
  volatile uint32_t     DMACR;
  volatile uint32_t     DATA_NUM;
  volatile uint32_t     DMA_MEM_ADDR;
  volatile uint32_t     DMA_PSRAM_ADDR;
  volatile uint32_t     ISR;
  volatile uint32_t     IER;
  volatile uint32_t     STATUS;
  volatile uint32_t     CECFG;
  volatile uint32_t     LATENCY;
} ch32_psram_t;

#define PSRAM                   ((ch32_psram_t *)CH32_PSRAM_BASE)

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Writes a register of the memory.
 *
 * @param[in] mr        register number
 * @param[in] value     register value
 * @return              The operation result.
 * @retval false        if the register has been written.
 * @retval true         if a timeout occurred.
 */
static bool psram_write_register(uint32_t mr, uint32_t value) {

  if (halRegWaitAllClear32X(&PSRAM->ADDR, PSRAM_ADDR_BUSY,
                            PSRAM_COMMAND_TIME, NULL)) {
    return true;
  }

  PSRAM->DATA  = value;
  PSRAM->ADDR  = PSRAM_ADDR_MR(mr) | PSRAM_ADDR_CMD(PSRAM_CMD_MREGW) |
                 PSRAM_ADDR_MW;
  PSRAM->ADDR |= PSRAM_ADDR_BUSY;

  return halRegWaitAllClear32X(&PSRAM->ADDR, PSRAM_ADDR_BUSY,
                               PSRAM_COMMAND_TIME, NULL);
}

/**
 * @brief   Checks that the memory answers over its whole size.
 * @details The first and the last word are written with different values
 *          and read back, their contents are preserved.
 *
 * @return              The operation result.
 * @retval false        if the memory holds what is written.
 * @retval true         if it does not.
 */
static bool psram_check(void) {
  volatile uint32_t *first = (volatile uint32_t *)CH32_PSRAM_MEMORY_BASE;
  volatile uint32_t *last  = first + (CH32_PSRAM_SIZE / 4U) - 1U;
  uint32_t saved_first, saved_last;
  bool failed;

  saved_first = *first;
  saved_last  = *last;
  *first = 0x5AA5C33CU;
  *last  = 0xA55A3CC3U;
  failed = (bool)((*first != 0x5AA5C33CU) || (*last != 0xA55A3CC3U));
  *first = saved_first;
  *last  = saved_last;

  return failed;
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Starts the PSRAM.
 * @note    Called by @p ch32_clock_init() with the final clocks, before the
 *          data segments are initialized: no variables are used here.
 *
 * @return              The operation result.
 * @retval false        if the memory is usable.
 * @retval true         if the controller did not complete a command or the
 *                      memory does not hold what is written.
 *
 * @special
 */
bool ch32_psram_start(void) {
  halcnt_t start;

  /* Supply of the memory, it is on after a reset.*/
  rccEnablePWR(true);
  PWR->CTLR |= PWR_CTLR_LDO18_EN;
#if CH32_PSRAM_VDD18_BOOST == TRUE
  EXTEND->CTR |= EXTEND_CTR_LDO18_ADJ;
#else
  EXTEND->CTR &= ~EXTEND_CTR_LDO18_ADJ;
#endif

  rccEnablePSRAM(true);
  rccResetPSRAM();

  /* The recovery times are the reset values, long enough at 300MHz. The
     exit from low power has no effect if the memory is not in it.*/
  PSRAM->CTLR    = PSRAM_CTLR_CAPCFG | PSRAM_CTLR_EXIT_LPMD;
  PSRAM->TIMING  = PSRAM_TIMING_TRC(20) | PSRAM_TIMING_TCPH(12) |
                   PSRAM_TIMING_TXLPD(7);
  PSRAM->CECFG   = PSRAM_CECFG_CELPW;
  PSRAM->LATENCY = PSRAM_LATENCY_READ(PSRAM_LATENCY_CYCLES) |
                   PSRAM_LATENCY_WRITE(PSRAM_LATENCY_CYCLES);

  start = halSftGetCounterX();
  halSftDelayFromX(start, (halcnt_t)((CH32_HCLK / 1000000U) *
                                     PSRAM_STARTUP_TIME));

  if (psram_write_register(4U, PSRAM_MR4_WRITE_LATENCY(PSRAM_MR4_CODE)) ||
      psram_write_register(0U, PSRAM_MR0_READ_LATENCY(PSRAM_MR0_CODE))) {
    return true;
  }

  return psram_check();
}

#endif /* CH32_PSRAM_ENABLED == TRUE */

/** @} */
