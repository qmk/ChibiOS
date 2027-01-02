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
 * CH32X035 drivers configuration.
 * The following settings override the default settings present in
 * the various device driver implementation headers.
 * Note that the settings for each driver only have effect if the whole
 * driver is enabled in xhalconf.h.
 *
 * IRQ priorities:
 * 7...0        Lowest...Highest.
 * The kernel runs in the simplified mode on this core, every level is a
 * kernel level.
 */

#ifndef XMCUCONF_H
#define XMCUCONF_H

#define __CH32X035_XMCUCONF__

/*
 * HAL driver system settings.
 * The 48MHz internal oscillator divided by the HB prescaler.
 */
#define CH32_NO_INIT                        ${doc.CH32_NO_INIT!"FALSE"}
#define CH32_HPRE                           ${doc.CH32_HPRE!"CH32_HPRE_DIV1"}

/*
 * IRQ system settings.
 */
#define CH32_IRQ_TIM1_UP_PRIORITY           ${doc.CH32_IRQ_TIM1_UP_PRIORITY!"6"}
#define CH32_IRQ_TIM1_CC_PRIORITY           ${doc.CH32_IRQ_TIM1_CC_PRIORITY!"6"}
#define CH32_IRQ_TIM2_UP_PRIORITY           ${doc.CH32_IRQ_TIM2_UP_PRIORITY!"6"}
#define CH32_IRQ_TIM2_CC_PRIORITY           ${doc.CH32_IRQ_TIM2_CC_PRIORITY!"6"}
#define CH32_IRQ_TIM3_PRIORITY              ${doc.CH32_IRQ_TIM3_PRIORITY!"6"}
#define CH32_IRQ_USART1_PRIORITY            ${doc.CH32_IRQ_USART1_PRIORITY!"6"}
#define CH32_IRQ_USART2_PRIORITY            ${doc.CH32_IRQ_USART2_PRIORITY!"6"}
#define CH32_IRQ_USART3_PRIORITY            ${doc.CH32_IRQ_USART3_PRIORITY!"6"}
#define CH32_IRQ_USART4_PRIORITY            ${doc.CH32_IRQ_USART4_PRIORITY!"6"}
#define CH32_IRQ_I2C1_PRIORITY              ${doc.CH32_IRQ_I2C1_PRIORITY!"6"}
#define CH32_IRQ_SPI1_PRIORITY              ${doc.CH32_IRQ_SPI1_PRIORITY!"6"}
#define CH32_IRQ_USBFS_PRIORITY             ${doc.CH32_IRQ_USBFS_PRIORITY!"5"}

/*
 * GPT driver system settings.
 */
#define CH32_GPT_USE_TIM1                   ${doc.CH32_GPT_USE_TIM1!"FALSE"}
#define CH32_GPT_USE_TIM2                   ${doc.CH32_GPT_USE_TIM2!"FALSE"}
#define CH32_GPT_USE_TIM3                   ${doc.CH32_GPT_USE_TIM3!"FALSE"}

/*
 * I2C driver system settings.
 */
#define CH32_I2C_USE_I2C1                   ${doc.CH32_I2C_USE_I2C1!"FALSE"}
#define CH32_I2C_I2C1_DMA_PRIORITY          ${doc.CH32_I2C_I2C1_DMA_PRIORITY!"1"}

/*
 * ICU driver system settings.
 */
#define CH32_ICU_USE_TIM1                   ${doc.CH32_ICU_USE_TIM1!"FALSE"}
#define CH32_ICU_USE_TIM2                   ${doc.CH32_ICU_USE_TIM2!"FALSE"}
#define CH32_ICU_USE_TIM3                   ${doc.CH32_ICU_USE_TIM3!"FALSE"}

/*
 * ST driver system settings.
 */
#define QINGKE_ST_IRQ_PRIORITY              ${doc.QINGKE_ST_IRQ_PRIORITY!"4"}

/*
 * PWM driver system settings.
 */
#define CH32_PWM_USE_TIM1                   ${doc.CH32_PWM_USE_TIM1!"FALSE"}
#define CH32_PWM_USE_TIM2                   ${doc.CH32_PWM_USE_TIM2!"FALSE"}
#define CH32_PWM_USE_TIM3                   ${doc.CH32_PWM_USE_TIM3!"FALSE"}

/*
 * SIO driver system settings.
 */
#define CH32_SIO_USE_USART1                 ${doc.CH32_SIO_USE_USART1!"FALSE"}
#define CH32_SIO_USE_USART2                 ${doc.CH32_SIO_USE_USART2!"FALSE"}
#define CH32_SIO_USE_USART3                 ${doc.CH32_SIO_USE_USART3!"FALSE"}
#define CH32_SIO_USE_USART4                 ${doc.CH32_SIO_USE_USART4!"FALSE"}
#define CH32_SIO_USE_USART5                 ${doc.CH32_SIO_USE_USART5!"FALSE"}
#define CH32_SIO_USE_USART6                 ${doc.CH32_SIO_USE_USART6!"FALSE"}
#define CH32_SIO_USE_USART7                 ${doc.CH32_SIO_USE_USART7!"FALSE"}
#define CH32_SIO_USE_USART8                 ${doc.CH32_SIO_USE_USART8!"FALSE"}

/*
 * EFL driver system settings.
 */
#define CH32_EFL_REWRITABLE                 ${doc.CH32_EFL_REWRITABLE!"FALSE"}
#define CH32_EFL_PROGRAM_TIMEOUT_US         ${doc.CH32_EFL_PROGRAM_TIMEOUT_US!"25000U"}
#define CH32_EFL_ERASE_TIMEOUT_US           ${doc.CH32_EFL_ERASE_TIMEOUT_US!"75000U"}

/*
 * SPI driver system settings.
 */
#define CH32_SPI_USE_SPI1                   ${doc.CH32_SPI_USE_SPI1!"FALSE"}
#define CH32_SPI_SPI1_DMA_PRIORITY          ${doc.CH32_SPI_SPI1_DMA_PRIORITY!"1"}
#define CH32_SPI_SELECT_MODE                ${doc.CH32_SPI_SELECT_MODE!"CH32_SPI_SELECT_MODE_LINE"}
#define CH32_SPI_DMA_ERROR_HOOK(spip)       ${doc.CH32_SPI_DMA_ERROR_HOOK!"chSysHalt(\"DMA failure\")"}

/*
 * USB driver system settings.
 */
#define CH32_USB_USE_USBFS                  ${doc.CH32_USB_USE_USBFS!"FALSE"}
#define CH32_USB_USBFS_VDD_5V               ${doc.CH32_USB_USBFS_VDD_5V!"TRUE"}
#define CH32_USB_USBFS_SOF_NOTIFY           ${doc.CH32_USB_USBFS_SOF_NOTIFY!"TRUE"}
#define CH32_USB_USBFS_BUFFERS_SIZE         ${doc.CH32_USB_USBFS_BUFFERS_SIZE!"768U"}
#define CH32_USB_USBFS_WAKEUP_DURATION      ${doc.CH32_USB_USBFS_WAKEUP_DURATION!"8U"}

#endif /* XMCUCONF_H */
