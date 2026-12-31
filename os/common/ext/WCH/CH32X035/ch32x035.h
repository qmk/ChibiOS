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
 * @file    WCH/ch32x035.h
 * @brief   Device file for the WCH CH32X035.
 * @note    Register data derived from ch32-data
 *          (https://github.com/ch32-rs/ch32-data), Copyright (c) 2023
 *          Andelf, used under the Apache License 2.0. Generated from its
 *          revision f33c76c by tools/wch/gen_ch32_header.py, with the
 *          corrections listed there, and with the register names of the
 *          CH32X035 reference manual. Change the generator and regenerate,
 *          do not edit by hand.
 * @note    The core peripherals, PFIC and SysTick, are defined by the
 *          RISCV-QINGKE kernel port.
 *
 * @defgroup CMSIS_CH32X035 CH32X035 Device File
 * @ingroup CMSIS_DEVICE
 * @{
 */

#ifndef CH32X035_H
#define CH32X035_H

#include <stdint.h>

#if !defined(__I)
#define __I                             volatile const
#endif
#if !defined(__O)
#define __O                             volatile
#endif
#if !defined(__IO)
#define __IO                            volatile
#endif

/**
 * @name    Interrupt numbers
 * @{
 */
#define WWDG_IRQn                               16U
#define PVD_IRQn                                17U
#define FLASH_IRQn                              18U
#define EXTI7_0_IRQn                            20U
#define AWU_IRQn                                21U
#define DMA1_CHANNEL1_IRQn                      22U
#define DMA1_CHANNEL2_IRQn                      23U
#define DMA1_CHANNEL3_IRQn                      24U
#define DMA1_CHANNEL4_IRQn                      25U
#define DMA1_CHANNEL5_IRQn                      26U
#define DMA1_CHANNEL6_IRQn                      27U
#define DMA1_CHANNEL7_IRQn                      28U
#define ADC1_IRQn                               29U
#define I2C1_EV_IRQn                            30U
#define I2C1_ER_IRQn                            31U
#define USART1_IRQn                             32U
#define SPI1_IRQn                               33U
#define TIM1_BRK_IRQn                           34U
#define TIM1_UP_IRQn                            35U
#define TIM1_TRG_COM_IRQn                       36U
#define TIM1_CC_IRQn                            37U
#define TIM2_UP_IRQn                            38U
#define USART2_IRQn                             39U
#define EXTI15_8_IRQn                           40U
#define EXTI25_16_IRQn                          41U
#define USART3_IRQn                             42U
#define USART4_IRQn                             43U
#define DMA1_CHANNEL8_IRQn                      44U
#define USBFS_IRQn                              45U
#define USBFS_WKUP_IRQn                         46U
#define PIOC_IRQn                               47U
#define OPA_IRQn                                48U
#define USBPD_IRQn                              49U
#define USBPD_WKUP_IRQn                         50U
#define TIM2_CC_IRQn                            51U
#define TIM2_TRG_COM_IRQn                       52U
#define TIM2_BRK_IRQn                           53U
#define TIM3_IRQn                               54U
/** @} */

/*===========================================================================*/
/* Register blocks.                                                          */
/*===========================================================================*/

/**
 * @brief   Advanced timer.
 */
typedef struct {
  __IO uint16_t  CTLR1;  /* 0x00 control register 1. */
       uint16_t  RESERVED0;
  __IO uint16_t  CTLR2;  /* 0x04 control register 2. */
       uint16_t  RESERVED1;
  __IO uint16_t  SMCFGR;  /* 0x08 slave mode control register. */
       uint16_t  RESERVED2;
  __IO uint16_t  DMAINTENR;  /* 0x0C DMA/Interrupt enable register. */
       uint16_t  RESERVED3;
  __IO uint16_t  INTFR;  /* 0x10 status register. */
       uint16_t  RESERVED4;
  __IO uint16_t  SWEVGR;  /* 0x14 event generation register. */
       uint16_t  RESERVED5;
  union {
    __IO uint16_t  CHCTLR_Input0;  /* 0x18 capture/compare mode register 1 (input mode). */
    __IO uint16_t  CHCTLR_Output0;  /* 0x18 capture/compare mode register (output mode). */
  };
       uint16_t  RESERVED6;
  union {
    __IO uint16_t  CHCTLR_Input1;  /* 0x1C capture/compare mode register 1 (input mode). */
    __IO uint16_t  CHCTLR_Output1;  /* 0x1C capture/compare mode register (output mode). */
  };
       uint16_t  RESERVED7;
  __IO uint16_t  CCER;  /* 0x20 capture/compare enable register. */
       uint16_t  RESERVED8;
  __IO uint16_t  CNT;  /* 0x24 counter. */
       uint16_t  RESERVED9;
  __IO uint16_t  PSC;  /* 0x28 prescaler. */
       uint16_t  RESERVED10;
  __IO uint16_t  ATRLR;  /* 0x2C auto-reload register. */
       uint16_t  RESERVED11;
  __IO uint16_t  RPTCR;  /* 0x30 repetition counter register. */
       uint16_t  RESERVED12;
  __IO uint16_t  CHCVR0;  /* 0x34 capture/compare register 1. */
       uint16_t  RESERVED13;
  __IO uint16_t  CHCVR1;  /* 0x38 capture/compare register 1. */
       uint16_t  RESERVED14;
  __IO uint16_t  CHCVR2;  /* 0x3C capture/compare register 1. */
       uint16_t  RESERVED15;
  __IO uint16_t  CHCVR3;  /* 0x40 capture/compare register 1. */
       uint16_t  RESERVED16;
  __IO uint16_t  BDTR;  /* 0x44 break and dead-time register. */
       uint16_t  RESERVED17;
  __IO uint16_t  DMACFGR;  /* 0x48 DMA control register. */
       uint16_t  RESERVED18;
  __IO uint16_t  DMAADR;  /* 0x4C DMA address for full transfer. */
       uint16_t  RESERVED19;
  __IO uint16_t  SPEC;  /* 0x50 SPEC. */
} ADTM_TypeDef;

/**
 * @brief   General purpose timer.
 */
typedef struct {
  __IO uint16_t  CTLR1;  /* 0x00 control register 1. */
       uint16_t  RESERVED0;
       uint32_t  RESERVED1;
  __IO uint16_t  SMCFGR;  /* 0x08 slave mode control register. */
       uint16_t  RESERVED2;
  __IO uint16_t  DMAINTENR;  /* 0x0C DMA/Interrupt enable register. */
       uint16_t  RESERVED3;
  __IO uint16_t  INTFR;  /* 0x10 status register. */
       uint16_t  RESERVED4;
  __IO uint16_t  SWEVGR;  /* 0x14 event generation register. */
       uint16_t  RESERVED5;
  union {
    __IO uint16_t  CHCTLR_Input0;  /* 0x18 capture/compare mode register 1 (input mode). */
    __IO uint16_t  CHCTLR_Output0;  /* 0x18 capture/compare mode register 1 (output mode). */
  };
       uint16_t  RESERVED6;
  union {
    __IO uint16_t  CHCTLR_Input1;  /* 0x1C capture/compare mode register 1 (input mode). */
    __IO uint16_t  CHCTLR_Output1;  /* 0x1C capture/compare mode register 1 (output mode). */
  };
       uint16_t  RESERVED7;
  __IO uint16_t  CCER;  /* 0x20 capture/compare enable register. */
       uint16_t  RESERVED8;
  __IO uint16_t  CNT;  /* 0x24 counter. */
       uint16_t  RESERVED9;
  __IO uint16_t  PSC;  /* 0x28 prescaler. */
       uint16_t  RESERVED10;
  __IO uint16_t  ATRLR;  /* 0x2C auto-reload register. */
       uint16_t  RESERVED11;
       uint32_t  RESERVED12;
  __IO uint16_t  CHCVR0;  /* 0x34 capture/compare register 1. */
       uint16_t  RESERVED13;
  __IO uint16_t  CHCVR1;  /* 0x38 capture/compare register 1. */
       uint16_t  RESERVED14;
  __IO uint16_t  CHCVR2;  /* 0x3C capture/compare register 1. */
       uint16_t  RESERVED15;
  __IO uint16_t  CHCVR3;  /* 0x40 capture/compare register 1. */
       uint16_t  RESERVED16;
       uint32_t  RESERVED17[3];
  __IO uint16_t  SPEC;  /* 0x50 SPEC. */
} GPTM_TypeDef;

/**
 * @brief   Window watchdog.
 */
typedef struct {
  __IO uint16_t  CTLR;  /* 0x00 control register. */
       uint16_t  RESERVED0;
  __IO uint16_t  CFGR;  /* 0x04 configuration register. */
       uint16_t  RESERVED1;
  __IO uint16_t  STATR;  /* 0x08 status register. */
} WWDG_TypeDef;

/**
 * @brief   Independent watchdog.
 */
typedef struct {
  __IO uint16_t  CTLR;  /* 0x00 control register. */
       uint16_t  RESERVED0;
  __IO uint16_t  PSCR;  /* 0x04 prescaler register. */
       uint16_t  RESERVED1;
  __IO uint16_t  RLDR;  /* 0x08 reload register. */
       uint16_t  RESERVED2;
  __IO uint16_t  STATR;  /* 0x0C status register. */
} IWDG_TypeDef;

/**
 * @brief   Universal synchronous asynchronous receiver transmitter.
 */
typedef struct {
  __IO uint32_t  STATR;  /* 0x00 Status register. */
  __IO uint32_t  DATAR;  /* 0x04 Data register. */
  __IO uint32_t  BRR;  /* 0x08 Baud rate register. */
  __IO uint32_t  CTLR1;  /* 0x0C Control register 1. */
  __IO uint32_t  CTLR2;  /* 0x10 Control register 2. */
  __IO uint32_t  CTLR3;  /* 0x14 Control register 3. */
  __IO uint32_t  GPR;  /* 0x18 Guard time and prescaler register. */
} USART_TypeDef;

/**
 * @brief   Inter integrated circuit.
 */
typedef struct {
  __IO uint32_t  CTLR1;  /* 0x00 Control register 1. */
  __IO uint32_t  CTLR2;  /* 0x04 Control register 2. */
  __IO uint32_t  OADDR1;  /* 0x08 Own address register 1. */
  __IO uint32_t  OADDR2;  /* 0x0C Own address register 2. */
  __IO uint32_t  DATAR;  /* 0x10 Data register. */
  __IO uint32_t  STAR1;  /* 0x14 Status register 1. */
  __I  uint32_t  STAR2;  /* 0x18 Status register 2. */
  __IO uint32_t  CKCFGR;  /* 0x1C Clock control register. */
} I2C_TypeDef;

/**
 * @brief   Alternate function I/O.
 */
typedef struct {
       uint32_t  RESERVED0;
  __IO uint32_t  PCFR1;  /* 0x04 AF remap and debug I/O configuration register (AFIO_PCFR1). */
  __IO uint32_t  EXTICR[2];  /* 0x08 External interrupt configuration register (AFIO_EXTICRx). */
       uint32_t  RESERVED1[2];
  __IO uint32_t  CTLR;  /* 0x18 CTLR. */
} AFIO_TypeDef;

/**
 * @brief   EXTI.
 */
typedef struct {
  __IO uint32_t  INTENR;  /* 0x00 Interrupt mask register (EXTI_INTENR). */
  __IO uint32_t  EVENR;  /* 0x04 Event mask register (EXTI_EVENR). */
  __IO uint32_t  RTENR;  /* 0x08 Rising Trigger selection register (EXTI_RTENR). */
  __IO uint32_t  FTENR;  /* 0x0C Falling Trigger selection register (EXTI_FTENR). */
  __IO uint32_t  SWIEVR;  /* 0x10 Software interrupt event register (EXTI_SWIEVR). */
  __IO uint32_t  INTFR;  /* 0x14 Interrupt flag register (EXTI_INTFR). */
} EXTI_TypeDef;

/**
 * @brief   General purpose I/O. 24 lines per port.
 */
typedef struct {
  __IO uint32_t  CFGLR;  /* 0x00 Port configuration register low (GPIOn_CFGLR). */
  __IO uint32_t  CFGHR;  /* 0x04 Port configuration register high (GPIOn_CFGHR). */
  __IO uint32_t  INDR;  /* 0x08 Port input data register (GPIOn_INDR). */
  __IO uint32_t  OUTDR;  /* 0x0C Port output data register (GPIOn_OUTDR). */
  __IO uint32_t  BSHR;  /* 0x10 Port bit set/reset register (GPIOn_BSHR). */
  __IO uint32_t  BCR;  /* 0x14 Port bit reset register (GPIOn_BCR). */
  __IO uint32_t  LCKR;  /* 0x18 Port configuration lock register. */
  __IO uint32_t  CFGXR;  /* 0x1C Port configuration register extension (GPIOn_CFGXR). */
  __IO uint32_t  BSXR;  /* 0x20 Port bit set/reset register (GPIOn_BSXR). */
} GPIO_TypeDef;

/**
 * @brief   Analog to digital converter.
 */
typedef struct {
  __IO uint32_t  STATR;  /* 0x00 status register. */
  __IO uint32_t  CTLR1;  /* 0x04 control register 1. */
  __IO uint32_t  CTLR2;  /* 0x08 control register 2. */
  __IO uint32_t  SAMPTR1;  /* 0x0C sample time register 1 */
  __IO uint32_t  SAMPTR2;  /* 0x10 sample time register 2 */
  __IO uint32_t  IOFR[4];  /* 0x14 injected channel data offset register x. */
  __IO uint32_t  WDHTR;  /* 0x24 watchdog higher threshold register. */
  __IO uint32_t  WDLTR;  /* 0x28 watchdog lower threshold register. */
  __IO uint32_t  RSQR1;  /* 0x2C regular sequence register 1. */
  __IO uint32_t  RSQR2;  /* 0x30 regular sequence register 2. */
  __IO uint32_t  RSQR3;  /* 0x34 regular sequence register 3. */
  __IO uint32_t  ISQR;  /* 0x38 injected sequence register. */
  __IO uint32_t  IDATAR[4];  /* 0x3C injected data register x */
  /* TKEY_CHGOFFSET overlaps the previous register (offset 0x3C). */
  __IO uint32_t  RDATAR;  /* 0x4C regular data register */
  /* TKEY_ACT_DCG overlaps the previous register (offset 0x4C). */
  __IO uint32_t  CTLR3;  /* 0x50 ADC control register 3. */
  __IO uint32_t  WDTR1;  /* 0x54 watchdog 1 threshold register. */
  __IO uint32_t  WDTR2;  /* 0x58 watchdog 2 threshold register. */
  __IO uint32_t  WDTR3;  /* 0x5C watchdog 3 threshold register. */
} ADC_TypeDef;

/**
 * @brief   Serial peripheral interface.
 */
typedef struct {
  __IO uint32_t  CTLR1;  /* 0x00 control register 1. */
  __IO uint32_t  CTLR2;  /* 0x04 control register 2. */
  __IO uint32_t  STATR;  /* 0x08 status register. */
  __IO uint32_t  DATAR;  /* 0x0C data register. */
  __IO uint32_t  CRCR;  /* 0x10 CRCR polynomial register. */
  __I  uint32_t  RCRCR;  /* 0x14 RX CRC register. */
  __I  uint32_t  TCRCR;  /* 0x18 TX CRC register. */
       uint32_t  RESERVED0[2];
  __IO uint32_t  HSCR;  /* 0x24 high speed control register. */
} SPI_TypeDef;

/**
 * @brief   Reset and clock control.
 */
typedef struct {
  __IO uint32_t  CTLR;  /* 0x00 Clock control register. */
  __IO uint32_t  CFGR0;  /* 0x04 Clock configuration register (RCC_CFGR0). */
       uint32_t  RESERVED0;
  __IO uint32_t  APB2PRSTR;  /* 0x0C APB2 peripheral reset register (RCC_APB2PRSTR). */
  __IO uint32_t  APB1PRSTR;  /* 0x10 APB1 peripheral reset register (RCC_APB1PRSTR). */
  __IO uint32_t  AHBPCENR;  /* 0x14 AHB Peripheral Clock enable register (RCC_AHBPCENR). */
  __IO uint32_t  APB2PCENR;  /* 0x18 APB2 peripheral clock enable register (RCC_APB2PCENR). */
  __IO uint32_t  APB1PCENR;  /* 0x1C APB1 peripheral clock enable register (RCC_APB1PCENR). */
       uint32_t  RESERVED1;
  __IO uint32_t  RSTSCKR;  /* 0x24 Control/status register (RCC_RSTSCKR). */
  __IO uint32_t  AHBRSTR;  /* 0x28 AHB reset register (RCC_APHBRSTR). */
} RCC_TypeDef;

/**
 * @brief   FLASH.
 */
typedef struct {
  __IO uint32_t  ACTLR;  /* 0x00 Flash ACTL register. */
  __O  uint32_t  KEYR;  /* 0x04 Flash key register. */
  __O  uint32_t  OBKEYR;  /* 0x08 Flash option key register. */
  __IO uint32_t  STATR;  /* 0x0C Status register. */
  __IO uint32_t  CTLR;  /* 0x10 Control register. */
  __O  uint32_t  ADDR;  /* 0x14 Flash address register. */
       uint32_t  RESERVED0;
  __I  uint32_t  OBR;  /* 0x1C Option byte register. */
  __I  uint32_t  WPR;  /* 0x20 Write protection register. */
  __O  uint32_t  MODEKEYR;  /* 0x24 Mode select register. */
  __O  uint32_t  BOOT_MODEKEYR;  /* 0x28 BOOT Mode select register. */
} FLASH_TypeDef;

/**
 * @brief   Universal serial bus FS register
 */
typedef struct {
  __IO uint8_t   CTRL;  /* 0x00 USB base control. */
       uint8_t   RESERVED0;
  __IO uint8_t   INT_EN;  /* 0x02 USB interrupt enable. */
  __IO uint8_t   DEV_AD;  /* 0x03 USB device address. */
       uint8_t   RESERVED1;
  __I  uint8_t   MIS_ST;  /* 0x05 USB miscellaneous status. */
  __IO uint8_t   INT_FG;  /* 0x06 USB interrupt flag. */
  __I  uint8_t   INT_ST;  /* 0x07 USB interrupt status. */
  __I  uint16_t  RX_LEN;  /* 0x08 USB receiving length. */
} USB_TypeDef;

/**
 * @brief   OPA configuration.
 */
typedef struct {
  __IO uint16_t  CFGR1;  /* 0x00 OPA Configuration register. */
  __IO uint16_t  CFGR2;  /* 0x02 OPA Configuration register. */
  __IO uint32_t  CTLR1;  /* 0x04 OPA Control1 register. */
  __IO uint32_t  CTLR2;  /* 0x08 OPA Control2 register. */
  __IO uint32_t  OPA_KEY;  /* 0x0C OPA unlock key register. */
  __IO uint32_t  CMP_KEY;  /* 0x10 CMP unlock key register. */
  __IO uint32_t  POLL_KEY;  /* 0x14 POLL unlock key register. */
} OPA_TypeDef;

/**
 * @brief   AWU configuration.
 */
typedef struct {
  __IO uint16_t  CSR;  /* 0x00 Status Control register. */
       uint16_t  RESERVED0;
  __IO uint16_t  WR;  /* 0x04 AWU Window register. */
       uint16_t  RESERVED1;
  __IO uint16_t  PSC;  /* 0x08 PSC. */
} AWU_TypeDef;

/**
 * @brief   PIOC registers.
 */
typedef struct {
  __IO uint8_t   INDIR_PORT;  /* 0x00 Indirectly addressed data read/write port. */
  __IO uint8_t   INDIR_PORT2;  /* 0x01 Indirectly addressed data read/write port 2. */
  __IO uint8_t   PRG_COUNT;  /* 0x02 Low byte of the program counter. */
  __IO uint8_t   STATUS;  /* 0x03 SFR_STATUS_REG. */
  __I  uint8_t   INDIR_ADDR;  /* 0x04 PIOC indirect address register. */
  __I  uint8_t   TMR0_COUNT;  /* 0x05 PIOC timer0 count register. */
  __I  uint8_t   TMR0_CTRL;  /* 0x06 PIOC timer0 control register. */
  __I  uint8_t   TMR0_INIT;  /* 0x07 PIOC timer0 initial value register. */
  __IO uint8_t   BIT_CYCLE;  /* 0x08 PIOC bit cycle register. */
  __I  uint8_t   INDIR_ADDR2;  /* 0x09 PIOC indirect address register2. */
  __I  uint8_t   PORT_DIR;  /* 0x0A PIOC port direction register. */
  __I  uint8_t   PORT_IO;  /* 0x0B PIOC port input/output register. */
  __IO uint8_t   BIT_CONFIG;  /* 0x0C PIOC bit configuration register. */
       uint8_t   RESERVED0;
       uint16_t  RESERVED1;
       uint32_t  RESERVED2[3];
  __IO uint8_t   SYS_CFG;  /* 0x1C PIOC system configuration register. */
  __IO uint8_t   CTRL_RD;  /* 0x1D PIOC control read register. */
  __IO uint8_t   CTRL_WR;  /* 0x1E PIOC control write register. SFR_CTRL_WR. master read-write, host read-only. */
  __IO uint8_t   DATA_EXCH;  /* 0x1F PIOC data exchange register. */
  __IO uint8_t   DATA_REG[32];  /* 0x20 PIOC data register%s. */
} PIOC_TypeDef;

/**
 * @brief   USBPD configuration.
 */
typedef struct {
  __IO uint16_t  CONFIG;  /* 0x00 PD interrupt enable register. */
  __IO uint16_t  BMC_CLK_CNT;  /* 0x02 BMC sampling clock counter. */
  __IO uint8_t   CONTROL;  /* 0x04 PD Send and receive enable register. */
  __IO uint8_t   TX_SEL;  /* 0x05 SOP port selection register. */
  __IO uint16_t  BMC_TX_SZ;  /* 0x06 PD send length register. */
  __IO uint8_t   DATA_BUF;  /* 0x08 DMA cache data register. */
  __IO uint8_t   STATUS;  /* 0x09 PD interrupt flag register. */
  __IO uint16_t  BMC_BYTE_CNT;  /* 0x0A Byte counter. */
  __IO uint16_t  PORT_CC1;  /* 0x0C CC1 port control register. */
  __IO uint16_t  PORT_CC2;  /* 0x0E CC2 port control register. */
  __IO uint16_t  DMA;  /* 0x10 PD buffer start address register. */
} USBPD_TypeDef;

/**
 * @brief   DMA channel registers.
 */
typedef struct {
  __IO uint32_t  CFGR;  /* 0x00 DMA channel configuration register. */
  __IO uint32_t  CNTR;  /* 0x04 DMA channel number of data register. */
  __IO uint32_t  PADDR;  /* 0x08 DMA channel peripheral address register. */
  __IO uint32_t  MADDR;  /* 0x0C DMA channel memory address register. */
       uint32_t  RESERVED0;
} DMA_CH_TypeDef;

/**
 * @brief   DMA controller (8 channels).
 */
typedef struct {
  __I  uint32_t  INTFR;  /* 0x00 DMA interrupt status register (DMA_INTFR). */
  __O  uint32_t  INTFCR;  /* 0x04 DMA interrupt flag clear register (DMA_INTFCR). */
       DMA_CH_TypeDef CH[8];
} DMA_TypeDef;

/*===========================================================================*/
/* Peripherals.                                                              */
/*===========================================================================*/

#define TIM2_BASE                               0x40000000U
#define TIM3_BASE                               0x40000400U
#define WWDG_BASE                               0x40002C00U
#define IWDG_BASE                               0x40003000U
#define USART2_BASE                             0x40004400U
#define USART3_BASE                             0x40004800U
#define USART4_BASE                             0x40004C00U
#define I2C1_BASE                               0x40005400U
#define AFIO_BASE                               0x40010000U
#define EXTI_BASE                               0x40010400U
#define GPIOA_BASE                              0x40010800U
#define GPIOB_BASE                              0x40010C00U
#define GPIOC_BASE                              0x40011000U
#define ADC1_BASE                               0x40012400U
#define TIM1_BASE                               0x40012C00U
#define SPI1_BASE                               0x40013000U
#define USART1_BASE                             0x40013800U
#define DMA1_BASE                               0x40020000U
#define RCC_BASE                                0x40021000U
#define FLASH_BASE                              0x40022000U
#define USBFS_BASE                              0x40023400U
#define OPA_BASE                                0x40026000U
#define AWU_BASE                                0x40026400U
#define PIOC_BASE                               0x40026C00U
#define USBPD_BASE                              0x40027000U

#define TIM2                                    ((ADTM_TypeDef *)TIM2_BASE)
#define TIM3                                    ((GPTM_TypeDef *)TIM3_BASE)
#define WWDG                                    ((WWDG_TypeDef *)WWDG_BASE)
#define IWDG                                    ((IWDG_TypeDef *)IWDG_BASE)
#define USART2                                  ((USART_TypeDef *)USART2_BASE)
#define USART3                                  ((USART_TypeDef *)USART3_BASE)
#define USART4                                  ((USART_TypeDef *)USART4_BASE)
#define I2C1                                    ((I2C_TypeDef *)I2C1_BASE)
#define AFIO                                    ((AFIO_TypeDef *)AFIO_BASE)
#define EXTI                                    ((EXTI_TypeDef *)EXTI_BASE)
#define GPIOA                                   ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB                                   ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC                                   ((GPIO_TypeDef *)GPIOC_BASE)
#define ADC1                                    ((ADC_TypeDef *)ADC1_BASE)
#define TIM1                                    ((ADTM_TypeDef *)TIM1_BASE)
#define SPI1                                    ((SPI_TypeDef *)SPI1_BASE)
#define USART1                                  ((USART_TypeDef *)USART1_BASE)
#define DMA1                                    ((DMA_TypeDef *)DMA1_BASE)
#define RCC                                     ((RCC_TypeDef *)RCC_BASE)
#define FLASH                                   ((FLASH_TypeDef *)FLASH_BASE)
#define USBFS                                   ((USB_TypeDef *)USBFS_BASE)
#define OPA                                     ((OPA_TypeDef *)OPA_BASE)
#define AWU                                     ((AWU_TypeDef *)AWU_BASE)
#define PIOC                                    ((PIOC_TypeDef *)PIOC_BASE)
#define USBPD                                   ((USBPD_TypeDef *)USBPD_BASE)

/*===========================================================================*/
/* Electronic signature.                                                     */
/*===========================================================================*/

#define ESIG_FLACAP_BASE                        0x1FFFF7E0U
#define ESIG_UNIID_BASE                         0x1FFFF7E8U
#define FLASHSIZE_BASE                          ESIG_FLACAP_BASE
#define UID_BASE                                ESIG_UNIID_BASE

/*===========================================================================*/
/* Register fields.                                                          */
/*===========================================================================*/

/*===========================================================================*/
/* ADC (x0) fields.                                                          */
/*===========================================================================*/

/* ADC_STATR */
#define ADC_STATR_AWD_Pos                       0U
#define ADC_STATR_AWD_Msk                       (0x1U << ADC_STATR_AWD_Pos)
#define ADC_STATR_AWD                           ADC_STATR_AWD_Msk
#define ADC_STATR_EOC_Pos                       1U
#define ADC_STATR_EOC_Msk                       (0x1U << ADC_STATR_EOC_Pos)
#define ADC_STATR_EOC                           ADC_STATR_EOC_Msk
#define ADC_STATR_JEOC_Pos                      2U
#define ADC_STATR_JEOC_Msk                      (0x1U << ADC_STATR_JEOC_Pos)
#define ADC_STATR_JEOC                          ADC_STATR_JEOC_Msk
#define ADC_STATR_JSTRT_Pos                     3U
#define ADC_STATR_JSTRT_Msk                     (0x1U << ADC_STATR_JSTRT_Pos)
#define ADC_STATR_JSTRT                         ADC_STATR_JSTRT_Msk
#define ADC_STATR_STRT_Pos                      4U
#define ADC_STATR_STRT_Msk                      (0x1U << ADC_STATR_STRT_Pos)
#define ADC_STATR_STRT                          ADC_STATR_STRT_Msk

/* ADC_CTLR1 */
#define ADC_CTLR1_AWDCH_Pos                     0U
#define ADC_CTLR1_AWDCH_Msk                     (0xFU << ADC_CTLR1_AWDCH_Pos)
#define ADC_CTLR1_AWDCH                         ADC_CTLR1_AWDCH_Msk
#define ADC_CTLR1_EOCIE_Pos                     5U
#define ADC_CTLR1_EOCIE_Msk                     (0x1U << ADC_CTLR1_EOCIE_Pos)
#define ADC_CTLR1_EOCIE                         ADC_CTLR1_EOCIE_Msk
#define ADC_CTLR1_AWDIE_Pos                     6U
#define ADC_CTLR1_AWDIE_Msk                     (0x1U << ADC_CTLR1_AWDIE_Pos)
#define ADC_CTLR1_AWDIE                         ADC_CTLR1_AWDIE_Msk
#define ADC_CTLR1_JEOCIE_Pos                    7U
#define ADC_CTLR1_JEOCIE_Msk                    (0x1U << ADC_CTLR1_JEOCIE_Pos)
#define ADC_CTLR1_JEOCIE                        ADC_CTLR1_JEOCIE_Msk
#define ADC_CTLR1_SCAN_Pos                      8U
#define ADC_CTLR1_SCAN_Msk                      (0x1U << ADC_CTLR1_SCAN_Pos)
#define ADC_CTLR1_SCAN                          ADC_CTLR1_SCAN_Msk
#define ADC_CTLR1_AWDSGL_Pos                    9U
#define ADC_CTLR1_AWDSGL_Msk                    (0x1U << ADC_CTLR1_AWDSGL_Pos)
#define ADC_CTLR1_AWDSGL                        ADC_CTLR1_AWDSGL_Msk
#define ADC_CTLR1_JAUTO_Pos                     10U
#define ADC_CTLR1_JAUTO_Msk                     (0x1U << ADC_CTLR1_JAUTO_Pos)
#define ADC_CTLR1_JAUTO                         ADC_CTLR1_JAUTO_Msk
#define ADC_CTLR1_DISCEN_Pos                    11U
#define ADC_CTLR1_DISCEN_Msk                    (0x1U << ADC_CTLR1_DISCEN_Pos)
#define ADC_CTLR1_DISCEN                        ADC_CTLR1_DISCEN_Msk
#define ADC_CTLR1_JDISCEN_Pos                   12U
#define ADC_CTLR1_JDISCEN_Msk                   (0x1U << ADC_CTLR1_JDISCEN_Pos)
#define ADC_CTLR1_JDISCEN                       ADC_CTLR1_JDISCEN_Msk
#define ADC_CTLR1_DISCNUM_Pos                   13U
#define ADC_CTLR1_DISCNUM_Msk                   (0x7U << ADC_CTLR1_DISCNUM_Pos)
#define ADC_CTLR1_DISCNUM                       ADC_CTLR1_DISCNUM_Msk
#define ADC_CTLR1_JAWDEN_Pos                    22U
#define ADC_CTLR1_JAWDEN_Msk                    (0x1U << ADC_CTLR1_JAWDEN_Pos)
#define ADC_CTLR1_JAWDEN                        ADC_CTLR1_JAWDEN_Msk
#define ADC_CTLR1_AWDEN_Pos                     23U
#define ADC_CTLR1_AWDEN_Msk                     (0x1U << ADC_CTLR1_AWDEN_Pos)
#define ADC_CTLR1_AWDEN                         ADC_CTLR1_AWDEN_Msk
#define ADC_CTLR1_TKENABLE_Pos                  24U
#define ADC_CTLR1_TKENABLE_Msk                  (0x1U << ADC_CTLR1_TKENABLE_Pos)
#define ADC_CTLR1_TKENABLE                      ADC_CTLR1_TKENABLE_Msk

/* ADC_CTLR2 */
#define ADC_CTLR2_ADON_Pos                      0U
#define ADC_CTLR2_ADON_Msk                      (0x1U << ADC_CTLR2_ADON_Pos)
#define ADC_CTLR2_ADON                          ADC_CTLR2_ADON_Msk
#define ADC_CTLR2_CONT_Pos                      1U
#define ADC_CTLR2_CONT_Msk                      (0x1U << ADC_CTLR2_CONT_Pos)
#define ADC_CTLR2_CONT                          ADC_CTLR2_CONT_Msk
#define ADC_CTLR2_DMA_Pos                       8U
#define ADC_CTLR2_DMA_Msk                       (0x1U << ADC_CTLR2_DMA_Pos)
#define ADC_CTLR2_DMA                           ADC_CTLR2_DMA_Msk
#define ADC_CTLR2_ALIGN_Pos                     11U
#define ADC_CTLR2_ALIGN_Msk                     (0x1U << ADC_CTLR2_ALIGN_Pos)
#define ADC_CTLR2_ALIGN                         ADC_CTLR2_ALIGN_Msk
#define ADC_CTLR2_JEXTSEL_Pos                   12U
#define ADC_CTLR2_JEXTSEL_Msk                   (0x7U << ADC_CTLR2_JEXTSEL_Pos)
#define ADC_CTLR2_JEXTSEL                       ADC_CTLR2_JEXTSEL_Msk
#define ADC_CTLR2_JEXTSEL_TIM1_CC3              (0U << ADC_CTLR2_JEXTSEL_Pos)
#define ADC_CTLR2_JEXTSEL_TIM1_CC4              (1U << ADC_CTLR2_JEXTSEL_Pos)
#define ADC_CTLR2_JEXTSEL_TIM2_CC3              (2U << ADC_CTLR2_JEXTSEL_Pos)
#define ADC_CTLR2_JEXTSEL_TIM2_CC4              (3U << ADC_CTLR2_JEXTSEL_Pos)
#define ADC_CTLR2_JEXTSEL_TIM2_CC2              (4U << ADC_CTLR2_JEXTSEL_Pos)
#define ADC_CTLR2_JEXTSEL_TIM3_CC2              (5U << ADC_CTLR2_JEXTSEL_Pos)
#define ADC_CTLR2_JEXTSEL_EXTI15                (6U << ADC_CTLR2_JEXTSEL_Pos)
#define ADC_CTLR2_JEXTSEL_JSWSTART              (7U << ADC_CTLR2_JEXTSEL_Pos)
#define ADC_CTLR2_JEXTTRIG_Pos                  15U
#define ADC_CTLR2_JEXTTRIG_Msk                  (0x1U << ADC_CTLR2_JEXTTRIG_Pos)
#define ADC_CTLR2_JEXTTRIG                      ADC_CTLR2_JEXTTRIG_Msk
#define ADC_CTLR2_EXTSEL_Pos                    17U
#define ADC_CTLR2_EXTSEL_Msk                    (0x7U << ADC_CTLR2_EXTSEL_Pos)
#define ADC_CTLR2_EXTSEL                        ADC_CTLR2_EXTSEL_Msk
#define ADC_CTLR2_EXTSEL_TIM1_TRGO              (0U << ADC_CTLR2_EXTSEL_Pos)
#define ADC_CTLR2_EXTSEL_TIM1_CC1               (1U << ADC_CTLR2_EXTSEL_Pos)
#define ADC_CTLR2_EXTSEL_TIM1_CC2               (2U << ADC_CTLR2_EXTSEL_Pos)
#define ADC_CTLR2_EXTSEL_TIM2_TRGO              (3U << ADC_CTLR2_EXTSEL_Pos)
#define ADC_CTLR2_EXTSEL_TIM2_CC1               (4U << ADC_CTLR2_EXTSEL_Pos)
#define ADC_CTLR2_EXTSEL_TIM3_CC1               (5U << ADC_CTLR2_EXTSEL_Pos)
#define ADC_CTLR2_EXTSEL_EXTI11                 (6U << ADC_CTLR2_EXTSEL_Pos)
#define ADC_CTLR2_EXTSEL_SWSTART                (7U << ADC_CTLR2_EXTSEL_Pos)
#define ADC_CTLR2_EXTTRIG_Pos                   20U
#define ADC_CTLR2_EXTTRIG_Msk                   (0x1U << ADC_CTLR2_EXTTRIG_Pos)
#define ADC_CTLR2_EXTTRIG                       ADC_CTLR2_EXTTRIG_Msk
#define ADC_CTLR2_JSWSTART_Pos                  21U
#define ADC_CTLR2_JSWSTART_Msk                  (0x1U << ADC_CTLR2_JSWSTART_Pos)
#define ADC_CTLR2_JSWSTART                      ADC_CTLR2_JSWSTART_Msk
#define ADC_CTLR2_SWSTART_Pos                   22U
#define ADC_CTLR2_SWSTART_Msk                   (0x1U << ADC_CTLR2_SWSTART_Pos)
#define ADC_CTLR2_SWSTART                       ADC_CTLR2_SWSTART_Msk

/* ADC_SAMPTR1 */
#define ADC_SAMPTR1_SMP_Pos(n)                  (0U + ((n) * 3U))
#define ADC_SAMPTR1_SMP_Msk(n)                  (0x7U << ADC_SAMPTR1_SMP_Pos(n))

/* ADC_SAMPTR2 */
#define ADC_SAMPTR2_SMP_Pos(n)                  (0U + ((n) * 3U))
#define ADC_SAMPTR2_SMP_Msk(n)                  (0x7U << ADC_SAMPTR2_SMP_Pos(n))

/* ADC_IOFR */
#define ADC_IOFR_JOFFSET_Pos(n)                 (0U + ((n) * 0U))
#define ADC_IOFR_JOFFSET_Msk(n)                 (0xFFFU << ADC_IOFR_JOFFSET_Pos(n))

/* ADC_WDHTR */
#define ADC_WDHTR_HT_Pos                        0U
#define ADC_WDHTR_HT_Msk                        (0xFFFU << ADC_WDHTR_HT_Pos)
#define ADC_WDHTR_HT                            ADC_WDHTR_HT_Msk

/* ADC_WDLTR */
#define ADC_WDLTR_LT_Pos                        0U
#define ADC_WDLTR_LT_Msk                        (0xFFFU << ADC_WDLTR_LT_Pos)
#define ADC_WDLTR_LT                            ADC_WDLTR_LT_Msk

/* ADC_RSQR1 */
#define ADC_RSQR1_SQ_Pos(n)                     (0U + ((n) * 5U))
#define ADC_RSQR1_SQ_Msk(n)                     (0x1FU << ADC_RSQR1_SQ_Pos(n))
#define ADC_RSQR1_L_Pos                         20U
#define ADC_RSQR1_L_Msk                         (0xFU << ADC_RSQR1_L_Pos)
#define ADC_RSQR1_L                             ADC_RSQR1_L_Msk

/* ADC_RSQR2 */
#define ADC_RSQR2_SQ_Pos(n)                     (0U + ((n) * 5U))
#define ADC_RSQR2_SQ_Msk(n)                     (0x1FU << ADC_RSQR2_SQ_Pos(n))

/* ADC_RSQR3 */
#define ADC_RSQR3_SQ_Pos(n)                     (0U + ((n) * 5U))
#define ADC_RSQR3_SQ_Msk(n)                     (0x1FU << ADC_RSQR3_SQ_Pos(n))

/* ADC_ISQR */
#define ADC_ISQR_JSQ_Pos(n)                     (0U + ((n) * 5U))
#define ADC_ISQR_JSQ_Msk(n)                     (0x1FU << ADC_ISQR_JSQ_Pos(n))
#define ADC_ISQR_JL_Pos                         20U
#define ADC_ISQR_JL_Msk                         (0x3U << ADC_ISQR_JL_Pos)
#define ADC_ISQR_JL                             ADC_ISQR_JL_Msk

/* ADC_IDATAR */
#define ADC_IDATAR_JDATA_Pos                    0U
#define ADC_IDATAR_JDATA_Msk                    (0xFFFFU << ADC_IDATAR_JDATA_Pos)
#define ADC_IDATAR_JDATA                        ADC_IDATAR_JDATA_Msk

/* ADC_RDATAR */
#define ADC_RDATAR_DATA_Pos                     0U
#define ADC_RDATAR_DATA_Msk                     (0xFFFFU << ADC_RDATAR_DATA_Pos)
#define ADC_RDATAR_DATA                         ADC_RDATAR_DATA_Msk

/* ADC_CTLR3 */
#define ADC_CTLR3_CLK_DIV_Pos                   0U
#define ADC_CTLR3_CLK_DIV_Msk                   (0xFU << ADC_CTLR3_CLK_DIV_Pos)
#define ADC_CTLR3_CLK_DIV                       ADC_CTLR3_CLK_DIV_Msk

/* ADC_WDTR1 */
#define ADC_WDTR1_LTR1_Pos                      0U
#define ADC_WDTR1_LTR1_Msk                      (0xFFFU << ADC_WDTR1_LTR1_Pos)
#define ADC_WDTR1_LTR1                          ADC_WDTR1_LTR1_Msk
#define ADC_WDTR1_HTR1_Pos                      16U
#define ADC_WDTR1_HTR1_Msk                      (0xFFFU << ADC_WDTR1_HTR1_Pos)
#define ADC_WDTR1_HTR1                          ADC_WDTR1_HTR1_Msk

/* ADC_WDTR2 */
#define ADC_WDTR2_LTR2_Pos                      0U
#define ADC_WDTR2_LTR2_Msk                      (0xFFFU << ADC_WDTR2_LTR2_Pos)
#define ADC_WDTR2_LTR2                          ADC_WDTR2_LTR2_Msk
#define ADC_WDTR2_HTR2_Pos                      16U
#define ADC_WDTR2_HTR2_Msk                      (0xFFFU << ADC_WDTR2_HTR2_Pos)
#define ADC_WDTR2_HTR2                          ADC_WDTR2_HTR2_Msk

/* ADC_WDTR3 */
#define ADC_WDTR3_LTR3_Pos                      0U
#define ADC_WDTR3_LTR3_Msk                      (0xFFFU << ADC_WDTR3_LTR3_Pos)
#define ADC_WDTR3_LTR3                          ADC_WDTR3_LTR3_Msk
#define ADC_WDTR3_HTR3_Pos                      16U
#define ADC_WDTR3_HTR3_Msk                      (0xFFFU << ADC_WDTR3_HTR3_Pos)
#define ADC_WDTR3_HTR3                          ADC_WDTR3_HTR3_Msk

/*===========================================================================*/
/* AFIO (x0) fields.                                                         */
/*===========================================================================*/

/* AFIO_PCFR1 */
#define AFIO_PCFR1_SPI1_RM_Pos                  0U
#define AFIO_PCFR1_SPI1_RM_Msk                  (0x3U << AFIO_PCFR1_SPI1_RM_Pos)
#define AFIO_PCFR1_SPI1_RM                      AFIO_PCFR1_SPI1_RM_Msk
#define AFIO_PCFR1_I2C1_RM_Pos                  2U
#define AFIO_PCFR1_I2C1_RM_Msk                  (0x7U << AFIO_PCFR1_I2C1_RM_Pos)
#define AFIO_PCFR1_I2C1_RM                      AFIO_PCFR1_I2C1_RM_Msk
#define AFIO_PCFR1_USART1_RM_Pos                5U
#define AFIO_PCFR1_USART1_RM_Msk                (0x3U << AFIO_PCFR1_USART1_RM_Pos)
#define AFIO_PCFR1_USART1_RM                    AFIO_PCFR1_USART1_RM_Msk
#define AFIO_PCFR1_USART2_RM_Pos                7U
#define AFIO_PCFR1_USART2_RM_Msk                (0x7U << AFIO_PCFR1_USART2_RM_Pos)
#define AFIO_PCFR1_USART2_RM                    AFIO_PCFR1_USART2_RM_Msk
#define AFIO_PCFR1_USART3_RM_Pos                10U
#define AFIO_PCFR1_USART3_RM_Msk                (0x3U << AFIO_PCFR1_USART3_RM_Pos)
#define AFIO_PCFR1_USART3_RM                    AFIO_PCFR1_USART3_RM_Msk
#define AFIO_PCFR1_USART4_RM_Pos                12U
#define AFIO_PCFR1_USART4_RM_Msk                (0x7U << AFIO_PCFR1_USART4_RM_Pos)
#define AFIO_PCFR1_USART4_RM                    AFIO_PCFR1_USART4_RM_Msk
#define AFIO_PCFR1_TIM1_RM_Pos                  15U
#define AFIO_PCFR1_TIM1_RM_Msk                  (0x7U << AFIO_PCFR1_TIM1_RM_Pos)
#define AFIO_PCFR1_TIM1_RM                      AFIO_PCFR1_TIM1_RM_Msk
#define AFIO_PCFR1_TIM2_RM_Pos                  18U
#define AFIO_PCFR1_TIM2_RM_Msk                  (0x7U << AFIO_PCFR1_TIM2_RM_Pos)
#define AFIO_PCFR1_TIM2_RM                      AFIO_PCFR1_TIM2_RM_Msk
#define AFIO_PCFR1_TIM3_RM_Pos                  21U
#define AFIO_PCFR1_TIM3_RM_Msk                  (0x3U << AFIO_PCFR1_TIM3_RM_Pos)
#define AFIO_PCFR1_TIM3_RM                      AFIO_PCFR1_TIM3_RM_Msk
#define AFIO_PCFR1_PIOC_RM_Pos                  23U
#define AFIO_PCFR1_PIOC_RM_Msk                  (0x1U << AFIO_PCFR1_PIOC_RM_Pos)
#define AFIO_PCFR1_PIOC_RM                      AFIO_PCFR1_PIOC_RM_Msk
#define AFIO_PCFR1_SW_CFG_Pos                   24U
#define AFIO_PCFR1_SW_CFG_Msk                   (0x7U << AFIO_PCFR1_SW_CFG_Pos)
#define AFIO_PCFR1_SW_CFG                       AFIO_PCFR1_SW_CFG_Msk

/* AFIO_EXTICR */
#define AFIO_EXTICR_EXTI_Pos(n)                 (0U + ((n) * 2U))
#define AFIO_EXTICR_EXTI_Msk(n)                 (0x3U << AFIO_EXTICR_EXTI_Pos(n))

/* AFIO_CTLR */
#define AFIO_CTLR_UDM_PUE_Pos                   0U
#define AFIO_CTLR_UDM_PUE_Msk                   (0x3U << AFIO_CTLR_UDM_PUE_Pos)
#define AFIO_CTLR_UDM_PUE                       AFIO_CTLR_UDM_PUE_Msk
#define AFIO_CTLR_UDP_PUE_Pos                   2U
#define AFIO_CTLR_UDP_PUE_Msk                   (0x3U << AFIO_CTLR_UDP_PUE_Pos)
#define AFIO_CTLR_UDP_PUE                       AFIO_CTLR_UDP_PUE_Msk
#define AFIO_CTLR_USB_PHY_V33_Pos               6U
#define AFIO_CTLR_USB_PHY_V33_Msk               (0x1U << AFIO_CTLR_USB_PHY_V33_Pos)
#define AFIO_CTLR_USB_PHY_V33                   AFIO_CTLR_USB_PHY_V33_Msk
#define AFIO_CTLR_USB_IOEN_Pos                  7U
#define AFIO_CTLR_USB_IOEN_Msk                  (0x1U << AFIO_CTLR_USB_IOEN_Pos)
#define AFIO_CTLR_USB_IOEN                      AFIO_CTLR_USB_IOEN_Msk
#define AFIO_CTLR_USBPD_PHY_V33_Pos             8U
#define AFIO_CTLR_USBPD_PHY_V33_Msk             (0x1U << AFIO_CTLR_USBPD_PHY_V33_Pos)
#define AFIO_CTLR_USBPD_PHY_V33                 AFIO_CTLR_USBPD_PHY_V33_Msk
#define AFIO_CTLR_USBPD_IN_HVT_Pos              9U
#define AFIO_CTLR_USBPD_IN_HVT_Msk              (0x1U << AFIO_CTLR_USBPD_IN_HVT_Pos)
#define AFIO_CTLR_USBPD_IN_HVT                  AFIO_CTLR_USBPD_IN_HVT_Msk
#define AFIO_CTLR_UDP_BC_VSRC_Pos               16U
#define AFIO_CTLR_UDP_BC_VSRC_Msk               (0x1U << AFIO_CTLR_UDP_BC_VSRC_Pos)
#define AFIO_CTLR_UDP_BC_VSRC                   AFIO_CTLR_UDP_BC_VSRC_Msk
#define AFIO_CTLR_UDM_BC_VSRC_Pos               17U
#define AFIO_CTLR_UDM_BC_VSRC_Msk               (0x1U << AFIO_CTLR_UDM_BC_VSRC_Pos)
#define AFIO_CTLR_UDM_BC_VSRC                   AFIO_CTLR_UDM_BC_VSRC_Msk
#define AFIO_CTLR_UDP_BC_CMPO_Pos               18U
#define AFIO_CTLR_UDP_BC_CMPO_Msk               (0x1U << AFIO_CTLR_UDP_BC_CMPO_Pos)
#define AFIO_CTLR_UDP_BC_CMPO                   AFIO_CTLR_UDP_BC_CMPO_Msk
#define AFIO_CTLR_UDM_BC_CMPO_Pos               19U
#define AFIO_CTLR_UDM_BC_CMPO_Msk               (0x1U << AFIO_CTLR_UDM_BC_CMPO_Pos)
#define AFIO_CTLR_UDM_BC_CMPO                   AFIO_CTLR_UDM_BC_CMPO_Msk
#define AFIO_CTLR_PA3_FILT_EN_Pos               24U
#define AFIO_CTLR_PA3_FILT_EN_Msk               (0x1U << AFIO_CTLR_PA3_FILT_EN_Pos)
#define AFIO_CTLR_PA3_FILT_EN                   AFIO_CTLR_PA3_FILT_EN_Msk
#define AFIO_CTLR_PA4_FILT_EN_Pos               25U
#define AFIO_CTLR_PA4_FILT_EN_Msk               (0x1U << AFIO_CTLR_PA4_FILT_EN_Pos)
#define AFIO_CTLR_PA4_FILT_EN                   AFIO_CTLR_PA4_FILT_EN_Msk
#define AFIO_CTLR_PB5_FILT_EN_Pos               26U
#define AFIO_CTLR_PB5_FILT_EN_Msk               (0x1U << AFIO_CTLR_PB5_FILT_EN_Pos)
#define AFIO_CTLR_PB5_FILT_EN                   AFIO_CTLR_PB5_FILT_EN_Msk
#define AFIO_CTLR_PB6_FILT_EN_Pos               27U
#define AFIO_CTLR_PB6_FILT_EN_Msk               (0x1U << AFIO_CTLR_PB6_FILT_EN_Pos)
#define AFIO_CTLR_PB6_FILT_EN                   AFIO_CTLR_PB6_FILT_EN_Msk

/*===========================================================================*/
/* AWU (x0) fields.                                                          */
/*===========================================================================*/

/* AWU_CSR */
#define AWU_CSR_EN_Pos                          1U
#define AWU_CSR_EN_Msk                          (0x1U << AWU_CSR_EN_Pos)
#define AWU_CSR_EN                              AWU_CSR_EN_Msk

/* AWU_WR */
#define AWU_WR_APR_Pos                          0U
#define AWU_WR_APR_Msk                          (0x3FU << AWU_WR_APR_Pos)
#define AWU_WR_APR                              AWU_WR_APR_Msk

/* AWU_PSC */
#define AWU_PSC_TBR_Pos                         0U
#define AWU_PSC_TBR_Msk                         (0xFU << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR                             AWU_PSC_TBR_Msk
#define AWU_PSC_TBR_DIV1                        (0U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV2                        (2U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV4                        (3U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV8                        (4U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV16                       (5U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV32                       (6U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV64                       (7U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV128                      (8U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV256                      (9U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV512                      (10U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV1024                     (11U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV2048                     (12U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV4096                     (13U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV10240                    (14U << AWU_PSC_TBR_Pos)
#define AWU_PSC_TBR_DIV61440                    (15U << AWU_PSC_TBR_Pos)

/*===========================================================================*/
/* DMA (x0) fields.                                                          */
/*===========================================================================*/

/* DMA_INTFR */
#define DMA_INTFR_GIF1_Pos                      0U
#define DMA_INTFR_GIF1_Msk                      (0x1U << DMA_INTFR_GIF1_Pos)
#define DMA_INTFR_GIF1                          DMA_INTFR_GIF1_Msk
#define DMA_INTFR_TCIF1_Pos                     1U
#define DMA_INTFR_TCIF1_Msk                     (0x1U << DMA_INTFR_TCIF1_Pos)
#define DMA_INTFR_TCIF1                         DMA_INTFR_TCIF1_Msk
#define DMA_INTFR_HTIF1_Pos                     2U
#define DMA_INTFR_HTIF1_Msk                     (0x1U << DMA_INTFR_HTIF1_Pos)
#define DMA_INTFR_HTIF1                         DMA_INTFR_HTIF1_Msk
#define DMA_INTFR_TEIF1_Pos                     3U
#define DMA_INTFR_TEIF1_Msk                     (0x1U << DMA_INTFR_TEIF1_Pos)
#define DMA_INTFR_TEIF1                         DMA_INTFR_TEIF1_Msk
#define DMA_INTFR_GIF2_Pos                      4U
#define DMA_INTFR_GIF2_Msk                      (0x1U << DMA_INTFR_GIF2_Pos)
#define DMA_INTFR_GIF2                          DMA_INTFR_GIF2_Msk
#define DMA_INTFR_TCIF2_Pos                     5U
#define DMA_INTFR_TCIF2_Msk                     (0x1U << DMA_INTFR_TCIF2_Pos)
#define DMA_INTFR_TCIF2                         DMA_INTFR_TCIF2_Msk
#define DMA_INTFR_HTIF2_Pos                     6U
#define DMA_INTFR_HTIF2_Msk                     (0x1U << DMA_INTFR_HTIF2_Pos)
#define DMA_INTFR_HTIF2                         DMA_INTFR_HTIF2_Msk
#define DMA_INTFR_TEIF2_Pos                     7U
#define DMA_INTFR_TEIF2_Msk                     (0x1U << DMA_INTFR_TEIF2_Pos)
#define DMA_INTFR_TEIF2                         DMA_INTFR_TEIF2_Msk
#define DMA_INTFR_GIF3_Pos                      8U
#define DMA_INTFR_GIF3_Msk                      (0x1U << DMA_INTFR_GIF3_Pos)
#define DMA_INTFR_GIF3                          DMA_INTFR_GIF3_Msk
#define DMA_INTFR_TCIF3_Pos                     9U
#define DMA_INTFR_TCIF3_Msk                     (0x1U << DMA_INTFR_TCIF3_Pos)
#define DMA_INTFR_TCIF3                         DMA_INTFR_TCIF3_Msk
#define DMA_INTFR_HTIF3_Pos                     10U
#define DMA_INTFR_HTIF3_Msk                     (0x1U << DMA_INTFR_HTIF3_Pos)
#define DMA_INTFR_HTIF3                         DMA_INTFR_HTIF3_Msk
#define DMA_INTFR_TEIF3_Pos                     11U
#define DMA_INTFR_TEIF3_Msk                     (0x1U << DMA_INTFR_TEIF3_Pos)
#define DMA_INTFR_TEIF3                         DMA_INTFR_TEIF3_Msk
#define DMA_INTFR_GIF4_Pos                      12U
#define DMA_INTFR_GIF4_Msk                      (0x1U << DMA_INTFR_GIF4_Pos)
#define DMA_INTFR_GIF4                          DMA_INTFR_GIF4_Msk
#define DMA_INTFR_TCIF4_Pos                     13U
#define DMA_INTFR_TCIF4_Msk                     (0x1U << DMA_INTFR_TCIF4_Pos)
#define DMA_INTFR_TCIF4                         DMA_INTFR_TCIF4_Msk
#define DMA_INTFR_HTIF4_Pos                     14U
#define DMA_INTFR_HTIF4_Msk                     (0x1U << DMA_INTFR_HTIF4_Pos)
#define DMA_INTFR_HTIF4                         DMA_INTFR_HTIF4_Msk
#define DMA_INTFR_TEIF4_Pos                     15U
#define DMA_INTFR_TEIF4_Msk                     (0x1U << DMA_INTFR_TEIF4_Pos)
#define DMA_INTFR_TEIF4                         DMA_INTFR_TEIF4_Msk
#define DMA_INTFR_GIF5_Pos                      16U
#define DMA_INTFR_GIF5_Msk                      (0x1U << DMA_INTFR_GIF5_Pos)
#define DMA_INTFR_GIF5                          DMA_INTFR_GIF5_Msk
#define DMA_INTFR_TCIF5_Pos                     17U
#define DMA_INTFR_TCIF5_Msk                     (0x1U << DMA_INTFR_TCIF5_Pos)
#define DMA_INTFR_TCIF5                         DMA_INTFR_TCIF5_Msk
#define DMA_INTFR_HTIF5_Pos                     18U
#define DMA_INTFR_HTIF5_Msk                     (0x1U << DMA_INTFR_HTIF5_Pos)
#define DMA_INTFR_HTIF5                         DMA_INTFR_HTIF5_Msk
#define DMA_INTFR_TEIF5_Pos                     19U
#define DMA_INTFR_TEIF5_Msk                     (0x1U << DMA_INTFR_TEIF5_Pos)
#define DMA_INTFR_TEIF5                         DMA_INTFR_TEIF5_Msk
#define DMA_INTFR_GIF6_Pos                      20U
#define DMA_INTFR_GIF6_Msk                      (0x1U << DMA_INTFR_GIF6_Pos)
#define DMA_INTFR_GIF6                          DMA_INTFR_GIF6_Msk
#define DMA_INTFR_TCIF6_Pos                     21U
#define DMA_INTFR_TCIF6_Msk                     (0x1U << DMA_INTFR_TCIF6_Pos)
#define DMA_INTFR_TCIF6                         DMA_INTFR_TCIF6_Msk
#define DMA_INTFR_HTIF6_Pos                     22U
#define DMA_INTFR_HTIF6_Msk                     (0x1U << DMA_INTFR_HTIF6_Pos)
#define DMA_INTFR_HTIF6                         DMA_INTFR_HTIF6_Msk
#define DMA_INTFR_TEIF6_Pos                     23U
#define DMA_INTFR_TEIF6_Msk                     (0x1U << DMA_INTFR_TEIF6_Pos)
#define DMA_INTFR_TEIF6                         DMA_INTFR_TEIF6_Msk
#define DMA_INTFR_GIF7_Pos                      24U
#define DMA_INTFR_GIF7_Msk                      (0x1U << DMA_INTFR_GIF7_Pos)
#define DMA_INTFR_GIF7                          DMA_INTFR_GIF7_Msk
#define DMA_INTFR_TCIF7_Pos                     25U
#define DMA_INTFR_TCIF7_Msk                     (0x1U << DMA_INTFR_TCIF7_Pos)
#define DMA_INTFR_TCIF7                         DMA_INTFR_TCIF7_Msk
#define DMA_INTFR_HTIF7_Pos                     26U
#define DMA_INTFR_HTIF7_Msk                     (0x1U << DMA_INTFR_HTIF7_Pos)
#define DMA_INTFR_HTIF7                         DMA_INTFR_HTIF7_Msk
#define DMA_INTFR_TEIF7_Pos                     27U
#define DMA_INTFR_TEIF7_Msk                     (0x1U << DMA_INTFR_TEIF7_Pos)
#define DMA_INTFR_TEIF7                         DMA_INTFR_TEIF7_Msk
#define DMA_INTFR_GIF8_Pos                      28U
#define DMA_INTFR_GIF8_Msk                      (0x1U << DMA_INTFR_GIF8_Pos)
#define DMA_INTFR_GIF8                          DMA_INTFR_GIF8_Msk
#define DMA_INTFR_TCIF8_Pos                     29U
#define DMA_INTFR_TCIF8_Msk                     (0x1U << DMA_INTFR_TCIF8_Pos)
#define DMA_INTFR_TCIF8                         DMA_INTFR_TCIF8_Msk
#define DMA_INTFR_HTIF8_Pos                     30U
#define DMA_INTFR_HTIF8_Msk                     (0x1U << DMA_INTFR_HTIF8_Pos)
#define DMA_INTFR_HTIF8                         DMA_INTFR_HTIF8_Msk
#define DMA_INTFR_TEIF8_Pos                     31U
#define DMA_INTFR_TEIF8_Msk                     (0x1U << DMA_INTFR_TEIF8_Pos)
#define DMA_INTFR_TEIF8                         DMA_INTFR_TEIF8_Msk

/* DMA_INTFCR */
#define DMA_INTFCR_CGIF1_Pos                    0U
#define DMA_INTFCR_CGIF1_Msk                    (0x1U << DMA_INTFCR_CGIF1_Pos)
#define DMA_INTFCR_CGIF1                        DMA_INTFCR_CGIF1_Msk
#define DMA_INTFCR_CTCIF1_Pos                   1U
#define DMA_INTFCR_CTCIF1_Msk                   (0x1U << DMA_INTFCR_CTCIF1_Pos)
#define DMA_INTFCR_CTCIF1                       DMA_INTFCR_CTCIF1_Msk
#define DMA_INTFCR_CHTIF1_Pos                   2U
#define DMA_INTFCR_CHTIF1_Msk                   (0x1U << DMA_INTFCR_CHTIF1_Pos)
#define DMA_INTFCR_CHTIF1                       DMA_INTFCR_CHTIF1_Msk
#define DMA_INTFCR_CTEIF1_Pos                   3U
#define DMA_INTFCR_CTEIF1_Msk                   (0x1U << DMA_INTFCR_CTEIF1_Pos)
#define DMA_INTFCR_CTEIF1                       DMA_INTFCR_CTEIF1_Msk
#define DMA_INTFCR_CGIF2_Pos                    4U
#define DMA_INTFCR_CGIF2_Msk                    (0x1U << DMA_INTFCR_CGIF2_Pos)
#define DMA_INTFCR_CGIF2                        DMA_INTFCR_CGIF2_Msk
#define DMA_INTFCR_CTCIF2_Pos                   5U
#define DMA_INTFCR_CTCIF2_Msk                   (0x1U << DMA_INTFCR_CTCIF2_Pos)
#define DMA_INTFCR_CTCIF2                       DMA_INTFCR_CTCIF2_Msk
#define DMA_INTFCR_CHTIF2_Pos                   6U
#define DMA_INTFCR_CHTIF2_Msk                   (0x1U << DMA_INTFCR_CHTIF2_Pos)
#define DMA_INTFCR_CHTIF2                       DMA_INTFCR_CHTIF2_Msk
#define DMA_INTFCR_CTEIF2_Pos                   7U
#define DMA_INTFCR_CTEIF2_Msk                   (0x1U << DMA_INTFCR_CTEIF2_Pos)
#define DMA_INTFCR_CTEIF2                       DMA_INTFCR_CTEIF2_Msk
#define DMA_INTFCR_CGIF3_Pos                    8U
#define DMA_INTFCR_CGIF3_Msk                    (0x1U << DMA_INTFCR_CGIF3_Pos)
#define DMA_INTFCR_CGIF3                        DMA_INTFCR_CGIF3_Msk
#define DMA_INTFCR_CTCIF3_Pos                   9U
#define DMA_INTFCR_CTCIF3_Msk                   (0x1U << DMA_INTFCR_CTCIF3_Pos)
#define DMA_INTFCR_CTCIF3                       DMA_INTFCR_CTCIF3_Msk
#define DMA_INTFCR_CHTIF3_Pos                   10U
#define DMA_INTFCR_CHTIF3_Msk                   (0x1U << DMA_INTFCR_CHTIF3_Pos)
#define DMA_INTFCR_CHTIF3                       DMA_INTFCR_CHTIF3_Msk
#define DMA_INTFCR_CTEIF3_Pos                   11U
#define DMA_INTFCR_CTEIF3_Msk                   (0x1U << DMA_INTFCR_CTEIF3_Pos)
#define DMA_INTFCR_CTEIF3                       DMA_INTFCR_CTEIF3_Msk
#define DMA_INTFCR_CGIF4_Pos                    12U
#define DMA_INTFCR_CGIF4_Msk                    (0x1U << DMA_INTFCR_CGIF4_Pos)
#define DMA_INTFCR_CGIF4                        DMA_INTFCR_CGIF4_Msk
#define DMA_INTFCR_CTCIF4_Pos                   13U
#define DMA_INTFCR_CTCIF4_Msk                   (0x1U << DMA_INTFCR_CTCIF4_Pos)
#define DMA_INTFCR_CTCIF4                       DMA_INTFCR_CTCIF4_Msk
#define DMA_INTFCR_CHTIF4_Pos                   14U
#define DMA_INTFCR_CHTIF4_Msk                   (0x1U << DMA_INTFCR_CHTIF4_Pos)
#define DMA_INTFCR_CHTIF4                       DMA_INTFCR_CHTIF4_Msk
#define DMA_INTFCR_CTEIF4_Pos                   15U
#define DMA_INTFCR_CTEIF4_Msk                   (0x1U << DMA_INTFCR_CTEIF4_Pos)
#define DMA_INTFCR_CTEIF4                       DMA_INTFCR_CTEIF4_Msk
#define DMA_INTFCR_CGIF5_Pos                    16U
#define DMA_INTFCR_CGIF5_Msk                    (0x1U << DMA_INTFCR_CGIF5_Pos)
#define DMA_INTFCR_CGIF5                        DMA_INTFCR_CGIF5_Msk
#define DMA_INTFCR_CTCIF5_Pos                   17U
#define DMA_INTFCR_CTCIF5_Msk                   (0x1U << DMA_INTFCR_CTCIF5_Pos)
#define DMA_INTFCR_CTCIF5                       DMA_INTFCR_CTCIF5_Msk
#define DMA_INTFCR_CHTIF5_Pos                   18U
#define DMA_INTFCR_CHTIF5_Msk                   (0x1U << DMA_INTFCR_CHTIF5_Pos)
#define DMA_INTFCR_CHTIF5                       DMA_INTFCR_CHTIF5_Msk
#define DMA_INTFCR_CTEIF5_Pos                   19U
#define DMA_INTFCR_CTEIF5_Msk                   (0x1U << DMA_INTFCR_CTEIF5_Pos)
#define DMA_INTFCR_CTEIF5                       DMA_INTFCR_CTEIF5_Msk
#define DMA_INTFCR_CGIF6_Pos                    20U
#define DMA_INTFCR_CGIF6_Msk                    (0x1U << DMA_INTFCR_CGIF6_Pos)
#define DMA_INTFCR_CGIF6                        DMA_INTFCR_CGIF6_Msk
#define DMA_INTFCR_CTCIF6_Pos                   21U
#define DMA_INTFCR_CTCIF6_Msk                   (0x1U << DMA_INTFCR_CTCIF6_Pos)
#define DMA_INTFCR_CTCIF6                       DMA_INTFCR_CTCIF6_Msk
#define DMA_INTFCR_CHTIF6_Pos                   22U
#define DMA_INTFCR_CHTIF6_Msk                   (0x1U << DMA_INTFCR_CHTIF6_Pos)
#define DMA_INTFCR_CHTIF6                       DMA_INTFCR_CHTIF6_Msk
#define DMA_INTFCR_CTEIF6_Pos                   23U
#define DMA_INTFCR_CTEIF6_Msk                   (0x1U << DMA_INTFCR_CTEIF6_Pos)
#define DMA_INTFCR_CTEIF6                       DMA_INTFCR_CTEIF6_Msk
#define DMA_INTFCR_CGIF7_Pos                    24U
#define DMA_INTFCR_CGIF7_Msk                    (0x1U << DMA_INTFCR_CGIF7_Pos)
#define DMA_INTFCR_CGIF7                        DMA_INTFCR_CGIF7_Msk
#define DMA_INTFCR_CTCIF7_Pos                   25U
#define DMA_INTFCR_CTCIF7_Msk                   (0x1U << DMA_INTFCR_CTCIF7_Pos)
#define DMA_INTFCR_CTCIF7                       DMA_INTFCR_CTCIF7_Msk
#define DMA_INTFCR_CHTIF7_Pos                   26U
#define DMA_INTFCR_CHTIF7_Msk                   (0x1U << DMA_INTFCR_CHTIF7_Pos)
#define DMA_INTFCR_CHTIF7                       DMA_INTFCR_CHTIF7_Msk
#define DMA_INTFCR_CTEIF7_Pos                   27U
#define DMA_INTFCR_CTEIF7_Msk                   (0x1U << DMA_INTFCR_CTEIF7_Pos)
#define DMA_INTFCR_CTEIF7                       DMA_INTFCR_CTEIF7_Msk
#define DMA_INTFCR_CGIF8_Pos                    28U
#define DMA_INTFCR_CGIF8_Msk                    (0x1U << DMA_INTFCR_CGIF8_Pos)
#define DMA_INTFCR_CGIF8                        DMA_INTFCR_CGIF8_Msk
#define DMA_INTFCR_CTCIF8_Pos                   29U
#define DMA_INTFCR_CTCIF8_Msk                   (0x1U << DMA_INTFCR_CTCIF8_Pos)
#define DMA_INTFCR_CTCIF8                       DMA_INTFCR_CTCIF8_Msk
#define DMA_INTFCR_CHTIF8_Pos                   30U
#define DMA_INTFCR_CHTIF8_Msk                   (0x1U << DMA_INTFCR_CHTIF8_Pos)
#define DMA_INTFCR_CHTIF8                       DMA_INTFCR_CHTIF8_Msk
#define DMA_INTFCR_CTEIF8_Pos                   31U
#define DMA_INTFCR_CTEIF8_Msk                   (0x1U << DMA_INTFCR_CTEIF8_Pos)
#define DMA_INTFCR_CTEIF8                       DMA_INTFCR_CTEIF8_Msk

/* DMA_CH_CFGR */
#define DMA_CH_CFGR_EN_Pos                      0U
#define DMA_CH_CFGR_EN_Msk                      (0x1U << DMA_CH_CFGR_EN_Pos)
#define DMA_CH_CFGR_EN                          DMA_CH_CFGR_EN_Msk
#define DMA_CH_CFGR_TCIE_Pos                    1U
#define DMA_CH_CFGR_TCIE_Msk                    (0x1U << DMA_CH_CFGR_TCIE_Pos)
#define DMA_CH_CFGR_TCIE                        DMA_CH_CFGR_TCIE_Msk
#define DMA_CH_CFGR_HTIE_Pos                    2U
#define DMA_CH_CFGR_HTIE_Msk                    (0x1U << DMA_CH_CFGR_HTIE_Pos)
#define DMA_CH_CFGR_HTIE                        DMA_CH_CFGR_HTIE_Msk
#define DMA_CH_CFGR_TEIE_Pos                    3U
#define DMA_CH_CFGR_TEIE_Msk                    (0x1U << DMA_CH_CFGR_TEIE_Pos)
#define DMA_CH_CFGR_TEIE                        DMA_CH_CFGR_TEIE_Msk
#define DMA_CH_CFGR_DIR_Pos                     4U
#define DMA_CH_CFGR_DIR_Msk                     (0x1U << DMA_CH_CFGR_DIR_Pos)
#define DMA_CH_CFGR_DIR                         DMA_CH_CFGR_DIR_Msk
#define DMA_CH_CFGR_CIRC_Pos                    5U
#define DMA_CH_CFGR_CIRC_Msk                    (0x1U << DMA_CH_CFGR_CIRC_Pos)
#define DMA_CH_CFGR_CIRC                        DMA_CH_CFGR_CIRC_Msk
#define DMA_CH_CFGR_PINC_Pos                    6U
#define DMA_CH_CFGR_PINC_Msk                    (0x1U << DMA_CH_CFGR_PINC_Pos)
#define DMA_CH_CFGR_PINC                        DMA_CH_CFGR_PINC_Msk
#define DMA_CH_CFGR_MINC_Pos                    7U
#define DMA_CH_CFGR_MINC_Msk                    (0x1U << DMA_CH_CFGR_MINC_Pos)
#define DMA_CH_CFGR_MINC                        DMA_CH_CFGR_MINC_Msk
#define DMA_CH_CFGR_PSIZE_Pos                   8U
#define DMA_CH_CFGR_PSIZE_Msk                   (0x3U << DMA_CH_CFGR_PSIZE_Pos)
#define DMA_CH_CFGR_PSIZE                       DMA_CH_CFGR_PSIZE_Msk
#define DMA_CH_CFGR_MSIZE_Pos                   10U
#define DMA_CH_CFGR_MSIZE_Msk                   (0x3U << DMA_CH_CFGR_MSIZE_Pos)
#define DMA_CH_CFGR_MSIZE                       DMA_CH_CFGR_MSIZE_Msk
#define DMA_CH_CFGR_PL_Pos                      12U
#define DMA_CH_CFGR_PL_Msk                      (0x3U << DMA_CH_CFGR_PL_Pos)
#define DMA_CH_CFGR_PL                          DMA_CH_CFGR_PL_Msk
#define DMA_CH_CFGR_MEM2MEM_Pos                 14U
#define DMA_CH_CFGR_MEM2MEM_Msk                 (0x1U << DMA_CH_CFGR_MEM2MEM_Pos)
#define DMA_CH_CFGR_MEM2MEM                     DMA_CH_CFGR_MEM2MEM_Msk

/* DMA_CH_CNTR */
#define DMA_CH_CNTR_NDT_Pos                     0U
#define DMA_CH_CNTR_NDT_Msk                     (0xFFFFU << DMA_CH_CNTR_NDT_Pos)
#define DMA_CH_CNTR_NDT                         DMA_CH_CNTR_NDT_Msk

/*===========================================================================*/
/* EXTI (common) fields.                                                     */
/*===========================================================================*/

/* EXTI_INTENR */
#define EXTI_INTENR_MR_Pos(n)                   (0U + ((n) * 1U))
#define EXTI_INTENR_MR_Msk(n)                   (0x1U << EXTI_INTENR_MR_Pos(n))

/* EXTI_EVENR */
#define EXTI_EVENR_MR_Pos(n)                    (0U + ((n) * 1U))
#define EXTI_EVENR_MR_Msk(n)                    (0x1U << EXTI_EVENR_MR_Pos(n))

/* EXTI_RTENR */
#define EXTI_RTENR_TR_Pos(n)                    (0U + ((n) * 1U))
#define EXTI_RTENR_TR_Msk(n)                    (0x1U << EXTI_RTENR_TR_Pos(n))

/* EXTI_FTENR */
#define EXTI_FTENR_TR_Pos(n)                    (0U + ((n) * 1U))
#define EXTI_FTENR_TR_Msk(n)                    (0x1U << EXTI_FTENR_TR_Pos(n))

/* EXTI_SWIEVR */
#define EXTI_SWIEVR_SWIE_Pos(n)                 (0U + ((n) * 1U))
#define EXTI_SWIEVR_SWIE_Msk(n)                 (0x1U << EXTI_SWIEVR_SWIE_Pos(n))

/* EXTI_INTFR */
#define EXTI_INTFR_IF_Pos(n)                    (0U + ((n) * 1U))
#define EXTI_INTFR_IF_Msk(n)                    (0x1U << EXTI_INTFR_IF_Pos(n))

/*===========================================================================*/
/* FLASH (x0) fields.                                                        */
/*===========================================================================*/

/* FLASH_ACTLR */
#define FLASH_ACTLR_LATENCY_Pos                 0U
#define FLASH_ACTLR_LATENCY_Msk                 (0x3U << FLASH_ACTLR_LATENCY_Pos)
#define FLASH_ACTLR_LATENCY                     FLASH_ACTLR_LATENCY_Msk

/* FLASH_KEYR */
#define FLASH_KEYR_KEYR_Pos                     0U
#define FLASH_KEYR_KEYR_Msk                     (0xFFFFFFFFU << FLASH_KEYR_KEYR_Pos)
#define FLASH_KEYR_KEYR                         FLASH_KEYR_KEYR_Msk

/* FLASH_OBKEYR */
#define FLASH_OBKEYR_OPTKEY_Pos                 0U
#define FLASH_OBKEYR_OPTKEY_Msk                 (0xFFFFFFFFU << FLASH_OBKEYR_OPTKEY_Pos)
#define FLASH_OBKEYR_OPTKEY                     FLASH_OBKEYR_OPTKEY_Msk

/* FLASH_STATR */
#define FLASH_STATR_BSY_Pos                     0U
#define FLASH_STATR_BSY_Msk                     (0x1U << FLASH_STATR_BSY_Pos)
#define FLASH_STATR_BSY                         FLASH_STATR_BSY_Msk
#define FLASH_STATR_WRPRTERR_Pos                4U
#define FLASH_STATR_WRPRTERR_Msk                (0x1U << FLASH_STATR_WRPRTERR_Pos)
#define FLASH_STATR_WRPRTERR                    FLASH_STATR_WRPRTERR_Msk
#define FLASH_STATR_EOP_Pos                     5U
#define FLASH_STATR_EOP_Msk                     (0x1U << FLASH_STATR_EOP_Pos)
#define FLASH_STATR_EOP                         FLASH_STATR_EOP_Msk
#define FLASH_STATR_FWAKE_FLAG_Pos              6U
#define FLASH_STATR_FWAKE_FLAG_Msk              (0x1U << FLASH_STATR_FWAKE_FLAG_Pos)
#define FLASH_STATR_FWAKE_FLAG                  FLASH_STATR_FWAKE_FLAG_Msk
#define FLASH_STATR_TURBO_Pos                   7U
#define FLASH_STATR_TURBO_Msk                   (0x1U << FLASH_STATR_TURBO_Pos)
#define FLASH_STATR_TURBO                       FLASH_STATR_TURBO_Msk
#define FLASH_STATR_BOOT_AVA_Pos                12U
#define FLASH_STATR_BOOT_AVA_Msk                (0x1U << FLASH_STATR_BOOT_AVA_Pos)
#define FLASH_STATR_BOOT_AVA                    FLASH_STATR_BOOT_AVA_Msk
#define FLASH_STATR_BOOT_STATUS_Pos             13U
#define FLASH_STATR_BOOT_STATUS_Msk             (0x1U << FLASH_STATR_BOOT_STATUS_Pos)
#define FLASH_STATR_BOOT_STATUS                 FLASH_STATR_BOOT_STATUS_Msk
#define FLASH_STATR_BOOT_MODE_Pos               14U
#define FLASH_STATR_BOOT_MODE_Msk               (0x1U << FLASH_STATR_BOOT_MODE_Pos)
#define FLASH_STATR_BOOT_MODE                   FLASH_STATR_BOOT_MODE_Msk
#define FLASH_STATR_BOOT_LOCK_Pos               15U
#define FLASH_STATR_BOOT_LOCK_Msk               (0x1U << FLASH_STATR_BOOT_LOCK_Pos)
#define FLASH_STATR_BOOT_LOCK                   FLASH_STATR_BOOT_LOCK_Msk

/* FLASH_CTLR */
#define FLASH_CTLR_PER_Pos                      1U
#define FLASH_CTLR_PER_Msk                      (0x1U << FLASH_CTLR_PER_Pos)
#define FLASH_CTLR_PER                          FLASH_CTLR_PER_Msk
#define FLASH_CTLR_MER_Pos                      2U
#define FLASH_CTLR_MER_Msk                      (0x1U << FLASH_CTLR_MER_Pos)
#define FLASH_CTLR_MER                          FLASH_CTLR_MER_Msk
#define FLASH_CTLR_OBER_Pos                     5U
#define FLASH_CTLR_OBER_Msk                     (0x1U << FLASH_CTLR_OBER_Pos)
#define FLASH_CTLR_OBER                         FLASH_CTLR_OBER_Msk
#define FLASH_CTLR_STRT_Pos                     6U
#define FLASH_CTLR_STRT_Msk                     (0x1U << FLASH_CTLR_STRT_Pos)
#define FLASH_CTLR_STRT                         FLASH_CTLR_STRT_Msk
#define FLASH_CTLR_LOCK_Pos                     7U
#define FLASH_CTLR_LOCK_Msk                     (0x1U << FLASH_CTLR_LOCK_Pos)
#define FLASH_CTLR_LOCK                         FLASH_CTLR_LOCK_Msk
#define FLASH_CTLR_OBWRE_Pos                    9U
#define FLASH_CTLR_OBWRE_Msk                    (0x1U << FLASH_CTLR_OBWRE_Pos)
#define FLASH_CTLR_OBWRE                        FLASH_CTLR_OBWRE_Msk
#define FLASH_CTLR_ERRIE_Pos                    10U
#define FLASH_CTLR_ERRIE_Msk                    (0x1U << FLASH_CTLR_ERRIE_Pos)
#define FLASH_CTLR_ERRIE                        FLASH_CTLR_ERRIE_Msk
#define FLASH_CTLR_EOPIE_Pos                    12U
#define FLASH_CTLR_EOPIE_Msk                    (0x1U << FLASH_CTLR_EOPIE_Pos)
#define FLASH_CTLR_EOPIE                        FLASH_CTLR_EOPIE_Msk
#define FLASH_CTLR_FWAKEIE_Pos                  13U
#define FLASH_CTLR_FWAKEIE_Msk                  (0x1U << FLASH_CTLR_FWAKEIE_Pos)
#define FLASH_CTLR_FWAKEIE                      FLASH_CTLR_FWAKEIE_Msk
#define FLASH_CTLR_FLOCK_Pos                    15U
#define FLASH_CTLR_FLOCK_Msk                    (0x1U << FLASH_CTLR_FLOCK_Pos)
#define FLASH_CTLR_FLOCK                        FLASH_CTLR_FLOCK_Msk
#define FLASH_CTLR_FTPG_Pos                     16U
#define FLASH_CTLR_FTPG_Msk                     (0x1U << FLASH_CTLR_FTPG_Pos)
#define FLASH_CTLR_FTPG                         FLASH_CTLR_FTPG_Msk
#define FLASH_CTLR_FTER_Pos                     17U
#define FLASH_CTLR_FTER_Msk                     (0x1U << FLASH_CTLR_FTER_Pos)
#define FLASH_CTLR_FTER                         FLASH_CTLR_FTER_Msk
#define FLASH_CTLR_BUFLOAD_Pos                  18U
#define FLASH_CTLR_BUFLOAD_Msk                  (0x1U << FLASH_CTLR_BUFLOAD_Pos)
#define FLASH_CTLR_BUFLOAD                      FLASH_CTLR_BUFLOAD_Msk
#define FLASH_CTLR_BUFRST_Pos                   19U
#define FLASH_CTLR_BUFRST_Msk                   (0x1U << FLASH_CTLR_BUFRST_Pos)
#define FLASH_CTLR_BUFRST                       FLASH_CTLR_BUFRST_Msk
#define FLASH_CTLR_BER32_Pos                    23U
#define FLASH_CTLR_BER32_Msk                    (0x1U << FLASH_CTLR_BER32_Pos)
#define FLASH_CTLR_BER32                        FLASH_CTLR_BER32_Msk

/* FLASH_ADDR */
#define FLASH_ADDR_FAR_Pos                      0U
#define FLASH_ADDR_FAR_Msk                      (0xFFFFFFFFU << FLASH_ADDR_FAR_Pos)
#define FLASH_ADDR_FAR                          FLASH_ADDR_FAR_Msk

/* FLASH_OBR */
#define FLASH_OBR_OBERR_Pos                     0U
#define FLASH_OBR_OBERR_Msk                     (0x1U << FLASH_OBR_OBERR_Pos)
#define FLASH_OBR_OBERR                         FLASH_OBR_OBERR_Msk
#define FLASH_OBR_RDPRT_Pos                     1U
#define FLASH_OBR_RDPRT_Msk                     (0x1U << FLASH_OBR_RDPRT_Pos)
#define FLASH_OBR_RDPRT                         FLASH_OBR_RDPRT_Msk
#define FLASH_OBR_IWDG_SW_Pos                   2U
#define FLASH_OBR_IWDG_SW_Msk                   (0x1U << FLASH_OBR_IWDG_SW_Pos)
#define FLASH_OBR_IWDG_SW                       FLASH_OBR_IWDG_SW_Msk
#define FLASH_OBR_IWDG_SW_HARDWARE              (0U << FLASH_OBR_IWDG_SW_Pos)
#define FLASH_OBR_IWDG_SW_SOFTWARE              (1U << FLASH_OBR_IWDG_SW_Pos)
#define FLASH_OBR_STOP_RST_Pos                  3U
#define FLASH_OBR_STOP_RST_Msk                  (0x1U << FLASH_OBR_STOP_RST_Pos)
#define FLASH_OBR_STOP_RST                      FLASH_OBR_STOP_RST_Msk
#define FLASH_OBR_STOP_RST_RESET                (0U << FLASH_OBR_STOP_RST_Pos)
#define FLASH_OBR_STOP_RST_NO_RESET             (1U << FLASH_OBR_STOP_RST_Pos)
#define FLASH_OBR_STANDY_RST_Pos                4U
#define FLASH_OBR_STANDY_RST_Msk                (0x1U << FLASH_OBR_STANDY_RST_Pos)
#define FLASH_OBR_STANDY_RST                    FLASH_OBR_STANDY_RST_Msk
#define FLASH_OBR_STANDY_RST_RESET              (0U << FLASH_OBR_STANDY_RST_Pos)
#define FLASH_OBR_STANDY_RST_NO_RESET           (1U << FLASH_OBR_STANDY_RST_Pos)
#define FLASH_OBR_CFGRSTT_Pos                   5U
#define FLASH_OBR_CFGRSTT_Msk                   (0x3U << FLASH_OBR_CFGRSTT_Pos)
#define FLASH_OBR_CFGRSTT                       FLASH_OBR_CFGRSTT_Msk
#define FLASH_OBR_CFGRSTT_NRST                  (0U << FLASH_OBR_CFGRSTT_Pos)
#define FLASH_OBR_CFGRSTT_GPIO                  (3U << FLASH_OBR_CFGRSTT_Pos)
#define FLASH_OBR_DATA0_Pos                     10U
#define FLASH_OBR_DATA0_Msk                     (0xFFU << FLASH_OBR_DATA0_Pos)
#define FLASH_OBR_DATA0                         FLASH_OBR_DATA0_Msk
#define FLASH_OBR_DATA1_Pos                     18U
#define FLASH_OBR_DATA1_Msk                     (0xFFU << FLASH_OBR_DATA1_Pos)
#define FLASH_OBR_DATA1                         FLASH_OBR_DATA1_Msk

/* FLASH_WPR */
#define FLASH_WPR_WRP_Pos                       0U
#define FLASH_WPR_WRP_Msk                       (0xFFFFFFFFU << FLASH_WPR_WRP_Pos)
#define FLASH_WPR_WRP                           FLASH_WPR_WRP_Msk

/* FLASH_MODEKEYR */
#define FLASH_MODEKEYR_MODEKEYR_Pos             0U
#define FLASH_MODEKEYR_MODEKEYR_Msk             (0xFFFFFFFFU << FLASH_MODEKEYR_MODEKEYR_Pos)
#define FLASH_MODEKEYR_MODEKEYR                 FLASH_MODEKEYR_MODEKEYR_Msk

/* FLASH_BOOT_MODEKEYR */
#define FLASH_BOOT_MODEKEYR_MODEKEYR_Pos        0U
#define FLASH_BOOT_MODEKEYR_MODEKEYR_Msk        (0xFFFFFFFFU << FLASH_BOOT_MODEKEYR_MODEKEYR_Pos)
#define FLASH_BOOT_MODEKEYR_MODEKEYR            FLASH_BOOT_MODEKEYR_MODEKEYR_Msk

/*===========================================================================*/
/* GPIO (x0) fields.                                                         */
/*===========================================================================*/

/* GPIO_CFGLR */
#define GPIO_CFGLR_MODE_Pos(n)                  (0U + ((n) * 4U))
#define GPIO_CFGLR_MODE_Msk(n)                  (0x3U << GPIO_CFGLR_MODE_Pos(n))
#define GPIO_CFGLR_CNF_Pos(n)                   (2U + ((n) * 4U))
#define GPIO_CFGLR_CNF_Msk(n)                   (0x3U << GPIO_CFGLR_CNF_Pos(n))

/* GPIO_CFGHR */
#define GPIO_CFGHR_MODE_Pos(n)                  (0U + ((n) * 4U))
#define GPIO_CFGHR_MODE_Msk(n)                  (0x3U << GPIO_CFGHR_MODE_Pos(n))
#define GPIO_CFGHR_CNF_Pos(n)                   (2U + ((n) * 4U))
#define GPIO_CFGHR_CNF_Msk(n)                   (0x3U << GPIO_CFGHR_CNF_Pos(n))

/* GPIO_INDR */
#define GPIO_INDR_IDR_Pos(n)                    (0U + ((n) * 1U))
#define GPIO_INDR_IDR_Msk(n)                    (0x1U << GPIO_INDR_IDR_Pos(n))

/* GPIO_OUTDR */
#define GPIO_OUTDR_ODR_Pos(n)                   (0U + ((n) * 1U))
#define GPIO_OUTDR_ODR_Msk(n)                   (0x1U << GPIO_OUTDR_ODR_Pos(n))

/* GPIO_BSHR */
#define GPIO_BSHR_BS_Pos(n)                     (0U + ((n) * 1U))
#define GPIO_BSHR_BS_Msk(n)                     (0x1U << GPIO_BSHR_BS_Pos(n))
#define GPIO_BSHR_BR_Pos(n)                     (16U + ((n) * 1U))
#define GPIO_BSHR_BR_Msk(n)                     (0x1U << GPIO_BSHR_BR_Pos(n))

/* GPIO_BCR */
#define GPIO_BCR_BR_Pos(n)                      (0U + ((n) * 1U))
#define GPIO_BCR_BR_Msk(n)                      (0x1U << GPIO_BCR_BR_Pos(n))

/* GPIO_LCKR */
#define GPIO_LCKR_LCK_Pos(n)                    (0U + ((n) * 1U))
#define GPIO_LCKR_LCK_Msk(n)                    (0x1U << GPIO_LCKR_LCK_Pos(n))
#define GPIO_LCKR_LCKK_Pos                      24U
#define GPIO_LCKR_LCKK_Msk                      (0x1U << GPIO_LCKR_LCKK_Pos)
#define GPIO_LCKR_LCKK                          GPIO_LCKR_LCKK_Msk

/* GPIO_CFGXR */
#define GPIO_CFGXR_MODE_Pos(n)                  (0U + ((n) * 4U))
#define GPIO_CFGXR_MODE_Msk(n)                  (0x3U << GPIO_CFGXR_MODE_Pos(n))
#define GPIO_CFGXR_CNF_Pos(n)                   (2U + ((n) * 4U))
#define GPIO_CFGXR_CNF_Msk(n)                   (0x3U << GPIO_CFGXR_CNF_Pos(n))

/* GPIO_BSXR */
#define GPIO_BSXR_BS_Pos(n)                     (0U + ((n) * 1U))
#define GPIO_BSXR_BS_Msk(n)                     (0x1U << GPIO_BSXR_BS_Pos(n))
#define GPIO_BSXR_BR_Pos(n)                     (16U + ((n) * 1U))
#define GPIO_BSXR_BR_Msk(n)                     (0x1U << GPIO_BSXR_BR_Pos(n))

/*===========================================================================*/
/* I2C (v0) fields.                                                          */
/*===========================================================================*/

/* I2C_CTLR1 */
#define I2C_CTLR1_PE_Pos                        0U
#define I2C_CTLR1_PE_Msk                        (0x1U << I2C_CTLR1_PE_Pos)
#define I2C_CTLR1_PE                            I2C_CTLR1_PE_Msk
#define I2C_CTLR1_ENPEC_Pos                     5U
#define I2C_CTLR1_ENPEC_Msk                     (0x1U << I2C_CTLR1_ENPEC_Pos)
#define I2C_CTLR1_ENPEC                         I2C_CTLR1_ENPEC_Msk
#define I2C_CTLR1_ENGC_Pos                      6U
#define I2C_CTLR1_ENGC_Msk                      (0x1U << I2C_CTLR1_ENGC_Pos)
#define I2C_CTLR1_ENGC                          I2C_CTLR1_ENGC_Msk
#define I2C_CTLR1_NOSTRETCH_Pos                 7U
#define I2C_CTLR1_NOSTRETCH_Msk                 (0x1U << I2C_CTLR1_NOSTRETCH_Pos)
#define I2C_CTLR1_NOSTRETCH                     I2C_CTLR1_NOSTRETCH_Msk
#define I2C_CTLR1_START_Pos                     8U
#define I2C_CTLR1_START_Msk                     (0x1U << I2C_CTLR1_START_Pos)
#define I2C_CTLR1_START                         I2C_CTLR1_START_Msk
#define I2C_CTLR1_STOP_Pos                      9U
#define I2C_CTLR1_STOP_Msk                      (0x1U << I2C_CTLR1_STOP_Pos)
#define I2C_CTLR1_STOP                          I2C_CTLR1_STOP_Msk
#define I2C_CTLR1_ACK_Pos                       10U
#define I2C_CTLR1_ACK_Msk                       (0x1U << I2C_CTLR1_ACK_Pos)
#define I2C_CTLR1_ACK                           I2C_CTLR1_ACK_Msk
#define I2C_CTLR1_POS_Pos                       11U
#define I2C_CTLR1_POS_Msk                       (0x1U << I2C_CTLR1_POS_Pos)
#define I2C_CTLR1_POS                           I2C_CTLR1_POS_Msk
#define I2C_CTLR1_PEC_Pos                       12U
#define I2C_CTLR1_PEC_Msk                       (0x1U << I2C_CTLR1_PEC_Pos)
#define I2C_CTLR1_PEC                           I2C_CTLR1_PEC_Msk
#define I2C_CTLR1_ALERT_Pos                     13U
#define I2C_CTLR1_ALERT_Msk                     (0x1U << I2C_CTLR1_ALERT_Pos)
#define I2C_CTLR1_ALERT                         I2C_CTLR1_ALERT_Msk
#define I2C_CTLR1_SWRST_Pos                     15U
#define I2C_CTLR1_SWRST_Msk                     (0x1U << I2C_CTLR1_SWRST_Pos)
#define I2C_CTLR1_SWRST                         I2C_CTLR1_SWRST_Msk

/* I2C_CTLR2 */
#define I2C_CTLR2_FREQ_Pos                      0U
#define I2C_CTLR2_FREQ_Msk                      (0x3FU << I2C_CTLR2_FREQ_Pos)
#define I2C_CTLR2_FREQ                          I2C_CTLR2_FREQ_Msk
#define I2C_CTLR2_ITERREN_Pos                   8U
#define I2C_CTLR2_ITERREN_Msk                   (0x1U << I2C_CTLR2_ITERREN_Pos)
#define I2C_CTLR2_ITERREN                       I2C_CTLR2_ITERREN_Msk
#define I2C_CTLR2_ITEVTEN_Pos                   9U
#define I2C_CTLR2_ITEVTEN_Msk                   (0x1U << I2C_CTLR2_ITEVTEN_Pos)
#define I2C_CTLR2_ITEVTEN                       I2C_CTLR2_ITEVTEN_Msk
#define I2C_CTLR2_ITBUFEN_Pos                   10U
#define I2C_CTLR2_ITBUFEN_Msk                   (0x1U << I2C_CTLR2_ITBUFEN_Pos)
#define I2C_CTLR2_ITBUFEN                       I2C_CTLR2_ITBUFEN_Msk
#define I2C_CTLR2_DMAEN_Pos                     11U
#define I2C_CTLR2_DMAEN_Msk                     (0x1U << I2C_CTLR2_DMAEN_Pos)
#define I2C_CTLR2_DMAEN                         I2C_CTLR2_DMAEN_Msk
#define I2C_CTLR2_LAST_Pos                      12U
#define I2C_CTLR2_LAST_Msk                      (0x1U << I2C_CTLR2_LAST_Pos)
#define I2C_CTLR2_LAST                          I2C_CTLR2_LAST_Msk

/* I2C_OADDR1 */
#define I2C_OADDR1_ADD0_Pos                     0U
#define I2C_OADDR1_ADD0_Msk                     (0x1U << I2C_OADDR1_ADD0_Pos)
#define I2C_OADDR1_ADD0                         I2C_OADDR1_ADD0_Msk
#define I2C_OADDR1_ADD7_1_Pos                   1U
#define I2C_OADDR1_ADD7_1_Msk                   (0x7FU << I2C_OADDR1_ADD7_1_Pos)
#define I2C_OADDR1_ADD7_1                       I2C_OADDR1_ADD7_1_Msk
#define I2C_OADDR1_ADD9_8_Pos                   8U
#define I2C_OADDR1_ADD9_8_Msk                   (0x3U << I2C_OADDR1_ADD9_8_Pos)
#define I2C_OADDR1_ADD9_8                       I2C_OADDR1_ADD9_8_Msk
#define I2C_OADDR1_MUST1_Pos                    14U
#define I2C_OADDR1_MUST1_Msk                    (0x1U << I2C_OADDR1_MUST1_Pos)
#define I2C_OADDR1_MUST1                        I2C_OADDR1_MUST1_Msk
#define I2C_OADDR1_ADDMODE_Pos                  15U
#define I2C_OADDR1_ADDMODE_Msk                  (0x1U << I2C_OADDR1_ADDMODE_Pos)
#define I2C_OADDR1_ADDMODE                      I2C_OADDR1_ADDMODE_Msk

/* I2C_OADDR2 */
#define I2C_OADDR2_ENDUAL_Pos                   0U
#define I2C_OADDR2_ENDUAL_Msk                   (0x1U << I2C_OADDR2_ENDUAL_Pos)
#define I2C_OADDR2_ENDUAL                       I2C_OADDR2_ENDUAL_Msk
#define I2C_OADDR2_ADD2_Pos                     1U
#define I2C_OADDR2_ADD2_Msk                     (0x7FU << I2C_OADDR2_ADD2_Pos)
#define I2C_OADDR2_ADD2                         I2C_OADDR2_ADD2_Msk

/* I2C_DATAR */
#define I2C_DATAR_DATAR_Pos                     0U
#define I2C_DATAR_DATAR_Msk                     (0xFFU << I2C_DATAR_DATAR_Pos)
#define I2C_DATAR_DATAR                         I2C_DATAR_DATAR_Msk

/* I2C_STAR1 */
#define I2C_STAR1_SB_Pos                        0U
#define I2C_STAR1_SB_Msk                        (0x1U << I2C_STAR1_SB_Pos)
#define I2C_STAR1_SB                            I2C_STAR1_SB_Msk
#define I2C_STAR1_ADDR_Pos                      1U
#define I2C_STAR1_ADDR_Msk                      (0x1U << I2C_STAR1_ADDR_Pos)
#define I2C_STAR1_ADDR                          I2C_STAR1_ADDR_Msk
#define I2C_STAR1_BTF_Pos                       2U
#define I2C_STAR1_BTF_Msk                       (0x1U << I2C_STAR1_BTF_Pos)
#define I2C_STAR1_BTF                           I2C_STAR1_BTF_Msk
#define I2C_STAR1_ADD10_Pos                     3U
#define I2C_STAR1_ADD10_Msk                     (0x1U << I2C_STAR1_ADD10_Pos)
#define I2C_STAR1_ADD10                         I2C_STAR1_ADD10_Msk
#define I2C_STAR1_STOPF_Pos                     4U
#define I2C_STAR1_STOPF_Msk                     (0x1U << I2C_STAR1_STOPF_Pos)
#define I2C_STAR1_STOPF                         I2C_STAR1_STOPF_Msk
#define I2C_STAR1_RxNE_Pos                      6U
#define I2C_STAR1_RxNE_Msk                      (0x1U << I2C_STAR1_RxNE_Pos)
#define I2C_STAR1_RxNE                          I2C_STAR1_RxNE_Msk
#define I2C_STAR1_TxE_Pos                       7U
#define I2C_STAR1_TxE_Msk                       (0x1U << I2C_STAR1_TxE_Pos)
#define I2C_STAR1_TxE                           I2C_STAR1_TxE_Msk
#define I2C_STAR1_BERR_Pos                      8U
#define I2C_STAR1_BERR_Msk                      (0x1U << I2C_STAR1_BERR_Pos)
#define I2C_STAR1_BERR                          I2C_STAR1_BERR_Msk
#define I2C_STAR1_ARLO_Pos                      9U
#define I2C_STAR1_ARLO_Msk                      (0x1U << I2C_STAR1_ARLO_Pos)
#define I2C_STAR1_ARLO                          I2C_STAR1_ARLO_Msk
#define I2C_STAR1_AF_Pos                        10U
#define I2C_STAR1_AF_Msk                        (0x1U << I2C_STAR1_AF_Pos)
#define I2C_STAR1_AF                            I2C_STAR1_AF_Msk
#define I2C_STAR1_OVR_Pos                       11U
#define I2C_STAR1_OVR_Msk                       (0x1U << I2C_STAR1_OVR_Pos)
#define I2C_STAR1_OVR                           I2C_STAR1_OVR_Msk
#define I2C_STAR1_PECERR_Pos                    12U
#define I2C_STAR1_PECERR_Msk                    (0x1U << I2C_STAR1_PECERR_Pos)
#define I2C_STAR1_PECERR                        I2C_STAR1_PECERR_Msk

/* I2C_STAR2 */
#define I2C_STAR2_MSL_Pos                       0U
#define I2C_STAR2_MSL_Msk                       (0x1U << I2C_STAR2_MSL_Pos)
#define I2C_STAR2_MSL                           I2C_STAR2_MSL_Msk
#define I2C_STAR2_BUSY_Pos                      1U
#define I2C_STAR2_BUSY_Msk                      (0x1U << I2C_STAR2_BUSY_Pos)
#define I2C_STAR2_BUSY                          I2C_STAR2_BUSY_Msk
#define I2C_STAR2_TRA_Pos                       2U
#define I2C_STAR2_TRA_Msk                       (0x1U << I2C_STAR2_TRA_Pos)
#define I2C_STAR2_TRA                           I2C_STAR2_TRA_Msk
#define I2C_STAR2_GENCALL_Pos                   4U
#define I2C_STAR2_GENCALL_Msk                   (0x1U << I2C_STAR2_GENCALL_Pos)
#define I2C_STAR2_GENCALL                       I2C_STAR2_GENCALL_Msk
#define I2C_STAR2_SMBDEFAULT_Pos                5U
#define I2C_STAR2_SMBDEFAULT_Msk                (0x1U << I2C_STAR2_SMBDEFAULT_Pos)
#define I2C_STAR2_SMBDEFAULT                    I2C_STAR2_SMBDEFAULT_Msk
#define I2C_STAR2_SMBHOST_Pos                   6U
#define I2C_STAR2_SMBHOST_Msk                   (0x1U << I2C_STAR2_SMBHOST_Pos)
#define I2C_STAR2_SMBHOST                       I2C_STAR2_SMBHOST_Msk
#define I2C_STAR2_DUALF_Pos                     7U
#define I2C_STAR2_DUALF_Msk                     (0x1U << I2C_STAR2_DUALF_Pos)
#define I2C_STAR2_DUALF                         I2C_STAR2_DUALF_Msk
#define I2C_STAR2_PEC_Pos                       8U
#define I2C_STAR2_PEC_Msk                       (0xFFU << I2C_STAR2_PEC_Pos)
#define I2C_STAR2_PEC                           I2C_STAR2_PEC_Msk

/* I2C_CKCFGR */
#define I2C_CKCFGR_CCR_Pos                      0U
#define I2C_CKCFGR_CCR_Msk                      (0xFFFU << I2C_CKCFGR_CCR_Pos)
#define I2C_CKCFGR_CCR                          I2C_CKCFGR_CCR_Msk
#define I2C_CKCFGR_DUTY_Pos                     14U
#define I2C_CKCFGR_DUTY_Msk                     (0x1U << I2C_CKCFGR_DUTY_Pos)
#define I2C_CKCFGR_DUTY                         I2C_CKCFGR_DUTY_Msk
#define I2C_CKCFGR_F_S_Pos                      15U
#define I2C_CKCFGR_F_S_Msk                      (0x1U << I2C_CKCFGR_F_S_Pos)
#define I2C_CKCFGR_F_S                          I2C_CKCFGR_F_S_Msk

/*===========================================================================*/
/* IWDG (v00x) fields.                                                       */
/*===========================================================================*/

/* IWDG_CTLR */
#define IWDG_CTLR_KEY_Pos                       0U
#define IWDG_CTLR_KEY_Msk                       (0xFFFFU << IWDG_CTLR_KEY_Pos)
#define IWDG_CTLR_KEY                           IWDG_CTLR_KEY_Msk

/* IWDG_PSCR */
#define IWDG_PSCR_PR_Pos                        0U
#define IWDG_PSCR_PR_Msk                        (0x7U << IWDG_PSCR_PR_Pos)
#define IWDG_PSCR_PR                            IWDG_PSCR_PR_Msk

/* IWDG_RLDR */
#define IWDG_RLDR_RL_Pos                        0U
#define IWDG_RLDR_RL_Msk                        (0xFFFU << IWDG_RLDR_RL_Pos)
#define IWDG_RLDR_RL                            IWDG_RLDR_RL_Msk

/* IWDG_STATR */
#define IWDG_STATR_PVU_Pos                      0U
#define IWDG_STATR_PVU_Msk                      (0x1U << IWDG_STATR_PVU_Pos)
#define IWDG_STATR_PVU                          IWDG_STATR_PVU_Msk
#define IWDG_STATR_RVU_Pos                      1U
#define IWDG_STATR_RVU_Msk                      (0x1U << IWDG_STATR_RVU_Pos)
#define IWDG_STATR_RVU                          IWDG_STATR_RVU_Msk

/*===========================================================================*/
/* OPA (x0) fields.                                                          */
/*===========================================================================*/

/* OPA_CFGR1 */
#define OPA_CFGR1_POLL_EN1_Pos                  0U
#define OPA_CFGR1_POLL_EN1_Msk                  (0x1U << OPA_CFGR1_POLL_EN1_Pos)
#define OPA_CFGR1_POLL_EN1                      OPA_CFGR1_POLL_EN1_Msk
#define OPA_CFGR1_POLL_EN2_Pos                  1U
#define OPA_CFGR1_POLL_EN2_Msk                  (0x1U << OPA_CFGR1_POLL_EN2_Pos)
#define OPA_CFGR1_POLL_EN2                      OPA_CFGR1_POLL_EN2_Msk
#define OPA_CFGR1_BKIN_EN1_Pos                  2U
#define OPA_CFGR1_BKIN_EN1_Msk                  (0x1U << OPA_CFGR1_BKIN_EN1_Pos)
#define OPA_CFGR1_BKIN_EN1                      OPA_CFGR1_BKIN_EN1_Msk
#define OPA_CFGR1_BKIN_EN2_Pos                  3U
#define OPA_CFGR1_BKIN_EN2_Msk                  (0x1U << OPA_CFGR1_BKIN_EN2_Pos)
#define OPA_CFGR1_BKIN_EN2                      OPA_CFGR1_BKIN_EN2_Msk
#define OPA_CFGR1_RST_EN1_Pos                   4U
#define OPA_CFGR1_RST_EN1_Msk                   (0x1U << OPA_CFGR1_RST_EN1_Pos)
#define OPA_CFGR1_RST_EN1                       OPA_CFGR1_RST_EN1_Msk
#define OPA_CFGR1_RST_EN2_Pos                   5U
#define OPA_CFGR1_RST_EN2_Msk                   (0x1U << OPA_CFGR1_RST_EN2_Pos)
#define OPA_CFGR1_RST_EN2                       OPA_CFGR1_RST_EN2_Msk
#define OPA_CFGR1_BKIN_SEL_Pos                  6U
#define OPA_CFGR1_BKIN_SEL_Msk                  (0x1U << OPA_CFGR1_BKIN_SEL_Pos)
#define OPA_CFGR1_BKIN_SEL                      OPA_CFGR1_BKIN_SEL_Msk
#define OPA_CFGR1_POLL_LOCK_Pos                 7U
#define OPA_CFGR1_POLL_LOCK_Msk                 (0x1U << OPA_CFGR1_POLL_LOCK_Pos)
#define OPA_CFGR1_POLL_LOCK                     OPA_CFGR1_POLL_LOCK_Msk
#define OPA_CFGR1_IE_OUT1_Pos                   8U
#define OPA_CFGR1_IE_OUT1_Msk                   (0x1U << OPA_CFGR1_IE_OUT1_Pos)
#define OPA_CFGR1_IE_OUT1                       OPA_CFGR1_IE_OUT1_Msk
#define OPA_CFGR1_IE_OUT2_Pos                   9U
#define OPA_CFGR1_IE_OUT2_Msk                   (0x1U << OPA_CFGR1_IE_OUT2_Pos)
#define OPA_CFGR1_IE_OUT2                       OPA_CFGR1_IE_OUT2_Msk
#define OPA_CFGR1_IE_CNT_Pos                    10U
#define OPA_CFGR1_IE_CNT_Msk                    (0x1U << OPA_CFGR1_IE_CNT_Pos)
#define OPA_CFGR1_IE_CNT                        OPA_CFGR1_IE_CNT_Msk
#define OPA_CFGR1_NMI_EN_Pos                    11U
#define OPA_CFGR1_NMI_EN_Msk                    (0x1U << OPA_CFGR1_NMI_EN_Pos)
#define OPA_CFGR1_NMI_EN                        OPA_CFGR1_NMI_EN_Msk
#define OPA_CFGR1_IF_OUT1_Pos                   12U
#define OPA_CFGR1_IF_OUT1_Msk                   (0x1U << OPA_CFGR1_IF_OUT1_Pos)
#define OPA_CFGR1_IF_OUT1                       OPA_CFGR1_IF_OUT1_Msk
#define OPA_CFGR1_IF_OUT2_Pos                   13U
#define OPA_CFGR1_IF_OUT2_Msk                   (0x1U << OPA_CFGR1_IF_OUT2_Pos)
#define OPA_CFGR1_IF_OUT2                       OPA_CFGR1_IF_OUT2_Msk
#define OPA_CFGR1_IF_CNT_Pos                    14U
#define OPA_CFGR1_IF_CNT_Msk                    (0x1U << OPA_CFGR1_IF_CNT_Pos)
#define OPA_CFGR1_IF_CNT                        OPA_CFGR1_IF_CNT_Msk

/* OPA_CFGR2 */
#define OPA_CFGR2_POLL_VLU_Pos                  0U
#define OPA_CFGR2_POLL_VLU_Msk                  (0x1FFU << OPA_CFGR2_POLL_VLU_Pos)
#define OPA_CFGR2_POLL_VLU                      OPA_CFGR2_POLL_VLU_Msk
#define OPA_CFGR2_POLL1_NUM_Pos                 9U
#define OPA_CFGR2_POLL1_NUM_Msk                 (0x3U << OPA_CFGR2_POLL1_NUM_Pos)
#define OPA_CFGR2_POLL1_NUM                     OPA_CFGR2_POLL1_NUM_Msk
#define OPA_CFGR2_POLL2_NUM_Pos                 11U
#define OPA_CFGR2_POLL2_NUM_Msk                 (0x3U << OPA_CFGR2_POLL2_NUM_Pos)
#define OPA_CFGR2_POLL2_NUM                     OPA_CFGR2_POLL2_NUM_Msk

/* OPA_CTLR1 */
#define OPA_CTLR1_EN1_Pos                       0U
#define OPA_CTLR1_EN1_Msk                       (0x1U << OPA_CTLR1_EN1_Pos)
#define OPA_CTLR1_EN1                           OPA_CTLR1_EN1_Msk
#define OPA_CTLR1_MODE1_Pos                     1U
#define OPA_CTLR1_MODE1_Msk                     (0x1U << OPA_CTLR1_MODE1_Pos)
#define OPA_CTLR1_MODE1                         OPA_CTLR1_MODE1_Msk
#define OPA_CTLR1_PSEL1_Pos                     3U
#define OPA_CTLR1_PSEL1_Msk                     (0x3U << OPA_CTLR1_PSEL1_Pos)
#define OPA_CTLR1_PSEL1                         OPA_CTLR1_PSEL1_Msk
#define OPA_CTLR1_FB_EN1_Pos                    5U
#define OPA_CTLR1_FB_EN1_Msk                    (0x1U << OPA_CTLR1_FB_EN1_Pos)
#define OPA_CTLR1_FB_EN1                        OPA_CTLR1_FB_EN1_Msk
#define OPA_CTLR1_NSEL1_Pos                     6U
#define OPA_CTLR1_NSEL1_Msk                     (0x7U << OPA_CTLR1_NSEL1_Pos)
#define OPA_CTLR1_NSEL1                         OPA_CTLR1_NSEL1_Msk
#define OPA_CTLR1_EN2_Pos                       16U
#define OPA_CTLR1_EN2_Msk                       (0x1U << OPA_CTLR1_EN2_Pos)
#define OPA_CTLR1_EN2                           OPA_CTLR1_EN2_Msk
#define OPA_CTLR1_MODE2_Pos                     17U
#define OPA_CTLR1_MODE2_Msk                     (0x1U << OPA_CTLR1_MODE2_Pos)
#define OPA_CTLR1_MODE2                         OPA_CTLR1_MODE2_Msk
#define OPA_CTLR1_PSEL2_Pos                     19U
#define OPA_CTLR1_PSEL2_Msk                     (0x3U << OPA_CTLR1_PSEL2_Pos)
#define OPA_CTLR1_PSEL2                         OPA_CTLR1_PSEL2_Msk
#define OPA_CTLR1_FB_EN2_Pos                    21U
#define OPA_CTLR1_FB_EN2_Msk                    (0x1U << OPA_CTLR1_FB_EN2_Pos)
#define OPA_CTLR1_FB_EN2                        OPA_CTLR1_FB_EN2_Msk
#define OPA_CTLR1_NSEL2_Pos                     22U
#define OPA_CTLR1_NSEL2_Msk                     (0x7U << OPA_CTLR1_NSEL2_Pos)
#define OPA_CTLR1_NSEL2                         OPA_CTLR1_NSEL2_Msk
#define OPA_CTLR1_OPA_LOCK_Pos                  31U
#define OPA_CTLR1_OPA_LOCK_Msk                  (0x1U << OPA_CTLR1_OPA_LOCK_Pos)
#define OPA_CTLR1_OPA_LOCK                      OPA_CTLR1_OPA_LOCK_Msk

/* OPA_CTLR2 */
#define OPA_CTLR2_EN1_Pos                       0U
#define OPA_CTLR2_EN1_Msk                       (0x1U << OPA_CTLR2_EN1_Pos)
#define OPA_CTLR2_EN1                           OPA_CTLR2_EN1_Msk
#define OPA_CTLR2_MODE1_Pos                     1U
#define OPA_CTLR2_MODE1_Msk                     (0x1U << OPA_CTLR2_MODE1_Pos)
#define OPA_CTLR2_MODE1                         OPA_CTLR2_MODE1_Msk
#define OPA_CTLR2_NSEL1_Pos                     2U
#define OPA_CTLR2_NSEL1_Msk                     (0x1U << OPA_CTLR2_NSEL1_Pos)
#define OPA_CTLR2_NSEL1                         OPA_CTLR2_NSEL1_Msk
#define OPA_CTLR2_PSEL1_Pos                     3U
#define OPA_CTLR2_PSEL1_Msk                     (0x1U << OPA_CTLR2_PSEL1_Pos)
#define OPA_CTLR2_PSEL1                         OPA_CTLR2_PSEL1_Msk
#define OPA_CTLR2_HYEN1_Pos                     4U
#define OPA_CTLR2_HYEN1_Msk                     (0x1U << OPA_CTLR2_HYEN1_Pos)
#define OPA_CTLR2_HYEN1                         OPA_CTLR2_HYEN1_Msk
#define OPA_CTLR2_EN2_Pos                       5U
#define OPA_CTLR2_EN2_Msk                       (0x1U << OPA_CTLR2_EN2_Pos)
#define OPA_CTLR2_EN2                           OPA_CTLR2_EN2_Msk
#define OPA_CTLR2_MODE2_Pos                     6U
#define OPA_CTLR2_MODE2_Msk                     (0x1U << OPA_CTLR2_MODE2_Pos)
#define OPA_CTLR2_MODE2                         OPA_CTLR2_MODE2_Msk
#define OPA_CTLR2_NSEL2_Pos                     7U
#define OPA_CTLR2_NSEL2_Msk                     (0x1U << OPA_CTLR2_NSEL2_Pos)
#define OPA_CTLR2_NSEL2                         OPA_CTLR2_NSEL2_Msk
#define OPA_CTLR2_PSEL2_Pos                     8U
#define OPA_CTLR2_PSEL2_Msk                     (0x1U << OPA_CTLR2_PSEL2_Pos)
#define OPA_CTLR2_PSEL2                         OPA_CTLR2_PSEL2_Msk
#define OPA_CTLR2_HYEN2_Pos                     9U
#define OPA_CTLR2_HYEN2_Msk                     (0x1U << OPA_CTLR2_HYEN2_Pos)
#define OPA_CTLR2_HYEN2                         OPA_CTLR2_HYEN2_Msk
#define OPA_CTLR2_EN3_Pos                       10U
#define OPA_CTLR2_EN3_Msk                       (0x1U << OPA_CTLR2_EN3_Pos)
#define OPA_CTLR2_EN3                           OPA_CTLR2_EN3_Msk
#define OPA_CTLR2_MODE3_Pos                     11U
#define OPA_CTLR2_MODE3_Msk                     (0x1U << OPA_CTLR2_MODE3_Pos)
#define OPA_CTLR2_MODE3                         OPA_CTLR2_MODE3_Msk
#define OPA_CTLR2_NSEL3_Pos                     12U
#define OPA_CTLR2_NSEL3_Msk                     (0x1U << OPA_CTLR2_NSEL3_Pos)
#define OPA_CTLR2_NSEL3                         OPA_CTLR2_NSEL3_Msk
#define OPA_CTLR2_PSEL3_Pos                     13U
#define OPA_CTLR2_PSEL3_Msk                     (0x1U << OPA_CTLR2_PSEL3_Pos)
#define OPA_CTLR2_PSEL3                         OPA_CTLR2_PSEL3_Msk
#define OPA_CTLR2_HYEN3_Pos                     14U
#define OPA_CTLR2_HYEN3_Msk                     (0x1U << OPA_CTLR2_HYEN3_Pos)
#define OPA_CTLR2_HYEN3                         OPA_CTLR2_HYEN3_Msk
#define OPA_CTLR2_CMP_LOCK_Pos                  31U
#define OPA_CTLR2_CMP_LOCK_Msk                  (0x1U << OPA_CTLR2_CMP_LOCK_Pos)
#define OPA_CTLR2_CMP_LOCK                      OPA_CTLR2_CMP_LOCK_Msk

/* OPA_OPA_KEY */
#define OPA_OPA_KEY_OPA_KEY_Pos                 0U
#define OPA_OPA_KEY_OPA_KEY_Msk                 (0xFFFFFFFFU << OPA_OPA_KEY_OPA_KEY_Pos)
#define OPA_OPA_KEY_OPA_KEY                     OPA_OPA_KEY_OPA_KEY_Msk

/* OPA_CMP_KEY */
#define OPA_CMP_KEY_CMP_KEY_Pos                 0U
#define OPA_CMP_KEY_CMP_KEY_Msk                 (0xFFFFFFFFU << OPA_CMP_KEY_CMP_KEY_Pos)
#define OPA_CMP_KEY_CMP_KEY                     OPA_CMP_KEY_CMP_KEY_Msk

/* OPA_POLL_KEY */
#define OPA_POLL_KEY_POLL_KEY_Pos               0U
#define OPA_POLL_KEY_POLL_KEY_Msk               (0xFFFFFFFFU << OPA_POLL_KEY_POLL_KEY_Pos)
#define OPA_POLL_KEY_POLL_KEY                   OPA_POLL_KEY_POLL_KEY_Msk

/*===========================================================================*/
/* PIOC (x0) fields.                                                         */
/*===========================================================================*/

/* PIOC_STATUS */
#define PIOC_STATUS_FLAG_C_Pos                  0U
#define PIOC_STATUS_FLAG_C_Msk                  (0x1U << PIOC_STATUS_FLAG_C_Pos)
#define PIOC_STATUS_FLAG_C                      PIOC_STATUS_FLAG_C_Msk
#define PIOC_STATUS_GP_BIT_X_Pos                1U
#define PIOC_STATUS_GP_BIT_X_Msk                (0x1U << PIOC_STATUS_GP_BIT_X_Pos)
#define PIOC_STATUS_GP_BIT_X                    PIOC_STATUS_GP_BIT_X_Msk
#define PIOC_STATUS_FLAG_Z_Pos                  2U
#define PIOC_STATUS_FLAG_Z_Msk                  (0x1U << PIOC_STATUS_FLAG_Z_Pos)
#define PIOC_STATUS_FLAG_Z                      PIOC_STATUS_FLAG_Z_Msk
#define PIOC_STATUS_GP_BIT_Y_Pos                3U
#define PIOC_STATUS_GP_BIT_Y_Msk                (0x1U << PIOC_STATUS_GP_BIT_Y_Pos)
#define PIOC_STATUS_GP_BIT_Y                    PIOC_STATUS_GP_BIT_Y_Msk
#define PIOC_STATUS_EN_TOUT_RST_Pos             4U
#define PIOC_STATUS_EN_TOUT_RST_Msk             (0x1U << PIOC_STATUS_EN_TOUT_RST_Pos)
#define PIOC_STATUS_EN_TOUT_RST                 PIOC_STATUS_EN_TOUT_RST_Msk
#define PIOC_STATUS_STACK_USED_Pos              5U
#define PIOC_STATUS_STACK_USED_Msk              (0x1U << PIOC_STATUS_STACK_USED_Pos)
#define PIOC_STATUS_STACK_USED                  PIOC_STATUS_STACK_USED_Msk

/* PIOC_TMR0_CTRL */
#define PIOC_TMR0_CTRL_TMR0_FREQ_Pos            0U
#define PIOC_TMR0_CTRL_TMR0_FREQ_Msk            (0x7U << PIOC_TMR0_CTRL_TMR0_FREQ_Pos)
#define PIOC_TMR0_CTRL_TMR0_FREQ                PIOC_TMR0_CTRL_TMR0_FREQ_Msk
#define PIOC_TMR0_CTRL_TMR0_MODE_Pos            3U
#define PIOC_TMR0_CTRL_TMR0_MODE_Msk            (0x1U << PIOC_TMR0_CTRL_TMR0_MODE_Pos)
#define PIOC_TMR0_CTRL_TMR0_MODE                PIOC_TMR0_CTRL_TMR0_MODE_Msk
#define PIOC_TMR0_CTRL_GP_BIT_X_Pos             4U
#define PIOC_TMR0_CTRL_GP_BIT_X_Msk             (0x1U << PIOC_TMR0_CTRL_GP_BIT_X_Pos)
#define PIOC_TMR0_CTRL_GP_BIT_X                 PIOC_TMR0_CTRL_GP_BIT_X_Msk
#define PIOC_TMR0_CTRL_GP_BIT_Y_Pos             5U
#define PIOC_TMR0_CTRL_GP_BIT_Y_Msk             (0x1U << PIOC_TMR0_CTRL_GP_BIT_Y_Pos)
#define PIOC_TMR0_CTRL_GP_BIT_Y                 PIOC_TMR0_CTRL_GP_BIT_Y_Msk
#define PIOC_TMR0_CTRL_EN_LEVEL0_Pos            6U
#define PIOC_TMR0_CTRL_EN_LEVEL0_Msk            (0x1U << PIOC_TMR0_CTRL_EN_LEVEL0_Pos)
#define PIOC_TMR0_CTRL_EN_LEVEL0                PIOC_TMR0_CTRL_EN_LEVEL0_Msk
#define PIOC_TMR0_CTRL_EN_LEVEL1_Pos            7U
#define PIOC_TMR0_CTRL_EN_LEVEL1_Msk            (0x1U << PIOC_TMR0_CTRL_EN_LEVEL1_Pos)
#define PIOC_TMR0_CTRL_EN_LEVEL1                PIOC_TMR0_CTRL_EN_LEVEL1_Msk

/* PIOC_BIT_CYCLE */
#define PIOC_BIT_CYCLE_BIT_CYCLE_Pos            0U
#define PIOC_BIT_CYCLE_BIT_CYCLE_Msk            (0x7FU << PIOC_BIT_CYCLE_BIT_CYCLE_Pos)
#define PIOC_BIT_CYCLE_BIT_CYCLE                PIOC_BIT_CYCLE_BIT_CYCLE_Msk
#define PIOC_BIT_CYCLE_BIT_TX_O0_Pos            7U
#define PIOC_BIT_CYCLE_BIT_TX_O0_Msk            (0x1U << PIOC_BIT_CYCLE_BIT_TX_O0_Pos)
#define PIOC_BIT_CYCLE_BIT_TX_O0                PIOC_BIT_CYCLE_BIT_TX_O0_Msk

/* PIOC_PORT_DIR */
#define PIOC_PORT_DIR_PORT_DIR0_Pos             0U
#define PIOC_PORT_DIR_PORT_DIR0_Msk             (0x1U << PIOC_PORT_DIR_PORT_DIR0_Pos)
#define PIOC_PORT_DIR_PORT_DIR0                 PIOC_PORT_DIR_PORT_DIR0_Msk
#define PIOC_PORT_DIR_PORT_DIR1_Pos             1U
#define PIOC_PORT_DIR_PORT_DIR1_Msk             (0x1U << PIOC_PORT_DIR_PORT_DIR1_Pos)
#define PIOC_PORT_DIR_PORT_DIR1                 PIOC_PORT_DIR_PORT_DIR1_Msk
#define PIOC_PORT_DIR_PORT_PU0_Pos              2U
#define PIOC_PORT_DIR_PORT_PU0_Msk              (0x1U << PIOC_PORT_DIR_PORT_PU0_Pos)
#define PIOC_PORT_DIR_PORT_PU0                  PIOC_PORT_DIR_PORT_PU0_Msk
#define PIOC_PORT_DIR_PORT_PU1_Pos              3U
#define PIOC_PORT_DIR_PORT_PU1_Msk              (0x1U << PIOC_PORT_DIR_PORT_PU1_Pos)
#define PIOC_PORT_DIR_PORT_PU1                  PIOC_PORT_DIR_PORT_PU1_Msk
#define PIOC_PORT_DIR_PORT_MOD0_Pos             4U
#define PIOC_PORT_DIR_PORT_MOD0_Msk             (0x1U << PIOC_PORT_DIR_PORT_MOD0_Pos)
#define PIOC_PORT_DIR_PORT_MOD0                 PIOC_PORT_DIR_PORT_MOD0_Msk
#define PIOC_PORT_DIR_PORT_MOD1_Pos             5U
#define PIOC_PORT_DIR_PORT_MOD1_Msk             (0x1U << PIOC_PORT_DIR_PORT_MOD1_Pos)
#define PIOC_PORT_DIR_PORT_MOD1                 PIOC_PORT_DIR_PORT_MOD1_Msk
#define PIOC_PORT_DIR_PORT_MOD2_Pos             6U
#define PIOC_PORT_DIR_PORT_MOD2_Msk             (0x1U << PIOC_PORT_DIR_PORT_MOD2_Pos)
#define PIOC_PORT_DIR_PORT_MOD2                 PIOC_PORT_DIR_PORT_MOD2_Msk
#define PIOC_PORT_DIR_PORT_MOD3_Pos             7U
#define PIOC_PORT_DIR_PORT_MOD3_Msk             (0x1U << PIOC_PORT_DIR_PORT_MOD3_Pos)
#define PIOC_PORT_DIR_PORT_MOD3                 PIOC_PORT_DIR_PORT_MOD3_Msk

/* PIOC_PORT_IO */
#define PIOC_PORT_IO_PORT_OUT0_Pos              0U
#define PIOC_PORT_IO_PORT_OUT0_Msk              (0x1U << PIOC_PORT_IO_PORT_OUT0_Pos)
#define PIOC_PORT_IO_PORT_OUT0                  PIOC_PORT_IO_PORT_OUT0_Msk
#define PIOC_PORT_IO_PORT_OUT1_Pos              1U
#define PIOC_PORT_IO_PORT_OUT1_Msk              (0x1U << PIOC_PORT_IO_PORT_OUT1_Pos)
#define PIOC_PORT_IO_PORT_OUT1                  PIOC_PORT_IO_PORT_OUT1_Msk
#define PIOC_PORT_IO_PORT_XOR0_Pos              2U
#define PIOC_PORT_IO_PORT_XOR0_Msk              (0x1U << PIOC_PORT_IO_PORT_XOR0_Pos)
#define PIOC_PORT_IO_PORT_XOR0                  PIOC_PORT_IO_PORT_XOR0_Msk
#define PIOC_PORT_IO_PORT_XOR1_Pos              3U
#define PIOC_PORT_IO_PORT_XOR1_Msk              (0x1U << PIOC_PORT_IO_PORT_XOR1_Pos)
#define PIOC_PORT_IO_PORT_XOR1                  PIOC_PORT_IO_PORT_XOR1_Msk
#define PIOC_PORT_IO_PORT_IN0_Pos               4U
#define PIOC_PORT_IO_PORT_IN0_Msk               (0x1U << PIOC_PORT_IO_PORT_IN0_Pos)
#define PIOC_PORT_IO_PORT_IN0                   PIOC_PORT_IO_PORT_IN0_Msk
#define PIOC_PORT_IO_PORT_IN1_Pos               5U
#define PIOC_PORT_IO_PORT_IN1_Msk               (0x1U << PIOC_PORT_IO_PORT_IN1_Pos)
#define PIOC_PORT_IO_PORT_IN1                   PIOC_PORT_IO_PORT_IN1_Msk
#define PIOC_PORT_IO_BIT_RX_I0_Pos              6U
#define PIOC_PORT_IO_BIT_RX_I0_Msk              (0x1U << PIOC_PORT_IO_BIT_RX_I0_Pos)
#define PIOC_PORT_IO_BIT_RX_I0                  PIOC_PORT_IO_BIT_RX_I0_Msk
#define PIOC_PORT_IO_PORT_IN_XOR_Pos            7U
#define PIOC_PORT_IO_PORT_IN_XOR_Msk            (0x1U << PIOC_PORT_IO_PORT_IN_XOR_Pos)
#define PIOC_PORT_IO_PORT_IN_XOR                PIOC_PORT_IO_PORT_IN_XOR_Msk

/* PIOC_BIT_CONFIG */
#define PIOC_BIT_CONFIG_BIT_CYC_CNT3_Pos        0U
#define PIOC_BIT_CONFIG_BIT_CYC_CNT3_Msk        (0x1U << PIOC_BIT_CONFIG_BIT_CYC_CNT3_Pos)
#define PIOC_BIT_CONFIG_BIT_CYC_CNT3            PIOC_BIT_CONFIG_BIT_CYC_CNT3_Msk
#define PIOC_BIT_CONFIG_BIT_CYC_CNT4_Pos        1U
#define PIOC_BIT_CONFIG_BIT_CYC_CNT4_Msk        (0x1U << PIOC_BIT_CONFIG_BIT_CYC_CNT4_Pos)
#define PIOC_BIT_CONFIG_BIT_CYC_CNT4            PIOC_BIT_CONFIG_BIT_CYC_CNT4_Msk
#define PIOC_BIT_CONFIG_BIT_CYC_CNT5_Pos        2U
#define PIOC_BIT_CONFIG_BIT_CYC_CNT5_Msk        (0x1U << PIOC_BIT_CONFIG_BIT_CYC_CNT5_Pos)
#define PIOC_BIT_CONFIG_BIT_CYC_CNT5            PIOC_BIT_CONFIG_BIT_CYC_CNT5_Msk
#define PIOC_BIT_CONFIG_BIT_CYC_CNT6_Pos        3U
#define PIOC_BIT_CONFIG_BIT_CYC_CNT6_Msk        (0x1U << PIOC_BIT_CONFIG_BIT_CYC_CNT6_Pos)
#define PIOC_BIT_CONFIG_BIT_CYC_CNT6            PIOC_BIT_CONFIG_BIT_CYC_CNT6_Msk
#define PIOC_BIT_CONFIG_BIT_CYC_TAIL_Pos        4U
#define PIOC_BIT_CONFIG_BIT_CYC_TAIL_Msk        (0x1U << PIOC_BIT_CONFIG_BIT_CYC_TAIL_Pos)
#define PIOC_BIT_CONFIG_BIT_CYC_TAIL            PIOC_BIT_CONFIG_BIT_CYC_TAIL_Msk
#define PIOC_BIT_CONFIG_PORT_IN_EDGE_Pos        5U
#define PIOC_BIT_CONFIG_PORT_IN_EDGE_Msk        (0x1U << PIOC_BIT_CONFIG_PORT_IN_EDGE_Pos)
#define PIOC_BIT_CONFIG_PORT_IN_EDGE            PIOC_BIT_CONFIG_PORT_IN_EDGE_Msk
#define PIOC_BIT_CONFIG_BIT_CODE_MOD_Pos        6U
#define PIOC_BIT_CONFIG_BIT_CODE_MOD_Msk        (0x1U << PIOC_BIT_CONFIG_BIT_CODE_MOD_Pos)
#define PIOC_BIT_CONFIG_BIT_CODE_MOD            PIOC_BIT_CONFIG_BIT_CODE_MOD_Msk
#define PIOC_BIT_CONFIG_BIT_TX_EN_Pos           7U
#define PIOC_BIT_CONFIG_BIT_TX_EN_Msk           (0x1U << PIOC_BIT_CONFIG_BIT_TX_EN_Pos)
#define PIOC_BIT_CONFIG_BIT_TX_EN               PIOC_BIT_CONFIG_BIT_TX_EN_Msk

/* PIOC_SYS_CFG */
#define PIOC_SYS_CFG_MST_CLK_GATE_Pos           0U
#define PIOC_SYS_CFG_MST_CLK_GATE_Msk           (0x1U << PIOC_SYS_CFG_MST_CLK_GATE_Pos)
#define PIOC_SYS_CFG_MST_CLK_GATE               PIOC_SYS_CFG_MST_CLK_GATE_Msk
#define PIOC_SYS_CFG_MST_RESET_Pos              1U
#define PIOC_SYS_CFG_MST_RESET_Msk              (0x1U << PIOC_SYS_CFG_MST_RESET_Pos)
#define PIOC_SYS_CFG_MST_RESET                  PIOC_SYS_CFG_MST_RESET_Msk
#define PIOC_SYS_CFG_MST_IO_EN0_Pos             2U
#define PIOC_SYS_CFG_MST_IO_EN0_Msk             (0x1U << PIOC_SYS_CFG_MST_IO_EN0_Pos)
#define PIOC_SYS_CFG_MST_IO_EN0                 PIOC_SYS_CFG_MST_IO_EN0_Msk
#define PIOC_SYS_CFG_MST_IO_EN1_Pos             3U
#define PIOC_SYS_CFG_MST_IO_EN1_Msk             (0x1U << PIOC_SYS_CFG_MST_IO_EN1_Pos)
#define PIOC_SYS_CFG_MST_IO_EN1                 PIOC_SYS_CFG_MST_IO_EN1_Msk
#define PIOC_SYS_CFG_MST_CFG_B4_Pos             4U
#define PIOC_SYS_CFG_MST_CFG_B4_Msk             (0x1U << PIOC_SYS_CFG_MST_CFG_B4_Pos)
#define PIOC_SYS_CFG_MST_CFG_B4                 PIOC_SYS_CFG_MST_CFG_B4_Msk
#define PIOC_SYS_CFG_DATA_MW_SR_Pos             5U
#define PIOC_SYS_CFG_DATA_MW_SR_Msk             (0x1U << PIOC_SYS_CFG_DATA_MW_SR_Pos)
#define PIOC_SYS_CFG_DATA_MW_SR                 PIOC_SYS_CFG_DATA_MW_SR_Msk
#define PIOC_SYS_CFG_DATA_SW_MR_Pos             6U
#define PIOC_SYS_CFG_DATA_SW_MR_Msk             (0x1U << PIOC_SYS_CFG_DATA_SW_MR_Pos)
#define PIOC_SYS_CFG_DATA_SW_MR                 PIOC_SYS_CFG_DATA_SW_MR_Msk
#define PIOC_SYS_CFG_INT_REQ_Pos                7U
#define PIOC_SYS_CFG_INT_REQ_Msk                (0x1U << PIOC_SYS_CFG_INT_REQ_Pos)
#define PIOC_SYS_CFG_INT_REQ                    PIOC_SYS_CFG_INT_REQ_Msk

/*===========================================================================*/
/* RCC (x0) fields.                                                          */
/*===========================================================================*/

/* RCC_CTLR */
#define RCC_CTLR_HSION_Pos                      0U
#define RCC_CTLR_HSION_Msk                      (0x1U << RCC_CTLR_HSION_Pos)
#define RCC_CTLR_HSION                          RCC_CTLR_HSION_Msk
#define RCC_CTLR_HSIRDY_Pos                     1U
#define RCC_CTLR_HSIRDY_Msk                     (0x1U << RCC_CTLR_HSIRDY_Pos)
#define RCC_CTLR_HSIRDY                         RCC_CTLR_HSIRDY_Msk
#define RCC_CTLR_HSITRIM_Pos                    3U
#define RCC_CTLR_HSITRIM_Msk                    (0x1FU << RCC_CTLR_HSITRIM_Pos)
#define RCC_CTLR_HSITRIM                        RCC_CTLR_HSITRIM_Msk
#define RCC_CTLR_HSICAL_Pos                     8U
#define RCC_CTLR_HSICAL_Msk                     (0xFFU << RCC_CTLR_HSICAL_Pos)
#define RCC_CTLR_HSICAL                         RCC_CTLR_HSICAL_Msk

/* RCC_CFGR0 */
#define RCC_CFGR0_HPRE_Pos                      4U
#define RCC_CFGR0_HPRE_Msk                      (0xFU << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE                          RCC_CFGR0_HPRE_Msk
#define RCC_CFGR0_HPRE_DIV1                     (0U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV2                     (1U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV3                     (2U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV4                     (3U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV5                     (4U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV6                     (5U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV7                     (6U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV8                     (7U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV2_ALT                 (8U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV4_ALT                 (9U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV8_ALT                 (10U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV16                    (11U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV32                    (12U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV64                    (13U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV128                   (14U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV256                   (15U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_MCO_Pos                       24U
#define RCC_CFGR0_MCO_Msk                       (0x7U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO                           RCC_CFGR0_MCO_Msk
#define RCC_CFGR0_MCO_NOCLK                     (0U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_SYSCLK                    (4U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_HSI                       (5U << RCC_CFGR0_MCO_Pos)

/* RCC_APB2PRSTR */
#define RCC_APB2PRSTR_AFIORST_Pos               0U
#define RCC_APB2PRSTR_AFIORST_Msk               (0x1U << RCC_APB2PRSTR_AFIORST_Pos)
#define RCC_APB2PRSTR_AFIORST                   RCC_APB2PRSTR_AFIORST_Msk
#define RCC_APB2PRSTR_IOPARST_Pos               2U
#define RCC_APB2PRSTR_IOPARST_Msk               (0x1U << RCC_APB2PRSTR_IOPARST_Pos)
#define RCC_APB2PRSTR_IOPARST                   RCC_APB2PRSTR_IOPARST_Msk
#define RCC_APB2PRSTR_IOPBRST_Pos               3U
#define RCC_APB2PRSTR_IOPBRST_Msk               (0x1U << RCC_APB2PRSTR_IOPBRST_Pos)
#define RCC_APB2PRSTR_IOPBRST                   RCC_APB2PRSTR_IOPBRST_Msk
#define RCC_APB2PRSTR_IOPCRST_Pos               4U
#define RCC_APB2PRSTR_IOPCRST_Msk               (0x1U << RCC_APB2PRSTR_IOPCRST_Pos)
#define RCC_APB2PRSTR_IOPCRST                   RCC_APB2PRSTR_IOPCRST_Msk
#define RCC_APB2PRSTR_ADC1RST_Pos               9U
#define RCC_APB2PRSTR_ADC1RST_Msk               (0x1U << RCC_APB2PRSTR_ADC1RST_Pos)
#define RCC_APB2PRSTR_ADC1RST                   RCC_APB2PRSTR_ADC1RST_Msk
#define RCC_APB2PRSTR_TIM1RST_Pos               11U
#define RCC_APB2PRSTR_TIM1RST_Msk               (0x1U << RCC_APB2PRSTR_TIM1RST_Pos)
#define RCC_APB2PRSTR_TIM1RST                   RCC_APB2PRSTR_TIM1RST_Msk
#define RCC_APB2PRSTR_SPI1RST_Pos               12U
#define RCC_APB2PRSTR_SPI1RST_Msk               (0x1U << RCC_APB2PRSTR_SPI1RST_Pos)
#define RCC_APB2PRSTR_SPI1RST                   RCC_APB2PRSTR_SPI1RST_Msk
#define RCC_APB2PRSTR_USART1RST_Pos             14U
#define RCC_APB2PRSTR_USART1RST_Msk             (0x1U << RCC_APB2PRSTR_USART1RST_Pos)
#define RCC_APB2PRSTR_USART1RST                 RCC_APB2PRSTR_USART1RST_Msk

/* RCC_APB1PRSTR */
#define RCC_APB1PRSTR_TIM2RST_Pos               0U
#define RCC_APB1PRSTR_TIM2RST_Msk               (0x1U << RCC_APB1PRSTR_TIM2RST_Pos)
#define RCC_APB1PRSTR_TIM2RST                   RCC_APB1PRSTR_TIM2RST_Msk
#define RCC_APB1PRSTR_TIM3RST_Pos               1U
#define RCC_APB1PRSTR_TIM3RST_Msk               (0x1U << RCC_APB1PRSTR_TIM3RST_Pos)
#define RCC_APB1PRSTR_TIM3RST                   RCC_APB1PRSTR_TIM3RST_Msk
#define RCC_APB1PRSTR_WWDGRST_Pos               11U
#define RCC_APB1PRSTR_WWDGRST_Msk               (0x1U << RCC_APB1PRSTR_WWDGRST_Pos)
#define RCC_APB1PRSTR_WWDGRST                   RCC_APB1PRSTR_WWDGRST_Msk
#define RCC_APB1PRSTR_USART2RST_Pos             17U
#define RCC_APB1PRSTR_USART2RST_Msk             (0x1U << RCC_APB1PRSTR_USART2RST_Pos)
#define RCC_APB1PRSTR_USART2RST                 RCC_APB1PRSTR_USART2RST_Msk
#define RCC_APB1PRSTR_USART3RST_Pos             18U
#define RCC_APB1PRSTR_USART3RST_Msk             (0x1U << RCC_APB1PRSTR_USART3RST_Pos)
#define RCC_APB1PRSTR_USART3RST                 RCC_APB1PRSTR_USART3RST_Msk
#define RCC_APB1PRSTR_USART4RST_Pos             19U
#define RCC_APB1PRSTR_USART4RST_Msk             (0x1U << RCC_APB1PRSTR_USART4RST_Pos)
#define RCC_APB1PRSTR_USART4RST                 RCC_APB1PRSTR_USART4RST_Msk
#define RCC_APB1PRSTR_I2C1RST_Pos               21U
#define RCC_APB1PRSTR_I2C1RST_Msk               (0x1U << RCC_APB1PRSTR_I2C1RST_Pos)
#define RCC_APB1PRSTR_I2C1RST                   RCC_APB1PRSTR_I2C1RST_Msk
#define RCC_APB1PRSTR_PWRRST_Pos                28U
#define RCC_APB1PRSTR_PWRRST_Msk                (0x1U << RCC_APB1PRSTR_PWRRST_Pos)
#define RCC_APB1PRSTR_PWRRST                    RCC_APB1PRSTR_PWRRST_Msk

/* RCC_AHBPCENR */
#define RCC_AHBPCENR_DMA1EN_Pos                 0U
#define RCC_AHBPCENR_DMA1EN_Msk                 (0x1U << RCC_AHBPCENR_DMA1EN_Pos)
#define RCC_AHBPCENR_DMA1EN                     RCC_AHBPCENR_DMA1EN_Msk
#define RCC_AHBPCENR_SRAMEN_Pos                 2U
#define RCC_AHBPCENR_SRAMEN_Msk                 (0x1U << RCC_AHBPCENR_SRAMEN_Pos)
#define RCC_AHBPCENR_SRAMEN                     RCC_AHBPCENR_SRAMEN_Msk
#define RCC_AHBPCENR_USBFSEN_Pos                12U
#define RCC_AHBPCENR_USBFSEN_Msk                (0x1U << RCC_AHBPCENR_USBFSEN_Pos)
#define RCC_AHBPCENR_USBFSEN                    RCC_AHBPCENR_USBFSEN_Msk
#define RCC_AHBPCENR_USBPD_Pos                  17U
#define RCC_AHBPCENR_USBPD_Msk                  (0x1U << RCC_AHBPCENR_USBPD_Pos)
#define RCC_AHBPCENR_USBPD                      RCC_AHBPCENR_USBPD_Msk

/* RCC_APB2PCENR */
#define RCC_APB2PCENR_AFIOEN_Pos                0U
#define RCC_APB2PCENR_AFIOEN_Msk                (0x1U << RCC_APB2PCENR_AFIOEN_Pos)
#define RCC_APB2PCENR_AFIOEN                    RCC_APB2PCENR_AFIOEN_Msk
#define RCC_APB2PCENR_IOPAEN_Pos                2U
#define RCC_APB2PCENR_IOPAEN_Msk                (0x1U << RCC_APB2PCENR_IOPAEN_Pos)
#define RCC_APB2PCENR_IOPAEN                    RCC_APB2PCENR_IOPAEN_Msk
#define RCC_APB2PCENR_IOPBEN_Pos                3U
#define RCC_APB2PCENR_IOPBEN_Msk                (0x1U << RCC_APB2PCENR_IOPBEN_Pos)
#define RCC_APB2PCENR_IOPBEN                    RCC_APB2PCENR_IOPBEN_Msk
#define RCC_APB2PCENR_IOPCEN_Pos                4U
#define RCC_APB2PCENR_IOPCEN_Msk                (0x1U << RCC_APB2PCENR_IOPCEN_Pos)
#define RCC_APB2PCENR_IOPCEN                    RCC_APB2PCENR_IOPCEN_Msk
#define RCC_APB2PCENR_ADC1EN_Pos                9U
#define RCC_APB2PCENR_ADC1EN_Msk                (0x1U << RCC_APB2PCENR_ADC1EN_Pos)
#define RCC_APB2PCENR_ADC1EN                    RCC_APB2PCENR_ADC1EN_Msk
#define RCC_APB2PCENR_TIM1EN_Pos                11U
#define RCC_APB2PCENR_TIM1EN_Msk                (0x1U << RCC_APB2PCENR_TIM1EN_Pos)
#define RCC_APB2PCENR_TIM1EN                    RCC_APB2PCENR_TIM1EN_Msk
#define RCC_APB2PCENR_SPI1EN_Pos                12U
#define RCC_APB2PCENR_SPI1EN_Msk                (0x1U << RCC_APB2PCENR_SPI1EN_Pos)
#define RCC_APB2PCENR_SPI1EN                    RCC_APB2PCENR_SPI1EN_Msk
#define RCC_APB2PCENR_USART1EN_Pos              14U
#define RCC_APB2PCENR_USART1EN_Msk              (0x1U << RCC_APB2PCENR_USART1EN_Pos)
#define RCC_APB2PCENR_USART1EN                  RCC_APB2PCENR_USART1EN_Msk

/* RCC_APB1PCENR */
#define RCC_APB1PCENR_TIM2EN_Pos                0U
#define RCC_APB1PCENR_TIM2EN_Msk                (0x1U << RCC_APB1PCENR_TIM2EN_Pos)
#define RCC_APB1PCENR_TIM2EN                    RCC_APB1PCENR_TIM2EN_Msk
#define RCC_APB1PCENR_TIM3EN_Pos                1U
#define RCC_APB1PCENR_TIM3EN_Msk                (0x1U << RCC_APB1PCENR_TIM3EN_Pos)
#define RCC_APB1PCENR_TIM3EN                    RCC_APB1PCENR_TIM3EN_Msk
#define RCC_APB1PCENR_WWDGEN_Pos                11U
#define RCC_APB1PCENR_WWDGEN_Msk                (0x1U << RCC_APB1PCENR_WWDGEN_Pos)
#define RCC_APB1PCENR_WWDGEN                    RCC_APB1PCENR_WWDGEN_Msk
#define RCC_APB1PCENR_USART2EN_Pos              17U
#define RCC_APB1PCENR_USART2EN_Msk              (0x1U << RCC_APB1PCENR_USART2EN_Pos)
#define RCC_APB1PCENR_USART2EN                  RCC_APB1PCENR_USART2EN_Msk
#define RCC_APB1PCENR_USART3EN_Pos              18U
#define RCC_APB1PCENR_USART3EN_Msk              (0x1U << RCC_APB1PCENR_USART3EN_Pos)
#define RCC_APB1PCENR_USART3EN                  RCC_APB1PCENR_USART3EN_Msk
#define RCC_APB1PCENR_USART4EN_Pos              19U
#define RCC_APB1PCENR_USART4EN_Msk              (0x1U << RCC_APB1PCENR_USART4EN_Pos)
#define RCC_APB1PCENR_USART4EN                  RCC_APB1PCENR_USART4EN_Msk
#define RCC_APB1PCENR_I2C1EN_Pos                21U
#define RCC_APB1PCENR_I2C1EN_Msk                (0x1U << RCC_APB1PCENR_I2C1EN_Pos)
#define RCC_APB1PCENR_I2C1EN                    RCC_APB1PCENR_I2C1EN_Msk
#define RCC_APB1PCENR_PWREN_Pos                 28U
#define RCC_APB1PCENR_PWREN_Msk                 (0x1U << RCC_APB1PCENR_PWREN_Pos)
#define RCC_APB1PCENR_PWREN                     RCC_APB1PCENR_PWREN_Msk

/* RCC_RSTSCKR */
#define RCC_RSTSCKR_RMVF_Pos                    24U
#define RCC_RSTSCKR_RMVF_Msk                    (0x1U << RCC_RSTSCKR_RMVF_Pos)
#define RCC_RSTSCKR_RMVF                        RCC_RSTSCKR_RMVF_Msk
#define RCC_RSTSCKR_OPARSTF_Pos                 25U
#define RCC_RSTSCKR_OPARSTF_Msk                 (0x1U << RCC_RSTSCKR_OPARSTF_Pos)
#define RCC_RSTSCKR_OPARSTF                     RCC_RSTSCKR_OPARSTF_Msk
#define RCC_RSTSCKR_PINRSTF_Pos                 26U
#define RCC_RSTSCKR_PINRSTF_Msk                 (0x1U << RCC_RSTSCKR_PINRSTF_Pos)
#define RCC_RSTSCKR_PINRSTF                     RCC_RSTSCKR_PINRSTF_Msk
#define RCC_RSTSCKR_PORRSTF_Pos                 27U
#define RCC_RSTSCKR_PORRSTF_Msk                 (0x1U << RCC_RSTSCKR_PORRSTF_Pos)
#define RCC_RSTSCKR_PORRSTF                     RCC_RSTSCKR_PORRSTF_Msk
#define RCC_RSTSCKR_SFTRSTF_Pos                 28U
#define RCC_RSTSCKR_SFTRSTF_Msk                 (0x1U << RCC_RSTSCKR_SFTRSTF_Pos)
#define RCC_RSTSCKR_SFTRSTF                     RCC_RSTSCKR_SFTRSTF_Msk
#define RCC_RSTSCKR_IWDGRSTF_Pos                29U
#define RCC_RSTSCKR_IWDGRSTF_Msk                (0x1U << RCC_RSTSCKR_IWDGRSTF_Pos)
#define RCC_RSTSCKR_IWDGRSTF                    RCC_RSTSCKR_IWDGRSTF_Msk
#define RCC_RSTSCKR_WWDGRSTF_Pos                30U
#define RCC_RSTSCKR_WWDGRSTF_Msk                (0x1U << RCC_RSTSCKR_WWDGRSTF_Pos)
#define RCC_RSTSCKR_WWDGRSTF                    RCC_RSTSCKR_WWDGRSTF_Msk
#define RCC_RSTSCKR_LPWRRSTF_Pos                31U
#define RCC_RSTSCKR_LPWRRSTF_Msk                (0x1U << RCC_RSTSCKR_LPWRRSTF_Pos)
#define RCC_RSTSCKR_LPWRRSTF                    RCC_RSTSCKR_LPWRRSTF_Msk

/* RCC_AHBRSTR */
#define RCC_AHBRSTR_USBFSRST_Pos                12U
#define RCC_AHBRSTR_USBFSRST_Msk                (0x1U << RCC_AHBRSTR_USBFSRST_Pos)
#define RCC_AHBRSTR_USBFSRST                    RCC_AHBRSTR_USBFSRST_Msk
#define RCC_AHBRSTR_PIOCRST_Pos                 13U
#define RCC_AHBRSTR_PIOCRST_Msk                 (0x1U << RCC_AHBRSTR_PIOCRST_Pos)
#define RCC_AHBRSTR_PIOCRST                     RCC_AHBRSTR_PIOCRST_Msk
#define RCC_AHBRSTR_USBPDRST_Pos                17U
#define RCC_AHBRSTR_USBPDRST_Msk                (0x1U << RCC_AHBRSTR_USBPDRST_Pos)
#define RCC_AHBRSTR_USBPDRST                    RCC_AHBRSTR_USBPDRST_Msk

/*===========================================================================*/
/* SPI (v0) fields.                                                          */
/*===========================================================================*/

/* SPI_CTLR1 */
#define SPI_CTLR1_CPHA_Pos                      0U
#define SPI_CTLR1_CPHA_Msk                      (0x1U << SPI_CTLR1_CPHA_Pos)
#define SPI_CTLR1_CPHA                          SPI_CTLR1_CPHA_Msk
#define SPI_CTLR1_CPOL_Pos                      1U
#define SPI_CTLR1_CPOL_Msk                      (0x1U << SPI_CTLR1_CPOL_Pos)
#define SPI_CTLR1_CPOL                          SPI_CTLR1_CPOL_Msk
#define SPI_CTLR1_MSTR_Pos                      2U
#define SPI_CTLR1_MSTR_Msk                      (0x1U << SPI_CTLR1_MSTR_Pos)
#define SPI_CTLR1_MSTR                          SPI_CTLR1_MSTR_Msk
#define SPI_CTLR1_BR_Pos                        3U
#define SPI_CTLR1_BR_Msk                        (0x7U << SPI_CTLR1_BR_Pos)
#define SPI_CTLR1_BR                            SPI_CTLR1_BR_Msk
#define SPI_CTLR1_BR_DIV_2                      (0U << SPI_CTLR1_BR_Pos)
#define SPI_CTLR1_BR_DIV_4                      (1U << SPI_CTLR1_BR_Pos)
#define SPI_CTLR1_BR_DIV_8                      (2U << SPI_CTLR1_BR_Pos)
#define SPI_CTLR1_BR_DIV_16                     (3U << SPI_CTLR1_BR_Pos)
#define SPI_CTLR1_BR_DIV_32                     (4U << SPI_CTLR1_BR_Pos)
#define SPI_CTLR1_BR_DIV_64                     (5U << SPI_CTLR1_BR_Pos)
#define SPI_CTLR1_BR_DIV_128                    (6U << SPI_CTLR1_BR_Pos)
#define SPI_CTLR1_BR_DIV_256                    (7U << SPI_CTLR1_BR_Pos)
#define SPI_CTLR1_SPE_Pos                       6U
#define SPI_CTLR1_SPE_Msk                       (0x1U << SPI_CTLR1_SPE_Pos)
#define SPI_CTLR1_SPE                           SPI_CTLR1_SPE_Msk
#define SPI_CTLR1_LSBFIRST_Pos                  7U
#define SPI_CTLR1_LSBFIRST_Msk                  (0x1U << SPI_CTLR1_LSBFIRST_Pos)
#define SPI_CTLR1_LSBFIRST                      SPI_CTLR1_LSBFIRST_Msk
#define SPI_CTLR1_SSI_Pos                       8U
#define SPI_CTLR1_SSI_Msk                       (0x1U << SPI_CTLR1_SSI_Pos)
#define SPI_CTLR1_SSI                           SPI_CTLR1_SSI_Msk
#define SPI_CTLR1_SSM_Pos                       9U
#define SPI_CTLR1_SSM_Msk                       (0x1U << SPI_CTLR1_SSM_Pos)
#define SPI_CTLR1_SSM                           SPI_CTLR1_SSM_Msk
#define SPI_CTLR1_RXONLY_Pos                    10U
#define SPI_CTLR1_RXONLY_Msk                    (0x1U << SPI_CTLR1_RXONLY_Pos)
#define SPI_CTLR1_RXONLY                        SPI_CTLR1_RXONLY_Msk
#define SPI_CTLR1_DFF_Pos                       11U
#define SPI_CTLR1_DFF_Msk                       (0x1U << SPI_CTLR1_DFF_Pos)
#define SPI_CTLR1_DFF                           SPI_CTLR1_DFF_Msk
#define SPI_CTLR1_CRCNEXT_Pos                   12U
#define SPI_CTLR1_CRCNEXT_Msk                   (0x1U << SPI_CTLR1_CRCNEXT_Pos)
#define SPI_CTLR1_CRCNEXT                       SPI_CTLR1_CRCNEXT_Msk
#define SPI_CTLR1_CRCEN_Pos                     13U
#define SPI_CTLR1_CRCEN_Msk                     (0x1U << SPI_CTLR1_CRCEN_Pos)
#define SPI_CTLR1_CRCEN                         SPI_CTLR1_CRCEN_Msk
#define SPI_CTLR1_BIDIOE_Pos                    14U
#define SPI_CTLR1_BIDIOE_Msk                    (0x1U << SPI_CTLR1_BIDIOE_Pos)
#define SPI_CTLR1_BIDIOE                        SPI_CTLR1_BIDIOE_Msk
#define SPI_CTLR1_BIDIMODE_Pos                  15U
#define SPI_CTLR1_BIDIMODE_Msk                  (0x1U << SPI_CTLR1_BIDIMODE_Pos)
#define SPI_CTLR1_BIDIMODE                      SPI_CTLR1_BIDIMODE_Msk

/* SPI_CTLR2 */
#define SPI_CTLR2_RXDMAEN_Pos                   0U
#define SPI_CTLR2_RXDMAEN_Msk                   (0x1U << SPI_CTLR2_RXDMAEN_Pos)
#define SPI_CTLR2_RXDMAEN                       SPI_CTLR2_RXDMAEN_Msk
#define SPI_CTLR2_TXDMAEN_Pos                   1U
#define SPI_CTLR2_TXDMAEN_Msk                   (0x1U << SPI_CTLR2_TXDMAEN_Pos)
#define SPI_CTLR2_TXDMAEN                       SPI_CTLR2_TXDMAEN_Msk
#define SPI_CTLR2_SSOE_Pos                      2U
#define SPI_CTLR2_SSOE_Msk                      (0x1U << SPI_CTLR2_SSOE_Pos)
#define SPI_CTLR2_SSOE                          SPI_CTLR2_SSOE_Msk
#define SPI_CTLR2_ERRIE_Pos                     5U
#define SPI_CTLR2_ERRIE_Msk                     (0x1U << SPI_CTLR2_ERRIE_Pos)
#define SPI_CTLR2_ERRIE                         SPI_CTLR2_ERRIE_Msk
#define SPI_CTLR2_RXNEIE_Pos                    6U
#define SPI_CTLR2_RXNEIE_Msk                    (0x1U << SPI_CTLR2_RXNEIE_Pos)
#define SPI_CTLR2_RXNEIE                        SPI_CTLR2_RXNEIE_Msk
#define SPI_CTLR2_TXEIE_Pos                     7U
#define SPI_CTLR2_TXEIE_Msk                     (0x1U << SPI_CTLR2_TXEIE_Pos)
#define SPI_CTLR2_TXEIE                         SPI_CTLR2_TXEIE_Msk

/* SPI_STATR */
#define SPI_STATR_RXNE_Pos                      0U
#define SPI_STATR_RXNE_Msk                      (0x1U << SPI_STATR_RXNE_Pos)
#define SPI_STATR_RXNE                          SPI_STATR_RXNE_Msk
#define SPI_STATR_TXE_Pos                       1U
#define SPI_STATR_TXE_Msk                       (0x1U << SPI_STATR_TXE_Pos)
#define SPI_STATR_TXE                           SPI_STATR_TXE_Msk
#define SPI_STATR_CHSID_Pos                     2U
#define SPI_STATR_CHSID_Msk                     (0x1U << SPI_STATR_CHSID_Pos)
#define SPI_STATR_CHSID                         SPI_STATR_CHSID_Msk
#define SPI_STATR_UDR_Pos                       3U
#define SPI_STATR_UDR_Msk                       (0x1U << SPI_STATR_UDR_Pos)
#define SPI_STATR_UDR                           SPI_STATR_UDR_Msk
#define SPI_STATR_CRCERR_Pos                    4U
#define SPI_STATR_CRCERR_Msk                    (0x1U << SPI_STATR_CRCERR_Pos)
#define SPI_STATR_CRCERR                        SPI_STATR_CRCERR_Msk
#define SPI_STATR_MODF_Pos                      5U
#define SPI_STATR_MODF_Msk                      (0x1U << SPI_STATR_MODF_Pos)
#define SPI_STATR_MODF                          SPI_STATR_MODF_Msk
#define SPI_STATR_OVR_Pos                       6U
#define SPI_STATR_OVR_Msk                       (0x1U << SPI_STATR_OVR_Pos)
#define SPI_STATR_OVR                           SPI_STATR_OVR_Msk
#define SPI_STATR_BSY_Pos                       7U
#define SPI_STATR_BSY_Msk                       (0x1U << SPI_STATR_BSY_Pos)
#define SPI_STATR_BSY                           SPI_STATR_BSY_Msk

/* SPI_DATAR */
#define SPI_DATAR_DATAR_Pos                     0U
#define SPI_DATAR_DATAR_Msk                     (0xFFFFU << SPI_DATAR_DATAR_Pos)
#define SPI_DATAR_DATAR                         SPI_DATAR_DATAR_Msk

/* SPI_CRCR */
#define SPI_CRCR_CRCPOLY_Pos                    0U
#define SPI_CRCR_CRCPOLY_Msk                    (0xFFFFU << SPI_CRCR_CRCPOLY_Pos)
#define SPI_CRCR_CRCPOLY                        SPI_CRCR_CRCPOLY_Msk

/* SPI_RCRCR */
#define SPI_RCRCR_RXCRC_Pos                     0U
#define SPI_RCRCR_RXCRC_Msk                     (0xFFFFU << SPI_RCRCR_RXCRC_Pos)
#define SPI_RCRCR_RXCRC                         SPI_RCRCR_RXCRC_Msk

/* SPI_TCRCR */
#define SPI_TCRCR_TXCRC_Pos                     0U
#define SPI_TCRCR_TXCRC_Msk                     (0xFFFFU << SPI_TCRCR_TXCRC_Pos)
#define SPI_TCRCR_TXCRC                         SPI_TCRCR_TXCRC_Msk

/* SPI_HSCR */
#define SPI_HSCR_HSRXEN_Pos                     0U
#define SPI_HSCR_HSRXEN_Msk                     (0x1U << SPI_HSCR_HSRXEN_Pos)
#define SPI_HSCR_HSRXEN                         SPI_HSCR_HSRXEN_Msk

/*===========================================================================*/
/* TIMER (x0) fields.                                                        */
/*===========================================================================*/

/* BCTM_CTLR1 */
#define BCTM_CTLR1_CEN_Pos                      0U
#define BCTM_CTLR1_CEN_Msk                      (0x1U << BCTM_CTLR1_CEN_Pos)
#define BCTM_CTLR1_CEN                          BCTM_CTLR1_CEN_Msk
#define BCTM_CTLR1_UDIS_Pos                     1U
#define BCTM_CTLR1_UDIS_Msk                     (0x1U << BCTM_CTLR1_UDIS_Pos)
#define BCTM_CTLR1_UDIS                         BCTM_CTLR1_UDIS_Msk
#define BCTM_CTLR1_URS_Pos                      2U
#define BCTM_CTLR1_URS_Msk                      (0x1U << BCTM_CTLR1_URS_Pos)
#define BCTM_CTLR1_URS                          BCTM_CTLR1_URS_Msk
#define BCTM_CTLR1_URS_ANYEVENT                 (0U << BCTM_CTLR1_URS_Pos)
#define BCTM_CTLR1_URS_COUNTERONLY              (1U << BCTM_CTLR1_URS_Pos)
#define BCTM_CTLR1_OPM_Pos                      3U
#define BCTM_CTLR1_OPM_Msk                      (0x1U << BCTM_CTLR1_OPM_Pos)
#define BCTM_CTLR1_OPM                          BCTM_CTLR1_OPM_Msk
#define BCTM_CTLR1_ARPE_Pos                     7U
#define BCTM_CTLR1_ARPE_Msk                     (0x1U << BCTM_CTLR1_ARPE_Pos)
#define BCTM_CTLR1_ARPE                         BCTM_CTLR1_ARPE_Msk
#define BCTM_CTLR1_CKD_Pos                      8U
#define BCTM_CTLR1_CKD_Msk                      (0x3U << BCTM_CTLR1_CKD_Pos)
#define BCTM_CTLR1_CKD                          BCTM_CTLR1_CKD_Msk
#define BCTM_CTLR1_CKD_Div_1                    (0U << BCTM_CTLR1_CKD_Pos)
#define BCTM_CTLR1_CKD_Div_2                    (1U << BCTM_CTLR1_CKD_Pos)
#define BCTM_CTLR1_CKD_Div_4                    (2U << BCTM_CTLR1_CKD_Pos)
#define BCTM_CTLR1_CAPOV_Pos                    14U
#define BCTM_CTLR1_CAPOV_Msk                    (0x1U << BCTM_CTLR1_CAPOV_Pos)
#define BCTM_CTLR1_CAPOV                        BCTM_CTLR1_CAPOV_Msk
#define BCTM_CTLR1_CAPLVL_Pos                   15U
#define BCTM_CTLR1_CAPLVL_Msk                   (0x1U << BCTM_CTLR1_CAPLVL_Pos)
#define BCTM_CTLR1_CAPLVL                       BCTM_CTLR1_CAPLVL_Msk

/* BCTM_DMAINTENR */
#define BCTM_DMAINTENR_UIE_Pos                  0U
#define BCTM_DMAINTENR_UIE_Msk                  (0x1U << BCTM_DMAINTENR_UIE_Pos)
#define BCTM_DMAINTENR_UIE                      BCTM_DMAINTENR_UIE_Msk
#define BCTM_DMAINTENR_CCIE_Pos(n)              (1U + ((n) * 1U))
#define BCTM_DMAINTENR_CCIE_Msk(n)              (0x1U << BCTM_DMAINTENR_CCIE_Pos(n))
#define BCTM_DMAINTENR_TIE_Pos                  6U
#define BCTM_DMAINTENR_TIE_Msk                  (0x1U << BCTM_DMAINTENR_TIE_Pos)
#define BCTM_DMAINTENR_TIE                      BCTM_DMAINTENR_TIE_Msk

/* BCTM_INTFR */
#define BCTM_INTFR_UIF_Pos                      0U
#define BCTM_INTFR_UIF_Msk                      (0x1U << BCTM_INTFR_UIF_Pos)
#define BCTM_INTFR_UIF                          BCTM_INTFR_UIF_Msk
#define BCTM_INTFR_CCIF_Pos(n)                  (1U + ((n) * 1U))
#define BCTM_INTFR_CCIF_Msk(n)                  (0x1U << BCTM_INTFR_CCIF_Pos(n))
#define BCTM_INTFR_COMIF_Pos                    5U
#define BCTM_INTFR_COMIF_Msk                    (0x1U << BCTM_INTFR_COMIF_Pos)
#define BCTM_INTFR_COMIF                        BCTM_INTFR_COMIF_Msk
#define BCTM_INTFR_TIF_Pos                      6U
#define BCTM_INTFR_TIF_Msk                      (0x1U << BCTM_INTFR_TIF_Pos)
#define BCTM_INTFR_TIF                          BCTM_INTFR_TIF_Msk
#define BCTM_INTFR_BIF_Pos                      7U
#define BCTM_INTFR_BIF_Msk                      (0x1U << BCTM_INTFR_BIF_Pos)
#define BCTM_INTFR_BIF                          BCTM_INTFR_BIF_Msk
#define BCTM_INTFR_CCOF_Pos(n)                  (9U + ((n) * 1U))
#define BCTM_INTFR_CCOF_Msk(n)                  (0x1U << BCTM_INTFR_CCOF_Pos(n))

/* BCTM_SWEVGR */
#define BCTM_SWEVGR_UG_Pos                      0U
#define BCTM_SWEVGR_UG_Msk                      (0x1U << BCTM_SWEVGR_UG_Pos)
#define BCTM_SWEVGR_UG                          BCTM_SWEVGR_UG_Msk
#define BCTM_SWEVGR_CCG_Pos(n)                  (1U + ((n) * 1U))
#define BCTM_SWEVGR_CCG_Msk(n)                  (0x1U << BCTM_SWEVGR_CCG_Pos(n))
#define BCTM_SWEVGR_TG_Pos                      6U
#define BCTM_SWEVGR_TG_Msk                      (0x1U << BCTM_SWEVGR_TG_Pos)
#define BCTM_SWEVGR_TG                          BCTM_SWEVGR_TG_Msk

/* ADTM_CTLR1 */
#define ADTM_CTLR1_CEN_Pos                      0U
#define ADTM_CTLR1_CEN_Msk                      (0x1U << ADTM_CTLR1_CEN_Pos)
#define ADTM_CTLR1_CEN                          ADTM_CTLR1_CEN_Msk
#define ADTM_CTLR1_UDIS_Pos                     1U
#define ADTM_CTLR1_UDIS_Msk                     (0x1U << ADTM_CTLR1_UDIS_Pos)
#define ADTM_CTLR1_UDIS                         ADTM_CTLR1_UDIS_Msk
#define ADTM_CTLR1_URS_Pos                      2U
#define ADTM_CTLR1_URS_Msk                      (0x1U << ADTM_CTLR1_URS_Pos)
#define ADTM_CTLR1_URS                          ADTM_CTLR1_URS_Msk
#define ADTM_CTLR1_URS_ANYEVENT                 (0U << ADTM_CTLR1_URS_Pos)
#define ADTM_CTLR1_URS_COUNTERONLY              (1U << ADTM_CTLR1_URS_Pos)
#define ADTM_CTLR1_OPM_Pos                      3U
#define ADTM_CTLR1_OPM_Msk                      (0x1U << ADTM_CTLR1_OPM_Pos)
#define ADTM_CTLR1_OPM                          ADTM_CTLR1_OPM_Msk
#define ADTM_CTLR1_DIR_Pos                      4U
#define ADTM_CTLR1_DIR_Msk                      (0x1U << ADTM_CTLR1_DIR_Pos)
#define ADTM_CTLR1_DIR                          ADTM_CTLR1_DIR_Msk
#define ADTM_CTLR1_DIR_Up                       (0U << ADTM_CTLR1_DIR_Pos)
#define ADTM_CTLR1_DIR_Down                     (1U << ADTM_CTLR1_DIR_Pos)
#define ADTM_CTLR1_CMS_Pos                      5U
#define ADTM_CTLR1_CMS_Msk                      (0x3U << ADTM_CTLR1_CMS_Pos)
#define ADTM_CTLR1_CMS                          ADTM_CTLR1_CMS_Msk
#define ADTM_CTLR1_CMS_EDGEALIGNED              (0U << ADTM_CTLR1_CMS_Pos)
#define ADTM_CTLR1_CMS_CENTERALIGNED1           (1U << ADTM_CTLR1_CMS_Pos)
#define ADTM_CTLR1_CMS_CENTERALIGNED2           (2U << ADTM_CTLR1_CMS_Pos)
#define ADTM_CTLR1_CMS_CENTERALIGNED3           (3U << ADTM_CTLR1_CMS_Pos)
#define ADTM_CTLR1_ARPE_Pos                     7U
#define ADTM_CTLR1_ARPE_Msk                     (0x1U << ADTM_CTLR1_ARPE_Pos)
#define ADTM_CTLR1_ARPE                         ADTM_CTLR1_ARPE_Msk
#define ADTM_CTLR1_CKD_Pos                      8U
#define ADTM_CTLR1_CKD_Msk                      (0x3U << ADTM_CTLR1_CKD_Pos)
#define ADTM_CTLR1_CKD                          ADTM_CTLR1_CKD_Msk
#define ADTM_CTLR1_CKD_Div_1                    (0U << ADTM_CTLR1_CKD_Pos)
#define ADTM_CTLR1_CKD_Div_2                    (1U << ADTM_CTLR1_CKD_Pos)
#define ADTM_CTLR1_CKD_Div_4                    (2U << ADTM_CTLR1_CKD_Pos)
#define ADTM_CTLR1_CAPOV_Pos                    14U
#define ADTM_CTLR1_CAPOV_Msk                    (0x1U << ADTM_CTLR1_CAPOV_Pos)
#define ADTM_CTLR1_CAPOV                        ADTM_CTLR1_CAPOV_Msk
#define ADTM_CTLR1_CAPLVL_Pos                   15U
#define ADTM_CTLR1_CAPLVL_Msk                   (0x1U << ADTM_CTLR1_CAPLVL_Pos)
#define ADTM_CTLR1_CAPLVL                       ADTM_CTLR1_CAPLVL_Msk

/* ADTM_CTLR2 */
#define ADTM_CTLR2_CCPC_Pos                     0U
#define ADTM_CTLR2_CCPC_Msk                     (0x1U << ADTM_CTLR2_CCPC_Pos)
#define ADTM_CTLR2_CCPC                         ADTM_CTLR2_CCPC_Msk
#define ADTM_CTLR2_CCUS_Pos                     2U
#define ADTM_CTLR2_CCUS_Msk                     (0x1U << ADTM_CTLR2_CCUS_Pos)
#define ADTM_CTLR2_CCUS                         ADTM_CTLR2_CCUS_Msk
#define ADTM_CTLR2_CCDS_Pos                     3U
#define ADTM_CTLR2_CCDS_Msk                     (0x1U << ADTM_CTLR2_CCDS_Pos)
#define ADTM_CTLR2_CCDS                         ADTM_CTLR2_CCDS_Msk
#define ADTM_CTLR2_CCDS_ONCOMPARE               (0U << ADTM_CTLR2_CCDS_Pos)
#define ADTM_CTLR2_CCDS_ONUPDATE                (1U << ADTM_CTLR2_CCDS_Pos)
#define ADTM_CTLR2_MMS_Pos                      4U
#define ADTM_CTLR2_MMS_Msk                      (0x7U << ADTM_CTLR2_MMS_Pos)
#define ADTM_CTLR2_MMS                          ADTM_CTLR2_MMS_Msk
#define ADTM_CTLR2_TI1S_Pos                     7U
#define ADTM_CTLR2_TI1S_Msk                     (0x1U << ADTM_CTLR2_TI1S_Pos)
#define ADTM_CTLR2_TI1S                         ADTM_CTLR2_TI1S_Msk
#define ADTM_CTLR2_OIS_Pos(n)                   (8U + ((n) * 2U))
#define ADTM_CTLR2_OIS_Msk(n)                   (0x1U << ADTM_CTLR2_OIS_Pos(n))
#define ADTM_CTLR2_OISN_Pos(n)                  (9U + ((n) * 2U))
#define ADTM_CTLR2_OISN_Msk(n)                  (0x1U << ADTM_CTLR2_OISN_Pos(n))

/* ADTM_SMCFGR */
#define ADTM_SMCFGR_SMS_Pos                     0U
#define ADTM_SMCFGR_SMS_Msk                     (0x7U << ADTM_SMCFGR_SMS_Pos)
#define ADTM_SMCFGR_SMS                         ADTM_SMCFGR_SMS_Msk
#define ADTM_SMCFGR_TS_Pos                      4U
#define ADTM_SMCFGR_TS_Msk                      (0x7U << ADTM_SMCFGR_TS_Pos)
#define ADTM_SMCFGR_TS                          ADTM_SMCFGR_TS_Msk
#define ADTM_SMCFGR_MSM_Pos                     7U
#define ADTM_SMCFGR_MSM_Msk                     (0x1U << ADTM_SMCFGR_MSM_Pos)
#define ADTM_SMCFGR_MSM                         ADTM_SMCFGR_MSM_Msk
#define ADTM_SMCFGR_ETF_Pos                     8U
#define ADTM_SMCFGR_ETF_Msk                     (0xFU << ADTM_SMCFGR_ETF_Pos)
#define ADTM_SMCFGR_ETF                         ADTM_SMCFGR_ETF_Msk
#define ADTM_SMCFGR_ETPS_Pos                    12U
#define ADTM_SMCFGR_ETPS_Msk                    (0x3U << ADTM_SMCFGR_ETPS_Pos)
#define ADTM_SMCFGR_ETPS                        ADTM_SMCFGR_ETPS_Msk
#define ADTM_SMCFGR_ECE_Pos                     14U
#define ADTM_SMCFGR_ECE_Msk                     (0x1U << ADTM_SMCFGR_ECE_Pos)
#define ADTM_SMCFGR_ECE                         ADTM_SMCFGR_ECE_Msk
#define ADTM_SMCFGR_ETP_Pos                     15U
#define ADTM_SMCFGR_ETP_Msk                     (0x1U << ADTM_SMCFGR_ETP_Pos)
#define ADTM_SMCFGR_ETP                         ADTM_SMCFGR_ETP_Msk

/* ADTM_DMAINTENR */
#define ADTM_DMAINTENR_UIE_Pos                  0U
#define ADTM_DMAINTENR_UIE_Msk                  (0x1U << ADTM_DMAINTENR_UIE_Pos)
#define ADTM_DMAINTENR_UIE                      ADTM_DMAINTENR_UIE_Msk
#define ADTM_DMAINTENR_CCIE_Pos(n)              (1U + ((n) * 1U))
#define ADTM_DMAINTENR_CCIE_Msk(n)              (0x1U << ADTM_DMAINTENR_CCIE_Pos(n))
#define ADTM_DMAINTENR_COMIE_Pos                5U
#define ADTM_DMAINTENR_COMIE_Msk                (0x1U << ADTM_DMAINTENR_COMIE_Pos)
#define ADTM_DMAINTENR_COMIE                    ADTM_DMAINTENR_COMIE_Msk
#define ADTM_DMAINTENR_TIE_Pos                  6U
#define ADTM_DMAINTENR_TIE_Msk                  (0x1U << ADTM_DMAINTENR_TIE_Pos)
#define ADTM_DMAINTENR_TIE                      ADTM_DMAINTENR_TIE_Msk
#define ADTM_DMAINTENR_BIE_Pos                  7U
#define ADTM_DMAINTENR_BIE_Msk                  (0x1U << ADTM_DMAINTENR_BIE_Pos)
#define ADTM_DMAINTENR_BIE                      ADTM_DMAINTENR_BIE_Msk
#define ADTM_DMAINTENR_UDE_Pos                  8U
#define ADTM_DMAINTENR_UDE_Msk                  (0x1U << ADTM_DMAINTENR_UDE_Pos)
#define ADTM_DMAINTENR_UDE                      ADTM_DMAINTENR_UDE_Msk
#define ADTM_DMAINTENR_CCDE_Pos(n)              (9U + ((n) * 1U))
#define ADTM_DMAINTENR_CCDE_Msk(n)              (0x1U << ADTM_DMAINTENR_CCDE_Pos(n))
#define ADTM_DMAINTENR_COMDE_Pos                13U
#define ADTM_DMAINTENR_COMDE_Msk                (0x1U << ADTM_DMAINTENR_COMDE_Pos)
#define ADTM_DMAINTENR_COMDE                    ADTM_DMAINTENR_COMDE_Msk
#define ADTM_DMAINTENR_TDE_Pos                  14U
#define ADTM_DMAINTENR_TDE_Msk                  (0x1U << ADTM_DMAINTENR_TDE_Pos)
#define ADTM_DMAINTENR_TDE                      ADTM_DMAINTENR_TDE_Msk

/* ADTM_INTFR */
#define ADTM_INTFR_UIF_Pos                      0U
#define ADTM_INTFR_UIF_Msk                      (0x1U << ADTM_INTFR_UIF_Pos)
#define ADTM_INTFR_UIF                          ADTM_INTFR_UIF_Msk
#define ADTM_INTFR_CCIF_Pos(n)                  (1U + ((n) * 1U))
#define ADTM_INTFR_CCIF_Msk(n)                  (0x1U << ADTM_INTFR_CCIF_Pos(n))
#define ADTM_INTFR_COMIF_Pos                    5U
#define ADTM_INTFR_COMIF_Msk                    (0x1U << ADTM_INTFR_COMIF_Pos)
#define ADTM_INTFR_COMIF                        ADTM_INTFR_COMIF_Msk
#define ADTM_INTFR_TIF_Pos                      6U
#define ADTM_INTFR_TIF_Msk                      (0x1U << ADTM_INTFR_TIF_Pos)
#define ADTM_INTFR_TIF                          ADTM_INTFR_TIF_Msk
#define ADTM_INTFR_BIF_Pos                      7U
#define ADTM_INTFR_BIF_Msk                      (0x1U << ADTM_INTFR_BIF_Pos)
#define ADTM_INTFR_BIF                          ADTM_INTFR_BIF_Msk
#define ADTM_INTFR_CCOF_Pos(n)                  (9U + ((n) * 1U))
#define ADTM_INTFR_CCOF_Msk(n)                  (0x1U << ADTM_INTFR_CCOF_Pos(n))

/* ADTM_SWEVGR */
#define ADTM_SWEVGR_UG_Pos                      0U
#define ADTM_SWEVGR_UG_Msk                      (0x1U << ADTM_SWEVGR_UG_Pos)
#define ADTM_SWEVGR_UG                          ADTM_SWEVGR_UG_Msk
#define ADTM_SWEVGR_CCG_Pos(n)                  (1U + ((n) * 1U))
#define ADTM_SWEVGR_CCG_Msk(n)                  (0x1U << ADTM_SWEVGR_CCG_Pos(n))
#define ADTM_SWEVGR_COMG_Pos                    5U
#define ADTM_SWEVGR_COMG_Msk                    (0x1U << ADTM_SWEVGR_COMG_Pos)
#define ADTM_SWEVGR_COMG                        ADTM_SWEVGR_COMG_Msk
#define ADTM_SWEVGR_TG_Pos                      6U
#define ADTM_SWEVGR_TG_Msk                      (0x1U << ADTM_SWEVGR_TG_Pos)
#define ADTM_SWEVGR_TG                          ADTM_SWEVGR_TG_Msk
#define ADTM_SWEVGR_BG_Pos                      7U
#define ADTM_SWEVGR_BG_Msk                      (0x1U << ADTM_SWEVGR_BG_Pos)
#define ADTM_SWEVGR_BG                          ADTM_SWEVGR_BG_Msk

/* ADTM_CHCTLR_Input */
#define ADTM_CHCTLR_Input_CCS_Pos(n)            (0U + ((n) * 8U))
#define ADTM_CHCTLR_Input_CCS_Msk(n)            (0x3U << ADTM_CHCTLR_Input_CCS_Pos(n))
#define ADTM_CHCTLR_Input_ICPSC_Pos(n)          (2U + ((n) * 8U))
#define ADTM_CHCTLR_Input_ICPSC_Msk(n)          (0x3U << ADTM_CHCTLR_Input_ICPSC_Pos(n))
#define ADTM_CHCTLR_Input_ICF_Pos(n)            (4U + ((n) * 8U))
#define ADTM_CHCTLR_Input_ICF_Msk(n)            (0xFU << ADTM_CHCTLR_Input_ICF_Pos(n))

/* ADTM_CHCTLR_Output */
#define ADTM_CHCTLR_Output_CCS_Pos(n)           (0U + ((n) * 8U))
#define ADTM_CHCTLR_Output_CCS_Msk(n)           (0x3U << ADTM_CHCTLR_Output_CCS_Pos(n))
#define ADTM_CHCTLR_Output_IOCFE_Pos(n)         (2U + ((n) * 8U))
#define ADTM_CHCTLR_Output_IOCFE_Msk(n)         (0x1U << ADTM_CHCTLR_Output_IOCFE_Pos(n))
#define ADTM_CHCTLR_Output_OCPE_Pos(n)          (3U + ((n) * 8U))
#define ADTM_CHCTLR_Output_OCPE_Msk(n)          (0x1U << ADTM_CHCTLR_Output_OCPE_Pos(n))
#define ADTM_CHCTLR_Output_OCM_Pos(n)           (4U + ((n) * 8U))
#define ADTM_CHCTLR_Output_OCM_Msk(n)           (0x7U << ADTM_CHCTLR_Output_OCM_Pos(n))
#define ADTM_CHCTLR_Output_OCCE_Pos(n)          (7U + ((n) * 8U))
#define ADTM_CHCTLR_Output_OCCE_Msk(n)          (0x1U << ADTM_CHCTLR_Output_OCCE_Pos(n))

/* ADTM_CCER */
#define ADTM_CCER_CCE_Pos(n)                    (0U + ((n) * 4U))
#define ADTM_CCER_CCE_Msk(n)                    (0x1U << ADTM_CCER_CCE_Pos(n))
#define ADTM_CCER_CCP_Pos(n)                    (1U + ((n) * 4U))
#define ADTM_CCER_CCP_Msk(n)                    (0x1U << ADTM_CCER_CCP_Pos(n))
#define ADTM_CCER_CCNE_Pos(n)                   (2U + ((n) * 4U))
#define ADTM_CCER_CCNE_Msk(n)                   (0x1U << ADTM_CCER_CCNE_Pos(n))
#define ADTM_CCER_CCNP_Pos(n)                   (3U + ((n) * 4U))
#define ADTM_CCER_CCNP_Msk(n)                   (0x1U << ADTM_CCER_CCNP_Pos(n))

/* ADTM_RPTCR */
#define ADTM_RPTCR_RPTCR_Pos                    0U
#define ADTM_RPTCR_RPTCR_Msk                    (0xFFU << ADTM_RPTCR_RPTCR_Pos)
#define ADTM_RPTCR_RPTCR                        ADTM_RPTCR_RPTCR_Msk

/* ADTM_BDTR */
#define ADTM_BDTR_DTG_Pos                       0U
#define ADTM_BDTR_DTG_Msk                       (0xFFU << ADTM_BDTR_DTG_Pos)
#define ADTM_BDTR_DTG                           ADTM_BDTR_DTG_Msk
#define ADTM_BDTR_LOCK_Pos                      8U
#define ADTM_BDTR_LOCK_Msk                      (0x3U << ADTM_BDTR_LOCK_Pos)
#define ADTM_BDTR_LOCK                          ADTM_BDTR_LOCK_Msk
#define ADTM_BDTR_OSSI_Pos                      10U
#define ADTM_BDTR_OSSI_Msk                      (0x1U << ADTM_BDTR_OSSI_Pos)
#define ADTM_BDTR_OSSI                          ADTM_BDTR_OSSI_Msk
#define ADTM_BDTR_OSSR_Pos                      11U
#define ADTM_BDTR_OSSR_Msk                      (0x1U << ADTM_BDTR_OSSR_Pos)
#define ADTM_BDTR_OSSR                          ADTM_BDTR_OSSR_Msk
#define ADTM_BDTR_BKE_Pos                       12U
#define ADTM_BDTR_BKE_Msk                       (0x1U << ADTM_BDTR_BKE_Pos)
#define ADTM_BDTR_BKE                           ADTM_BDTR_BKE_Msk
#define ADTM_BDTR_BKP_Pos                       13U
#define ADTM_BDTR_BKP_Msk                       (0x1U << ADTM_BDTR_BKP_Pos)
#define ADTM_BDTR_BKP                           ADTM_BDTR_BKP_Msk
#define ADTM_BDTR_AOE_Pos                       14U
#define ADTM_BDTR_AOE_Msk                       (0x1U << ADTM_BDTR_AOE_Pos)
#define ADTM_BDTR_AOE                           ADTM_BDTR_AOE_Msk
#define ADTM_BDTR_MOE_Pos                       15U
#define ADTM_BDTR_MOE_Msk                       (0x1U << ADTM_BDTR_MOE_Pos)
#define ADTM_BDTR_MOE                           ADTM_BDTR_MOE_Msk

/* ADTM_DMACFGR */
#define ADTM_DMACFGR_DBA_Pos                    0U
#define ADTM_DMACFGR_DBA_Msk                    (0x1FU << ADTM_DMACFGR_DBA_Pos)
#define ADTM_DMACFGR_DBA                        ADTM_DMACFGR_DBA_Msk
#define ADTM_DMACFGR_DBL_Pos                    8U
#define ADTM_DMACFGR_DBL_Msk                    (0x1FU << ADTM_DMACFGR_DBL_Pos)
#define ADTM_DMACFGR_DBL                        ADTM_DMACFGR_DBL_Msk

/* ADTM_DMAADR */
#define ADTM_DMAADR_DMAADR_Pos                  0U
#define ADTM_DMAADR_DMAADR_Msk                  (0xFFFFU << ADTM_DMAADR_DMAADR_Pos)
#define ADTM_DMAADR_DMAADR                      ADTM_DMAADR_DMAADR_Msk

/* ADTM_SPEC */
#define ADTM_SPEC_PWM_EN_Pos                    0U
#define ADTM_SPEC_PWM_EN_Msk                    (0x3U << ADTM_SPEC_PWM_EN_Pos)
#define ADTM_SPEC_PWM_EN                        ADTM_SPEC_PWM_EN_Msk
#define ADTM_SPEC_PWM_OC_Pos(n)                 (4U + ((n) * 1U))
#define ADTM_SPEC_PWM_OC_Msk(n)                 (0x1U << ADTM_SPEC_PWM_OC_Pos(n))
#define ADTM_SPEC_TOGGLE_Pos                    15U
#define ADTM_SPEC_TOGGLE_Msk                    (0x1U << ADTM_SPEC_TOGGLE_Pos)
#define ADTM_SPEC_TOGGLE                        ADTM_SPEC_TOGGLE_Msk

/* GPTM_CTLR1 */
#define GPTM_CTLR1_CEN_Pos                      0U
#define GPTM_CTLR1_CEN_Msk                      (0x1U << GPTM_CTLR1_CEN_Pos)
#define GPTM_CTLR1_CEN                          GPTM_CTLR1_CEN_Msk
#define GPTM_CTLR1_UDIS_Pos                     1U
#define GPTM_CTLR1_UDIS_Msk                     (0x1U << GPTM_CTLR1_UDIS_Pos)
#define GPTM_CTLR1_UDIS                         GPTM_CTLR1_UDIS_Msk
#define GPTM_CTLR1_URS_Pos                      2U
#define GPTM_CTLR1_URS_Msk                      (0x1U << GPTM_CTLR1_URS_Pos)
#define GPTM_CTLR1_URS                          GPTM_CTLR1_URS_Msk
#define GPTM_CTLR1_URS_ANYEVENT                 (0U << GPTM_CTLR1_URS_Pos)
#define GPTM_CTLR1_URS_COUNTERONLY              (1U << GPTM_CTLR1_URS_Pos)
#define GPTM_CTLR1_OPM_Pos                      3U
#define GPTM_CTLR1_OPM_Msk                      (0x1U << GPTM_CTLR1_OPM_Pos)
#define GPTM_CTLR1_OPM                          GPTM_CTLR1_OPM_Msk
#define GPTM_CTLR1_ARPE_Pos                     7U
#define GPTM_CTLR1_ARPE_Msk                     (0x1U << GPTM_CTLR1_ARPE_Pos)
#define GPTM_CTLR1_ARPE                         GPTM_CTLR1_ARPE_Msk
#define GPTM_CTLR1_CKD_Pos                      8U
#define GPTM_CTLR1_CKD_Msk                      (0x3U << GPTM_CTLR1_CKD_Pos)
#define GPTM_CTLR1_CKD                          GPTM_CTLR1_CKD_Msk
#define GPTM_CTLR1_CKD_Div_1                    (0U << GPTM_CTLR1_CKD_Pos)
#define GPTM_CTLR1_CKD_Div_2                    (1U << GPTM_CTLR1_CKD_Pos)
#define GPTM_CTLR1_CKD_Div_4                    (2U << GPTM_CTLR1_CKD_Pos)
#define GPTM_CTLR1_CAPOV_Pos                    14U
#define GPTM_CTLR1_CAPOV_Msk                    (0x1U << GPTM_CTLR1_CAPOV_Pos)
#define GPTM_CTLR1_CAPOV                        GPTM_CTLR1_CAPOV_Msk
#define GPTM_CTLR1_CAPLVL_Pos                   15U
#define GPTM_CTLR1_CAPLVL_Msk                   (0x1U << GPTM_CTLR1_CAPLVL_Pos)
#define GPTM_CTLR1_CAPLVL                       GPTM_CTLR1_CAPLVL_Msk

/* GPTM_SMCFGR */
#define GPTM_SMCFGR_SMS_Pos                     0U
#define GPTM_SMCFGR_SMS_Msk                     (0x7U << GPTM_SMCFGR_SMS_Pos)
#define GPTM_SMCFGR_SMS                         GPTM_SMCFGR_SMS_Msk
#define GPTM_SMCFGR_TS_Pos                      4U
#define GPTM_SMCFGR_TS_Msk                      (0x7U << GPTM_SMCFGR_TS_Pos)
#define GPTM_SMCFGR_TS                          GPTM_SMCFGR_TS_Msk

/* GPTM_DMAINTENR */
#define GPTM_DMAINTENR_UIE_Pos                  0U
#define GPTM_DMAINTENR_UIE_Msk                  (0x1U << GPTM_DMAINTENR_UIE_Pos)
#define GPTM_DMAINTENR_UIE                      GPTM_DMAINTENR_UIE_Msk
#define GPTM_DMAINTENR_CCIE_Pos(n)              (1U + ((n) * 1U))
#define GPTM_DMAINTENR_CCIE_Msk(n)              (0x1U << GPTM_DMAINTENR_CCIE_Pos(n))
#define GPTM_DMAINTENR_TIE_Pos                  6U
#define GPTM_DMAINTENR_TIE_Msk                  (0x1U << GPTM_DMAINTENR_TIE_Pos)
#define GPTM_DMAINTENR_TIE                      GPTM_DMAINTENR_TIE_Msk

/* GPTM_INTFR */
#define GPTM_INTFR_UIF_Pos                      0U
#define GPTM_INTFR_UIF_Msk                      (0x1U << GPTM_INTFR_UIF_Pos)
#define GPTM_INTFR_UIF                          GPTM_INTFR_UIF_Msk
#define GPTM_INTFR_CCIF_Pos(n)                  (1U + ((n) * 1U))
#define GPTM_INTFR_CCIF_Msk(n)                  (0x1U << GPTM_INTFR_CCIF_Pos(n))
#define GPTM_INTFR_COMIF_Pos                    5U
#define GPTM_INTFR_COMIF_Msk                    (0x1U << GPTM_INTFR_COMIF_Pos)
#define GPTM_INTFR_COMIF                        GPTM_INTFR_COMIF_Msk
#define GPTM_INTFR_TIF_Pos                      6U
#define GPTM_INTFR_TIF_Msk                      (0x1U << GPTM_INTFR_TIF_Pos)
#define GPTM_INTFR_TIF                          GPTM_INTFR_TIF_Msk
#define GPTM_INTFR_BIF_Pos                      7U
#define GPTM_INTFR_BIF_Msk                      (0x1U << GPTM_INTFR_BIF_Pos)
#define GPTM_INTFR_BIF                          GPTM_INTFR_BIF_Msk
#define GPTM_INTFR_CCOF_Pos(n)                  (9U + ((n) * 1U))
#define GPTM_INTFR_CCOF_Msk(n)                  (0x1U << GPTM_INTFR_CCOF_Pos(n))

/* GPTM_SWEVGR */
#define GPTM_SWEVGR_UG_Pos                      0U
#define GPTM_SWEVGR_UG_Msk                      (0x1U << GPTM_SWEVGR_UG_Pos)
#define GPTM_SWEVGR_UG                          GPTM_SWEVGR_UG_Msk
#define GPTM_SWEVGR_CCG_Pos(n)                  (1U + ((n) * 1U))
#define GPTM_SWEVGR_CCG_Msk(n)                  (0x1U << GPTM_SWEVGR_CCG_Pos(n))
#define GPTM_SWEVGR_TG_Pos                      6U
#define GPTM_SWEVGR_TG_Msk                      (0x1U << GPTM_SWEVGR_TG_Pos)
#define GPTM_SWEVGR_TG                          GPTM_SWEVGR_TG_Msk

/* GPTM_CHCTLR_Input */
#define GPTM_CHCTLR_Input_CCS_Pos(n)            (0U + ((n) * 8U))
#define GPTM_CHCTLR_Input_CCS_Msk(n)            (0x3U << GPTM_CHCTLR_Input_CCS_Pos(n))
#define GPTM_CHCTLR_Input_ICPSC_Pos(n)          (2U + ((n) * 8U))
#define GPTM_CHCTLR_Input_ICPSC_Msk(n)          (0x3U << GPTM_CHCTLR_Input_ICPSC_Pos(n))
#define GPTM_CHCTLR_Input_ICF_Pos(n)            (4U + ((n) * 8U))
#define GPTM_CHCTLR_Input_ICF_Msk(n)            (0xFU << GPTM_CHCTLR_Input_ICF_Pos(n))

/* GPTM_CHCTLR_Output */
#define GPTM_CHCTLR_Output_CCS_Pos(n)           (0U + ((n) * 8U))
#define GPTM_CHCTLR_Output_CCS_Msk(n)           (0x3U << GPTM_CHCTLR_Output_CCS_Pos(n))
#define GPTM_CHCTLR_Output_IOCFE_Pos(n)         (2U + ((n) * 8U))
#define GPTM_CHCTLR_Output_IOCFE_Msk(n)         (0x1U << GPTM_CHCTLR_Output_IOCFE_Pos(n))
#define GPTM_CHCTLR_Output_OCPE_Pos(n)          (3U + ((n) * 8U))
#define GPTM_CHCTLR_Output_OCPE_Msk(n)          (0x1U << GPTM_CHCTLR_Output_OCPE_Pos(n))
#define GPTM_CHCTLR_Output_OCM_Pos(n)           (4U + ((n) * 8U))
#define GPTM_CHCTLR_Output_OCM_Msk(n)           (0x7U << GPTM_CHCTLR_Output_OCM_Pos(n))
#define GPTM_CHCTLR_Output_OCCE_Pos(n)          (7U + ((n) * 8U))
#define GPTM_CHCTLR_Output_OCCE_Msk(n)          (0x1U << GPTM_CHCTLR_Output_OCCE_Pos(n))

/* GPTM_CCER */
#define GPTM_CCER_CCE_Pos(n)                    (0U + ((n) * 4U))
#define GPTM_CCER_CCE_Msk(n)                    (0x1U << GPTM_CCER_CCE_Pos(n))
#define GPTM_CCER_CCP_Pos(n)                    (1U + ((n) * 4U))
#define GPTM_CCER_CCP_Msk(n)                    (0x1U << GPTM_CCER_CCP_Pos(n))

/* GPTM_SPEC */
#define GPTM_SPEC_PWM_EN_Pos                    0U
#define GPTM_SPEC_PWM_EN_Msk                    (0x1U << GPTM_SPEC_PWM_EN_Pos)
#define GPTM_SPEC_PWM_EN                        GPTM_SPEC_PWM_EN_Msk
#define GPTM_SPEC_PWM_OC_Pos(n)                 (4U + ((n) * 1U))
#define GPTM_SPEC_PWM_OC_Msk(n)                 (0x1U << GPTM_SPEC_PWM_OC_Pos(n))
#define GPTM_SPEC_TOGGLE_Pos                    15U
#define GPTM_SPEC_TOGGLE_Msk                    (0x1U << GPTM_SPEC_TOGGLE_Pos)
#define GPTM_SPEC_TOGGLE                        GPTM_SPEC_TOGGLE_Msk

/*===========================================================================*/
/* USART (common) fields.                                                    */
/*===========================================================================*/

/* USART_STATR */
#define USART_STATR_PE_Pos                      0U
#define USART_STATR_PE_Msk                      (0x1U << USART_STATR_PE_Pos)
#define USART_STATR_PE                          USART_STATR_PE_Msk
#define USART_STATR_FE_Pos                      1U
#define USART_STATR_FE_Msk                      (0x1U << USART_STATR_FE_Pos)
#define USART_STATR_FE                          USART_STATR_FE_Msk
#define USART_STATR_NE_Pos                      2U
#define USART_STATR_NE_Msk                      (0x1U << USART_STATR_NE_Pos)
#define USART_STATR_NE                          USART_STATR_NE_Msk
#define USART_STATR_ORE_Pos                     3U
#define USART_STATR_ORE_Msk                     (0x1U << USART_STATR_ORE_Pos)
#define USART_STATR_ORE                         USART_STATR_ORE_Msk
#define USART_STATR_IDLE_Pos                    4U
#define USART_STATR_IDLE_Msk                    (0x1U << USART_STATR_IDLE_Pos)
#define USART_STATR_IDLE                        USART_STATR_IDLE_Msk
#define USART_STATR_RXNE_Pos                    5U
#define USART_STATR_RXNE_Msk                    (0x1U << USART_STATR_RXNE_Pos)
#define USART_STATR_RXNE                        USART_STATR_RXNE_Msk
#define USART_STATR_TC_Pos                      6U
#define USART_STATR_TC_Msk                      (0x1U << USART_STATR_TC_Pos)
#define USART_STATR_TC                          USART_STATR_TC_Msk
#define USART_STATR_TXE_Pos                     7U
#define USART_STATR_TXE_Msk                     (0x1U << USART_STATR_TXE_Pos)
#define USART_STATR_TXE                         USART_STATR_TXE_Msk
#define USART_STATR_LBD_Pos                     8U
#define USART_STATR_LBD_Msk                     (0x1U << USART_STATR_LBD_Pos)
#define USART_STATR_LBD                         USART_STATR_LBD_Msk
#define USART_STATR_CTS_Pos                     9U
#define USART_STATR_CTS_Msk                     (0x1U << USART_STATR_CTS_Pos)
#define USART_STATR_CTS                         USART_STATR_CTS_Msk

/* USART_DATAR */
#define USART_DATAR_DR_Pos                      0U
#define USART_DATAR_DR_Msk                      (0x1FFU << USART_DATAR_DR_Pos)
#define USART_DATAR_DR                          USART_DATAR_DR_Msk

/* USART_BRR */
#define USART_BRR_DIV_Fraction_Pos              0U
#define USART_BRR_DIV_Fraction_Msk              (0xFU << USART_BRR_DIV_Fraction_Pos)
#define USART_BRR_DIV_Fraction                  USART_BRR_DIV_Fraction_Msk
#define USART_BRR_DIV_Mantissa_Pos              4U
#define USART_BRR_DIV_Mantissa_Msk              (0xFFFU << USART_BRR_DIV_Mantissa_Pos)
#define USART_BRR_DIV_Mantissa                  USART_BRR_DIV_Mantissa_Msk

/* USART_CTLR1 */
#define USART_CTLR1_SBK_Pos                     0U
#define USART_CTLR1_SBK_Msk                     (0x1U << USART_CTLR1_SBK_Pos)
#define USART_CTLR1_SBK                         USART_CTLR1_SBK_Msk
#define USART_CTLR1_RWU_Pos                     1U
#define USART_CTLR1_RWU_Msk                     (0x1U << USART_CTLR1_RWU_Pos)
#define USART_CTLR1_RWU                         USART_CTLR1_RWU_Msk
#define USART_CTLR1_RE_Pos                      2U
#define USART_CTLR1_RE_Msk                      (0x1U << USART_CTLR1_RE_Pos)
#define USART_CTLR1_RE                          USART_CTLR1_RE_Msk
#define USART_CTLR1_TE_Pos                      3U
#define USART_CTLR1_TE_Msk                      (0x1U << USART_CTLR1_TE_Pos)
#define USART_CTLR1_TE                          USART_CTLR1_TE_Msk
#define USART_CTLR1_IDLEIE_Pos                  4U
#define USART_CTLR1_IDLEIE_Msk                  (0x1U << USART_CTLR1_IDLEIE_Pos)
#define USART_CTLR1_IDLEIE                      USART_CTLR1_IDLEIE_Msk
#define USART_CTLR1_RXNEIE_Pos                  5U
#define USART_CTLR1_RXNEIE_Msk                  (0x1U << USART_CTLR1_RXNEIE_Pos)
#define USART_CTLR1_RXNEIE                      USART_CTLR1_RXNEIE_Msk
#define USART_CTLR1_TCIE_Pos                    6U
#define USART_CTLR1_TCIE_Msk                    (0x1U << USART_CTLR1_TCIE_Pos)
#define USART_CTLR1_TCIE                        USART_CTLR1_TCIE_Msk
#define USART_CTLR1_TXEIE_Pos                   7U
#define USART_CTLR1_TXEIE_Msk                   (0x1U << USART_CTLR1_TXEIE_Pos)
#define USART_CTLR1_TXEIE                       USART_CTLR1_TXEIE_Msk
#define USART_CTLR1_PEIE_Pos                    8U
#define USART_CTLR1_PEIE_Msk                    (0x1U << USART_CTLR1_PEIE_Pos)
#define USART_CTLR1_PEIE                        USART_CTLR1_PEIE_Msk
#define USART_CTLR1_PS_Pos                      9U
#define USART_CTLR1_PS_Msk                      (0x1U << USART_CTLR1_PS_Pos)
#define USART_CTLR1_PS                          USART_CTLR1_PS_Msk
#define USART_CTLR1_PCE_Pos                     10U
#define USART_CTLR1_PCE_Msk                     (0x1U << USART_CTLR1_PCE_Pos)
#define USART_CTLR1_PCE                         USART_CTLR1_PCE_Msk
#define USART_CTLR1_WAKE_Pos                    11U
#define USART_CTLR1_WAKE_Msk                    (0x1U << USART_CTLR1_WAKE_Pos)
#define USART_CTLR1_WAKE                        USART_CTLR1_WAKE_Msk
#define USART_CTLR1_M_Pos                       12U
#define USART_CTLR1_M_Msk                       (0x1U << USART_CTLR1_M_Pos)
#define USART_CTLR1_M                           USART_CTLR1_M_Msk
#define USART_CTLR1_UE_Pos                      13U
#define USART_CTLR1_UE_Msk                      (0x1U << USART_CTLR1_UE_Pos)
#define USART_CTLR1_UE                          USART_CTLR1_UE_Msk

/* USART_CTLR2 */
#define USART_CTLR2_ADD_Pos                     0U
#define USART_CTLR2_ADD_Msk                     (0xFU << USART_CTLR2_ADD_Pos)
#define USART_CTLR2_ADD                         USART_CTLR2_ADD_Msk
#define USART_CTLR2_LBDL_Pos                    5U
#define USART_CTLR2_LBDL_Msk                    (0x1U << USART_CTLR2_LBDL_Pos)
#define USART_CTLR2_LBDL                        USART_CTLR2_LBDL_Msk
#define USART_CTLR2_LBDIE_Pos                   6U
#define USART_CTLR2_LBDIE_Msk                   (0x1U << USART_CTLR2_LBDIE_Pos)
#define USART_CTLR2_LBDIE                       USART_CTLR2_LBDIE_Msk
#define USART_CTLR2_LBCL_Pos                    8U
#define USART_CTLR2_LBCL_Msk                    (0x1U << USART_CTLR2_LBCL_Pos)
#define USART_CTLR2_LBCL                        USART_CTLR2_LBCL_Msk
#define USART_CTLR2_CPHA_Pos                    9U
#define USART_CTLR2_CPHA_Msk                    (0x1U << USART_CTLR2_CPHA_Pos)
#define USART_CTLR2_CPHA                        USART_CTLR2_CPHA_Msk
#define USART_CTLR2_CPOL_Pos                    10U
#define USART_CTLR2_CPOL_Msk                    (0x1U << USART_CTLR2_CPOL_Pos)
#define USART_CTLR2_CPOL                        USART_CTLR2_CPOL_Msk
#define USART_CTLR2_CLKEN_Pos                   11U
#define USART_CTLR2_CLKEN_Msk                   (0x1U << USART_CTLR2_CLKEN_Pos)
#define USART_CTLR2_CLKEN                       USART_CTLR2_CLKEN_Msk
#define USART_CTLR2_STOP_Pos                    12U
#define USART_CTLR2_STOP_Msk                    (0x3U << USART_CTLR2_STOP_Pos)
#define USART_CTLR2_STOP                        USART_CTLR2_STOP_Msk
#define USART_CTLR2_LINEN_Pos                   14U
#define USART_CTLR2_LINEN_Msk                   (0x1U << USART_CTLR2_LINEN_Pos)
#define USART_CTLR2_LINEN                       USART_CTLR2_LINEN_Msk

/* USART_CTLR3 */
#define USART_CTLR3_EIE_Pos                     0U
#define USART_CTLR3_EIE_Msk                     (0x1U << USART_CTLR3_EIE_Pos)
#define USART_CTLR3_EIE                         USART_CTLR3_EIE_Msk
#define USART_CTLR3_IREN_Pos                    1U
#define USART_CTLR3_IREN_Msk                    (0x1U << USART_CTLR3_IREN_Pos)
#define USART_CTLR3_IREN                        USART_CTLR3_IREN_Msk
#define USART_CTLR3_IRLP_Pos                    2U
#define USART_CTLR3_IRLP_Msk                    (0x1U << USART_CTLR3_IRLP_Pos)
#define USART_CTLR3_IRLP                        USART_CTLR3_IRLP_Msk
#define USART_CTLR3_HDSEL_Pos                   3U
#define USART_CTLR3_HDSEL_Msk                   (0x1U << USART_CTLR3_HDSEL_Pos)
#define USART_CTLR3_HDSEL                       USART_CTLR3_HDSEL_Msk
#define USART_CTLR3_NACK_Pos                    4U
#define USART_CTLR3_NACK_Msk                    (0x1U << USART_CTLR3_NACK_Pos)
#define USART_CTLR3_NACK                        USART_CTLR3_NACK_Msk
#define USART_CTLR3_SCEN_Pos                    5U
#define USART_CTLR3_SCEN_Msk                    (0x1U << USART_CTLR3_SCEN_Pos)
#define USART_CTLR3_SCEN                        USART_CTLR3_SCEN_Msk
#define USART_CTLR3_DMAR_Pos                    6U
#define USART_CTLR3_DMAR_Msk                    (0x1U << USART_CTLR3_DMAR_Pos)
#define USART_CTLR3_DMAR                        USART_CTLR3_DMAR_Msk
#define USART_CTLR3_DMAT_Pos                    7U
#define USART_CTLR3_DMAT_Msk                    (0x1U << USART_CTLR3_DMAT_Pos)
#define USART_CTLR3_DMAT                        USART_CTLR3_DMAT_Msk
#define USART_CTLR3_RTSE_Pos                    8U
#define USART_CTLR3_RTSE_Msk                    (0x1U << USART_CTLR3_RTSE_Pos)
#define USART_CTLR3_RTSE                        USART_CTLR3_RTSE_Msk
#define USART_CTLR3_CTSE_Pos                    9U
#define USART_CTLR3_CTSE_Msk                    (0x1U << USART_CTLR3_CTSE_Pos)
#define USART_CTLR3_CTSE                        USART_CTLR3_CTSE_Msk
#define USART_CTLR3_CTSIE_Pos                   10U
#define USART_CTLR3_CTSIE_Msk                   (0x1U << USART_CTLR3_CTSIE_Pos)
#define USART_CTLR3_CTSIE                       USART_CTLR3_CTSIE_Msk

/* USART_GPR */
#define USART_GPR_PSC_Pos                       0U
#define USART_GPR_PSC_Msk                       (0xFFU << USART_GPR_PSC_Pos)
#define USART_GPR_PSC                           USART_GPR_PSC_Msk
#define USART_GPR_GT_Pos                        8U
#define USART_GPR_GT_Msk                        (0xFFU << USART_GPR_GT_Pos)
#define USART_GPR_GT                            USART_GPR_GT_Msk

/*===========================================================================*/
/* USB (x0fs) fields.                                                        */
/*===========================================================================*/

/* USB_CTRL */
#define USB_CTRL_DMA_EN_Pos                     0U
#define USB_CTRL_DMA_EN_Msk                     (0x1U << USB_CTRL_DMA_EN_Pos)
#define USB_CTRL_DMA_EN                         USB_CTRL_DMA_EN_Msk
#define USB_CTRL_CLR_ALL_Pos                    1U
#define USB_CTRL_CLR_ALL_Msk                    (0x1U << USB_CTRL_CLR_ALL_Pos)
#define USB_CTRL_CLR_ALL                        USB_CTRL_CLR_ALL_Msk
#define USB_CTRL_RESET_SIE_Pos                  2U
#define USB_CTRL_RESET_SIE_Msk                  (0x1U << USB_CTRL_RESET_SIE_Pos)
#define USB_CTRL_RESET_SIE                      USB_CTRL_RESET_SIE_Msk
#define USB_CTRL_INT_BUSY_Pos                   3U
#define USB_CTRL_INT_BUSY_Msk                   (0x1U << USB_CTRL_INT_BUSY_Pos)
#define USB_CTRL_INT_BUSY                       USB_CTRL_INT_BUSY_Msk
#define USB_CTRL_SYS_CTRL_Pos                   4U
#define USB_CTRL_SYS_CTRL_Msk                   (0x3U << USB_CTRL_SYS_CTRL_Pos)
#define USB_CTRL_SYS_CTRL                       USB_CTRL_SYS_CTRL_Msk
#define USB_CTRL_DEV_PU_EN_Pos                  5U
#define USB_CTRL_DEV_PU_EN_Msk                  (0x1U << USB_CTRL_DEV_PU_EN_Pos)
#define USB_CTRL_DEV_PU_EN                      USB_CTRL_DEV_PU_EN_Msk
#define USB_CTRL_LOW_SPEED_Pos                  6U
#define USB_CTRL_LOW_SPEED_Msk                  (0x1U << USB_CTRL_LOW_SPEED_Pos)
#define USB_CTRL_LOW_SPEED                      USB_CTRL_LOW_SPEED_Msk
#define USB_CTRL_HOST_MODE_Pos                  7U
#define USB_CTRL_HOST_MODE_Msk                  (0x1U << USB_CTRL_HOST_MODE_Pos)
#define USB_CTRL_HOST_MODE                      USB_CTRL_HOST_MODE_Msk

/* USB_INT_EN */
#define USB_INT_EN_BUS_RST_Pos                  0U
#define USB_INT_EN_BUS_RST_Msk                  (0x1U << USB_INT_EN_BUS_RST_Pos)
#define USB_INT_EN_BUS_RST                      USB_INT_EN_BUS_RST_Msk
#define USB_INT_EN_TRANSFER_Pos                 1U
#define USB_INT_EN_TRANSFER_Msk                 (0x1U << USB_INT_EN_TRANSFER_Pos)
#define USB_INT_EN_TRANSFER                     USB_INT_EN_TRANSFER_Msk
#define USB_INT_EN_SUSPEND_Pos                  2U
#define USB_INT_EN_SUSPEND_Msk                  (0x1U << USB_INT_EN_SUSPEND_Pos)
#define USB_INT_EN_SUSPEND                      USB_INT_EN_SUSPEND_Msk
#define USB_INT_EN_HST_SOF_Pos                  3U
#define USB_INT_EN_HST_SOF_Msk                  (0x1U << USB_INT_EN_HST_SOF_Pos)
#define USB_INT_EN_HST_SOF                      USB_INT_EN_HST_SOF_Msk
#define USB_INT_EN_FIFO_OV_Pos                  4U
#define USB_INT_EN_FIFO_OV_Msk                  (0x1U << USB_INT_EN_FIFO_OV_Pos)
#define USB_INT_EN_FIFO_OV                      USB_INT_EN_FIFO_OV_Msk
#define USB_INT_EN_DEV_NAK_Pos                  6U
#define USB_INT_EN_DEV_NAK_Msk                  (0x1U << USB_INT_EN_DEV_NAK_Pos)
#define USB_INT_EN_DEV_NAK                      USB_INT_EN_DEV_NAK_Msk
#define USB_INT_EN_DEV_SOF_Pos                  7U
#define USB_INT_EN_DEV_SOF_Msk                  (0x1U << USB_INT_EN_DEV_SOF_Pos)
#define USB_INT_EN_DEV_SOF                      USB_INT_EN_DEV_SOF_Msk

/* USB_DEV_AD */
#define USB_DEV_AD_MASK_USB_ADDR_Pos            0U
#define USB_DEV_AD_MASK_USB_ADDR_Msk            (0x7FU << USB_DEV_AD_MASK_USB_ADDR_Pos)
#define USB_DEV_AD_MASK_USB_ADDR                USB_DEV_AD_MASK_USB_ADDR_Msk
#define USB_DEV_AD_UDA_GP_BIT_Pos               7U
#define USB_DEV_AD_UDA_GP_BIT_Msk               (0x1U << USB_DEV_AD_UDA_GP_BIT_Pos)
#define USB_DEV_AD_UDA_GP_BIT                   USB_DEV_AD_UDA_GP_BIT_Msk

/* USB_MIS_ST */
#define USB_MIS_ST_DEV_ATTACH_Pos               0U
#define USB_MIS_ST_DEV_ATTACH_Msk               (0x1U << USB_MIS_ST_DEV_ATTACH_Pos)
#define USB_MIS_ST_DEV_ATTACH                   USB_MIS_ST_DEV_ATTACH_Msk
#define USB_MIS_ST_DM_LEVEL_Pos                 1U
#define USB_MIS_ST_DM_LEVEL_Msk                 (0x1U << USB_MIS_ST_DM_LEVEL_Pos)
#define USB_MIS_ST_DM_LEVEL                     USB_MIS_ST_DM_LEVEL_Msk
#define USB_MIS_ST_SUSPEND_Pos                  2U
#define USB_MIS_ST_SUSPEND_Msk                  (0x1U << USB_MIS_ST_SUSPEND_Pos)
#define USB_MIS_ST_SUSPEND                      USB_MIS_ST_SUSPEND_Msk
#define USB_MIS_ST_BUS_RESET_Pos                3U
#define USB_MIS_ST_BUS_RESET_Msk                (0x1U << USB_MIS_ST_BUS_RESET_Pos)
#define USB_MIS_ST_BUS_RESET                    USB_MIS_ST_BUS_RESET_Msk
#define USB_MIS_ST_R_FIFO_RDY_Pos               4U
#define USB_MIS_ST_R_FIFO_RDY_Msk               (0x1U << USB_MIS_ST_R_FIFO_RDY_Pos)
#define USB_MIS_ST_R_FIFO_RDY                   USB_MIS_ST_R_FIFO_RDY_Msk
#define USB_MIS_ST_SIE_FREE_Pos                 5U
#define USB_MIS_ST_SIE_FREE_Msk                 (0x1U << USB_MIS_ST_SIE_FREE_Pos)
#define USB_MIS_ST_SIE_FREE                     USB_MIS_ST_SIE_FREE_Msk
#define USB_MIS_ST_SOF_ACT_Pos                  6U
#define USB_MIS_ST_SOF_ACT_Msk                  (0x1U << USB_MIS_ST_SOF_ACT_Pos)
#define USB_MIS_ST_SOF_ACT                      USB_MIS_ST_SOF_ACT_Msk
#define USB_MIS_ST_SOF_PRES_Pos                 7U
#define USB_MIS_ST_SOF_PRES_Msk                 (0x1U << USB_MIS_ST_SOF_PRES_Pos)
#define USB_MIS_ST_SOF_PRES                     USB_MIS_ST_SOF_PRES_Msk

/* USB_INT_FG */
#define USB_INT_FG_BUS_RST_Pos                  0U
#define USB_INT_FG_BUS_RST_Msk                  (0x1U << USB_INT_FG_BUS_RST_Pos)
#define USB_INT_FG_BUS_RST                      USB_INT_FG_BUS_RST_Msk
#define USB_INT_FG_DETECT_Pos                   0U
#define USB_INT_FG_DETECT_Msk                   (0x1U << USB_INT_FG_DETECT_Pos)
#define USB_INT_FG_DETECT                       USB_INT_FG_DETECT_Msk
#define USB_INT_FG_TRANSFER_Pos                 1U
#define USB_INT_FG_TRANSFER_Msk                 (0x1U << USB_INT_FG_TRANSFER_Pos)
#define USB_INT_FG_TRANSFER                     USB_INT_FG_TRANSFER_Msk
#define USB_INT_FG_SUSPEND_Pos                  2U
#define USB_INT_FG_SUSPEND_Msk                  (0x1U << USB_INT_FG_SUSPEND_Pos)
#define USB_INT_FG_SUSPEND                      USB_INT_FG_SUSPEND_Msk
#define USB_INT_FG_HST_SOF_Pos                  3U
#define USB_INT_FG_HST_SOF_Msk                  (0x1U << USB_INT_FG_HST_SOF_Pos)
#define USB_INT_FG_HST_SOF                      USB_INT_FG_HST_SOF_Msk
#define USB_INT_FG_FIFO_OV_Pos                  4U
#define USB_INT_FG_FIFO_OV_Msk                  (0x1U << USB_INT_FG_FIFO_OV_Pos)
#define USB_INT_FG_FIFO_OV                      USB_INT_FG_FIFO_OV_Msk
#define USB_INT_FG_SIE_FREE_Pos                 5U
#define USB_INT_FG_SIE_FREE_Msk                 (0x1U << USB_INT_FG_SIE_FREE_Pos)
#define USB_INT_FG_SIE_FREE                     USB_INT_FG_SIE_FREE_Msk
#define USB_INT_FG_TOG_OK_Pos                   6U
#define USB_INT_FG_TOG_OK_Msk                   (0x1U << USB_INT_FG_TOG_OK_Pos)
#define USB_INT_FG_TOG_OK                       USB_INT_FG_TOG_OK_Msk
#define USB_INT_FG_IS_NAK_Pos                   7U
#define USB_INT_FG_IS_NAK_Msk                   (0x1U << USB_INT_FG_IS_NAK_Pos)
#define USB_INT_FG_IS_NAK                       USB_INT_FG_IS_NAK_Msk

/* USB_INT_ST */
#define USB_INT_ST_MASK_H_RES_Pos               0U
#define USB_INT_ST_MASK_H_RES_Msk               (0xFU << USB_INT_ST_MASK_H_RES_Pos)
#define USB_INT_ST_MASK_H_RES                   USB_INT_ST_MASK_H_RES_Msk
#define USB_INT_ST_MASK_UIS_ENDP_Pos            0U
#define USB_INT_ST_MASK_UIS_ENDP_Msk            (0xFU << USB_INT_ST_MASK_UIS_ENDP_Pos)
#define USB_INT_ST_MASK_UIS_ENDP                USB_INT_ST_MASK_UIS_ENDP_Msk
#define USB_INT_ST_MASK_TOKEN_Pos               4U
#define USB_INT_ST_MASK_TOKEN_Msk               (0x3U << USB_INT_ST_MASK_TOKEN_Pos)
#define USB_INT_ST_MASK_TOKEN                   USB_INT_ST_MASK_TOKEN_Msk
#define USB_INT_ST_MASK_TOKEN_OUT               (0U << USB_INT_ST_MASK_TOKEN_Pos)
#define USB_INT_ST_MASK_TOKEN_SOF               (1U << USB_INT_ST_MASK_TOKEN_Pos)
#define USB_INT_ST_MASK_TOKEN_IN                (2U << USB_INT_ST_MASK_TOKEN_Pos)
#define USB_INT_ST_MASK_TOKEN_SETUP             (3U << USB_INT_ST_MASK_TOKEN_Pos)
#define USB_INT_ST_TOG_OK_Pos                   6U
#define USB_INT_ST_TOG_OK_Msk                   (0x1U << USB_INT_ST_TOG_OK_Pos)
#define USB_INT_ST_TOG_OK                       USB_INT_ST_TOG_OK_Msk
#define USB_INT_ST_SETUP_ACT_Pos                7U
#define USB_INT_ST_SETUP_ACT_Msk                (0x1U << USB_INT_ST_SETUP_ACT_Pos)
#define USB_INT_ST_SETUP_ACT                    USB_INT_ST_SETUP_ACT_Msk

/* USB_RX_LEN */
#define USB_RX_LEN_RX_LEN_Pos                   0U
#define USB_RX_LEN_RX_LEN_Msk                   (0x3FFU << USB_RX_LEN_RX_LEN_Pos)
#define USB_RX_LEN_RX_LEN                       USB_RX_LEN_RX_LEN_Msk

/* USBD_UDEV_CTRL */
#define USBD_UDEV_CTRL_PORT_EN_Pos              0U
#define USBD_UDEV_CTRL_PORT_EN_Msk              (0x1U << USBD_UDEV_CTRL_PORT_EN_Pos)
#define USBD_UDEV_CTRL_PORT_EN                  USBD_UDEV_CTRL_PORT_EN_Msk
#define USBD_UDEV_CTRL_GP_BIT_Pos               1U
#define USBD_UDEV_CTRL_GP_BIT_Msk               (0x1U << USBD_UDEV_CTRL_GP_BIT_Pos)
#define USBD_UDEV_CTRL_GP_BIT                   USBD_UDEV_CTRL_GP_BIT_Msk
#define USBD_UDEV_CTRL_LOW_SPEED_Pos            2U
#define USBD_UDEV_CTRL_LOW_SPEED_Msk            (0x1U << USBD_UDEV_CTRL_LOW_SPEED_Pos)
#define USBD_UDEV_CTRL_LOW_SPEED                USBD_UDEV_CTRL_LOW_SPEED_Msk
#define USBD_UDEV_CTRL_DM_PIN_Pos               4U
#define USBD_UDEV_CTRL_DM_PIN_Msk               (0x1U << USBD_UDEV_CTRL_DM_PIN_Pos)
#define USBD_UDEV_CTRL_DM_PIN                   USBD_UDEV_CTRL_DM_PIN_Msk
#define USBD_UDEV_CTRL_DP_PIN_Pos               5U
#define USBD_UDEV_CTRL_DP_PIN_Msk               (0x1U << USBD_UDEV_CTRL_DP_PIN_Pos)
#define USBD_UDEV_CTRL_DP_PIN                   USBD_UDEV_CTRL_DP_PIN_Msk
#define USBD_UDEV_CTRL_PD_DIS_Pos               7U
#define USBD_UDEV_CTRL_PD_DIS_Msk               (0x1U << USBD_UDEV_CTRL_PD_DIS_Pos)
#define USBD_UDEV_CTRL_PD_DIS                   USBD_UDEV_CTRL_PD_DIS_Msk

/* USBD_UEP4_1_MOD */
#define USBD_UEP4_1_MOD_BUF_MOD_Pos(n)          (0U + ((n) * 4U))
#define USBD_UEP4_1_MOD_BUF_MOD_Msk(n)          (0x1U << USBD_UEP4_1_MOD_BUF_MOD_Pos(n))
#define USBD_UEP4_1_MOD_TX_EN_Pos(n)            (2U + ((n) * 4U))
#define USBD_UEP4_1_MOD_TX_EN_Msk(n)            (0x1U << USBD_UEP4_1_MOD_TX_EN_Pos(n))
#define USBD_UEP4_1_MOD_RX_EN_Pos(n)            (3U + ((n) * 4U))
#define USBD_UEP4_1_MOD_RX_EN_Msk(n)            (0x1U << USBD_UEP4_1_MOD_RX_EN_Pos(n))

/* USBD_UEP2_3_MOD */
#define USBD_UEP2_3_MOD_BUF_MOD_Pos(n)          (0U + ((n) * 4U))
#define USBD_UEP2_3_MOD_BUF_MOD_Msk(n)          (0x1U << USBD_UEP2_3_MOD_BUF_MOD_Pos(n))
#define USBD_UEP2_3_MOD_TX_EN_Pos(n)            (2U + ((n) * 4U))
#define USBD_UEP2_3_MOD_TX_EN_Msk(n)            (0x1U << USBD_UEP2_3_MOD_TX_EN_Pos(n))
#define USBD_UEP2_3_MOD_RX_EN_Pos(n)            (3U + ((n) * 4U))
#define USBD_UEP2_3_MOD_RX_EN_Msk(n)            (0x1U << USBD_UEP2_3_MOD_RX_EN_Pos(n))

/* USBD_UEP567_MOD */
#define USBD_UEP567_MOD_TX_EN_Pos(n)            (0U + ((n) * 2U))
#define USBD_UEP567_MOD_TX_EN_Msk(n)            (0x1U << USBD_UEP567_MOD_TX_EN_Pos(n))
#define USBD_UEP567_MOD_RX_EN_Pos(n)            (1U + ((n) * 2U))
#define USBD_UEP567_MOD_RX_EN_Msk(n)            (0x1U << USBD_UEP567_MOD_RX_EN_Pos(n))

/* USBD_UEP0123_DMA */
#define USBD_UEP0123_DMA_BUF_ADDR_Pos           0U
#define USBD_UEP0123_DMA_BUF_ADDR_Msk           (0x7FFFU << USBD_UEP0123_DMA_BUF_ADDR_Pos)
#define USBD_UEP0123_DMA_BUF_ADDR               USBD_UEP0123_DMA_BUF_ADDR_Msk

/* USBD_UEP01234_T_LEN */
#define USBD_UEP01234_T_LEN_T_LEN_Pos           0U
#define USBD_UEP01234_T_LEN_T_LEN_Msk           (0x7FU << USBD_UEP01234_T_LEN_T_LEN_Pos)
#define USBD_UEP01234_T_LEN_T_LEN               USBD_UEP01234_T_LEN_T_LEN_Msk

/* USBD_UEP01234_CTRL */
#define USBD_UEP01234_CTRL_T_RES_Pos            0U
#define USBD_UEP01234_CTRL_T_RES_Msk            (0x3U << USBD_UEP01234_CTRL_T_RES_Pos)
#define USBD_UEP01234_CTRL_T_RES                USBD_UEP01234_CTRL_T_RES_Msk
#define USBD_UEP01234_CTRL_T_RES_ACK            (0U << USBD_UEP01234_CTRL_T_RES_Pos)
#define USBD_UEP01234_CTRL_T_RES_NYET           (1U << USBD_UEP01234_CTRL_T_RES_Pos)
#define USBD_UEP01234_CTRL_T_RES_NAK            (2U << USBD_UEP01234_CTRL_T_RES_Pos)
#define USBD_UEP01234_CTRL_T_RES_STALL          (3U << USBD_UEP01234_CTRL_T_RES_Pos)
#define USBD_UEP01234_CTRL_R_RES_Pos            2U
#define USBD_UEP01234_CTRL_R_RES_Msk            (0x3U << USBD_UEP01234_CTRL_R_RES_Pos)
#define USBD_UEP01234_CTRL_R_RES                USBD_UEP01234_CTRL_R_RES_Msk
#define USBD_UEP01234_CTRL_R_RES_ACK            (0U << USBD_UEP01234_CTRL_R_RES_Pos)
#define USBD_UEP01234_CTRL_R_RES_NYET           (1U << USBD_UEP01234_CTRL_R_RES_Pos)
#define USBD_UEP01234_CTRL_R_RES_NAK            (2U << USBD_UEP01234_CTRL_R_RES_Pos)
#define USBD_UEP01234_CTRL_R_RES_STALL          (3U << USBD_UEP01234_CTRL_R_RES_Pos)
#define USBD_UEP01234_CTRL_AUTO_TOG_Pos         4U
#define USBD_UEP01234_CTRL_AUTO_TOG_Msk         (0x1U << USBD_UEP01234_CTRL_AUTO_TOG_Pos)
#define USBD_UEP01234_CTRL_AUTO_TOG             USBD_UEP01234_CTRL_AUTO_TOG_Msk
#define USBD_UEP01234_CTRL_T_TOG_Pos            6U
#define USBD_UEP01234_CTRL_T_TOG_Msk            (0x1U << USBD_UEP01234_CTRL_T_TOG_Pos)
#define USBD_UEP01234_CTRL_T_TOG                USBD_UEP01234_CTRL_T_TOG_Msk
#define USBD_UEP01234_CTRL_R_TOG_Pos            7U
#define USBD_UEP01234_CTRL_R_TOG_Msk            (0x1U << USBD_UEP01234_CTRL_R_TOG_Pos)
#define USBD_UEP01234_CTRL_R_TOG                USBD_UEP01234_CTRL_R_TOG_Msk

/* USBD_UEP567_DMA */
#define USBD_UEP567_DMA_BUF_ADDR_Pos            0U
#define USBD_UEP567_DMA_BUF_ADDR_Msk            (0x7FFFU << USBD_UEP567_DMA_BUF_ADDR_Pos)
#define USBD_UEP567_DMA_BUF_ADDR                USBD_UEP567_DMA_BUF_ADDR_Msk

/* USBD_UEP567_T_LEN */
#define USBD_UEP567_T_LEN_T_LEN_Pos             0U
#define USBD_UEP567_T_LEN_T_LEN_Msk             (0x7FU << USBD_UEP567_T_LEN_T_LEN_Pos)
#define USBD_UEP567_T_LEN_T_LEN                 USBD_UEP567_T_LEN_T_LEN_Msk

/* USBD_UEP567_CTRL */
#define USBD_UEP567_CTRL_T_RES_Pos              0U
#define USBD_UEP567_CTRL_T_RES_Msk              (0x3U << USBD_UEP567_CTRL_T_RES_Pos)
#define USBD_UEP567_CTRL_T_RES                  USBD_UEP567_CTRL_T_RES_Msk
#define USBD_UEP567_CTRL_T_RES_ACK              (0U << USBD_UEP567_CTRL_T_RES_Pos)
#define USBD_UEP567_CTRL_T_RES_NYET             (1U << USBD_UEP567_CTRL_T_RES_Pos)
#define USBD_UEP567_CTRL_T_RES_NAK              (2U << USBD_UEP567_CTRL_T_RES_Pos)
#define USBD_UEP567_CTRL_T_RES_STALL            (3U << USBD_UEP567_CTRL_T_RES_Pos)
#define USBD_UEP567_CTRL_R_RES_Pos              2U
#define USBD_UEP567_CTRL_R_RES_Msk              (0x3U << USBD_UEP567_CTRL_R_RES_Pos)
#define USBD_UEP567_CTRL_R_RES                  USBD_UEP567_CTRL_R_RES_Msk
#define USBD_UEP567_CTRL_R_RES_ACK              (0U << USBD_UEP567_CTRL_R_RES_Pos)
#define USBD_UEP567_CTRL_R_RES_NYET             (1U << USBD_UEP567_CTRL_R_RES_Pos)
#define USBD_UEP567_CTRL_R_RES_NAK              (2U << USBD_UEP567_CTRL_R_RES_Pos)
#define USBD_UEP567_CTRL_R_RES_STALL            (3U << USBD_UEP567_CTRL_R_RES_Pos)
#define USBD_UEP567_CTRL_AUTO_TOG_Pos           4U
#define USBD_UEP567_CTRL_AUTO_TOG_Msk           (0x1U << USBD_UEP567_CTRL_AUTO_TOG_Pos)
#define USBD_UEP567_CTRL_AUTO_TOG               USBD_UEP567_CTRL_AUTO_TOG_Msk
#define USBD_UEP567_CTRL_T_TOG_Pos              6U
#define USBD_UEP567_CTRL_T_TOG_Msk              (0x1U << USBD_UEP567_CTRL_T_TOG_Pos)
#define USBD_UEP567_CTRL_T_TOG                  USBD_UEP567_CTRL_T_TOG_Msk
#define USBD_UEP567_CTRL_R_TOG_Pos              7U
#define USBD_UEP567_CTRL_R_TOG_Msk              (0x1U << USBD_UEP567_CTRL_R_TOG_Pos)
#define USBD_UEP567_CTRL_R_TOG                  USBD_UEP567_CTRL_R_TOG_Msk

/* USBD_UEPX_MOD */
#define USBD_UEPX_MOD_T_EN_Pos(n)               (0U + ((n) * 1U))
#define USBD_UEPX_MOD_T_EN_Msk(n)               (0x1U << USBD_UEPX_MOD_T_EN_Pos(n))
#define USBD_UEPX_MOD_R_EN_Pos(n)               (8U + ((n) * 1U))
#define USBD_UEPX_MOD_R_EN_Msk(n)               (0x1U << USBD_UEPX_MOD_R_EN_Pos(n))
#define USBD_UEPX_MOD_T_AF_Pos(n)               (17U + ((n) * 1U))
#define USBD_UEPX_MOD_T_AF_Msk(n)               (0x1U << USBD_UEPX_MOD_T_AF_Pos(n))

/* USBH_UHOST_CTRL */
#define USBH_UHOST_CTRL_PORT_EN_Pos             0U
#define USBH_UHOST_CTRL_PORT_EN_Msk             (0x1U << USBH_UHOST_CTRL_PORT_EN_Pos)
#define USBH_UHOST_CTRL_PORT_EN                 USBH_UHOST_CTRL_PORT_EN_Msk
#define USBH_UHOST_CTRL_BUS_RST_Pos             1U
#define USBH_UHOST_CTRL_BUS_RST_Msk             (0x1U << USBH_UHOST_CTRL_BUS_RST_Pos)
#define USBH_UHOST_CTRL_BUS_RST                 USBH_UHOST_CTRL_BUS_RST_Msk
#define USBH_UHOST_CTRL_LOW_SPEED_Pos           2U
#define USBH_UHOST_CTRL_LOW_SPEED_Msk           (0x1U << USBH_UHOST_CTRL_LOW_SPEED_Pos)
#define USBH_UHOST_CTRL_LOW_SPEED               USBH_UHOST_CTRL_LOW_SPEED_Msk
#define USBH_UHOST_CTRL_DM_PIN_Pos              4U
#define USBH_UHOST_CTRL_DM_PIN_Msk              (0x1U << USBH_UHOST_CTRL_DM_PIN_Pos)
#define USBH_UHOST_CTRL_DM_PIN                  USBH_UHOST_CTRL_DM_PIN_Msk
#define USBH_UHOST_CTRL_DP_PIN_Pos              5U
#define USBH_UHOST_CTRL_DP_PIN_Msk              (0x1U << USBH_UHOST_CTRL_DP_PIN_Pos)
#define USBH_UHOST_CTRL_DP_PIN                  USBH_UHOST_CTRL_DP_PIN_Msk
#define USBH_UHOST_CTRL_PD_DIS_Pos              7U
#define USBH_UHOST_CTRL_PD_DIS_Msk              (0x1U << USBH_UHOST_CTRL_PD_DIS_Pos)
#define USBH_UHOST_CTRL_PD_DIS                  USBH_UHOST_CTRL_PD_DIS_Msk

/* USBH_EP_MOD */
#define USBH_EP_MOD_RBUF_MOD_Pos                0U
#define USBH_EP_MOD_RBUF_MOD_Msk                (0x1U << USBH_EP_MOD_RBUF_MOD_Pos)
#define USBH_EP_MOD_RBUF_MOD                    USBH_EP_MOD_RBUF_MOD_Msk
#define USBH_EP_MOD_RX_EN_Pos                   3U
#define USBH_EP_MOD_RX_EN_Msk                   (0x1U << USBH_EP_MOD_RX_EN_Pos)
#define USBH_EP_MOD_RX_EN                       USBH_EP_MOD_RX_EN_Msk
#define USBH_EP_MOD_TBUF_MOD_Pos                4U
#define USBH_EP_MOD_TBUF_MOD_Msk                (0x1U << USBH_EP_MOD_TBUF_MOD_Pos)
#define USBH_EP_MOD_TBUF_MOD                    USBH_EP_MOD_TBUF_MOD_Msk
#define USBH_EP_MOD_TX_EN_Pos                   6U
#define USBH_EP_MOD_TX_EN_Msk                   (0x1U << USBH_EP_MOD_TX_EN_Pos)
#define USBH_EP_MOD_TX_EN                       USBH_EP_MOD_TX_EN_Msk

/* USBH_SETUP */
#define USBH_SETUP_SOF_EN_Pos                   6U
#define USBH_SETUP_SOF_EN_Msk                   (0x1U << USBH_SETUP_SOF_EN_Pos)
#define USBH_SETUP_SOF_EN                       USBH_SETUP_SOF_EN_Msk
#define USBH_SETUP_PRE_PID_EN_Pos               7U
#define USBH_SETUP_PRE_PID_EN_Msk               (0x1U << USBH_SETUP_PRE_PID_EN_Pos)
#define USBH_SETUP_PRE_PID_EN                   USBH_SETUP_PRE_PID_EN_Msk

/* USBH_EP_PID */
#define USBH_EP_PID_MASK_ENDP_Pos               0U
#define USBH_EP_PID_MASK_ENDP_Msk               (0xFU << USBH_EP_PID_MASK_ENDP_Pos)
#define USBH_EP_PID_MASK_ENDP                   USBH_EP_PID_MASK_ENDP_Msk
#define USBH_EP_PID_MASK_TOKEN_Pos              4U
#define USBH_EP_PID_MASK_TOKEN_Msk              (0xFU << USBH_EP_PID_MASK_TOKEN_Pos)
#define USBH_EP_PID_MASK_TOKEN                  USBH_EP_PID_MASK_TOKEN_Msk

/* USBH_RX_CTRL */
#define USBH_RX_CTRL_R_RES_Pos                  2U
#define USBH_RX_CTRL_R_RES_Msk                  (0x1U << USBH_RX_CTRL_R_RES_Pos)
#define USBH_RX_CTRL_R_RES                      USBH_RX_CTRL_R_RES_Msk
#define USBH_RX_CTRL_R_AUTO_TOG_Pos             4U
#define USBH_RX_CTRL_R_AUTO_TOG_Msk             (0x1U << USBH_RX_CTRL_R_AUTO_TOG_Pos)
#define USBH_RX_CTRL_R_AUTO_TOG                 USBH_RX_CTRL_R_AUTO_TOG_Msk
#define USBH_RX_CTRL_R_TOG_Pos                  7U
#define USBH_RX_CTRL_R_TOG_Msk                  (0x1U << USBH_RX_CTRL_R_TOG_Pos)
#define USBH_RX_CTRL_R_TOG                      USBH_RX_CTRL_R_TOG_Msk

/* USBH_TX_CTRL */
#define USBH_TX_CTRL_T_RES_Pos                  0U
#define USBH_TX_CTRL_T_RES_Msk                  (0x1U << USBH_TX_CTRL_T_RES_Pos)
#define USBH_TX_CTRL_T_RES                      USBH_TX_CTRL_T_RES_Msk
#define USBH_TX_CTRL_T_AUTO_TOG_Pos             4U
#define USBH_TX_CTRL_T_AUTO_TOG_Msk             (0x1U << USBH_TX_CTRL_T_AUTO_TOG_Pos)
#define USBH_TX_CTRL_T_AUTO_TOG                 USBH_TX_CTRL_T_AUTO_TOG_Msk
#define USBH_TX_CTRL_T_TOG_Pos                  6U
#define USBH_TX_CTRL_T_TOG_Msk                  (0x1U << USBH_TX_CTRL_T_TOG_Pos)
#define USBH_TX_CTRL_T_TOG                      USBH_TX_CTRL_T_TOG_Msk

/*===========================================================================*/
/* USBPD (x0) fields.                                                        */
/*===========================================================================*/

/* USBPD_CONFIG */
#define USBPD_CONFIG_PD_FILT_EN_Pos             0U
#define USBPD_CONFIG_PD_FILT_EN_Msk             (0x1U << USBPD_CONFIG_PD_FILT_EN_Pos)
#define USBPD_CONFIG_PD_FILT_EN                 USBPD_CONFIG_PD_FILT_EN_Msk
#define USBPD_CONFIG_PD_ALL_CLR_Pos             1U
#define USBPD_CONFIG_PD_ALL_CLR_Msk             (0x1U << USBPD_CONFIG_PD_ALL_CLR_Pos)
#define USBPD_CONFIG_PD_ALL_CLR                 USBPD_CONFIG_PD_ALL_CLR_Msk
#define USBPD_CONFIG_CC_SEL_Pos                 2U
#define USBPD_CONFIG_CC_SEL_Msk                 (0x1U << USBPD_CONFIG_CC_SEL_Pos)
#define USBPD_CONFIG_CC_SEL                     USBPD_CONFIG_CC_SEL_Msk
#define USBPD_CONFIG_CC_SEL_CC1                 (0U << USBPD_CONFIG_CC_SEL_Pos)
#define USBPD_CONFIG_CC_SEL_CC2                 (1U << USBPD_CONFIG_CC_SEL_Pos)
#define USBPD_CONFIG_PD_DMA_EN_Pos              3U
#define USBPD_CONFIG_PD_DMA_EN_Msk              (0x1U << USBPD_CONFIG_PD_DMA_EN_Pos)
#define USBPD_CONFIG_PD_DMA_EN                  USBPD_CONFIG_PD_DMA_EN_Msk
#define USBPD_CONFIG_PD_RST_EN_Pos              4U
#define USBPD_CONFIG_PD_RST_EN_Msk              (0x1U << USBPD_CONFIG_PD_RST_EN_Pos)
#define USBPD_CONFIG_PD_RST_EN                  USBPD_CONFIG_PD_RST_EN_Msk
#define USBPD_CONFIG_WAKE_POLAR_Pos             5U
#define USBPD_CONFIG_WAKE_POLAR_Msk             (0x1U << USBPD_CONFIG_WAKE_POLAR_Pos)
#define USBPD_CONFIG_WAKE_POLAR                 USBPD_CONFIG_WAKE_POLAR_Msk
#define USBPD_CONFIG_IE_PD_IO_Pos               10U
#define USBPD_CONFIG_IE_PD_IO_Msk               (0x1U << USBPD_CONFIG_IE_PD_IO_Pos)
#define USBPD_CONFIG_IE_PD_IO                   USBPD_CONFIG_IE_PD_IO_Msk
#define USBPD_CONFIG_IE_RX_BIT_Pos              11U
#define USBPD_CONFIG_IE_RX_BIT_Msk              (0x1U << USBPD_CONFIG_IE_RX_BIT_Pos)
#define USBPD_CONFIG_IE_RX_BIT                  USBPD_CONFIG_IE_RX_BIT_Msk
#define USBPD_CONFIG_IE_RX_BYTE_Pos             12U
#define USBPD_CONFIG_IE_RX_BYTE_Msk             (0x1U << USBPD_CONFIG_IE_RX_BYTE_Pos)
#define USBPD_CONFIG_IE_RX_BYTE                 USBPD_CONFIG_IE_RX_BYTE_Msk
#define USBPD_CONFIG_IE_RX_ACT_Pos              13U
#define USBPD_CONFIG_IE_RX_ACT_Msk              (0x1U << USBPD_CONFIG_IE_RX_ACT_Pos)
#define USBPD_CONFIG_IE_RX_ACT                  USBPD_CONFIG_IE_RX_ACT_Msk
#define USBPD_CONFIG_IE_RX_RESET_Pos            14U
#define USBPD_CONFIG_IE_RX_RESET_Msk            (0x1U << USBPD_CONFIG_IE_RX_RESET_Pos)
#define USBPD_CONFIG_IE_RX_RESET                USBPD_CONFIG_IE_RX_RESET_Msk
#define USBPD_CONFIG_IE_TX_END_Pos              15U
#define USBPD_CONFIG_IE_TX_END_Msk              (0x1U << USBPD_CONFIG_IE_TX_END_Pos)
#define USBPD_CONFIG_IE_TX_END                  USBPD_CONFIG_IE_TX_END_Msk

/* USBPD_BMC_CLK_CNT */
#define USBPD_BMC_CLK_CNT_BMC_CLK_CNT_Pos       0U
#define USBPD_BMC_CLK_CNT_BMC_CLK_CNT_Msk       (0x1FFU << USBPD_BMC_CLK_CNT_BMC_CLK_CNT_Pos)
#define USBPD_BMC_CLK_CNT_BMC_CLK_CNT           USBPD_BMC_CLK_CNT_BMC_CLK_CNT_Msk

/* USBPD_CONTROL */
#define USBPD_CONTROL_PD_TX_EN_Pos              0U
#define USBPD_CONTROL_PD_TX_EN_Msk              (0x1U << USBPD_CONTROL_PD_TX_EN_Pos)
#define USBPD_CONTROL_PD_TX_EN                  USBPD_CONTROL_PD_TX_EN_Msk
#define USBPD_CONTROL_BMC_START_Pos             1U
#define USBPD_CONTROL_BMC_START_Msk             (0x1U << USBPD_CONTROL_BMC_START_Pos)
#define USBPD_CONTROL_BMC_START                 USBPD_CONTROL_BMC_START_Msk
#define USBPD_CONTROL_DATA_FLAG_Pos             5U
#define USBPD_CONTROL_DATA_FLAG_Msk             (0x1U << USBPD_CONTROL_DATA_FLAG_Pos)
#define USBPD_CONTROL_DATA_FLAG                 USBPD_CONTROL_DATA_FLAG_Msk
#define USBPD_CONTROL_TX_BIT_BACK_Pos           6U
#define USBPD_CONTROL_TX_BIT_BACK_Msk           (0x1U << USBPD_CONTROL_TX_BIT_BACK_Pos)
#define USBPD_CONTROL_TX_BIT_BACK               USBPD_CONTROL_TX_BIT_BACK_Msk
#define USBPD_CONTROL_BMC_BYTE_HI_Pos           7U
#define USBPD_CONTROL_BMC_BYTE_HI_Msk           (0x1U << USBPD_CONTROL_BMC_BYTE_HI_Pos)
#define USBPD_CONTROL_BMC_BYTE_HI               USBPD_CONTROL_BMC_BYTE_HI_Msk

/* USBPD_TX_SEL */
#define USBPD_TX_SEL_TX_SEL1_Pos                0U
#define USBPD_TX_SEL_TX_SEL1_Msk                (0x1U << USBPD_TX_SEL_TX_SEL1_Pos)
#define USBPD_TX_SEL_TX_SEL1                    USBPD_TX_SEL_TX_SEL1_Msk
#define USBPD_TX_SEL_TX_SEL2_Pos                2U
#define USBPD_TX_SEL_TX_SEL2_Msk                (0x3U << USBPD_TX_SEL_TX_SEL2_Pos)
#define USBPD_TX_SEL_TX_SEL2                    USBPD_TX_SEL_TX_SEL2_Msk
#define USBPD_TX_SEL_TX_SEL3_Pos                4U
#define USBPD_TX_SEL_TX_SEL3_Msk                (0x3U << USBPD_TX_SEL_TX_SEL3_Pos)
#define USBPD_TX_SEL_TX_SEL3                    USBPD_TX_SEL_TX_SEL3_Msk
#define USBPD_TX_SEL_TX_SEL4_Pos                6U
#define USBPD_TX_SEL_TX_SEL4_Msk                (0x3U << USBPD_TX_SEL_TX_SEL4_Pos)
#define USBPD_TX_SEL_TX_SEL4                    USBPD_TX_SEL_TX_SEL4_Msk

/* USBPD_BMC_TX_SZ */
#define USBPD_BMC_TX_SZ_BMC_TX_SZ_Pos           0U
#define USBPD_BMC_TX_SZ_BMC_TX_SZ_Msk           (0x1FFU << USBPD_BMC_TX_SZ_BMC_TX_SZ_Pos)
#define USBPD_BMC_TX_SZ_BMC_TX_SZ               USBPD_BMC_TX_SZ_BMC_TX_SZ_Msk

/* USBPD_STATUS */
#define USBPD_STATUS_BMC_AUX_Pos                0U
#define USBPD_STATUS_BMC_AUX_Msk                (0x3U << USBPD_STATUS_BMC_AUX_Pos)
#define USBPD_STATUS_BMC_AUX                    USBPD_STATUS_BMC_AUX_Msk
#define USBPD_STATUS_BMC_AUX_NONE               (0U << USBPD_STATUS_BMC_AUX_Pos)
#define USBPD_STATUS_BMC_AUX_SOP0               (1U << USBPD_STATUS_BMC_AUX_Pos)
#define USBPD_STATUS_BMC_AUX_SOP1               (2U << USBPD_STATUS_BMC_AUX_Pos)
#define USBPD_STATUS_BMC_AUX_SOP2               (3U << USBPD_STATUS_BMC_AUX_Pos)
#define USBPD_STATUS_BUF_ERR_Pos                2U
#define USBPD_STATUS_BUF_ERR_Msk                (0x1U << USBPD_STATUS_BUF_ERR_Pos)
#define USBPD_STATUS_BUF_ERR                    USBPD_STATUS_BUF_ERR_Msk
#define USBPD_STATUS_IF_RX_BIT_Pos              3U
#define USBPD_STATUS_IF_RX_BIT_Msk              (0x1U << USBPD_STATUS_IF_RX_BIT_Pos)
#define USBPD_STATUS_IF_RX_BIT                  USBPD_STATUS_IF_RX_BIT_Msk
#define USBPD_STATUS_IF_RX_BYTE_Pos             4U
#define USBPD_STATUS_IF_RX_BYTE_Msk             (0x1U << USBPD_STATUS_IF_RX_BYTE_Pos)
#define USBPD_STATUS_IF_RX_BYTE                 USBPD_STATUS_IF_RX_BYTE_Msk
#define USBPD_STATUS_IF_RX_ACT_Pos              5U
#define USBPD_STATUS_IF_RX_ACT_Msk              (0x1U << USBPD_STATUS_IF_RX_ACT_Pos)
#define USBPD_STATUS_IF_RX_ACT                  USBPD_STATUS_IF_RX_ACT_Msk
#define USBPD_STATUS_IF_RX_RESET_Pos            6U
#define USBPD_STATUS_IF_RX_RESET_Msk            (0x1U << USBPD_STATUS_IF_RX_RESET_Pos)
#define USBPD_STATUS_IF_RX_RESET                USBPD_STATUS_IF_RX_RESET_Msk
#define USBPD_STATUS_IF_TX_END_Pos              7U
#define USBPD_STATUS_IF_TX_END_Msk              (0x1U << USBPD_STATUS_IF_TX_END_Pos)
#define USBPD_STATUS_IF_TX_END                  USBPD_STATUS_IF_TX_END_Msk

/* USBPD_BMC_BYTE_CNT */
#define USBPD_BMC_BYTE_CNT_BMC_BYTE_CNT_Pos     0U
#define USBPD_BMC_BYTE_CNT_BMC_BYTE_CNT_Msk     (0x1FFU << USBPD_BMC_BYTE_CNT_BMC_BYTE_CNT_Pos)
#define USBPD_BMC_BYTE_CNT_BMC_BYTE_CNT         USBPD_BMC_BYTE_CNT_BMC_BYTE_CNT_Msk

/* USBPD_PORT_CC1 */
#define USBPD_PORT_CC1_PA_CC_AI_Pos             0U
#define USBPD_PORT_CC1_PA_CC_AI_Msk             (0x1U << USBPD_PORT_CC1_PA_CC_AI_Pos)
#define USBPD_PORT_CC1_PA_CC_AI                 USBPD_PORT_CC1_PA_CC_AI_Msk
#define USBPD_PORT_CC1_CC_PU_Pos                2U
#define USBPD_PORT_CC1_CC_PU_Msk                (0x3U << USBPD_PORT_CC1_CC_PU_Pos)
#define USBPD_PORT_CC1_CC_PU                    USBPD_PORT_CC1_CC_PU_Msk
#define USBPD_PORT_CC1_CC_PU_Closed             (0U << USBPD_PORT_CC1_CC_PU_Pos)
#define USBPD_PORT_CC1_CC_PU_UA330              (1U << USBPD_PORT_CC1_CC_PU_Pos)
#define USBPD_PORT_CC1_CC_PU_UA180              (2U << USBPD_PORT_CC1_CC_PU_Pos)
#define USBPD_PORT_CC1_CC_PU_UA80               (3U << USBPD_PORT_CC1_CC_PU_Pos)
#define USBPD_PORT_CC1_CC_LVE_Pos               4U
#define USBPD_PORT_CC1_CC_LVE_Msk               (0x1U << USBPD_PORT_CC1_CC_LVE_Pos)
#define USBPD_PORT_CC1_CC_LVE                   USBPD_PORT_CC1_CC_LVE_Msk
#define USBPD_PORT_CC1_CC_CE_Pos                5U
#define USBPD_PORT_CC1_CC_CE_Msk                (0x7U << USBPD_PORT_CC1_CC_CE_Pos)
#define USBPD_PORT_CC1_CC_CE                    USBPD_PORT_CC1_CC_CE_Msk
#define USBPD_PORT_CC1_CC_CE_Closed             (0U << USBPD_PORT_CC1_CC_CE_Pos)
#define USBPD_PORT_CC1_CC_CE_V0_22              (2U << USBPD_PORT_CC1_CC_CE_Pos)
#define USBPD_PORT_CC1_CC_CE_V0_43              (3U << USBPD_PORT_CC1_CC_CE_Pos)
#define USBPD_PORT_CC1_CC_CE_V0_55              (4U << USBPD_PORT_CC1_CC_CE_Pos)
#define USBPD_PORT_CC1_CC_CE_V0_66              (5U << USBPD_PORT_CC1_CC_CE_Pos)
#define USBPD_PORT_CC1_CC_CE_V0_96              (6U << USBPD_PORT_CC1_CC_CE_Pos)
#define USBPD_PORT_CC1_CC_CE_V1_23              (7U << USBPD_PORT_CC1_CC_CE_Pos)

/* USBPD_PORT_CC2 */
#define USBPD_PORT_CC2_PA_CC_AI_Pos             0U
#define USBPD_PORT_CC2_PA_CC_AI_Msk             (0x1U << USBPD_PORT_CC2_PA_CC_AI_Pos)
#define USBPD_PORT_CC2_PA_CC_AI                 USBPD_PORT_CC2_PA_CC_AI_Msk
#define USBPD_PORT_CC2_CC_PU_Pos                2U
#define USBPD_PORT_CC2_CC_PU_Msk                (0x3U << USBPD_PORT_CC2_CC_PU_Pos)
#define USBPD_PORT_CC2_CC_PU                    USBPD_PORT_CC2_CC_PU_Msk
#define USBPD_PORT_CC2_CC_PU_Closed             (0U << USBPD_PORT_CC2_CC_PU_Pos)
#define USBPD_PORT_CC2_CC_PU_UA330              (1U << USBPD_PORT_CC2_CC_PU_Pos)
#define USBPD_PORT_CC2_CC_PU_UA180              (2U << USBPD_PORT_CC2_CC_PU_Pos)
#define USBPD_PORT_CC2_CC_PU_UA80               (3U << USBPD_PORT_CC2_CC_PU_Pos)
#define USBPD_PORT_CC2_CC_LVE_Pos               4U
#define USBPD_PORT_CC2_CC_LVE_Msk               (0x1U << USBPD_PORT_CC2_CC_LVE_Pos)
#define USBPD_PORT_CC2_CC_LVE                   USBPD_PORT_CC2_CC_LVE_Msk
#define USBPD_PORT_CC2_CC_CE_Pos                5U
#define USBPD_PORT_CC2_CC_CE_Msk                (0x7U << USBPD_PORT_CC2_CC_CE_Pos)
#define USBPD_PORT_CC2_CC_CE                    USBPD_PORT_CC2_CC_CE_Msk
#define USBPD_PORT_CC2_CC_CE_Closed             (0U << USBPD_PORT_CC2_CC_CE_Pos)
#define USBPD_PORT_CC2_CC_CE_V0_22              (2U << USBPD_PORT_CC2_CC_CE_Pos)
#define USBPD_PORT_CC2_CC_CE_V0_43              (3U << USBPD_PORT_CC2_CC_CE_Pos)
#define USBPD_PORT_CC2_CC_CE_V0_55              (4U << USBPD_PORT_CC2_CC_CE_Pos)
#define USBPD_PORT_CC2_CC_CE_V0_66              (5U << USBPD_PORT_CC2_CC_CE_Pos)
#define USBPD_PORT_CC2_CC_CE_V0_96              (6U << USBPD_PORT_CC2_CC_CE_Pos)
#define USBPD_PORT_CC2_CC_CE_V1_23              (7U << USBPD_PORT_CC2_CC_CE_Pos)

/*===========================================================================*/
/* WWDG (v00x) fields.                                                       */
/*===========================================================================*/

/* WWDG_CTLR */
#define WWDG_CTLR_T_Pos                         0U
#define WWDG_CTLR_T_Msk                         (0x7FU << WWDG_CTLR_T_Pos)
#define WWDG_CTLR_T                             WWDG_CTLR_T_Msk
#define WWDG_CTLR_WDGA_Pos                      7U
#define WWDG_CTLR_WDGA_Msk                      (0x1U << WWDG_CTLR_WDGA_Pos)
#define WWDG_CTLR_WDGA                          WWDG_CTLR_WDGA_Msk

/* WWDG_CFGR */
#define WWDG_CFGR_W_Pos                         0U
#define WWDG_CFGR_W_Msk                         (0x7FU << WWDG_CFGR_W_Pos)
#define WWDG_CFGR_W                             WWDG_CFGR_W_Msk
#define WWDG_CFGR_WDGTB_Pos                     7U
#define WWDG_CFGR_WDGTB_Msk                     (0x3U << WWDG_CFGR_WDGTB_Pos)
#define WWDG_CFGR_WDGTB                         WWDG_CFGR_WDGTB_Msk
#define WWDG_CFGR_EWI_Pos                       9U
#define WWDG_CFGR_EWI_Msk                       (0x1U << WWDG_CFGR_EWI_Pos)
#define WWDG_CFGR_EWI                           WWDG_CFGR_EWI_Msk

/* WWDG_STATR */
#define WWDG_STATR_EWIF_Pos                     0U
#define WWDG_STATR_EWIF_Msk                     (0x1U << WWDG_STATR_EWIF_Pos)
#define WWDG_STATR_EWIF                         WWDG_STATR_EWIF_Msk

#endif /* CH32X035_H */

/** @} */
