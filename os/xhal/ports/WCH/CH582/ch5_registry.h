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
 * @file    CH582/ch5_registry.h
 * @brief   CH582F package capabilities.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef CH5_REGISTRY_H
#define CH5_REGISTRY_H

#if !defined(CH582F)
#error "Select the CH582F package in board.h"
#endif

/*===========================================================================*/
/* Platform capabilities.                                                    */
/*===========================================================================*/

/**
 * @name    CH582F capabilities
 * @{
 */
/* GPIO attributes. Masks of the pads bonded out in the package.*/
#define CH5_GPIOA_MASK              0x00FF30U
#define CH5_GPIOB_MASK              0xC0FC90U
/* No SET register, the output latch is updated in a critical section.*/
#define CH5_GPIO_HAS_SET            FALSE
/* Edge polarity is in OUT, there are no EDGE_TYPE registers. Both-edges
   events are re-armed in software.*/
#define CH5_GPIO_SOFT_EDGES         TRUE

/* UART attributes.*/
#define CH5_HAS_UART0               TRUE
#define CH5_HAS_UART1               TRUE
#define CH5_HAS_UART2               TRUE
#define CH5_HAS_UART3               TRUE
/** @} */

#endif /* CH5_REGISTRY_H */

/** @} */
