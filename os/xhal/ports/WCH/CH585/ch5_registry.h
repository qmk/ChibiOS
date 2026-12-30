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
 * @file    CH585/ch5_registry.h
 * @brief   CH585M package capabilities.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef CH5_REGISTRY_H
#define CH5_REGISTRY_H

#if !defined(CH585M)
#error "Select the CH585M package in board.h"
#endif

/*===========================================================================*/
/* Platform capabilities.                                                    */
/*===========================================================================*/

/**
 * @name    CH585M capabilities
 * @{
 */
/* GPIO attributes. Masks of the pads bonded out in the package.*/
#define CH5_GPIOA_MASK              0x00FFFFU
#define CH5_GPIOB_MASK              0xFFFFFFU
#define CH5_GPIO_HAS_SET            TRUE
/* The CH585 has edge polarity in OUT but no EDGE_TYPE registers.
   Keep the default interrupt routing for PB8 and PB9.*/
#define CH5_GPIO_SOFT_EDGES         TRUE
#define CH5_GPIOB_IRQ_MASK          0x00FFFFU

/* UART attributes.*/
#define CH5_HAS_UART0               TRUE
#define CH5_HAS_UART1               TRUE
#define CH5_HAS_UART2               TRUE
#define CH5_HAS_UART3               TRUE

/* Radio attributes. The type selects the register layout and the settings,
   the base address is the one of the memory that the radio can access.*/
#define CH5_HAS_RADIO               TRUE
#define CH5_RADIO_TYPE              585U
#define CH5_RADIO_RAM_BASE          0x20000000U
/** @} */

#endif /* CH5_REGISTRY_H */

/** @} */
