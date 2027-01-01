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
 * @file    CH32X035/ch32_rcc.h
 * @brief   RCC helper driver header.
 * @note    This file requires definitions from the device header
 *          @p ch32x035.h.
 * @note    The generic operations modify registers shared by all the
 *          peripherals, each one does it within a critical zone: different
 *          drivers can be started and stopped by concurrent threads.
 *
 * @addtogroup CH32X035_RCC
 * @{
 */

#ifndef CH32_RCC_H
#define CH32_RCC_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @name    Generic RCC operations
 * @{
 */
/**
 * @brief   Enables the clock of one or more peripherals on the PB1 bus.
 * @note    The register is read back, the clock is running on return.
 *
 * @param[in] mask      PB1 peripherals mask
 * @param[in] lp        low power enable flag, not used by this device
 *
 * @api
 */
#define rccEnablePB1(mask, lp) {                                            \
  syssts_t rcc_sts = chSysGetStatusAndLockX();                              \
                                                                            \
  RCC->APB1PCENR |= (mask);                                                 \
  (void)RCC->APB1PCENR;                                                     \
  chSysRestoreStatusX(rcc_sts);                                             \
  (void)(lp);                                                               \
}

/**
 * @brief   Disables the clock of one or more peripherals on the PB1 bus.
 *
 * @param[in] mask      PB1 peripherals mask
 *
 * @api
 */
#define rccDisablePB1(mask) {                                               \
  syssts_t rcc_sts = chSysGetStatusAndLockX();                              \
                                                                            \
  RCC->APB1PCENR &= ~(mask);                                                \
  (void)RCC->APB1PCENR;                                                     \
  chSysRestoreStatusX(rcc_sts);                                             \
}

/**
 * @brief   Resets one or more peripherals on the PB1 bus.
 *
 * @param[in] mask      PB1 peripherals mask
 *
 * @api
 */
#define rccResetPB1(mask) {                                                 \
  syssts_t rcc_sts = chSysGetStatusAndLockX();                              \
                                                                            \
  RCC->APB1PRSTR |= (mask);                                                 \
  RCC->APB1PRSTR &= ~(mask);                                                \
  (void)RCC->APB1PRSTR;                                                     \
  chSysRestoreStatusX(rcc_sts);                                             \
}

/**
 * @brief   Enables the clock of one or more peripherals on the PB2 bus.
 * @note    The register is read back, the clock is running on return.
 *
 * @param[in] mask      PB2 peripherals mask
 * @param[in] lp        low power enable flag, not used by this device
 *
 * @api
 */
#define rccEnablePB2(mask, lp) {                                            \
  syssts_t rcc_sts = chSysGetStatusAndLockX();                              \
                                                                            \
  RCC->APB2PCENR |= (mask);                                                 \
  (void)RCC->APB2PCENR;                                                     \
  chSysRestoreStatusX(rcc_sts);                                             \
  (void)(lp);                                                               \
}

/**
 * @brief   Disables the clock of one or more peripherals on the PB2 bus.
 *
 * @param[in] mask      PB2 peripherals mask
 *
 * @api
 */
#define rccDisablePB2(mask) {                                               \
  syssts_t rcc_sts = chSysGetStatusAndLockX();                              \
                                                                            \
  RCC->APB2PCENR &= ~(mask);                                                \
  (void)RCC->APB2PCENR;                                                     \
  chSysRestoreStatusX(rcc_sts);                                             \
}

/**
 * @brief   Resets one or more peripherals on the PB2 bus.
 *
 * @param[in] mask      PB2 peripherals mask
 *
 * @api
 */
#define rccResetPB2(mask) {                                                 \
  syssts_t rcc_sts = chSysGetStatusAndLockX();                              \
                                                                            \
  RCC->APB2PRSTR |= (mask);                                                 \
  RCC->APB2PRSTR &= ~(mask);                                                \
  (void)RCC->APB2PRSTR;                                                     \
  chSysRestoreStatusX(rcc_sts);                                             \
}

/**
 * @brief   Enables the clock of one or more peripherals on the HB bus.
 * @note    The register is read back, the clock is running on return.
 *
 * @param[in] mask      HB peripherals mask
 * @param[in] lp        low power enable flag, not used by this device
 *
 * @api
 */
#define rccEnableHB(mask, lp) {                                             \
  syssts_t rcc_sts = chSysGetStatusAndLockX();                              \
                                                                            \
  RCC->AHBPCENR |= (mask);                                                  \
  (void)RCC->AHBPCENR;                                                      \
  chSysRestoreStatusX(rcc_sts);                                             \
  (void)(lp);                                                               \
}

/**
 * @brief   Disables the clock of one or more peripherals on the HB bus.
 *
 * @param[in] mask      HB peripherals mask
 *
 * @api
 */
#define rccDisableHB(mask) {                                                \
  syssts_t rcc_sts = chSysGetStatusAndLockX();                              \
                                                                            \
  RCC->AHBPCENR &= ~(mask);                                                 \
  (void)RCC->AHBPCENR;                                                      \
  chSysRestoreStatusX(rcc_sts);                                             \
}

/**
 * @brief   Resets one or more peripherals on the HB bus.
 *
 * @param[in] mask      HB peripherals mask
 *
 * @api
 */
#define rccResetHB(mask) {                                                  \
  syssts_t rcc_sts = chSysGetStatusAndLockX();                              \
                                                                            \
  RCC->AHBRSTR |= (mask);                                                   \
  RCC->AHBRSTR &= ~(mask);                                                  \
  (void)RCC->AHBRSTR;                                                       \
  chSysRestoreStatusX(rcc_sts);                                             \
}
/** @} */

/**
 * @name    GPIO and AFIO peripherals specific RCC operations
 * @{
 */
/**
 * @brief   Enables the clock of the AFIO block and of all the GPIO ports.
 *
 * @api
 */
#define rccEnableGPIO(lp)                                                   \
  rccEnablePB2(RCC_APB2PCENR_AFIOEN | RCC_APB2PCENR_IOPAEN |                \
               RCC_APB2PCENR_IOPBEN | RCC_APB2PCENR_IOPCEN, lp)
/** @} */

/**
 * @name    DMA peripherals specific RCC operations
 * @{
 */
/**
 * @brief   Enables the DMA1 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableDMA1(lp) rccEnableHB(RCC_AHBPCENR_DMA1EN, lp)

/**
 * @brief   Disables the DMA1 clock.
 *
 * @api
 */
#define rccDisableDMA1() rccDisableHB(RCC_AHBPCENR_DMA1EN)
/** @} */

/**
 * @name    TIM peripherals specific RCC operations
 * @{
 */
/**
 * @brief   Enables the TIM1 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableTIM1(lp) rccEnablePB2(RCC_APB2PCENR_TIM1EN, lp)

/**
 * @brief   Disables the TIM1 clock.
 *
 * @api
 */
#define rccDisableTIM1() rccDisablePB2(RCC_APB2PCENR_TIM1EN)

/**
 * @brief   Resets the TIM1 peripheral.
 *
 * @api
 */
#define rccResetTIM1() rccResetPB2(RCC_APB2PRSTR_TIM1RST)

/**
 * @brief   Enables the TIM2 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableTIM2(lp) rccEnablePB1(RCC_APB1PCENR_TIM2EN, lp)

/**
 * @brief   Disables the TIM2 clock.
 *
 * @api
 */
#define rccDisableTIM2() rccDisablePB1(RCC_APB1PCENR_TIM2EN)

/**
 * @brief   Resets the TIM2 peripheral.
 *
 * @api
 */
#define rccResetTIM2() rccResetPB1(RCC_APB1PRSTR_TIM2RST)

/**
 * @brief   Enables the TIM3 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableTIM3(lp) rccEnablePB1(RCC_APB1PCENR_TIM3EN, lp)

/**
 * @brief   Disables the TIM3 clock.
 *
 * @api
 */
#define rccDisableTIM3() rccDisablePB1(RCC_APB1PCENR_TIM3EN)

/**
 * @brief   Resets the TIM3 peripheral.
 *
 * @api
 */
#define rccResetTIM3() rccResetPB1(RCC_APB1PRSTR_TIM3RST)
/** @} */

/**
 * @name    USART peripherals specific RCC operations
 * @{
 */
/**
 * @brief   Enables the USART1 peripheral clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSART1(lp) rccEnablePB2(RCC_APB2PCENR_USART1EN, lp)

/**
 * @brief   Disables the USART1 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART1() rccDisablePB2(RCC_APB2PCENR_USART1EN)

/**
 * @brief   Resets the USART1 peripheral.
 *
 * @api
 */
#define rccResetUSART1() rccResetPB2(RCC_APB2PRSTR_USART1RST)

/**
 * @brief   Enables the USART2 peripheral clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSART2(lp) rccEnablePB1(RCC_APB1PCENR_USART2EN, lp)

/**
 * @brief   Disables the USART2 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART2() rccDisablePB1(RCC_APB1PCENR_USART2EN)

/**
 * @brief   Resets the USART2 peripheral.
 *
 * @api
 */
#define rccResetUSART2() rccResetPB1(RCC_APB1PRSTR_USART2RST)

/**
 * @brief   Enables the USART3 peripheral clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSART3(lp) rccEnablePB1(RCC_APB1PCENR_USART3EN, lp)

/**
 * @brief   Disables the USART3 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART3() rccDisablePB1(RCC_APB1PCENR_USART3EN)

/**
 * @brief   Resets the USART3 peripheral.
 *
 * @api
 */
#define rccResetUSART3() rccResetPB1(RCC_APB1PRSTR_USART3RST)

/**
 * @brief   Enables the USART4 peripheral clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSART4(lp) rccEnablePB1(RCC_APB1PCENR_USART4EN, lp)

/**
 * @brief   Disables the USART4 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART4() rccDisablePB1(RCC_APB1PCENR_USART4EN)

/**
 * @brief   Resets the USART4 peripheral.
 *
 * @api
 */
#define rccResetUSART4() rccResetPB1(RCC_APB1PRSTR_USART4RST)
/** @} */

/**
 * @name    I2C peripherals specific RCC operations
 * @{
 */
/**
 * @brief   Enables the I2C1 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableI2C1(lp) rccEnablePB1(RCC_APB1PCENR_I2C1EN, lp)

/**
 * @brief   Disables the I2C1 clock.
 *
 * @api
 */
#define rccDisableI2C1() rccDisablePB1(RCC_APB1PCENR_I2C1EN)

/**
 * @brief   Resets the I2C1 peripheral.
 *
 * @api
 */
#define rccResetI2C1() rccResetPB1(RCC_APB1PRSTR_I2C1RST)
/** @} */

/**
 * @name    SPI peripherals specific RCC operations
 * @{
 */
/**
 * @brief   Enables the SPI1 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableSPI1(lp) rccEnablePB2(RCC_APB2PCENR_SPI1EN, lp)

/**
 * @brief   Disables the SPI1 clock.
 *
 * @api
 */
#define rccDisableSPI1() rccDisablePB2(RCC_APB2PCENR_SPI1EN)

/**
 * @brief   Resets the SPI1 peripheral.
 *
 * @api
 */
#define rccResetSPI1() rccResetPB2(RCC_APB2PRSTR_SPI1RST)
/** @} */

/**
 * @name    USB peripherals specific RCC operations
 * @{
 */
/**
 * @brief   Enables the USBFS peripheral clock.
 * @note    The controller is clocked at 48MHz by the HSI whatever the HB
 *          clock, reference manual section 3.3.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSBFS(lp) rccEnableHB(RCC_AHBPCENR_USBFSEN, lp)

/**
 * @brief   Disables the USBFS peripheral clock.
 *
 * @api
 */
#define rccDisableUSBFS() rccDisableHB(RCC_AHBPCENR_USBFSEN)

/**
 * @brief   Resets the USBFS peripheral.
 *
 * @api
 */
#define rccResetUSBFS() rccResetHB(RCC_AHBRSTR_USBFSRST)
/** @} */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

/*===========================================================================*/
/* Driver inline functions.                                                  */
/*===========================================================================*/

#endif /* CH32_RCC_H */

/** @} */
