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
 * @file    I2Cv1/hal_i2c_lld.c
 * @brief   WCH I2C subsystem low level driver source.
 * @note    The driver supports the master mode. The address phase is handled
 *          by the event interrupt, the data phase by the DMA.
 *
 * @addtogroup HAL_I2C
 * @{
 */

#include "hal.h"

#if HAL_USE_I2C || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#define DMAMODE_COMMON                                                      \
  (CH32_DMA_CR_PSIZE_BYTE | CH32_DMA_CR_MSIZE_BYTE |                        \
   CH32_DMA_CR_MINC       |                                                 \
   CH32_DMA_CR_TEIE       | CH32_DMA_CR_TCIE)

/* All the error flags, they are cleared by writing zero. The SMBus mode is
   not used but its flags are handled too, they share the interrupt.*/
#if CH32_I2C_HAS_SMBUS == TRUE
#define I2C_STAR1_SMBUS_ERRORS              (I2C_STAR1_TIMEOUT |            \
                                             I2C_STAR1_SMBALERT)
#else
#define I2C_STAR1_SMBUS_ERRORS              0U
#endif
#define I2C_STAR1_ERRORS                                                    \
  (I2C_STAR1_BERR | I2C_STAR1_ARLO   | I2C_STAR1_AF |                       \
   I2C_STAR1_OVR  | I2C_STAR1_PECERR | I2C_STAR1_SMBUS_ERRORS)

/* The FREQ field has 6 bits and accepts 4..60MHz. With a faster bus clock
   60 is written, it is what the vendor library does.*/
#define I2C_FREQ_MAX                        60U

/* Limits of the SCL frequency.*/
#define I2C_STANDARD_SPEED                  100000U
#define I2C_FAST_SPEED                      400000U

/* Lowest divider value accepted in standard mode.*/
#define I2C_STANDARD_CCR_MIN                4U

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/** @brief I2C1 driver identifier.*/
#if CH32_I2C_USE_I2C1 || defined(__DOXYGEN__)
hal_i2c_driver_c I2CD1;
#endif

/** @brief I2C2 driver identifier.*/
#if CH32_I2C_USE_I2C2 || defined(__DOXYGEN__)
hal_i2c_driver_c I2CD2;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

#if (I2C_USE_CONFIGURATIONS != TRUE) || defined(__DOXYGEN__)
/**
 * @brief   Driver default configuration, 100kHz and 7 bits addresses.
 */
static const hal_i2c_config_t i2c_default_config = {
  .clock_speed  = I2C_STANDARD_SPEED,
  .flags        = 0U
};
#endif

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Calculates the value of the CKCFGR register.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @param[in] config    pointer to the @p hal_i2c_config_t structure
 * @param[out] ckcfgrp  pointer to the register value
 * @return              The operation status.
 * @retval false        if the frequency can be generated.
 * @retval true         if the frequency is out of range.
 */
static bool i2c_lld_get_clock(hal_i2c_driver_c *i2cp,
                              const hal_i2c_config_t *config,
                              uint32_t *ckcfgrp) {
  uint32_t mode, ratio, ccr;

  if ((config->clock_speed == 0U) || (config->clock_speed > I2C_FAST_SPEED)) {
    return true;
  }

  /* Clock cycles in a SCL period for each unit of CCR.*/
  if (config->clock_speed <= I2C_STANDARD_SPEED) {
    mode  = 0U;
    ratio = 2U;
  }
  else if ((config->flags & CH32_I2C_FLAGS_DUTY_16_9) != 0U) {
    mode  = I2C_CKCFGR_F_S | I2C_CKCFGR_DUTY;
    ratio = 25U;
  }
  else {
    mode  = I2C_CKCFGR_F_S;
    ratio = 3U;
  }

  /* Rounded up, SCL is never faster than requested.*/
  ratio *= config->clock_speed;
  ccr    = (i2cp->clock + ratio - 1U) / ratio;
  if ((mode == 0U) && (ccr < I2C_STANDARD_CCR_MIN)) {
    ccr = I2C_STANDARD_CCR_MIN;
  }
  if (ccr > I2C_CKCFGR_CCR_Msk) {
    return true;
  }
  *ckcfgrp = mode | ccr;

  return false;
}

/**
 * @brief   Resets and configures the peripheral.
 * @note    An ongoing transfer is aborted and the lines are released.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @param[in] ckcfgr    value of the CKCFGR register
 */
static void i2c_lld_configure(hal_i2c_driver_c *i2cp, uint32_t ckcfgr) {
  I2C_TypeDef *dp = i2cp->i2c;
  uint32_t freq;

  freq = i2cp->clock / 1000000U;
  if (freq > I2C_FREQ_MAX) {
    freq = I2C_FREQ_MAX;
  }

  dp->CTLR1  = I2C_CTLR1_SWRST;
  dp->CTLR1  = 0U;

  /* The timings are written while PE is zero. The rise time is counted in
     cycles of the value in FREQ, above 60MHz it covers less than the limits
     below, as in the vendor library.*/
  dp->CTLR2  = freq | I2C_CTLR2_DMAEN | I2C_CTLR2_ITERREN;
  dp->CKCFGR = ckcfgr;
#if CH32_I2C_HAS_RTR == TRUE
  /* The maximum rise time is 1000ns in standard mode and 300ns in fast
     mode.*/
  if ((ckcfgr & I2C_CKCFGR_F_S) == 0U) {
    dp->RTR  = freq + 1U;
  }
  else {
    dp->RTR  = ((freq * 300U) / 1000U) + 1U;
  }
#endif
  dp->CTLR1  = I2C_CTLR1_PE;
}

/**
 * @brief   Waits for the end of a STOP condition.
 * @note    The end of a transfer is signaled when its STOP is requested, a
 *          reset of the peripheral before the STOP is on the bus would cut it
 *          off and leave the slave addressed. The wait is limited to four SCL
 *          periods, a slave can hold SCL low.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 */
static void i2c_lld_wait_stop(hal_i2c_driver_c *i2cp) {
  const hal_i2c_config_t *config = (const hal_i2c_config_t *)i2cp->config;

  (void)halRegWaitAllClear32X(&i2cp->i2c->CTLR1, I2C_CTLR1_STOP,
                              (4000000U / config->clock_speed) + 1U, NULL);
}

/**
 * @brief   Requests a STOP condition.
 * @note    The ACK is turned off too, the peripheral goes back to the slave
 *          mode and must not answer to an address.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 */
static void i2c_lld_request_stop(hal_i2c_driver_c *i2cp) {

  i2cp->i2c->CTLR1 = (i2cp->i2c->CTLR1 & ~I2C_CTLR1_ACK) | I2C_CTLR1_STOP;
}

/**
 * @brief   Stops the DMA streams.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 */
static void i2c_lld_dma_disable(hal_i2c_driver_c *i2cp) {

  dmaStreamDisable(i2cp->dmatx);
  dmaStreamDisable(i2cp->dmarx);
}

/**
 * @brief   Checks for a free bus.
 * @note    The function is called from a critical section, a busy bus is
 *          reported and not waited for.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @return              The bus state.
 * @retval false        if the bus is free.
 * @retval true         if the bus is busy or if the STOP of the previous
 *                      transfer is still pending.
 */
static bool i2c_lld_is_busy(hal_i2c_driver_c *i2cp) {
  I2C_TypeDef *dp = i2cp->i2c;

  return (bool)(((dp->CTLR1 & I2C_CTLR1_STOP) != 0U) ||
                ((dp->STAR2 & I2C_STAR2_BUSY) != 0U));
}

/**
 * @brief   Common start of a transfer.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @param[in] addr      slave device address
 * @param[out] rxbuf    pointer to the receive buffer
 * @param[in] rxbytes   number of bytes to be received
 */
static void i2c_lld_start_transfer(hal_i2c_driver_c *i2cp, i2caddr_t addr,
                                   uint8_t *rxbuf, size_t rxbytes) {
  I2C_TypeDef *dp = i2cp->i2c;

  i2cp->addr      = addr;
  i2cp->restarted = false;
  i2cp->rxbytes   = rxbytes;
  i2cp->errors    = I2C_NO_ERROR;

  /* RX DMA setup, the stream is enabled after the address phase.*/
  dmaStreamSetMode(i2cp->dmarx, i2cp->rxdmamode);
  dmaStreamSetMemory0(i2cp->dmarx, rxbuf);
  dmaStreamSetTransactionSize(i2cp->dmarx, rxbytes);

  /* Starts the operation, the rest is done by the interrupt handlers.*/
  dp->STAR1  = 0U;
  dp->CTLR2 |= I2C_CTLR2_ITEVTEN;
  dp->CTLR1 |= I2C_CTLR1_START | I2C_CTLR1_ACK;
}

/**
 * @brief   Ends a transfer after a DMA error.
 * @note    It is reached only if @p CH32_I2C_DMA_ERROR_HOOK() returns. The
 *          transfer is not complete, it is reported as failed.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 */
static void i2c_lld_dma_failed(hal_i2c_driver_c *i2cp) {

  i2c_lld_dma_disable(i2cp);
  i2c_lld_configure(i2cp, i2cp->i2c->CKCFGR);
  i2cp->errors |= I2C_OVERRUN;
  __i2c_error_isr(i2cp);
}

/**
 * @brief   Shared end-of-rx service routine.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @param[in] flags     pre-shifted content of the INTFR register
 */
static void i2c_lld_serve_rx_end_irq(hal_i2c_driver_c *i2cp, uint32_t flags) {

  /* The driver is being stopped, the transfer has been aborted.*/
  if (i2cp->state != I2C_ACTIVE_RX) {
    dmaStreamDisable(i2cp->dmarx);
    return;
  }

  /* DMA errors handling.*/
  if ((flags & CH32_DMA_ISR_TEIF) != 0U) {
    CH32_I2C_DMA_ERROR_HOOK(i2cp);
    i2c_lld_dma_failed(i2cp);
    return;
  }

  dmaStreamDisable(i2cp->dmarx);

  /* The NACK of the last byte has been generated by the LAST bit, the STOP
     follows it.*/
  i2cp->i2c->CTLR2 &= ~I2C_CTLR2_LAST;
  i2c_lld_request_stop(i2cp);

  __i2c_complete_isr(i2cp);
}

/**
 * @brief   Shared end-of-tx service routine.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @param[in] flags     pre-shifted content of the INTFR register
 */
static void i2c_lld_serve_tx_end_irq(hal_i2c_driver_c *i2cp, uint32_t flags) {

  /* The driver is being stopped, the transfer has been aborted.*/
  if (i2cp->state != HAL_DRV_STATE_ACTIVE) {
    dmaStreamDisable(i2cp->dmatx);
    return;
  }

  /* DMA errors handling.*/
  if ((flags & CH32_DMA_ISR_TEIF) != 0U) {
    CH32_I2C_DMA_ERROR_HOOK(i2cp);
    i2c_lld_dma_failed(i2cp);
    return;
  }

  dmaStreamDisable(i2cp->dmatx);

  /* The last byte is still in the shift register, the BTF event signals the
     end of the transmission.*/
  i2cp->i2c->CTLR2 |= I2C_CTLR2_ITEVTEN;
}

/**
 * @brief   DMA streams allocation.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @param[in] rxstream  stream to be allocated for RX
 * @param[in] txstream  stream to be allocated for TX
 * @param[in] priority  streams IRQ priority
 * @return              The operation status.
 */
static msg_t i2c_lld_get_dma(hal_i2c_driver_c *i2cp, uint32_t rxstream,
                             uint32_t txstream, uint32_t priority) {

  i2cp->dmarx = dmaStreamAlloc(rxstream, priority,
                               (ch32_dmaisr_t)i2c_lld_serve_rx_end_irq,
                               (void *)i2cp);
  if (i2cp->dmarx == NULL) {
    return HAL_RET_NO_RESOURCE;
  }

  i2cp->dmatx = dmaStreamAlloc(txstream, priority,
                               (ch32_dmaisr_t)i2c_lld_serve_tx_end_irq,
                               (void *)i2cp);
  if (i2cp->dmatx == NULL) {
    dmaStreamFree(i2cp->dmarx);
    i2cp->dmarx = NULL;
    return HAL_RET_NO_RESOURCE;
  }

  return HAL_RET_SUCCESS;
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level I2C driver initialization.
 *
 * @notapi
 */
void i2c_lld_init(void) {

#if CH32_I2C_USE_I2C1
  i2cObjectInit(&I2CD1);
  I2CD1.i2c       = (I2C_TypeDef *)CH32_I2C1_BASE;
  I2CD1.clock     = CH32_I2C1_CLOCK;
  I2CD1.dmarx     = NULL;
  I2CD1.dmatx     = NULL;
  I2CD1.rxdmamode = CH32_DMA_CR_PL(CH32_I2C_I2C1_DMA_PRIORITY) |
                    CH32_DMA_CR_DIR_P2M | DMAMODE_COMMON;
  I2CD1.txdmamode = CH32_DMA_CR_PL(CH32_I2C_I2C1_DMA_PRIORITY) |
                    CH32_DMA_CR_DIR_M2P | DMAMODE_COMMON;
#endif

#if CH32_I2C_USE_I2C2
  i2cObjectInit(&I2CD2);
  I2CD2.i2c       = (I2C_TypeDef *)CH32_I2C2_BASE;
  I2CD2.clock     = CH32_I2C2_CLOCK;
  I2CD2.dmarx     = NULL;
  I2CD2.dmatx     = NULL;
  I2CD2.rxdmamode = CH32_DMA_CR_PL(CH32_I2C_I2C2_DMA_PRIORITY) |
                    CH32_DMA_CR_DIR_P2M | DMAMODE_COMMON;
  I2CD2.txdmamode = CH32_DMA_CR_PL(CH32_I2C_I2C2_DMA_PRIORITY) |
                    CH32_DMA_CR_DIR_M2P | DMAMODE_COMMON;
#endif
}

/**
 * @brief   Configures and activates the I2C peripheral.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t i2c_lld_start(hal_i2c_driver_c *i2cp) {
  const hal_i2c_config_t *config = (const hal_i2c_config_t *)i2cp->config;
  uint32_t ckcfgr;
  msg_t msg;

  /* The peripheral has no clock yet, the configuration is only selected and
     verified here.*/
  if (config == NULL) {
    config = i2c_lld_selcfg(i2cp, 0U);
  }
  if ((config == NULL) || i2c_lld_get_clock(i2cp, config, &ckcfgr)) {
    return HAL_RET_CONFIG_ERROR;
  }

  if (false) {
  }

#if CH32_I2C_USE_I2C1
  else if (&I2CD1 == i2cp) {
    msg = i2c_lld_get_dma(i2cp,
                          CH32_I2C1_RX_DMA_STREAM,
                          CH32_I2C1_TX_DMA_STREAM,
                          CH32_IRQ_I2C1_PRIORITY);
    if (msg != HAL_RET_SUCCESS) {
      return msg;
    }
    rccEnableI2C1(true);
    rccResetI2C1();
  }
#endif

#if CH32_I2C_USE_I2C2
  else if (&I2CD2 == i2cp) {
    msg = i2c_lld_get_dma(i2cp,
                          CH32_I2C2_RX_DMA_STREAM,
                          CH32_I2C2_TX_DMA_STREAM,
                          CH32_IRQ_I2C2_PRIORITY);
    if (msg != HAL_RET_SUCCESS) {
      return msg;
    }
    rccEnableI2C2(true);
    rccResetI2C2();
  }
#endif

  else {
    chDbgAssert(false, "invalid I2C instance");
    return HAL_RET_CONFIG_ERROR;
  }

  /* I2C registers pointed by the DMA.*/
  dmaStreamSetPeripheral(i2cp->dmarx, &i2cp->i2c->DATAR);
  dmaStreamSetPeripheral(i2cp->dmatx, &i2cp->i2c->DATAR);

  i2c_lld_configure(i2cp, ckcfgr);
  i2cp->config = config;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Deactivates the I2C peripheral.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 *
 * @notapi
 */
void i2c_lld_stop(hal_i2c_driver_c *i2cp) {

  /* I2C disable, an ongoing transfer is aborted. The STOP of a completed
     transfer can still be pending.*/
  i2c_lld_dma_disable(i2cp);
  i2c_lld_wait_stop(i2cp);
  i2cp->i2c->CTLR1 = I2C_CTLR1_SWRST;
  i2cp->i2c->CTLR1 = 0U;
  i2cp->i2c->CTLR2 = 0U;

  dmaStreamFree(i2cp->dmatx);
  dmaStreamFree(i2cp->dmarx);
  i2cp->dmatx = NULL;
  i2cp->dmarx = NULL;

  /* Clock shutdown.*/
  if (false) {
  }

#if CH32_I2C_USE_I2C1
  else if (&I2CD1 == i2cp) {
    rccDisableI2C1();
  }
#endif

#if CH32_I2C_USE_I2C2
  else if (&I2CD2 == i2cp) {
    rccDisableI2C2();
  }
#endif

  else {
    chDbgAssert(false, "invalid I2C instance");
  }
}

/**
 * @brief   I2C configuration.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @param[in] config    pointer to the @p hal_i2c_config_t structure
 * @return              A pointer to the current configuration structure.
 * @retval NULL         if the configuration is not valid.
 *
 * @notapi
 */
const hal_i2c_config_t *i2c_lld_setcfg(hal_i2c_driver_c *i2cp,
                                       const hal_i2c_config_t *config) {
  uint32_t ckcfgr;

  if (config == NULL) {
    return i2c_lld_selcfg(i2cp, 0U);
  }

  if (i2c_lld_get_clock(i2cp, config, &ckcfgr)) {
    return NULL;
  }

  /* When the driver is being started the peripheral has no clock yet, the
     configuration is applied by i2c_lld_start().*/
  if (i2cp->state == HAL_DRV_STATE_READY) {
    i2c_lld_wait_stop(i2cp);
    i2c_lld_configure(i2cp, ckcfgr);
  }

  return config;
}

/**
 * @brief   Selects one of the pre-defined I2C configurations.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @param[in] cfgnum    driver configuration number
 * @return              The configuration pointer.
 * @retval NULL         if the configuration is not valid.
 *
 * @notapi
 */
const hal_i2c_config_t *i2c_lld_selcfg(hal_i2c_driver_c *i2cp,
                                       unsigned cfgnum) {
#if I2C_USE_CONFIGURATIONS == TRUE
  extern const i2c_configurations_t i2c_configurations;

  if (cfgnum >= i2c_configurations.cfgsnum) {
    return NULL;
  }

  return i2c_lld_setcfg(i2cp, &i2c_configurations.cfgs[cfgnum]);
#else

  if (cfgnum > 0U) {
    return NULL;
  }

  return i2c_lld_setcfg(i2cp, &i2c_default_config);
#endif
}

/**
 * @brief   Changes the driver callback.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @param[in] cb        callback function
 *
 * @notapi
 */
void i2c_lld_set_callback(hal_i2c_driver_c *i2cp, drv_cb_t cb) {

  (void)i2cp;
  (void)cb;
}

/**
 * @brief   Starts a master transmit, optionally followed by a receive.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @param[in] addr      slave device address
 * @param[in] txbuf     pointer to the transmit buffer
 * @param[in] txbytes   number of bytes to be transmitted
 * @param[out] rxbuf    pointer to the receive buffer
 * @param[in] rxbytes   number of bytes to be received
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the operation has been started.
 * @retval HAL_RET_INV_ARG      if a size exceeds the DMA transfer limit.
 * @retval HAL_RET_HW_BUSY      if the bus is busy, no waiting is performed.
 *
 * @notapi
 */
msg_t i2c_lld_start_master_transmit(hal_i2c_driver_c *i2cp, i2caddr_t addr,
                                    const uint8_t *txbuf, size_t txbytes,
                                    uint8_t *rxbuf, size_t rxbytes) {

  if ((txbytes > CH32_DMA_MAX_TRANSFER) ||
      (rxbytes > CH32_DMA_MAX_TRANSFER)) {
    return HAL_RET_INV_ARG;
  }
  if (i2c_lld_is_busy(i2cp)) {
    return HAL_RET_HW_BUSY;
  }

  /* TX DMA setup, the stream is enabled after the address phase.*/
  dmaStreamSetMode(i2cp->dmatx, i2cp->txdmamode);
  dmaStreamSetMemory0(i2cp->dmatx, txbuf);
  dmaStreamSetTransactionSize(i2cp->dmatx, txbytes);

  i2c_lld_start_transfer(i2cp, addr, rxbuf, rxbytes);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Starts a master receive.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @param[in] addr      slave device address
 * @param[out] rxbuf    pointer to the receive buffer
 * @param[in] rxbytes   number of bytes to be received
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the operation has been started.
 * @retval HAL_RET_INV_ARG      if the size exceeds the DMA transfer limit.
 * @retval HAL_RET_HW_BUSY      if the bus is busy, no waiting is performed.
 *
 * @notapi
 */
msg_t i2c_lld_start_master_receive(hal_i2c_driver_c *i2cp, i2caddr_t addr,
                                   uint8_t *rxbuf, size_t rxbytes) {

  if (rxbytes > CH32_DMA_MAX_TRANSFER) {
    return HAL_RET_INV_ARG;
  }
  if (i2c_lld_is_busy(i2cp)) {
    return HAL_RET_HW_BUSY;
  }

  i2c_lld_start_transfer(i2cp, addr, rxbuf, rxbytes);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Aborts the ongoing transfer.
 * @note    A byte could be in progress and the slave could be stretching the
 *          clock, a STOP is not guaranteed to complete. The peripheral is
 *          reset, this releases the lines without a STOP. The next START
 *          condition resets the state of the slave.
 * @note    A slave interrupted in a read can keep SDA low. The bus is then
 *          busy until the application has clocked SCL by hand.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 * @return              The operation status.
 *
 * @notapi
 */
msg_t i2c_lld_stop_transfer(hal_i2c_driver_c *i2cp) {

  i2c_lld_dma_disable(i2cp);
  i2c_lld_configure(i2cp, i2cp->i2c->CKCFGR);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   I2C events interrupt handler.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 *
 * @notapi
 */
void i2c_lld_serve_event_interrupt(hal_i2c_driver_c *i2cp) {
  const hal_i2c_config_t *config = (const hal_i2c_config_t *)i2cp->config;
  I2C_TypeDef *dp = i2cp->i2c;
  uint32_t star1, addr;
  bool add10;

  /* Outside of a transfer the events are turned off. While the driver is
     being stopped nothing else would clear a pending event and the interrupt
     would be served forever.*/
  if ((i2cp->state != HAL_DRV_STATE_ACTIVE) &&
      (i2cp->state != I2C_ACTIVE_RX)) {
    dp->CTLR2 &= ~I2C_CTLR2_ITEVTEN;
    return;
  }

  star1 = dp->STAR1;
  addr  = (uint32_t)i2cp->addr;
  add10 = (bool)((config->flags & CH32_I2C_FLAGS_ADD10) != 0U);

  if ((star1 & I2C_STAR1_SB) != 0U) {
    /* START sent, writing the address clears the flag.*/
    uint32_t rd = 0U;

    if (i2cp->state == I2C_ACTIVE_RX) {
      rd = 1U;
    }
    if (!add10) {
      dp->DATAR = ((addr & 0x7FU) << 1) | rd;
    }
    else {
      /* The first phase of a 10 bits access is always a write. The read
         header is sent alone after a repeated START.*/
      if (!i2cp->restarted) {
        rd = 0U;
      }
      dp->DATAR = 0xF0U | ((addr >> 7) & 0x06U) | rd;
    }
  }
  else if ((star1 & I2C_STAR1_ADD10) != 0U) {
    /* 10 bits header acknowledged, sending the rest of the address.*/
    dp->DATAR = addr & 0xFFU;
  }
  else if ((star1 & I2C_STAR1_ADDR) != 0U) {
    /* Address acknowledged. The flag is cleared by reading STAR2, SCL is
       held low until then.*/
    if (i2cp->state != I2C_ACTIVE_RX) {
      dp->CTLR2 &= ~I2C_CTLR2_ITEVTEN;
      dmaStreamEnable(i2cp->dmatx);
      (void)dp->STAR2;
    }
    else if (add10 && !i2cp->restarted) {
      i2cp->restarted = true;
      (void)dp->STAR2;
      dp->CTLR1 |= I2C_CTLR1_START;
    }
    else {
      /* The DMA generates the NACK of the last byte. When there is only one
         byte the NACK must be programmed before releasing SCL.*/
      dp->CTLR2 = (dp->CTLR2 & ~I2C_CTLR2_ITEVTEN) | I2C_CTLR2_LAST;
      if (i2cp->rxbytes < 2U) {
        dp->CTLR1 &= ~I2C_CTLR1_ACK;
      }
      dmaStreamEnable(i2cp->dmarx);
      (void)dp->STAR2;
    }
  }
  else if (((star1 & I2C_STAR1_BTF) != 0U) &&
           (i2cp->state == HAL_DRV_STATE_ACTIVE)) {
    /* End of the transmission. The flag is cleared by the START or STOP
       condition, reading the data register clears it immediately.*/
    (void)dp->DATAR;
    if (i2cp->rxbytes > 0U) {
      /* Receive phase, a 10 bits slave is already addressed and only needs
         the read header.*/
      i2cp->state     = I2C_ACTIVE_RX;
      i2cp->restarted = true;
      dp->CTLR1 |= I2C_CTLR1_START | I2C_CTLR1_ACK;
    }
    else {
      dp->CTLR2 &= ~I2C_CTLR2_ITEVTEN;
      i2c_lld_request_stop(i2cp);
      __i2c_complete_isr(i2cp);
    }
  }
  else {
    /* Nothing to do, spurious or already handled event.*/
  }
}

/**
 * @brief   I2C errors interrupt handler.
 *
 * @param[in] i2cp      pointer to the @p hal_i2c_driver_c object
 *
 * @notapi
 */
void i2c_lld_serve_error_interrupt(hal_i2c_driver_c *i2cp) {
  I2C_TypeDef *dp = i2cp->i2c;
  uint32_t star1 = dp->STAR1 & I2C_STAR1_ERRORS;

  /* Clearing only the flags being served.*/
  dp->STAR1 = ~star1 & 0xFFFFU;

  /* Errors outside of a transfer are not reported.*/
  if ((star1 == 0U) ||
      ((i2cp->state != HAL_DRV_STATE_ACTIVE) &&
       (i2cp->state != I2C_ACTIVE_RX))) {
    return;
  }

  /* Ending the transfer.*/
  dp->CTLR2 &= ~(I2C_CTLR2_ITEVTEN | I2C_CTLR2_LAST);
  i2c_lld_dma_disable(i2cp);

  if ((star1 & I2C_STAR1_BERR) != 0U) {
    i2cp->errors |= I2C_BUS_ERROR;
  }
  if ((star1 & I2C_STAR1_ARLO) != 0U) {
    i2cp->errors |= I2C_ARBITRATION_LOST;
  }
  if ((star1 & I2C_STAR1_AF) != 0U) {
    i2cp->errors |= I2C_ACK_FAILURE;
  }
  if ((star1 & I2C_STAR1_OVR) != 0U) {
    i2cp->errors |= I2C_OVERRUN;
  }
  if ((star1 & I2C_STAR1_PECERR) != 0U) {
    i2cp->errors |= I2C_PEC_ERROR;
  }
#if CH32_I2C_HAS_SMBUS == TRUE
  if ((star1 & I2C_STAR1_TIMEOUT) != 0U) {
    i2cp->errors |= I2C_TIMEOUT;
  }
  if ((star1 & I2C_STAR1_SMBALERT) != 0U) {
    i2cp->errors |= I2C_SMB_ALERT;
  }
#endif

  /* The bus is released with a STOP unless another master owns it.*/
  if ((star1 & I2C_STAR1_ARLO) == 0U) {
    i2c_lld_request_stop(i2cp);
  }

  __i2c_error_isr(i2cp);
}

#endif /* HAL_USE_I2C */

/** @} */
