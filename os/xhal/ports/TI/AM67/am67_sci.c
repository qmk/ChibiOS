/*
    T3 Gemstone - Copyright (C) 2026 T3 Foundation (https://t3vakfi.org).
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
 * @file    TI/AM67/am67_sci.c
 * @brief   AM67 TI-SCI client source.
 *
 * @addtogroup HAL
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @name    Secure proxy thread registers
 * @{
 */
#define SEC_PROXY_RT_STATUS(t)                                              \
  (*(volatile uint32_t *)(AM67_SEC_PROXY_RT_BASE +                          \
                          ((t) * AM67_SEC_PROXY_THREAD_STRIDE)))

#define SEC_PROXY_DATA(t, off)                                              \
  (*(volatile uint32_t *)(AM67_SEC_PROXY_DATA_BASE +                        \
                          ((t) * AM67_SEC_PROXY_THREAD_STRIDE) + (off)))

#define SEC_PROXY_STATUS_ERROR              (1U << 31)
#define SEC_PROXY_STATUS_CNT_MASK           0xFFU
/** @} */

/**
 * @name    TI-SCI message header
 * @{
 */
#define SCI_MSG_SET_DEVICE_STATE            0x0200U
#define SCI_MSG_GET_DEVICE_STATE            0x0201U
#define SCI_MSG_SET_CLOCK_STATE             0x0100U
#define SCI_MSG_GET_CLOCK_FREQ              0x010EU

#define SCI_HDR_TYPE_MASK                   0xFFFFU
#define SCI_HDR_SEQ_SHIFT                   24U
#define SCI_HDR_SEQ_MASK                    0xFFU

#define SCI_FLAG_REQ_ACK_ON_PROCESSED       (1U << 1)
#define SCI_FLAG_RESP_ACK                   (1U << 1)
#define SCI_FLAG_DEVICE_EXCLUSIVE           (1U << 10)

/** @brief Clock identifier value reserved by the protocol.*/
#define SCI_CLKID_EXTENDED                  255U
/** @} */

/**
 * @brief   Message length in words, the whole thread data window is written.
 */
#define SCI_MSG_WORDS                                                       \
  (((AM67_SEC_PROXY_DATA_LAST - AM67_SEC_PROXY_DATA_FIRST) / 4U) + 1U)

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Sequence number of the next request.
 */
static uint8_t sci_seq;

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Clears a message and builds its request header.
 * @note    The sequence number is consumed here.
 *
 * @param[out] msg      message words
 * @param[in] type      message type
 * @param[in] flags     request flags
 */
static void sci_init_msg(uint32_t *msg, uint32_t type, uint32_t flags) {
  uint32_t i;

  for (i = 0U; i < SCI_MSG_WORDS; i++) {
    msg[i] = 0U;
  }

  /* Header: type in the low half word, then the host and the sequence.*/
  msg[0] = type |
           ((uint32_t)AM67_SCI_HOST_ID << 16) |
           ((uint32_t)sci_seq << SCI_HDR_SEQ_SHIFT);
  msg[1] = flags;

  sci_seq++;
}

/**
 * @brief   Reads one message from the inbound thread, which pops it.
 *
 * @param[out] msg      message words
 */
static void sci_read_msg(uint32_t *msg) {
  uint32_t i, off;

  off = AM67_SEC_PROXY_DATA_FIRST;
  for (i = 0U; i < SCI_MSG_WORDS; i++) {
    msg[i] = SEC_PROXY_DATA(AM67_SEC_PROXY_RX_THREAD, off);
    off += 4U;
  }
}

/**
 * @brief   Discards everything waiting on the inbound thread.
 * @details Leftovers come from an earlier call that timed out or from a
 *          previous boot, where the sequence numbers started from zero too.
 */
static void sci_drain(void) {
  uint32_t msg[SCI_MSG_WORDS];
  uint32_t i;

  for (i = 0U; i < AM67_SCI_TIMEOUT_LOOPS; i++) {
    uint32_t status = SEC_PROXY_RT_STATUS(AM67_SEC_PROXY_RX_THREAD);

    if (((status & SEC_PROXY_STATUS_ERROR) != 0U) ||
        ((status & SEC_PROXY_STATUS_CNT_MASK) == 0U)) {
      break;
    }
    sci_read_msg(msg);
  }
}

/**
 * @brief   Performs one request and response exchange.
 * @details The whole data window is written on every request: the proxy
 *          sends when the last register is written, and the registers the
 *          message does not use have to be cleared rather than left holding
 *          the previous message.
 *          Answers that do not carry the type and the sequence number of
 *          the request are discarded and the wait goes on until the
 *          timeout.
 *
 * @param[in,out] msg   message words, request in, response out
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the matching answer has been received.
 * @retval MSG_TIMEOUT          if no matching answer arrived in time.
 * @retval HAL_RET_HW_FAILURE   if the proxy reported an error.
 */
static msg_t sci_transfer(uint32_t *msg) {
  uint32_t i, off, hdr, status;

  /* Waiting for room on the outbound thread.*/
  for (i = 0U; i < AM67_SCI_TIMEOUT_LOOPS; i++) {
    status = SEC_PROXY_RT_STATUS(AM67_SEC_PROXY_TX_THREAD);
    if ((status & SEC_PROXY_STATUS_ERROR) != 0U) {
      return HAL_RET_HW_FAILURE;
    }
    if ((status & SEC_PROXY_STATUS_CNT_MASK) != 0U) {
      break;
    }
  }
  if (i >= AM67_SCI_TIMEOUT_LOOPS) {
    return MSG_TIMEOUT;
  }

  sci_drain();

  hdr = msg[0];
  off = AM67_SEC_PROXY_DATA_FIRST;
  for (i = 0U; i < SCI_MSG_WORDS; i++) {
    SEC_PROXY_DATA(AM67_SEC_PROXY_TX_THREAD, off) = msg[i];
    off += 4U;
  }

  /* Waiting for the answer to this very request.*/
  for (i = 0U; i < AM67_SCI_TIMEOUT_LOOPS; i++) {
    status = SEC_PROXY_RT_STATUS(AM67_SEC_PROXY_RX_THREAD);
    if ((status & SEC_PROXY_STATUS_ERROR) != 0U) {
      return HAL_RET_HW_FAILURE;
    }
    if ((status & SEC_PROXY_STATUS_CNT_MASK) == 0U) {
      continue;
    }

    sci_read_msg(msg);
    if (((msg[0] & SCI_HDR_TYPE_MASK) == (hdr & SCI_HDR_TYPE_MASK)) &&
        ((msg[0] >> SCI_HDR_SEQ_SHIFT) == (hdr >> SCI_HDR_SEQ_SHIFT))) {
      return HAL_RET_SUCCESS;
    }
  }

  return MSG_TIMEOUT;
}

/**
 * @brief   Converts the acknowledgement of a response to a status.
 *
 * @param[in] msg       response message words
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the device manager accepted the request.
 * @retval HAL_RET_HW_FAILURE   if the device manager refused it.
 */
static msg_t sci_ack(const uint32_t *msg) {

  return ((msg[1] & SCI_FLAG_RESP_ACK) != 0U) ? HAL_RET_SUCCESS :
                                                HAL_RET_HW_FAILURE;
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Sets the power state of a device.
 * @details The message is assembled by hand rather than through a packed
 *          structure: the wire format is a little endian byte stream and
 *          the core is little endian, so the field placement below is the
 *          layout, with nothing left to a compiler's packing rules.
 * @note    Calls must be serialized by the caller, it can be used before
 *          @p chSysInit().
 *
 * @param[in] devid     TI-SCI device identifier
 * @param[in] state     one of @p AM67_SCI_DEV_STATE_xxx
 * @param[in] exclusive claims the device, no other host may then hold it
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the device manager accepted the request.
 * @retval HAL_RET_HW_FAILURE   if the device manager refused the request.
 * @retval MSG_TIMEOUT          if no answer arrived.
 *
 * @special
 */
msg_t sciDeviceSetState(uint32_t devid, uint32_t state, bool exclusive) {
  uint32_t msg[SCI_MSG_WORDS];
  uint32_t flags;
  msg_t ret;

  flags = SCI_FLAG_REQ_ACK_ON_PROCESSED;
  if (exclusive) {
    flags |= SCI_FLAG_DEVICE_EXCLUSIVE;
  }

  sci_init_msg(msg, SCI_MSG_SET_DEVICE_STATE, flags);
  msg[2] = devid;
  msg[3] = 0U;
  msg[4] = state & 0xFFU;

  ret = sci_transfer(msg);
  if (ret != HAL_RET_SUCCESS) {
    return ret;
  }

  /* The response carries no payload, the acknowledgement is in the flags.*/
  return sci_ack(msg);
}

/**
 * @brief   Reads back the power state of a device.
 * @note    Calls must be serialized by the caller, it can be used before
 *          @p chSysInit().
 *
 * @param[in] devid         TI-SCI device identifier
 * @param[out] programmed   state this host asked for, one of
 *                          @p AM67_SCI_DEV_STATE_xxx
 * @param[out] current      state the device is actually in, one of
 *                          @p AM67_SCI_DEV_CURRENT_xxx, which is a different
 *                          encoding from the programmed one
 * @param[out] resets       reset lines still asserted on the device, a
 *                          powered device held in reset does not answer,
 *                          can be @p NULL if not needed
 * @return                  The operation status.
 * @retval HAL_RET_SUCCESS      if the state has been read.
 * @retval HAL_RET_HW_FAILURE   if the device manager refused the request.
 * @retval MSG_TIMEOUT          if no answer arrived.
 *
 * @special
 */
msg_t sciDeviceGetState(uint32_t devid, uint32_t *programmed,
                        uint32_t *current, uint32_t *resets) {
  uint32_t msg[SCI_MSG_WORDS];
  msg_t ret;

  chDbgCheck((programmed != NULL) && (current != NULL));

  sci_init_msg(msg, SCI_MSG_GET_DEVICE_STATE, SCI_FLAG_REQ_ACK_ON_PROCESSED);
  msg[2] = devid;

  ret = sci_transfer(msg);
  if (ret != HAL_RET_SUCCESS) {
    return ret;
  }
  ret = sci_ack(msg);
  if (ret != HAL_RET_SUCCESS) {
    return ret;
  }

  /* Response payload: context loss count, resets, then the two states
     packed into the following word.*/
  if (resets != NULL) {
    *resets = msg[3];
  }
  *programmed = msg[4] & 0xFFU;
  *current = (msg[4] >> 8) & 0xFFU;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Sets the state of one of a device's clocks.
 * @note    Calls must be serialized by the caller, it can be used before
 *          @p chSysInit().
 *
 * @param[in] devid     TI-SCI device identifier
 * @param[in] clkid     clock index within that device, below 255 which the
 *                      protocol reserves
 * @param[in] state     one of @p AM67_SCI_CLK_STATE_xxx
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the device manager accepted the request.
 * @retval HAL_RET_HW_FAILURE   if the device manager refused the request.
 * @retval MSG_TIMEOUT          if no answer arrived.
 *
 * @special
 */
msg_t sciClockSetState(uint32_t devid, uint32_t clkid, uint32_t state) {
  uint32_t msg[SCI_MSG_WORDS];
  msg_t ret;

  chDbgCheck(clkid < SCI_CLKID_EXTENDED);

  sci_init_msg(msg, SCI_MSG_SET_CLOCK_STATE, SCI_FLAG_REQ_ACK_ON_PROCESSED);
  msg[2] = devid;
  msg[3] = (clkid & 0xFFU) | ((state & 0xFFU) << 8);

  ret = sci_transfer(msg);
  if (ret != HAL_RET_SUCCESS) {
    return ret;
  }

  return sci_ack(msg);
}

/**
 * @brief   Requests one of a device's clocks unconditionally.
 * @note    Calls must be serialized by the caller, it can be used before
 *          @p chSysInit().
 *
 * @param[in] devid     TI-SCI device identifier
 * @param[in] clkid     clock index within that device
 * @return              The operation status, see @p sciClockSetState().
 *
 * @special
 */
msg_t sciClockOn(uint32_t devid, uint32_t clkid) {

  return sciClockSetState(devid, clkid, AM67_SCI_CLK_STATE_REQ);
}

/**
 * @brief   Reads the frequency a device's clock is actually running at.
 * @note    Only the low word is reported, every clock this driver cares
 *          about is well under 4 GHz.
 * @note    Calls must be serialized by the caller, it can be used before
 *          @p chSysInit().
 *
 * @param[in] devid     TI-SCI device identifier
 * @param[in] clkid     clock index within that device, below 255 which the
 *                      protocol reserves
 * @param[out] freq     frequency in Hz
 * @return              The operation status.
 * @retval HAL_RET_SUCCESS      if the frequency has been read.
 * @retval HAL_RET_HW_FAILURE   if the device manager refused the request.
 * @retval MSG_TIMEOUT          if no answer arrived.
 *
 * @special
 */
msg_t sciClockGetFreq(uint32_t devid, uint32_t clkid, uint32_t *freq) {
  uint32_t msg[SCI_MSG_WORDS];
  msg_t ret;

  chDbgCheck((freq != NULL) && (clkid < SCI_CLKID_EXTENDED));

  sci_init_msg(msg, SCI_MSG_GET_CLOCK_FREQ, SCI_FLAG_REQ_ACK_ON_PROCESSED);
  msg[2] = devid;
  msg[3] = clkid & 0xFFU;

  ret = sci_transfer(msg);
  if (ret != HAL_RET_SUCCESS) {
    return ret;
  }
  ret = sci_ack(msg);
  if (ret != HAL_RET_SUCCESS) {
    return ret;
  }

  *freq = msg[2];

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Claims a device and powers it up.
 * @note    Calls must be serialized by the caller, it can be used before
 *          @p chSysInit().
 *
 * @param[in] devid     TI-SCI device identifier
 * @return              The operation status, see @p sciDeviceSetState().
 *
 * @special
 */
msg_t sciDeviceOn(uint32_t devid) {

  return sciDeviceSetState(devid, AM67_SCI_DEV_STATE_ON, true);
}

/**
 * @brief   Releases a device.
 * @note    Calls must be serialized by the caller, it can be used before
 *          @p chSysInit().
 *
 * @param[in] devid     TI-SCI device identifier
 * @return              The operation status, see @p sciDeviceSetState().
 *
 * @special
 */
msg_t sciDeviceOff(uint32_t devid) {

  return sciDeviceSetState(devid, AM67_SCI_DEV_STATE_OFF, false);
}

/** @} */
