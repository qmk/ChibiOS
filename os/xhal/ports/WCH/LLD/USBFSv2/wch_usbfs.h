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
 * @file    USBFSv2/wch_usbfs.h
 * @brief   WCH USBFS registers layout header.
 * @details Device mode registers of the full speed USB controller of the
 *          CH32X035 and CH32X033 (chapter 18), CH592 (chapter 17) and
 *          CH572 and CH570 (chapter 16).
 *          Endpoints 5 to 7 have their registers in a second bank.
 * @note    This is not the USBFS controller of CH32V20x and CH32V205, whose
 *          endpoint registers are laid out differently.
 *
 * @addtogroup USB
 * @{
 */

#ifndef WCH_USBFS_H
#define WCH_USBFS_H

/* Registry checks for robustness.*/
#if !defined(WCH_USBFS_CH5)
#error "WCH_USBFS_CH5 not defined in registry"
#endif

/**
 * @brief   Number of the available endpoints.
 * @details This value does not include the endpoint 0 which is always present.
 */
#define USB_ENDPOINTS_NUMBER            7U

/**
 * @brief   Transmit size and control registers of an endpoint.
 */
typedef struct {
  /**
   * @brief   Size of the packet to be transmitted.
   */
#if WCH_USBFS_CH5 == TRUE
  volatile uint8_t          TX_LEN;
  uint8_t                   RESERVED01;
#else
  volatile uint16_t         TX_LEN;
#endif
  /**
   * @brief   Endpoint control, both directions.
   */
#if WCH_USBFS_CH5 == TRUE
  volatile uint8_t          CTRL;
  uint8_t                   RESERVED03;
#else
  volatile uint16_t         CTRL;
#endif
} wch_usbfs_ep_t;

/* DMA registers have a four-byte stride on both variants. CH5 uses
   a halfword SRAM offset and reserves the high halfword of each slot.*/
#if WCH_USBFS_CH5 == TRUE
typedef struct {
  volatile uint16_t         ADDR;
  uint16_t                  RESERVED02;
} wch_usbfs_dma_t;
#else
typedef volatile uint32_t wch_usbfs_dma_t;
#endif

/**
 * @brief   Type of the WCH USBFS registers block, device mode.
 */
typedef struct {
  volatile uint8_t          BASE_CTRL;          /* 0x00 */
  volatile uint8_t          UDEV_CTRL;          /* 0x01 */
  volatile uint8_t          INT_EN;             /* 0x02 */
  volatile uint8_t          DEV_ADDR;           /* 0x03 */
  volatile uint8_t          RESERVED04;         /* 0x04 */
  volatile uint8_t          MIS_ST;             /* 0x05 */
  volatile uint8_t          INT_FG;             /* 0x06 */
  volatile uint8_t          INT_ST;             /* 0x07 */
#if WCH_USBFS_CH5 == TRUE
  volatile uint8_t          RX_LEN;             /* 0x08 */
  uint8_t                   RESERVED09;         /* 0x09 */
#else
  volatile uint16_t         RX_LEN;             /* 0x08 */
#endif
  volatile uint16_t         RESERVED0A;         /* 0x0A */
  volatile uint8_t          UEP4_1_MOD;         /* 0x0C */
  volatile uint8_t          UEP2_3_MOD;         /* 0x0D */
  volatile uint8_t          UEP567_MOD;         /* 0x0E */
  volatile uint8_t          RESERVED0F;         /* 0x0F */
  wch_usbfs_dma_t           UEP_DMA[4];         /* 0x10, EP0...EP3 */
  wch_usbfs_ep_t            UEP[5];             /* 0x20, EP0...EP4 */
  volatile uint32_t         RESERVED34[8];      /* 0x34 */
  wch_usbfs_dma_t           UEP_DMA_H[3];       /* 0x54, EP5...EP7 */
  volatile uint32_t         RESERVED60;         /* 0x60 */
  wch_usbfs_ep_t            UEP_H[3];           /* 0x64, EP5...EP7 */
  volatile uint32_t         UEPX_MOD;           /* 0x70 */
} wch_usbfs_t;

#if WCH_USBFS_CH5 == TRUE
#if defined(__cplusplus)
#define WCH_USBFS_ASSERT(c)             static_assert(c, #c)
#else
#define WCH_USBFS_ASSERT(c)             _Static_assert(c, #c)
#endif
WCH_USBFS_ASSERT(sizeof(wch_usbfs_ep_t) == 4U);
WCH_USBFS_ASSERT(sizeof(wch_usbfs_dma_t) == 4U);
WCH_USBFS_ASSERT(offsetof(wch_usbfs_t, RX_LEN) == 0x08U);
WCH_USBFS_ASSERT(offsetof(wch_usbfs_t, UEP_DMA[3].ADDR) == 0x1CU);
WCH_USBFS_ASSERT(offsetof(wch_usbfs_t, UEP[4].CTRL) == 0x32U);
WCH_USBFS_ASSERT(offsetof(wch_usbfs_t, UEP_DMA_H[2].ADDR) == 0x5CU);
WCH_USBFS_ASSERT(offsetof(wch_usbfs_t, UEP_H[2].CTRL) == 0x6EU);
WCH_USBFS_ASSERT(offsetof(wch_usbfs_t, UEPX_MOD) == 0x70U);
#undef WCH_USBFS_ASSERT
#endif

/**
 * @name    BASE_CTRL register bits definitions
 * @{
 */
#define USBFS_BASE_CTRL_DMA_EN          (1U << 0)   /**< DMA enable.        */
#define USBFS_BASE_CTRL_CLR_ALL         (1U << 1)   /**< Clears FIFO, flags.*/
#define USBFS_BASE_CTRL_RST_SIE         (1U << 2)   /**< SIE reset.         */
/** NAK while the transfer flag is pending.*/
#define USBFS_BASE_CTRL_INT_BUSY        (1U << 3)
/** Device enable, internal pull-up.*/
#define USBFS_BASE_CTRL_DEV_PU_EN       (1U << 5)
#define USBFS_BASE_CTRL_LOW_SPEED       (1U << 6)   /**< Low speed.         */
#define USBFS_BASE_CTRL_HOST_MODE       (1U << 7)   /**< Host mode.         */
/** @} */

/**
 * @name    UDEV_CTRL register bits definitions
 * @{
 */
#define USBFS_UDEV_CTRL_PORT_EN         (1U << 0)   /**< Port enable.       */
#define USBFS_UDEV_CTRL_GP_BIT          (1U << 1)   /**< User flag.         */
#define USBFS_UDEV_CTRL_LOW_SPEED       (1U << 2)   /**< Low speed port.    */
#define USBFS_UDEV_CTRL_DM_PIN          (1U << 4)   /**< D- line state.     */
#define USBFS_UDEV_CTRL_DP_PIN          (1U << 5)   /**< D+ line state.     */
#define USBFS_UDEV_CTRL_PD_DIS          (1U << 7)   /**< Pull-downs off.    */
/** @} */

/**
 * @name    INT_EN and INT_FG registers bits definitions
 * @note    The flags are cleared by writing one. The start of frame
 *          interrupt of device mode is in WCH's device header and not in
 *          the reference manual, which marks bit 7 as reserved: it raises
 *          the transfer flag with the SOF token in @p INT_ST.
 * @{
 */
#define USBFS_INT_BUS_RST               (1U << 0)   /**< Bus reset.         */
#define USBFS_INT_TRANSFER              (1U << 1)   /**< Transaction done.  */
#define USBFS_INT_SUSPEND               (1U << 2)   /**< Suspend or resume. */
#define USBFS_INT_FIFO_OV               (1U << 4)   /**< FIFO overflow.     */
#define USBFS_INT_EN_DEV_NAK            (1U << 6)   /**< NAK sent.          */
#define USBFS_INT_EN_DEV_SOF            (1U << 7)   /**< SOF received.      */
#define USBFS_INT_FG_SIE_FREE           (1U << 5)   /**< SIE is idle.       */
#define USBFS_INT_FG_TOG_OK             (1U << 6)   /**< Toggle matched.    */
#define USBFS_INT_FG_IS_NAK             (1U << 7)   /**< NAK was sent.      */
/** @} */

/**
 * @name    INT_ST register fields definitions
 * @{
 */
#define USBFS_INT_ST_ENDP_MASK          (15U << 0)  /**< Endpoint number.   */
#define USBFS_INT_ST_TOKEN_MASK         (3U << 4)   /**< Token PID.         */
#define USBFS_INT_ST_TOKEN_OUT          (0U << 4)   /**< OUT token.         */
#define USBFS_INT_ST_TOKEN_SOF          (1U << 4)   /**< SOF token.         */
#define USBFS_INT_ST_TOKEN_IN           (2U << 4)   /**< IN token.          */
#define USBFS_INT_ST_TOKEN_SETUP        (3U << 4)   /**< SETUP token.       */
#define USBFS_INT_ST_TOG_OK             (1U << 6)   /**< Toggle matched.    */
#define USBFS_INT_ST_SETUP_ACT          (1U << 7)   /**< SETUP completed.   */
/** @} */

/**
 * @name    MIS_ST register bits definitions
 * @{
 */
#define USBFS_MIS_ST_SUSPEND            (1U << 2)   /**< Bus is suspended.  */
#define USBFS_MIS_ST_BUS_RST            (1U << 3)   /**< Bus is in reset.   */
#define USBFS_MIS_ST_R_FIFO_RDY         (1U << 4)   /**< RX FIFO not empty. */
#define USBFS_MIS_ST_SIE_FREE           (1U << 5)   /**< SIE is idle.       */
/** @} */

/**
 * @name    Endpoint mode registers bits definitions
 * @note    A direction is enabled by its bit. With a single direction the
 *          buffer is at the endpoint DMA address, with both the OUT buffer
 *          is there and the IN buffer follows it, 64 bytes later. Endpoint
 *          4 has no DMA address, its buffers follow the 64 bytes of
 *          endpoint zero in the same order.
 * @{
 */
#define USBFS_UEP1_TX_EN                (1U << 6)
#define USBFS_UEP1_RX_EN                (1U << 7)
#define USBFS_UEP4_TX_EN                (1U << 2)
#define USBFS_UEP4_RX_EN                (1U << 3)
#define USBFS_UEP2_TX_EN                (1U << 2)
#define USBFS_UEP2_RX_EN                (1U << 3)
#define USBFS_UEP3_TX_EN                (1U << 6)
#define USBFS_UEP3_RX_EN                (1U << 7)
#define USBFS_UEP5_TX_EN                (1U << 0)
#define USBFS_UEP5_RX_EN                (1U << 1)
#define USBFS_UEP6_TX_EN                (1U << 2)
#define USBFS_UEP6_RX_EN                (1U << 3)
#define USBFS_UEP7_TX_EN                (1U << 4)
#define USBFS_UEP7_RX_EN                (1U << 5)
/** @} */

/**
 * @name    Endpoint CTRL register bits definitions
 * @note    One register holds both directions of an endpoint: every write
 *          of one direction keeps the bits of the other.
 * @{
 */
#define USBFS_EP_T_RES_MASK             (3U << 0)
#define USBFS_EP_T_RES_ACK              (0U << 0)   /**< Sends data.        */
#define USBFS_EP_T_RES_NAK              (2U << 0)   /**< Answers NAK.       */
#define USBFS_EP_T_RES_STALL            (3U << 0)   /**< Answers STALL.     */
#define USBFS_EP_R_RES_MASK             (3U << 2)
#define USBFS_EP_R_RES_ACK              (0U << 2)   /**< Accepts data.      */
#define USBFS_EP_R_RES_NAK              (2U << 2)   /**< Answers NAK.       */
#define USBFS_EP_R_RES_STALL            (3U << 2)   /**< Answers STALL.     */
#define USBFS_EP_TOG_AUTO               (1U << 4)   /**< Not EP0 and EP4.   */
#define USBFS_EP_T_TOG                  (1U << 6)   /**< Sends DATA1.       */
#define USBFS_EP_R_TOG                  (1U << 7)   /**< Expects DATA1.     */
/** Transmit direction bits.*/
#define USBFS_EP_T_MASK                 (USBFS_EP_T_TOG | USBFS_EP_T_RES_MASK)
/** Receive direction bits.*/
#define USBFS_EP_R_MASK                 (USBFS_EP_R_TOG | USBFS_EP_R_RES_MASK)
/** @} */

#endif /* WCH_USBFS_H */

/** @} */
