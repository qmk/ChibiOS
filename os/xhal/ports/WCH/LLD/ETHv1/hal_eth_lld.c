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
 * @file    ETHv1/hal_eth_lld.c
 * @brief   CH32 low level ETH driver code.
 *
 * @addtogroup HAL_ETH
 * @{
 */

#include <string.h>

#include "hal.h"

#if HAL_USE_ETH || defined(__DOXYGEN__)

#include "hal_mii.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/* PHY address, the internal PHY uses the default one.*/
#define PHY_ADDRESS                 1U

/* The CRC is part of the received frames.*/
#define CRC_SIZE                    4U

/* Software reset time limit in microseconds.*/
#define RESET_TIMEOUT               100000U

/* Frame buffers size in words.*/
#define BUFFER_SIZE ((((CH32_ETH_BUFFERS_SIZE - 1) | 3) + 1) / 4)

/* MII divider for the current HCLK.*/
#if (CH32_HCLK > 200000000)
#error "CH32_HCLK above maximum frequency for ETH operations (200MHz)"
#elif (CH32_HCLK >= 150000000)
#define MACMIIAR_CR                 (4U << ETH_MACMIIAR_CR_Pos)
#elif (CH32_HCLK >= 120000000)
#define MACMIIAR_CR                 (5U << ETH_MACMIIAR_CR_Pos)
#elif (CH32_HCLK >= 90000000)
#define MACMIIAR_CR                 (1U << ETH_MACMIIAR_CR_Pos)
#elif (CH32_HCLK >= 60000000)
#define MACMIIAR_CR                 (0U << ETH_MACMIIAR_CR_Pos)
#elif (CH32_HCLK >= 35000000)
#define MACMIIAR_CR                 (3U << ETH_MACMIIAR_CR_Pos)
#elif (CH32_HCLK >= 20000000)
#define MACMIIAR_CR                 (2U << ETH_MACMIIAR_CR_Pos)
#else
#error "CH32_HCLK below minimum frequency for ETH operations (20MHz)"
#endif

/* Checksum insertion mode.*/
#define TDES0_CIC                   CH32_TDES0_CIC(CH32_ETH_IP_CHECKSUM_OFFLOAD)

/* Transmit descriptor flags of a complete frame.*/
#define TDES0_FRAME                 (CH32_TDES0_OWN | CH32_TDES0_IC |       \
                                     CH32_TDES0_LS | CH32_TDES0_FS |        \
                                     CH32_TDES0_TCH | TDES0_CIC)

/* Receive descriptor errors. When the checksums are verified an error in them
   is also in the errors summary, and the same flags have another meaning in
   the frames that do not carry IP, such as the ARP ones, so the summary cannot
   be used.*/
#if CH32_ETH_IP_CHECKSUM_OFFLOAD != 0
#define RDES0_ERRORS                (CH32_RDES0_AFM | CH32_RDES0_DESERR |   \
                                     CH32_RDES0_OE | CH32_RDES0_LCO |       \
                                     CH32_RDES0_RWT | CH32_RDES0_RE |       \
                                     CH32_RDES0_CE)
#else
#define RDES0_ERRORS                (CH32_RDES0_AFM | CH32_RDES0_ES)
#endif

/* Only mode offered to the other side of the link.*/
#if CH32_ETH_PHY_LINK_TYPE == MAC_LINK_100_FULLDUPLEX
#define PHY_ADVERTISE               (ADVERTISE_CSMA | ADVERTISE_100FULL)
#elif CH32_ETH_PHY_LINK_TYPE == MAC_LINK_10_FULLDUPLEX
#define PHY_ADVERTISE               (ADVERTISE_CSMA | ADVERTISE_10FULL)
#endif

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   Ethernet driver 1.
 */
hal_eth_driver_c ETHD1;

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

static const uint8_t default_mac_address[] = CH32_ETH_ETH1_DEFAULT_MAC_ADDRESS;
static const hal_eth_config_t default_config = {
  .mac_address = default_mac_address,
  .regs = {
    .dmabmr = 0U
  }
};

/* Integration note, the linker script must place variables prefixed with
   __eth_private_ into a cache-coherent memory (only accessible by privileged
   threads if required by sandboxes).*/
static ch32_eth_rx_descriptor_t __eth_private_rd[CH32_ETH_RECEIVE_BUFFERS];
static ch32_eth_tx_descriptor_t __eth_private_td[CH32_ETH_TRANSMIT_BUFFERS];

/* In the following state objects, a zero size means "not acquired".*/
typedef struct {
  uint32_t                  offset;
  uint32_t                  size;
} ch32_eth_rx_state_t;

typedef struct {
  uint32_t                  offset;
  uint32_t                  size;
} ch32_eth_tx_state_t;

static ch32_eth_rx_state_t __eth_private_rs[CH32_ETH_RECEIVE_BUFFERS];
static ch32_eth_tx_state_t __eth_private_ts[CH32_ETH_TRANSMIT_BUFFERS];

/* Integration note, the linker script must place variables prefixed with
   __eth_shared_ into a cache-coherent memory (also accessible by non-privileged
   threads if required by sandboxes).*/
static uint32_t __eth_shared_rb[CH32_ETH_RECEIVE_BUFFERS][BUFFER_SIZE];
static uint32_t __eth_shared_tb[CH32_ETH_TRANSMIT_BUFFERS][BUFFER_SIZE];

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

static inline unsigned rxdesc_index(const ch32_eth_rx_descriptor_t *rdp) {

  return (unsigned)(rdp - &__eth_private_rd[0]);
}

static inline unsigned txdesc_index(const ch32_eth_tx_descriptor_t *tdp) {

  return (unsigned)(tdp - &__eth_private_td[0]);
}

static bool rxdesc_is_valid(eth_receive_handle_t rxh) {
  uintptr_t base = (uintptr_t)&__eth_private_rd[0];
  uintptr_t limit = (uintptr_t)&__eth_private_rd[CH32_ETH_RECEIVE_BUFFERS];
  uintptr_t addr = (uintptr_t)rxh;

  if ((addr < base) || (addr >= limit)) {
    return false;
  }

  return ((addr - base) % sizeof (ch32_eth_rx_descriptor_t)) == 0U;
}

static bool txdesc_is_valid(eth_transmit_handle_t txh) {
  uintptr_t base = (uintptr_t)&__eth_private_td[0];
  uintptr_t limit = (uintptr_t)&__eth_private_td[CH32_ETH_TRANSMIT_BUFFERS];
  uintptr_t addr = (uintptr_t)txh;

  if ((addr < base) || (addr >= limit)) {
    return false;
  }

  return ((addr - base) % sizeof (ch32_eth_tx_descriptor_t)) == 0U;
}

static uint32_t mii_read(hal_eth_driver_c *ethp, uint32_t reg) {

  ETH->MACMIIAR = ethp->phyaddr | (reg << ETH_MACMIIAR_MR_Pos) |
                  MACMIIAR_CR | ETH_MACMIIAR_MB;
  while ((ETH->MACMIIAR & ETH_MACMIIAR_MB) != 0U) {
  }

  return ETH->MACMIIDR;
}

#if (CH32_ETH_PHY_LINK_TYPE != MAC_LINK_DYNAMIC) || defined(__DOXYGEN__)
static void mii_write(hal_eth_driver_c *ethp, uint32_t reg, uint32_t value) {

  ETH->MACMIIDR = value;
  ETH->MACMIIAR = ethp->phyaddr | (reg << ETH_MACMIIAR_MR_Pos) |
                  MACMIIAR_CR | ETH_MACMIIAR_MW | ETH_MACMIIAR_MB;
  while ((ETH->MACMIIAR & ETH_MACMIIAR_MB) != 0U) {
  }
}
#endif

static void eth_init_descriptors(hal_eth_driver_c *ethp) {
  unsigned i;

  /* Descriptor tables are initialized in chained mode.*/
  ethp->rdp = &__eth_private_rd[0];
  ethp->tdp = &__eth_private_td[0];
  for (i = 0U; i < CH32_ETH_RECEIVE_BUFFERS; i++) {
    __eth_private_rd[i].rdes1 = CH32_RDES1_RCH | CH32_ETH_BUFFERS_SIZE;
    __eth_private_rd[i].rdes2 = (uint32_t)__eth_shared_rb[i];
    __eth_private_rd[i].rdes3  =
      (uint32_t)&__eth_private_rd[(i + 1U) % CH32_ETH_RECEIVE_BUFFERS];
    __eth_private_rd[i].rdes0  = CH32_RDES0_OWN;
    __eth_private_rs[i].offset = 0U;
    __eth_private_rs[i].size   = 0U;
  }
  for (i = 0U; i < CH32_ETH_TRANSMIT_BUFFERS; i++) {
    __eth_private_td[i].tdes0 = CH32_TDES0_TCH;
    __eth_private_td[i].tdes1 = 0U;
    __eth_private_td[i].tdes2 = (uint32_t)__eth_shared_tb[i];
    __eth_private_td[i].tdes3  =
      (uint32_t)&__eth_private_td[(i + 1U) % CH32_ETH_TRANSMIT_BUFFERS];
    __eth_private_ts[i].offset = 0U;
    __eth_private_ts[i].size   = 0U;
  }
}

static inline void eth_memory_barrier(void) {

  /* The descriptors and the buffers are written before the ownership is
     given to the DMA and before the DMA is polled.*/
  __asm__ volatile ("fence" : : : "memory");
}

static void eth_shutdown(void) {

  /* PHY in power down mode, then MAC clock and PLL stopped.*/
  ETH->PHY_CR = ETH_PHY_CR_PHY_PD;
  rccDisableETH();
  ch32_eth_pll_disable();
}

static void eth_set_address(const uint8_t *p) {

  /* MAC address configuration, only a single address comparator is used,
     hash table not used.*/
  ETH->MACA0HR = ((uint32_t)p[5] << 8) |
                 ((uint32_t)p[4] << 0);
  ETH->MACA0LR = ((uint32_t)p[3] << 24) |
                 ((uint32_t)p[2] << 16) |
                 ((uint32_t)p[1] << 8) |
                 ((uint32_t)p[0] << 0);
  ETH->MACA1HR = 0;
  ETH->MACA1LR = 0;
  ETH->MACA2HR = 0;
  ETH->MACA2LR = 0;
  ETH->MACA3HR = 0;
  ETH->MACA3LR = 0;
  ETH->MACHTHR = 0;
  ETH->MACHTLR = 0;
}

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   ETH interrupt service routine.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 *
 * @notapi
 */
void eth_lld_serve_interrupt(hal_eth_driver_c *ethp) {
  uint32_t dmasr;

  dmasr = ETH->DMASR;
  ETH->DMASR = dmasr;

  if ((dmasr & (ETH_DMASR_RS | ETH_DMASR_TS)) != 0U) {
    eventflags_t flags = 0U;

    if ((dmasr & ETH_DMASR_TS) != 0U) {
      flags |= ETH_FLAGS_TX;
    }
    if ((dmasr & ETH_DMASR_RS) != 0U) {
      flags |= ETH_FLAGS_RX;
    }

    chSysLockFromISR();
#if ETH_USE_SYNCHRONIZATION == TRUE
    if ((dmasr & ETH_DMASR_TS) != 0U) {
      chThdDequeueAllI(&ethp->txqueue, MSG_OK);
    }
    if ((dmasr & ETH_DMASR_RS) != 0U) {
      chThdDequeueAllI(&ethp->rxqueue, MSG_OK);
    }
#endif
    ethp->lastflags = flags;
#if ETH_USE_EVENTS == TRUE
    chEvtBroadcastFlagsI(&ethp->es, flags);
#endif
    chSysUnlockFromISR();

    __cbdrv_invoke_cb(ethp);
  }
}

/**
 * @brief       ETH Low Level Driver initialization.
 *
 * @init
 */
void eth_lld_init(void) {
  hal_eth_driver_c *ethp = &ETHD1;

  ethObjectInit(ethp);
  ethp->link_up = false;

  ethp->phyaddr = PHY_ADDRESS << ETH_MACMIIAR_PA_Pos;

  /* The internal PHY is in reset and power down after a system reset.*/
}

/**
 * @brief   Activates the ETH peripheral using the default configuration.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 *
 * @notapi
 */
msg_t eth_lld_start(hal_eth_driver_c *ethp) {
  const hal_eth_config_t *config;

  /* The PHY is clocked by the Ethernet PLL.*/
  if (ch32_eth_pll_enable()) {
    return HAL_RET_HW_FAILURE;
  }

  /* Resetting the state of all descriptors.*/
  eth_init_descriptors(ethp);
  ethp->link_up = false;

  /* MAC clock activation and reset, then the PHY is powered up and taken out
     of reset, the MAC needs the PHY clocks in order to complete the software
     reset.*/
  rccEnableETH(true);
  rccResetETH();
  ETH->PHY_CR = ETH_PHY_CR_PHY_RSTN;

  ETH->DMABMR |= ETH_DMABMR_SR;
  if (halRegWaitAllClear32X(&ETH->DMABMR, ETH_DMABMR_SR,
                            RESET_TIMEOUT, NULL)) {
    eth_shutdown();
    return HAL_RET_HW_FAILURE;
  }

  /* Applies the selected configuration or falls back to the default one.*/
  config = eth_lld_setcfg(ethp, (const hal_eth_config_t *)ethp->config);
  chDbgAssert(config != NULL, "default configuration failed");

  /* MAC configuration.*/
  ETH->MACCR     = 0U;
  ETH->MACFFR    = 0U;
  ETH->MACFCR    = 0U;
  ETH->MACVLANTR = 0U;

  /* MAC address setup.*/
  if (config->mac_address == NULL) {
    eth_set_address(default_mac_address);
  }
  else {
    eth_set_address(config->mac_address);
  }

  /* MMC configuration:
     Disable all interrupts.*/
  ETH->MMCRIMR = ETH_MMCRIMR_RFCEM  | ETH_MMCRIMR_RFAEM   | ETH_MMCRIMR_RGUFM;
  ETH->MMCTIMR = ETH_MMCTIMR_TGFSCM | ETH_MMCTIMR_TGFMSCM | ETH_MMCTIMR_TGFM;

  /* DMA configuration:
     Descriptor chains pointers.*/
  ETH->DMABMR   = config->regs.dmabmr;
  ETH->DMARDLAR = (uint32_t)&__eth_private_rd[0];
  ETH->DMATDLAR = (uint32_t)&__eth_private_td[0];

  /* Enabling required interrupt sources.*/
  ETH->DMASR  = ETH->DMASR;
  ETH->DMAIER = ETH_DMAIER_NISE | ETH_DMAIER_RIE | ETH_DMAIER_TIE;

  /* Transmit FIFO flush.*/
  ETH->DMAOMR = ETH_DMAOMR_FTF;
  if (halRegWaitAllClear32X(&ETH->DMAOMR, ETH_DMAOMR_FTF,
                            RESET_TIMEOUT, NULL)) {
    eth_shutdown();
    return HAL_RET_HW_FAILURE;
  }

#if CH32_ETH_PHY_LINK_TYPE != MAC_LINK_DYNAMIC
  /* The negotiation is limited to the selected mode, it is not switched off
     because the other side would then assume half duplex.*/
  mii_write(ethp, MII_ADVERTISE, PHY_ADVERTISE);
  mii_write(ethp, MII_BMCR, BMCR_ANENABLE | BMCR_ANRESTART);
#endif

  /* Transmitter and receiver enabled.
     Note that the speed and duplex setup of the MAC is performed when the
     link status is detected.*/
#if CH32_ETH_IP_CHECKSUM_OFFLOAD != 0
  ETH->MACCR = ETH_MACCR_IPCO | ETH_MACCR_RE | ETH_MACCR_TE;
#else
  ETH->MACCR = ETH_MACCR_RE | ETH_MACCR_TE;
#endif

  /* DMA final configuration and start.*/
  eth_memory_barrier();
  ETH->DMAOMR = ETH_DMAOMR_DTCEFD | ETH_DMAOMR_TSF |
                ETH_DMAOMR_ST | ETH_DMAOMR_SR;

  return HAL_RET_SUCCESS;
}

/**
 * @brief   Stops the ETH peripheral.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 *
 * @notapi
 */
void eth_lld_stop(hal_eth_driver_c *ethp) {
  ethp->link_up = false;

  /* MAC and DMA stopped, the unit is reset because the DMA must not access
     the buffers from now on.*/
  ETH->DMAIER = 0U;
  ETH->MACCR  = 0U;
  ETH->DMAOMR = 0U;
  rccResetETH();

  eth_shutdown();
}

/**
 * @brief   ETH Low Level Driver direct configuration.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @param[in] config            Pointer to the @p hal_eth_config_t structure.
 * @return                      A pointer to the current configuration
 *                              structure.
 * @retval NULL                 If the configuration failed.
 *
 * @notapi
 */
const hal_eth_config_t *eth_lld_setcfg(hal_eth_driver_c *ethp,
                                       const hal_eth_config_t *config) {

  if (config == NULL) {
    config = &default_config;
  }

  ethp->config = config;

  return config;
}

/**
 * @brief   ETH Low Level Driver configuration selection.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @param[in] cfgnum            Configuration number.
 * @return                      A pointer to the current configuration
 *                              structure.
 * @retval NULL                 If the configuration failed.
 *
 * @notapi
 */
const hal_eth_config_t *eth_lld_selcfg(hal_eth_driver_c *ethp,
                                       unsigned cfgnum) {
#if ETH_USE_CONFIGURATIONS == TRUE
  extern const eth_configurations_t eth_configurations;

  if (cfgnum >= eth_configurations.cfgsnum) {
    return NULL;
  }

  return eth_lld_setcfg(ethp, &eth_configurations.cfgs[cfgnum]);
#else
  if (cfgnum > 0U) {
    return NULL;
  }

  return eth_lld_setcfg(ethp, NULL);
#endif
}

/**
 * @brief       Reads the MAC address assigned by the manufacturer.
 * @details     Each device has its own address, use it in the driver
 *              configuration in order to have a unique one.
 *
 * @param[out]    ap            Pointer to a buffer of six bytes.
 *
 * @xclass
 */
void ethCH32GetFactoryAddressX(uint8_t *ap) {
  const volatile uint8_t *p =
    (const volatile uint8_t *)CH32_ETH_FACTORY_MAC_ADDRESS;
  unsigned i;

  /* The first byte of the address is the last one in memory.*/
  for (i = 0U; i < 6U; i++) {
    ap[i] = p[5U - i];
  }
}

/**
 * @brief       Queries for a received frame handle.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @return                      The receive handle.
 * @retval 0                    If a received frame is not available.
 *
 * @notapi
 */
eth_receive_handle_t eth_lld_get_receive_handle(hal_eth_driver_c *ethp) {

  /* Iterates through received frames until a valid one is found, invalid
     frames are discarded.*/
  while ((ethp->rdp->rdes0 & CH32_RDES0_OWN) == 0U) {
    ch32_eth_rx_descriptor_t *rdp = ethp->rdp;
    ch32_eth_rx_state_t *rsp = &__eth_private_rs[rxdesc_index(rdp)];
    uint32_t rdes0, size;

    /* An outstanding descriptor blocks further consumption of the ring.*/
    if (rsp->size != 0U) {
      return (eth_receive_handle_t)0U;
    }

    /* Is it a valid frame?*/
    rdes0 = rdp->rdes0;
    size  = (rdes0 & CH32_RDES0_FL_MASK) >> 16;
    if (
#if CH32_ETH_IP_CHECKSUM_OFFLOAD != 0
        (((rdes0 & CH32_RDES0_FT) == 0U) ||
         ((rdes0 & (CH32_RDES0_IPHCE | CH32_RDES0_PCE)) == 0U)) &&
#endif
        ((rdes0 & RDES0_ERRORS) == 0U) &&
        ((rdes0 & (CH32_RDES0_FS | CH32_RDES0_LS)) ==
                  (CH32_RDES0_FS | CH32_RDES0_LS)) &&
        (size > CRC_SIZE)) {

      /* Found a valid one.*/
      rsp->offset = 0U;
      rsp->size   = size - CRC_SIZE;

      /* Reposition in ring.*/
      ethp->rdp++;
      if (ethp->rdp >= &__eth_private_rd[CH32_ETH_RECEIVE_BUFFERS]) {
        ethp->rdp = &__eth_private_rd[0];
      }

      return (eth_receive_handle_t)(uintptr_t)rdp;
    }

    /* Invalid frame found, purging.*/
    rdp->rdes0 = CH32_RDES0_OWN;

    /* On next descriptor.*/
    ethp->rdp++;
    if (ethp->rdp >= &__eth_private_rd[CH32_ETH_RECEIVE_BUFFERS]) {
      ethp->rdp = &__eth_private_rd[0];
    }
  }

  return (eth_receive_handle_t)0U;
}

/**
 * @brief       Queries for a transmit frame handle.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @return                      The transmit handle.
 * @retval 0                    If an empty transmit frame is not available.
 *
 * @notapi
 */
eth_transmit_handle_t eth_lld_get_transmit_handle(hal_eth_driver_c *ethp) {
  ch32_eth_tx_descriptor_t *tdp = ethp->tdp;
  ch32_eth_tx_state_t *tsp = &__eth_private_ts[txdesc_index(tdp)];

  if (!ethp->link_up) {
    return (eth_transmit_handle_t)0U;
  }

  /* The DMA processes the descriptors in order, if this one is in use then
     there are no free ones after it.*/
  if ((tsp->size != 0U) || ((tdp->tdes0 & CH32_TDES0_OWN) != 0U)) {
    return (eth_transmit_handle_t)0U;
  }

  /* Acquires the descriptor.*/
  tsp->offset = 0U;
  tsp->size   = CH32_ETH_BUFFERS_SIZE;

  /* Next TX descriptor to use.*/
  ethp->tdp++;
  if (ethp->tdp >= &__eth_private_td[CH32_ETH_TRANSMIT_BUFFERS]) {
    ethp->tdp = &__eth_private_td[0];
  }

  return (eth_transmit_handle_t)(uintptr_t)tdp;
}

/**
 * @brief       Checks a receive handle validity.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @param[in]     rxh           Receive handle.
 * @return                      The receive handle validity.
 *
 * @notapi
 */
bool eth_lld_is_receive_handle_valid(hal_eth_driver_c *ethp,
                                     eth_receive_handle_t rxh) {
  ch32_eth_rx_descriptor_t *rdp;
  ch32_eth_rx_state_t *rsp;

  (void)ethp;

  if (!rxdesc_is_valid(rxh)) {
    return false;
  }

  rdp = (ch32_eth_rx_descriptor_t *)(uintptr_t)rxh;
  rsp = &__eth_private_rs[rxdesc_index(rdp)];

  return (rsp->size != 0U) &&
         ((rdp->rdes0 & CH32_RDES0_OWN) == 0U) &&
         (rsp->offset <= rsp->size);
}

/**
 * @brief       Checks a transmit handle validity.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @param[in]     txh           Transmit handle.
 * @return                      The transmit handle validity.
 *
 * @notapi
 */
bool eth_lld_is_transmit_handle_valid(hal_eth_driver_c *ethp,
                                      eth_transmit_handle_t txh) {
  ch32_eth_tx_descriptor_t *tdp;
  ch32_eth_tx_state_t *tsp;

  (void)ethp;

  if (!txdesc_is_valid(txh)) {
    return false;
  }

  tdp = (ch32_eth_tx_descriptor_t *)(uintptr_t)txh;
  tsp = &__eth_private_ts[txdesc_index(tdp)];

  return (tsp->size != 0U) &&
         ((tdp->tdes0 & CH32_TDES0_OWN) == 0U) &&
         (tsp->offset <= tsp->size);
}

/**
 * @brief       Releases a received frame.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @param[in]     rxh           Receive handle.
 * @return                      The operation status.
 * @retval false                If the frame has been released.
 * @retval true                 If the operation failed.
 *
 * @notapi
 */
bool eth_lld_release_receive_handle(hal_eth_driver_c *ethp,
                                    eth_receive_handle_t rxh) {
  ch32_eth_rx_descriptor_t *rdp;
  ch32_eth_rx_state_t *rsp;

  if (!eth_lld_is_receive_handle_valid(ethp, rxh)) {
    return true;
  }

  rdp = (ch32_eth_rx_descriptor_t *)(uintptr_t)rxh;
  rsp = &__eth_private_rs[rxdesc_index(rdp)];

  /* Give buffer back to the Ethernet DMA.*/
  rsp->offset = 0U;
  rsp->size   = 0U;
  eth_memory_barrier();
  rdp->rdes0 = CH32_RDES0_OWN;

  /* The DMA is restarted if it is suspended because the buffers were all
     full, there is no effect otherwise.*/
  eth_memory_barrier();
  ETH->DMASR   = ETH_DMASR_RBUS;
  ETH->DMARPDR = 0U;

  return false;
}

/**
 * @brief       Releases and transmits a frame.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @param[in]     txh           Transmit handle.
 * @return                      The operation status.
 * @retval false                If the frame has been released.
 * @retval true                 If the operation failed.
 *
 * @notapi
 */
bool eth_lld_release_transmit_handle(hal_eth_driver_c *ethp,
                                     eth_transmit_handle_t txh) {
  ch32_eth_tx_descriptor_t *tdp;
  ch32_eth_tx_state_t *tsp;

  if (!eth_lld_is_transmit_handle_valid(ethp, txh)) {
    return true;
  }

  tdp = (ch32_eth_tx_descriptor_t *)(uintptr_t)txh;
  tsp = &__eth_private_ts[txdesc_index(tdp)];

  /* Returns the descriptor to the DMA engine.*/
  tdp->tdes1  = tsp->offset;
  tsp->offset = 0U;
  tsp->size   = 0U;
  eth_memory_barrier();
  tdp->tdes0 = TDES0_FRAME;

  /* The DMA is restarted if it is suspended because there was nothing to
     transmit, there is no effect otherwise.*/
  eth_memory_barrier();
  ETH->DMASR   = ETH_DMASR_TBUS;
  ETH->DMATPDR = 0U;

  return false;
}

/**
 * @brief       Reads data sequentially from a received frame.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @param[in]     rxh           Receive handle.
 * @param[out]    bp            Received data buffer pointer.
 * @param[in]     n             Number of bytes to read.
 * @return                      The number of bytes read from the handle
 *                              buffer, this value can be less than the amount
 *                              specified in the parameter @p size if there are
 *                              no more bytes to read.
 * @retval 0                    If the handle is invalid or there are no more
 *                              bytes to read.
 *
 * @notapi
 */
size_t eth_lld_read_receive_handle(hal_eth_driver_c *ethp,
                                   eth_receive_handle_t rxh,
                                   uint8_t *bp, size_t n) {
  ch32_eth_rx_descriptor_t *rdp;
  ch32_eth_rx_state_t *rsp;

  if (!eth_lld_is_receive_handle_valid(ethp, rxh)) {
    return 0U;
  }

  rdp = (ch32_eth_rx_descriptor_t *)(uintptr_t)rxh;
  rsp = &__eth_private_rs[rxdesc_index(rdp)];

  if (n > ((size_t)rsp->size - (size_t)rsp->offset)) {
    n = (size_t)rsp->size - (size_t)rsp->offset;
  }

  if (n > 0U) {
    memcpy(bp, (const uint8_t *)(uintptr_t)rdp->rdes2 + rsp->offset, n);
    rsp->offset += n;
  }

  return n;
}

/**
 * @brief       Writes data sequentially to a transmit frame.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @param[in]     txh           Transmit handle.
 * @param[in]     bp            Transmit data buffer pointer.
 * @param[in]     n             Number of bytes to write.
 * @return                      The number of bytes written into the handle
 *                              buffer this value can be less than the amount
 *                              specified in the parameter @p size if the
 *                              maximum frame size is reached.
 * @retval 0                    If the handle is invalid or no more bytes can
 *                              be written.
 *
 * @notapi
 */
size_t eth_lld_write_transmit_handle(hal_eth_driver_c *ethp,
                                     eth_transmit_handle_t txh,
                                     const uint8_t *bp, size_t n) {
  ch32_eth_tx_descriptor_t *tdp;
  ch32_eth_tx_state_t *tsp;

  if (!eth_lld_is_transmit_handle_valid(ethp, txh)) {
    return 0U;
  }

  tdp = (ch32_eth_tx_descriptor_t *)(uintptr_t)txh;
  tsp = &__eth_private_ts[txdesc_index(tdp)];

  if (n > ((size_t)tsp->size - (size_t)tsp->offset)) {
    n = (size_t)tsp->size - (size_t)tsp->offset;
  }

  if (n > 0U) {
    memcpy((uint8_t *)(uintptr_t)tdp->tdes2 + tsp->offset, bp, n);
    tsp->offset += n;
  }

  return n;
}

/**
 * @brief       Direct access to the receive handle buffer.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @param[in]     rxh           Receive handle.
 * @param[out]    sizep         Size of the received frame.
 * @return                      Pointer to the received frame buffer or @p NULL
 *                              if the handle is invalid or the driver does not
 *                              support memory-mapped direct access.
 *
 * @notapi
 */
const uint8_t *eth_lld_get_receive_buffer(hal_eth_driver_c *ethp,
                                          eth_receive_handle_t rxh,
                                          size_t *sizep) {
  ch32_eth_rx_descriptor_t *rdp;
  ch32_eth_rx_state_t *rsp;

  if (!eth_lld_is_receive_handle_valid(ethp, rxh)) {
    if (sizep != NULL) {
      *sizep = 0U;
    }

    return NULL;
  }

  rdp = (ch32_eth_rx_descriptor_t *)(uintptr_t)rxh;
  rsp = &__eth_private_rs[rxdesc_index(rdp)];

  if (sizep != NULL) {
    *sizep = (size_t)rsp->size - (size_t)rsp->offset;
  }

  return (const uint8_t *)(uintptr_t)rdp->rdes2 + rsp->offset;
}

/**
 * @brief       Direct access to the transmit handle buffer.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @param[in]     txh           Transmit handle.
 * @param[out]    sizep         Maximum size of the transmit buffer.
 * @return                      Pointer to the transmit frame buffer or @p NULL
 *                              if the handle is invalid or the driver does not
 *                              support memory-mapped direct access.
 *
 * @notapi
 */
uint8_t *eth_lld_get_transmit_buffer(hal_eth_driver_c *ethp,
                                     eth_transmit_handle_t txh,
                                     size_t *sizep) {
  ch32_eth_tx_descriptor_t *tdp;
  ch32_eth_tx_state_t *tsp;

  if (!eth_lld_is_transmit_handle_valid(ethp, txh)) {
    if (sizep != NULL) {
      *sizep = 0U;
    }

    return NULL;
  }

  tdp = (ch32_eth_tx_descriptor_t *)(uintptr_t)txh;
  tsp = &__eth_private_ts[txdesc_index(tdp)];

  if (sizep != NULL) {
    *sizep = (size_t)tsp->size - (size_t)tsp->offset;
  }

  return (uint8_t *)(uintptr_t)tdp->tdes2 + tsp->offset;
}

/**
 * @brief       Returns the link status.
 *
 * @param[in,out] ethp          Pointer to a @p hal_eth_driver_c instance.
 * @return                      The link status,
 * @retval true                 If the link is active.
 * @retval false                If the link is down.
 *
 * @notapi
 */
bool eth_lld_poll_link_status(hal_eth_driver_c *ethp) {
  uint32_t maccr, bmsr, bmcr;

  maccr = ETH->MACCR;

  (void)mii_read(ethp, MII_BMSR);
  bmsr = mii_read(ethp, MII_BMSR);
  bmcr = mii_read(ethp, MII_BMCR);

  if ((bmcr & BMCR_ANENABLE) != 0U) {
    uint32_t lpa;

    if ((bmsr & (BMSR_LSTATUS | BMSR_RFAULT | BMSR_ANEGCOMPLETE)) !=
        (BMSR_LSTATUS | BMSR_ANEGCOMPLETE)) {
      ethp->link_up = false;
      return false;
    }

    /* Best mode supported by both sides.*/
    lpa = mii_read(ethp, MII_LPA) & mii_read(ethp, MII_ADVERTISE);
#if CH32_ETH_PHY_LINK_TYPE != MAC_LINK_DYNAMIC
    if ((lpa & PHY_ADVERTISE & ADVERTISE_ALL) == 0U) {
      ethp->link_up = false;
      return false;
    }
#endif
    maccr &= ~(ETH_MACCR_FES | ETH_MACCR_DM);
    if ((lpa & LPA_100FULL) != 0U) {
      maccr |= ETH_MACCR_FES | ETH_MACCR_DM;
    }
    else if ((lpa & LPA_100HALF) != 0U) {
      maccr |= ETH_MACCR_FES;
    }
    else if ((lpa & LPA_10FULL) != 0U) {
      maccr |= ETH_MACCR_DM;
    }
  }
  else {
    if ((bmsr & BMSR_LSTATUS) == 0U) {
      ethp->link_up = false;
      return false;
    }

    if ((bmcr & BMCR_SPEED100) != 0U) {
      maccr |= ETH_MACCR_FES;
    }
    else {
      maccr &= ~ETH_MACCR_FES;
    }

    if ((bmcr & BMCR_FULLDPLX) != 0U) {
      maccr |= ETH_MACCR_DM;
    }
    else {
      maccr &= ~ETH_MACCR_DM;
    }
  }

  ETH->MACCR = maccr;
  ethp->link_up = true;

  return true;
}

#endif /* HAL_USE_ETH */

/** @} */
