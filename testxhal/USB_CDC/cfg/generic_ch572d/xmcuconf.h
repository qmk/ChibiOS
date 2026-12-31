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
 * CH572 drivers configuration.
 * IRQ priorities range from 7 (lowest) to 0 (highest). In simplified
 * priority mode all interrupt handlers can use the kernel.
 */

#ifndef XMCUCONF_H
#define XMCUCONF_H

#define __CH572_XMCUCONF__

/* HSE / 5 (reset), HSE / 2, PLL / 10 or PLL / 6, in Hz.*/
#define CH5_SYSCLK                          60000000U

#define CH5_SIO_USE_UART1                   FALSE

/* HCLK in Hz from which part of the UART fast path runs from flash,
   zero keeps all of it in SRAM.*/
#define CH5_SIO_COMPACT_FROM                60000000U

/* USBFS device mode. EP0 and EP4 share a dedicated allocation. Starting
   USB takes the debug pins, PA0 and PA1.*/
#define CH5_USB_USE_USBFS                   TRUE
#define CH5_USB_USBFS_SOF_NOTIFY            TRUE
#define CH5_USB_USBFS_BUFFERS_SIZE          192U
#define CH5_USB_USBFS_WAKEUP_DURATION       8U

#define CH5_BLE_RADIO_USE_RADIO1            FALSE
#define CH5_BLE_RADIO_USE_LE_2M             FALSE

#define CH5_IRQ_RADIO_PRIORITY              3
#define CH5_IRQ_USBFS_PRIORITY              5
#define CH5_IRQ_UART_PRIORITY               5
#define CH5_IRQ_GPIO_PRIORITY               6
#define QINGKE_ST_IRQ_PRIORITY              4

#endif /* XMCUCONF_H */
