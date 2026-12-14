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
 * @file    USBHSv2/wch_usbhs.h
 * @brief   WCH USBHS (second generation) registers layout header.
 * @details Device mode registers of the high speed USB controller of the
 *          CH32V205, as described in its reference manual, chapter 22. Other
 *          WCH devices have a controller of the same name, their manuals
 *          have not been checked against this layout.
 * @note    This is not the USBHS controller of CH32V305/V307, which has a
 *          different registers model.
 *
 * @addtogroup USB
 * @{
 */

#ifndef WCH_USBHS_H
#define WCH_USBHS_H

/**
 * @brief   Number of the available endpoints.
 * @details This value does not include the endpoint 0 which is always present.
 */
#define USB_ENDPOINTS_NUMBER            7

/**
 * @brief   Receive side registers of an endpoint.
 */
typedef struct {
  /**
   * @brief   Size of the last received packet.
   */
  volatile uint16_t         RX_LEN;
  /**
   * @brief   Total reception size, burst mode only, not present on EP0.
   */
  volatile uint16_t         R_SIZE;
} wch_usbhs_rx_t;

/**
 * @brief   Transmit size and control registers of an endpoint.
 */
typedef struct {
  /**
   * @brief   Size of the packet to be transmitted.
   */
  volatile uint16_t         T_LEN;
  /**
   * @brief   Transmit side control.
   */
  volatile uint8_t          TX_CTRL;
  /**
   * @brief   Receive side control.
   */
  volatile uint8_t          RX_CTRL;
} wch_usbhs_ep_t;

/**
 * @brief   Type of the WCH USBHS registers block, device mode.
 */
typedef struct {
  volatile uint8_t          CTRL;               /* 0x00 */
  volatile uint8_t          BASE_MODE;          /* 0x01 */
  volatile uint8_t          INT_EN;             /* 0x02 */
  volatile uint8_t          DEV_AD;             /* 0x03 */
  volatile uint8_t          WAKE_CTRL;          /* 0x04 */
  volatile uint8_t          TEST_MODE;          /* 0x05 */
  volatile uint16_t         LPM_DATA;           /* 0x06 */
  volatile uint8_t          INT_FG;             /* 0x08 */
  volatile uint8_t          INT_ST;             /* 0x09 */
  volatile uint8_t          MIS_ST;             /* 0x0A */
  volatile uint8_t          _resvd0;
  volatile uint16_t         FRAME_NO;           /* 0x0C */
  volatile uint16_t         BUS;                /* 0x0E */
  volatile uint16_t         UEP_TX_EN;          /* 0x10 */
  volatile uint16_t         UEP_RX_EN;          /* 0x12 */
  volatile uint16_t         UEP_T_TOG_AUTO;     /* 0x14 */
  volatile uint16_t         UEP_R_TOG_AUTO;     /* 0x16 */
  volatile uint8_t          UEP_T_BURST;        /* 0x18 */
  volatile uint8_t          UEP_T_BURST_MODE;   /* 0x19 */
  volatile uint8_t          UEP_R_BURST;        /* 0x1A */
  volatile uint8_t          UEP_R_RES_MODE;     /* 0x1B */
  volatile uint32_t         UEP_AF_MODE;        /* 0x1C */
  volatile uint32_t         UEP0_DMA;           /* 0x20 */
  volatile uint32_t         UEP_RX_DMA[7];      /* 0x24, EP1...EP7 */
  volatile uint32_t         UEP_TX_DMA[7];      /* 0x40, EP1...EP7 */
  volatile uint32_t         UEP_MAX_LEN[8];     /* 0x5C, EP0...EP7 */
  wch_usbhs_rx_t            UEP_RX[8];          /* 0x7C, EP0...EP7 */
  wch_usbhs_ep_t            UEP[8];             /* 0x9C, EP0...EP7 */
  volatile uint16_t         UEP_T_ISO;          /* 0xBC */
  volatile uint16_t         UEP_R_ISO;          /* 0xBE */
} wch_usbhs_t;

/**
 * @name    CTRL register bits definitions
 * @{
 */
#define USBHS_CTRL_RST_LINK             (1U << 0)   /**< Link layer reset.  */
#define USBHS_CTRL_RST_SIE              (1U << 1)   /**< SIE reset.         */
#define USBHS_CTRL_CLR_ALL              (1U << 2)   /**< Flags clear.       */
#define USBHS_CTRL_PHY_SUSPENDM         (1U << 3)   /**< 1 = PHY operating. */
#define USBHS_CTRL_DMA_EN               (1U << 4)   /**< DMA enable.        */
#define USBHS_CTRL_DEV_EN               (1U << 5)   /**< Device enable.     */
#define USBHS_CTRL_LPM_EN               (1U << 7)   /**< LPM enable.        */
/** @} */

/**
 * @name    BASE_MODE register values
 * @{
 */
#define USBHS_BASE_MODE_FULL            0U
#define USBHS_BASE_MODE_HIGH            1U
#define USBHS_BASE_MODE_LOW             2U
/** @} */

/**
 * @name    INT_EN and INT_FG registers bits definitions
 * @note    The flags are cleared by writing one, except the transfer flag
 *          which follows the DONE flags of the endpoints.
 * @{
 */
#define USBHS_INT_BUS_RST               (1U << 0)   /**< Bus reset.         */
#define USBHS_INT_SUSPEND               (1U << 1)   /**< Suspend or resume. */
#define USBHS_INT_BUS_SLEEP             (1U << 2)   /**< LPM sleep.         */
#define USBHS_INT_LPM_ACT               (1U << 3)   /**< LPM transaction.   */
#define USBHS_INT_TRANSFER              (1U << 4)   /**< Transfer done.     */
#define USBHS_INT_SOF_ACT               (1U << 5)   /**< SOF received.      */
#define USBHS_INT_LINK_RDY              (1U << 6)   /**< Link event.        */
#define USBHS_INT_FIFO_OV               (1U << 7)   /**< FIFO overflow.     */
/** @} */

/**
 * @name    MIS_ST register bits definitions
 * @{
 */
#define USBHS_MIS_ST_READY              (1U << 0)   /**< Link is up.        */
#define USBHS_MIS_ST_SUSPEND            (1U << 1)   /**< Bus is suspended.  */
#define USBHS_MIS_ST_SLEEP              (1U << 2)   /**< LPM sleep.         */
#define USBHS_MIS_ST_SIE_FREE           (1U << 3)   /**< SIE is idle.       */
#define USBHS_MIS_ST_SUSP_REQ           (1U << 4)   /**< Suspend request.   */
#define USBHS_MIS_ST_HS_MOD             (1U << 7)   /**< High speed link.   */
/** @} */

/**
 * @name    Other registers fields
 * @{
 */
#define USBHS_LPM_DATA_MASK             0x07FFU     /**< LPM token data.    */
#define USBHS_LPM_DATA_BUSY             (1U << 15)  /**< LPM busy.          */
#define USBHS_INT_ST_EP_MASK            (7U << 0)   /**< Endpoint number.   */
#define USBHS_INT_ST_EP_DIR             (1U << 4)   /**< 1 = IN transfer.   */
#define USBHS_FRAME_NO_MASK             0x07FFU     /**< Frame number.      */
#define USBHS_FRAME_NO_MFRAME_POS       13U         /**< Microframe position.*/
/** Microframe number.*/
#define USBHS_FRAME_NO_MFRAME_MASK      (7U << USBHS_FRAME_NO_MFRAME_POS)
#define USBHS_BUS_WAKEUP                (1U << 0)   /**< USB wake-up.       */
#define USBHS_BUS_DP_ST                 (1U << 2)   /**< D+ line state.     */
#define USBHS_BUS_DM_ST                 (1U << 3)   /**< D- line state.     */
#define USBHS_WAKE_CTRL_REMOTE_WKUP     (1U << 0)   /**< Remote wakeup.     */
/** @} */

/**
 * @name    TEST_MODE register bits definitions
 * @note    The test packet is sent as DATA0 from the buffer and with the
 *          size of the IN direction of endpoint 4.
 * @{
 */
#define USBHS_TEST_MODE_J               (1U << 0)   /**< Test_J.            */
#define USBHS_TEST_MODE_K               (1U << 1)   /**< Test_K.            */
#define USBHS_TEST_MODE_PKT             (1U << 2)   /**< Test_Packet.       */
#define USBHS_TEST_MODE_SE0_NAK         (1U << 3)   /**< Test_SE0_NAK.      */
#define USBHS_TEST_MODE_EN              (1U << 7)   /**< Test mode enable.  */
/** @} */

/**
 * @name    TX_CTRL and RX_CTRL registers bits definitions
 * @note    The DONE and NAK_ACT flags are cleared by writing zero, writing
 *          one leaves them unchanged. Every write of these registers that
 *          is not meant to acknowledge a transaction must have the DONE
 *          bit set, a completion arrived after the register was read
 *          would be lost otherwise. The NAK_ACT flag is not used by the
 *          driver and is always written as zero.
 * @note    The toggle field is two bits wide on the endpoints 1 to 7 only.
 *          On endpoint zero the toggle is bit 2 alone: bit 3 is the SETUP
 *          flag in @p RX_CTRL and is reserved in @p TX_CTRL, the two bits
 *          mask must not be applied there.
 * @{
 */
#define USBHS_EP_RES_MASK               (3U << 0)
#define USBHS_EP_RES_NAK                (0U << 0)   /**< Answers NAK.       */
#define USBHS_EP_RES_STALL              (1U << 0)   /**< Answers STALL.     */
#define USBHS_EP_RES_ACK                (2U << 0)   /**< Data, or ACK.      */
#define USBHS_EP_TOG_MASK               (3U << 2)   /**< EP1...EP7 only.    */
#define USBHS_EP0_TOG_MASK              (1U << 2)   /**< EP0.               */
#define USBHS_EP_TOG_DATA0              (0U << 2)
#define USBHS_EP_TOG_DATA1              (1U << 2)
#define USBHS_EP_TOG_DATA2              (2U << 2)   /**< EP1...EP7 only.    */
#define USBHS_EP_TOG_MDATA              (3U << 2)   /**< EP1...EP7 only.    */
#define USBHS_EP_R_SETUP_IS             (1U << 3)   /**< EP0, SETUP packet. */
#define USBHS_EP_R_TOG_MATCH            (1U << 4)   /**< PID as expected.   */
#define USBHS_EP_R_NAK_TOG              (1U << 5)   /**< PID of NAKed data. */
#define USBHS_EP_NAK_ACT                (1U << 6)   /**< NAK sent.          */
#define USBHS_EP_DONE                   (1U << 7)   /**< Transaction done.  */
#define USBHS_EP_KEEP_FLAGS             USBHS_EP_DONE
/** @} */

#endif /* WCH_USBHS_H */

/** @} */
