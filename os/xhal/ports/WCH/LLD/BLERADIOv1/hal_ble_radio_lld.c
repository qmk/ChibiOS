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
    The transmitter and receiver calibration, the mode changes and the
    baseband setup are adapted from iSLER in ch32fun, by Lars Beemster and
    contributors, revision c9f8a73fff88ef03825fe4f1bf888d813c1eb250 of
    https://github.com/emolitor/ch32fun:

    MIT License

    Copyright (c) 2023-2024 CNLohr <lohr85@gmail.com>, et. al.
    Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
    Copyright (c) 2023-2024 E. Brombaugh
    Copyright (c) 2023-2024 A. Mandera
    Copyright (c) 2005-2020 Rich Felker, et al.
    Copyright (c) 2013,2014 Michal Ludvig <michal@logix.cz>

    Permission is hereby granted, free of charge, to any person obtaining a
    copy of this software and associated documentation files (the "Software"),
    to deal in the Software without restriction, including without limitation
    the rights to use, copy, modify, merge, publish, distribute, sublicense,
    and/or sell copies of the Software, and to permit persons to whom the
    Software is furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in
    all copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
    THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
    FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
    DEALINGS IN THE SOFTWARE.
*/

/*
    These parts follow WCH's Bluetooth LE libraries instead, where iSLER does
    something else or nothing:

    - radio_set_tuning(): RFEND_TXCtune.
    - Receiver part of radio_calibrate(): RFEND_RXFilter and RFEND_RXAdc.
    - CH585: the points of the transmitter calibration, the timing of the
      engine and the first transceiver settings of ble_radio_lld_start():
      RFEND_TXCtune, LLE_DevInit and RFEND_DevInit.
    - Bias settings of radio_set_power(): LL_SetTxPowerLevel.
    - Meaning of the status bits of the engine and of the baseband.

    The routines were disassembled and the code was written from what they do.
    No code of the libraries is included. The libraries, from the EVT packages
    of WCH:

    - CH572: libCH572BLE_PERI.a, EVT V1.5.
    - CH585: libCH58xBLE_PERI.a, EVT V1.9 of the CH585.
    - CH592: LIBCH59xBLE.a, EVT V1.9.
*/

/**
 * @file    BLERADIOv1/hal_ble_radio_lld.c
 * @brief   CH5xx Bluetooth LE radio low level driver.
 *
 * @addtogroup HAL_BLE_RADIO
 * @{
 */

#include "hal.h"

#if (HAL_USE_BLE_RADIO == TRUE) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/* A reply must be ready in about 120us. Fetches from the flash memory would
   use a good part of that time.*/
#define RADIO_RAM               CC_SECTION(".ramtext")

/* The registers are not in the reference documents of the devices. BB is the
   baseband, LL the link engine and RF the transceiver, the argument is the
   index of a word.*/
#define BB(n)                   (((volatile uint32_t *)0x4000C100U)[n])
#define LL(n)                   (((volatile uint32_t *)0x4000C200U)[n])
#define RF(n)                   (((volatile uint32_t *)0x4000D000U)[n])

/*
 * Registers and settings that differ between the devices.
 */
#if CH5_RADIO_TYPE == 572U

/* BB0, the mode does not change the rate.*/
#define BB0_RATE_MASK           0x300U
#define BB0_LE_1M               0x100U
#define BB0_LE_2M               0U
#define BB0_MODE_MASK           0x30000U
#define BB0_MODE_IDLE           0x10000U
#define BB0_MODE_ON             0x20000U
#define BB0_START_TX            (1U << 24)

/* Transmitter, packet status and access address. BB14 has another use here.*/
#define BB_TX                   13U
#define BB_STATUS               16U
#define BB_ADDRESS              3U

/* Settling times of the engine, in half microseconds.*/
#define ENGINE_TIMING           {100U, 110U, 100U, 100U, 100U, 100U, 100U, 110U}

/* The engine waits before each frame and packet, in half microseconds. The
   receiver misses a packet at 2Mbit/s that begins at certain times, 64us apart
   and counted from its opening. The start delay keeps those times away from an
   answer after BLE_RADIO_TURNAROUND_TIME. It must not be near 98 here, near
   106 on a CH585 or near 42 and 170 on a CH592. The other delays are from the
   command to the first bit of the preamble, for the first frame, and to an open
   receiver, in microseconds.*/
#define START_DELAY             160U
#define TX_DELAY_US             136U
#define RX_DELAY_US             100U

/* Longest time for which the interrupt is expected to be held off. It has been
   73us with a system tick of RT that wakes a thread, the tick alone takes 34us.
   The steps begin earlier by this time, the receiver can then also open
   earlier.*/
#define IRQ_DELAY_US            80U

/* The same before a reply, where less time is left. With the longest packet
   and a callback of BLE_RADIO_REPLY_TIME the first replies were late when the
   interrupt had been held off for 48us.*/
#define REPLY_IRQ_DELAY_US      45U

/* Latest release of a reply after the interrupt of the packet received. The
   engine turns the transmitter on after 98us and sends what is released later
   at the wrong time. The check of LL20_ON finds that.*/
#define REPLY_LIMIT_US          97U

/* Points of the transmitter calibration, the middle one is the last.*/
#define TUNE_HIGH               40U
#define TUNE_MIDDLE             20U

#else /* CH5_RADIO_TYPE != 572U */

/* BB0. The value that turns the baseband on also sets the rate bit, so the
   rate is selected after each change of the mode.*/
#define BB0_RATE_MASK           (1U << 7)
#define BB0_LE_1M               0U
#define BB0_LE_2M               (1U << 7)
#define BB0_MODE_MASK           0x300U
#define BB0_MODE_IDLE           0x100U
#define BB0_MODE_ON             0x280U
#define BB0_START_TX            (1U << 23)

/* Transmitter, packet status and access address.*/
#define BB_TX                   11U
#define BB_STATUS               14U
#define BB_ADDRESS              2U

/* Settling times, delays and calibration points as above. The CH585 has one
   more point.*/
#if CH5_RADIO_TYPE == 585U
#define ENGINE_TIMING           {140U, 118U, 140U, 108U, 140U, 108U, 140U, 118U}
#define START_DELAY             160U
#define TX_DELAY_US             106U
#define RX_DELAY_US             100U
#define TUNE_HIGH               41U
#define TUNE_MIDDLE             21U
#define TUNE_LAST               61U
#else
#define ENGINE_TIMING           {140U, 118U, 140U, 110U, 140U, 110U, 140U, 118U}
#define START_DELAY             110U
#define TX_DELAY_US             75U
#define RX_DELAY_US             75U
#define TUNE_HIGH               40U
#define TUNE_MIDDLE             20U
#endif

/* As above, 52us have been seen on a CH592 and 28us on a CH585.*/
#if CH5_RADIO_TYPE == 585U
#define IRQ_DELAY_US            40U
#else
#define IRQ_DELAY_US            56U
#endif
#define REPLY_IRQ_DELAY_US      IRQ_DELAY_US

/* As above. A CH592 still sent a reply after 121us and sent nothing after
   124us, at 2Mbit/s it dropped the first ones from 118us on. The watchdog ends
   those operations as late. A CH585 has the same limits within 4us.*/
#define REPLY_LIMIT_US          118U

#endif /* CH5_RADIO_TYPE != 572U */

/* BB0, channel in the low bits.*/
#define BB0_CHANNEL_MASK        0xFFU

/* BB_TX. While the turn is held the engine does not send.*/
#define TX_TURN_MASK            3U
#define TX_TURN_HOLD            1U
#define TX_POWER_POS            25U
#define TX_POWER_MASK           (0x3FU << TX_POWER_POS)
#define TX_ENABLE               (1U << 31)

/* BB_STATUS, write one to clear.*/
#define STATUS_CRC_ERROR        (1U << 5)
#define STATUS_SYNC             (1U << 6)

/* Result of the reception in the fourth octet after the payload.*/
#if CH5_RADIO_TYPE == 592U
#define TRAILER_MASK            0x10U
#define TRAILER_GOOD            0U
#else
#define TRAILER_MASK            0x7FU
#define TRAILER_GOOD            1U
#endif

/* LL0, commands. LL1, sequence control.*/
#define LL0_RX                  (1U << 0)
#define LL0_TX                  (1U << 1)
#define LL0_SHUT                (1U << 3)
#define LL1_AUTO                (1U << 0)
#define LL1_START_MASK          0xFFFF0000U

/* LL2 status, write one to clear, and LL3 interrupt enable. With LL1_AUTO the
   engine alternates the directions until it is shut. The status bits are
   named after the command that started the sequence.*/
#define LL2_RX_SENT             (1U << 0)
#define LL2_TX_RECEIVED         (1U << 1)
#define LL2_RX_RECEIVED         (1U << 2)
#define LL2_TX_SENT             (1U << 3)
#define LL2_PACKETS             0xFU
#define LL2_ALARM               (1U << 16)
#define LL2_WATCHDOG            (1U << 17)
#define LL2_ALL                 (LL2_ALARM | LL2_WATCHDOG | LL2_PACKETS)

/* Without LL1_AUTO the end of the only frame.*/
#define LL2_TX_DONE             (1U << 1)

/* LL20, transceiver modes. On a CH572 LL20_ON reads zero after a packet, until
   the engine turns the transmitter on for the reply.*/
#define LL20_ON                 (1U << 3)
#define LL20_IDLE               0x30000U
#define LL20_RX                 0x30158U
#define LL20_TX                 0x30258U
#define LL20_TUNE               0x30558U

/* LL24, alarm, and LL25, watchdog. Both count down in half microseconds, zero
   disarms them. Longer waits are made of several ones.*/
#define LL_ALARM                24U
#define LL_WATCHDOG             25U
#define TIMER_US(us)            (2U * (us))
#define TIMER_MAX_US            16000U

/* Counter ticks.*/
#define TICKS_PER_US            (CH5_HCLK / 1000000U)
#define TICKS(us)               ((us) * TICKS_PER_US)

/* An idle radio uses the alarm to follow the counter, which wraps after 55s at
   78MHz.*/
#define IDLE_ALARM_US           16000000U

/* Air time of a packet. Preamble, access address and CRC are 8 octets at
   1Mbit/s and 9 at 2Mbit/s, where the preamble is longer.*/
#define AIR_1M_US(size)         (8U * ((uint32_t)(size) + 8U))
#define AIR_2M_US(size)         (4U * ((uint32_t)(size) + 9U))

/* Longest frame that a header can announce.*/
#define LONGEST_FRAME           (BLE_RADIO_FRAME_HEADER_SIZE + 255U)

/* Preamble and access address at 1Mbit/s and at 2Mbit/s.*/
#define SYNC_US                 40U
#define SYNC_2M_US              24U

/* The transmitter settles before the command.*/
#define TX_SETTLE_US            100U

/* The alarm comes early enough for an interrupt that is held off, the rest of
   the wait before the command is a loop. If the interrupt is held off for even
   longer then the frame starts later by up to the tolerance, or not at all.*/
#define TX_SETUP_US             8U
#define TX_GUARD_US             (IRQ_DELAY_US + TX_SETUP_US)
#define TX_TOLERANCE_US         40U

/* The first step computes the time of the command, or prepares the receiver.*/
#define TX_COMPUTE_US           24U
#define RX_COMPUTE_US           6U

/* Driver code between the interrupt of a packet and the release of the reply,
   without the callback. It has been 10.4us on a CH572, 8.1us on a CH585 and
   15.6us on a CH592 with the longest packet, from the start of the handler. A
   CH572 needs 25us from the interrupt itself, that counts for its limit.*/
#if CH5_RADIO_TYPE == 572U
#define REPLY_COMPUTE_US        25U
#elif CH5_RADIO_TYPE == 592U
#define REPLY_COMPUTE_US        17U
#else
#define REPLY_COMPUTE_US        12U
#endif

/* Margins of the watchdog.*/
#define WINDOW_MARGIN_US        10U
#define WINDOW_MAX_US           0xFFF00000U
#define FRAME_MARGIN_US         100U

#if (CH5_RADIO_TYPE != 572U) && (CH5_RADIO_TYPE != 585U) &&                 \
    (CH5_RADIO_TYPE != 592U)
#error "unknown CH5_RADIO_TYPE"
#endif

#if TX_DELAY_US + TX_SETTLE_US + IRQ_DELAY_US + TX_COMPUTE_US >                \
    BLE_RADIO_START_LEAD_TIME
#error "BLE_RADIO_START_LEAD_TIME too short"
#endif

#if TX_GUARD_US >= TX_SETTLE_US
#error "TX_SETTLE_US too short"
#endif

/* The latest packet is one at 2Mbit/s, its access address comes early.*/
#if (TX_TOLERANCE_US > BLE_RADIO_TIME_ERROR) ||                               \
    (IRQ_DELAY_US + RX_COMPUTE_US > BLE_RADIO_TIME_ERROR) ||                  \
    (IRQ_DELAY_US + WINDOW_MARGIN_US + SYNC_US - SYNC_2M_US >                 \
     BLE_RADIO_TIME_ERROR)
#error "BLE_RADIO_TIME_ERROR too small"
#endif

#if REPLY_LIMIT_US < BLE_RADIO_REPLY_TIME + REPLY_IRQ_DELAY_US +              \
                     REPLY_COMPUTE_US
#error "BLE_RADIO_REPLY_TIME too long"
#endif

/* Orders the accesses to the memory shared with the engine.*/
#define radio_fence()           asm volatile ("fence" : : : "memory")

/* Settling time of some control bits.*/
#define radio_pause()                                                         \
  asm volatile ("nop\nnop\nnop\nnop" : : : "memory")

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   Radio driver identifier.
 */
#if CH5_BLE_RADIO_USE_RADIO1 || defined(__DOXYGEN__)
hal_ble_radio_driver_c BLERADIOD1;
#endif

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Word of a buffer that has been declared with another type.
 */
typedef uint32_t __attribute__((may_alias)) ble_radio_word_t;

/**
 * @brief   Default configuration, 0dBm.
 */
static const hal_ble_radio_config_t default_config = {
  .tx_power = 0,
  .reserved = 0U
};

/**
 * @brief   Transmit power levels, from the lowest one.
 * @note    The CH572 has one more, 7dBm. WCH's code raises the supply of the
 *          transceiver for it, which is not done here.
 */
static const struct {
  int8_t                    dbm;
  uint8_t                   code;
} power_levels[] = {
#if CH5_RADIO_TYPE == 572U
  {-25, 0x01U}, {-20, 0x02U}, {-15, 0x03U}, {-10, 0x05U}, {-8, 0x07U},
  {-5, 0x09U}, {-3, 0x0CU}, {-1, 0x0FU}, {0, 0x12U}, {1, 0x14U},
  {2, 0x17U}, {3, 0x1BU}, {4, 0x20U}, {5, 0x28U}, {6, 0x36U}
#else
  {-20, 0x01U}, {-15, 0x03U}, {-10, 0x05U}, {-8, 0x07U}, {-5, 0x0BU},
  {-3, 0x0FU}, {-1, 0x13U}, {0, 0x15U}, {1, 0x1BU}, {2, 0x23U},
  {3, 0x2BU}, {4, 0x3BU}
#endif
};

/**
 * @brief   Four pairs of settling times of the engine.
 */
static const uint8_t engine_timing[8] = ENGINE_TIMING;

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Moves the time reference to the current microsecond, lock held.
 * @details The counter has 32 bits on some devices. The time is a reference
 *          plus the ticks since then, so the reference must move at least once
 *          before the counter has gone around.
 * @note    A fast interrupt can read the time during the update. The copy
 *          not in use is written and selected last, that reader still gets
 *          the complete old one.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @return              The time in microseconds. It begins at the counter value
 *                      returned by @p radio_clock_count().
 */
CC_FORCE_INLINE
static inline ble_radio_time_t radio_update_time(
                                               hal_ble_radio_driver_c *radiop) {
  uint32_t updates    = radiop->clock_updates;
  halcnt_t count      = radiop->clock[updates & 1U].count;
  uint32_t us         = (HAL_LLD_GET_CNT_VALUE() - count) / TICKS_PER_US;
  ble_radio_time_t now = radiop->clock[updates & 1U].time + us;

  updates++;
  radiop->clock[updates & 1U].count = count + TICKS(us);
  radiop->clock[updates & 1U].time  = now;
  radiop->clock_updates             = updates;

  return now;
}

/**
 * @brief   Returns the counter value of the time reference, lock held.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @return              The counter value.
 */
CC_FORCE_INLINE
static inline halcnt_t radio_clock_count(hal_ble_radio_driver_c *radiop) {

  return radiop->clock[radiop->clock_updates & 1U].count;
}

/**
 * @brief   Checks the rate of an operation.
 *
 * @param[in] op        pointer to the @p ble_radio_operation_t structure
 * @return              The rate.
 * @retval false        if it is 1Mbit/s.
 * @retval true         if it is 2Mbit/s.
 */
CC_FORCE_INLINE
static inline bool radio_is_2m(const ble_radio_operation_t *op) {

#if CH5_BLE_RADIO_USE_LE_2M == TRUE
  return op->phy == BLE_RADIO_PHY_LE_2M;
#else
  (void)op;

  return false;
#endif
}

/**
 * @brief   Returns the air time of a packet of the current operation.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @param[in] size      size of the frame, header included
 * @return              The time in microseconds.
 */
CC_FORCE_INLINE
static inline uint32_t radio_air_time(hal_ble_radio_driver_c *radiop,
                                      size_t size) {

  return radio_is_2m(radiop->operation) ? AIR_2M_US(size) : AIR_1M_US(size);
}

/**
 * @brief   Selects the rate of the baseband.
 *
 * @param[in] op        pointer to the @p ble_radio_operation_t structure
 */
CC_FORCE_INLINE
static inline void radio_set_rate(const ble_radio_operation_t *op) {

  BB(0) = (BB(0) & ~BB0_RATE_MASK) |
          (radio_is_2m(op) ? BB0_LE_2M : BB0_LE_1M);
}

/**
 * @brief   Sets channel, access address, CRC and the receiver for the rate.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @param[in] op        pointer to the @p ble_radio_operation_t structure
 */
CC_FORCE_INLINE
static inline void radio_set_link(hal_ble_radio_driver_c *radiop,
                                  const ble_radio_operation_t *op) {

  BB(0) = (BB(0) & ~BB0_CHANNEL_MASK) | op->channel;
  BB(1) = op->crc_init;
  BB(BB_ADDRESS) = op->access_address;
#if CH5_RADIO_TYPE == 572U
  /* A sequence uses both sets.*/
  BB(22) = op->crc_init;
  BB(24) = op->access_address;
  if (radio_is_2m(op)) {
    BB(9) &= ~(3U << 25);
    BB(5) = (BB(5) & ~0x3FU) | 0x0DU;
    BB(7) = (BB(7) & 0xFF00FC00U) | 0x7F00A0U;
  }
  else {
    BB(9) = (BB(9) & ~(3U << 25)) | (1U << 25);
    BB(5) = (BB(5) & ~0x3FU) | 0x0BU;
    BB(7) = (BB(7) & 0xFF00FC00U) | 0x79009CU;
  }
#if CH5_BLE_RADIO_USE_LE_2M == TRUE
  /* The receiver filter is wider at 2Mbit/s, three steps from the calibrated
     value lost the fewest packets. The lowest values have no room for it.*/
  RF(20) = (RF(20) & ~0x1FU) |
           (radio_is_2m(op) && (radiop->filter > 3U) ? radiop->filter - 3U :
                                                       radiop->filter);
#endif
#else /* CH5_RADIO_TYPE != 572U */
  if (radio_is_2m(op)) {
    BB(6) = (BB(6) & ~0x3FFU) | 0x13AU;
    BB(4) = (BB(4) & ~0xFF000000U) | 0x78000000U;
  }
  else {
    BB(6) = (BB(6) & ~0x3FFU) | 0x132U;
    BB(4) = (BB(4) & ~0xFF000000U) | 0x7F000000U;
  }
#endif /* CH5_RADIO_TYPE != 572U */
  (void)radiop;
}

/**
 * @brief   Sets the watchdog and forgets an earlier expiration.
 *
 * @param[in] us        time in microseconds or zero to disarm it
 */
CC_FORCE_INLINE
static inline void radio_set_watchdog(uint32_t us) {

  LL(LL_WATCHDOG) = 0U;
  LL(2) = LL2_WATCHDOG;
  LL(LL_WATCHDOG) = TIMER_US(us);
}

/**
 * @brief   Prevents the engine from sending until the turn is released.
 */
CC_FORCE_INLINE
static inline void radio_hold_turn(void) {

  BB(BB_TX) = (BB(BB_TX) & ~TX_TURN_MASK) | TX_TURN_HOLD;
}

/**
 * @brief   Lets the engine send.
 */
CC_FORCE_INLINE
static inline void radio_release_turn(void) {

  radio_fence();
  BB(0) |= BB0_START_TX;
  BB(BB_TX) &= ~TX_TURN_MASK;
}

/**
 * @brief   Changes the mode of the transceiver.
 *
 * @param[in] mode      one of the LL20 values
 */
static RADIO_RAM void radio_set_mode(uint32_t mode) {

  if (mode != LL20_IDLE) {
#if CH5_RADIO_TYPE == 585U
    /* It must pass through zero.*/
    BB(0) &= ~BB0_MODE_MASK;
#endif
    BB(0) = (BB(0) & ~BB0_MODE_MASK) | BB0_MODE_ON;
    RF(2) |= 0x330000U;
  }
  else {
    /* RF2 bit 16 belongs to the receiver calibration and is not changed.*/
    BB(0) = (BB(0) & ~BB0_MODE_MASK) | BB0_MODE_IDLE;
    RF(2) &= ~0x320000U;
  }
  LL(20) = mode;
}

/**
 * @brief   Makes the radio idle and clears its events.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 */
static RADIO_RAM void radio_quiesce(hal_ble_radio_driver_c *radiop) {

  /* The sources are masked first, then the timers are disarmed.*/
  LL(3) = 0U;
  LL(LL_ALARM) = 0U;
  LL(LL_WATCHDOG) = 0U;
  LL(1) &= ~LL1_AUTO;
  radio_set_mode(LL20_IDLE);
  if ((LL(0) & (LL0_RX | LL0_TX)) != 0U) {
    LL(0) |= LL0_SHUT;
    if ((LL(0) & LL0_SHUT) != 0U) {
      radio_pause();
    }
  }
  radio_hold_turn();
  LL(2) = LL2_ALL;
  radio_fence();
  radiop->step = BLE_RADIO_LLD_IDLE;
}

/**
 * @brief   Follows the counter while the radio is idle, lock held.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 */
static RADIO_RAM void radio_follow_counter(hal_ble_radio_driver_c *radiop) {

  (void)radio_update_time(radiop);
  LL(LL_ALARM) = TIMER_US(IDLE_ALARM_US);
  LL(3) = LL2_ALARM;
}

/**
 * @brief   Sets the alarm for the time of the next step.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @return              The alarm state.
 * @retval false        if that time has come, the alarm is not set.
 * @retval true         if the alarm is set, possibly for a part of the wait.
 */
static RADIO_RAM bool radio_set_alarm(hal_ble_radio_driver_c *radiop) {
  int32_t left = (int32_t)(radiop->time - radio_update_time(radiop));

  if (left <= 0) {
    return false;
  }
  if (left > (int32_t)TIMER_MAX_US) {
    left = (int32_t)TIMER_MAX_US;
  }
  LL(LL_ALARM) = TIMER_US((uint32_t)left);

  return true;
}

/**
 * @brief   Sets the watchdog for the rest of the receive window.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @return              The window state.
 * @retval false        if the window is over, the watchdog is not set.
 * @retval true         if the watchdog is set, possibly for a part of it.
 */
static RADIO_RAM bool radio_set_window(hal_ble_radio_driver_c *radiop) {
  uint32_t left, elapsed = radio_update_time(radiop) - radiop->begin;

  if (elapsed >= radiop->window) {
    return false;
  }
  left = radiop->window - elapsed;
  if (left > TIMER_MAX_US) {
    left = TIMER_MAX_US;
  }
  radio_set_watchdog(left);

  return true;
}

/**
 * @brief   Prepares the reception of a packet.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 */
CC_FORCE_INLINE
static inline void radio_expect_packet(hal_ble_radio_driver_c *radiop) {

  radiop->step   = BLE_RADIO_LLD_RX;
  radiop->synced = false;
  BB(BB_STATUS) = STATUS_CRC_ERROR | STATUS_SYNC;
}

/**
 * @brief   Copies a frame.
 * @note    Both buffers are aligned to words, nothing is written beyond the
 *          size.
 *
 * @param[out] dp       destination
 * @param[in] sp        source
 * @param[in] size      size in octets
 */
static RADIO_RAM void radio_copy(uint8_t *dp, const uint32_t *sp,
                                 size_t size) {
  ble_radio_word_t *wp = (ble_radio_word_t *)(void *)dp;
  uint32_t last;

  while (size >= 4U) {
    *wp++ = *sp++;
    size -= 4U;
  }
  dp   = (uint8_t *)wp;
  last = size > 0U ? *sp : 0U;
  while (size > 0U) {
    *dp++ = (uint8_t)last;
    last >>= 8;
    size--;
  }
}

/**
 * @brief   Waits for a counter value, at most @p TX_GUARD_US ahead.
 *
 * @param[in] count     counter value
 */
CC_FORCE_INLINE
static inline void radio_wait_until(halcnt_t count) {

  while ((int32_t)(count - HAL_LLD_GET_CNT_VALUE()) > 0) {
  }
}

/**
 * @brief   Serves the time of the next step of an operation.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @param[out] stsp     result of the operation if it ends here
 * @return              The operation state.
 * @retval false        if the operation continues.
 * @retval true         if the operation ends.
 */
static RADIO_RAM bool radio_serve_alarm(hal_ble_radio_driver_c *radiop,
                                        ble_radio_status_t *stsp) {
  const ble_radio_operation_t *op = radiop->operation;

  *stsp = BLE_RADIO_STATUS_LATE;
  if (radiop->step == BLE_RADIO_LLD_WAIT) {
    if (radio_set_alarm(radiop)) {
      return false;
    }

    if (op->first.tx != NULL) {
      int32_t left = (int32_t)(radiop->begin - TX_DELAY_US -
                               radio_update_time(radiop));

      /* The transmitter needs its time.*/
      if (left < (int32_t)TX_SETTLE_US) {
        return true;
      }
      radiop->command = radio_clock_count(radiop) + TICKS((uint32_t)left);
      radiop->step    = BLE_RADIO_LLD_SETTLE;
      radio_set_mode(LL20_TX);
      LL(LL_ALARM) = TIMER_US((uint32_t)left - TX_GUARD_US);
      return false;
    }

    radio_expect_packet(radiop);
    radio_set_mode(LL20_RX);
    radio_set_rate(op);
    LL(2) = LL2_ALL;
    LL(3) = LL2_WATCHDOG | LL2_PACKETS;
    if (!radio_set_window(radiop)) {
      *stsp = BLE_RADIO_STATUS_TIMEOUT;
      return true;
    }
    radio_fence();
    LL(0) = LL0_RX;
    return false;
  }

  /* The transmitter has settled. A write starts the first frame, there is no
     timer for it in the engine. The settings are made at the end of the wait,
     a CH572 does not send at 2Mbit/s if the rate is selected much earlier.*/
  radio_wait_until(radiop->command - TICKS(TX_SETUP_US));
  radiop->step = BLE_RADIO_LLD_TX;
  radio_set_rate(op);
  radio_release_turn();
  LL(2) = LL2_ALL;
  LL(3) = LL2_WATCHDOG | LL2_PACKETS;
  radio_fence();
  radio_wait_until(radiop->command);
  if ((HAL_LLD_GET_CNT_VALUE() - radiop->command) > TICKS(TX_TOLERANCE_US)) {
    return true;
  }
  LL(0) = LL0_TX;
  radio_set_watchdog(TX_DELAY_US + radio_air_time(radiop, op->first.tx_size) +
                     FRAME_MARGIN_US);

  return false;
}

/**
 * @brief   Serves a received packet, lock held.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @param[in] entry     counter value at the interrupt entry
 * @param[out] stsp     result of the operation if it ends here
 * @return              The operation state.
 * @retval false        if the operation continues or is not the current one any
 *                      more.
 * @retval true         if the operation ends.
 */
static RADIO_RAM bool radio_serve_packet(hal_ble_radio_driver_c *radiop,
                                         halcnt_t entry,
                                         ble_radio_status_t *stsp) {
  const uint8_t *frame = (const uint8_t *)radiop->buffer;
  const ble_radio_exchange_t *next;
  ble_radio_packet_t packet;
  ble_radio_time_t now;
  size_t size;
  bool current;

  radio_set_watchdog(0U);

  /* The interrupt comes at the end of the packet. The engine receives as many
     octets as the header tells, also if the length is wrong.*/
  size         = (size_t)frame[1] + BLE_RADIO_FRAME_HEADER_SIZE;
  now          = radio_update_time(radiop);
  packet.start = now - radio_air_time(radiop, size) -
                 ((radio_clock_count(radiop) + TICKS(1U) - 1U - entry) /
                  TICKS_PER_US);
#if CH5_RADIO_TYPE == 572U
  packet.rssi  = (int8_t)frame[size + 2U];
#else
  packet.rssi  = (int8_t)(uint8_t)(BB(12) >> 15);
#endif

  /* The CRC result is in the baseband and in the fourth octet after the
     payload, both must agree.*/
  packet.crc_ok = ((BB(BB_STATUS) & STATUS_CRC_ERROR) == 0U) &&
                  ((frame[size + 3U] & TRAILER_MASK) == TRAILER_GOOD) &&
                  (size <= BLE_RADIO_FRAME_HEADER_SIZE +
                           BLE_RADIO_MAX_PAYLOAD_SIZE) &&
                  (size <= radiop->exchange->rx_size);
  packet.frame  = radiop->exchange->rx;
  packet.size   = size <= radiop->exchange->rx_size ?
                  size : radiop->exchange->rx_size;
  if (packet.crc_ok) {
    radio_copy(radiop->exchange->rx, radiop->buffer, size);
  }

  _ble_radio_isr_reply_code_i(radiop, &packet, &next, &current);
  if (!current) {
    return false;
  }
  if (next == NULL) {
    *stsp = BLE_RADIO_STATUS_DONE;
    return true;
  }
  chDbgAssert((uintptr_t)next->tx >= CH5_RADIO_RAM_BASE, "frame not in RAM");

  if ((HAL_LLD_GET_CNT_VALUE() - entry) > TICKS(REPLY_LIMIT_US)) {
    *stsp = BLE_RADIO_STATUS_LATE;
    return true;
  }

#if CH5_RADIO_TYPE == 572U
  /* This engine does not drop a late reply, it sends it later than it must. It
     is too late if the transmitter is on already. The time above cannot tell,
     the delay of this interrupt is not in it.*/
  if ((LL(20) & LL20_ON) != 0U) {
    *stsp = BLE_RADIO_STATUS_LATE;
    return true;
  }
#endif

  /* The engine sends the frame at its own time after the packet. If this
     interrupt was late as well then it can still drop the frame and the
     watchdog ends the operation. A CH572 does not drop it.*/
  radiop->exchange = next;
  radiop->step     = BLE_RADIO_LLD_REPLY;
  LL(30) = (uint32_t)(uintptr_t)next->tx;
  radio_set_watchdog(BLE_RADIO_TURNAROUND_TIME +
                     radio_air_time(radiop, next->tx_size) + FRAME_MARGIN_US);
  radio_release_turn();

  return false;
}

/**
 * @brief   Serves the end of a frame sent.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @param[in] events    packet events, all of them
 * @param[out] stsp     result of the operation if it ends here
 * @return              The operation state.
 * @retval false        if the operation continues.
 * @retval true         if the operation ends.
 */
static RADIO_RAM bool radio_serve_sent(hal_ble_radio_driver_c *radiop,
                                       uint32_t events,
                                       ble_radio_status_t *stsp) {

  radio_hold_turn();
  if (radiop->exchange->rx == NULL) {
    *stsp = BLE_RADIO_STATUS_DONE;
    return true;
  }

  /* The interrupt was held off until the end of the answer, that packet is
     lost.*/
  if (events != radiop->tx_event) {
    *stsp = BLE_RADIO_STATUS_LATE;
    return true;
  }

  /* The engine is already changing its direction.*/
  radio_expect_packet(radiop);
  radio_set_watchdog(BLE_RADIO_TURNAROUND_TIME + SYNC_US + IRQ_DELAY_US);

  return false;
}

/**
 * @brief   Serves the watchdog without a packet event.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @param[out] stsp     result of the operation if it ends here
 * @return              The operation state.
 * @retval false        if the operation continues.
 * @retval true         if the operation ends.
 */
static RADIO_RAM bool radio_serve_watchdog(hal_ble_radio_driver_c *radiop,
                                           ble_radio_status_t *stsp) {

  if (radiop->step != BLE_RADIO_LLD_RX) {
    /* The engine drops a reply that is released too late, except on a CH572.
       The first frame has no such limit.*/
    *stsp = radiop->step == BLE_RADIO_LLD_REPLY ? BLE_RADIO_STATUS_LATE :
                                              BLE_RADIO_STATUS_FAILURE;
    return true;
  }

  if (radiop->synced) {
    /* It was not a packet.*/
    radiop->synced = false;
    BB(BB_STATUS) = STATUS_SYNC;
  }
  else if ((BB(BB_STATUS) & STATUS_SYNC) != 0U) {
    /* A packet is coming in, it began in the window or up to
       BLE_RADIO_TIME_ERROR later.*/
    radiop->synced = true;
    radio_set_watchdog(radio_air_time(radiop, LONGEST_FRAME));
    return false;
  }
  if ((radiop->exchange->tx == NULL) && radio_set_window(radiop)) {
    return false;
  }
  *stsp = BLE_RADIO_STATUS_TIMEOUT;

  return true;
}

/**
 * @brief   Samples the transmitter tuning at one point.
 *
 * @param[in] index     offset of the point
 * @param[out] samplep  value in the format of RF14
 * @return              The operation result.
 * @retval false        if the transceiver does not respond.
 * @retval true         if the sample is valid.
 */
static bool radio_tune_point(uint32_t index, uint32_t *samplep) {
  const uint32_t done = 3U << 25;
  halcnt_t start;

  RF(1) &= ~1U;
  RF(14) = (RF(14) & ~0x1FF00U) | ((0xBFU + index) << 8);
  RF(1) |= 1U;
  start = HAL_LLD_GET_CNT_VALUE();
  LL(LL_WATCHDOG) = TIMER_US(4000U);
  while ((RF(36) & done) != done) {
    /* The second limit works also if the engine has no clock. The thread can
       have been preempted, so the state decides.*/
    if ((LL(LL_WATCHDOG) == 0U) ||
        ((HAL_LLD_GET_CNT_VALUE() - start) >= TICKS(4100U))) {
      if ((RF(36) & done) == done) {
        break;
      }
      return false;
    }
  }
  *samplep = (RF(36) & 0x3FU) | (((RF(37) >> 10) & 0x7FU) << 24);

  return true;
}

/**
 * @brief   Writes the transmitter tuning table.
 * @details The first 82 entries of four bits correct the coarse value and step
 *          through the channels. The next ones correct the gain and step
 *          through the coarse values, those above the middle come first and
 *          have the highest bit set.
 *
 * @param[in] low       first sample
 * @param[in] middle    middle sample
 * @param[in] high      last sample
 * @return              The operation result.
 * @retval false        if the samples do not make a curve.
 * @retval true         if the table is written.
 */
static bool radio_set_tuning(uint32_t low, uint32_t middle, uint32_t high) {
  int32_t coarse_low  = (int32_t)(low & 0x3FU) - (int32_t)(middle & 0x3FU);
  int32_t coarse_high = (int32_t)(middle & 0x3FU) - (int32_t)(high & 0x3FU);
  int32_t gain_low    = (int32_t)(low >> 24) - (int32_t)(middle >> 24);
  int32_t gain_high   = (int32_t)(middle >> 24) - (int32_t)(high >> 24);
  uint32_t entry, word = 0U;
  int32_t i;

  /* They are divisors.*/
  if ((coarse_low <= 0) || (coarse_high <= 0)) {
    return false;
  }
  for (i = 0; i < 104; i++) {
    if (i < 40) {
      entry = (uint32_t)((coarse_low * (39 - i)) / 39);
    }
    else if (i < 82) {
      entry = (uint32_t)((coarse_high * (i - 39)) / 40);
    }
    else if (i < 92) {
      entry = 8U | (uint32_t)((gain_high * (92 - i)) / coarse_high);
    }
    else if (i < 103) {
      entry = (uint32_t)((gain_low * (i - 92)) / coarse_low);
    }
    else {
      entry = 0U;
    }

    word |= (entry & 0xFU) << (4U * ((uint32_t)i & 7U));
    if (((uint32_t)i & 7U) == 7U) {
      RF(40U + ((uint32_t)i / 8U)) = word;
      word = 0U;
    }
  }

  return true;
}

/**
 * @brief   Calibrates the transmitter and the receiver filter.
 * @details It takes up to 17 milliseconds if the transceiver does not respond.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @return              The operation result.
 * @retval false        if the transceiver does not respond.
 * @retval true         if the radio is calibrated.
 */
static bool radio_calibrate(hal_ble_radio_driver_c *radiop) {
  uint32_t low, middle, high;
  halcnt_t start;
  bool ok;

  /* Transmitter. The last point stays selected.*/
  radio_set_mode(LL20_TUNE);
  RF(1) &= ~0x100U;
  RF(10) &= ~0x1000U;
  RF(11) &= ~0x10U;
  RF(2) |= 0x20000U;
  RF(1) |= 0x10U;
  ok = radio_tune_point(0U, &low) && radio_tune_point(TUNE_HIGH, &high) &&
       radio_tune_point(TUNE_MIDDLE, &middle);
#if CH5_RADIO_TYPE == 585U
  if (ok) {
    uint32_t unused;

    ok = radio_tune_point(TUNE_LAST, &unused);
  }
#endif
  ok = ok && radio_set_tuning(low, middle, high);
  RF(1) &= ~0x11U;
  RF(10) |= 0x1000U;
  RF(11) |= 0x10U;
  if (!ok) {
    RF(1) |= 0x100U;
    return false;
  }
  RF(14) = (RF(14) & ~0x7F00003FU) | middle;
  RF(1) |= 0x100U;

  /* Receiver filter. The sample is also good if the engine timer expires
     before the transceiver signals the end.*/
  RF(20) &= ~0x10000U;
  RF(2) |= 0x200000U;
  RF(3) |= 0x10U;
  RF(3) &= ~0x10U;
  radio_pause();
  RF(3) |= 0x10U;
  RF(1) |= 0x1000U;
  start = HAL_LLD_GET_CNT_VALUE();
  LL(LL_WATCHDOG) = TIMER_US(50U);
  while ((LL(LL_WATCHDOG) != 0U) && ((RF(39) & 0x100U) == 0U)) {
    if ((HAL_LLD_GET_CNT_VALUE() - start) >= TICKS(100U)) {
      /* The engine has no clock, or this thread has been preempted.*/
      ok = (LL(LL_WATCHDOG) == 0U) || ((RF(39) & 0x100U) != 0U);
      break;
    }
  }
  if (ok) {
    radio_pause();
    radiop->filter = (uint8_t)(RF(39) & 0x1FU);
    RF(20) = (RF(20) & ~0x1FU) | 0x10000U | radiop->filter;
  }
  else {
    RF(20) |= 0x10000U;
  }
  RF(2) &= ~0x200000U;
  if (!ok) {
    return false;
  }
  RF(22) &= ~0x10000U;
  RF(2) |= 0x10000U;
  RF(3) &= ~0x100U;
  RF(1) &= ~0x10000U;
  RF(3) |= 0x100U;
  RF(1) |= 0x10000U;

  return true;
}

/**
 * @brief   Applies the transmit power of a configuration.
 *
 * @param[in] config    pointer to the @p hal_ble_radio_config_t structure
 */
static void radio_set_power(const hal_ble_radio_config_t *config) {
  unsigned i = (sizeof power_levels / sizeof power_levels[0]) - 1U;
  uint32_t code;

  while ((i > 0U) && (power_levels[i].dbm > config->tx_power)) {
    i--;
  }
  code = power_levels[i].code;

#if CH5_RADIO_TYPE != 572U
  /* Bias for the power.*/
  RF(23) = (RF(23) & ~(7U << 24)) |
           ((code > 58U ? 7U : (code > 34U ? 5U : (code > 26U ? 3U : 1U))) <<
            24);
#endif
#if CH5_RADIO_TYPE == 585U
  RF(12) = (RF(12) & ~0x76666600U) | (code > 21U ? 0x20600000U : 0x12466000U);
#endif
  BB(BB_TX) = (BB(BB_TX) & ~TX_POWER_MASK) | TX_ENABLE |
              (code << TX_POWER_POS);
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if CH5_BLE_RADIO_USE_RADIO1 || defined(__DOXYGEN__)
/**
 * @brief   Link engine interrupt handler.
 *
 * @isr
 */
RADIO_RAM CH_IRQ_HANDLER(CH5_LLE_HANDLER) {

  CH_IRQ_PROLOGUE();
  ble_radio_lld_serve_interrupt(&BLERADIOD1);
  CH_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level radio driver initialization.
 *
 * @notapi
 */
void ble_radio_lld_init(void) {

#if CH5_BLE_RADIO_USE_RADIO1
  bleradioObjectInit(&BLERADIOD1);
  BLERADIOD1.step           = BLE_RADIO_LLD_IDLE;
  BLERADIOD1.exchange       = NULL;
  BLERADIOD1.clock[0].count = 0U;
  BLERADIOD1.clock[0].time  = 0U;
  BLERADIOD1.clock_updates  = 0U;
#endif
}

/**
 * @brief   Calibrates and enables the radio.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the radio is ready.
 * @retval HAL_RET_HW_FAILURE   if the transceiver does not respond.
 *
 * @notapi
 */
msg_t ble_radio_lld_start(hal_ble_radio_driver_c *radiop) {
  unsigned i;
  bool ok;

  radio_quiesce(radiop);

  /* Link engine and baseband, these settings are lost with the power.*/
  for (i = 0U; i < 8U; i++) {
    LL(5U + (2U * i)) = engine_timing[i];
  }
  LL(21) = 0U;
  LL(1) = (LL(1) & ~LL1_START_MASK) | (START_DELAY << 16);
#if CH5_RADIO_TYPE == 585U
  RF(15) = (RF(15) & ~0xE700F000U) | 0x42009000U;
  RF(18) &= ~0x70000U;
  RF(19) &= ~0x30077U;
  RF(23) &= ~0x770000U;
#endif
  RF(10) = 0x480U;
#if CH5_RADIO_TYPE == 572U
  /* CRC polynomials, the offset of the receiver filter and the timing of the
     replies.*/
  BB(2) = (BB(2) & 0xFF000000U) | 0x80032DU;
  BB(23) = (BB(23) & 0xFF000000U) | 0x80032DU;
  RF(18) &= ~(1U << 17);
  RF(20) = (RF(20) & ~(7U << 8)) | (3U << 8);
  BB(14) = 0x2071FU;
  BB(15) = 0x50U;
#else
  BB(0) |= BB0_START_TX;
  BB(13) = 0x50U;
  BB(15) = 0x2020CU;
  BB(4) = (BB(4) & ~0x3FU) | 14U;
  BB(BB_STATUS) = 0x3FFU;
#endif
  radio_set_power((const hal_ble_radio_config_t *)radiop->config);

  ok = radio_calibrate(radiop);
  radio_quiesce(radiop);
  if (!ok) {
    return HAL_RET_HW_FAILURE;
  }
  RF(15) &= ~(1U << 29);

  /* A thread that gets in between would delay the alarm.*/
  chSysLock();
  radio_follow_counter(radiop);
  chSysUnlock();
  pficEnableVector(CH5_LLE_NUMBER, CH5_IRQ_RADIO_PRIORITY);

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Disables the radio.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 *
 * @notapi
 */
void ble_radio_lld_stop(hal_ble_radio_driver_c *radiop) {

  pficDisableVector(CH5_LLE_NUMBER);
  radio_quiesce(radiop);
  pficClearPending(CH5_LLE_NUMBER);
}

/**
 * @brief   Checks and applies a configuration.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @param[in] config    pointer to the @p hal_ble_radio_config_t structure or
 *                      @p NULL for the default one
 * @return              A pointer to the configuration.
 * @retval NULL         if an operation is active.
 *
 * @notapi
 */
const hal_ble_radio_config_t *ble_radio_lld_setcfg(
                                       hal_ble_radio_driver_c *radiop,
                                       const hal_ble_radio_config_t *config) {
  syssts_t sts;

  if (config == NULL) {
    config = &default_config;
  }

  /* An operation can start from an interrupt and uses the same registers.
     Before the start they are not yet set up.*/
  sts = chSysGetStatusAndLockX();
  if (radiop->state == HAL_DRV_STATE_ACTIVE) {
    config = NULL;
  }
  else if (radiop->state != HAL_DRV_STATE_STARTING) {
    radio_set_power(config);
  }
  chSysRestoreStatusX(sts);

  return config;
}

/**
 * @brief   Selects one of the pre-defined radio configurations.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @param[in] cfgnum    driver configuration number
 * @return              The configuration pointer.
 * @retval NULL         if the configuration does not exist.
 *
 * @notapi
 */
const hal_ble_radio_config_t *ble_radio_lld_selcfg(
                                       hal_ble_radio_driver_c *radiop,
                                       unsigned cfgnum) {

#if BLE_RADIO_USE_CONFIGURATIONS == TRUE
  extern const ble_radio_configurations_t ble_radio_configurations;

  if (cfgnum >= ble_radio_configurations.cfgsnum) {
    return NULL;
  }

  return ble_radio_lld_setcfg(radiop, &ble_radio_configurations.cfgs[cfgnum]);
#else

  if (cfgnum > 0U) {
    return NULL;
  }

  return ble_radio_lld_setcfg(radiop, NULL);
#endif
}

/**
 * @brief   Notification of a callback change.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @param[in] cb        new callback or @p NULL
 *
 * @notapi
 */
void ble_radio_lld_set_callback(hal_ble_radio_driver_c *radiop, drv_cb_t cb) {

  /* The events of the hardware do not depend on the callback.*/
  (void)radiop;
  (void)cb;
}

/**
 * @brief   Starts an operation.
 * @note    The radio is idle. Whether the start time has passed is decided
 *          here, the interrupt handler does the rest also in that case.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @param[in] op        pointer to the @p ble_radio_operation_t structure
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the operation is scheduled.
 * @retval HAL_RET_INV_ARG      if the frame is not in RAM.
 *
 * @notapi
 */
RADIO_RAM msg_t ble_radio_lld_start_operation(hal_ble_radio_driver_c *radiop,
                                          const ble_radio_operation_t *op) {
  bool sends = op->first.tx != NULL;
  ble_radio_time_t now;
  int32_t left;
  uint32_t lead;

  /* The engine cannot read the flash memory.*/
  if (sends && ((uintptr_t)op->first.tx < CH5_RADIO_RAM_BASE)) {
    return HAL_RET_INV_ARG;
  }

  radiop->exchange = &op->first;
  radiop->step     = BLE_RADIO_LLD_WAIT;
  radiop->synced   = false;

  BB(BB_STATUS) = STATUS_CRC_ERROR | STATUS_SYNC;
  RF(11) &= ~2U;
  radio_set_link(radiop, op);
  LL(31) = (uint32_t)(uintptr_t)radiop->buffer;

  if (sends) {
    LL(30) = (uint32_t)(uintptr_t)op->first.tx;
    lead = TX_DELAY_US + TX_SETTLE_US + IRQ_DELAY_US + TX_COMPUTE_US;
  }
  else {
    /* The window is counted from its lead, longer ones than the time can
       express are cut. The access address of a packet that begins at the end
       still belongs to it.*/
    lead = RX_DELAY_US + IRQ_DELAY_US + RX_COMPUTE_US;
    radiop->window = op->window < WINDOW_MAX_US ? op->window : WINDOW_MAX_US;
    radiop->window += lead + SYNC_US + WINDOW_MARGIN_US;
  }

  /* What is in the past is decided here, once. Half a turn of the time later
     the same start would be in the future.*/
  now  = radio_update_time(radiop);
  left = (int32_t)(op->start - now);
  radiop->time = left > (int32_t)lead ? op->start - lead : now;
  if (sends) {
    radiop->begin = left < 0 ? now : op->start;
  }
  else {
    radiop->begin = op->start - lead;
  }

  /* Without a packet to receive there is no sequence.*/
  if (sends && (op->first.rx == NULL)) {
    radiop->tx_event = LL2_TX_DONE;
    radiop->rx_event = 0U;
  }
  else {
    radiop->tx_event = sends ? LL2_TX_SENT : LL2_RX_SENT;
    radiop->rx_event = sends ? LL2_TX_RECEIVED : LL2_RX_RECEIVED;
    LL(1) |= LL1_AUTO;
  }

  /* The alarm of the idle radio is disarmed before its event is cleared, it
     could come after that otherwise.*/
  LL(LL_ALARM) = 0U;
  LL(2) = LL2_ALL;
  LL(3) = LL2_ALARM;
  radio_fence();
  if (!radio_set_alarm(radiop)) {
    LL(LL_ALARM) = TIMER_US(1U);
  }

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Stops the operation in progress.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 *
 * @notapi
 */
RADIO_RAM void ble_radio_lld_stop_operation(hal_ble_radio_driver_c *radiop) {

  radio_quiesce(radiop);
  radio_follow_counter(radiop);
}

/**
 * @brief   Returns the current time.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 * @return              The time in microseconds.
 *
 * @notapi
 */
RADIO_RAM ble_radio_time_t ble_radio_lld_get_time(
                                       hal_ble_radio_driver_c *radiop) {
  uint32_t updates;
  halcnt_t ticks;
  ble_radio_time_t now;

  /* An interrupt can move the reference between the two reads.*/
  do {
    updates = radiop->clock_updates;
    now     = radiop->clock[updates & 1U].time;
    ticks   = HAL_LLD_GET_CNT_VALUE() - radiop->clock[updates & 1U].count;
  } while (updates != radiop->clock_updates);

  return now + (ticks / TICKS_PER_US);
}

/**
 * @brief   Serves the interrupt of the link engine.
 *
 * @param[in] radiop    pointer to the @p hal_ble_radio_driver_c object
 *
 * @notapi
 */
RADIO_RAM void ble_radio_lld_serve_interrupt(hal_ble_radio_driver_c *radiop) {
  halcnt_t entry = HAL_LLD_GET_CNT_VALUE();
  ble_radio_status_t status = BLE_RADIO_STATUS_FAILURE;
  uint32_t flags, events;
  bool end;

  chSysLockFromISR();

  /* The events are read under the lock. A stop or a start clears them, so they
     belong to the current operation, or to the alarm of the idle radio.*/
  flags = LL(2) & LL(3) & LL2_ALL;
  LL(2) = flags;
  radio_fence();
  if ((flags == 0U) || (radiop->state != HAL_DRV_STATE_ACTIVE)) {
    if (flags != 0U) {
      /* The driver is being stopped but the operation is not yet. It must
         not go on, the engine would send again.*/
      if (radiop->step != BLE_RADIO_LLD_IDLE) {
        radio_quiesce(radiop);
      }
      radio_follow_counter(radiop);
    }
    chSysUnlockFromISR();
    return;
  }

  events = flags & LL2_PACKETS;
  if ((flags & LL2_ALARM) != 0U) {
    end = radio_serve_alarm(radiop, &status);
  }
  else if (((radiop->step == BLE_RADIO_LLD_TX) ||
            (radiop->step == BLE_RADIO_LLD_REPLY)) &&
           ((events & radiop->tx_event) != 0U)) {
    end = radio_serve_sent(radiop, events, &status);
  }
  else if ((radiop->step == BLE_RADIO_LLD_RX) && (events != 0U) &&
           (events == radiop->rx_event)) {
    end = radio_serve_packet(radiop, entry, &status);
  }
  else if (events == 0U) {
    end = radio_serve_watchdog(radiop, &status);
  }
  else {
    /* The engine is not in the direction that the driver expects. It received
       again if it dropped a reply, a CH572 does not drop one.*/
    if (radiop->step == BLE_RADIO_LLD_REPLY) {
      status = BLE_RADIO_STATUS_LATE;
    }
    end = true;
  }

  if (end) {
    radio_quiesce(radiop);
    radio_follow_counter(radiop);
    _ble_radio_isr_end_code_i(radiop, status);
  }
  chSysUnlockFromISR();
}

#endif /* HAL_USE_BLE_RADIO == TRUE */

/** @} */
