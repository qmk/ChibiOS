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
 * @file    I2Cv1/hal_i2c_lld.h
 * @brief   WCH I2C subsystem low level driver header.
 *
 * @addtogroup HAL_I2C
 * @{
 */

#ifndef HAL_I2C_LLD_H
#define HAL_I2C_LLD_H

#if HAL_USE_I2C || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @brief   STOP detection support flag.
 * @note    The peripheral has no interrupt for the end of a STOP in master
 *          mode, the end of a transfer is signaled when the STOP is requested.
 *          A transfer started before the STOP has completed is rejected with
 *          @p HAL_RET_HW_BUSY.
 */
#define I2C_LLD_SUPPORTS_STOP_DETECTION     FALSE

/**
 * @name    Low level configuration flags
 * @{
 */
/**
 * @brief   Low to high ratio of SCL equal to 16:9 instead of 2:1.
 * @note    It is only meaningful above 100kHz.
 */
#define CH32_I2C_FLAGS_DUTY_16_9            (1U << 0)

/**
 * @brief   10 bits addressing.
 */
#define CH32_I2C_FLAGS_ADD10                (1U << 1)
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    WCH I2C configuration options
 * @{
 */
/**
 * @brief   I2CD1 driver enable switch.
 * @details If set to @p TRUE the support for I2C1 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_I2C_USE_I2C1) || defined(__DOXYGEN__)
#define CH32_I2C_USE_I2C1                   FALSE
#endif

/**
 * @brief   I2CD2 driver enable switch.
 * @details If set to @p TRUE the support for I2C2 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_I2C_USE_I2C2) || defined(__DOXYGEN__)
#define CH32_I2C_USE_I2C2                   FALSE
#endif

/**
 * @brief   I2C1 DMA priority (0..3|lowest..highest).
 */
#if !defined(CH32_I2C_I2C1_DMA_PRIORITY) || defined(__DOXYGEN__)
#define CH32_I2C_I2C1_DMA_PRIORITY          1
#endif

/**
 * @brief   I2C2 DMA priority (0..3|lowest..highest).
 */
#if !defined(CH32_I2C_I2C2_DMA_PRIORITY) || defined(__DOXYGEN__)
#define CH32_I2C_I2C2_DMA_PRIORITY          1
#endif

/**
 * @brief   I2C DMA error hook.
 * @note    The default action for DMA errors is a system halt because DMA
 *          error can only happen because programming errors.
 * @note    If the hook returns the transfer ends with @p I2C_OVERRUN.
 */
#if !defined(CH32_I2C_DMA_ERROR_HOOK) || defined(__DOXYGEN__)
#define CH32_I2C_DMA_ERROR_HOOK(i2cp)       chSysHalt("DMA failure")
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/* Registry checks.*/
#if !defined(CH32_HAS_I2C1) || !defined(CH32_HAS_I2C2)
#error "CH32_HAS_I2Cx not defined in registry"
#endif

#if !defined(CH32_I2C_HAS_RTR) || !defined(CH32_I2C_HAS_SMBUS)
#error "CH32_I2C_xxx attributes not defined in registry"
#endif

#if CH32_I2C_USE_I2C1 &&                                                    \
    (!defined(CH32_I2C1_BASE) || !defined(CH32_I2C1_CLOCK))
#error "CH32_I2C1_xxx attributes not defined in registry"
#endif

#if CH32_I2C_USE_I2C2 &&                                                    \
    (!defined(CH32_I2C2_BASE) || !defined(CH32_I2C2_CLOCK))
#error "CH32_I2C2_xxx attributes not defined in registry"
#endif

/* IP instances check.*/
#if CH32_I2C_USE_I2C1 && (CH32_HAS_I2C1 == FALSE)
#error "I2C1 not present in the selected device"
#endif

#if CH32_I2C_USE_I2C2 && (CH32_HAS_I2C2 == FALSE)
#error "I2C2 not present in the selected device"
#endif

#if !CH32_I2C_USE_I2C1 && !CH32_I2C_USE_I2C2
#error "I2C driver activated but no I2C peripheral assigned"
#endif

/* The FREQ field accepts 4MHz at least.*/
#if CH32_I2C_USE_I2C1 && (CH32_I2C1_CLOCK < 4000000U)
#error "CH32_I2C1_CLOCK below the minimum (4MHz)"
#endif

#if CH32_I2C_USE_I2C2 && (CH32_I2C2_CLOCK < 4000000U)
#error "CH32_I2C2_CLOCK below the minimum (4MHz)"
#endif

/* DMA priority checks.*/
#if CH32_I2C_USE_I2C1 &&                                                    \
    !CH32_DMA_IS_VALID_PRIORITY(CH32_I2C_I2C1_DMA_PRIORITY)
#error "Invalid DMA priority assigned to I2C1"
#endif

#if CH32_I2C_USE_I2C2 &&                                                    \
    !CH32_DMA_IS_VALID_PRIORITY(CH32_I2C_I2C2_DMA_PRIORITY)
#error "Invalid DMA priority assigned to I2C2"
#endif

#if !defined(CH32_DMA_REQUIRED)
#define CH32_DMA_REQUIRED
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the I2C configuration structure.
 */
#define i2c_lld_config_fields                                               \
  /* SCL frequency in Hz, up to 400kHz. The actual frequency is the highest \
     one not above this value. The divider has 12 bits, the lowest value is \
     the peripheral clock divided by 8190.*/                                \
  uint32_t                          clock_speed;                            \
  /* CH32_I2C_FLAGS_xxx flags.*/                                            \
  uint32_t                          flags

/**
 * @brief   Low level fields of the I2C driver structure.
 */
#define i2c_lld_driver_fields                                               \
  /* RX DMA mode bit mask.*/                                                \
  uint32_t                          rxdmamode;                              \
  /* TX DMA mode bit mask.*/                                                \
  uint32_t                          txdmamode;                              \
  /* Receive DMA stream.*/                                                  \
  const ch32_dma_stream_t           *dmarx;                                 \
  /* Transmit DMA stream.*/                                                 \
  const ch32_dma_stream_t           *dmatx;                                 \
  /* Slave address of the current transfer.*/                               \
  i2caddr_t                         addr;                                   \
  /* True after the repeated START that begins a 10 bits receive.*/         \
  bool                              restarted;                              \
  /* Number of bytes in RX phase.*/                                         \
  size_t                            rxbytes;                                \
  /* Peripheral clock frequency.*/                                          \
  uint32_t                          clock;                                  \
  /* Pointer to the I2Cx registers block.*/                                 \
  I2C_TypeDef                       *i2c

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if CH32_I2C_USE_I2C1 && !defined(__DOXYGEN__)
extern hal_i2c_driver_c I2CD1;
#endif

#if CH32_I2C_USE_I2C2 && !defined(__DOXYGEN__)
extern hal_i2c_driver_c I2CD2;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void i2c_lld_init(void);
  msg_t i2c_lld_start(hal_i2c_driver_c *i2cp);
  void i2c_lld_stop(hal_i2c_driver_c *i2cp);
  const hal_i2c_config_t *i2c_lld_setcfg(hal_i2c_driver_c *i2cp,
                                         const hal_i2c_config_t *config);
  const hal_i2c_config_t *i2c_lld_selcfg(hal_i2c_driver_c *i2cp,
                                         unsigned cfgnum);
  void i2c_lld_set_callback(hal_i2c_driver_c *i2cp, drv_cb_t cb);
  msg_t i2c_lld_start_master_transmit(hal_i2c_driver_c *i2cp, i2caddr_t addr,
                                      const uint8_t *txbuf, size_t txbytes,
                                      uint8_t *rxbuf, size_t rxbytes);
  msg_t i2c_lld_start_master_receive(hal_i2c_driver_c *i2cp, i2caddr_t addr,
                                     uint8_t *rxbuf, size_t rxbytes);
  msg_t i2c_lld_stop_transfer(hal_i2c_driver_c *i2cp);
  void i2c_lld_serve_event_interrupt(hal_i2c_driver_c *i2cp);
  void i2c_lld_serve_error_interrupt(hal_i2c_driver_c *i2cp);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_I2C */

#endif /* HAL_I2C_LLD_H */

/** @} */
