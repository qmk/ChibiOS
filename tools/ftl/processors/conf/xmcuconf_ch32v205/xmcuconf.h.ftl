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
 * CH32V205 drivers configuration.
 * The following settings override the default settings present in
 * the various device driver implementation headers.
 * Note that the settings for each driver only have effect if the whole
 * driver is enabled in xhalconf.h.
 *
 * IRQ priorities:
 * 3...0        Lowest...Highest.
 * In the advanced kernel mode levels 0 and 1 are the fast interrupts
 * class, the drivers must use levels 2 and 3.
 */

#ifndef XMCUCONF_H
#define XMCUCONF_H

#define __CH32V205_XMCUCONF__

/*
 * HAL driver system settings.
 */
#define CH32_NO_INIT                        ${doc.CH32_NO_INIT!"FALSE"}
#define CH32_HSE_ENABLED                    ${doc.CH32_HSE_ENABLED!"TRUE"}
#define CH32_LSI_ENABLED                    ${doc.CH32_LSI_ENABLED!"FALSE"}
#define CH32_LSE_ENABLED                    ${doc.CH32_LSE_ENABLED!"FALSE"}
#define CH32_SW                             ${doc.CH32_SW!"CH32_SW_PLL"}
#define CH32_PLLSRC                         ${doc.CH32_PLLSRC!"CH32_PLLSRC_HSE"}
#define CH32_PLLPRE_VALUE                   ${doc.CH32_PLLPRE_VALUE!"1"}
#define CH32_PLLMUL_VALUE                   ${doc.CH32_PLLMUL_VALUE!"18"}
#define CH32_HPRE                           ${doc.CH32_HPRE!"CH32_HPRE_DIV1"}
#define CH32_PPRE1                          ${doc.CH32_PPRE1!"CH32_PPRE1_DIV2"}
#define CH32_PPRE2                          ${doc.CH32_PPRE2!"CH32_PPRE2_DIV2"}
#define CH32_RTCSEL                         ${doc.CH32_RTCSEL!"CH32_RTCSEL_NOCLOCK"}
#define CH32_FLASH_PREFETCH                 ${doc.CH32_FLASH_PREFETCH!"TRUE"}
#define CH32_PCLK_MAX                       ${doc.CH32_PCLK_MAX!"144000000U"}
#define CH32_CFG_OSCILLATORS_STARTUP_TIME   ${doc.CH32_CFG_OSCILLATORS_STARTUP_TIME!"20000U"}
#define CH32_CFG_LSE_STARTUP_TIME           ${doc.CH32_CFG_LSE_STARTUP_TIME!"5000000U"}

/*
 * USBHS PLL settings.
 */
#define CH32_USBHSPLLSRC                    ${doc.CH32_USBHSPLLSRC!"CH32_USBHSPLLSRC_HSE"}
#define CH32_USBHSPLLDIV_VALUE              ${doc.CH32_USBHSPLLDIV_VALUE!"1"}

/*
 * IRQ system settings.
 */
#define CH32_IRQ_ADC1_PRIORITY              ${doc.CH32_IRQ_ADC1_PRIORITY!"3"}
#define CH32_IRQ_CAN1_PRIORITY              ${doc.CH32_IRQ_CAN1_PRIORITY!"3"}
#define CH32_IRQ_RTC_PRIORITY               ${doc.CH32_IRQ_RTC_PRIORITY!"3"}
#define CH32_IRQ_TIM1_UP_PRIORITY           ${doc.CH32_IRQ_TIM1_UP_PRIORITY!"3"}
#define CH32_IRQ_TIM1_CC_PRIORITY           ${doc.CH32_IRQ_TIM1_CC_PRIORITY!"3"}
#define CH32_IRQ_TIM2_PRIORITY              ${doc.CH32_IRQ_TIM2_PRIORITY!"3"}
#define CH32_IRQ_TIM3_PRIORITY              ${doc.CH32_IRQ_TIM3_PRIORITY!"3"}
#define CH32_IRQ_TIM4_PRIORITY              ${doc.CH32_IRQ_TIM4_PRIORITY!"3"}
#define CH32_IRQ_USART1_PRIORITY            ${doc.CH32_IRQ_USART1_PRIORITY!"3"}
#define CH32_IRQ_USART2_PRIORITY            ${doc.CH32_IRQ_USART2_PRIORITY!"3"}
#define CH32_IRQ_USART3_PRIORITY            ${doc.CH32_IRQ_USART3_PRIORITY!"3"}
#define CH32_IRQ_USART4_PRIORITY            ${doc.CH32_IRQ_USART4_PRIORITY!"3"}
#define CH32_IRQ_USART5_PRIORITY            ${doc.CH32_IRQ_USART5_PRIORITY!"3"}
#define CH32_IRQ_USART6_PRIORITY            ${doc.CH32_IRQ_USART6_PRIORITY!"3"}
#define CH32_IRQ_USART7_PRIORITY            ${doc.CH32_IRQ_USART7_PRIORITY!"3"}
#define CH32_IRQ_USART8_PRIORITY            ${doc.CH32_IRQ_USART8_PRIORITY!"3"}
#define CH32_IRQ_I2C1_PRIORITY              ${doc.CH32_IRQ_I2C1_PRIORITY!"3"}
#define CH32_IRQ_I2C2_PRIORITY              ${doc.CH32_IRQ_I2C2_PRIORITY!"3"}
#define CH32_IRQ_SPI1_PRIORITY              ${doc.CH32_IRQ_SPI1_PRIORITY!"3"}
#define CH32_IRQ_SPI2_PRIORITY              ${doc.CH32_IRQ_SPI2_PRIORITY!"3"}
#define CH32_IRQ_USBHS_PRIORITY             ${doc.CH32_IRQ_USBHS_PRIORITY!"2"}

/*
 * ADC driver system settings.
 */
#define CH32_ADC_USE_ADC1                   ${doc.CH32_ADC_USE_ADC1!"FALSE"}
#define CH32_ADC_ADCPRE                     ${doc.CH32_ADC_ADCPRE!"CH32_ADC_ADCPRE_DIV8"}
#define CH32_ADC_ADC1_DMA_PRIORITY          ${doc.CH32_ADC_ADC1_DMA_PRIORITY!"2"}

/*
 * CAN driver system settings.
 */
#define CH32_CAN_REPORT_ALL_ERRORS          ${doc.CH32_CAN_REPORT_ALL_ERRORS!"FALSE"}
#define CH32_CAN_USE_CAN1                   ${doc.CH32_CAN_USE_CAN1!"FALSE"}

/*
 * GPT driver system settings.
 */
#define CH32_GPT_USE_TIM1                   ${doc.CH32_GPT_USE_TIM1!"FALSE"}
#define CH32_GPT_USE_TIM2                   ${doc.CH32_GPT_USE_TIM2!"FALSE"}
#define CH32_GPT_USE_TIM3                   ${doc.CH32_GPT_USE_TIM3!"FALSE"}
#define CH32_GPT_USE_TIM4                   ${doc.CH32_GPT_USE_TIM4!"FALSE"}

/*
 * I2C driver system settings.
 */
#define CH32_I2C_USE_I2C1                   ${doc.CH32_I2C_USE_I2C1!"FALSE"}
#define CH32_I2C_USE_I2C2                   ${doc.CH32_I2C_USE_I2C2!"FALSE"}
#define CH32_I2C_I2C1_DMA_PRIORITY          ${doc.CH32_I2C_I2C1_DMA_PRIORITY!"1"}
#define CH32_I2C_I2C2_DMA_PRIORITY          ${doc.CH32_I2C_I2C2_DMA_PRIORITY!"1"}

/*
 * ICU driver system settings.
 */
#define CH32_ICU_USE_TIM1                   ${doc.CH32_ICU_USE_TIM1!"FALSE"}
#define CH32_ICU_USE_TIM2                   ${doc.CH32_ICU_USE_TIM2!"FALSE"}
#define CH32_ICU_USE_TIM3                   ${doc.CH32_ICU_USE_TIM3!"FALSE"}
#define CH32_ICU_USE_TIM4                   ${doc.CH32_ICU_USE_TIM4!"FALSE"}

/*
 * ST driver system settings.
 */
#define QINGKE_ST_IRQ_PRIORITY              ${doc.QINGKE_ST_IRQ_PRIORITY!"2"}

/*
 * PWM driver system settings.
 */
#define CH32_PWM_USE_TIM1                   ${doc.CH32_PWM_USE_TIM1!"FALSE"}
#define CH32_PWM_USE_TIM2                   ${doc.CH32_PWM_USE_TIM2!"FALSE"}
#define CH32_PWM_USE_TIM3                   ${doc.CH32_PWM_USE_TIM3!"FALSE"}
#define CH32_PWM_USE_TIM4                   ${doc.CH32_PWM_USE_TIM4!"FALSE"}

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
#define CH32_SPI_USE_SPI2                   ${doc.CH32_SPI_USE_SPI2!"FALSE"}
#define CH32_SPI_SPI1_DMA_PRIORITY          ${doc.CH32_SPI_SPI1_DMA_PRIORITY!"1"}
#define CH32_SPI_SPI2_DMA_PRIORITY          ${doc.CH32_SPI_SPI2_DMA_PRIORITY!"1"}
#define CH32_SPI_SELECT_MODE                ${doc.CH32_SPI_SELECT_MODE!"CH32_SPI_SELECT_MODE_LINE"}
#define CH32_SPI_DMA_ERROR_HOOK(spip)       ${doc.CH32_SPI_DMA_ERROR_HOOK!"chSysHalt(\"DMA failure\")"}

/*
 * USB driver system settings.
 */
#define CH32_USB_USE_USBHS                  ${doc.CH32_USB_USE_USBHS!"FALSE"}
#define CH32_USB_USBHS_HIGH_SPEED           ${doc.CH32_USB_USBHS_HIGH_SPEED!"FALSE"}
#define CH32_USB_USBHS_BUFFERS_SIZE         ${doc.CH32_USB_USBHS_BUFFERS_SIZE!"1536U"}
#define CH32_USB_USBHS_SOF_INTERRUPT        ${doc.CH32_USB_USBHS_SOF_INTERRUPT!"TRUE"}
#define CH32_USB_USBHS_NAK_STATISTICS       ${doc.CH32_USB_USBHS_NAK_STATISTICS!"FALSE"}

#endif /* XMCUCONF_H */
