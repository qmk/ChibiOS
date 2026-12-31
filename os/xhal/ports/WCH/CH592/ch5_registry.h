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
 * @file    CH592/ch5_registry.h
 * @brief   CH592F package capabilities.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef CH5_REGISTRY_H
#define CH5_REGISTRY_H

#if !defined(CH592F)
#error "Select the CH592F package in board.h"
#endif

/*===========================================================================*/
/* Platform capabilities.                                                    */
/*===========================================================================*/

/**
 * @name    CH592F capabilities
 * @{
 */
/* GPIO attributes. Masks of the pads bonded out in the package.*/
#define CH5_GPIOA_MASK              0x00FF30U
#define CH5_GPIOB_MASK              0xC0FC90U
#define CH5_GPIO_HAS_SET            TRUE
/* EDGE_TYPE selects both edges in hardware. The driver re-arms the lines
   whose bit does not read back.*/
#define CH5_GPIO_SOFT_EDGES         FALSE

/* UART attributes.*/
#define CH5_HAS_UART0               TRUE
#define CH5_HAS_UART1               TRUE
#define CH5_HAS_UART2               TRUE
#define CH5_HAS_UART3               TRUE

/* USB attributes. The full speed controller, device mode, on PB10 (D-)
   and PB11 (D+), datasheet chapter 17. WCH_USBFS_CH5 selects the CH5 variant
   of the USBFSv2 driver. Its DMA addresses are offsets into the SRAM, whose
   size limits them.*/
#define CH5_HAS_USBFS               TRUE
#define WCH_USBFS_CH5               TRUE
#define WCH_USBFS_SRAM_SIZE         (26U * 1024U)
#define WCH_USBFS_DEBUG_PINS        FALSE

/* Radio attributes. The type selects the register layout and the settings,
   the base address is the one of the memory that the radio can access.*/
#define CH5_HAS_RADIO               TRUE
#define CH5_RADIO_TYPE              592U
#define CH5_RADIO_RAM_BASE          0x20000000U
/** @} */

#endif /* CH5_REGISTRY_H */

/** @} */
