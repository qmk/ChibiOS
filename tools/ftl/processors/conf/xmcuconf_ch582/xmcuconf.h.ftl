[#ftl]
[#--
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    This file is part of ChibiOS.

    ChibiOS is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation version 3 of the License.

    ChibiOS is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
  --]
[@pp.dropOutputFile /]
[#import "/@lib/libutils.ftl" as utils /]
[#import "/@lib/liblicense.ftl" as license /]
[@pp.changeOutputFile name="xmcuconf.h" /]
/*
[@license.EmitLicenseAsText /]
*/

/*
 * CH582 drivers configuration.
 * IRQ priorities range from 15 (lowest) to 0 (highest). In simplified
 * priority mode all interrupt handlers can use the kernel.
 */

#ifndef XMCUCONF_H
#define XMCUCONF_H

#define __CH582_XMCUCONF__

/* HSE / 5 (reset), HSE / 2, PLL / 10 or PLL / 8, in Hz.*/
#define CH5_SYSCLK                          ${doc.CH5_SYSCLK!"6400000U"}

#define CH5_SIO_USE_UART0                   ${doc.CH5_SIO_USE_UART0!"FALSE"}
#define CH5_SIO_USE_UART1                   ${doc.CH5_SIO_USE_UART1!"FALSE"}
#define CH5_SIO_USE_UART2                   ${doc.CH5_SIO_USE_UART2!"FALSE"}
#define CH5_SIO_USE_UART3                   ${doc.CH5_SIO_USE_UART3!"FALSE"}

/* HCLK in Hz from which part of the UART fast path runs from flash,
   zero keeps all of it in SRAM.*/
#define CH5_SIO_COMPACT_FROM                ${doc.CH5_SIO_COMPACT_FROM!"0U"}

#define CH5_IRQ_UART_PRIORITY               ${doc.CH5_IRQ_UART_PRIORITY!"5"}
#define CH5_IRQ_GPIO_PRIORITY               ${doc.CH5_IRQ_GPIO_PRIORITY!"6"}
#define QINGKE_ST_IRQ_PRIORITY              ${doc.QINGKE_ST_IRQ_PRIORITY!"4"}

#endif /* XMCUCONF_H */
