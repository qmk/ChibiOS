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
 * @file    BLERADIOv1/hal_ble_radio_lld.h
 * @brief   CH5xx Bluetooth LE radio low level driver header.
 * @details The link engine (LLE) runs a sequence of packets in alternating
 *          directions. It sends each frame straight from the buffer of the
 *          exchange and receives into a buffer of the driver: it writes its
 *          own status octets after a packet, and a corrupt one can be longer
 *          than the buffer of the exchange. The receiver can open earlier and
 *          close later than asked by up to @p BLE_RADIO_TIME_ERROR.
 * @note    The driver allows for an interrupt held off by the system tick of
 *          a release build: 80us on a CH572, 40us on a CH585 and 56us on a
 *          CH592. Before a reply a CH572 allows for 45us only, a tick that
 *          wakes a thread can take longer. An operation whose interrupt comes
 *          later than that can end with @p BLE_RADIO_STATUS_LATE, its reply is
 *          then not sent, and a window closes later by the same time. The
 *          start of a packet is taken in that interrupt too: it is reported
 *          too late by the excess and nothing tells, the operation can end as
 *          done. Kernel checks can cause it: with them the tick of NIL takes
 *          93us on a CH592 at 60MHz.
 * @note    The engine goes on by itself. If its interrupt is held off for
 *          longer than about 150us then another packet can take the place of
 *          the one received, even with a good CRC. A CH572 waits with its
 *          transmitter on instead if a frame of the driver was to follow, this
 *          has been seen for up to 330us.
 * @note    A receive window is at most 0xFFF00000 microseconds long.
 * @note    While it is started and idle the driver serves an interrupt every
 *          16 seconds, its time would else stop to follow the counter.
 *
 * @addtogroup HAL_BLE_RADIO
 * @{
 */

#ifndef HAL_BLE_RADIO_LLD_H
#define HAL_BLE_RADIO_LLD_H

#if (HAL_USE_BLE_RADIO == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/* Limits of the driver, described in the class header.*/
#define BLE_RADIO_SUPPORTS_LE_2M            CH5_BLE_RADIO_USE_LE_2M
#define BLE_RADIO_MAX_PAYLOAD_SIZE          251U
#define BLE_RADIO_BUFFERS_ALIGNMENT         4U
#if CH5_RADIO_TYPE == 572U
#define BLE_RADIO_START_LEAD_TIME           350U
#define BLE_RADIO_REPLY_TIME                25U
#define BLE_RADIO_TIME_ERROR                110U
#else
#define BLE_RADIO_START_LEAD_TIME           270U
#define BLE_RADIO_REPLY_TIME                45U
#define BLE_RADIO_TIME_ERROR                90U
#endif
#define BLE_RADIO_CLOCK_ACCURACY            50U

/**
 * @brief   Size of the receive buffer of the driver in words.
 * @details Header, the longest payload that a corrupt length can announce and
 *          the status octets, rounded up.
 */
#define BLE_RADIO_LLD_BUFFER_WORDS          66U

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    CH5 configuration options
 * @{
 */
/**
 * @brief   Radio driver 1 enable switch.
 * @details If set to @p TRUE the support for the radio is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH5_BLE_RADIO_USE_RADIO1) || defined(__DOXYGEN__)
#define CH5_BLE_RADIO_USE_RADIO1            FALSE
#endif

/**
 * @brief   Enables the support of 2Mbit/s.
 * @note    The default is @p FALSE, the support takes more SRAM.
 */
#if !defined(CH5_BLE_RADIO_USE_LE_2M) || defined(__DOXYGEN__)
#define CH5_BLE_RADIO_USE_LE_2M             FALSE
#endif

/**
 * @brief   Radio interrupt priority level setting.
 * @details A reply is late if other interrupts and critical sections hold off
 *          this one for too long.
 * @note    The default is 3.
 */
#if !defined(CH5_IRQ_RADIO_PRIORITY) || defined(__DOXYGEN__)
#define CH5_IRQ_RADIO_PRIORITY              3
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !CH_IRQ_IS_VALID_KERNEL_PRIORITY(CH5_IRQ_RADIO_PRIORITY)
#error "invalid CH5_IRQ_RADIO_PRIORITY"
#endif

#if (CH5_BLE_RADIO_USE_LE_2M != FALSE) && (CH5_BLE_RADIO_USE_LE_2M != TRUE)
#error "invalid CH5_BLE_RADIO_USE_LE_2M value"
#endif

#if (CH5_BLE_RADIO_USE_RADIO1 != FALSE) && (CH5_BLE_RADIO_USE_RADIO1 != TRUE)
#error "invalid CH5_BLE_RADIO_USE_RADIO1 value"
#endif

#if !CH5_BLE_RADIO_USE_RADIO1
#error "RADIO enabled without an assigned radio"
#endif

#if !CH5_HAS_RADIO
#error "radio unavailable"
#endif

/* The other clocks have not been tried with the radio.*/
#if CH5_RADIO_TYPE == 585U
#if (CH5_HCLK != 78000000U) && (CH5_HCLK != 52000000U)
#error "the radio requires CH5_HCLK at 78MHz or 52MHz"
#endif
#elif CH5_HCLK != 60000000U
#error "the radio requires CH5_HCLK at 60MHz"
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Type of a step of an operation.
 */
typedef enum {
  BLE_RADIO_LLD_IDLE,                   /**< Nothing to do.                   */
  BLE_RADIO_LLD_WAIT,                   /**< Waiting for the start time.      */
  BLE_RADIO_LLD_SETTLE,                 /**< Transmitter settling.            */
  BLE_RADIO_LLD_TX,                     /**< Sending the first frame.         */
  BLE_RADIO_LLD_REPLY,                  /**< Sending a reply.                 */
  BLE_RADIO_LLD_RX                      /**< Receiving a packet.              */
} ble_radio_lld_step_t;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the radio configuration structure.
 */
#define ble_radio_lld_config_fields                                         \
  /* No other settings.*/                                                   \
  uint8_t                   reserved

/**
 * @brief   Reference of the time, a counter value and its time.
 */
typedef struct {
  volatile halcnt_t         count;
  volatile ble_radio_time_t time;
} ble_radio_lld_clock_t;

/**
 * @brief   Low level fields of the radio driver structure.
 */
#define ble_radio_lld_driver_fields                                         \
  /* Step of the operation in progress.*/                                   \
  ble_radio_lld_step_t      step;                                           \
  /* The access address of a packet has been seen in this window.*/         \
  bool                      synced;                                         \
  /* Status bits of a frame sent and of a packet received. They depend on   \
     the direction of the first packet.*/                                   \
  uint8_t                   tx_event;                                       \
  uint8_t                   rx_event;                                       \
  /* Setting of the receiver filter from the calibration.*/                 \
  uint8_t                   filter;                                         \
  /* Exchange in progress.*/                                                \
  const ble_radio_exchange_t *exchange;                                      \
  /* Time of the first step.*/                                              \
  ble_radio_time_t          time;                                           \
  /* Time of the first frame, or at which the receiver is prepared.*/       \
  ble_radio_time_t          begin;                                          \
  /* Length of the receive window from that time.*/                         \
  uint32_t                  window;                                         \
  /* Counter value at which the first frame must be started.*/              \
  halcnt_t                  command;                                        \
  /* Two copies of the reference of the time. The updates are counted, the   \
     lowest bit of their number selects the valid copy.*/                   \
  ble_radio_lld_clock_t     clock[2];                                       \
  volatile uint32_t         clock_updates;                                  \
  /* Receive buffer.*/                                                      \
  uint32_t                  buffer[BLE_RADIO_LLD_BUFFER_WORDS]

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if CH5_BLE_RADIO_USE_RADIO1 && !defined(__DOXYGEN__)
extern hal_ble_radio_driver_c BLERADIOD1;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void ble_radio_lld_init(void);
  msg_t ble_radio_lld_start(hal_ble_radio_driver_c *radiop);
  void ble_radio_lld_stop(hal_ble_radio_driver_c *radiop);
  const hal_ble_radio_config_t *ble_radio_lld_setcfg(
                                         hal_ble_radio_driver_c *radiop,
                                         const hal_ble_radio_config_t *config);
  const hal_ble_radio_config_t *ble_radio_lld_selcfg(
                                         hal_ble_radio_driver_c *radiop,
                                         unsigned cfgnum);
  void ble_radio_lld_set_callback(hal_ble_radio_driver_c *radiop, drv_cb_t cb);
  msg_t ble_radio_lld_start_operation(hal_ble_radio_driver_c *radiop,
                                  const ble_radio_operation_t *op);
  void ble_radio_lld_stop_operation(hal_ble_radio_driver_c *radiop);
  ble_radio_time_t ble_radio_lld_get_time(hal_ble_radio_driver_c *radiop);
  void ble_radio_lld_serve_interrupt(hal_ble_radio_driver_c *radiop);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_BLE_RADIO == TRUE */

#endif /* HAL_BLE_RADIO_LLD_H */

/** @} */
