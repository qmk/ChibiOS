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
 * @file    CH572/ch5_registry.h
 * @brief   CH572D and CH570D package capabilities.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef CH5_REGISTRY_H
#define CH5_REGISTRY_H

#if defined(CH572D) == defined(CH570D)
#error "Select exactly one of CH572D and CH570D in board.h"
#elif defined(CH570D)
#define CH5_EXPECTED_ID             0x70U
#else
#define CH5_EXPECTED_ID             0x72U
#endif

/*===========================================================================*/
/* Platform capabilities.                                                    */
/*===========================================================================*/

/**
 * @name    CH572D and CH570D capabilities
 * @{
 */
/* GPIO attributes. Masks of the pads bonded out in the package.*/
#define CH5_GPIOA_MASK              0x000FFFU
#define CH5_GPIO_HAS_SET            TRUE
/* EDGE_TYPE selects both edges in hardware. The driver re-arms the lines
   whose bit does not read back.*/
#define CH5_GPIO_SOFT_EDGES         FALSE

/* UART attributes.*/
#define CH5_HAS_UART0               FALSE
#define CH5_HAS_UART1               TRUE
#define CH5_HAS_UART2               FALSE
#define CH5_HAS_UART3               FALSE

/* USB attributes. The full speed controller, device mode, on PA0 (D-) and
   PA1 (D+), datasheet chapter 16. The two pads are also the debug pins,
   the driver takes them from the debug interface. WCH_USBFS_CH5 selects the
   CH5 variant of the USBFSv2 driver. Its DMA addresses are offsets into the
   SRAM, whose size limits them.*/
#define CH5_HAS_USBFS               TRUE
#define WCH_USBFS_CH5               TRUE
#define WCH_USBFS_SRAM_SIZE         (12U * 1024U)
#define WCH_USBFS_DEBUG_PINS        TRUE

/* Radio attributes. The type selects the register layout and the settings,
   the base address is the one of the memory that the radio can access. The
   radio of the CH570 does not support Bluetooth.*/
#if defined(CH572D)
#define CH5_HAS_RADIO               TRUE
#else
#define CH5_HAS_RADIO               FALSE
#endif
#define CH5_RADIO_TYPE              572U
#define CH5_RADIO_RAM_BASE          0x20000000U
/** @} */

#endif /* CH5_REGISTRY_H */

/** @} */
