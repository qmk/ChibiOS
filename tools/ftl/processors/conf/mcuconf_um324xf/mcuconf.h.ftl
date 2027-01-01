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
[@pp.changeOutputFile name="mcuconf.h" /]
/*
[@license.EmitLicenseAsText /]
*/

/*
 * UM324xF drivers configuration.
 * The following settings override the default settings present in
 * the various device driver implementation headers.
 * Note that the settings for each driver only have effect if the whole
 * driver is enabled in halconf.h.
 *
 * IRQ priorities:
 * 15...0       Lowest...Highest.
 */

#ifndef MCUCONF_H
#define MCUCONF_H

#define UM324xF_MCUCONF
#define UM3241F_MCUCONF
#define UM3247F_MCUCONF

/*
 * HAL driver system settings.
 */
#define UM32_NO_INIT                        ${doc.UM32_NO_INIT!"FALSE"}
#define UM32_ALLOW_OVERCLOCK                ${doc.UM32_ALLOW_OVERCLOCK!"FALSE"}
#define UM32_PLL0_DM                        ${doc.UM32_PLL0_DM!"(UM32_XTHCLK / 1000000U)"}
#define UM32_PLL0_DN                        ${doc.UM32_PLL0_DN!"576U"}
#define UM32_PLL0_DP                        ${doc.UM32_PLL0_DP!"2U"}
#define UM32_HPRE                           ${doc.UM32_HPRE!"UM32_HPRE_DIV1"}
#define UM32_PPRE0                          ${doc.UM32_PPRE0!"UM32_PPRE0_DIV2"}
#define UM32_PPRE1                          ${doc.UM32_PPRE1!"UM32_PPRE1_DIV1"}
#define UM32_PPRE2                          ${doc.UM32_PPRE2!"UM32_PPRE2_DIV1"}
#define UM32_PPRE3                          ${doc.UM32_PPRE3!"UM32_PPRE3_DIV4"}
#define UM32_TIM_CLK_SEL1                   ${doc.UM32_TIM_CLK_SEL1!"UM32_TIM_CLK_SEL1_PCLK1"}
#define UM32_TIM_CLK_SEL2                   ${doc.UM32_TIM_CLK_SEL2!"UM32_TIM_CLK_SEL2_PCLK2"}

/*
 * IRQ system settings.
 */
#define UM32_IRQ_EXTI_PRIORITY              ${doc.UM32_IRQ_EXTI_PRIORITY!"6"}

/*
 * ST driver system settings.
 */
#define UM32_ST_IRQ_PRIORITY                ${doc.UM32_ST_IRQ_PRIORITY!"8"}
#define UM32_ST_USE_TIMER                   ${doc.UM32_ST_USE_TIMER!"2"}

/*
 * SIO driver system settings.
 */
#define UM32_SIO_USE_UART1                  ${doc.UM32_SIO_USE_UART1!"FALSE"}
#define UM32_SIO_USE_UART2                  ${doc.UM32_SIO_USE_UART2!"FALSE"}
#define UM32_SIO_USE_UART3                  ${doc.UM32_SIO_USE_UART3!"FALSE"}
#define UM32_SIO_USE_UART4                  ${doc.UM32_SIO_USE_UART4!"FALSE"}
#define UM32_SIO_USE_UART5                  ${doc.UM32_SIO_USE_UART5!"FALSE"}
#define UM32_SIO_USE_UART6                  ${doc.UM32_SIO_USE_UART6!"FALSE"}
#define UM32_SIO_UART1_IRQ_PRIORITY         ${doc.UM32_SIO_UART1_IRQ_PRIORITY!"12"}
#define UM32_SIO_UART2_IRQ_PRIORITY         ${doc.UM32_SIO_UART2_IRQ_PRIORITY!"12"}
#define UM32_SIO_UART3_IRQ_PRIORITY         ${doc.UM32_SIO_UART3_IRQ_PRIORITY!"12"}
#define UM32_SIO_UART4_IRQ_PRIORITY         ${doc.UM32_SIO_UART4_IRQ_PRIORITY!"12"}
#define UM32_SIO_UART5_IRQ_PRIORITY         ${doc.UM32_SIO_UART5_IRQ_PRIORITY!"12"}
#define UM32_SIO_UART6_IRQ_PRIORITY         ${doc.UM32_SIO_UART6_IRQ_PRIORITY!"12"}

#endif /* MCUCONF_H */
