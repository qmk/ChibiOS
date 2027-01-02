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
 * @file    CH32V205/ch32_rcc.h
 * @brief   RCC helper driver header.
 * @note    This file requires definitions from the device header
 *          @p ch32v205.h.
 * @note    The generic operations modify registers shared by all the
 *          peripherals, each one does it within a critical zone: different
 *          drivers can be started and stopped by concurrent threads.
 *
 * @addtogroup CH32V205_RCC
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
  RCC->PB1PCENR |= (mask);                                                  \
  (void)RCC->PB1PCENR;                                                      \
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
  RCC->PB1PCENR &= ~(mask);                                                 \
  (void)RCC->PB1PCENR;                                                      \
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
  RCC->PB1PRSTR |= (mask);                                                  \
  RCC->PB1PRSTR &= ~(mask);                                                 \
  (void)RCC->PB1PRSTR;                                                      \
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
  RCC->PB2PCENR |= (mask);                                                  \
  (void)RCC->PB2PCENR;                                                      \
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
  RCC->PB2PCENR &= ~(mask);                                                 \
  (void)RCC->PB2PCENR;                                                      \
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
  RCC->PB2PRSTR |= (mask);                                                  \
  RCC->PB2PRSTR &= ~(mask);                                                 \
  (void)RCC->PB2PRSTR;                                                      \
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
  RCC->HBPCENR |= (mask);                                                   \
  (void)RCC->HBPCENR;                                                       \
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
  RCC->HBPCENR &= ~(mask);                                                  \
  (void)RCC->HBPCENR;                                                       \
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
  rccEnablePB2(RCC_PB2PCENR_AFIOEN | RCC_PB2PCENR_IOPAEN |                  \
               RCC_PB2PCENR_IOPBEN | RCC_PB2PCENR_IOPCEN |                  \
               RCC_PB2PCENR_IOPDEN | RCC_PB2PCENR_IOPEEN, lp)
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
#define rccEnableDMA1(lp) rccEnableHB(RCC_HBPCENR_DMA1EN, lp)

/**
 * @brief   Disables the DMA1 clock.
 *
 * @api
 */
#define rccDisableDMA1() rccDisableHB(RCC_HBPCENR_DMA1EN)

/**
 * @brief   Enables the DMA2 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableDMA2(lp) rccEnableHB(RCC_HBPCENR_DMA2EN, lp)

/**
 * @brief   Disables the DMA2 clock.
 *
 * @api
 */
#define rccDisableDMA2() rccDisableHB(RCC_HBPCENR_DMA2EN)
/** @} */

/**
 * @name    ADC peripherals specific RCC operations
 * @{
 */
/**
 * @brief   Enables the ADC1 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableADC1(lp) rccEnablePB2(RCC_PB2PCENR_ADCEN, lp)

/**
 * @brief   Disables the ADC1 clock.
 *
 * @api
 */
#define rccDisableADC1() rccDisablePB2(RCC_PB2PCENR_ADCEN)

/**
 * @brief   Resets the ADC1 peripheral.
 *
 * @api
 */
#define rccResetADC1() rccResetPB2(RCC_PB2PRSTR_ADCRST)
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
#define rccEnableTIM1(lp) rccEnablePB2(RCC_PB2PCENR_TIM1EN, lp)

/**
 * @brief   Disables the TIM1 clock.
 *
 * @api
 */
#define rccDisableTIM1() rccDisablePB2(RCC_PB2PCENR_TIM1EN)

/**
 * @brief   Resets the TIM1 peripheral.
 *
 * @api
 */
#define rccResetTIM1() rccResetPB2(RCC_PB2PRSTR_TIM1RST)

/**
 * @brief   Enables the TIM2 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableTIM2(lp) rccEnablePB1(RCC_PB1PCENR_TIM2EN, lp)

/**
 * @brief   Disables the TIM2 clock.
 *
 * @api
 */
#define rccDisableTIM2() rccDisablePB1(RCC_PB1PCENR_TIM2EN)

/**
 * @brief   Resets the TIM2 peripheral.
 *
 * @api
 */
#define rccResetTIM2() rccResetPB1(RCC_PB1PRSTR_TIM2RST)

/**
 * @brief   Enables the TIM3 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableTIM3(lp) rccEnablePB1(RCC_PB1PCENR_TIM3EN, lp)

/**
 * @brief   Disables the TIM3 clock.
 *
 * @api
 */
#define rccDisableTIM3() rccDisablePB1(RCC_PB1PCENR_TIM3EN)

/**
 * @brief   Resets the TIM3 peripheral.
 *
 * @api
 */
#define rccResetTIM3() rccResetPB1(RCC_PB1PRSTR_TIM3RST)

/**
 * @brief   Enables the TIM4 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableTIM4(lp) rccEnablePB1(RCC_PB1PCENR_TIM4EN, lp)

/**
 * @brief   Disables the TIM4 clock.
 *
 * @api
 */
#define rccDisableTIM4() rccDisablePB1(RCC_PB1PCENR_TIM4EN)

/**
 * @brief   Resets the TIM4 peripheral.
 *
 * @api
 */
#define rccResetTIM4() rccResetPB1(RCC_PB1PRSTR_TIM4RST)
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
#define rccEnableUSART1(lp) rccEnablePB2(RCC_PB2PCENR_USART1EN, lp)

/**
 * @brief   Disables the USART1 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART1() rccDisablePB2(RCC_PB2PCENR_USART1EN)

/**
 * @brief   Resets the USART1 peripheral.
 *
 * @api
 */
#define rccResetUSART1() rccResetPB2(RCC_PB2PRSTR_USART1RST)

/**
 * @brief   Enables the USART2 peripheral clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSART2(lp) rccEnablePB1(RCC_PB1PCENR_USART2EN, lp)

/**
 * @brief   Disables the USART2 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART2() rccDisablePB1(RCC_PB1PCENR_USART2EN)

/**
 * @brief   Resets the USART2 peripheral.
 *
 * @api
 */
#define rccResetUSART2() rccResetPB1(RCC_PB1PRSTR_USART2RST)

/**
 * @brief   Enables the USART3 peripheral clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSART3(lp) rccEnablePB1(RCC_PB1PCENR_USART3EN, lp)

/**
 * @brief   Disables the USART3 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART3() rccDisablePB1(RCC_PB1PCENR_USART3EN)

/**
 * @brief   Resets the USART3 peripheral.
 *
 * @api
 */
#define rccResetUSART3() rccResetPB1(RCC_PB1PRSTR_USART3RST)

/**
 * @brief   Enables the USART4 peripheral clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSART4(lp) rccEnablePB1(RCC_PB1PCENR_USART4EN, lp)

/**
 * @brief   Disables the USART4 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART4() rccDisablePB1(RCC_PB1PCENR_USART4EN)

/**
 * @brief   Resets the USART4 peripheral.
 *
 * @api
 */
#define rccResetUSART4() rccResetPB1(RCC_PB1PRSTR_USART4RST)

/**
 * @brief   Enables the USART5 peripheral clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSART5(lp) rccEnablePB1(RCC_PB1PCENR_USART5EN, lp)

/**
 * @brief   Disables the USART5 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART5() rccDisablePB1(RCC_PB1PCENR_USART5EN)

/**
 * @brief   Resets the USART5 peripheral.
 *
 * @api
 */
#define rccResetUSART5() rccResetPB1(RCC_PB1PRSTR_USART5RST)

/**
 * @brief   Enables the USART6 peripheral clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSART6(lp) rccEnablePB1(RCC_PB1PCENR_USART6EN, lp)

/**
 * @brief   Disables the USART6 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART6() rccDisablePB1(RCC_PB1PCENR_USART6EN)

/**
 * @brief   Resets the USART6 peripheral.
 *
 * @api
 */
#define rccResetUSART6() rccResetPB1(RCC_PB1PRSTR_USART6RST)

/**
 * @brief   Enables the USART7 peripheral clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSART7(lp) rccEnablePB1(RCC_PB1PCENR_USART7EN, lp)

/**
 * @brief   Disables the USART7 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART7() rccDisablePB1(RCC_PB1PCENR_USART7EN)

/**
 * @brief   Resets the USART7 peripheral.
 *
 * @api
 */
#define rccResetUSART7() rccResetPB1(RCC_PB1PRSTR_USART7RST)

/**
 * @brief   Enables the USART8 peripheral clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSART8(lp) rccEnablePB1(RCC_PB1PCENR_USART8EN, lp)

/**
 * @brief   Disables the USART8 peripheral clock.
 *
 * @api
 */
#define rccDisableUSART8() rccDisablePB1(RCC_PB1PCENR_USART8EN)

/**
 * @brief   Resets the USART8 peripheral.
 *
 * @api
 */
#define rccResetUSART8() rccResetPB1(RCC_PB1PRSTR_USART8RST)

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
#define rccEnableI2C1(lp) rccEnablePB1(RCC_PB1PCENR_I2C1EN, lp)

/**
 * @brief   Disables the I2C1 clock.
 *
 * @api
 */
#define rccDisableI2C1() rccDisablePB1(RCC_PB1PCENR_I2C1EN)

/**
 * @brief   Resets the I2C1 peripheral.
 *
 * @api
 */
#define rccResetI2C1() rccResetPB1(RCC_PB1PRSTR_I2C1RST)

/**
 * @brief   Enables the I2C2 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableI2C2(lp) rccEnablePB1(RCC_PB1PCENR_I2C2EN, lp)

/**
 * @brief   Disables the I2C2 clock.
 *
 * @api
 */
#define rccDisableI2C2() rccDisablePB1(RCC_PB1PCENR_I2C2EN)

/**
 * @brief   Resets the I2C2 peripheral.
 *
 * @api
 */
#define rccResetI2C2() rccResetPB1(RCC_PB1PRSTR_I2C2RST)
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
#define rccEnableSPI1(lp) rccEnablePB2(RCC_PB2PCENR_SPI1EN, lp)

/**
 * @brief   Disables the SPI1 clock.
 *
 * @api
 */
#define rccDisableSPI1() rccDisablePB2(RCC_PB2PCENR_SPI1EN)

/**
 * @brief   Resets the SPI1 peripheral.
 *
 * @api
 */
#define rccResetSPI1() rccResetPB2(RCC_PB2PRSTR_SPI1RST)

/**
 * @brief   Enables the SPI2 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableSPI2(lp) rccEnablePB1(RCC_PB1PCENR_SPI2EN, lp)

/**
 * @brief   Disables the SPI2 clock.
 *
 * @api
 */
#define rccDisableSPI2() rccDisablePB1(RCC_PB1PCENR_SPI2EN)

/**
 * @brief   Resets the SPI2 peripheral.
 *
 * @api
 */
#define rccResetSPI2() rccResetPB1(RCC_PB1PRSTR_SPI2RST)
/** @} */

/**
 * @name    CAN peripherals specific RCC operations
 * @{
 */
/**
 * @brief   Enables the CAN1 clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableCAN1(lp) rccEnablePB1(RCC_PB1PCENR_CANEN, lp)

/**
 * @brief   Disables the CAN1 clock.
 *
 * @api
 */
#define rccDisableCAN1() rccDisablePB1(RCC_PB1PCENR_CANEN)

/**
 * @brief   Resets the CAN1 peripheral.
 *
 * @api
 */
#define rccResetCAN1() rccResetPB1(RCC_PB1PRSTR_CANRST)
/** @} */

/**
 * @name    Backup domain peripherals specific RCC operations
 * @{
 */
/**
 * @brief   Enables the backup registers interface clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableBKP(lp) rccEnablePB1(RCC_PB1PCENR_BKPEN, lp)

/**
 * @brief   Disables the backup registers interface clock.
 *
 * @api
 */
#define rccDisableBKP() rccDisablePB1(RCC_PB1PCENR_BKPEN)

/**
 * @brief   Enables the PWR interface clock.
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnablePWR(lp) rccEnablePB1(RCC_PB1PCENR_PWREN, lp)

/**
 * @brief   Disables the PWR interface clock.
 *
 * @api
 */
#define rccDisablePWR() rccDisablePB1(RCC_PB1PCENR_PWREN)
/** @} */

/**
 * @name    USB peripherals specific RCC operations
 * @{
 */
/**
 * @brief   Enables the USBHS peripheral clock.
 * @note    The controller also needs its 480MHz PLL, see
 *          @p ch32_usbhs_pll_enable().
 *
 * @param[in] lp        low power enable flag
 *
 * @api
 */
#define rccEnableUSBHS(lp) rccEnableHB(RCC_HBPCENR_USBHSEN, lp)

/**
 * @brief   Disables the USBHS peripheral clock.
 *
 * @api
 */
#define rccDisableUSBHS() rccDisableHB(RCC_HBPCENR_USBHSEN)
/** @} */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

/*===========================================================================*/
/* Driver inline functions.                                                  */
/*===========================================================================*/

#endif /* CH32_RCC_H */

/** @} */
