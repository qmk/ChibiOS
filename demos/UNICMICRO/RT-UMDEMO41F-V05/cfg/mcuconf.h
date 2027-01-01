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
#define UM32_NO_INIT                        FALSE
#define UM32_ALLOW_OVERCLOCK                FALSE
#define UM32_PLL0_DM                        (UM32_XTHCLK / 1000000U)
#define UM32_PLL0_DN                        576U
#define UM32_PLL0_DP                        2U
#define UM32_HPRE                           UM32_HPRE_DIV1
#define UM32_PPRE0                          UM32_PPRE0_DIV2
#define UM32_PPRE1                          UM32_PPRE1_DIV1
#define UM32_PPRE2                          UM32_PPRE2_DIV1
#define UM32_PPRE3                          UM32_PPRE3_DIV4
#define UM32_TIM_CLK_SEL1                   UM32_TIM_CLK_SEL1_PCLK1
#define UM32_TIM_CLK_SEL2                   UM32_TIM_CLK_SEL2_PCLK2

/*
 * IRQ system settings.
 */
#define UM32_IRQ_EXTI_PRIORITY              6

/*
 * ST driver system settings.
 */
#define UM32_ST_IRQ_PRIORITY                8
#define UM32_ST_USE_TIMER                   2

/*
 * SIO driver system settings.
 */
#define UM32_SIO_USE_UART1                  TRUE
#define UM32_SIO_USE_UART2                  FALSE
#define UM32_SIO_USE_UART3                  FALSE
#define UM32_SIO_USE_UART4                  FALSE
#define UM32_SIO_USE_UART5                  FALSE
#define UM32_SIO_USE_UART6                  FALSE
#define UM32_SIO_UART1_IRQ_PRIORITY         12
#define UM32_SIO_UART2_IRQ_PRIORITY         12
#define UM32_SIO_UART3_IRQ_PRIORITY         12
#define UM32_SIO_UART4_IRQ_PRIORITY         12
#define UM32_SIO_UART5_IRQ_PRIORITY         12
#define UM32_SIO_UART6_IRQ_PRIORITY         12

#endif /* MCUCONF_H */
