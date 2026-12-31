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
 * @file    ETHv1/hal_eth_lld.h
 * @brief   CH32 low level ETH driver header.
 *
 * @addtogroup HAL_ETH
 * @{
 */

#ifndef HAL_ETH_LLD_H
#define HAL_ETH_LLD_H

#if HAL_USE_ETH || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/* Supports zero-copy API.*/
#define ETH_SUPPORTS_ZERO_COPY              TRUE

/**
 * @name    RDES0 constants
 * @{
 */
#define CH32_RDES0_OWN              0x80000000
#define CH32_RDES0_AFM              0x40000000
#define CH32_RDES0_FL_MASK          0x3FFF0000
#define CH32_RDES0_ES               0x00008000
#define CH32_RDES0_DESERR           0x00004000
#define CH32_RDES0_SAF              0x00002000
#define CH32_RDES0_LE               0x00001000
#define CH32_RDES0_OE               0x00000800
#define CH32_RDES0_VLAN             0x00000400
#define CH32_RDES0_FS               0x00000200
#define CH32_RDES0_LS               0x00000100
#define CH32_RDES0_IPHCE            0x00000080
#define CH32_RDES0_LCO              0x00000040
#define CH32_RDES0_FT               0x00000020
#define CH32_RDES0_RWT              0x00000010
#define CH32_RDES0_RE               0x00000008
#define CH32_RDES0_DE               0x00000004
#define CH32_RDES0_CE               0x00000002
#define CH32_RDES0_PCE              0x00000001
/** @} */

/**
 * @name    RDES1 constants
 * @{
 */
#define CH32_RDES1_DIC              0x80000000
#define CH32_RDES1_RBS2_MASK        0x1FFF0000
#define CH32_RDES1_RER              0x00008000
#define CH32_RDES1_RCH              0x00004000
#define CH32_RDES1_RBS1_MASK        0x00001FFF
/** @} */

/**
 * @name    TDES0 constants
 * @{
 */
#define CH32_TDES0_OWN              0x80000000
#define CH32_TDES0_IC               0x40000000
#define CH32_TDES0_LS               0x20000000
#define CH32_TDES0_FS               0x10000000
#define CH32_TDES0_DC               0x08000000
#define CH32_TDES0_DP               0x04000000
#define CH32_TDES0_TTSE             0x02000000
#define CH32_TDES0_CIC_MASK         0x00C00000
#define CH32_TDES0_CIC(n)           ((n) << 22)
#define CH32_TDES0_TER              0x00200000
#define CH32_TDES0_TCH              0x00100000
#define CH32_TDES0_TTSS             0x00020000
#define CH32_TDES0_IHE              0x00010000
#define CH32_TDES0_ES               0x00008000
#define CH32_TDES0_JT               0x00004000
#define CH32_TDES0_FF               0x00002000
#define CH32_TDES0_IPE              0x00001000
#define CH32_TDES0_LCA              0x00000800
#define CH32_TDES0_NC               0x00000400
#define CH32_TDES0_LCO              0x00000200
#define CH32_TDES0_EC               0x00000100
#define CH32_TDES0_VF               0x00000080
#define CH32_TDES0_CC_MASK          0x00000078
#define CH32_TDES0_ED               0x00000004
#define CH32_TDES0_UF               0x00000002
#define CH32_TDES0_DB               0x00000001
/** @} */

/**
 * @name    TDES1 constants
 * @{
 */
#define CH32_TDES1_TBS2_MASK        0x1FFF0000
#define CH32_TDES1_TBS1_MASK        0x00001FFF
/** @} */

/**
 * @name    Link types
 * @{
 */
#define MAC_LINK_DYNAMIC            0
#define MAC_LINK_100_FULLDUPLEX     1
#define MAC_LINK_10_FULLDUPLEX      2
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   Number of available transmit buffers.
 */
#if !defined(CH32_ETH_TRANSMIT_BUFFERS) || defined(__DOXYGEN__)
#define CH32_ETH_TRANSMIT_BUFFERS           2
#endif

/**
 * @brief   Number of available receive buffers.
 */
#if !defined(CH32_ETH_RECEIVE_BUFFERS) || defined(__DOXYGEN__)
#define CH32_ETH_RECEIVE_BUFFERS            4
#endif

/**
 * @brief   Default MAC address.
 */
#if !defined(CH32_ETH_ETH1_DEFAULT_MAC_ADDRESS) || defined(__DOXYGEN__)
#define CH32_ETH_ETH1_DEFAULT_MAC_ADDRESS   {0xAA, 0x55, 0x13, 0x37, 0x01, 0x10}
#endif

/**
 * @brief   Maximum supported frame size.
 * @note    The MAC cuts the frames longer than 2048 bytes.
 */
#if !defined(CH32_ETH_BUFFERS_SIZE) || defined(__DOXYGEN__)
#define CH32_ETH_BUFFERS_SIZE               1524
#endif

/**
 * @brief   IP checksum offload.
 * @details The following modes are available:
 *          - 0 Function disabled.
 *          - 1 Only IP header checksum calculation and insertion are enabled.
 *          - 2 Reserved.
 *          - 3 IP Header checksum and payload checksum calculation and
 *              insertion are enabled, and pseudo-header checksum is
 *              calculated in hardware.
 *          .
 */
#if !defined(CH32_ETH_IP_CHECKSUM_OFFLOAD) || defined(__DOXYGEN__)
#define CH32_ETH_IP_CHECKSUM_OFFLOAD        0
#endif

/**
 * @brief   Link connection type.
 * @note    The link is always negotiated. With a value other than
 *          @p MAC_LINK_DYNAMIC only that mode is offered, the link stays down
 *          if the other side does not support it.
 */
#if !defined(CH32_ETH_PHY_LINK_TYPE) || defined(__DOXYGEN__)
#define CH32_ETH_PHY_LINK_TYPE              MAC_LINK_DYNAMIC
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(CH32_HAS_ETH)
#error "CH32_HAS_ETH not defined in registry"
#endif

#if CH32_HAS_ETH == FALSE
#error "ETH not present in the selected device"
#endif

#if !defined(CH32_ETH_FACTORY_MAC_ADDRESS)
#error "CH32_ETH_FACTORY_MAC_ADDRESS not defined in registry"
#endif

#if (CH32_ETH_IP_CHECKSUM_OFFLOAD != 0) &&                                  \
    (CH32_ETH_IP_CHECKSUM_OFFLOAD != 1) &&                                  \
    (CH32_ETH_IP_CHECKSUM_OFFLOAD != 3)
#error "invalid CH32_ETH_IP_CHECKSUM_OFFLOAD value"
#endif

#if (CH32_ETH_BUFFERS_SIZE < 1524) || (CH32_ETH_BUFFERS_SIZE > 2048) ||     \
    ((CH32_ETH_BUFFERS_SIZE % 4) != 0)
#error "invalid CH32_ETH_BUFFERS_SIZE value"
#endif

#if (CH32_ETH_PHY_LINK_TYPE != MAC_LINK_DYNAMIC) &&                         \
    (CH32_ETH_PHY_LINK_TYPE != MAC_LINK_100_FULLDUPLEX) &&                  \
    (CH32_ETH_PHY_LINK_TYPE != MAC_LINK_10_FULLDUPLEX)
#error "invalid CH32_ETH_PHY_LINK_TYPE value"
#endif

#if (CH32_ETH_TRANSMIT_BUFFERS < 1) || (CH32_ETH_RECEIVE_BUFFERS < 1)
#error "at least one transmit and one receive buffer are required"
#endif

#if CH32_ETHPLL_AVAILABLE == FALSE
#error "ETH requires a 25MHz HSE clock and CH32_HSE_ENABLED"
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   Type of a CH32 Ethernet receive descriptor.
 * @note    This structure must match the hardware descriptor layout.
 */
typedef struct {
  volatile uint32_t         rdes0;
  volatile uint32_t         rdes1;
  volatile uint32_t         rdes2;
  volatile uint32_t         rdes3;
} ch32_eth_rx_descriptor_t;

/**
 * @brief   Type of a CH32 Ethernet transmit descriptor.
 * @note    This structure must match the hardware descriptor layout.
 */
typedef struct {
  volatile uint32_t         tdes0;
  volatile uint32_t         tdes1;
  volatile uint32_t         tdes2;
  volatile uint32_t         tdes3;
} ch32_eth_tx_descriptor_t;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the MAC driver structure.
 */
#define eth_lld_driver_fields                                               \
  /* Link status flag.*/                                                    \
  bool                      link_up;                                        \
  /* PHY address (pre shifted).*/                                           \
  uint32_t                  phyaddr;                                        \
  /* Receive next frame index.*/                                            \
  ch32_eth_rx_descriptor_t *rdp;                                            \
  /* Transmit next frame index.*/                                           \
  ch32_eth_tx_descriptor_t *tdp

/**
 * @brief   Low level fields of the MAC configuration structure.
 * @note    Fill with care, knowledge of the ETH IP is mandatory.
 */
#define eth_lld_config_fields                                               \
  struct {                                                                  \
    /* DMABMR register initialization data.*/                               \
    uint32_t                dmabmr;                                         \
  } regs

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if !defined(__DOXYGEN__)
extern hal_eth_driver_c ETHD1;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void eth_lld_serve_interrupt(hal_eth_driver_c *ethp);
  void eth_lld_init(void);
  msg_t eth_lld_start(hal_eth_driver_c *ethp);
  void eth_lld_stop(hal_eth_driver_c *ethp);
  const hal_eth_config_t *eth_lld_setcfg(hal_eth_driver_c *ethp,
                                         const hal_eth_config_t *config);
  const hal_eth_config_t *eth_lld_selcfg(hal_eth_driver_c *ethp,
                                         unsigned cfgnum);
  eth_receive_handle_t eth_lld_get_receive_handle(hal_eth_driver_c *ethp);
  eth_transmit_handle_t eth_lld_get_transmit_handle(hal_eth_driver_c *ethp);
  bool eth_lld_is_receive_handle_valid(hal_eth_driver_c *ethp,
                                       eth_receive_handle_t rxh);
  bool eth_lld_is_transmit_handle_valid(hal_eth_driver_c *ethp,
                                        eth_transmit_handle_t txh);
  bool eth_lld_release_receive_handle(hal_eth_driver_c *ethp,
                                      eth_receive_handle_t rxh);
  bool eth_lld_release_transmit_handle(hal_eth_driver_c *ethp,
                                       eth_transmit_handle_t txh);
  size_t eth_lld_read_receive_handle(hal_eth_driver_c *ethp,
                                     eth_receive_handle_t rxh,
                                     uint8_t *bp, size_t n);
  size_t eth_lld_write_transmit_handle(hal_eth_driver_c *ethp,
                                       eth_transmit_handle_t txh,
                                       const uint8_t *bp, size_t n);
  bool eth_lld_poll_link_status(hal_eth_driver_c *ethp);
  void ethCH32GetFactoryAddressX(uint8_t *ap);
#if (ETH_SUPPORTS_ZERO_COPY == TRUE) || defined(__DOXYGEN__)
  const uint8_t *eth_lld_get_receive_buffer(hal_eth_driver_c *ethp,
                                            eth_receive_handle_t rxh,
                                            size_t *np);
  uint8_t *eth_lld_get_transmit_buffer(hal_eth_driver_c *ethp,
                                       eth_transmit_handle_t txh,
                                       size_t *sizep);
#endif
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_ETH */

#endif /* HAL_ETH_LLD_H */

/** @} */
