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
 * @file    WCH/ch32v205.h
 * @brief   Device file for the WCH CH32V205.
 * @note    Register data derived from ch32-data
 *          (https://github.com/ch32-rs/ch32-data), Copyright (c) 2023
 *          Andelf, used under the Apache License 2.0. Generated from its
 *          revision f33c76c by tools/wch/gen_ch32_header.py, with the
 *          corrections listed there, and with the register names of the
 *          CH32V205 reference manual. Change the generator and regenerate,
 *          do not edit by hand.
 * @note    The core peripherals, PFIC and SysTick, are defined by the
 *          RISCV-QINGKE kernel port.
 *
 * @defgroup CMSIS_CH32V205 CH32V205 Device File
 * @ingroup CMSIS_DEVICE
 * @{
 */

#ifndef CH32V205_H
#define CH32V205_H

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
#define TAMPER_IRQn                             18U
#define RTC_IRQn                                19U
#define FLASH_IRQn                              20U
#define RCC_IRQn                                21U
#define EXTI0_IRQn                              22U
#define EXTI1_IRQn                              23U
#define EXTI2_IRQn                              24U
#define EXTI3_IRQn                              25U
#define EXTI4_IRQn                              26U
#define DMA1_CH1_IRQn                           27U
#define DMA1_CH2_IRQn                           28U
#define DMA1_CH3_IRQn                           29U
#define DMA1_CH4_IRQn                           30U
#define DMA1_CH5_IRQn                           31U
#define DMA1_CH6_IRQn                           32U
#define DMA1_CH7_IRQn                           33U
#define ADC_IRQn                                34U
#define USB_HP_CAN1_TX_IRQn                     35U
#define USB_LP_CAN1_RX0_IRQn                    36U
#define CAN1_RX1_IRQn                           37U
#define CAN1_SCE_IRQn                           38U
#define EXTI9_5_IRQn                            39U
#define TIM1_BRK_IRQn                           40U
#define TIM1_UP_IRQn                            41U
#define TIM1_TRG_COM_IRQn                       42U
#define TIM1_CC_IRQn                            43U
#define TIM2_IRQn                               44U
#define TIM3_IRQn                               45U
#define TIM4_IRQn                               46U
#define I2C1_EV_IRQn                            47U
#define I2C1_ER_IRQn                            48U
#define I2C2_EV_IRQn                            49U
#define I2C2_ER_IRQn                            50U
#define SPI1_IRQn                               51U
#define SPI2_IRQn                               52U
#define USART1_IRQn                             53U
#define USART2_IRQn                             54U
#define USART3_IRQn                             55U
#define EXTI15_10_IRQn                          56U
#define RTCAlarm_IRQn                           57U
#define QSPI1_IRQn                              58U
#define USBFS_IRQn                              59U
#define USBFS_WKUP_IRQn                         60U
#define USART4_IRQn                             61U
#define DMA1_CH8_IRQn                           62U
#define PIOC_IRQn                               63U
#define OPA_IRQn                                64U
#define USBPD_IRQn                              65U
#define USBPD_WKUP_IRQn                         67U
#define CMP_WKUP_IRQn                           68U
#define USBHS_IRQn                              69U
#define LVDS_IRQn                               70U
#define USBHS_WKUP_IRQn                         71U
#define LVDS_WKUP_IRQn                          72U
#define USART5_IRQn                             73U
#define USART6_IRQn                             74U
#define USART7_IRQn                             75U
#define USART8_IRQn                             76U
#define DMA2_CH1_IRQn                           77U
#define DMA2_CH2_IRQn                           78U
#define DMA2_CH3_IRQn                           79U
#define DMA2_CH4_IRQn                           80U
#define DMA2_CH5_IRQn                           81U
#define DMA2_CH6_IRQn                           82U
#define DMA2_CH7_IRQn                           83U
#define DMA2_CH8_IRQn                           84U
/** @} */

/*===========================================================================*/
/* Register blocks.                                                          */
/*===========================================================================*/

/**
 * @brief   General purpose timer.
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
  __O  uint16_t  SWEVGR;  /* 0x14 event generation register. */
       uint16_t  RESERVED5;
  union {
    __IO uint16_t  CHCTLR1_Input;  /* 0x18 capture/compare mode register 1 (input mode). */
    __IO uint16_t  CHCTLR1_Output;  /* 0x18 capture/compare mode register 1 (output mode). */
  };
       uint16_t  RESERVED6;
  union {
    __IO uint16_t  CHCTLR2_Input;  /* 0x1C capture/compare mode register 2 (input mode). */
    __IO uint16_t  CHCTLR2_Output;  /* 0x1C capture/compare mode register 2 (output mode). */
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
  __IO uint32_t  CHCVR[4];  /* 0x34 capture/compare register. */
       uint32_t  RESERVED13;
  __IO uint16_t  DMACFGR;  /* 0x48 DMA control register. */
       uint16_t  RESERVED14;
  __IO uint32_t  DMAADR;  /* 0x4C DMA address for full transfer. */
} GPTM_TypeDef;

/**
 * @brief   Timer4.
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
  __O  uint16_t  SWEVGR;  /* 0x14 event generation register. */
       uint16_t  RESERVED5;
  union {
    __IO uint16_t  CHCTLR1_Input;  /* 0x18 capture/compare mode register 1 (input mode). */
    __IO uint16_t  CHCTLR1_Output;  /* 0x18 capture/compare mode register 1 (output mode). */
  };
       uint16_t  RESERVED6;
  union {
    __IO uint16_t  CHCTLR2_Input;  /* 0x1C capture/compare mode register 2 (input mode). */
    __IO uint16_t  CHCTLR2_Output;  /* 0x1C capture/compare mode register 2 (output mode). */
  };
       uint16_t  RESERVED7;
  __IO uint16_t  CCER;  /* 0x20 capture/compare enable register. */
       uint16_t  RESERVED8;
  __IO uint32_t  CNT;  /* 0x24 counter. */
  __IO uint16_t  PSC;  /* 0x28 prescaler. */
       uint16_t  RESERVED9;
  __IO uint32_t  ATRLR;  /* 0x2C auto-reload register. */
       uint32_t  RESERVED10;
  __IO uint32_t  CHCVR[4];  /* 0x34 capture/compare register. */
       uint32_t  RESERVED11;
  __IO uint16_t  DMACFGR;  /* 0x48 DMA control register. */
       uint16_t  RESERVED12;
  __IO uint32_t  DMAADR;  /* 0x4C DMA address for full transfer. */
} GPTM32_TypeDef;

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
 * @brief   Real time clock.
 */
typedef struct {
  __IO uint32_t  CTLRH;  /* 0x00 RTC Control Register High. */
  __IO uint32_t  CTLRL;  /* 0x04 RTC Control Register Low. */
  __O  uint32_t  PSCRH;  /* 0x08 RTC Prescaler Load Register High. */
  __O  uint32_t  PSCRL;  /* 0x0C RTC Prescaler Load Register Low. */
  __I  uint32_t  DIVH;  /* 0x10 RTC Prescaler Divider Register High. */
  __I  uint32_t  DIVL;  /* 0x14 RTC Prescaler Divider Register Low. */
  __IO uint32_t  CNTH;  /* 0x18 RTC Counter Register High. */
  __IO uint32_t  CNTL;  /* 0x1C RTC Counter Register Low. */
  __O  uint32_t  ALRMH;  /* 0x20 RTC Alarm Register High. */
  __O  uint32_t  ALRML;  /* 0x24 RTC Alarm Register Low. */
} RTC_TypeDef;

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
  __IO uint32_t  RTR;  /* 0x20 Raise time register. */
} I2C_TypeDef;

/**
 * @brief   Controller area network.
 */
typedef struct {
  __IO uint32_t  CTLR;  /* 0x00 CAN Master control register. */
  __IO uint32_t  STATR;  /* 0x04 CAN master status register. */
  __IO uint32_t  TSTATR;  /* 0x08 CAN transmit status register. */
  __IO uint32_t  RFIFO0;  /* 0x0C CAN receive FIFO 0 register. */
  __IO uint32_t  RFIFO1;  /* 0x10 CAN receive FIFO 1 register. */
  __IO uint32_t  INTENR;  /* 0x14 CAN interrupt enable register. */
  __IO uint32_t  ERRSR;  /* 0x18 CAN error status register. */
  __IO uint32_t  BTIMR;  /* 0x1C CAN bit timing register. */
  __IO uint32_t  TTCTLR;  /* 0x20 CAN time trigger control register. */
  __IO uint32_t  TTCNT;  /* 0x24 CAN Time Trigger Count Value Register. */
  __IO uint32_t  TERR_CNT;  /* 0x28 CAN offline recovery error counter. */
       uint32_t  RESERVED0[85];
  __IO uint32_t  TXMIR0;  /* 0x180 CAN TX mailbox identifier register. */
  __IO uint32_t  TXMDTR0;  /* 0x184 CAN mailbox data length control and time stamp register. */
  __IO uint32_t  TXMDLR0;  /* 0x188 CAN mailbox data low register. */
  __IO uint32_t  TXMDHR0;  /* 0x18C CAN mailbox data high register. */
  __IO uint32_t  TXMIR1;  /* 0x190 CAN TX mailbox identifier register. */
  __IO uint32_t  TXMDTR1;  /* 0x194 CAN mailbox data length control and time stamp register. */
  __IO uint32_t  TXMDLR1;  /* 0x198 CAN mailbox data low register. */
  __IO uint32_t  TXMDHR1;  /* 0x19C CAN mailbox data high register. */
  __IO uint32_t  TXMIR2;  /* 0x1A0 CAN TX mailbox identifier register. */
  __IO uint32_t  TXMDTR2;  /* 0x1A4 CAN mailbox data length control and time stamp register. */
  __IO uint32_t  TXMDLR2;  /* 0x1A8 CAN mailbox data low register. */
  __IO uint32_t  TXMDHR2;  /* 0x1AC CAN mailbox data high register. */
  __IO uint32_t  RXMIR0;  /* 0x1B0 CAN receive FIFO mailbox identifier register. */
  __IO uint32_t  RXMDTR0;  /* 0x1B4 CAN receive FIFO mailbox data length control and time stamp register. */
  __I  uint32_t  RXMDLR0;  /* 0x1B8 CAN receive FIFO mailbox data low register. */
  __I  uint32_t  RXMDHR0;  /* 0x1BC CAN receive FIFO mailbox data high register. */
  __IO uint32_t  RXMIR1;  /* 0x1C0 CAN receive FIFO mailbox identifier register. */
  __IO uint32_t  RXMDTR1;  /* 0x1C4 CAN receive FIFO mailbox data length control and time stamp register. */
  __I  uint32_t  RXMDLR1;  /* 0x1C8 CAN receive FIFO mailbox data low register. */
  __I  uint32_t  RXMDHR1;  /* 0x1CC CAN receive FIFO mailbox data high register. */
       uint32_t  RESERVED1[12];
  __IO uint32_t  FCTLR;  /* 0x200 CAN filter master register. */
  __IO uint32_t  FMCFGR;  /* 0x204 CAN filter mode register. */
       uint32_t  RESERVED2;
  __IO uint32_t  FSCFGR;  /* 0x20C CAN filter scale register. */
       uint32_t  RESERVED3;
  __IO uint32_t  FAFIFOR;  /* 0x214 CAN filter FIFO assignment register. */
       uint32_t  RESERVED4;
  __IO uint32_t  FWR;  /* 0x21C CAN filter activation register. */
       uint32_t  RESERVED5[8];
  __IO uint32_t  FR[28];  /* 0x240 Filter bank registers (14 banks, 2 words each). */
} CAN_TypeDef;

/**
 * @brief   Power control.
 */
typedef struct {
  __IO uint32_t  CTLR;  /* 0x00 Power control register (PWR_CTLR). */
  __IO uint32_t  CSR;  /* 0x04 Power control/status register (PWR_CSR). */
} PWR_TypeDef;

/**
 * @brief   Alternate function I/O.
 */
typedef struct {
  __IO uint32_t  ECR;  /* 0x00 Event Control Register (AFIO_ECR). */
  __IO uint32_t  PCFR1;  /* 0x04 AF remap and debug I/O configuration register 1 (AFIO_PCFR1). */
  __IO uint32_t  EXTICR[4];  /* 0x08 External interrupt configuration registers. */
  __IO uint32_t  CR;  /* 0x18 AFIO control register (AFIO_CR). */
       uint32_t  RESERVED0;
  __IO uint32_t  GPIO_AFLR0;  /* 0x20 Port AF low registers. */
  __IO uint32_t  GPIO_AFHR0;  /* 0x24 Port AF high registers. */
  __IO uint32_t  GPIO_AFLR1;  /* 0x28 Port AF low registers. */
  __IO uint32_t  GPIO_AFHR1;  /* 0x2C Port AF high registers. */
  __IO uint32_t  GPIO_AFLR2;  /* 0x30 Port AF low registers. */
  __IO uint32_t  GPIO_AFHR2;  /* 0x34 Port AF high registers. */
  __IO uint32_t  GPIO_AFLR3;  /* 0x38 Port AF low registers. */
  __IO uint32_t  GPIO_AFHR3;  /* 0x3C Port AF high registers. */
  __IO uint32_t  GPIO_AFLR4;  /* 0x40 Port AF low registers. */
  __IO uint32_t  GPIO_AFHR4;  /* 0x44 Port AF high registers. */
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
 * @brief   General purpose I/O. 16 lines per port.
 */
typedef struct {
  __IO uint32_t  CFGLR;  /* 0x00 Port configuration register low (GPIOn_CFGLR). */
  __IO uint32_t  CFGHR;  /* 0x04 Port configuration register high (GPIOn_CFGHR). */
  __I  uint32_t  INDR;  /* 0x08 Port input data register (GPIOn_INDR). */
  __IO uint32_t  OUTDR;  /* 0x0C Port output data register (GPIOn_OUTDR). */
  __O  uint32_t  BSHR;  /* 0x10 Port bit set/reset register (GPIOn_BSHR). */
  __O  uint32_t  BCR;  /* 0x14 Port bit reset register (GPIOn_BCR). */
  __IO uint32_t  LCKR;  /* 0x18 Port configuration lock register. */
} GPIO_TypeDef;

/**
 * @brief   Analog to digital converter_TOUCHKEY detection.
 */
typedef struct {
  __IO uint32_t  STATR;  /* 0x00 status register. */
  __IO uint32_t  CTLR1;  /* 0x04 control register 1. */
  __IO uint32_t  CTLR2;  /* 0x08 control register 2. */
  __IO uint32_t  SAMPTR1;  /* 0x0C sample time register 1. */
  __IO uint32_t  SAMPTR2;  /* 0x10 sample time register 2. */
  __IO uint32_t  IOFR1;  /* 0x14 injected channel data offset register x. */
  __IO uint32_t  IOFR2;  /* 0x18 injected channel data offset register x. */
  __IO uint32_t  IOFR3;  /* 0x1C injected channel data offset register x. */
  __IO uint32_t  IOFR4;  /* 0x20 injected channel data offset register x. */
  __IO uint32_t  WDHTR;  /* 0x24 watchdog higher threshold register. */
  __IO uint32_t  WDLTR;  /* 0x28 watchdog lower threshold register. */
  __IO uint32_t  RSQR1;  /* 0x2C regular sequence register 1. */
  __IO uint32_t  RSQR2;  /* 0x30 regular sequence register 2. */
  __IO uint32_t  RSQR3;  /* 0x34 regular sequence register 3. */
  __IO uint32_t  ISQR;  /* 0x38 injected sequence register. */
  __I  uint32_t  IDATAR1_CHGOFFSET;  /* 0x3C injected data register 1. */
  __I  uint32_t  IDATAR2;  /* 0x40 injected data register 2. */
  __I  uint32_t  IDATAR3;  /* 0x44 injected data register 3. */
  __I  uint32_t  IDATAR4;  /* 0x48 injected data register 4. */
  __I  uint32_t  RDATAR;  /* 0x4C regular data register. */
       uint32_t  RESERVED0[2];
  __IO uint32_t  TKEY_CTLR;  /* 0x58 TKEY control register. */
  __IO uint32_t  TKEY_TRANS_CFG;  /* 0x5C Charge Shift Configuration Register. */
  __IO uint32_t  TKEY_CAP_CFG;  /* 0x60 Capacitor Configuration Register. */
  __IO uint32_t  TKEY_DRV_CFG;  /* 0x64 Driver Shield Configuration Register. */
  __IO uint32_t  TKEY_CDCC;  /* 0x68 TKEY Charge-Discharge Configuration Register. */
  __IO uint32_t  TKEY_SR;  /* 0x6C TKEY Status Register. */
} ADC_TypeDef;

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
  __O  uint16_t  SWEVGR;  /* 0x14 event generation register. */
       uint16_t  RESERVED5;
  union {
    __IO uint16_t  CHCTLR1_Input;  /* 0x18 capture/compare mode register 1 (input mode). */
    __IO uint16_t  CHCTLR1_Output;  /* 0x18 capture/compare mode register (output mode). */
  };
       uint16_t  RESERVED6;
  union {
    __IO uint16_t  CHCTLR2_Input;  /* 0x1C capture/compare mode register 2 (input mode). */
    __IO uint16_t  CHCTLR2_Output;  /* 0x1C capture/compare mode register (output mode). */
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
  __IO uint32_t  CHCVR[4];  /* 0x34 capture/compare register. */
  __IO uint16_t  BDTR;  /* 0x44 break and dead-time register. */
       uint16_t  RESERVED13;
  __IO uint16_t  DMACFGR;  /* 0x48 DMA control register. */
       uint16_t  RESERVED14;
  __IO uint32_t  DMAADR;  /* 0x4C DMA address for full transfer. */
} ADTM_TypeDef;

/**
 * @brief   DMA channel registers.
 */
typedef struct {
  __IO uint32_t  CFGR;  /* 0x00 DMA channel configuration register. */
  __IO uint32_t  CNTR;  /* 0x04 DMA channel number of data register. */
  __IO uint32_t  PADDR;  /* 0x08 DMA channel peripheral address register. */
  __IO uint32_t  MADDR;  /* 0x0C DMA channel memory address register. */
  __IO uint32_t  M1ADDR;  /* 0x10 DMA channel second memory address register. */
} DMA_CH_TypeDef;

/**
 * @brief   DMA controller (8 channels).
 */
typedef struct {
  __I  uint32_t  INTFR;  /* 0x00 DMA interrupt status register (DMA_INTFR). */
  __O  uint32_t  INTFCR;  /* 0x04 DMA interrupt flag clear register (DMA_INTFCR). */
       DMA_CH_TypeDef CH[8];
} DMA_TypeDef;

/**
 * @brief   Reset and clock control.
 */
typedef struct {
  __IO uint32_t  CTLR;  /* 0x00 Clock control register. */
  __IO uint32_t  CFGR0;  /* 0x04 Clock configuration register (RCC_CFGR0). */
  __IO uint32_t  INTR;  /* 0x08 Clock interrupt register (RCC_INTR). */
  __IO uint32_t  PB2PRSTR;  /* 0x0C PB2 peripheral reset register (RCC_PB2PRSTR). */
  __IO uint32_t  PB1PRSTR;  /* 0x10 PB1 peripheral reset register (RCC_PB1PRSTR). */
  __IO uint32_t  HBPCENR;  /* 0x14 HB Peripheral Clock enable register (RCC_HBPCENR). */
  __IO uint32_t  PB2PCENR;  /* 0x18 PB2 peripheral clock enable register (RCC_PB2PCENR). */
  __IO uint32_t  PB1PCENR;  /* 0x1C PB1 peripheral clock enable register (RCC_PB1PCENR). */
  __IO uint32_t  BDCTLR;  /* 0x20 Backup domain control register (RCC_BDCTLR). */
  __IO uint32_t  RSTSCKR;  /* 0x24 Control/status register (RCC_RSTSCKR). */
  __IO uint32_t  HBRSTR;  /* 0x28 HB reset register (RCC_HBPRSTR). */
  __IO uint32_t  CFGR2;  /* 0x2C Clock configuration register2 (RCC_CFGR2). */
} RCC_TypeDef;

/**
 * @brief   FLASH.
 */
typedef struct {
  __IO uint32_t  ACTLR;  /* 0x00 Access control register. */
  __O  uint32_t  KEYR;  /* 0x04 Flash key register. */
  __O  uint32_t  OBKEYR;  /* 0x08 Flash option key register. */
  __IO uint32_t  STATR;  /* 0x0C Status register. */
  __IO uint32_t  CTLR;  /* 0x10 Control register. */
  __O  uint32_t  ADDR;  /* 0x14 Flash address register. */
       uint32_t  RESERVED0;
  __I  uint32_t  OBR;  /* 0x1C Option byte register. */
  __I  uint32_t  WPR;  /* 0x20 Write protection register. */
  __O  uint32_t  MODEKEYR;  /* 0x24 Mode select register. */
} FLASH_TypeDef;

/**
 * @brief   CRC calculation unit.
 */
typedef struct {
  __IO uint32_t  DATAR;  /* 0x00 Data register. */
  __IO uint8_t   IDATAR;  /* 0x04 Independent Data register. */
       uint8_t   RESERVED0;
       uint16_t  RESERVED1;
  __O  uint32_t  CTLR;  /* 0x08 Control register. */
} CRC_TypeDef;

/**
 * @brief   USB register.
 */
typedef struct {
  __IO uint8_t   USB_CTRL;  /* 0x00 USB base control register. */
  __IO uint8_t   USB_BASE_MODE;  /* 0x01 USB mode control register. */
  __IO uint8_t   USB_INT_EN;  /* 0x02 USB interrupt enable register. */
  __IO uint8_t   USB_DEV_AD;  /* 0x03 USB device address. */
  __IO uint8_t   USB_WAKE_CTRL;  /* 0x04 USB remote wake up register. */
  __IO uint8_t   USB_TEST_MODE;  /* 0x05 USB test mode register. */
  __IO uint16_t  USB_LPM_DATA;  /* 0x06 USB power management register. */
  __IO uint8_t   USB_INT_FG;  /* 0x08 USB interrupt flag register. */
  __I  uint8_t   USB_INT_ST;  /* 0x09 USB interrupt status. */
  __I  uint8_t   USB_MIS_ST;  /* 0x0A USB miscellaneous status. */
       uint8_t   RESERVED0;
  __I  uint16_t  USB_FRAM_NO;  /* 0x0C USB frame number. */
  __IO uint16_t  USB_BUS;  /* 0x0E USB bus. */
} USBHS_USB_TypeDef;

/**
 * @brief   Exten configuration.
 */
typedef struct {
  __IO uint32_t  CTR0;  /* 0x00 EXTEN control register 0. */
  __IO uint16_t  CTR1;  /* 0x04 EXTEN control register 1. */
} EXTEND_TypeDef;

/**
 * @brief   QSPI1.
 */
typedef struct {
  __IO uint32_t  CR;  /* 0x00 QSPI control register. */
  __IO uint32_t  DCR;  /* 0x04 QSPI device configuration register. */
  __I  uint32_t  SR;  /* 0x08 QSPI status register. */
  __IO uint32_t  FCR;  /* 0x0C QSPI flag clear register. */
  __IO uint32_t  DLR;  /* 0x10 QSPI data length register. */
  __IO uint32_t  CCR;  /* 0x14 QSPI communication configuration register. */
  __IO uint32_t  AR;  /* 0x18 QSPI address register. */
  __IO uint32_t  ABR;  /* 0x1C QSPI alternate bytes registers. */
  __IO uint32_t  DR;  /* 0x20 QSPI data register. */
  __IO uint32_t  PSMKR;  /* 0x24 QSPI polling status mask register. */
  __IO uint32_t  PSMAR;  /* 0x28 QSPI polling status match register. */
  __IO uint32_t  PIR;  /* 0x2C QSPI polling interval register. */
  __IO uint32_t  LPTR;  /* 0x30 QSPI low-power timeout register. */
} QSPI_TypeDef;

/**
 * @brief   Programmable protocol I/O microcontroller.
 */
typedef struct {
  __IO uint8_t   INDIR_PORT;  /* 0x00 Indirectly addressed data read/write ports. */
  __IO uint8_t   INDIR_PORT2;  /* 0x01 Indirectly addresses the data read/write port of 2. */
  __IO uint8_t   PRG_COUNT;  /* 0x02 Program counters for the low bytes of the PC. */
  __IO uint8_t   STATUS;  /* 0x03 Status registers. */
  __I  uint8_t   INDIR_ADDR;  /* 0x04 Indirectly addressed address registers. */
  __I  uint8_t   TMR0_COUNT;  /* 0x05 The counter register of timer 0. */
  __I  uint8_t   TMR0_CTRL;  /* 0x06 The control register of the timer. */
  __I  uint8_t   TMR0_INIT;  /* 0x07 The initial register of timer 0. */
  __IO uint8_t   BIT_CYCLE;  /* 0x08 Periodic registers for coded bits. */
  __I  uint8_t   INDIR_ADDR2;  /* 0x09 Address registers for indirect address 2. */
  __I  uint8_t   PORT_DIR;  /* 0x0A The port direction sets the register. */
  __I  uint8_t   PORT_IO;  /* 0x0B Port input and output registers. */
  __IO uint8_t   BIT_CONFIG;  /* 0x0C Coded bit configuration registers. */
       uint8_t   RESERVED0;
       uint16_t  RESERVED1;
       uint32_t  RESERVED2[3];
  __IO uint8_t   SYS_CFG;  /* 0x1C System configuration registers. */
  __IO uint8_t   CTRL_RD;  /* 0x1D The eMCU reads and writes and the host reads only the registers. */
  __IO uint8_t   CTRL_WR;  /* 0x1E The host reads and writes and the eMCU reads only registers. */
  __IO uint8_t   DATA_EXCH;  /* 0x1F Data exchange registers. */
  __IO uint8_t   DATA_REG[32];  /* 0x20 PIOC data registers 0-31. */
} PIOC_TypeDef;

/**
 * @brief   OPA configuration.
 */
typedef struct {
  __IO uint32_t  OPA_CFGR1;  /* 0x00 OPA configuration Register 1. */
  __IO uint32_t  OPA_CTLR1;  /* 0x04 OPA control register 1. */
  __IO uint32_t  OPA_CTLR2;  /* 0x08 OPA control register 2. */
  __IO uint32_t  CMP_CTLR;  /* 0x0C CMP control register. */
  __IO uint32_t  CMP_FILT;  /* 0x10 Comparator Filter Configuration Register. */
  __IO uint32_t  OPA_KEY;  /* 0x14 OPA unlock key Register. */
  __IO uint32_t  CMP_KEY;  /* 0x18 CMP unlock key Register. */
  __IO uint32_t  OPCM_SR;  /* 0x1C OPA and CMP Status Registers. */
} OPA_TypeDef;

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
} USB_USB_TypeDef;

/**
 * @brief   Flexible static memory controller.
 */
typedef struct {
  __IO uint32_t  BCR1;  /* 0x00 SRAM/NOR-Flash chip-select control register 1. */
  __IO uint32_t  BTR1;  /* 0x04 SRAM/NOR-Flash chip-select timing register 1. */
       uint32_t  RESERVED0[22];
  __IO uint32_t  PCR2;  /* 0x60 PC Card/NAND Flash control register 2. */
  __IO uint32_t  SR2;  /* 0x64 FIFO status and interrupt register 2. */
  __IO uint32_t  PMEM2;  /* 0x68 Common memory space timing register 2. */
  __IO uint32_t  PATT2;  /* 0x6C Attribute memory space timing register 2. */
       uint32_t  RESERVED1;
  __I  uint32_t  ECCR2;  /* 0x74 ECC result register 2. */
       uint32_t  RESERVED2[35];
  __IO uint32_t  BWTR1;  /* 0x104 SRAM/NOR-Flash write timing registers 1. */
} FSMC_TypeDef;

/*===========================================================================*/
/* Peripherals.                                                              */
/*===========================================================================*/

#define TIM2_BASE                               0x40000000U
#define TIM3_BASE                               0x40000400U
#define TIM4_BASE                               0x40000800U
#define USART6_BASE                             0x40001800U
#define USART7_BASE                             0x40001C00U
#define USART8_BASE                             0x40002000U
#define RTC_BASE                                0x40002800U
#define WWDG_BASE                               0x40002C00U
#define IWDG_BASE                               0x40003000U
#define SPI2_BASE                               0x40003800U
#define USART2_BASE                             0x40004400U
#define USART3_BASE                             0x40004800U
#define USART4_BASE                             0x40004C00U
#define USART5_BASE                             0x40005000U
#define I2C1_BASE                               0x40005400U
#define I2C2_BASE                               0x40005800U
#define CAN1_BASE                               0x40006400U
#define PWR_BASE                                0x40007000U
#define AFIO_BASE                               0x40010000U
#define EXTI_BASE                               0x40010400U
#define GPIOA_BASE                              0x40010800U
#define GPIOB_BASE                              0x40010C00U
#define GPIOC_BASE                              0x40011000U
#define GPIOD_BASE                              0x40011400U
#define GPIOE_BASE                              0x40011800U
#define ADC1_BASE                               0x40012400U
#define TIM1_BASE                               0x40012C00U
#define SPI1_BASE                               0x40013000U
#define USART1_BASE                             0x40013800U
#define DMA1_BASE                               0x40020000U
#define DMA2_BASE                               0x40020400U
#define RCC_BASE                                0x40021000U
#define FLASH_BASE                              0x40022000U
#define CRC_BASE                                0x40023000U
#define USBHS_BASE                              0x40023400U
#define EXTEND_BASE                             0x40023800U
#define QSPI1_BASE                              0x40024C00U
#define PIOC_BASE                               0x40025C00U
#define OPA_BASE                                0x40026000U
#define USBPD_BASE                              0x40027000U
#define USBFS_BASE                              0x50000000U
#define FSMC_BASE                               0xA0000000U

#define TIM2                                    ((GPTM_TypeDef *)TIM2_BASE)
#define TIM3                                    ((GPTM_TypeDef *)TIM3_BASE)
#define TIM4                                    ((GPTM32_TypeDef *)TIM4_BASE)
#define USART6                                  ((USART_TypeDef *)USART6_BASE)
#define USART7                                  ((USART_TypeDef *)USART7_BASE)
#define USART8                                  ((USART_TypeDef *)USART8_BASE)
#define RTC                                     ((RTC_TypeDef *)RTC_BASE)
#define WWDG                                    ((WWDG_TypeDef *)WWDG_BASE)
#define IWDG                                    ((IWDG_TypeDef *)IWDG_BASE)
#define SPI2                                    ((SPI_TypeDef *)SPI2_BASE)
#define USART2                                  ((USART_TypeDef *)USART2_BASE)
#define USART3                                  ((USART_TypeDef *)USART3_BASE)
#define USART4                                  ((USART_TypeDef *)USART4_BASE)
#define USART5                                  ((USART_TypeDef *)USART5_BASE)
#define I2C1                                    ((I2C_TypeDef *)I2C1_BASE)
#define I2C2                                    ((I2C_TypeDef *)I2C2_BASE)
#define CAN1                                    ((CAN_TypeDef *)CAN1_BASE)
#define PWR                                     ((PWR_TypeDef *)PWR_BASE)
#define AFIO                                    ((AFIO_TypeDef *)AFIO_BASE)
#define EXTI                                    ((EXTI_TypeDef *)EXTI_BASE)
#define GPIOA                                   ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB                                   ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC                                   ((GPIO_TypeDef *)GPIOC_BASE)
#define GPIOD                                   ((GPIO_TypeDef *)GPIOD_BASE)
#define GPIOE                                   ((GPIO_TypeDef *)GPIOE_BASE)
#define ADC1                                    ((ADC_TypeDef *)ADC1_BASE)
#define TIM1                                    ((ADTM_TypeDef *)TIM1_BASE)
#define SPI1                                    ((SPI_TypeDef *)SPI1_BASE)
#define USART1                                  ((USART_TypeDef *)USART1_BASE)
#define DMA1                                    ((DMA_TypeDef *)DMA1_BASE)
#define DMA2                                    ((DMA_TypeDef *)DMA2_BASE)
#define RCC                                     ((RCC_TypeDef *)RCC_BASE)
#define FLASH                                   ((FLASH_TypeDef *)FLASH_BASE)
#define CRC                                     ((CRC_TypeDef *)CRC_BASE)
#define USBHS                                   ((USBHS_USB_TypeDef *)USBHS_BASE)
#define EXTEND                                  ((EXTEND_TypeDef *)EXTEND_BASE)
#define QSPI1                                   ((QSPI_TypeDef *)QSPI1_BASE)
#define PIOC                                    ((PIOC_TypeDef *)PIOC_BASE)
#define OPA                                     ((OPA_TypeDef *)OPA_BASE)
#define USBPD                                   ((USBPD_TypeDef *)USBPD_BASE)
#define USBFS                                   ((USB_USB_TypeDef *)USBFS_BASE)
#define FSMC                                    ((FSMC_TypeDef *)FSMC_BASE)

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
/* ADC (v205) fields.                                                        */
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
#define ADC_CTLR1_AWDCH_Msk                     (0x1FU << ADC_CTLR1_AWDCH_Pos)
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
#define ADC_CTLR1_BUFEN_Pos                     26U
#define ADC_CTLR1_BUFEN_Msk                     (0x1U << ADC_CTLR1_BUFEN_Pos)
#define ADC_CTLR1_BUFEN                         ADC_CTLR1_BUFEN_Msk
#define ADC_CTLR1_PGA_Pos                       27U
#define ADC_CTLR1_PGA_Msk                       (0x3U << ADC_CTLR1_PGA_Pos)
#define ADC_CTLR1_PGA                           ADC_CTLR1_PGA_Msk
#define ADC_CTLR1_AWDRST_EN_Pos                 30U
#define ADC_CTLR1_AWDRST_EN_Msk                 (0x1U << ADC_CTLR1_AWDRST_EN_Pos)
#define ADC_CTLR1_AWDRST_EN                     ADC_CTLR1_AWDRST_EN_Msk
#define ADC_CTLR1_SWDIS_Pos                     31U
#define ADC_CTLR1_SWDIS_Msk                     (0x1U << ADC_CTLR1_SWDIS_Pos)
#define ADC_CTLR1_SWDIS                         ADC_CTLR1_SWDIS_Msk

/* ADC_CTLR2 */
#define ADC_CTLR2_ADON_Pos                      0U
#define ADC_CTLR2_ADON_Msk                      (0x1U << ADC_CTLR2_ADON_Pos)
#define ADC_CTLR2_ADON                          ADC_CTLR2_ADON_Msk
#define ADC_CTLR2_CONT_Pos                      1U
#define ADC_CTLR2_CONT_Msk                      (0x1U << ADC_CTLR2_CONT_Pos)
#define ADC_CTLR2_CONT                          ADC_CTLR2_CONT_Msk
#define ADC_CTLR2_CAL_Pos                       2U
#define ADC_CTLR2_CAL_Msk                       (0x1U << ADC_CTLR2_CAL_Pos)
#define ADC_CTLR2_CAL                           ADC_CTLR2_CAL_Msk
#define ADC_CTLR2_RSTCAL_Pos                    3U
#define ADC_CTLR2_RSTCAL_Msk                    (0x1U << ADC_CTLR2_RSTCAL_Pos)
#define ADC_CTLR2_RSTCAL                        ADC_CTLR2_RSTCAL_Msk
#define ADC_CTLR2_OPAREGU_Pos                   4U
#define ADC_CTLR2_OPAREGU_Msk                   (0x1U << ADC_CTLR2_OPAREGU_Pos)
#define ADC_CTLR2_OPAREGU                       ADC_CTLR2_OPAREGU_Msk
#define ADC_CTLR2_OPAINJE_Pos                   5U
#define ADC_CTLR2_OPAINJE_Msk                   (0x1U << ADC_CTLR2_OPAINJE_Pos)
#define ADC_CTLR2_OPAINJE                       ADC_CTLR2_OPAINJE_Msk
#define ADC_CTLR2_DMA_Pos                       8U
#define ADC_CTLR2_DMA_Msk                       (0x1U << ADC_CTLR2_DMA_Pos)
#define ADC_CTLR2_DMA                           ADC_CTLR2_DMA_Msk
#define ADC_CTLR2_ALIGN_Pos                     11U
#define ADC_CTLR2_ALIGN_Msk                     (0x1U << ADC_CTLR2_ALIGN_Pos)
#define ADC_CTLR2_ALIGN                         ADC_CTLR2_ALIGN_Msk
#define ADC_CTLR2_JEXTSEL_Pos                   12U
#define ADC_CTLR2_JEXTSEL_Msk                   (0x7U << ADC_CTLR2_JEXTSEL_Pos)
#define ADC_CTLR2_JEXTSEL                       ADC_CTLR2_JEXTSEL_Msk
#define ADC_CTLR2_JEXTTRIG_Pos                  15U
#define ADC_CTLR2_JEXTTRIG_Msk                  (0x1U << ADC_CTLR2_JEXTTRIG_Pos)
#define ADC_CTLR2_JEXTTRIG                      ADC_CTLR2_JEXTTRIG_Msk
#define ADC_CTLR2_EXTSEL_Pos                    17U
#define ADC_CTLR2_EXTSEL_Msk                    (0x7U << ADC_CTLR2_EXTSEL_Pos)
#define ADC_CTLR2_EXTSEL                        ADC_CTLR2_EXTSEL_Msk
#define ADC_CTLR2_EXTTRIG_Pos                   20U
#define ADC_CTLR2_EXTTRIG_Msk                   (0x1U << ADC_CTLR2_EXTTRIG_Pos)
#define ADC_CTLR2_EXTTRIG                       ADC_CTLR2_EXTTRIG_Msk
#define ADC_CTLR2_JSWSTART_Pos                  21U
#define ADC_CTLR2_JSWSTART_Msk                  (0x1U << ADC_CTLR2_JSWSTART_Pos)
#define ADC_CTLR2_JSWSTART                      ADC_CTLR2_JSWSTART_Msk
#define ADC_CTLR2_RSWSTART_Pos                  22U
#define ADC_CTLR2_RSWSTART_Msk                  (0x1U << ADC_CTLR2_RSWSTART_Pos)
#define ADC_CTLR2_RSWSTART                      ADC_CTLR2_RSWSTART_Msk
#define ADC_CTLR2_TSVREFE_Pos                   23U
#define ADC_CTLR2_TSVREFE_Msk                   (0x1U << ADC_CTLR2_TSVREFE_Pos)
#define ADC_CTLR2_TSVREFE                       ADC_CTLR2_TSVREFE_Msk
#define ADC_CTLR2_INJESEL_Pos                   24U
#define ADC_CTLR2_INJESEL_Msk                   (0x1U << ADC_CTLR2_INJESEL_Pos)
#define ADC_CTLR2_INJESEL                       ADC_CTLR2_INJESEL_Msk
#define ADC_CTLR2_REGUSEL_Pos                   25U
#define ADC_CTLR2_REGUSEL_Msk                   (0x1U << ADC_CTLR2_REGUSEL_Pos)
#define ADC_CTLR2_REGUSEL                       ADC_CTLR2_REGUSEL_Msk

/* ADC_SAMPTR1 */
#define ADC_SAMPTR1_SMP10_Pos                   0U
#define ADC_SAMPTR1_SMP10_Msk                   (0x7U << ADC_SAMPTR1_SMP10_Pos)
#define ADC_SAMPTR1_SMP10                       ADC_SAMPTR1_SMP10_Msk
#define ADC_SAMPTR1_SMP11_Pos                   3U
#define ADC_SAMPTR1_SMP11_Msk                   (0x7U << ADC_SAMPTR1_SMP11_Pos)
#define ADC_SAMPTR1_SMP11                       ADC_SAMPTR1_SMP11_Msk
#define ADC_SAMPTR1_SMP12_Pos                   6U
#define ADC_SAMPTR1_SMP12_Msk                   (0x7U << ADC_SAMPTR1_SMP12_Pos)
#define ADC_SAMPTR1_SMP12                       ADC_SAMPTR1_SMP12_Msk
#define ADC_SAMPTR1_SMP13_Pos                   9U
#define ADC_SAMPTR1_SMP13_Msk                   (0x7U << ADC_SAMPTR1_SMP13_Pos)
#define ADC_SAMPTR1_SMP13                       ADC_SAMPTR1_SMP13_Msk
#define ADC_SAMPTR1_SMP14_Pos                   12U
#define ADC_SAMPTR1_SMP14_Msk                   (0x7U << ADC_SAMPTR1_SMP14_Pos)
#define ADC_SAMPTR1_SMP14                       ADC_SAMPTR1_SMP14_Msk
#define ADC_SAMPTR1_SMP15_Pos                   15U
#define ADC_SAMPTR1_SMP15_Msk                   (0x7U << ADC_SAMPTR1_SMP15_Pos)
#define ADC_SAMPTR1_SMP15                       ADC_SAMPTR1_SMP15_Msk
#define ADC_SAMPTR1_SMP16_Pos                   18U
#define ADC_SAMPTR1_SMP16_Msk                   (0x7U << ADC_SAMPTR1_SMP16_Pos)
#define ADC_SAMPTR1_SMP16                       ADC_SAMPTR1_SMP16_Msk
#define ADC_SAMPTR1_SMP17_Pos                   21U
#define ADC_SAMPTR1_SMP17_Msk                   (0x7U << ADC_SAMPTR1_SMP17_Pos)
#define ADC_SAMPTR1_SMP17                       ADC_SAMPTR1_SMP17_Msk
#define ADC_SAMPTR1_SMP18_Pos                   24U
#define ADC_SAMPTR1_SMP18_Msk                   (0x7U << ADC_SAMPTR1_SMP18_Pos)
#define ADC_SAMPTR1_SMP18                       ADC_SAMPTR1_SMP18_Msk

/* ADC_SAMPTR2 */
#define ADC_SAMPTR2_SMP0_Pos                    0U
#define ADC_SAMPTR2_SMP0_Msk                    (0x7U << ADC_SAMPTR2_SMP0_Pos)
#define ADC_SAMPTR2_SMP0                        ADC_SAMPTR2_SMP0_Msk
#define ADC_SAMPTR2_SMP1_Pos                    3U
#define ADC_SAMPTR2_SMP1_Msk                    (0x7U << ADC_SAMPTR2_SMP1_Pos)
#define ADC_SAMPTR2_SMP1                        ADC_SAMPTR2_SMP1_Msk
#define ADC_SAMPTR2_SMP2_Pos                    6U
#define ADC_SAMPTR2_SMP2_Msk                    (0x7U << ADC_SAMPTR2_SMP2_Pos)
#define ADC_SAMPTR2_SMP2                        ADC_SAMPTR2_SMP2_Msk
#define ADC_SAMPTR2_SMP3_Pos                    9U
#define ADC_SAMPTR2_SMP3_Msk                    (0x7U << ADC_SAMPTR2_SMP3_Pos)
#define ADC_SAMPTR2_SMP3                        ADC_SAMPTR2_SMP3_Msk
#define ADC_SAMPTR2_SMP4_Pos                    12U
#define ADC_SAMPTR2_SMP4_Msk                    (0x7U << ADC_SAMPTR2_SMP4_Pos)
#define ADC_SAMPTR2_SMP4                        ADC_SAMPTR2_SMP4_Msk
#define ADC_SAMPTR2_SMP5_Pos                    15U
#define ADC_SAMPTR2_SMP5_Msk                    (0x7U << ADC_SAMPTR2_SMP5_Pos)
#define ADC_SAMPTR2_SMP5                        ADC_SAMPTR2_SMP5_Msk
#define ADC_SAMPTR2_SMP6_Pos                    18U
#define ADC_SAMPTR2_SMP6_Msk                    (0x7U << ADC_SAMPTR2_SMP6_Pos)
#define ADC_SAMPTR2_SMP6                        ADC_SAMPTR2_SMP6_Msk
#define ADC_SAMPTR2_SMP7_Pos                    21U
#define ADC_SAMPTR2_SMP7_Msk                    (0x7U << ADC_SAMPTR2_SMP7_Pos)
#define ADC_SAMPTR2_SMP7                        ADC_SAMPTR2_SMP7_Msk
#define ADC_SAMPTR2_SMP8_Pos                    24U
#define ADC_SAMPTR2_SMP8_Msk                    (0x7U << ADC_SAMPTR2_SMP8_Pos)
#define ADC_SAMPTR2_SMP8                        ADC_SAMPTR2_SMP8_Msk
#define ADC_SAMPTR2_SMP9_Pos                    27U
#define ADC_SAMPTR2_SMP9_Msk                    (0x7U << ADC_SAMPTR2_SMP9_Pos)
#define ADC_SAMPTR2_SMP9                        ADC_SAMPTR2_SMP9_Msk

/* ADC_IOFR1 */
#define ADC_IOFR1_JOFFSET1_Pos                  0U
#define ADC_IOFR1_JOFFSET1_Msk                  (0xFFFU << ADC_IOFR1_JOFFSET1_Pos)
#define ADC_IOFR1_JOFFSET1                      ADC_IOFR1_JOFFSET1_Msk

/* ADC_IOFR2 */
#define ADC_IOFR2_JOFFSET2_Pos                  0U
#define ADC_IOFR2_JOFFSET2_Msk                  (0xFFFU << ADC_IOFR2_JOFFSET2_Pos)
#define ADC_IOFR2_JOFFSET2                      ADC_IOFR2_JOFFSET2_Msk

/* ADC_IOFR3 */
#define ADC_IOFR3_JOFFSET3_Pos                  0U
#define ADC_IOFR3_JOFFSET3_Msk                  (0xFFFU << ADC_IOFR3_JOFFSET3_Pos)
#define ADC_IOFR3_JOFFSET3                      ADC_IOFR3_JOFFSET3_Msk

/* ADC_IOFR4 */
#define ADC_IOFR4_JOFFSET4_Pos                  0U
#define ADC_IOFR4_JOFFSET4_Msk                  (0xFFFU << ADC_IOFR4_JOFFSET4_Pos)
#define ADC_IOFR4_JOFFSET4                      ADC_IOFR4_JOFFSET4_Msk

/* ADC_WDHTR */
#define ADC_WDHTR_HT_Pos                        0U
#define ADC_WDHTR_HT_Msk                        (0xFFFU << ADC_WDHTR_HT_Pos)
#define ADC_WDHTR_HT                            ADC_WDHTR_HT_Msk

/* ADC_WDLTR */
#define ADC_WDLTR_LT_Pos                        0U
#define ADC_WDLTR_LT_Msk                        (0xFFFU << ADC_WDLTR_LT_Pos)
#define ADC_WDLTR_LT                            ADC_WDLTR_LT_Msk

/* ADC_RSQR1 */
#define ADC_RSQR1_SQ13_Pos                      0U
#define ADC_RSQR1_SQ13_Msk                      (0x1FU << ADC_RSQR1_SQ13_Pos)
#define ADC_RSQR1_SQ13                          ADC_RSQR1_SQ13_Msk
#define ADC_RSQR1_SQ14_Pos                      5U
#define ADC_RSQR1_SQ14_Msk                      (0x1FU << ADC_RSQR1_SQ14_Pos)
#define ADC_RSQR1_SQ14                          ADC_RSQR1_SQ14_Msk
#define ADC_RSQR1_SQ15_Pos                      10U
#define ADC_RSQR1_SQ15_Msk                      (0x1FU << ADC_RSQR1_SQ15_Pos)
#define ADC_RSQR1_SQ15                          ADC_RSQR1_SQ15_Msk
#define ADC_RSQR1_SQ16_Pos                      15U
#define ADC_RSQR1_SQ16_Msk                      (0x1FU << ADC_RSQR1_SQ16_Pos)
#define ADC_RSQR1_SQ16                          ADC_RSQR1_SQ16_Msk
#define ADC_RSQR1_L_Pos                         20U
#define ADC_RSQR1_L_Msk                         (0xFU << ADC_RSQR1_L_Pos)
#define ADC_RSQR1_L                             ADC_RSQR1_L_Msk

/* ADC_RSQR2 */
#define ADC_RSQR2_SQ7_Pos                       0U
#define ADC_RSQR2_SQ7_Msk                       (0x1FU << ADC_RSQR2_SQ7_Pos)
#define ADC_RSQR2_SQ7                           ADC_RSQR2_SQ7_Msk
#define ADC_RSQR2_SQ8_Pos                       5U
#define ADC_RSQR2_SQ8_Msk                       (0x1FU << ADC_RSQR2_SQ8_Pos)
#define ADC_RSQR2_SQ8                           ADC_RSQR2_SQ8_Msk
#define ADC_RSQR2_SQ9_Pos                       10U
#define ADC_RSQR2_SQ9_Msk                       (0x1FU << ADC_RSQR2_SQ9_Pos)
#define ADC_RSQR2_SQ9                           ADC_RSQR2_SQ9_Msk
#define ADC_RSQR2_SQ10_Pos                      15U
#define ADC_RSQR2_SQ10_Msk                      (0x1FU << ADC_RSQR2_SQ10_Pos)
#define ADC_RSQR2_SQ10                          ADC_RSQR2_SQ10_Msk
#define ADC_RSQR2_SQ11_Pos                      20U
#define ADC_RSQR2_SQ11_Msk                      (0x1FU << ADC_RSQR2_SQ11_Pos)
#define ADC_RSQR2_SQ11                          ADC_RSQR2_SQ11_Msk
#define ADC_RSQR2_SQ12_Pos                      25U
#define ADC_RSQR2_SQ12_Msk                      (0x1FU << ADC_RSQR2_SQ12_Pos)
#define ADC_RSQR2_SQ12                          ADC_RSQR2_SQ12_Msk

/* ADC_RSQR3 */
#define ADC_RSQR3_SQ1_Pos                       0U
#define ADC_RSQR3_SQ1_Msk                       (0x1FU << ADC_RSQR3_SQ1_Pos)
#define ADC_RSQR3_SQ1                           ADC_RSQR3_SQ1_Msk
#define ADC_RSQR3_SQ2_Pos                       5U
#define ADC_RSQR3_SQ2_Msk                       (0x1FU << ADC_RSQR3_SQ2_Pos)
#define ADC_RSQR3_SQ2                           ADC_RSQR3_SQ2_Msk
#define ADC_RSQR3_SQ3_Pos                       10U
#define ADC_RSQR3_SQ3_Msk                       (0x1FU << ADC_RSQR3_SQ3_Pos)
#define ADC_RSQR3_SQ3                           ADC_RSQR3_SQ3_Msk
#define ADC_RSQR3_SQ4_Pos                       15U
#define ADC_RSQR3_SQ4_Msk                       (0x1FU << ADC_RSQR3_SQ4_Pos)
#define ADC_RSQR3_SQ4                           ADC_RSQR3_SQ4_Msk
#define ADC_RSQR3_SQ5_Pos                       20U
#define ADC_RSQR3_SQ5_Msk                       (0x1FU << ADC_RSQR3_SQ5_Pos)
#define ADC_RSQR3_SQ5                           ADC_RSQR3_SQ5_Msk
#define ADC_RSQR3_SQ6_Pos                       25U
#define ADC_RSQR3_SQ6_Msk                       (0x1FU << ADC_RSQR3_SQ6_Pos)
#define ADC_RSQR3_SQ6                           ADC_RSQR3_SQ6_Msk

/* ADC_ISQR */
#define ADC_ISQR_JSQ1_Pos                       0U
#define ADC_ISQR_JSQ1_Msk                       (0x1FU << ADC_ISQR_JSQ1_Pos)
#define ADC_ISQR_JSQ1                           ADC_ISQR_JSQ1_Msk
#define ADC_ISQR_JSQ2_Pos                       5U
#define ADC_ISQR_JSQ2_Msk                       (0x1FU << ADC_ISQR_JSQ2_Pos)
#define ADC_ISQR_JSQ2                           ADC_ISQR_JSQ2_Msk
#define ADC_ISQR_JSQ3_Pos                       10U
#define ADC_ISQR_JSQ3_Msk                       (0x1FU << ADC_ISQR_JSQ3_Pos)
#define ADC_ISQR_JSQ3                           ADC_ISQR_JSQ3_Msk
#define ADC_ISQR_JSQ4_Pos                       15U
#define ADC_ISQR_JSQ4_Msk                       (0x1FU << ADC_ISQR_JSQ4_Pos)
#define ADC_ISQR_JSQ4                           ADC_ISQR_JSQ4_Msk
#define ADC_ISQR_JL_Pos                         20U
#define ADC_ISQR_JL_Msk                         (0x3U << ADC_ISQR_JL_Pos)
#define ADC_ISQR_JL                             ADC_ISQR_JL_Msk

/* ADC_IDATAR1_CHGOFFSET */
#define ADC_IDATAR1_CHGOFFSET_IDATA_Pos         0U
#define ADC_IDATAR1_CHGOFFSET_IDATA_Msk         (0xFFFFU << ADC_IDATAR1_CHGOFFSET_IDATA_Pos)
#define ADC_IDATAR1_CHGOFFSET_IDATA             ADC_IDATAR1_CHGOFFSET_IDATA_Msk

/* ADC_IDATAR2 */
#define ADC_IDATAR2_JDATA_Pos                   0U
#define ADC_IDATAR2_JDATA_Msk                   (0xFFFFU << ADC_IDATAR2_JDATA_Pos)
#define ADC_IDATAR2_JDATA                       ADC_IDATAR2_JDATA_Msk

/* ADC_IDATAR3 */
#define ADC_IDATAR3_JDATA_Pos                   0U
#define ADC_IDATAR3_JDATA_Msk                   (0xFFFFU << ADC_IDATAR3_JDATA_Pos)
#define ADC_IDATAR3_JDATA                       ADC_IDATAR3_JDATA_Msk

/* ADC_IDATAR4 */
#define ADC_IDATAR4_JDATA_Pos                   0U
#define ADC_IDATAR4_JDATA_Msk                   (0xFFFFU << ADC_IDATAR4_JDATA_Pos)
#define ADC_IDATAR4_JDATA                       ADC_IDATAR4_JDATA_Msk

/* ADC_RDATAR */
#define ADC_RDATAR_DATA_Pos                     0U
#define ADC_RDATAR_DATA_Msk                     (0xFFFFU << ADC_RDATAR_DATA_Pos)
#define ADC_RDATAR_DATA                         ADC_RDATAR_DATA_Msk

/* ADC_TKEY_CTLR */
#define ADC_TKEY_CTLR_TKEN_Pos                  0U
#define ADC_TKEY_CTLR_TKEN_Msk                  (0x1U << ADC_TKEY_CTLR_TKEN_Pos)
#define ADC_TKEY_CTLR_TKEN                      ADC_TKEY_CTLR_TKEN_Msk
#define ADC_TKEY_CTLR_ITUNE_Pos                 1U
#define ADC_TKEY_CTLR_ITUNE_Msk                 (0x1U << ADC_TKEY_CTLR_ITUNE_Pos)
#define ADC_TKEY_CTLR_ITUNE                     ADC_TKEY_CTLR_ITUNE_Msk
#define ADC_TKEY_CTLR_MODE_Pos                  2U
#define ADC_TKEY_CTLR_MODE_Msk                  (0x1U << ADC_TKEY_CTLR_MODE_Pos)
#define ADC_TKEY_CTLR_MODE                      ADC_TKEY_CTLR_MODE_Msk
#define ADC_TKEY_CTLR_CHSEL_Pos                 3U
#define ADC_TKEY_CTLR_CHSEL_Msk                 (0x1U << ADC_TKEY_CTLR_CHSEL_Pos)
#define ADC_TKEY_CTLR_CHSEL                     ADC_TKEY_CTLR_CHSEL_Msk
#define ADC_TKEY_CTLR_TKACT_Pos                 8U
#define ADC_TKEY_CTLR_TKACT_Msk                 (0x1U << ADC_TKEY_CTLR_TKACT_Pos)
#define ADC_TKEY_CTLR_TKACT                     ADC_TKEY_CTLR_TKACT_Msk
#define ADC_TKEY_CTLR_SCANIE_Pos                10U
#define ADC_TKEY_CTLR_SCANIE_Msk                (0x1U << ADC_TKEY_CTLR_SCANIE_Pos)
#define ADC_TKEY_CTLR_SCANIE                    ADC_TKEY_CTLR_SCANIE_Msk
#define ADC_TKEY_CTLR_SCANEN_Pos                11U
#define ADC_TKEY_CTLR_SCANEN_Msk                (0x1U << ADC_TKEY_CTLR_SCANEN_Pos)
#define ADC_TKEY_CTLR_SCANEN                    ADC_TKEY_CTLR_SCANEN_Msk
#define ADC_TKEY_CTLR_SCANNUM_Pos               12U
#define ADC_TKEY_CTLR_SCANNUM_Msk               (0xFU << ADC_TKEY_CTLR_SCANNUM_Pos)
#define ADC_TKEY_CTLR_SCANNUM                   ADC_TKEY_CTLR_SCANNUM_Msk

/* ADC_TKEY_TRANS_CFG */
#define ADC_TKEY_TRANS_CFG_TRANSCC_Pos          0U
#define ADC_TKEY_TRANS_CFG_TRANSCC_Msk          (0x7U << ADC_TKEY_TRANS_CFG_TRANSCC_Pos)
#define ADC_TKEY_TRANS_CFG_TRANSCC              ADC_TKEY_TRANS_CFG_TRANSCC_Msk
#define ADC_TKEY_TRANS_CFG_TRANSN_Pos           3U
#define ADC_TKEY_TRANS_CFG_TRANSN_Msk           (0x3FFU << ADC_TKEY_TRANS_CFG_TRANSN_Pos)
#define ADC_TKEY_TRANS_CFG_TRANSN               ADC_TKEY_TRANS_CFG_TRANSN_Msk
#define ADC_TKEY_TRANS_CFG_TKSW_Pos             13U
#define ADC_TKEY_TRANS_CFG_TKSW_Msk             (0x3U << ADC_TKEY_TRANS_CFG_TKSW_Pos)
#define ADC_TKEY_TRANS_CFG_TKSW                 ADC_TKEY_TRANS_CFG_TKSW_Msk

/* ADC_TKEY_CAP_CFG */
#define ADC_TKEY_CAP_CFG_SELCX_Pos              0U
#define ADC_TKEY_CAP_CFG_SELCX_Msk              (0xFU << ADC_TKEY_CAP_CFG_SELCX_Pos)
#define ADC_TKEY_CAP_CFG_SELCX                  ADC_TKEY_CAP_CFG_SELCX_Msk
#define ADC_TKEY_CAP_CFG_SELCS_Pos              4U
#define ADC_TKEY_CAP_CFG_SELCS_Msk              (0xFFFFU << ADC_TKEY_CAP_CFG_SELCS_Pos)
#define ADC_TKEY_CAP_CFG_SELCS                  ADC_TKEY_CAP_CFG_SELCS_Msk

/* ADC_TKEY_DRV_CFG */
#define ADC_TKEY_DRV_CFG_DRVEN_Pos              0U
#define ADC_TKEY_DRV_CFG_DRVEN_Msk              (0x1U << ADC_TKEY_DRV_CFG_DRVEN_Pos)
#define ADC_TKEY_DRV_CFG_DRVEN                  ADC_TKEY_DRV_CFG_DRVEN_Msk
#define ADC_TKEY_DRV_CFG_DRVOUTSEL_Pos          16U
#define ADC_TKEY_DRV_CFG_DRVOUTSEL_Msk          (0xFFFFU << ADC_TKEY_DRV_CFG_DRVOUTSEL_Pos)
#define ADC_TKEY_DRV_CFG_DRVOUTSEL              ADC_TKEY_DRV_CFG_DRVOUTSEL_Msk

/* ADC_TKEY_CDCC */
#define ADC_TKEY_CDCC_TKCD_Pos                  0U
#define ADC_TKEY_CDCC_TKCD_Msk                  (0x7FFU << ADC_TKEY_CDCC_TKCD_Pos)
#define ADC_TKEY_CDCC_TKCD                      ADC_TKEY_CDCC_TKCD_Msk
#define ADC_TKEY_CDCC_TKCC_Pos                  16U
#define ADC_TKEY_CDCC_TKCC_Msk                  (0x7FFU << ADC_TKEY_CDCC_TKCC_Pos)
#define ADC_TKEY_CDCC_TKCC                      ADC_TKEY_CDCC_TKCC_Msk

/* ADC_TKEY_SR */
#define ADC_TKEY_SR_SCANIF_Pos                  0U
#define ADC_TKEY_SR_SCANIF_Msk                  (0x1U << ADC_TKEY_SR_SCANIF_Pos)
#define ADC_TKEY_SR_SCANIF                      ADC_TKEY_SR_SCANIF_Msk

/*===========================================================================*/
/* AFIO (v205) fields.                                                       */
/*===========================================================================*/

/* AFIO_ECR */
#define AFIO_ECR_PIN_Pos                        0U
#define AFIO_ECR_PIN_Msk                        (0xFU << AFIO_ECR_PIN_Pos)
#define AFIO_ECR_PIN                            AFIO_ECR_PIN_Msk
#define AFIO_ECR_PORT_Pos                       4U
#define AFIO_ECR_PORT_Msk                       (0x7U << AFIO_ECR_PORT_Pos)
#define AFIO_ECR_PORT                           AFIO_ECR_PORT_Msk
#define AFIO_ECR_EVOE_Pos                       7U
#define AFIO_ECR_EVOE_Msk                       (0x1U << AFIO_ECR_EVOE_Pos)
#define AFIO_ECR_EVOE                           AFIO_ECR_EVOE_Msk

/* AFIO_PCFR1 */
#define AFIO_PCFR1_PD0PD1_RM_Pos                15U
#define AFIO_PCFR1_PD0PD1_RM_Msk                (0x1U << AFIO_PCFR1_PD0PD1_RM_Pos)
#define AFIO_PCFR1_PD0PD1_RM                    AFIO_PCFR1_PD0PD1_RM_Msk
#define AFIO_PCFR1_SW_CFG_Pos                   24U
#define AFIO_PCFR1_SW_CFG_Msk                   (0x7U << AFIO_PCFR1_SW_CFG_Pos)
#define AFIO_PCFR1_SW_CFG                       AFIO_PCFR1_SW_CFG_Msk
#define AFIO_PCFR1_TIM1_CAP_RM_Pos              31U
#define AFIO_PCFR1_TIM1_CAP_RM_Msk              (0x1U << AFIO_PCFR1_TIM1_CAP_RM_Pos)
#define AFIO_PCFR1_TIM1_CAP_RM                  AFIO_PCFR1_TIM1_CAP_RM_Msk

/* AFIO_EXTICR */
#define AFIO_EXTICR_EXTI_Pos(n)                 (0U + ((n) * 4U))
#define AFIO_EXTICR_EXTI_Msk(n)                 (0xFU << AFIO_EXTICR_EXTI_Pos(n))

/* AFIO_CR */
#define AFIO_CR_USBPD_IN_HVT_Pos                9U
#define AFIO_CR_USBPD_IN_HVT_Msk                (0x1U << AFIO_CR_USBPD_IN_HVT_Pos)
#define AFIO_CR_USBPD_IN_HVT                    AFIO_CR_USBPD_IN_HVT_Msk
#define AFIO_CR_UDP_BC_VSRC_Pos                 16U
#define AFIO_CR_UDP_BC_VSRC_Msk                 (0x1U << AFIO_CR_UDP_BC_VSRC_Pos)
#define AFIO_CR_UDP_BC_VSRC                     AFIO_CR_UDP_BC_VSRC_Msk
#define AFIO_CR_UDM_BC_VSRC_Pos                 17U
#define AFIO_CR_UDM_BC_VSRC_Msk                 (0x1U << AFIO_CR_UDM_BC_VSRC_Pos)
#define AFIO_CR_UDM_BC_VSRC                     AFIO_CR_UDM_BC_VSRC_Msk
#define AFIO_CR_UDP_BC_CMPE_Pos                 18U
#define AFIO_CR_UDP_BC_CMPE_Msk                 (0x1U << AFIO_CR_UDP_BC_CMPE_Pos)
#define AFIO_CR_UDP_BC_CMPE                     AFIO_CR_UDP_BC_CMPE_Msk
#define AFIO_CR_UDM_BC_CMPE_Pos                 19U
#define AFIO_CR_UDM_BC_CMPE_Msk                 (0x1U << AFIO_CR_UDM_BC_CMPE_Pos)
#define AFIO_CR_UDM_BC_CMPE                     AFIO_CR_UDM_BC_CMPE_Msk
#define AFIO_CR_UDP_BC_CMPO_Pos                 20U
#define AFIO_CR_UDP_BC_CMPO_Msk                 (0x1U << AFIO_CR_UDP_BC_CMPO_Pos)
#define AFIO_CR_UDP_BC_CMPO                     AFIO_CR_UDP_BC_CMPO_Msk
#define AFIO_CR_UDM_BC_CMPO_Pos                 21U
#define AFIO_CR_UDM_BC_CMPO_Msk                 (0x1U << AFIO_CR_UDM_BC_CMPO_Pos)
#define AFIO_CR_UDM_BC_CMPO                     AFIO_CR_UDM_BC_CMPO_Msk

/* AFIO_GPIO_AFLR */
#define AFIO_GPIO_AFLR_AFR0_Pos                 0U
#define AFIO_GPIO_AFLR_AFR0_Msk                 (0xFU << AFIO_GPIO_AFLR_AFR0_Pos)
#define AFIO_GPIO_AFLR_AFR0                     AFIO_GPIO_AFLR_AFR0_Msk
#define AFIO_GPIO_AFLR_AFR1_Pos                 4U
#define AFIO_GPIO_AFLR_AFR1_Msk                 (0xFU << AFIO_GPIO_AFLR_AFR1_Pos)
#define AFIO_GPIO_AFLR_AFR1                     AFIO_GPIO_AFLR_AFR1_Msk
#define AFIO_GPIO_AFLR_AFR2_Pos                 8U
#define AFIO_GPIO_AFLR_AFR2_Msk                 (0xFU << AFIO_GPIO_AFLR_AFR2_Pos)
#define AFIO_GPIO_AFLR_AFR2                     AFIO_GPIO_AFLR_AFR2_Msk
#define AFIO_GPIO_AFLR_AFR3_Pos                 12U
#define AFIO_GPIO_AFLR_AFR3_Msk                 (0xFU << AFIO_GPIO_AFLR_AFR3_Pos)
#define AFIO_GPIO_AFLR_AFR3                     AFIO_GPIO_AFLR_AFR3_Msk
#define AFIO_GPIO_AFLR_AFR4_Pos                 16U
#define AFIO_GPIO_AFLR_AFR4_Msk                 (0xFU << AFIO_GPIO_AFLR_AFR4_Pos)
#define AFIO_GPIO_AFLR_AFR4                     AFIO_GPIO_AFLR_AFR4_Msk
#define AFIO_GPIO_AFLR_AFR5_Pos                 20U
#define AFIO_GPIO_AFLR_AFR5_Msk                 (0xFU << AFIO_GPIO_AFLR_AFR5_Pos)
#define AFIO_GPIO_AFLR_AFR5                     AFIO_GPIO_AFLR_AFR5_Msk
#define AFIO_GPIO_AFLR_AFR6_Pos                 24U
#define AFIO_GPIO_AFLR_AFR6_Msk                 (0xFU << AFIO_GPIO_AFLR_AFR6_Pos)
#define AFIO_GPIO_AFLR_AFR6                     AFIO_GPIO_AFLR_AFR6_Msk
#define AFIO_GPIO_AFLR_AFR7_Pos                 28U
#define AFIO_GPIO_AFLR_AFR7_Msk                 (0xFU << AFIO_GPIO_AFLR_AFR7_Pos)
#define AFIO_GPIO_AFLR_AFR7                     AFIO_GPIO_AFLR_AFR7_Msk

/* AFIO_GPIO_AFHR */
#define AFIO_GPIO_AFHR_AFR8_Pos                 0U
#define AFIO_GPIO_AFHR_AFR8_Msk                 (0xFU << AFIO_GPIO_AFHR_AFR8_Pos)
#define AFIO_GPIO_AFHR_AFR8                     AFIO_GPIO_AFHR_AFR8_Msk
#define AFIO_GPIO_AFHR_AFR9_Pos                 4U
#define AFIO_GPIO_AFHR_AFR9_Msk                 (0xFU << AFIO_GPIO_AFHR_AFR9_Pos)
#define AFIO_GPIO_AFHR_AFR9                     AFIO_GPIO_AFHR_AFR9_Msk
#define AFIO_GPIO_AFHR_AFR10_Pos                8U
#define AFIO_GPIO_AFHR_AFR10_Msk                (0xFU << AFIO_GPIO_AFHR_AFR10_Pos)
#define AFIO_GPIO_AFHR_AFR10                    AFIO_GPIO_AFHR_AFR10_Msk
#define AFIO_GPIO_AFHR_AFR11_Pos                12U
#define AFIO_GPIO_AFHR_AFR11_Msk                (0xFU << AFIO_GPIO_AFHR_AFR11_Pos)
#define AFIO_GPIO_AFHR_AFR11                    AFIO_GPIO_AFHR_AFR11_Msk
#define AFIO_GPIO_AFHR_AFR12_Pos                16U
#define AFIO_GPIO_AFHR_AFR12_Msk                (0xFU << AFIO_GPIO_AFHR_AFR12_Pos)
#define AFIO_GPIO_AFHR_AFR12                    AFIO_GPIO_AFHR_AFR12_Msk
#define AFIO_GPIO_AFHR_AFR13_Pos                20U
#define AFIO_GPIO_AFHR_AFR13_Msk                (0xFU << AFIO_GPIO_AFHR_AFR13_Pos)
#define AFIO_GPIO_AFHR_AFR13                    AFIO_GPIO_AFHR_AFR13_Msk
#define AFIO_GPIO_AFHR_AFR14_Pos                24U
#define AFIO_GPIO_AFHR_AFR14_Msk                (0xFU << AFIO_GPIO_AFHR_AFR14_Pos)
#define AFIO_GPIO_AFHR_AFR14                    AFIO_GPIO_AFHR_AFR14_Msk
#define AFIO_GPIO_AFHR_AFR15_Pos                28U
#define AFIO_GPIO_AFHR_AFR15_Msk                (0xFU << AFIO_GPIO_AFHR_AFR15_Pos)
#define AFIO_GPIO_AFHR_AFR15                    AFIO_GPIO_AFHR_AFR15_Msk

/*===========================================================================*/
/* CAN (v205) fields.                                                        */
/*===========================================================================*/

/* CAN_CTLR */
#define CAN_CTLR_INRQ_Pos                       0U
#define CAN_CTLR_INRQ_Msk                       (0x1U << CAN_CTLR_INRQ_Pos)
#define CAN_CTLR_INRQ                           CAN_CTLR_INRQ_Msk
#define CAN_CTLR_SLEEP_Pos                      1U
#define CAN_CTLR_SLEEP_Msk                      (0x1U << CAN_CTLR_SLEEP_Pos)
#define CAN_CTLR_SLEEP                          CAN_CTLR_SLEEP_Msk
#define CAN_CTLR_TXFP_Pos                       2U
#define CAN_CTLR_TXFP_Msk                       (0x1U << CAN_CTLR_TXFP_Pos)
#define CAN_CTLR_TXFP                           CAN_CTLR_TXFP_Msk
#define CAN_CTLR_RFLM_Pos                       3U
#define CAN_CTLR_RFLM_Msk                       (0x1U << CAN_CTLR_RFLM_Pos)
#define CAN_CTLR_RFLM                           CAN_CTLR_RFLM_Msk
#define CAN_CTLR_NART_Pos                       4U
#define CAN_CTLR_NART_Msk                       (0x1U << CAN_CTLR_NART_Pos)
#define CAN_CTLR_NART                           CAN_CTLR_NART_Msk
#define CAN_CTLR_AWUM_Pos                       5U
#define CAN_CTLR_AWUM_Msk                       (0x1U << CAN_CTLR_AWUM_Pos)
#define CAN_CTLR_AWUM                           CAN_CTLR_AWUM_Msk
#define CAN_CTLR_ABOM_Pos                       6U
#define CAN_CTLR_ABOM_Msk                       (0x1U << CAN_CTLR_ABOM_Pos)
#define CAN_CTLR_ABOM                           CAN_CTLR_ABOM_Msk
#define CAN_CTLR_TTCM_Pos                       7U
#define CAN_CTLR_TTCM_Msk                       (0x1U << CAN_CTLR_TTCM_Pos)
#define CAN_CTLR_TTCM                           CAN_CTLR_TTCM_Msk
#define CAN_CTLR_RST_Pos                        15U
#define CAN_CTLR_RST_Msk                        (0x1U << CAN_CTLR_RST_Pos)
#define CAN_CTLR_RST                            CAN_CTLR_RST_Msk
#define CAN_CTLR_DBF_Pos                        16U
#define CAN_CTLR_DBF_Msk                        (0x1U << CAN_CTLR_DBF_Pos)
#define CAN_CTLR_DBF                            CAN_CTLR_DBF_Msk

/* CAN_STATR */
#define CAN_STATR_INAK_Pos                      0U
#define CAN_STATR_INAK_Msk                      (0x1U << CAN_STATR_INAK_Pos)
#define CAN_STATR_INAK                          CAN_STATR_INAK_Msk
#define CAN_STATR_SLAK_Pos                      1U
#define CAN_STATR_SLAK_Msk                      (0x1U << CAN_STATR_SLAK_Pos)
#define CAN_STATR_SLAK                          CAN_STATR_SLAK_Msk
#define CAN_STATR_ERRI_Pos                      2U
#define CAN_STATR_ERRI_Msk                      (0x1U << CAN_STATR_ERRI_Pos)
#define CAN_STATR_ERRI                          CAN_STATR_ERRI_Msk
#define CAN_STATR_WKUI_Pos                      3U
#define CAN_STATR_WKUI_Msk                      (0x1U << CAN_STATR_WKUI_Pos)
#define CAN_STATR_WKUI                          CAN_STATR_WKUI_Msk
#define CAN_STATR_SLAKI_Pos                     4U
#define CAN_STATR_SLAKI_Msk                     (0x1U << CAN_STATR_SLAKI_Pos)
#define CAN_STATR_SLAKI                         CAN_STATR_SLAKI_Msk
#define CAN_STATR_TXM_Pos                       8U
#define CAN_STATR_TXM_Msk                       (0x1U << CAN_STATR_TXM_Pos)
#define CAN_STATR_TXM                           CAN_STATR_TXM_Msk
#define CAN_STATR_RXM_Pos                       9U
#define CAN_STATR_RXM_Msk                       (0x1U << CAN_STATR_RXM_Pos)
#define CAN_STATR_RXM                           CAN_STATR_RXM_Msk
#define CAN_STATR_SAMP_Pos                      10U
#define CAN_STATR_SAMP_Msk                      (0x1U << CAN_STATR_SAMP_Pos)
#define CAN_STATR_SAMP                          CAN_STATR_SAMP_Msk
#define CAN_STATR_RX_Pos                        11U
#define CAN_STATR_RX_Msk                        (0x1U << CAN_STATR_RX_Pos)
#define CAN_STATR_RX                            CAN_STATR_RX_Msk

/* CAN_TSTATR */
#define CAN_TSTATR_RQCP0_Pos                    0U
#define CAN_TSTATR_RQCP0_Msk                    (0x1U << CAN_TSTATR_RQCP0_Pos)
#define CAN_TSTATR_RQCP0                        CAN_TSTATR_RQCP0_Msk
#define CAN_TSTATR_TXOK0_Pos                    1U
#define CAN_TSTATR_TXOK0_Msk                    (0x1U << CAN_TSTATR_TXOK0_Pos)
#define CAN_TSTATR_TXOK0                        CAN_TSTATR_TXOK0_Msk
#define CAN_TSTATR_ALST0_Pos                    2U
#define CAN_TSTATR_ALST0_Msk                    (0x1U << CAN_TSTATR_ALST0_Pos)
#define CAN_TSTATR_ALST0                        CAN_TSTATR_ALST0_Msk
#define CAN_TSTATR_TERR0_Pos                    3U
#define CAN_TSTATR_TERR0_Msk                    (0x1U << CAN_TSTATR_TERR0_Pos)
#define CAN_TSTATR_TERR0                        CAN_TSTATR_TERR0_Msk
#define CAN_TSTATR_ABRQ0_Pos                    7U
#define CAN_TSTATR_ABRQ0_Msk                    (0x1U << CAN_TSTATR_ABRQ0_Pos)
#define CAN_TSTATR_ABRQ0                        CAN_TSTATR_ABRQ0_Msk
#define CAN_TSTATR_RQCP1_Pos                    8U
#define CAN_TSTATR_RQCP1_Msk                    (0x1U << CAN_TSTATR_RQCP1_Pos)
#define CAN_TSTATR_RQCP1                        CAN_TSTATR_RQCP1_Msk
#define CAN_TSTATR_TXOK1_Pos                    9U
#define CAN_TSTATR_TXOK1_Msk                    (0x1U << CAN_TSTATR_TXOK1_Pos)
#define CAN_TSTATR_TXOK1                        CAN_TSTATR_TXOK1_Msk
#define CAN_TSTATR_ALST1_Pos                    10U
#define CAN_TSTATR_ALST1_Msk                    (0x1U << CAN_TSTATR_ALST1_Pos)
#define CAN_TSTATR_ALST1                        CAN_TSTATR_ALST1_Msk
#define CAN_TSTATR_TERR1_Pos                    11U
#define CAN_TSTATR_TERR1_Msk                    (0x1U << CAN_TSTATR_TERR1_Pos)
#define CAN_TSTATR_TERR1                        CAN_TSTATR_TERR1_Msk
#define CAN_TSTATR_ABRQ1_Pos                    15U
#define CAN_TSTATR_ABRQ1_Msk                    (0x1U << CAN_TSTATR_ABRQ1_Pos)
#define CAN_TSTATR_ABRQ1                        CAN_TSTATR_ABRQ1_Msk
#define CAN_TSTATR_RQCP2_Pos                    16U
#define CAN_TSTATR_RQCP2_Msk                    (0x1U << CAN_TSTATR_RQCP2_Pos)
#define CAN_TSTATR_RQCP2                        CAN_TSTATR_RQCP2_Msk
#define CAN_TSTATR_TXOK2_Pos                    17U
#define CAN_TSTATR_TXOK2_Msk                    (0x1U << CAN_TSTATR_TXOK2_Pos)
#define CAN_TSTATR_TXOK2                        CAN_TSTATR_TXOK2_Msk
#define CAN_TSTATR_ALST2_Pos                    18U
#define CAN_TSTATR_ALST2_Msk                    (0x1U << CAN_TSTATR_ALST2_Pos)
#define CAN_TSTATR_ALST2                        CAN_TSTATR_ALST2_Msk
#define CAN_TSTATR_TERR2_Pos                    19U
#define CAN_TSTATR_TERR2_Msk                    (0x1U << CAN_TSTATR_TERR2_Pos)
#define CAN_TSTATR_TERR2                        CAN_TSTATR_TERR2_Msk
#define CAN_TSTATR_ABRQ2_Pos                    23U
#define CAN_TSTATR_ABRQ2_Msk                    (0x1U << CAN_TSTATR_ABRQ2_Pos)
#define CAN_TSTATR_ABRQ2                        CAN_TSTATR_ABRQ2_Msk
#define CAN_TSTATR_CODE_Pos                     24U
#define CAN_TSTATR_CODE_Msk                     (0x3U << CAN_TSTATR_CODE_Pos)
#define CAN_TSTATR_CODE                         CAN_TSTATR_CODE_Msk
#define CAN_TSTATR_TME0_Pos                     26U
#define CAN_TSTATR_TME0_Msk                     (0x1U << CAN_TSTATR_TME0_Pos)
#define CAN_TSTATR_TME0                         CAN_TSTATR_TME0_Msk
#define CAN_TSTATR_TME1_Pos                     27U
#define CAN_TSTATR_TME1_Msk                     (0x1U << CAN_TSTATR_TME1_Pos)
#define CAN_TSTATR_TME1                         CAN_TSTATR_TME1_Msk
#define CAN_TSTATR_TME2_Pos                     28U
#define CAN_TSTATR_TME2_Msk                     (0x1U << CAN_TSTATR_TME2_Pos)
#define CAN_TSTATR_TME2                         CAN_TSTATR_TME2_Msk
#define CAN_TSTATR_LOW0_Pos                     29U
#define CAN_TSTATR_LOW0_Msk                     (0x1U << CAN_TSTATR_LOW0_Pos)
#define CAN_TSTATR_LOW0                         CAN_TSTATR_LOW0_Msk
#define CAN_TSTATR_LOW1_Pos                     30U
#define CAN_TSTATR_LOW1_Msk                     (0x1U << CAN_TSTATR_LOW1_Pos)
#define CAN_TSTATR_LOW1                         CAN_TSTATR_LOW1_Msk
#define CAN_TSTATR_LOW2_Pos                     31U
#define CAN_TSTATR_LOW2_Msk                     (0x1U << CAN_TSTATR_LOW2_Pos)
#define CAN_TSTATR_LOW2                         CAN_TSTATR_LOW2_Msk

/* CAN_RFIFO0 */
#define CAN_RFIFO0_FMP0_Pos                     0U
#define CAN_RFIFO0_FMP0_Msk                     (0x3U << CAN_RFIFO0_FMP0_Pos)
#define CAN_RFIFO0_FMP0                         CAN_RFIFO0_FMP0_Msk
#define CAN_RFIFO0_FULL0_Pos                    3U
#define CAN_RFIFO0_FULL0_Msk                    (0x1U << CAN_RFIFO0_FULL0_Pos)
#define CAN_RFIFO0_FULL0                        CAN_RFIFO0_FULL0_Msk
#define CAN_RFIFO0_FOVR0_Pos                    4U
#define CAN_RFIFO0_FOVR0_Msk                    (0x1U << CAN_RFIFO0_FOVR0_Pos)
#define CAN_RFIFO0_FOVR0                        CAN_RFIFO0_FOVR0_Msk
#define CAN_RFIFO0_RFOM0_Pos                    5U
#define CAN_RFIFO0_RFOM0_Msk                    (0x1U << CAN_RFIFO0_RFOM0_Pos)
#define CAN_RFIFO0_RFOM0                        CAN_RFIFO0_RFOM0_Msk

/* CAN_RFIFO1 */
#define CAN_RFIFO1_FMP1_Pos                     0U
#define CAN_RFIFO1_FMP1_Msk                     (0x3U << CAN_RFIFO1_FMP1_Pos)
#define CAN_RFIFO1_FMP1                         CAN_RFIFO1_FMP1_Msk
#define CAN_RFIFO1_FULL1_Pos                    3U
#define CAN_RFIFO1_FULL1_Msk                    (0x1U << CAN_RFIFO1_FULL1_Pos)
#define CAN_RFIFO1_FULL1                        CAN_RFIFO1_FULL1_Msk
#define CAN_RFIFO1_FOVR1_Pos                    4U
#define CAN_RFIFO1_FOVR1_Msk                    (0x1U << CAN_RFIFO1_FOVR1_Pos)
#define CAN_RFIFO1_FOVR1                        CAN_RFIFO1_FOVR1_Msk
#define CAN_RFIFO1_RFOM1_Pos                    5U
#define CAN_RFIFO1_RFOM1_Msk                    (0x1U << CAN_RFIFO1_RFOM1_Pos)
#define CAN_RFIFO1_RFOM1                        CAN_RFIFO1_RFOM1_Msk

/* CAN_INTENR */
#define CAN_INTENR_TMEIE_Pos                    0U
#define CAN_INTENR_TMEIE_Msk                    (0x1U << CAN_INTENR_TMEIE_Pos)
#define CAN_INTENR_TMEIE                        CAN_INTENR_TMEIE_Msk
#define CAN_INTENR_FMPIE0_Pos                   1U
#define CAN_INTENR_FMPIE0_Msk                   (0x1U << CAN_INTENR_FMPIE0_Pos)
#define CAN_INTENR_FMPIE0                       CAN_INTENR_FMPIE0_Msk
#define CAN_INTENR_FFIE0_Pos                    2U
#define CAN_INTENR_FFIE0_Msk                    (0x1U << CAN_INTENR_FFIE0_Pos)
#define CAN_INTENR_FFIE0                        CAN_INTENR_FFIE0_Msk
#define CAN_INTENR_FOVIE0_Pos                   3U
#define CAN_INTENR_FOVIE0_Msk                   (0x1U << CAN_INTENR_FOVIE0_Pos)
#define CAN_INTENR_FOVIE0                       CAN_INTENR_FOVIE0_Msk
#define CAN_INTENR_FMPIE1_Pos                   4U
#define CAN_INTENR_FMPIE1_Msk                   (0x1U << CAN_INTENR_FMPIE1_Pos)
#define CAN_INTENR_FMPIE1                       CAN_INTENR_FMPIE1_Msk
#define CAN_INTENR_FFIE1_Pos                    5U
#define CAN_INTENR_FFIE1_Msk                    (0x1U << CAN_INTENR_FFIE1_Pos)
#define CAN_INTENR_FFIE1                        CAN_INTENR_FFIE1_Msk
#define CAN_INTENR_FOVIE1_Pos                   6U
#define CAN_INTENR_FOVIE1_Msk                   (0x1U << CAN_INTENR_FOVIE1_Pos)
#define CAN_INTENR_FOVIE1                       CAN_INTENR_FOVIE1_Msk
#define CAN_INTENR_EWGIE_Pos                    8U
#define CAN_INTENR_EWGIE_Msk                    (0x1U << CAN_INTENR_EWGIE_Pos)
#define CAN_INTENR_EWGIE                        CAN_INTENR_EWGIE_Msk
#define CAN_INTENR_EPVIE_Pos                    9U
#define CAN_INTENR_EPVIE_Msk                    (0x1U << CAN_INTENR_EPVIE_Pos)
#define CAN_INTENR_EPVIE                        CAN_INTENR_EPVIE_Msk
#define CAN_INTENR_BOFIE_Pos                    10U
#define CAN_INTENR_BOFIE_Msk                    (0x1U << CAN_INTENR_BOFIE_Pos)
#define CAN_INTENR_BOFIE                        CAN_INTENR_BOFIE_Msk
#define CAN_INTENR_LECIE_Pos                    11U
#define CAN_INTENR_LECIE_Msk                    (0x1U << CAN_INTENR_LECIE_Pos)
#define CAN_INTENR_LECIE                        CAN_INTENR_LECIE_Msk
#define CAN_INTENR_ERRIE_Pos                    15U
#define CAN_INTENR_ERRIE_Msk                    (0x1U << CAN_INTENR_ERRIE_Pos)
#define CAN_INTENR_ERRIE                        CAN_INTENR_ERRIE_Msk
#define CAN_INTENR_WKUIE_Pos                    16U
#define CAN_INTENR_WKUIE_Msk                    (0x1U << CAN_INTENR_WKUIE_Pos)
#define CAN_INTENR_WKUIE                        CAN_INTENR_WKUIE_Msk
#define CAN_INTENR_SLKIE_Pos                    17U
#define CAN_INTENR_SLKIE_Msk                    (0x1U << CAN_INTENR_SLKIE_Pos)
#define CAN_INTENR_SLKIE                        CAN_INTENR_SLKIE_Msk

/* CAN_ERRSR */
#define CAN_ERRSR_EWGF_Pos                      0U
#define CAN_ERRSR_EWGF_Msk                      (0x1U << CAN_ERRSR_EWGF_Pos)
#define CAN_ERRSR_EWGF                          CAN_ERRSR_EWGF_Msk
#define CAN_ERRSR_EPVF_Pos                      1U
#define CAN_ERRSR_EPVF_Msk                      (0x1U << CAN_ERRSR_EPVF_Pos)
#define CAN_ERRSR_EPVF                          CAN_ERRSR_EPVF_Msk
#define CAN_ERRSR_BOFF_Pos                      2U
#define CAN_ERRSR_BOFF_Msk                      (0x1U << CAN_ERRSR_BOFF_Pos)
#define CAN_ERRSR_BOFF                          CAN_ERRSR_BOFF_Msk
#define CAN_ERRSR_LEC_Pos                       4U
#define CAN_ERRSR_LEC_Msk                       (0x7U << CAN_ERRSR_LEC_Pos)
#define CAN_ERRSR_LEC                           CAN_ERRSR_LEC_Msk
#define CAN_ERRSR_TEC_Pos                       16U
#define CAN_ERRSR_TEC_Msk                       (0xFFU << CAN_ERRSR_TEC_Pos)
#define CAN_ERRSR_TEC                           CAN_ERRSR_TEC_Msk
#define CAN_ERRSR_REC_Pos                       24U
#define CAN_ERRSR_REC_Msk                       (0xFFU << CAN_ERRSR_REC_Pos)
#define CAN_ERRSR_REC                           CAN_ERRSR_REC_Msk

/* CAN_BTIMR */
#define CAN_BTIMR_BRP_Pos                       0U
#define CAN_BTIMR_BRP_Msk                       (0x3FFU << CAN_BTIMR_BRP_Pos)
#define CAN_BTIMR_BRP                           CAN_BTIMR_BRP_Msk
#define CAN_BTIMR_BTR_TS1_T_Pos                 12U
#define CAN_BTIMR_BTR_TS1_T_Msk                 (0xFU << CAN_BTIMR_BTR_TS1_T_Pos)
#define CAN_BTIMR_BTR_TS1_T                     CAN_BTIMR_BTR_TS1_T_Msk
#define CAN_BTIMR_TS1_Pos                       16U
#define CAN_BTIMR_TS1_Msk                       (0xFU << CAN_BTIMR_TS1_Pos)
#define CAN_BTIMR_TS1                           CAN_BTIMR_TS1_Msk
#define CAN_BTIMR_TS2_Pos                       20U
#define CAN_BTIMR_TS2_Msk                       (0xFU << CAN_BTIMR_TS2_Pos)
#define CAN_BTIMR_TS2                           CAN_BTIMR_TS2_Msk
#define CAN_BTIMR_SJW_Pos                       24U
#define CAN_BTIMR_SJW_Msk                       (0xFU << CAN_BTIMR_SJW_Pos)
#define CAN_BTIMR_SJW                           CAN_BTIMR_SJW_Msk
#define CAN_BTIMR_LBKM_Pos                      30U
#define CAN_BTIMR_LBKM_Msk                      (0x1U << CAN_BTIMR_LBKM_Pos)
#define CAN_BTIMR_LBKM                          CAN_BTIMR_LBKM_Msk
#define CAN_BTIMR_SILM_Pos                      31U
#define CAN_BTIMR_SILM_Msk                      (0x1U << CAN_BTIMR_SILM_Pos)
#define CAN_BTIMR_SILM                          CAN_BTIMR_SILM_Msk

/* CAN_TTCTLR */
#define CAN_TTCTLR_TIMCMV_Pos                   0U
#define CAN_TTCTLR_TIMCMV_Msk                   (0xFFFFU << CAN_TTCTLR_TIMCMV_Pos)
#define CAN_TTCTLR_TIMCMV                       CAN_TTCTLR_TIMCMV_Msk
#define CAN_TTCTLR_TIMRST_Pos                   16U
#define CAN_TTCTLR_TIMRST_Msk                   (0x1U << CAN_TTCTLR_TIMRST_Pos)
#define CAN_TTCTLR_TIMRST                       CAN_TTCTLR_TIMRST_Msk
#define CAN_TTCTLR_MODE_Pos                     17U
#define CAN_TTCTLR_MODE_Msk                     (0x1U << CAN_TTCTLR_MODE_Pos)
#define CAN_TTCTLR_MODE                         CAN_TTCTLR_MODE_Msk

/* CAN_TTCNT */
#define CAN_TTCNT_TIMCNT_Pos                    0U
#define CAN_TTCNT_TIMCNT_Msk                    (0xFFFFU << CAN_TTCNT_TIMCNT_Pos)
#define CAN_TTCNT_TIMCNT                        CAN_TTCNT_TIMCNT_Msk

/* CAN_TERR_CNT */
#define CAN_TERR_CNT_TX_ERR_CNT_Pos             0U
#define CAN_TERR_CNT_TX_ERR_CNT_Msk             (0x1FFU << CAN_TERR_CNT_TX_ERR_CNT_Pos)
#define CAN_TERR_CNT_TX_ERR_CNT                 CAN_TERR_CNT_TX_ERR_CNT_Msk

/* CAN_TXMIR */
#define CAN_TXMIR_TXRQ_Pos                      0U
#define CAN_TXMIR_TXRQ_Msk                      (0x1U << CAN_TXMIR_TXRQ_Pos)
#define CAN_TXMIR_TXRQ                          CAN_TXMIR_TXRQ_Msk
#define CAN_TXMIR_RTR_Pos                       1U
#define CAN_TXMIR_RTR_Msk                       (0x1U << CAN_TXMIR_RTR_Pos)
#define CAN_TXMIR_RTR                           CAN_TXMIR_RTR_Msk
#define CAN_TXMIR_IDE_Pos                       2U
#define CAN_TXMIR_IDE_Msk                       (0x1U << CAN_TXMIR_IDE_Pos)
#define CAN_TXMIR_IDE                           CAN_TXMIR_IDE_Msk
#define CAN_TXMIR_EXID_Pos                      3U
#define CAN_TXMIR_EXID_Msk                      (0x3FFFFU << CAN_TXMIR_EXID_Pos)
#define CAN_TXMIR_EXID                          CAN_TXMIR_EXID_Msk
#define CAN_TXMIR_STID_Pos                      21U
#define CAN_TXMIR_STID_Msk                      (0x7FFU << CAN_TXMIR_STID_Pos)
#define CAN_TXMIR_STID                          CAN_TXMIR_STID_Msk

/* CAN_TXMDTR */
#define CAN_TXMDTR_DLC_Pos                      0U
#define CAN_TXMDTR_DLC_Msk                      (0xFU << CAN_TXMDTR_DLC_Pos)
#define CAN_TXMDTR_DLC                          CAN_TXMDTR_DLC_Msk
#define CAN_TXMDTR_TGT_Pos                      8U
#define CAN_TXMDTR_TGT_Msk                      (0x1U << CAN_TXMDTR_TGT_Pos)
#define CAN_TXMDTR_TGT                          CAN_TXMDTR_TGT_Msk
#define CAN_TXMDTR_TIME_Pos                     16U
#define CAN_TXMDTR_TIME_Msk                     (0xFFFFU << CAN_TXMDTR_TIME_Pos)
#define CAN_TXMDTR_TIME                         CAN_TXMDTR_TIME_Msk

/* CAN_TXMDLR */
#define CAN_TXMDLR_DATA0_Pos                    0U
#define CAN_TXMDLR_DATA0_Msk                    (0xFFU << CAN_TXMDLR_DATA0_Pos)
#define CAN_TXMDLR_DATA0                        CAN_TXMDLR_DATA0_Msk
#define CAN_TXMDLR_DATA1_Pos                    8U
#define CAN_TXMDLR_DATA1_Msk                    (0xFFU << CAN_TXMDLR_DATA1_Pos)
#define CAN_TXMDLR_DATA1                        CAN_TXMDLR_DATA1_Msk
#define CAN_TXMDLR_DATA2_Pos                    16U
#define CAN_TXMDLR_DATA2_Msk                    (0xFFU << CAN_TXMDLR_DATA2_Pos)
#define CAN_TXMDLR_DATA2                        CAN_TXMDLR_DATA2_Msk
#define CAN_TXMDLR_DATA3_Pos                    24U
#define CAN_TXMDLR_DATA3_Msk                    (0xFFU << CAN_TXMDLR_DATA3_Pos)
#define CAN_TXMDLR_DATA3                        CAN_TXMDLR_DATA3_Msk

/* CAN_TXMDHR */
#define CAN_TXMDHR_DATA4_Pos                    0U
#define CAN_TXMDHR_DATA4_Msk                    (0xFFU << CAN_TXMDHR_DATA4_Pos)
#define CAN_TXMDHR_DATA4                        CAN_TXMDHR_DATA4_Msk
#define CAN_TXMDHR_DATA5_Pos                    8U
#define CAN_TXMDHR_DATA5_Msk                    (0xFFU << CAN_TXMDHR_DATA5_Pos)
#define CAN_TXMDHR_DATA5                        CAN_TXMDHR_DATA5_Msk
#define CAN_TXMDHR_DATA6_Pos                    16U
#define CAN_TXMDHR_DATA6_Msk                    (0xFFU << CAN_TXMDHR_DATA6_Pos)
#define CAN_TXMDHR_DATA6                        CAN_TXMDHR_DATA6_Msk
#define CAN_TXMDHR_DATA7_Pos                    24U
#define CAN_TXMDHR_DATA7_Msk                    (0xFFU << CAN_TXMDHR_DATA7_Pos)
#define CAN_TXMDHR_DATA7                        CAN_TXMDHR_DATA7_Msk

/* CAN_RXMIR */
#define CAN_RXMIR_RTR_Pos                       1U
#define CAN_RXMIR_RTR_Msk                       (0x1U << CAN_RXMIR_RTR_Pos)
#define CAN_RXMIR_RTR                           CAN_RXMIR_RTR_Msk
#define CAN_RXMIR_IDE_Pos                       2U
#define CAN_RXMIR_IDE_Msk                       (0x1U << CAN_RXMIR_IDE_Pos)
#define CAN_RXMIR_IDE                           CAN_RXMIR_IDE_Msk
#define CAN_RXMIR_EXID_Pos                      3U
#define CAN_RXMIR_EXID_Msk                      (0x3FFFFU << CAN_RXMIR_EXID_Pos)
#define CAN_RXMIR_EXID                          CAN_RXMIR_EXID_Msk
#define CAN_RXMIR_STID_Pos                      21U
#define CAN_RXMIR_STID_Msk                      (0x7FFU << CAN_RXMIR_STID_Pos)
#define CAN_RXMIR_STID                          CAN_RXMIR_STID_Msk

/* CAN_RXMDTR */
#define CAN_RXMDTR_DLC_Pos                      0U
#define CAN_RXMDTR_DLC_Msk                      (0xFU << CAN_RXMDTR_DLC_Pos)
#define CAN_RXMDTR_DLC                          CAN_RXMDTR_DLC_Msk
#define CAN_RXMDTR_BRS_Pos                      4U
#define CAN_RXMDTR_BRS_Msk                      (0x1U << CAN_RXMDTR_BRS_Pos)
#define CAN_RXMDTR_BRS                          CAN_RXMDTR_BRS_Msk
#define CAN_RXMDTR_ESI_Pos                      5U
#define CAN_RXMDTR_ESI_Msk                      (0x1U << CAN_RXMDTR_ESI_Pos)
#define CAN_RXMDTR_ESI                          CAN_RXMDTR_ESI_Msk
#define CAN_RXMDTR_RES_Pos                      6U
#define CAN_RXMDTR_RES_Msk                      (0x1U << CAN_RXMDTR_RES_Pos)
#define CAN_RXMDTR_RES                          CAN_RXMDTR_RES_Msk
#define CAN_RXMDTR_FMI_Pos                      8U
#define CAN_RXMDTR_FMI_Msk                      (0xFFU << CAN_RXMDTR_FMI_Pos)
#define CAN_RXMDTR_FMI                          CAN_RXMDTR_FMI_Msk
#define CAN_RXMDTR_TIME_Pos                     16U
#define CAN_RXMDTR_TIME_Msk                     (0xFFFFU << CAN_RXMDTR_TIME_Pos)
#define CAN_RXMDTR_TIME                         CAN_RXMDTR_TIME_Msk

/* CAN_RXMDLR */
#define CAN_RXMDLR_DATA0_Pos                    0U
#define CAN_RXMDLR_DATA0_Msk                    (0xFFU << CAN_RXMDLR_DATA0_Pos)
#define CAN_RXMDLR_DATA0                        CAN_RXMDLR_DATA0_Msk
#define CAN_RXMDLR_DATA1_Pos                    8U
#define CAN_RXMDLR_DATA1_Msk                    (0xFFU << CAN_RXMDLR_DATA1_Pos)
#define CAN_RXMDLR_DATA1                        CAN_RXMDLR_DATA1_Msk
#define CAN_RXMDLR_DATA2_Pos                    16U
#define CAN_RXMDLR_DATA2_Msk                    (0xFFU << CAN_RXMDLR_DATA2_Pos)
#define CAN_RXMDLR_DATA2                        CAN_RXMDLR_DATA2_Msk
#define CAN_RXMDLR_DATA3_Pos                    24U
#define CAN_RXMDLR_DATA3_Msk                    (0xFFU << CAN_RXMDLR_DATA3_Pos)
#define CAN_RXMDLR_DATA3                        CAN_RXMDLR_DATA3_Msk

/* CAN_RXMDHR */
#define CAN_RXMDHR_DATA4_Pos                    0U
#define CAN_RXMDHR_DATA4_Msk                    (0xFFU << CAN_RXMDHR_DATA4_Pos)
#define CAN_RXMDHR_DATA4                        CAN_RXMDHR_DATA4_Msk
#define CAN_RXMDHR_DATA5_Pos                    8U
#define CAN_RXMDHR_DATA5_Msk                    (0xFFU << CAN_RXMDHR_DATA5_Pos)
#define CAN_RXMDHR_DATA5                        CAN_RXMDHR_DATA5_Msk
#define CAN_RXMDHR_DATA6_Pos                    16U
#define CAN_RXMDHR_DATA6_Msk                    (0xFFU << CAN_RXMDHR_DATA6_Pos)
#define CAN_RXMDHR_DATA6                        CAN_RXMDHR_DATA6_Msk
#define CAN_RXMDHR_DATA7_Pos                    24U
#define CAN_RXMDHR_DATA7_Msk                    (0xFFU << CAN_RXMDHR_DATA7_Pos)
#define CAN_RXMDHR_DATA7                        CAN_RXMDHR_DATA7_Msk

/* CAN_FCTLR */
#define CAN_FCTLR_FINIT_Pos                     0U
#define CAN_FCTLR_FINIT_Msk                     (0x1U << CAN_FCTLR_FINIT_Pos)
#define CAN_FCTLR_FINIT                         CAN_FCTLR_FINIT_Msk

/* CAN_FMCFGR */
#define CAN_FMCFGR_FBM_Pos(n)                   (0U + ((n) * 1U))
#define CAN_FMCFGR_FBM_Msk(n)                   (0x1U << CAN_FMCFGR_FBM_Pos(n))

/* CAN_FSCFGR */
#define CAN_FSCFGR_FSC_Pos(n)                   (0U + ((n) * 1U))
#define CAN_FSCFGR_FSC_Msk(n)                   (0x1U << CAN_FSCFGR_FSC_Pos(n))

/* CAN_FAFIFOR */
#define CAN_FAFIFOR_FFA_Pos(n)                  (0U + ((n) * 1U))
#define CAN_FAFIFOR_FFA_Msk(n)                  (0x1U << CAN_FAFIFOR_FFA_Pos(n))

/* CAN_FWR */
#define CAN_FWR_FACT_Pos(n)                     (0U + ((n) * 1U))
#define CAN_FWR_FACT_Msk(n)                     (0x1U << CAN_FWR_FACT_Pos(n))

/* CAN_FR */
#define CAN_FR_FB_Pos(n)                        (0U + ((n) * 1U))
#define CAN_FR_FB_Msk(n)                        (0x1U << CAN_FR_FB_Pos(n))

/*===========================================================================*/
/* CRC (h4) fields.                                                          */
/*===========================================================================*/

/* CRC_DATAR */
#define CRC_DATAR_DR_Pos                        0U
#define CRC_DATAR_DR_Msk                        (0xFFFFFFFFU << CRC_DATAR_DR_Pos)
#define CRC_DATAR_DR                            CRC_DATAR_DR_Msk

/* CRC_IDATAR */
#define CRC_IDATAR_IDR_Pos                      0U
#define CRC_IDATAR_IDR_Msk                      (0xFFU << CRC_IDATAR_IDR_Pos)
#define CRC_IDATAR_IDR                          CRC_IDATAR_IDR_Msk

/* CRC_CTLR */
#define CRC_CTLR_RESET_Pos                      0U
#define CRC_CTLR_RESET_Msk                      (0x1U << CRC_CTLR_RESET_Pos)
#define CRC_CTLR_RESET                          CRC_CTLR_RESET_Msk

/*===========================================================================*/
/* DMA (v205) fields.                                                        */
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
/* EXTEND (v205) fields.                                                     */
/*===========================================================================*/

/* EXTEND_CTR0 */
#define EXTEND_CTR0_HSIPRE_Pos                  4U
#define EXTEND_CTR0_HSIPRE_Msk                  (0x1U << EXTEND_CTR0_HSIPRE_Pos)
#define EXTEND_CTR0_HSIPRE                      EXTEND_CTR0_HSIPRE_Msk
#define EXTEND_CTR0_LKUPEN_Pos                  6U
#define EXTEND_CTR0_LKUPEN_Msk                  (0x1U << EXTEND_CTR0_LKUPEN_Pos)
#define EXTEND_CTR0_LKUPEN                      EXTEND_CTR0_LKUPEN_Msk
#define EXTEND_CTR0_LKUPRST_Pos                 7U
#define EXTEND_CTR0_LKUPRST_Msk                 (0x1U << EXTEND_CTR0_LKUPRST_Pos)
#define EXTEND_CTR0_LKUPRST                     EXTEND_CTR0_LKUPRST_Msk
#define EXTEND_CTR0_ULLDOTRIM_Pos               8U
#define EXTEND_CTR0_ULLDOTRIM_Msk               (0x7U << EXTEND_CTR0_ULLDOTRIM_Pos)
#define EXTEND_CTR0_ULLDOTRIM                   EXTEND_CTR0_ULLDOTRIM_Msk
#define EXTEND_CTR0_LDOTRIM_Pos                 12U
#define EXTEND_CTR0_LDOTRIM_Msk                 (0x3U << EXTEND_CTR0_LDOTRIM_Pos)
#define EXTEND_CTR0_LDOTRIM                     EXTEND_CTR0_LDOTRIM_Msk

/* EXTEND_CTR1 */
#define EXTEND_CTR1_DMA_ADC_RM_Pos              0U
#define EXTEND_CTR1_DMA_ADC_RM_Msk              (0x1U << EXTEND_CTR1_DMA_ADC_RM_Pos)
#define EXTEND_CTR1_DMA_ADC_RM                  EXTEND_CTR1_DMA_ADC_RM_Msk
#define EXTEND_CTR1_DMA_SPI1_RM_Pos             1U
#define EXTEND_CTR1_DMA_SPI1_RM_Msk             (0x1U << EXTEND_CTR1_DMA_SPI1_RM_Pos)
#define EXTEND_CTR1_DMA_SPI1_RM                 EXTEND_CTR1_DMA_SPI1_RM_Msk
#define EXTEND_CTR1_DMA_SPI2_RM_Pos             2U
#define EXTEND_CTR1_DMA_SPI2_RM_Msk             (0x1U << EXTEND_CTR1_DMA_SPI2_RM_Pos)
#define EXTEND_CTR1_DMA_SPI2_RM                 EXTEND_CTR1_DMA_SPI2_RM_Msk
#define EXTEND_CTR1_DMA_TIM1_UP_RM_Pos          3U
#define EXTEND_CTR1_DMA_TIM1_UP_RM_Msk          (0x1U << EXTEND_CTR1_DMA_TIM1_UP_RM_Pos)
#define EXTEND_CTR1_DMA_TIM1_UP_RM              EXTEND_CTR1_DMA_TIM1_UP_RM_Msk
#define EXTEND_CTR1_DMA_TIM2_CH4_RM_Pos         4U
#define EXTEND_CTR1_DMA_TIM2_CH4_RM_Msk         (0x1U << EXTEND_CTR1_DMA_TIM2_CH4_RM_Pos)
#define EXTEND_CTR1_DMA_TIM2_CH4_RM             EXTEND_CTR1_DMA_TIM2_CH4_RM_Msk
#define EXTEND_CTR1_DMA_TIM2_UP_RM_Pos          5U
#define EXTEND_CTR1_DMA_TIM2_UP_RM_Msk          (0x1U << EXTEND_CTR1_DMA_TIM2_UP_RM_Pos)
#define EXTEND_CTR1_DMA_TIM2_UP_RM              EXTEND_CTR1_DMA_TIM2_UP_RM_Msk
#define EXTEND_CTR1_DMA_TIM3_CH1_RM_Pos         6U
#define EXTEND_CTR1_DMA_TIM3_CH1_RM_Msk         (0x1U << EXTEND_CTR1_DMA_TIM3_CH1_RM_Pos)
#define EXTEND_CTR1_DMA_TIM3_CH1_RM             EXTEND_CTR1_DMA_TIM3_CH1_RM_Msk
#define EXTEND_CTR1_DMA_TIM3_CH3_RM_Pos         7U
#define EXTEND_CTR1_DMA_TIM3_CH3_RM_Msk         (0x1U << EXTEND_CTR1_DMA_TIM3_CH3_RM_Pos)
#define EXTEND_CTR1_DMA_TIM3_CH3_RM             EXTEND_CTR1_DMA_TIM3_CH3_RM_Msk
#define EXTEND_CTR1_DMA_TIM3_CH4_RM_Pos         8U
#define EXTEND_CTR1_DMA_TIM3_CH4_RM_Msk         (0x1U << EXTEND_CTR1_DMA_TIM3_CH4_RM_Pos)
#define EXTEND_CTR1_DMA_TIM3_CH4_RM             EXTEND_CTR1_DMA_TIM3_CH4_RM_Msk
#define EXTEND_CTR1_DMA_TIM4_CH1_RM_Pos         9U
#define EXTEND_CTR1_DMA_TIM4_CH1_RM_Msk         (0x1U << EXTEND_CTR1_DMA_TIM4_CH1_RM_Pos)
#define EXTEND_CTR1_DMA_TIM4_CH1_RM             EXTEND_CTR1_DMA_TIM4_CH1_RM_Msk
#define EXTEND_CTR1_DMA_TIM4_CH3_RM_Pos         10U
#define EXTEND_CTR1_DMA_TIM4_CH3_RM_Msk         (0x1U << EXTEND_CTR1_DMA_TIM4_CH3_RM_Pos)
#define EXTEND_CTR1_DMA_TIM4_CH3_RM             EXTEND_CTR1_DMA_TIM4_CH3_RM_Msk
#define EXTEND_CTR1_DMA_TIM4_UP_RM_Pos          11U
#define EXTEND_CTR1_DMA_TIM4_UP_RM_Msk          (0x1U << EXTEND_CTR1_DMA_TIM4_UP_RM_Pos)
#define EXTEND_CTR1_DMA_TIM4_UP_RM              EXTEND_CTR1_DMA_TIM4_UP_RM_Msk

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
/* FLASH (v205) fields.                                                      */
/*===========================================================================*/

/* FLASH_ACTLR */
#define FLASH_ACTLR_LATENCY_Pos                 0U
#define FLASH_ACTLR_LATENCY_Msk                 (0x7U << FLASH_ACTLR_LATENCY_Pos)
#define FLASH_ACTLR_LATENCY                     FLASH_ACTLR_LATENCY_Msk
#define FLASH_ACTLR_PFEN_Pos                    4U
#define FLASH_ACTLR_PFEN_Msk                    (0x1U << FLASH_ACTLR_PFEN_Pos)
#define FLASH_ACTLR_PFEN                        FLASH_ACTLR_PFEN_Msk

/* FLASH_KEYR */
#define FLASH_KEYR_KEYR_Pos                     0U
#define FLASH_KEYR_KEYR_Msk                     (0xFFFFFFFFU << FLASH_KEYR_KEYR_Pos)
#define FLASH_KEYR_KEYR                         FLASH_KEYR_KEYR_Msk

/* FLASH_OBKEYR */
#define FLASH_OBKEYR_OBTKEY_Pos                 0U
#define FLASH_OBKEYR_OBTKEY_Msk                 (0xFFFFFFFFU << FLASH_OBKEYR_OBTKEY_Pos)
#define FLASH_OBKEYR_OBTKEY                     FLASH_OBKEYR_OBTKEY_Msk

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
#define FLASH_CTLR_BER64_Pos                    23U
#define FLASH_CTLR_BER64_Msk                    (0x1U << FLASH_CTLR_BER64_Pos)
#define FLASH_CTLR_BER64                        FLASH_CTLR_BER64_Msk

/* FLASH_ADDR */
#define FLASH_ADDR_FAR_Pos                      0U
#define FLASH_ADDR_FAR_Msk                      (0xFFFFFFFFU << FLASH_ADDR_FAR_Pos)
#define FLASH_ADDR_FAR                          FLASH_ADDR_FAR_Msk

/* FLASH_OBR */
#define FLASH_OBR_RDPRT_Pos                     1U
#define FLASH_OBR_RDPRT_Msk                     (0x1U << FLASH_OBR_RDPRT_Pos)
#define FLASH_OBR_RDPRT                         FLASH_OBR_RDPRT_Msk
#define FLASH_OBR_IWDG_SW_Pos                   2U
#define FLASH_OBR_IWDG_SW_Msk                   (0x1U << FLASH_OBR_IWDG_SW_Pos)
#define FLASH_OBR_IWDG_SW                       FLASH_OBR_IWDG_SW_Msk
#define FLASH_OBR_STOP_RST_Pos                  3U
#define FLASH_OBR_STOP_RST_Msk                  (0x1U << FLASH_OBR_STOP_RST_Pos)
#define FLASH_OBR_STOP_RST                      FLASH_OBR_STOP_RST_Msk
#define FLASH_OBR_STANDY_RST_Pos                4U
#define FLASH_OBR_STANDY_RST_Msk                (0x1U << FLASH_OBR_STANDY_RST_Pos)
#define FLASH_OBR_STANDY_RST                    FLASH_OBR_STANDY_RST_Msk
#define FLASH_OBR_CFGCANM_Pos                   7U
#define FLASH_OBR_CFGCANM_Msk                   (0x1U << FLASH_OBR_CFGCANM_Pos)
#define FLASH_OBR_CFGCANM                       FLASH_OBR_CFGCANM_Msk
#define FLASH_OBR_FIX_11_Pos                    10U
#define FLASH_OBR_FIX_11_Msk                    (0x3U << FLASH_OBR_FIX_11_Pos)
#define FLASH_OBR_FIX_11                        FLASH_OBR_FIX_11_Msk
#define FLASH_OBR_DATA0_Pos                     12U
#define FLASH_OBR_DATA0_Msk                     (0xFFU << FLASH_OBR_DATA0_Pos)
#define FLASH_OBR_DATA0                         FLASH_OBR_DATA0_Msk
#define FLASH_OBR_DATA1_Pos                     20U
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

/*===========================================================================*/
/* FSMC (v4x7) fields.                                                       */
/*===========================================================================*/

/* FSMC_BCR1 */
#define FSMC_BCR1_MBKEN_Pos                     0U
#define FSMC_BCR1_MBKEN_Msk                     (0x1U << FSMC_BCR1_MBKEN_Pos)
#define FSMC_BCR1_MBKEN                         FSMC_BCR1_MBKEN_Msk
#define FSMC_BCR1_MUXEN_Pos                     1U
#define FSMC_BCR1_MUXEN_Msk                     (0x1U << FSMC_BCR1_MUXEN_Pos)
#define FSMC_BCR1_MUXEN                         FSMC_BCR1_MUXEN_Msk
#define FSMC_BCR1_MTYP_Pos                      2U
#define FSMC_BCR1_MTYP_Msk                      (0x3U << FSMC_BCR1_MTYP_Pos)
#define FSMC_BCR1_MTYP                          FSMC_BCR1_MTYP_Msk
#define FSMC_BCR1_MWID_Pos                      4U
#define FSMC_BCR1_MWID_Msk                      (0x3U << FSMC_BCR1_MWID_Pos)
#define FSMC_BCR1_MWID                          FSMC_BCR1_MWID_Msk
#define FSMC_BCR1_FACCEN_Pos                    6U
#define FSMC_BCR1_FACCEN_Msk                    (0x1U << FSMC_BCR1_FACCEN_Pos)
#define FSMC_BCR1_FACCEN                        FSMC_BCR1_FACCEN_Msk
#define FSMC_BCR1_BURSTEN_Pos                   8U
#define FSMC_BCR1_BURSTEN_Msk                   (0x1U << FSMC_BCR1_BURSTEN_Pos)
#define FSMC_BCR1_BURSTEN                       FSMC_BCR1_BURSTEN_Msk
#define FSMC_BCR1_WAITPOL_Pos                   9U
#define FSMC_BCR1_WAITPOL_Msk                   (0x1U << FSMC_BCR1_WAITPOL_Pos)
#define FSMC_BCR1_WAITPOL                       FSMC_BCR1_WAITPOL_Msk
#define FSMC_BCR1_WAITCFG_Pos                   11U
#define FSMC_BCR1_WAITCFG_Msk                   (0x1U << FSMC_BCR1_WAITCFG_Pos)
#define FSMC_BCR1_WAITCFG                       FSMC_BCR1_WAITCFG_Msk
#define FSMC_BCR1_WREN_Pos                      12U
#define FSMC_BCR1_WREN_Msk                      (0x1U << FSMC_BCR1_WREN_Pos)
#define FSMC_BCR1_WREN                          FSMC_BCR1_WREN_Msk
#define FSMC_BCR1_WAITEN_Pos                    13U
#define FSMC_BCR1_WAITEN_Msk                    (0x1U << FSMC_BCR1_WAITEN_Pos)
#define FSMC_BCR1_WAITEN                        FSMC_BCR1_WAITEN_Msk
#define FSMC_BCR1_EXTMOD_Pos                    14U
#define FSMC_BCR1_EXTMOD_Msk                    (0x1U << FSMC_BCR1_EXTMOD_Pos)
#define FSMC_BCR1_EXTMOD                        FSMC_BCR1_EXTMOD_Msk
#define FSMC_BCR1_ASYNCWAIT_Pos                 15U
#define FSMC_BCR1_ASYNCWAIT_Msk                 (0x1U << FSMC_BCR1_ASYNCWAIT_Pos)
#define FSMC_BCR1_ASYNCWAIT                     FSMC_BCR1_ASYNCWAIT_Msk
#define FSMC_BCR1_CBURSTRW_Pos                  19U
#define FSMC_BCR1_CBURSTRW_Msk                  (0x1U << FSMC_BCR1_CBURSTRW_Pos)
#define FSMC_BCR1_CBURSTRW                      FSMC_BCR1_CBURSTRW_Msk

/* FSMC_BTR1 */
#define FSMC_BTR1_ADDSET_Pos                    0U
#define FSMC_BTR1_ADDSET_Msk                    (0xFU << FSMC_BTR1_ADDSET_Pos)
#define FSMC_BTR1_ADDSET                        FSMC_BTR1_ADDSET_Msk
#define FSMC_BTR1_ADDHLD_Pos                    4U
#define FSMC_BTR1_ADDHLD_Msk                    (0xFU << FSMC_BTR1_ADDHLD_Pos)
#define FSMC_BTR1_ADDHLD                        FSMC_BTR1_ADDHLD_Msk
#define FSMC_BTR1_DATAST_Pos                    8U
#define FSMC_BTR1_DATAST_Msk                    (0xFFU << FSMC_BTR1_DATAST_Pos)
#define FSMC_BTR1_DATAST                        FSMC_BTR1_DATAST_Msk
#define FSMC_BTR1_BUSTURN_Pos                   16U
#define FSMC_BTR1_BUSTURN_Msk                   (0xFU << FSMC_BTR1_BUSTURN_Pos)
#define FSMC_BTR1_BUSTURN                       FSMC_BTR1_BUSTURN_Msk
#define FSMC_BTR1_CLKDIV_Pos                    20U
#define FSMC_BTR1_CLKDIV_Msk                    (0xFU << FSMC_BTR1_CLKDIV_Pos)
#define FSMC_BTR1_CLKDIV                        FSMC_BTR1_CLKDIV_Msk
#define FSMC_BTR1_DATLAT_Pos                    24U
#define FSMC_BTR1_DATLAT_Msk                    (0xFU << FSMC_BTR1_DATLAT_Pos)
#define FSMC_BTR1_DATLAT                        FSMC_BTR1_DATLAT_Msk
#define FSMC_BTR1_ACCMOD_Pos                    28U
#define FSMC_BTR1_ACCMOD_Msk                    (0x3U << FSMC_BTR1_ACCMOD_Pos)
#define FSMC_BTR1_ACCMOD                        FSMC_BTR1_ACCMOD_Msk

/* FSMC_PCR2 */
#define FSMC_PCR2_PWAITEN_Pos                   1U
#define FSMC_PCR2_PWAITEN_Msk                   (0x1U << FSMC_PCR2_PWAITEN_Pos)
#define FSMC_PCR2_PWAITEN                       FSMC_PCR2_PWAITEN_Msk
#define FSMC_PCR2_PBKEN_Pos                     2U
#define FSMC_PCR2_PBKEN_Msk                     (0x1U << FSMC_PCR2_PBKEN_Pos)
#define FSMC_PCR2_PBKEN                         FSMC_PCR2_PBKEN_Msk
#define FSMC_PCR2_PTYP_Pos                      3U
#define FSMC_PCR2_PTYP_Msk                      (0x1U << FSMC_PCR2_PTYP_Pos)
#define FSMC_PCR2_PTYP                          FSMC_PCR2_PTYP_Msk
#define FSMC_PCR2_PWID_Pos                      4U
#define FSMC_PCR2_PWID_Msk                      (0x3U << FSMC_PCR2_PWID_Pos)
#define FSMC_PCR2_PWID                          FSMC_PCR2_PWID_Msk
#define FSMC_PCR2_ECCEN_Pos                     6U
#define FSMC_PCR2_ECCEN_Msk                     (0x1U << FSMC_PCR2_ECCEN_Pos)
#define FSMC_PCR2_ECCEN                         FSMC_PCR2_ECCEN_Msk
#define FSMC_PCR2_TCLR_Pos                      9U
#define FSMC_PCR2_TCLR_Msk                      (0xFU << FSMC_PCR2_TCLR_Pos)
#define FSMC_PCR2_TCLR                          FSMC_PCR2_TCLR_Msk
#define FSMC_PCR2_TAR_Pos                       13U
#define FSMC_PCR2_TAR_Msk                       (0xFU << FSMC_PCR2_TAR_Pos)
#define FSMC_PCR2_TAR                           FSMC_PCR2_TAR_Msk
#define FSMC_PCR2_ECCPS_Pos                     17U
#define FSMC_PCR2_ECCPS_Msk                     (0x7U << FSMC_PCR2_ECCPS_Pos)
#define FSMC_PCR2_ECCPS                         FSMC_PCR2_ECCPS_Msk

/* FSMC_SR2 */
#define FSMC_SR2_FEMPT_Pos                      6U
#define FSMC_SR2_FEMPT_Msk                      (0x1U << FSMC_SR2_FEMPT_Pos)
#define FSMC_SR2_FEMPT                          FSMC_SR2_FEMPT_Msk

/* FSMC_PMEM2 */
#define FSMC_PMEM2_MEMSETX_Pos                  0U
#define FSMC_PMEM2_MEMSETX_Msk                  (0xFFU << FSMC_PMEM2_MEMSETX_Pos)
#define FSMC_PMEM2_MEMSETX                      FSMC_PMEM2_MEMSETX_Msk
#define FSMC_PMEM2_MEMWAITX_Pos                 8U
#define FSMC_PMEM2_MEMWAITX_Msk                 (0xFFU << FSMC_PMEM2_MEMWAITX_Pos)
#define FSMC_PMEM2_MEMWAITX                     FSMC_PMEM2_MEMWAITX_Msk
#define FSMC_PMEM2_MEMHOLDX_Pos                 16U
#define FSMC_PMEM2_MEMHOLDX_Msk                 (0xFFU << FSMC_PMEM2_MEMHOLDX_Pos)
#define FSMC_PMEM2_MEMHOLDX                     FSMC_PMEM2_MEMHOLDX_Msk
#define FSMC_PMEM2_MEMHIZX_Pos                  24U
#define FSMC_PMEM2_MEMHIZX_Msk                  (0xFFU << FSMC_PMEM2_MEMHIZX_Pos)
#define FSMC_PMEM2_MEMHIZX                      FSMC_PMEM2_MEMHIZX_Msk

/* FSMC_PATT2 */
#define FSMC_PATT2_ATTSETX_Pos                  0U
#define FSMC_PATT2_ATTSETX_Msk                  (0xFFU << FSMC_PATT2_ATTSETX_Pos)
#define FSMC_PATT2_ATTSETX                      FSMC_PATT2_ATTSETX_Msk
#define FSMC_PATT2_ATTWAITX_Pos                 8U
#define FSMC_PATT2_ATTWAITX_Msk                 (0xFFU << FSMC_PATT2_ATTWAITX_Pos)
#define FSMC_PATT2_ATTWAITX                     FSMC_PATT2_ATTWAITX_Msk
#define FSMC_PATT2_ATTHOLDX_Pos                 16U
#define FSMC_PATT2_ATTHOLDX_Msk                 (0xFFU << FSMC_PATT2_ATTHOLDX_Pos)
#define FSMC_PATT2_ATTHOLDX                     FSMC_PATT2_ATTHOLDX_Msk
#define FSMC_PATT2_ATTHIZX_Pos                  24U
#define FSMC_PATT2_ATTHIZX_Msk                  (0xFFU << FSMC_PATT2_ATTHIZX_Pos)
#define FSMC_PATT2_ATTHIZX                      FSMC_PATT2_ATTHIZX_Msk

/* FSMC_ECCR2 */
#define FSMC_ECCR2_ECCX_Pos                     0U
#define FSMC_ECCR2_ECCX_Msk                     (0xFFFFFFFFU << FSMC_ECCR2_ECCX_Pos)
#define FSMC_ECCR2_ECCX                         FSMC_ECCR2_ECCX_Msk

/* FSMC_BWTR1 */
#define FSMC_BWTR1_ADDSET_Pos                   0U
#define FSMC_BWTR1_ADDSET_Msk                   (0xFU << FSMC_BWTR1_ADDSET_Pos)
#define FSMC_BWTR1_ADDSET                       FSMC_BWTR1_ADDSET_Msk
#define FSMC_BWTR1_ADDHLD_Pos                   4U
#define FSMC_BWTR1_ADDHLD_Msk                   (0xFU << FSMC_BWTR1_ADDHLD_Pos)
#define FSMC_BWTR1_ADDHLD                       FSMC_BWTR1_ADDHLD_Msk
#define FSMC_BWTR1_DATAST_Pos                   8U
#define FSMC_BWTR1_DATAST_Msk                   (0xFFU << FSMC_BWTR1_DATAST_Pos)
#define FSMC_BWTR1_DATAST                       FSMC_BWTR1_DATAST_Msk
#define FSMC_BWTR1_ACCMOD_Pos                   28U
#define FSMC_BWTR1_ACCMOD_Msk                   (0x3U << FSMC_BWTR1_ACCMOD_Pos)
#define FSMC_BWTR1_ACCMOD                       FSMC_BWTR1_ACCMOD_Msk

/*===========================================================================*/
/* GPIO (v3) fields.                                                         */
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
#define GPIO_LCKR_LCKK_Pos                      16U
#define GPIO_LCKR_LCKK_Msk                      (0x1U << GPIO_LCKR_LCKK_Pos)
#define GPIO_LCKR_LCKK                          GPIO_LCKR_LCKK_Msk

/*===========================================================================*/
/* I2C (v3) fields.                                                          */
/*===========================================================================*/

/* I2C_CTLR1 */
#define I2C_CTLR1_PE_Pos                        0U
#define I2C_CTLR1_PE_Msk                        (0x1U << I2C_CTLR1_PE_Pos)
#define I2C_CTLR1_PE                            I2C_CTLR1_PE_Msk
#define I2C_CTLR1_SMBUS_Pos                     1U
#define I2C_CTLR1_SMBUS_Msk                     (0x1U << I2C_CTLR1_SMBUS_Pos)
#define I2C_CTLR1_SMBUS                         I2C_CTLR1_SMBUS_Msk
#define I2C_CTLR1_SMBTYPE_Pos                   3U
#define I2C_CTLR1_SMBTYPE_Msk                   (0x1U << I2C_CTLR1_SMBTYPE_Pos)
#define I2C_CTLR1_SMBTYPE                       I2C_CTLR1_SMBTYPE_Msk
#define I2C_CTLR1_ENARP_Pos                     4U
#define I2C_CTLR1_ENARP_Msk                     (0x1U << I2C_CTLR1_ENARP_Pos)
#define I2C_CTLR1_ENARP                         I2C_CTLR1_ENARP_Msk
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
#define I2C_STAR1_TIMEOUT_Pos                   14U
#define I2C_STAR1_TIMEOUT_Msk                   (0x1U << I2C_STAR1_TIMEOUT_Pos)
#define I2C_STAR1_TIMEOUT                       I2C_STAR1_TIMEOUT_Msk
#define I2C_STAR1_SMBALERT_Pos                  15U
#define I2C_STAR1_SMBALERT_Msk                  (0x1U << I2C_STAR1_SMBALERT_Pos)
#define I2C_STAR1_SMBALERT                      I2C_STAR1_SMBALERT_Msk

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

/* I2C_RTR */
#define I2C_RTR_TRISE_Pos                       0U
#define I2C_RTR_TRISE_Msk                       (0x3FU << I2C_RTR_TRISE_Pos)
#define I2C_RTR_TRISE                           I2C_RTR_TRISE_Msk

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
/* OPA (v205) fields.                                                        */
/*===========================================================================*/

/* OPA_OPA_CFGR1 */
#define OPA_OPA_CFGR1_BKIN_CFG_Pos              3U
#define OPA_OPA_CFGR1_BKIN_CFG_Msk              (0x3U << OPA_OPA_CFGR1_BKIN_CFG_Pos)
#define OPA_OPA_CFGR1_BKIN_CFG                  OPA_OPA_CFGR1_BKIN_CFG_Msk
#define OPA_OPA_CFGR1_RST_EN1_Pos               5U
#define OPA_OPA_CFGR1_RST_EN1_Msk               (0x1U << OPA_OPA_CFGR1_RST_EN1_Pos)
#define OPA_OPA_CFGR1_RST_EN1                   OPA_OPA_CFGR1_RST_EN1_Msk
#define OPA_OPA_CFGR1_IE_OUT1_Pos               8U
#define OPA_OPA_CFGR1_IE_OUT1_Msk               (0x1U << OPA_OPA_CFGR1_IE_OUT1_Pos)
#define OPA_OPA_CFGR1_IE_OUT1                   OPA_OPA_CFGR1_IE_OUT1_Msk
#define OPA_OPA_CFGR1_IE_CNT1_Pos               9U
#define OPA_OPA_CFGR1_IE_CNT1_Msk               (0x1U << OPA_OPA_CFGR1_IE_CNT1_Pos)
#define OPA_OPA_CFGR1_IE_CNT1                   OPA_OPA_CFGR1_IE_CNT1_Msk
#define OPA_OPA_CFGR1_NMI_EN1_Pos               10U
#define OPA_OPA_CFGR1_NMI_EN1_Msk               (0x1U << OPA_OPA_CFGR1_NMI_EN1_Pos)
#define OPA_OPA_CFGR1_NMI_EN1                   OPA_OPA_CFGR1_NMI_EN1_Msk
#define OPA_OPA_CFGR1_STCFG1_Pos                16U
#define OPA_OPA_CFGR1_STCFG1_Msk                (0xFFU << OPA_OPA_CFGR1_STCFG1_Pos)
#define OPA_OPA_CFGR1_STCFG1                    OPA_OPA_CFGR1_STCFG1_Msk
#define OPA_OPA_CFGR1_SMPSEL1_Pos               28U
#define OPA_OPA_CFGR1_SMPSEL1_Msk               (0x1U << OPA_OPA_CFGR1_SMPSEL1_Pos)
#define OPA_OPA_CFGR1_SMPSEL1                   OPA_OPA_CFGR1_SMPSEL1_Msk
#define OPA_OPA_CFGR1_POLLMD1_Pos               29U
#define OPA_OPA_CFGR1_POLLMD1_Msk               (0x1U << OPA_OPA_CFGR1_POLLMD1_Pos)
#define OPA_OPA_CFGR1_POLLMD1                   OPA_OPA_CFGR1_POLLMD1_Msk
#define OPA_OPA_CFGR1_OPA_LOCK_Pos              31U
#define OPA_OPA_CFGR1_OPA_LOCK_Msk              (0x1U << OPA_OPA_CFGR1_OPA_LOCK_Pos)
#define OPA_OPA_CFGR1_OPA_LOCK                  OPA_OPA_CFGR1_OPA_LOCK_Msk

/* OPA_OPA_CTLR1 */
#define OPA_OPA_CTLR1_EN1_Pos                   0U
#define OPA_OPA_CTLR1_EN1_Msk                   (0x1U << OPA_OPA_CTLR1_EN1_Pos)
#define OPA_OPA_CTLR1_EN1                       OPA_OPA_CTLR1_EN1_Msk
#define OPA_OPA_CTLR1_MODE1_Pos                 1U
#define OPA_OPA_CTLR1_MODE1_Msk                 (0x3U << OPA_OPA_CTLR1_MODE1_Pos)
#define OPA_OPA_CTLR1_MODE1                     OPA_OPA_CTLR1_MODE1_Msk
#define OPA_OPA_CTLR1_PSEL1_Pos                 3U
#define OPA_OPA_CTLR1_PSEL1_Msk                 (0x3U << OPA_OPA_CTLR1_PSEL1_Pos)
#define OPA_OPA_CTLR1_PSEL1                     OPA_OPA_CTLR1_PSEL1_Msk
#define OPA_OPA_CTLR1_NSEL1_Pos                 5U
#define OPA_OPA_CTLR1_NSEL1_Msk                 (0x1U << OPA_OPA_CTLR1_NSEL1_Pos)
#define OPA_OPA_CTLR1_NSEL1                     OPA_OPA_CTLR1_NSEL1_Msk
#define OPA_OPA_CTLR1_PGA_SEL1_Pos              8U
#define OPA_OPA_CTLR1_PGA_SEL1_Msk              (0x3U << OPA_OPA_CTLR1_PGA_SEL1_Pos)
#define OPA_OPA_CTLR1_PGA_SEL1                  OPA_OPA_CTLR1_PGA_SEL1_Msk
#define OPA_OPA_CTLR1_FB_EN1_Pos                10U
#define OPA_OPA_CTLR1_FB_EN1_Msk                (0x1U << OPA_OPA_CTLR1_FB_EN1_Pos)
#define OPA_OPA_CTLR1_FB_EN1                    OPA_OPA_CTLR1_FB_EN1_Msk
#define OPA_OPA_CTLR1_PGADIF1_Pos               11U
#define OPA_OPA_CTLR1_PGADIF1_Msk               (0x1U << OPA_OPA_CTLR1_PGADIF1_Pos)
#define OPA_OPA_CTLR1_PGADIF1                   OPA_OPA_CTLR1_PGADIF1_Msk
#define OPA_OPA_CTLR1_HS1_Pos                   12U
#define OPA_OPA_CTLR1_HS1_Msk                   (0x1U << OPA_OPA_CTLR1_HS1_Pos)
#define OPA_OPA_CTLR1_HS1                       OPA_OPA_CTLR1_HS1_Msk
#define OPA_OPA_CTLR1_CHOPEN1_Pos               13U
#define OPA_OPA_CTLR1_CHOPEN1_Msk               (0x1U << OPA_OPA_CTLR1_CHOPEN1_Pos)
#define OPA_OPA_CTLR1_CHOPEN1                   OPA_OPA_CTLR1_CHOPEN1_Msk
#define OPA_OPA_CTLR1_CHOPSEL1_Pos              14U
#define OPA_OPA_CTLR1_CHOPSEL1_Msk              (0x1U << OPA_OPA_CTLR1_CHOPSEL1_Pos)
#define OPA_OPA_CTLR1_CHOPSEL1                  OPA_OPA_CTLR1_CHOPSEL1_Msk
#define OPA_OPA_CTLR1_POLL_EN1_Pos              16U
#define OPA_OPA_CTLR1_POLL_EN1_Msk              (0x1U << OPA_OPA_CTLR1_POLL_EN1_Pos)
#define OPA_OPA_CTLR1_POLL_EN1                  OPA_OPA_CTLR1_POLL_EN1_Msk
#define OPA_OPA_CTLR1_POLL1_NUM_Pos             17U
#define OPA_OPA_CTLR1_POLL1_NUM_Msk             (0x3U << OPA_OPA_CTLR1_POLL1_NUM_Pos)
#define OPA_OPA_CTLR1_POLL1_NUM                 OPA_OPA_CTLR1_POLL1_NUM_Msk
#define OPA_OPA_CTLR1_POLL_SEL_Pos              19U
#define OPA_OPA_CTLR1_POLL_SEL_Msk              (0x7U << OPA_OPA_CTLR1_POLL_SEL_Pos)
#define OPA_OPA_CTLR1_POLL_SEL                  OPA_OPA_CTLR1_POLL_SEL_Msk
#define OPA_OPA_CTLR1_POLL_SWSTRT_Pos           23U
#define OPA_OPA_CTLR1_POLL_SWSTRT_Msk           (0x1U << OPA_OPA_CTLR1_POLL_SWSTRT_Pos)
#define OPA_OPA_CTLR1_POLL_SWSTRT               OPA_OPA_CTLR1_POLL_SWSTRT_Msk
#define OPA_OPA_CTLR1_POLL_CH1_Pos              24U
#define OPA_OPA_CTLR1_POLL_CH1_Msk              (0x3U << OPA_OPA_CTLR1_POLL_CH1_Pos)
#define OPA_OPA_CTLR1_POLL_CH1                  OPA_OPA_CTLR1_POLL_CH1_Msk
#define OPA_OPA_CTLR1_POLL_CH2_Pos              26U
#define OPA_OPA_CTLR1_POLL_CH2_Msk              (0x3U << OPA_OPA_CTLR1_POLL_CH2_Pos)
#define OPA_OPA_CTLR1_POLL_CH2                  OPA_OPA_CTLR1_POLL_CH2_Msk
#define OPA_OPA_CTLR1_POLL_CH3_Pos              28U
#define OPA_OPA_CTLR1_POLL_CH3_Msk              (0x3U << OPA_OPA_CTLR1_POLL_CH3_Pos)
#define OPA_OPA_CTLR1_POLL_CH3                  OPA_OPA_CTLR1_POLL_CH3_Msk

/* OPA_OPA_CTLR2 */
#define OPA_OPA_CTLR2_EN2_Pos                   0U
#define OPA_OPA_CTLR2_EN2_Msk                   (0x1U << OPA_OPA_CTLR2_EN2_Pos)
#define OPA_OPA_CTLR2_EN2                       OPA_OPA_CTLR2_EN2_Msk
#define OPA_OPA_CTLR2_MODE2_Pos                 1U
#define OPA_OPA_CTLR2_MODE2_Msk                 (0x3U << OPA_OPA_CTLR2_MODE2_Pos)
#define OPA_OPA_CTLR2_MODE2                     OPA_OPA_CTLR2_MODE2_Msk
#define OPA_OPA_CTLR2_PSEL2_Pos                 3U
#define OPA_OPA_CTLR2_PSEL2_Msk                 (0x1U << OPA_OPA_CTLR2_PSEL2_Pos)
#define OPA_OPA_CTLR2_PSEL2                     OPA_OPA_CTLR2_PSEL2_Msk
#define OPA_OPA_CTLR2_NSEL2_Pos                 5U
#define OPA_OPA_CTLR2_NSEL2_Msk                 (0x1U << OPA_OPA_CTLR2_NSEL2_Pos)
#define OPA_OPA_CTLR2_NSEL2                     OPA_OPA_CTLR2_NSEL2_Msk
#define OPA_OPA_CTLR2_PGA_SEL2_Pos              8U
#define OPA_OPA_CTLR2_PGA_SEL2_Msk              (0x3U << OPA_OPA_CTLR2_PGA_SEL2_Pos)
#define OPA_OPA_CTLR2_PGA_SEL2                  OPA_OPA_CTLR2_PGA_SEL2_Msk
#define OPA_OPA_CTLR2_FB_EN2_Pos                10U
#define OPA_OPA_CTLR2_FB_EN2_Msk                (0x1U << OPA_OPA_CTLR2_FB_EN2_Pos)
#define OPA_OPA_CTLR2_FB_EN2                    OPA_OPA_CTLR2_FB_EN2_Msk
#define OPA_OPA_CTLR2_PGADIF2_Pos               11U
#define OPA_OPA_CTLR2_PGADIF2_Msk               (0x1U << OPA_OPA_CTLR2_PGADIF2_Pos)
#define OPA_OPA_CTLR2_PGADIF2                   OPA_OPA_CTLR2_PGADIF2_Msk
#define OPA_OPA_CTLR2_HS2_Pos                   12U
#define OPA_OPA_CTLR2_HS2_Msk                   (0x1U << OPA_OPA_CTLR2_HS2_Pos)
#define OPA_OPA_CTLR2_HS2                       OPA_OPA_CTLR2_HS2_Msk

/* OPA_CMP_CTLR */
#define OPA_CMP_CTLR_EN1_Pos                    0U
#define OPA_CMP_CTLR_EN1_Msk                    (0x1U << OPA_CMP_CTLR_EN1_Pos)
#define OPA_CMP_CTLR_EN1                        OPA_CMP_CTLR_EN1_Msk
#define OPA_CMP_CTLR_MODE1_Pos                  1U
#define OPA_CMP_CTLR_MODE1_Msk                  (0x3U << OPA_CMP_CTLR_MODE1_Pos)
#define OPA_CMP_CTLR_MODE1                      OPA_CMP_CTLR_MODE1_Msk
#define OPA_CMP_CTLR_NSEL1_Pos                  3U
#define OPA_CMP_CTLR_NSEL1_Msk                  (0x3U << OPA_CMP_CTLR_NSEL1_Pos)
#define OPA_CMP_CTLR_NSEL1                      OPA_CMP_CTLR_NSEL1_Msk
#define OPA_CMP_CTLR_PSEL1_Pos                  5U
#define OPA_CMP_CTLR_PSEL1_Msk                  (0x3U << OPA_CMP_CTLR_PSEL1_Pos)
#define OPA_CMP_CTLR_PSEL1                      OPA_CMP_CTLR_PSEL1_Msk
#define OPA_CMP_CTLR_HYEN1_Pos                  7U
#define OPA_CMP_CTLR_HYEN1_Msk                  (0x1U << OPA_CMP_CTLR_HYEN1_Pos)
#define OPA_CMP_CTLR_HYEN1                      OPA_CMP_CTLR_HYEN1_Msk
#define OPA_CMP_CTLR_EN2_Pos                    8U
#define OPA_CMP_CTLR_EN2_Msk                    (0x1U << OPA_CMP_CTLR_EN2_Pos)
#define OPA_CMP_CTLR_EN2                        OPA_CMP_CTLR_EN2_Msk
#define OPA_CMP_CTLR_MODE2_Pos                  9U
#define OPA_CMP_CTLR_MODE2_Msk                  (0x3U << OPA_CMP_CTLR_MODE2_Pos)
#define OPA_CMP_CTLR_MODE2                      OPA_CMP_CTLR_MODE2_Msk
#define OPA_CMP_CTLR_NSEL2_Pos                  11U
#define OPA_CMP_CTLR_NSEL2_Msk                  (0x3U << OPA_CMP_CTLR_NSEL2_Pos)
#define OPA_CMP_CTLR_NSEL2                      OPA_CMP_CTLR_NSEL2_Msk
#define OPA_CMP_CTLR_PSEL2_Pos                  13U
#define OPA_CMP_CTLR_PSEL2_Msk                  (0x3U << OPA_CMP_CTLR_PSEL2_Pos)
#define OPA_CMP_CTLR_PSEL2                      OPA_CMP_CTLR_PSEL2_Msk
#define OPA_CMP_CTLR_HYEN2_Pos                  15U
#define OPA_CMP_CTLR_HYEN2_Msk                  (0x1U << OPA_CMP_CTLR_HYEN2_Pos)
#define OPA_CMP_CTLR_HYEN2                      OPA_CMP_CTLR_HYEN2_Msk
#define OPA_CMP_CTLR_RST_EN1_Pos                16U
#define OPA_CMP_CTLR_RST_EN1_Msk                (0x1U << OPA_CMP_CTLR_RST_EN1_Pos)
#define OPA_CMP_CTLR_RST_EN1                    OPA_CMP_CTLR_RST_EN1_Msk
#define OPA_CMP_CTLR_RST_EN2_Pos                17U
#define OPA_CMP_CTLR_RST_EN2_Msk                (0x1U << OPA_CMP_CTLR_RST_EN2_Pos)
#define OPA_CMP_CTLR_RST_EN2                    OPA_CMP_CTLR_RST_EN2_Msk
#define OPA_CMP_CTLR_BKIN_SEL_Pos               18U
#define OPA_CMP_CTLR_BKIN_SEL_Msk               (0x1U << OPA_CMP_CTLR_BKIN_SEL_Pos)
#define OPA_CMP_CTLR_BKIN_SEL                   OPA_CMP_CTLR_BKIN_SEL_Msk
#define OPA_CMP_CTLR_LP1_Pos                    20U
#define OPA_CMP_CTLR_LP1_Msk                    (0x1U << OPA_CMP_CTLR_LP1_Pos)
#define OPA_CMP_CTLR_LP1                        OPA_CMP_CTLR_LP1_Msk
#define OPA_CMP_CTLR_LP2_Pos                    21U
#define OPA_CMP_CTLR_LP2_Msk                    (0x1U << OPA_CMP_CTLR_LP2_Pos)
#define OPA_CMP_CTLR_LP2                        OPA_CMP_CTLR_LP2_Msk
#define OPA_CMP_CTLR_WKUP_MD_Pos                22U
#define OPA_CMP_CTLR_WKUP_MD_Msk                (0x3U << OPA_CMP_CTLR_WKUP_MD_Pos)
#define OPA_CMP_CTLR_WKUP_MD                    OPA_CMP_CTLR_WKUP_MD_Msk
#define OPA_CMP_CTLR_DACEN_Pos                  24U
#define OPA_CMP_CTLR_DACEN_Msk                  (0x1U << OPA_CMP_CTLR_DACEN_Pos)
#define OPA_CMP_CTLR_DACEN                      OPA_CMP_CTLR_DACEN_Msk
#define OPA_CMP_CTLR_DACDAT_Pos                 25U
#define OPA_CMP_CTLR_DACDAT_Msk                 (0xFU << OPA_CMP_CTLR_DACDAT_Pos)
#define OPA_CMP_CTLR_DACDAT                     OPA_CMP_CTLR_DACDAT_Msk
#define OPA_CMP_CTLR_CMP_LOCK_Pos               31U
#define OPA_CMP_CTLR_CMP_LOCK_Msk               (0x1U << OPA_CMP_CTLR_CMP_LOCK_Pos)
#define OPA_CMP_CTLR_CMP_LOCK                   OPA_CMP_CTLR_CMP_LOCK_Msk

/* OPA_CMP_FILT */
#define OPA_CMP_FILT_FILT_EN1_Pos               0U
#define OPA_CMP_FILT_FILT_EN1_Msk               (0x1U << OPA_CMP_FILT_FILT_EN1_Pos)
#define OPA_CMP_FILT_FILT_EN1                   OPA_CMP_FILT_FILT_EN1_Msk
#define OPA_CMP_FILT_FILT1_Pos                  1U
#define OPA_CMP_FILT_FILT1_Msk                  (0x1FU << OPA_CMP_FILT_FILT1_Pos)
#define OPA_CMP_FILT_FILT1                      OPA_CMP_FILT_FILT1_Msk
#define OPA_CMP_FILT_FILT_EN2_Pos               8U
#define OPA_CMP_FILT_FILT_EN2_Msk               (0x1U << OPA_CMP_FILT_FILT_EN2_Pos)
#define OPA_CMP_FILT_FILT_EN2                   OPA_CMP_FILT_FILT_EN2_Msk
#define OPA_CMP_FILT_FILT2_Pos                  9U
#define OPA_CMP_FILT_FILT2_Msk                  (0x1FU << OPA_CMP_FILT_FILT2_Pos)
#define OPA_CMP_FILT_FILT2                      OPA_CMP_FILT_FILT2_Msk

/* OPA_OPA_KEY */
#define OPA_OPA_KEY_OPA_KEY_Pos                 0U
#define OPA_OPA_KEY_OPA_KEY_Msk                 (0xFFFFFFFFU << OPA_OPA_KEY_OPA_KEY_Pos)
#define OPA_OPA_KEY_OPA_KEY                     OPA_OPA_KEY_OPA_KEY_Msk

/* OPA_CMP_KEY */
#define OPA_CMP_KEY_CMP_KEY_Pos                 0U
#define OPA_CMP_KEY_CMP_KEY_Msk                 (0xFFFFFFFFU << OPA_CMP_KEY_CMP_KEY_Pos)
#define OPA_CMP_KEY_CMP_KEY                     OPA_CMP_KEY_CMP_KEY_Msk

/* OPA_OPCM_SR */
#define OPA_OPCM_SR_IF_OUT_POLL_CH1_Pos         0U
#define OPA_OPCM_SR_IF_OUT_POLL_CH1_Msk         (0x1U << OPA_OPCM_SR_IF_OUT_POLL_CH1_Pos)
#define OPA_OPCM_SR_IF_OUT_POLL_CH1             OPA_OPCM_SR_IF_OUT_POLL_CH1_Msk
#define OPA_OPCM_SR_IF_OUT_POLL_CH2_Pos         1U
#define OPA_OPCM_SR_IF_OUT_POLL_CH2_Msk         (0x1U << OPA_OPCM_SR_IF_OUT_POLL_CH2_Pos)
#define OPA_OPCM_SR_IF_OUT_POLL_CH2             OPA_OPCM_SR_IF_OUT_POLL_CH2_Msk
#define OPA_OPCM_SR_IF_OUT_POLL_CH3_Pos         2U
#define OPA_OPCM_SR_IF_OUT_POLL_CH3_Msk         (0x1U << OPA_OPCM_SR_IF_OUT_POLL_CH3_Pos)
#define OPA_OPCM_SR_IF_OUT_POLL_CH3             OPA_OPCM_SR_IF_OUT_POLL_CH3_Msk
#define OPA_OPCM_SR_IF_CNT1_Pos                 4U
#define OPA_OPCM_SR_IF_CNT1_Msk                 (0x1U << OPA_OPCM_SR_IF_CNT1_Pos)
#define OPA_OPCM_SR_IF_CNT1                     OPA_OPCM_SR_IF_CNT1_Msk

/*===========================================================================*/
/* PIOC (v205) fields.                                                       */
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
/* PWR (v205) fields.                                                        */
/*===========================================================================*/

/* PWR_CTLR */
#define PWR_CTLR_LPDS_Pos                       0U
#define PWR_CTLR_LPDS_Msk                       (0x1U << PWR_CTLR_LPDS_Pos)
#define PWR_CTLR_LPDS                           PWR_CTLR_LPDS_Msk
#define PWR_CTLR_PDDS_Pos                       1U
#define PWR_CTLR_PDDS_Msk                       (0x1U << PWR_CTLR_PDDS_Pos)
#define PWR_CTLR_PDDS                           PWR_CTLR_PDDS_Msk
#define PWR_CTLR_CWUF_Pos                       2U
#define PWR_CTLR_CWUF_Msk                       (0x1U << PWR_CTLR_CWUF_Pos)
#define PWR_CTLR_CWUF                           PWR_CTLR_CWUF_Msk
#define PWR_CTLR_CSBF_Pos                       3U
#define PWR_CTLR_CSBF_Msk                       (0x1U << PWR_CTLR_CSBF_Pos)
#define PWR_CTLR_CSBF                           PWR_CTLR_CSBF_Msk
#define PWR_CTLR_PVDE_Pos                       4U
#define PWR_CTLR_PVDE_Msk                       (0x1U << PWR_CTLR_PVDE_Pos)
#define PWR_CTLR_PVDE                           PWR_CTLR_PVDE_Msk
#define PWR_CTLR_PLS_Pos                        5U
#define PWR_CTLR_PLS_Msk                        (0x7U << PWR_CTLR_PLS_Pos)
#define PWR_CTLR_PLS                            PWR_CTLR_PLS_Msk
#define PWR_CTLR_DBP_Pos                        8U
#define PWR_CTLR_DBP_Msk                        (0x1U << PWR_CTLR_DBP_Pos)
#define PWR_CTLR_DBP                            PWR_CTLR_DBP_Msk
#define PWR_CTLR_FLASH_LP_REG_Pos               9U
#define PWR_CTLR_FLASH_LP_REG_Msk               (0x1U << PWR_CTLR_FLASH_LP_REG_Pos)
#define PWR_CTLR_FLASH_LP_REG                   PWR_CTLR_FLASH_LP_REG_Msk
#define PWR_CTLR_FLASH_LP_Pos                   10U
#define PWR_CTLR_FLASH_LP_Msk                   (0x3U << PWR_CTLR_FLASH_LP_Pos)
#define PWR_CTLR_FLASH_LP                       PWR_CTLR_FLASH_LP_Msk
#define PWR_CTLR_AUTO_LDO_EC_Pos                12U
#define PWR_CTLR_AUTO_LDO_EC_Msk                (0x1U << PWR_CTLR_AUTO_LDO_EC_Pos)
#define PWR_CTLR_AUTO_LDO_EC                    PWR_CTLR_AUTO_LDO_EC_Msk
#define PWR_CTLR_LDO_EC_Pos                     13U
#define PWR_CTLR_LDO_EC_Msk                     (0x1U << PWR_CTLR_LDO_EC_Pos)
#define PWR_CTLR_LDO_EC                         PWR_CTLR_LDO_EC_Msk
#define PWR_CTLR_R4KSTY_Pos                     16U
#define PWR_CTLR_R4KSTY_Msk                     (0x1U << PWR_CTLR_R4KSTY_Pos)
#define PWR_CTLR_R4KSTY                         PWR_CTLR_R4KSTY_Msk
#define PWR_CTLR_R28KSTY_Pos                    17U
#define PWR_CTLR_R28KSTY_Msk                    (0x1U << PWR_CTLR_R28KSTY_Pos)
#define PWR_CTLR_R28KSTY                        PWR_CTLR_R28KSTY_Msk
#define PWR_CTLR_R4KVBAT_Pos                    18U
#define PWR_CTLR_R4KVBAT_Msk                    (0x1U << PWR_CTLR_R4KVBAT_Pos)
#define PWR_CTLR_R4KVBAT                        PWR_CTLR_R4KVBAT_Msk
#define PWR_CTLR_R28KVBAT_Pos                   19U
#define PWR_CTLR_R28KVBAT_Msk                   (0x1U << PWR_CTLR_R28KVBAT_Pos)
#define PWR_CTLR_R28KVBAT                       PWR_CTLR_R28KVBAT_Msk
#define PWR_CTLR_RAMLV_Pos                      20U
#define PWR_CTLR_RAMLV_Msk                      (0x1U << PWR_CTLR_RAMLV_Pos)
#define PWR_CTLR_RAMLV                          PWR_CTLR_RAMLV_Msk

/* PWR_CSR */
#define PWR_CSR_WUF_Pos                         0U
#define PWR_CSR_WUF_Msk                         (0x1U << PWR_CSR_WUF_Pos)
#define PWR_CSR_WUF                             PWR_CSR_WUF_Msk
#define PWR_CSR_SBF_Pos                         1U
#define PWR_CSR_SBF_Msk                         (0x1U << PWR_CSR_SBF_Pos)
#define PWR_CSR_SBF                             PWR_CSR_SBF_Msk
#define PWR_CSR_PVDO_Pos                        2U
#define PWR_CSR_PVDO_Msk                        (0x1U << PWR_CSR_PVDO_Pos)
#define PWR_CSR_PVDO                            PWR_CSR_PVDO_Msk
#define PWR_CSR_EWUP_Pos                        8U
#define PWR_CSR_EWUP_Msk                        (0x1U << PWR_CSR_EWUP_Pos)
#define PWR_CSR_EWUP                            PWR_CSR_EWUP_Msk

/*===========================================================================*/
/* QSPI (v205) fields.                                                       */
/*===========================================================================*/

/* QSPI_CR */
#define QSPI_CR_EN_Pos                          0U
#define QSPI_CR_EN_Msk                          (0x1U << QSPI_CR_EN_Pos)
#define QSPI_CR_EN                              QSPI_CR_EN_Msk
#define QSPI_CR_ABORT_Pos                       1U
#define QSPI_CR_ABORT_Msk                       (0x1U << QSPI_CR_ABORT_Pos)
#define QSPI_CR_ABORT                           QSPI_CR_ABORT_Msk
#define QSPI_CR_DMAEN_Pos                       2U
#define QSPI_CR_DMAEN_Msk                       (0x1U << QSPI_CR_DMAEN_Pos)
#define QSPI_CR_DMAEN                           QSPI_CR_DMAEN_Msk
#define QSPI_CR_TCEN_Pos                        3U
#define QSPI_CR_TCEN_Msk                        (0x1U << QSPI_CR_TCEN_Pos)
#define QSPI_CR_TCEN                            QSPI_CR_TCEN_Msk
#define QSPI_CR_START_Pos                       5U
#define QSPI_CR_START_Msk                       (0x1U << QSPI_CR_START_Pos)
#define QSPI_CR_START                           QSPI_CR_START_Msk
#define QSPI_CR_DFM_Pos                         6U
#define QSPI_CR_DFM_Msk                         (0x1U << QSPI_CR_DFM_Pos)
#define QSPI_CR_DFM                             QSPI_CR_DFM_Msk
#define QSPI_CR_FSEL_Pos                        7U
#define QSPI_CR_FSEL_Msk                        (0x1U << QSPI_CR_FSEL_Pos)
#define QSPI_CR_FSEL                            QSPI_CR_FSEL_Msk
#define QSPI_CR_FTHRES_Pos                      8U
#define QSPI_CR_FTHRES_Msk                      (0x1FU << QSPI_CR_FTHRES_Pos)
#define QSPI_CR_FTHRES                          QSPI_CR_FTHRES_Msk
#define QSPI_CR_TEIE_Pos                        16U
#define QSPI_CR_TEIE_Msk                        (0x1U << QSPI_CR_TEIE_Pos)
#define QSPI_CR_TEIE                            QSPI_CR_TEIE_Msk
#define QSPI_CR_TCIE_Pos                        17U
#define QSPI_CR_TCIE_Msk                        (0x1U << QSPI_CR_TCIE_Pos)
#define QSPI_CR_TCIE                            QSPI_CR_TCIE_Msk
#define QSPI_CR_FTIE_Pos                        18U
#define QSPI_CR_FTIE_Msk                        (0x1U << QSPI_CR_FTIE_Pos)
#define QSPI_CR_FTIE                            QSPI_CR_FTIE_Msk
#define QSPI_CR_SMIE_Pos                        19U
#define QSPI_CR_SMIE_Msk                        (0x1U << QSPI_CR_SMIE_Pos)
#define QSPI_CR_SMIE                            QSPI_CR_SMIE_Msk
#define QSPI_CR_TOIE_Pos                        20U
#define QSPI_CR_TOIE_Msk                        (0x1U << QSPI_CR_TOIE_Pos)
#define QSPI_CR_TOIE                            QSPI_CR_TOIE_Msk
#define QSPI_CR_APMS_Pos                        22U
#define QSPI_CR_APMS_Msk                        (0x1U << QSPI_CR_APMS_Pos)
#define QSPI_CR_APMS                            QSPI_CR_APMS_Msk
#define QSPI_CR_PMM_Pos                         23U
#define QSPI_CR_PMM_Msk                         (0x1U << QSPI_CR_PMM_Pos)
#define QSPI_CR_PMM                             QSPI_CR_PMM_Msk
#define QSPI_CR_PRESCALER_Pos                   24U
#define QSPI_CR_PRESCALER_Msk                   (0xFFU << QSPI_CR_PRESCALER_Pos)
#define QSPI_CR_PRESCALER                       QSPI_CR_PRESCALER_Msk

/* QSPI_DCR */
#define QSPI_DCR_CKMODE_Pos                     0U
#define QSPI_DCR_CKMODE_Msk                     (0x1U << QSPI_DCR_CKMODE_Pos)
#define QSPI_DCR_CKMODE                         QSPI_DCR_CKMODE_Msk
#define QSPI_DCR_CSHT_Pos                       8U
#define QSPI_DCR_CSHT_Msk                       (0x7U << QSPI_DCR_CSHT_Pos)
#define QSPI_DCR_CSHT                           QSPI_DCR_CSHT_Msk
#define QSPI_DCR_FSIZE_Pos                      16U
#define QSPI_DCR_FSIZE_Msk                      (0x1FU << QSPI_DCR_FSIZE_Pos)
#define QSPI_DCR_FSIZE                          QSPI_DCR_FSIZE_Msk

/* QSPI_SR */
#define QSPI_SR_TEF_Pos                         0U
#define QSPI_SR_TEF_Msk                         (0x1U << QSPI_SR_TEF_Pos)
#define QSPI_SR_TEF                             QSPI_SR_TEF_Msk
#define QSPI_SR_TCF_Pos                         1U
#define QSPI_SR_TCF_Msk                         (0x1U << QSPI_SR_TCF_Pos)
#define QSPI_SR_TCF                             QSPI_SR_TCF_Msk
#define QSPI_SR_FTF_Pos                         2U
#define QSPI_SR_FTF_Msk                         (0x1U << QSPI_SR_FTF_Pos)
#define QSPI_SR_FTF                             QSPI_SR_FTF_Msk
#define QSPI_SR_SMF_Pos                         3U
#define QSPI_SR_SMF_Msk                         (0x1U << QSPI_SR_SMF_Pos)
#define QSPI_SR_SMF                             QSPI_SR_SMF_Msk
#define QSPI_SR_TOF_Pos                         4U
#define QSPI_SR_TOF_Msk                         (0x1U << QSPI_SR_TOF_Pos)
#define QSPI_SR_TOF                             QSPI_SR_TOF_Msk
#define QSPI_SR_BUSY_Pos                        5U
#define QSPI_SR_BUSY_Msk                        (0x1U << QSPI_SR_BUSY_Pos)
#define QSPI_SR_BUSY                            QSPI_SR_BUSY_Msk
#define QSPI_SR_FLEVEL_Pos                      8U
#define QSPI_SR_FLEVEL_Msk                      (0x3FU << QSPI_SR_FLEVEL_Pos)
#define QSPI_SR_FLEVEL                          QSPI_SR_FLEVEL_Msk

/* QSPI_FCR */
#define QSPI_FCR_CTEF_Pos                       0U
#define QSPI_FCR_CTEF_Msk                       (0x1U << QSPI_FCR_CTEF_Pos)
#define QSPI_FCR_CTEF                           QSPI_FCR_CTEF_Msk
#define QSPI_FCR_CTCF_Pos                       1U
#define QSPI_FCR_CTCF_Msk                       (0x1U << QSPI_FCR_CTCF_Pos)
#define QSPI_FCR_CTCF                           QSPI_FCR_CTCF_Msk
#define QSPI_FCR_CSMF_Pos                       3U
#define QSPI_FCR_CSMF_Msk                       (0x1U << QSPI_FCR_CSMF_Pos)
#define QSPI_FCR_CSMF                           QSPI_FCR_CSMF_Msk
#define QSPI_FCR_CTOF_Pos                       4U
#define QSPI_FCR_CTOF_Msk                       (0x1U << QSPI_FCR_CTOF_Pos)
#define QSPI_FCR_CTOF                           QSPI_FCR_CTOF_Msk

/* QSPI_DLR */
#define QSPI_DLR_DL_Pos                         0U
#define QSPI_DLR_DL_Msk                         (0xFFFFFFFFU << QSPI_DLR_DL_Pos)
#define QSPI_DLR_DL                             QSPI_DLR_DL_Msk

/* QSPI_CCR */
#define QSPI_CCR_INSTRUCTION_Pos                0U
#define QSPI_CCR_INSTRUCTION_Msk                (0xFFU << QSPI_CCR_INSTRUCTION_Pos)
#define QSPI_CCR_INSTRUCTION                    QSPI_CCR_INSTRUCTION_Msk
#define QSPI_CCR_IMODE_Pos                      8U
#define QSPI_CCR_IMODE_Msk                      (0x3U << QSPI_CCR_IMODE_Pos)
#define QSPI_CCR_IMODE                          QSPI_CCR_IMODE_Msk
#define QSPI_CCR_ADMODE_Pos                     10U
#define QSPI_CCR_ADMODE_Msk                     (0x3U << QSPI_CCR_ADMODE_Pos)
#define QSPI_CCR_ADMODE                         QSPI_CCR_ADMODE_Msk
#define QSPI_CCR_ADSIZE_Pos                     12U
#define QSPI_CCR_ADSIZE_Msk                     (0x3U << QSPI_CCR_ADSIZE_Pos)
#define QSPI_CCR_ADSIZE                         QSPI_CCR_ADSIZE_Msk
#define QSPI_CCR_ABMODE_Pos                     14U
#define QSPI_CCR_ABMODE_Msk                     (0x3U << QSPI_CCR_ABMODE_Pos)
#define QSPI_CCR_ABMODE                         QSPI_CCR_ABMODE_Msk
#define QSPI_CCR_ABSIZE_Pos                     16U
#define QSPI_CCR_ABSIZE_Msk                     (0x3U << QSPI_CCR_ABSIZE_Pos)
#define QSPI_CCR_ABSIZE                         QSPI_CCR_ABSIZE_Msk
#define QSPI_CCR_DCYC_Pos                       18U
#define QSPI_CCR_DCYC_Msk                       (0x1FU << QSPI_CCR_DCYC_Pos)
#define QSPI_CCR_DCYC                           QSPI_CCR_DCYC_Msk
#define QSPI_CCR_DMODE_Pos                      24U
#define QSPI_CCR_DMODE_Msk                      (0x3U << QSPI_CCR_DMODE_Pos)
#define QSPI_CCR_DMODE                          QSPI_CCR_DMODE_Msk
#define QSPI_CCR_FMODE_Pos                      26U
#define QSPI_CCR_FMODE_Msk                      (0x3U << QSPI_CCR_FMODE_Pos)
#define QSPI_CCR_FMODE                          QSPI_CCR_FMODE_Msk
#define QSPI_CCR_SIOO_Pos                       28U
#define QSPI_CCR_SIOO_Msk                       (0x1U << QSPI_CCR_SIOO_Pos)
#define QSPI_CCR_SIOO                           QSPI_CCR_SIOO_Msk

/* QSPI_AR */
#define QSPI_AR_ADDRESS_Pos                     0U
#define QSPI_AR_ADDRESS_Msk                     (0xFFFFFFFFU << QSPI_AR_ADDRESS_Pos)
#define QSPI_AR_ADDRESS                         QSPI_AR_ADDRESS_Msk

/* QSPI_ABR */
#define QSPI_ABR_ALTERNATE_Pos                  0U
#define QSPI_ABR_ALTERNATE_Msk                  (0xFFFFFFFFU << QSPI_ABR_ALTERNATE_Pos)
#define QSPI_ABR_ALTERNATE                      QSPI_ABR_ALTERNATE_Msk

/* QSPI_DR */
#define QSPI_DR_DATA_Pos                        0U
#define QSPI_DR_DATA_Msk                        (0xFFFFFFFFU << QSPI_DR_DATA_Pos)
#define QSPI_DR_DATA                            QSPI_DR_DATA_Msk

/* QSPI_PSMKR */
#define QSPI_PSMKR_MASK_Pos                     0U
#define QSPI_PSMKR_MASK_Msk                     (0xFFFFFFFFU << QSPI_PSMKR_MASK_Pos)
#define QSPI_PSMKR_MASK                         QSPI_PSMKR_MASK_Msk

/* QSPI_PSMAR */
#define QSPI_PSMAR_MATCH_Pos                    0U
#define QSPI_PSMAR_MATCH_Msk                    (0xFFFFFFFFU << QSPI_PSMAR_MATCH_Pos)
#define QSPI_PSMAR_MATCH                        QSPI_PSMAR_MATCH_Msk

/* QSPI_PIR */
#define QSPI_PIR_INTERVAL_Pos                   0U
#define QSPI_PIR_INTERVAL_Msk                   (0xFFFFU << QSPI_PIR_INTERVAL_Pos)
#define QSPI_PIR_INTERVAL                       QSPI_PIR_INTERVAL_Msk

/* QSPI_LPTR */
#define QSPI_LPTR_TIMEOUT_Pos                   0U
#define QSPI_LPTR_TIMEOUT_Msk                   (0xFFFFU << QSPI_LPTR_TIMEOUT_Pos)
#define QSPI_LPTR_TIMEOUT                       QSPI_LPTR_TIMEOUT_Msk

/*===========================================================================*/
/* RCC (v205) fields.                                                        */
/*===========================================================================*/

/* RCC_CTLR */
#define RCC_CTLR_HSION_Pos                      0U
#define RCC_CTLR_HSION_Msk                      (0x1U << RCC_CTLR_HSION_Pos)
#define RCC_CTLR_HSION                          RCC_CTLR_HSION_Msk
#define RCC_CTLR_HSIRDY_Pos                     1U
#define RCC_CTLR_HSIRDY_Msk                     (0x1U << RCC_CTLR_HSIRDY_Pos)
#define RCC_CTLR_HSIRDY                         RCC_CTLR_HSIRDY_Msk
#define RCC_CTLR_HSILP_Pos                      2U
#define RCC_CTLR_HSILP_Msk                      (0x1U << RCC_CTLR_HSILP_Pos)
#define RCC_CTLR_HSILP                          RCC_CTLR_HSILP_Msk
#define RCC_CTLR_HSITRIM_Pos                    3U
#define RCC_CTLR_HSITRIM_Msk                    (0x1FU << RCC_CTLR_HSITRIM_Pos)
#define RCC_CTLR_HSITRIM                        RCC_CTLR_HSITRIM_Msk
#define RCC_CTLR_HSICAL_Pos                     8U
#define RCC_CTLR_HSICAL_Msk                     (0xFFU << RCC_CTLR_HSICAL_Pos)
#define RCC_CTLR_HSICAL                         RCC_CTLR_HSICAL_Msk
#define RCC_CTLR_HSEON_Pos                      16U
#define RCC_CTLR_HSEON_Msk                      (0x1U << RCC_CTLR_HSEON_Pos)
#define RCC_CTLR_HSEON                          RCC_CTLR_HSEON_Msk
#define RCC_CTLR_HSERDY_Pos                     17U
#define RCC_CTLR_HSERDY_Msk                     (0x1U << RCC_CTLR_HSERDY_Pos)
#define RCC_CTLR_HSERDY                         RCC_CTLR_HSERDY_Msk
#define RCC_CTLR_HSEBYP_Pos                     18U
#define RCC_CTLR_HSEBYP_Msk                     (0x1U << RCC_CTLR_HSEBYP_Pos)
#define RCC_CTLR_HSEBYP                         RCC_CTLR_HSEBYP_Msk
#define RCC_CTLR_CSSON_Pos                      19U
#define RCC_CTLR_CSSON_Msk                      (0x1U << RCC_CTLR_CSSON_Pos)
#define RCC_CTLR_CSSON                          RCC_CTLR_CSSON_Msk
#define RCC_CTLR_HSELP_Pos                      20U
#define RCC_CTLR_HSELP_Msk                      (0x1U << RCC_CTLR_HSELP_Pos)
#define RCC_CTLR_HSELP                          RCC_CTLR_HSELP_Msk
#define RCC_CTLR_USBHS_PLLON_Pos                22U
#define RCC_CTLR_USBHS_PLLON_Msk                (0x1U << RCC_CTLR_USBHS_PLLON_Pos)
#define RCC_CTLR_USBHS_PLLON                    RCC_CTLR_USBHS_PLLON_Msk
#define RCC_CTLR_USBHS_PLLRDY_Pos               23U
#define RCC_CTLR_USBHS_PLLRDY_Msk               (0x1U << RCC_CTLR_USBHS_PLLRDY_Pos)
#define RCC_CTLR_USBHS_PLLRDY                   RCC_CTLR_USBHS_PLLRDY_Msk
#define RCC_CTLR_PLLON_Pos                      24U
#define RCC_CTLR_PLLON_Msk                      (0x1U << RCC_CTLR_PLLON_Pos)
#define RCC_CTLR_PLLON                          RCC_CTLR_PLLON_Msk
#define RCC_CTLR_PLLRDY_Pos                     25U
#define RCC_CTLR_PLLRDY_Msk                     (0x1U << RCC_CTLR_PLLRDY_Pos)
#define RCC_CTLR_PLLRDY                         RCC_CTLR_PLLRDY_Msk

/* RCC_CFGR0 */
#define RCC_CFGR0_SW_Pos                        0U
#define RCC_CFGR0_SW_Msk                        (0x3U << RCC_CFGR0_SW_Pos)
#define RCC_CFGR0_SW                            RCC_CFGR0_SW_Msk
#define RCC_CFGR0_SW_HSI                        (0U << RCC_CFGR0_SW_Pos)
#define RCC_CFGR0_SW_HSE                        (1U << RCC_CFGR0_SW_Pos)
#define RCC_CFGR0_SW_PLL                        (2U << RCC_CFGR0_SW_Pos)
#define RCC_CFGR0_SWS_Pos                       2U
#define RCC_CFGR0_SWS_Msk                       (0x3U << RCC_CFGR0_SWS_Pos)
#define RCC_CFGR0_SWS                           RCC_CFGR0_SWS_Msk
#define RCC_CFGR0_SWS_HSI                       (0U << RCC_CFGR0_SWS_Pos)
#define RCC_CFGR0_SWS_HSE                       (1U << RCC_CFGR0_SWS_Pos)
#define RCC_CFGR0_SWS_PLL                       (2U << RCC_CFGR0_SWS_Pos)
#define RCC_CFGR0_HPRE_Pos                      4U
#define RCC_CFGR0_HPRE_Msk                      (0xFU << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE                          RCC_CFGR0_HPRE_Msk
#define RCC_CFGR0_HPRE_DIV1                     (0U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV2                     (8U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV4                     (9U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV8                     (10U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV16                    (11U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV64                    (12U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV128                   (13U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV256                   (14U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE_DIV512                   (15U << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_PPRE1_Pos                     8U
#define RCC_CFGR0_PPRE1_Msk                     (0x7U << RCC_CFGR0_PPRE1_Pos)
#define RCC_CFGR0_PPRE1                         RCC_CFGR0_PPRE1_Msk
#define RCC_CFGR0_PPRE1_DIV1                    (0U << RCC_CFGR0_PPRE1_Pos)
#define RCC_CFGR0_PPRE1_DIV2                    (4U << RCC_CFGR0_PPRE1_Pos)
#define RCC_CFGR0_PPRE1_DIV4                    (5U << RCC_CFGR0_PPRE1_Pos)
#define RCC_CFGR0_PPRE1_DIV8                    (6U << RCC_CFGR0_PPRE1_Pos)
#define RCC_CFGR0_PPRE1_DIV16                   (7U << RCC_CFGR0_PPRE1_Pos)
#define RCC_CFGR0_PPRE2_Pos                     11U
#define RCC_CFGR0_PPRE2_Msk                     (0x7U << RCC_CFGR0_PPRE2_Pos)
#define RCC_CFGR0_PPRE2                         RCC_CFGR0_PPRE2_Msk
#define RCC_CFGR0_PPRE2_DIV1                    (0U << RCC_CFGR0_PPRE2_Pos)
#define RCC_CFGR0_PPRE2_DIV2                    (4U << RCC_CFGR0_PPRE2_Pos)
#define RCC_CFGR0_PPRE2_DIV4                    (5U << RCC_CFGR0_PPRE2_Pos)
#define RCC_CFGR0_PPRE2_DIV8                    (6U << RCC_CFGR0_PPRE2_Pos)
#define RCC_CFGR0_PPRE2_DIV16                   (7U << RCC_CFGR0_PPRE2_Pos)
#define RCC_CFGR0_ADCPRE_Pos                    14U
#define RCC_CFGR0_ADCPRE_Msk                    (0x3U << RCC_CFGR0_ADCPRE_Pos)
#define RCC_CFGR0_ADCPRE                        RCC_CFGR0_ADCPRE_Msk
#define RCC_CFGR0_ADCPRE_DIV2                   (0U << RCC_CFGR0_ADCPRE_Pos)
#define RCC_CFGR0_ADCPRE_DIV4                   (1U << RCC_CFGR0_ADCPRE_Pos)
#define RCC_CFGR0_ADCPRE_DIV6                   (2U << RCC_CFGR0_ADCPRE_Pos)
#define RCC_CFGR0_ADCPRE_DIV8                   (3U << RCC_CFGR0_ADCPRE_Pos)
#define RCC_CFGR0_PLLSRC_Pos                    16U
#define RCC_CFGR0_PLLSRC_Msk                    (0x1U << RCC_CFGR0_PLLSRC_Pos)
#define RCC_CFGR0_PLLSRC                        RCC_CFGR0_PLLSRC_Msk
#define RCC_CFGR0_PLLXTPRE_Pos                  17U
#define RCC_CFGR0_PLLXTPRE_Msk                  (0x1U << RCC_CFGR0_PLLXTPRE_Pos)
#define RCC_CFGR0_PLLXTPRE                      RCC_CFGR0_PLLXTPRE_Msk
#define RCC_CFGR0_PLLMUL_Pos                    18U
#define RCC_CFGR0_PLLMUL_Msk                    (0x1FU << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL                        RCC_CFGR0_PLLMUL_Msk
#define RCC_CFGR0_PLLMUL_MUL2                   (0U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL3                   (1U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL4                   (2U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL5                   (3U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL6                   (4U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL7                   (5U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL8                   (6U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL9                   (7U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL10                  (8U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL11                  (9U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL12                  (10U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL13                  (11U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL14                  (12U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL15                  (13U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL16                  (14U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL17                  (15U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL18                  (16U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL19                  (17U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL20                  (18U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL21                  (19U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL22                  (20U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL23                  (21U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL24                  (22U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL25                  (23U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL26                  (24U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL27                  (25U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL28                  (26U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL29                  (27U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL30                  (28U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL31                  (29U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL32                  (30U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL_MUL33                  (31U << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_MCO_Pos                       24U
#define RCC_CFGR0_MCO_Msk                       (0x7U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO                           RCC_CFGR0_MCO_Msk
#define RCC_CFGR0_MCO_NO_CLK                    (0U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_SYSCLK                    (4U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_HSI                       (5U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_HSE                       (6U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_PLL_DIV2                  (7U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_USBPRE_Pos                    28U
#define RCC_CFGR0_USBPRE_Msk                    (0x7U << RCC_CFGR0_USBPRE_Pos)
#define RCC_CFGR0_USBPRE                        RCC_CFGR0_USBPRE_Msk
#define RCC_CFGR0_USBPRE_DIV1                   (0U << RCC_CFGR0_USBPRE_Pos)
#define RCC_CFGR0_USBPRE_DIV2                   (1U << RCC_CFGR0_USBPRE_Pos)
#define RCC_CFGR0_USBPRE_DIV3                   (2U << RCC_CFGR0_USBPRE_Pos)
#define RCC_CFGR0_USBPRE_DIV4                   (3U << RCC_CFGR0_USBPRE_Pos)
#define RCC_CFGR0_USBPRE_DIV1_5                 (4U << RCC_CFGR0_USBPRE_Pos)
#define RCC_CFGR0_USBPRE_DIV2_5                 (5U << RCC_CFGR0_USBPRE_Pos)
#define RCC_CFGR0_USBPRE_DIV3_5                 (6U << RCC_CFGR0_USBPRE_Pos)

/* RCC_INTR */
#define RCC_INTR_LSIRDYF_Pos                    0U
#define RCC_INTR_LSIRDYF_Msk                    (0x1U << RCC_INTR_LSIRDYF_Pos)
#define RCC_INTR_LSIRDYF                        RCC_INTR_LSIRDYF_Msk
#define RCC_INTR_LSERDYF_Pos                    1U
#define RCC_INTR_LSERDYF_Msk                    (0x1U << RCC_INTR_LSERDYF_Pos)
#define RCC_INTR_LSERDYF                        RCC_INTR_LSERDYF_Msk
#define RCC_INTR_HSIRDYF_Pos                    2U
#define RCC_INTR_HSIRDYF_Msk                    (0x1U << RCC_INTR_HSIRDYF_Pos)
#define RCC_INTR_HSIRDYF                        RCC_INTR_HSIRDYF_Msk
#define RCC_INTR_HSERDYF_Pos                    3U
#define RCC_INTR_HSERDYF_Msk                    (0x1U << RCC_INTR_HSERDYF_Pos)
#define RCC_INTR_HSERDYF                        RCC_INTR_HSERDYF_Msk
#define RCC_INTR_PLLRDYF_Pos                    4U
#define RCC_INTR_PLLRDYF_Msk                    (0x1U << RCC_INTR_PLLRDYF_Pos)
#define RCC_INTR_PLLRDYF                        RCC_INTR_PLLRDYF_Msk
#define RCC_INTR_CSSF_Pos                       7U
#define RCC_INTR_CSSF_Msk                       (0x1U << RCC_INTR_CSSF_Pos)
#define RCC_INTR_CSSF                           RCC_INTR_CSSF_Msk
#define RCC_INTR_LSIRDYIE_Pos                   8U
#define RCC_INTR_LSIRDYIE_Msk                   (0x1U << RCC_INTR_LSIRDYIE_Pos)
#define RCC_INTR_LSIRDYIE                       RCC_INTR_LSIRDYIE_Msk
#define RCC_INTR_LSERDYIE_Pos                   9U
#define RCC_INTR_LSERDYIE_Msk                   (0x1U << RCC_INTR_LSERDYIE_Pos)
#define RCC_INTR_LSERDYIE                       RCC_INTR_LSERDYIE_Msk
#define RCC_INTR_HSIRDYIE_Pos                   10U
#define RCC_INTR_HSIRDYIE_Msk                   (0x1U << RCC_INTR_HSIRDYIE_Pos)
#define RCC_INTR_HSIRDYIE                       RCC_INTR_HSIRDYIE_Msk
#define RCC_INTR_HSERDYIE_Pos                   11U
#define RCC_INTR_HSERDYIE_Msk                   (0x1U << RCC_INTR_HSERDYIE_Pos)
#define RCC_INTR_HSERDYIE                       RCC_INTR_HSERDYIE_Msk
#define RCC_INTR_PLLRDYIE_Pos                   12U
#define RCC_INTR_PLLRDYIE_Msk                   (0x1U << RCC_INTR_PLLRDYIE_Pos)
#define RCC_INTR_PLLRDYIE                       RCC_INTR_PLLRDYIE_Msk
#define RCC_INTR_LSIRDYC_Pos                    16U
#define RCC_INTR_LSIRDYC_Msk                    (0x1U << RCC_INTR_LSIRDYC_Pos)
#define RCC_INTR_LSIRDYC                        RCC_INTR_LSIRDYC_Msk
#define RCC_INTR_LSERDYC_Pos                    17U
#define RCC_INTR_LSERDYC_Msk                    (0x1U << RCC_INTR_LSERDYC_Pos)
#define RCC_INTR_LSERDYC                        RCC_INTR_LSERDYC_Msk
#define RCC_INTR_HSIRDYC_Pos                    18U
#define RCC_INTR_HSIRDYC_Msk                    (0x1U << RCC_INTR_HSIRDYC_Pos)
#define RCC_INTR_HSIRDYC                        RCC_INTR_HSIRDYC_Msk
#define RCC_INTR_HSERDYC_Pos                    19U
#define RCC_INTR_HSERDYC_Msk                    (0x1U << RCC_INTR_HSERDYC_Pos)
#define RCC_INTR_HSERDYC                        RCC_INTR_HSERDYC_Msk
#define RCC_INTR_PLLRDYC_Pos                    20U
#define RCC_INTR_PLLRDYC_Msk                    (0x1U << RCC_INTR_PLLRDYC_Pos)
#define RCC_INTR_PLLRDYC                        RCC_INTR_PLLRDYC_Msk
#define RCC_INTR_CSSC_Pos                       23U
#define RCC_INTR_CSSC_Msk                       (0x1U << RCC_INTR_CSSC_Pos)
#define RCC_INTR_CSSC                           RCC_INTR_CSSC_Msk

/* RCC_PB2PRSTR */
#define RCC_PB2PRSTR_AFIORST_Pos                0U
#define RCC_PB2PRSTR_AFIORST_Msk                (0x1U << RCC_PB2PRSTR_AFIORST_Pos)
#define RCC_PB2PRSTR_AFIORST                    RCC_PB2PRSTR_AFIORST_Msk
#define RCC_PB2PRSTR_IOPARST_Pos                2U
#define RCC_PB2PRSTR_IOPARST_Msk                (0x1U << RCC_PB2PRSTR_IOPARST_Pos)
#define RCC_PB2PRSTR_IOPARST                    RCC_PB2PRSTR_IOPARST_Msk
#define RCC_PB2PRSTR_IOPBRST_Pos                3U
#define RCC_PB2PRSTR_IOPBRST_Msk                (0x1U << RCC_PB2PRSTR_IOPBRST_Pos)
#define RCC_PB2PRSTR_IOPBRST                    RCC_PB2PRSTR_IOPBRST_Msk
#define RCC_PB2PRSTR_IOPCRST_Pos                4U
#define RCC_PB2PRSTR_IOPCRST_Msk                (0x1U << RCC_PB2PRSTR_IOPCRST_Pos)
#define RCC_PB2PRSTR_IOPCRST                    RCC_PB2PRSTR_IOPCRST_Msk
#define RCC_PB2PRSTR_IOPDRST_Pos                5U
#define RCC_PB2PRSTR_IOPDRST_Msk                (0x1U << RCC_PB2PRSTR_IOPDRST_Pos)
#define RCC_PB2PRSTR_IOPDRST                    RCC_PB2PRSTR_IOPDRST_Msk
#define RCC_PB2PRSTR_IOPERST_Pos                6U
#define RCC_PB2PRSTR_IOPERST_Msk                (0x1U << RCC_PB2PRSTR_IOPERST_Pos)
#define RCC_PB2PRSTR_IOPERST                    RCC_PB2PRSTR_IOPERST_Msk
#define RCC_PB2PRSTR_ADCRST_Pos                 9U
#define RCC_PB2PRSTR_ADCRST_Msk                 (0x1U << RCC_PB2PRSTR_ADCRST_Pos)
#define RCC_PB2PRSTR_ADCRST                     RCC_PB2PRSTR_ADCRST_Msk
#define RCC_PB2PRSTR_TIM1RST_Pos                11U
#define RCC_PB2PRSTR_TIM1RST_Msk                (0x1U << RCC_PB2PRSTR_TIM1RST_Pos)
#define RCC_PB2PRSTR_TIM1RST                    RCC_PB2PRSTR_TIM1RST_Msk
#define RCC_PB2PRSTR_SPI1RST_Pos                12U
#define RCC_PB2PRSTR_SPI1RST_Msk                (0x1U << RCC_PB2PRSTR_SPI1RST_Pos)
#define RCC_PB2PRSTR_SPI1RST                    RCC_PB2PRSTR_SPI1RST_Msk
#define RCC_PB2PRSTR_USART1RST_Pos              14U
#define RCC_PB2PRSTR_USART1RST_Msk              (0x1U << RCC_PB2PRSTR_USART1RST_Pos)
#define RCC_PB2PRSTR_USART1RST                  RCC_PB2PRSTR_USART1RST_Msk

/* RCC_PB1PRSTR */
#define RCC_PB1PRSTR_TIM2RST_Pos                0U
#define RCC_PB1PRSTR_TIM2RST_Msk                (0x1U << RCC_PB1PRSTR_TIM2RST_Pos)
#define RCC_PB1PRSTR_TIM2RST                    RCC_PB1PRSTR_TIM2RST_Msk
#define RCC_PB1PRSTR_TIM3RST_Pos                1U
#define RCC_PB1PRSTR_TIM3RST_Msk                (0x1U << RCC_PB1PRSTR_TIM3RST_Pos)
#define RCC_PB1PRSTR_TIM3RST                    RCC_PB1PRSTR_TIM3RST_Msk
#define RCC_PB1PRSTR_TIM4RST_Pos                2U
#define RCC_PB1PRSTR_TIM4RST_Msk                (0x1U << RCC_PB1PRSTR_TIM4RST_Pos)
#define RCC_PB1PRSTR_TIM4RST                    RCC_PB1PRSTR_TIM4RST_Msk
#define RCC_PB1PRSTR_USART6RST_Pos              6U
#define RCC_PB1PRSTR_USART6RST_Msk              (0x1U << RCC_PB1PRSTR_USART6RST_Pos)
#define RCC_PB1PRSTR_USART6RST                  RCC_PB1PRSTR_USART6RST_Msk
#define RCC_PB1PRSTR_USART7RST_Pos              7U
#define RCC_PB1PRSTR_USART7RST_Msk              (0x1U << RCC_PB1PRSTR_USART7RST_Pos)
#define RCC_PB1PRSTR_USART7RST                  RCC_PB1PRSTR_USART7RST_Msk
#define RCC_PB1PRSTR_USART8RST_Pos              8U
#define RCC_PB1PRSTR_USART8RST_Msk              (0x1U << RCC_PB1PRSTR_USART8RST_Pos)
#define RCC_PB1PRSTR_USART8RST                  RCC_PB1PRSTR_USART8RST_Msk
#define RCC_PB1PRSTR_WWDGRST_Pos                11U
#define RCC_PB1PRSTR_WWDGRST_Msk                (0x1U << RCC_PB1PRSTR_WWDGRST_Pos)
#define RCC_PB1PRSTR_WWDGRST                    RCC_PB1PRSTR_WWDGRST_Msk
#define RCC_PB1PRSTR_SPI2RST_Pos                14U
#define RCC_PB1PRSTR_SPI2RST_Msk                (0x1U << RCC_PB1PRSTR_SPI2RST_Pos)
#define RCC_PB1PRSTR_SPI2RST                    RCC_PB1PRSTR_SPI2RST_Msk
#define RCC_PB1PRSTR_USART2RST_Pos              17U
#define RCC_PB1PRSTR_USART2RST_Msk              (0x1U << RCC_PB1PRSTR_USART2RST_Pos)
#define RCC_PB1PRSTR_USART2RST                  RCC_PB1PRSTR_USART2RST_Msk
#define RCC_PB1PRSTR_USART3RST_Pos              18U
#define RCC_PB1PRSTR_USART3RST_Msk              (0x1U << RCC_PB1PRSTR_USART3RST_Pos)
#define RCC_PB1PRSTR_USART3RST                  RCC_PB1PRSTR_USART3RST_Msk
#define RCC_PB1PRSTR_USART4RST_Pos              19U
#define RCC_PB1PRSTR_USART4RST_Msk              (0x1U << RCC_PB1PRSTR_USART4RST_Pos)
#define RCC_PB1PRSTR_USART4RST                  RCC_PB1PRSTR_USART4RST_Msk
#define RCC_PB1PRSTR_USART5RST_Pos              20U
#define RCC_PB1PRSTR_USART5RST_Msk              (0x1U << RCC_PB1PRSTR_USART5RST_Pos)
#define RCC_PB1PRSTR_USART5RST                  RCC_PB1PRSTR_USART5RST_Msk
#define RCC_PB1PRSTR_I2C1RST_Pos                21U
#define RCC_PB1PRSTR_I2C1RST_Msk                (0x1U << RCC_PB1PRSTR_I2C1RST_Pos)
#define RCC_PB1PRSTR_I2C1RST                    RCC_PB1PRSTR_I2C1RST_Msk
#define RCC_PB1PRSTR_I2C2RST_Pos                22U
#define RCC_PB1PRSTR_I2C2RST_Msk                (0x1U << RCC_PB1PRSTR_I2C2RST_Pos)
#define RCC_PB1PRSTR_I2C2RST                    RCC_PB1PRSTR_I2C2RST_Msk
#define RCC_PB1PRSTR_CANRST_Pos                 25U
#define RCC_PB1PRSTR_CANRST_Msk                 (0x1U << RCC_PB1PRSTR_CANRST_Pos)
#define RCC_PB1PRSTR_CANRST                     RCC_PB1PRSTR_CANRST_Msk
#define RCC_PB1PRSTR_BKPRST_Pos                 27U
#define RCC_PB1PRSTR_BKPRST_Msk                 (0x1U << RCC_PB1PRSTR_BKPRST_Pos)
#define RCC_PB1PRSTR_BKPRST                     RCC_PB1PRSTR_BKPRST_Msk
#define RCC_PB1PRSTR_PWRRST_Pos                 28U
#define RCC_PB1PRSTR_PWRRST_Msk                 (0x1U << RCC_PB1PRSTR_PWRRST_Pos)
#define RCC_PB1PRSTR_PWRRST                     RCC_PB1PRSTR_PWRRST_Msk

/* RCC_HBPCENR */
#define RCC_HBPCENR_DMA1EN_Pos                  0U
#define RCC_HBPCENR_DMA1EN_Msk                  (0x1U << RCC_HBPCENR_DMA1EN_Pos)
#define RCC_HBPCENR_DMA1EN                      RCC_HBPCENR_DMA1EN_Msk
#define RCC_HBPCENR_DMA2EN_Pos                  1U
#define RCC_HBPCENR_DMA2EN_Msk                  (0x1U << RCC_HBPCENR_DMA2EN_Pos)
#define RCC_HBPCENR_DMA2EN                      RCC_HBPCENR_DMA2EN_Msk
#define RCC_HBPCENR_SRAMEN_Pos                  2U
#define RCC_HBPCENR_SRAMEN_Msk                  (0x1U << RCC_HBPCENR_SRAMEN_Pos)
#define RCC_HBPCENR_SRAMEN                      RCC_HBPCENR_SRAMEN_Msk
#define RCC_HBPCENR_QSPI1EN_Pos                 5U
#define RCC_HBPCENR_QSPI1EN_Msk                 (0x1U << RCC_HBPCENR_QSPI1EN_Pos)
#define RCC_HBPCENR_QSPI1EN                     RCC_HBPCENR_QSPI1EN_Msk
#define RCC_HBPCENR_CRCEN_Pos                   6U
#define RCC_HBPCENR_CRCEN_Msk                   (0x1U << RCC_HBPCENR_CRCEN_Pos)
#define RCC_HBPCENR_CRCEN                       RCC_HBPCENR_CRCEN_Msk
#define RCC_HBPCENR_PIOCEN_Pos                  7U
#define RCC_HBPCENR_PIOCEN_Msk                  (0x1U << RCC_HBPCENR_PIOCEN_Pos)
#define RCC_HBPCENR_PIOCEN                      RCC_HBPCENR_PIOCEN_Msk
#define RCC_HBPCENR_FSMCEN_Pos                  8U
#define RCC_HBPCENR_FSMCEN_Msk                  (0x1U << RCC_HBPCENR_FSMCEN_Pos)
#define RCC_HBPCENR_FSMCEN                      RCC_HBPCENR_FSMCEN_Msk
#define RCC_HBPCENR_USBHSEN_Pos                 11U
#define RCC_HBPCENR_USBHSEN_Msk                 (0x1U << RCC_HBPCENR_USBHSEN_Pos)
#define RCC_HBPCENR_USBHSEN                     RCC_HBPCENR_USBHSEN_Msk
#define RCC_HBPCENR_USBFSEN_Pos                 12U
#define RCC_HBPCENR_USBFSEN_Msk                 (0x1U << RCC_HBPCENR_USBFSEN_Pos)
#define RCC_HBPCENR_USBFSEN                     RCC_HBPCENR_USBFSEN_Msk
#define RCC_HBPCENR_USBPDEN_Pos                 17U
#define RCC_HBPCENR_USBPDEN_Msk                 (0x1U << RCC_HBPCENR_USBPDEN_Pos)
#define RCC_HBPCENR_USBPDEN                     RCC_HBPCENR_USBPDEN_Msk

/* RCC_PB2PCENR */
#define RCC_PB2PCENR_AFIOEN_Pos                 0U
#define RCC_PB2PCENR_AFIOEN_Msk                 (0x1U << RCC_PB2PCENR_AFIOEN_Pos)
#define RCC_PB2PCENR_AFIOEN                     RCC_PB2PCENR_AFIOEN_Msk
#define RCC_PB2PCENR_IOPAEN_Pos                 2U
#define RCC_PB2PCENR_IOPAEN_Msk                 (0x1U << RCC_PB2PCENR_IOPAEN_Pos)
#define RCC_PB2PCENR_IOPAEN                     RCC_PB2PCENR_IOPAEN_Msk
#define RCC_PB2PCENR_IOPBEN_Pos                 3U
#define RCC_PB2PCENR_IOPBEN_Msk                 (0x1U << RCC_PB2PCENR_IOPBEN_Pos)
#define RCC_PB2PCENR_IOPBEN                     RCC_PB2PCENR_IOPBEN_Msk
#define RCC_PB2PCENR_IOPCEN_Pos                 4U
#define RCC_PB2PCENR_IOPCEN_Msk                 (0x1U << RCC_PB2PCENR_IOPCEN_Pos)
#define RCC_PB2PCENR_IOPCEN                     RCC_PB2PCENR_IOPCEN_Msk
#define RCC_PB2PCENR_IOPDEN_Pos                 5U
#define RCC_PB2PCENR_IOPDEN_Msk                 (0x1U << RCC_PB2PCENR_IOPDEN_Pos)
#define RCC_PB2PCENR_IOPDEN                     RCC_PB2PCENR_IOPDEN_Msk
#define RCC_PB2PCENR_IOPEEN_Pos                 6U
#define RCC_PB2PCENR_IOPEEN_Msk                 (0x1U << RCC_PB2PCENR_IOPEEN_Pos)
#define RCC_PB2PCENR_IOPEEN                     RCC_PB2PCENR_IOPEEN_Msk
#define RCC_PB2PCENR_ADCEN_Pos                  9U
#define RCC_PB2PCENR_ADCEN_Msk                  (0x1U << RCC_PB2PCENR_ADCEN_Pos)
#define RCC_PB2PCENR_ADCEN                      RCC_PB2PCENR_ADCEN_Msk
#define RCC_PB2PCENR_TIM1EN_Pos                 11U
#define RCC_PB2PCENR_TIM1EN_Msk                 (0x1U << RCC_PB2PCENR_TIM1EN_Pos)
#define RCC_PB2PCENR_TIM1EN                     RCC_PB2PCENR_TIM1EN_Msk
#define RCC_PB2PCENR_SPI1EN_Pos                 12U
#define RCC_PB2PCENR_SPI1EN_Msk                 (0x1U << RCC_PB2PCENR_SPI1EN_Pos)
#define RCC_PB2PCENR_SPI1EN                     RCC_PB2PCENR_SPI1EN_Msk
#define RCC_PB2PCENR_USART1EN_Pos               14U
#define RCC_PB2PCENR_USART1EN_Msk               (0x1U << RCC_PB2PCENR_USART1EN_Pos)
#define RCC_PB2PCENR_USART1EN                   RCC_PB2PCENR_USART1EN_Msk

/* RCC_PB1PCENR */
#define RCC_PB1PCENR_TIM2EN_Pos                 0U
#define RCC_PB1PCENR_TIM2EN_Msk                 (0x1U << RCC_PB1PCENR_TIM2EN_Pos)
#define RCC_PB1PCENR_TIM2EN                     RCC_PB1PCENR_TIM2EN_Msk
#define RCC_PB1PCENR_TIM3EN_Pos                 1U
#define RCC_PB1PCENR_TIM3EN_Msk                 (0x1U << RCC_PB1PCENR_TIM3EN_Pos)
#define RCC_PB1PCENR_TIM3EN                     RCC_PB1PCENR_TIM3EN_Msk
#define RCC_PB1PCENR_TIM4EN_Pos                 2U
#define RCC_PB1PCENR_TIM4EN_Msk                 (0x1U << RCC_PB1PCENR_TIM4EN_Pos)
#define RCC_PB1PCENR_TIM4EN                     RCC_PB1PCENR_TIM4EN_Msk
#define RCC_PB1PCENR_USART6EN_Pos               6U
#define RCC_PB1PCENR_USART6EN_Msk               (0x1U << RCC_PB1PCENR_USART6EN_Pos)
#define RCC_PB1PCENR_USART6EN                   RCC_PB1PCENR_USART6EN_Msk
#define RCC_PB1PCENR_USART7EN_Pos               7U
#define RCC_PB1PCENR_USART7EN_Msk               (0x1U << RCC_PB1PCENR_USART7EN_Pos)
#define RCC_PB1PCENR_USART7EN                   RCC_PB1PCENR_USART7EN_Msk
#define RCC_PB1PCENR_USART8EN_Pos               8U
#define RCC_PB1PCENR_USART8EN_Msk               (0x1U << RCC_PB1PCENR_USART8EN_Pos)
#define RCC_PB1PCENR_USART8EN                   RCC_PB1PCENR_USART8EN_Msk
#define RCC_PB1PCENR_WWDGEN_Pos                 11U
#define RCC_PB1PCENR_WWDGEN_Msk                 (0x1U << RCC_PB1PCENR_WWDGEN_Pos)
#define RCC_PB1PCENR_WWDGEN                     RCC_PB1PCENR_WWDGEN_Msk
#define RCC_PB1PCENR_SPI2EN_Pos                 14U
#define RCC_PB1PCENR_SPI2EN_Msk                 (0x1U << RCC_PB1PCENR_SPI2EN_Pos)
#define RCC_PB1PCENR_SPI2EN                     RCC_PB1PCENR_SPI2EN_Msk
#define RCC_PB1PCENR_USART2EN_Pos               17U
#define RCC_PB1PCENR_USART2EN_Msk               (0x1U << RCC_PB1PCENR_USART2EN_Pos)
#define RCC_PB1PCENR_USART2EN                   RCC_PB1PCENR_USART2EN_Msk
#define RCC_PB1PCENR_USART3EN_Pos               18U
#define RCC_PB1PCENR_USART3EN_Msk               (0x1U << RCC_PB1PCENR_USART3EN_Pos)
#define RCC_PB1PCENR_USART3EN                   RCC_PB1PCENR_USART3EN_Msk
#define RCC_PB1PCENR_USART4EN_Pos               19U
#define RCC_PB1PCENR_USART4EN_Msk               (0x1U << RCC_PB1PCENR_USART4EN_Pos)
#define RCC_PB1PCENR_USART4EN                   RCC_PB1PCENR_USART4EN_Msk
#define RCC_PB1PCENR_USART5EN_Pos               20U
#define RCC_PB1PCENR_USART5EN_Msk               (0x1U << RCC_PB1PCENR_USART5EN_Pos)
#define RCC_PB1PCENR_USART5EN                   RCC_PB1PCENR_USART5EN_Msk
#define RCC_PB1PCENR_I2C1EN_Pos                 21U
#define RCC_PB1PCENR_I2C1EN_Msk                 (0x1U << RCC_PB1PCENR_I2C1EN_Pos)
#define RCC_PB1PCENR_I2C1EN                     RCC_PB1PCENR_I2C1EN_Msk
#define RCC_PB1PCENR_I2C2EN_Pos                 22U
#define RCC_PB1PCENR_I2C2EN_Msk                 (0x1U << RCC_PB1PCENR_I2C2EN_Pos)
#define RCC_PB1PCENR_I2C2EN                     RCC_PB1PCENR_I2C2EN_Msk
#define RCC_PB1PCENR_CANEN_Pos                  25U
#define RCC_PB1PCENR_CANEN_Msk                  (0x1U << RCC_PB1PCENR_CANEN_Pos)
#define RCC_PB1PCENR_CANEN                      RCC_PB1PCENR_CANEN_Msk
#define RCC_PB1PCENR_BKPEN_Pos                  27U
#define RCC_PB1PCENR_BKPEN_Msk                  (0x1U << RCC_PB1PCENR_BKPEN_Pos)
#define RCC_PB1PCENR_BKPEN                      RCC_PB1PCENR_BKPEN_Msk
#define RCC_PB1PCENR_PWREN_Pos                  28U
#define RCC_PB1PCENR_PWREN_Msk                  (0x1U << RCC_PB1PCENR_PWREN_Pos)
#define RCC_PB1PCENR_PWREN                      RCC_PB1PCENR_PWREN_Msk

/* RCC_BDCTLR */
#define RCC_BDCTLR_LSEON_Pos                    0U
#define RCC_BDCTLR_LSEON_Msk                    (0x1U << RCC_BDCTLR_LSEON_Pos)
#define RCC_BDCTLR_LSEON                        RCC_BDCTLR_LSEON_Msk
#define RCC_BDCTLR_LSERDY_Pos                   1U
#define RCC_BDCTLR_LSERDY_Msk                   (0x1U << RCC_BDCTLR_LSERDY_Pos)
#define RCC_BDCTLR_LSERDY                       RCC_BDCTLR_LSERDY_Msk
#define RCC_BDCTLR_LSEBYP_Pos                   2U
#define RCC_BDCTLR_LSEBYP_Msk                   (0x1U << RCC_BDCTLR_LSEBYP_Pos)
#define RCC_BDCTLR_LSEBYP                       RCC_BDCTLR_LSEBYP_Msk
#define RCC_BDCTLR_RTCSEL_Pos                   8U
#define RCC_BDCTLR_RTCSEL_Msk                   (0x3U << RCC_BDCTLR_RTCSEL_Pos)
#define RCC_BDCTLR_RTCSEL                       RCC_BDCTLR_RTCSEL_Msk
#define RCC_BDCTLR_RTCSEL_NO_CLK                (0U << RCC_BDCTLR_RTCSEL_Pos)
#define RCC_BDCTLR_RTCSEL_LSE                   (1U << RCC_BDCTLR_RTCSEL_Pos)
#define RCC_BDCTLR_RTCSEL_LSI                   (2U << RCC_BDCTLR_RTCSEL_Pos)
#define RCC_BDCTLR_RTCSEL_HSE                   (3U << RCC_BDCTLR_RTCSEL_Pos)
#define RCC_BDCTLR_RTCEN_Pos                    15U
#define RCC_BDCTLR_RTCEN_Msk                    (0x1U << RCC_BDCTLR_RTCEN_Pos)
#define RCC_BDCTLR_RTCEN                        RCC_BDCTLR_RTCEN_Msk
#define RCC_BDCTLR_BDRST_Pos                    16U
#define RCC_BDCTLR_BDRST_Msk                    (0x1U << RCC_BDCTLR_BDRST_Pos)
#define RCC_BDCTLR_BDRST                        RCC_BDCTLR_BDRST_Msk

/* RCC_RSTSCKR */
#define RCC_RSTSCKR_LSION_Pos                   0U
#define RCC_RSTSCKR_LSION_Msk                   (0x1U << RCC_RSTSCKR_LSION_Pos)
#define RCC_RSTSCKR_LSION                       RCC_RSTSCKR_LSION_Msk
#define RCC_RSTSCKR_LSIRDY_Pos                  1U
#define RCC_RSTSCKR_LSIRDY_Msk                  (0x1U << RCC_RSTSCKR_LSIRDY_Pos)
#define RCC_RSTSCKR_LSIRDY                      RCC_RSTSCKR_LSIRDY_Msk
#define RCC_RSTSCKR_RMVF_Pos                    24U
#define RCC_RSTSCKR_RMVF_Msk                    (0x1U << RCC_RSTSCKR_RMVF_Pos)
#define RCC_RSTSCKR_RMVF                        RCC_RSTSCKR_RMVF_Msk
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

/* RCC_HBRSTR */
#define RCC_HBRSTR_QSPI1RST_Pos                 5U
#define RCC_HBRSTR_QSPI1RST_Msk                 (0x1U << RCC_HBRSTR_QSPI1RST_Pos)
#define RCC_HBRSTR_QSPI1RST                     RCC_HBRSTR_QSPI1RST_Msk
#define RCC_HBRSTR_PIOCRST_Pos                  7U
#define RCC_HBRSTR_PIOCRST_Msk                  (0x1U << RCC_HBRSTR_PIOCRST_Pos)
#define RCC_HBRSTR_PIOCRST                      RCC_HBRSTR_PIOCRST_Msk
#define RCC_HBRSTR_FSMCRST_Pos                  8U
#define RCC_HBRSTR_FSMCRST_Msk                  (0x1U << RCC_HBRSTR_FSMCRST_Pos)
#define RCC_HBRSTR_FSMCRST                      RCC_HBRSTR_FSMCRST_Msk
#define RCC_HBRSTR_USBFSRST_Pos                 12U
#define RCC_HBRSTR_USBFSRST_Msk                 (0x1U << RCC_HBRSTR_USBFSRST_Pos)
#define RCC_HBRSTR_USBFSRST                     RCC_HBRSTR_USBFSRST_Msk
#define RCC_HBRSTR_USBPDRST_Pos                 17U
#define RCC_HBRSTR_USBPDRST_Msk                 (0x1U << RCC_HBRSTR_USBPDRST_Pos)
#define RCC_HBRSTR_USBPDRST                     RCC_HBRSTR_USBPDRST_Msk

/* RCC_CFGR2 */
#define RCC_CFGR2_ADCSRC_Pos                    21U
#define RCC_CFGR2_ADCSRC_Msk                    (0x3U << RCC_CFGR2_ADCSRC_Pos)
#define RCC_CFGR2_ADCSRC                        RCC_CFGR2_ADCSRC_Msk
#define RCC_CFGR2_ADCSRC_HCLK_DIV2              (0U << RCC_CFGR2_ADCSRC_Pos)
#define RCC_CFGR2_ADCSRC_HCLK                   (1U << RCC_CFGR2_ADCSRC_Pos)
#define RCC_CFGR2_ADCSRC_USBHS_PLL_DIV5         (2U << RCC_CFGR2_ADCSRC_Pos)
#define RCC_CFGR2_ADCSRC_USBHS_PLL_DIV6         (3U << RCC_CFGR2_ADCSRC_Pos)
#define RCC_CFGR2_ADC_DUTY_SEL_Pos              23U
#define RCC_CFGR2_ADC_DUTY_SEL_Msk              (0x1U << RCC_CFGR2_ADC_DUTY_SEL_Pos)
#define RCC_CFGR2_ADC_DUTY_SEL                  RCC_CFGR2_ADC_DUTY_SEL_Msk
#define RCC_CFGR2_USBHSPLLDIV_Pos               24U
#define RCC_CFGR2_USBHSPLLDIV_Msk               (0x7U << RCC_CFGR2_USBHSPLLDIV_Pos)
#define RCC_CFGR2_USBHSPLLDIV                   RCC_CFGR2_USBHSPLLDIV_Msk
#define RCC_CFGR2_USBHSPLLDIV_DIV1              (0U << RCC_CFGR2_USBHSPLLDIV_Pos)
#define RCC_CFGR2_USBHSPLLDIV_DIV2              (1U << RCC_CFGR2_USBHSPLLDIV_Pos)
#define RCC_CFGR2_USBHSPLLDIV_DIV3              (2U << RCC_CFGR2_USBHSPLLDIV_Pos)
#define RCC_CFGR2_USBHSPLLDIV_DIV4              (3U << RCC_CFGR2_USBHSPLLDIV_Pos)
#define RCC_CFGR2_USBHSPLLDIV_DIV5              (4U << RCC_CFGR2_USBHSPLLDIV_Pos)
#define RCC_CFGR2_USBHSPLLDIV_DIV6              (5U << RCC_CFGR2_USBHSPLLDIV_Pos)
#define RCC_CFGR2_USBHSPLLDIV_DIV7              (6U << RCC_CFGR2_USBHSPLLDIV_Pos)
#define RCC_CFGR2_USBHSPLLDIV_DIV8              (7U << RCC_CFGR2_USBHSPLLDIV_Pos)
#define RCC_CFGR2_USBHSPLLSRC_Pos               27U
#define RCC_CFGR2_USBHSPLLSRC_Msk               (0x1U << RCC_CFGR2_USBHSPLLSRC_Pos)
#define RCC_CFGR2_USBHSPLLSRC                   RCC_CFGR2_USBHSPLLSRC_Msk
#define RCC_CFGR2_USBHSPLLSRC_HSE               (0U << RCC_CFGR2_USBHSPLLSRC_Pos)
#define RCC_CFGR2_USBHSPLLSRC_HSI               (1U << RCC_CFGR2_USBHSPLLSRC_Pos)
#define RCC_CFGR2_USBHSPLL_REFSEL_Pos           28U
#define RCC_CFGR2_USBHSPLL_REFSEL_Msk           (0x3U << RCC_CFGR2_USBHSPLL_REFSEL_Pos)
#define RCC_CFGR2_USBHSPLL_REFSEL               RCC_CFGR2_USBHSPLL_REFSEL_Msk
#define RCC_CFGR2_USBHSPLL_REFSEL__5M           (0U << RCC_CFGR2_USBHSPLL_REFSEL_Pos)
#define RCC_CFGR2_USBHSPLL_REFSEL__8M           (1U << RCC_CFGR2_USBHSPLL_REFSEL_Pos)
#define RCC_CFGR2_USBHSPLL_REFSEL__20M          (2U << RCC_CFGR2_USBHSPLL_REFSEL_Pos)
#define RCC_CFGR2_USBHSPLL_REFSEL__24M          (3U << RCC_CFGR2_USBHSPLL_REFSEL_Pos)
#define RCC_CFGR2_USBFSSRC_Pos                  31U
#define RCC_CFGR2_USBFSSRC_Msk                  (0x1U << RCC_CFGR2_USBFSSRC_Pos)
#define RCC_CFGR2_USBFSSRC                      RCC_CFGR2_USBFSSRC_Msk

/*===========================================================================*/
/* RTC (common) fields.                                                      */
/*===========================================================================*/

/* RTC_CTLRH */
#define RTC_CTLRH_SECIE_Pos                     0U
#define RTC_CTLRH_SECIE_Msk                     (0x1U << RTC_CTLRH_SECIE_Pos)
#define RTC_CTLRH_SECIE                         RTC_CTLRH_SECIE_Msk
#define RTC_CTLRH_ALRIE_Pos                     1U
#define RTC_CTLRH_ALRIE_Msk                     (0x1U << RTC_CTLRH_ALRIE_Pos)
#define RTC_CTLRH_ALRIE                         RTC_CTLRH_ALRIE_Msk
#define RTC_CTLRH_OWIE_Pos                      2U
#define RTC_CTLRH_OWIE_Msk                      (0x1U << RTC_CTLRH_OWIE_Pos)
#define RTC_CTLRH_OWIE                          RTC_CTLRH_OWIE_Msk

/* RTC_CTLRL */
#define RTC_CTLRL_SECF_Pos                      0U
#define RTC_CTLRL_SECF_Msk                      (0x1U << RTC_CTLRL_SECF_Pos)
#define RTC_CTLRL_SECF                          RTC_CTLRL_SECF_Msk
#define RTC_CTLRL_ALRF_Pos                      1U
#define RTC_CTLRL_ALRF_Msk                      (0x1U << RTC_CTLRL_ALRF_Pos)
#define RTC_CTLRL_ALRF                          RTC_CTLRL_ALRF_Msk
#define RTC_CTLRL_OWF_Pos                       2U
#define RTC_CTLRL_OWF_Msk                       (0x1U << RTC_CTLRL_OWF_Pos)
#define RTC_CTLRL_OWF                           RTC_CTLRL_OWF_Msk
#define RTC_CTLRL_RSF_Pos                       3U
#define RTC_CTLRL_RSF_Msk                       (0x1U << RTC_CTLRL_RSF_Pos)
#define RTC_CTLRL_RSF                           RTC_CTLRL_RSF_Msk
#define RTC_CTLRL_CNF_Pos                       4U
#define RTC_CTLRL_CNF_Msk                       (0x1U << RTC_CTLRL_CNF_Pos)
#define RTC_CTLRL_CNF                           RTC_CTLRL_CNF_Msk
#define RTC_CTLRL_RTOFF_Pos                     5U
#define RTC_CTLRL_RTOFF_Msk                     (0x1U << RTC_CTLRL_RTOFF_Pos)
#define RTC_CTLRL_RTOFF                         RTC_CTLRL_RTOFF_Msk

/* RTC_PSCRH */
#define RTC_PSCRH_PRLH_Pos                      0U
#define RTC_PSCRH_PRLH_Msk                      (0xFU << RTC_PSCRH_PRLH_Pos)
#define RTC_PSCRH_PRLH                          RTC_PSCRH_PRLH_Msk

/* RTC_PSCRL */
#define RTC_PSCRL_PRLL_Pos                      0U
#define RTC_PSCRL_PRLL_Msk                      (0xFFFFU << RTC_PSCRL_PRLL_Pos)
#define RTC_PSCRL_PRLL                          RTC_PSCRL_PRLL_Msk

/* RTC_DIVH */
#define RTC_DIVH_DIVH_Pos                       0U
#define RTC_DIVH_DIVH_Msk                       (0xFU << RTC_DIVH_DIVH_Pos)
#define RTC_DIVH_DIVH                           RTC_DIVH_DIVH_Msk

/* RTC_DIVL */
#define RTC_DIVL_DIVL_Pos                       0U
#define RTC_DIVL_DIVL_Msk                       (0xFFFFU << RTC_DIVL_DIVL_Pos)
#define RTC_DIVL_DIVL                           RTC_DIVL_DIVL_Msk

/* RTC_CNTH */
#define RTC_CNTH_CNTH_Pos                       0U
#define RTC_CNTH_CNTH_Msk                       (0xFFFFU << RTC_CNTH_CNTH_Pos)
#define RTC_CNTH_CNTH                           RTC_CNTH_CNTH_Msk

/* RTC_CNTL */
#define RTC_CNTL_CNTL_Pos                       0U
#define RTC_CNTL_CNTL_Msk                       (0xFFFFU << RTC_CNTL_CNTL_Pos)
#define RTC_CNTL_CNTL                           RTC_CNTL_CNTL_Msk

/* RTC_ALRMH */
#define RTC_ALRMH_ALRH_Pos                      0U
#define RTC_ALRMH_ALRH_Msk                      (0xFFFFU << RTC_ALRMH_ALRH_Pos)
#define RTC_ALRMH_ALRH                          RTC_ALRMH_ALRH_Msk

/* RTC_ALRML */
#define RTC_ALRML_ALRL_Pos                      0U
#define RTC_ALRML_ALRL_Msk                      (0xFFFFU << RTC_ALRML_ALRL_Pos)
#define RTC_ALRML_ALRL                          RTC_ALRML_ALRL_Msk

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
/* TIMER (v3b) fields.                                                       */
/*===========================================================================*/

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
#define ADTM_CTLR1_OPM_Pos                      3U
#define ADTM_CTLR1_OPM_Msk                      (0x1U << ADTM_CTLR1_OPM_Pos)
#define ADTM_CTLR1_OPM                          ADTM_CTLR1_OPM_Msk
#define ADTM_CTLR1_DIR_Pos                      4U
#define ADTM_CTLR1_DIR_Msk                      (0x1U << ADTM_CTLR1_DIR_Pos)
#define ADTM_CTLR1_DIR                          ADTM_CTLR1_DIR_Msk
#define ADTM_CTLR1_CMS_Pos                      5U
#define ADTM_CTLR1_CMS_Msk                      (0x3U << ADTM_CTLR1_CMS_Pos)
#define ADTM_CTLR1_CMS                          ADTM_CTLR1_CMS_Msk
#define ADTM_CTLR1_ARPE_Pos                     7U
#define ADTM_CTLR1_ARPE_Msk                     (0x1U << ADTM_CTLR1_ARPE_Pos)
#define ADTM_CTLR1_ARPE                         ADTM_CTLR1_ARPE_Msk
#define ADTM_CTLR1_CKD_Pos                      8U
#define ADTM_CTLR1_CKD_Msk                      (0x3U << ADTM_CTLR1_CKD_Pos)
#define ADTM_CTLR1_CKD                          ADTM_CTLR1_CKD_Msk
#define ADTM_CTLR1_BKSEL_Pos                    12U
#define ADTM_CTLR1_BKSEL_Msk                    (0x1U << ADTM_CTLR1_BKSEL_Pos)
#define ADTM_CTLR1_BKSEL                        ADTM_CTLR1_BKSEL_Msk
#define ADTM_CTLR1_TMR_CAP_OV_EN_Pos            14U
#define ADTM_CTLR1_TMR_CAP_OV_EN_Msk            (0x1U << ADTM_CTLR1_TMR_CAP_OV_EN_Pos)
#define ADTM_CTLR1_TMR_CAP_OV_EN                ADTM_CTLR1_TMR_CAP_OV_EN_Msk
#define ADTM_CTLR1_TMR_CAP_LVL_EN_Pos           15U
#define ADTM_CTLR1_TMR_CAP_LVL_EN_Msk           (0x1U << ADTM_CTLR1_TMR_CAP_LVL_EN_Pos)
#define ADTM_CTLR1_TMR_CAP_LVL_EN               ADTM_CTLR1_TMR_CAP_LVL_EN_Msk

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
#define ADTM_CTLR2_MMS_Pos                      4U
#define ADTM_CTLR2_MMS_Msk                      (0x7U << ADTM_CTLR2_MMS_Pos)
#define ADTM_CTLR2_MMS                          ADTM_CTLR2_MMS_Msk
#define ADTM_CTLR2_TI1S_Pos                     7U
#define ADTM_CTLR2_TI1S_Msk                     (0x1U << ADTM_CTLR2_TI1S_Pos)
#define ADTM_CTLR2_TI1S                         ADTM_CTLR2_TI1S_Msk
#define ADTM_CTLR2_OIS1_Pos                     8U
#define ADTM_CTLR2_OIS1_Msk                     (0x1U << ADTM_CTLR2_OIS1_Pos)
#define ADTM_CTLR2_OIS1                         ADTM_CTLR2_OIS1_Msk
#define ADTM_CTLR2_OIS1N_Pos                    9U
#define ADTM_CTLR2_OIS1N_Msk                    (0x1U << ADTM_CTLR2_OIS1N_Pos)
#define ADTM_CTLR2_OIS1N                        ADTM_CTLR2_OIS1N_Msk
#define ADTM_CTLR2_OIS2_Pos                     10U
#define ADTM_CTLR2_OIS2_Msk                     (0x1U << ADTM_CTLR2_OIS2_Pos)
#define ADTM_CTLR2_OIS2                         ADTM_CTLR2_OIS2_Msk
#define ADTM_CTLR2_OIS2N_Pos                    11U
#define ADTM_CTLR2_OIS2N_Msk                    (0x1U << ADTM_CTLR2_OIS2N_Pos)
#define ADTM_CTLR2_OIS2N                        ADTM_CTLR2_OIS2N_Msk
#define ADTM_CTLR2_OIS3_Pos                     12U
#define ADTM_CTLR2_OIS3_Msk                     (0x1U << ADTM_CTLR2_OIS3_Pos)
#define ADTM_CTLR2_OIS3                         ADTM_CTLR2_OIS3_Msk
#define ADTM_CTLR2_OIS3N_Pos                    13U
#define ADTM_CTLR2_OIS3N_Msk                    (0x1U << ADTM_CTLR2_OIS3N_Pos)
#define ADTM_CTLR2_OIS3N                        ADTM_CTLR2_OIS3N_Msk
#define ADTM_CTLR2_OIS4_Pos                     14U
#define ADTM_CTLR2_OIS4_Msk                     (0x1U << ADTM_CTLR2_OIS4_Pos)
#define ADTM_CTLR2_OIS4                         ADTM_CTLR2_OIS4_Msk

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
#define ADTM_DMAINTENR_CC1IE_Pos                1U
#define ADTM_DMAINTENR_CC1IE_Msk                (0x1U << ADTM_DMAINTENR_CC1IE_Pos)
#define ADTM_DMAINTENR_CC1IE                    ADTM_DMAINTENR_CC1IE_Msk
#define ADTM_DMAINTENR_CC2IE_Pos                2U
#define ADTM_DMAINTENR_CC2IE_Msk                (0x1U << ADTM_DMAINTENR_CC2IE_Pos)
#define ADTM_DMAINTENR_CC2IE                    ADTM_DMAINTENR_CC2IE_Msk
#define ADTM_DMAINTENR_CC3IE_Pos                3U
#define ADTM_DMAINTENR_CC3IE_Msk                (0x1U << ADTM_DMAINTENR_CC3IE_Pos)
#define ADTM_DMAINTENR_CC3IE                    ADTM_DMAINTENR_CC3IE_Msk
#define ADTM_DMAINTENR_CC4IE_Pos                4U
#define ADTM_DMAINTENR_CC4IE_Msk                (0x1U << ADTM_DMAINTENR_CC4IE_Pos)
#define ADTM_DMAINTENR_CC4IE                    ADTM_DMAINTENR_CC4IE_Msk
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
#define ADTM_DMAINTENR_CC1DE_Pos                9U
#define ADTM_DMAINTENR_CC1DE_Msk                (0x1U << ADTM_DMAINTENR_CC1DE_Pos)
#define ADTM_DMAINTENR_CC1DE                    ADTM_DMAINTENR_CC1DE_Msk
#define ADTM_DMAINTENR_CC2DE_Pos                10U
#define ADTM_DMAINTENR_CC2DE_Msk                (0x1U << ADTM_DMAINTENR_CC2DE_Pos)
#define ADTM_DMAINTENR_CC2DE                    ADTM_DMAINTENR_CC2DE_Msk
#define ADTM_DMAINTENR_CC3DE_Pos                11U
#define ADTM_DMAINTENR_CC3DE_Msk                (0x1U << ADTM_DMAINTENR_CC3DE_Pos)
#define ADTM_DMAINTENR_CC3DE                    ADTM_DMAINTENR_CC3DE_Msk
#define ADTM_DMAINTENR_CC4DE_Pos                12U
#define ADTM_DMAINTENR_CC4DE_Msk                (0x1U << ADTM_DMAINTENR_CC4DE_Pos)
#define ADTM_DMAINTENR_CC4DE                    ADTM_DMAINTENR_CC4DE_Msk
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
#define ADTM_INTFR_CC1IF_Pos                    1U
#define ADTM_INTFR_CC1IF_Msk                    (0x1U << ADTM_INTFR_CC1IF_Pos)
#define ADTM_INTFR_CC1IF                        ADTM_INTFR_CC1IF_Msk
#define ADTM_INTFR_CC2IF_Pos                    2U
#define ADTM_INTFR_CC2IF_Msk                    (0x1U << ADTM_INTFR_CC2IF_Pos)
#define ADTM_INTFR_CC2IF                        ADTM_INTFR_CC2IF_Msk
#define ADTM_INTFR_CC3IF_Pos                    3U
#define ADTM_INTFR_CC3IF_Msk                    (0x1U << ADTM_INTFR_CC3IF_Pos)
#define ADTM_INTFR_CC3IF                        ADTM_INTFR_CC3IF_Msk
#define ADTM_INTFR_CC4IF_Pos                    4U
#define ADTM_INTFR_CC4IF_Msk                    (0x1U << ADTM_INTFR_CC4IF_Pos)
#define ADTM_INTFR_CC4IF                        ADTM_INTFR_CC4IF_Msk
#define ADTM_INTFR_COMIF_Pos                    5U
#define ADTM_INTFR_COMIF_Msk                    (0x1U << ADTM_INTFR_COMIF_Pos)
#define ADTM_INTFR_COMIF                        ADTM_INTFR_COMIF_Msk
#define ADTM_INTFR_TIF_Pos                      6U
#define ADTM_INTFR_TIF_Msk                      (0x1U << ADTM_INTFR_TIF_Pos)
#define ADTM_INTFR_TIF                          ADTM_INTFR_TIF_Msk
#define ADTM_INTFR_BIF_Pos                      7U
#define ADTM_INTFR_BIF_Msk                      (0x1U << ADTM_INTFR_BIF_Pos)
#define ADTM_INTFR_BIF                          ADTM_INTFR_BIF_Msk
#define ADTM_INTFR_CC1OF_Pos                    9U
#define ADTM_INTFR_CC1OF_Msk                    (0x1U << ADTM_INTFR_CC1OF_Pos)
#define ADTM_INTFR_CC1OF                        ADTM_INTFR_CC1OF_Msk
#define ADTM_INTFR_CC2OF_Pos                    10U
#define ADTM_INTFR_CC2OF_Msk                    (0x1U << ADTM_INTFR_CC2OF_Pos)
#define ADTM_INTFR_CC2OF                        ADTM_INTFR_CC2OF_Msk
#define ADTM_INTFR_CC3OF_Pos                    11U
#define ADTM_INTFR_CC3OF_Msk                    (0x1U << ADTM_INTFR_CC3OF_Pos)
#define ADTM_INTFR_CC3OF                        ADTM_INTFR_CC3OF_Msk
#define ADTM_INTFR_CC4OF_Pos                    12U
#define ADTM_INTFR_CC4OF_Msk                    (0x1U << ADTM_INTFR_CC4OF_Pos)
#define ADTM_INTFR_CC4OF                        ADTM_INTFR_CC4OF_Msk

/* ADTM_SWEVGR */
#define ADTM_SWEVGR_UG_Pos                      0U
#define ADTM_SWEVGR_UG_Msk                      (0x1U << ADTM_SWEVGR_UG_Pos)
#define ADTM_SWEVGR_UG                          ADTM_SWEVGR_UG_Msk
#define ADTM_SWEVGR_CC1G_Pos                    1U
#define ADTM_SWEVGR_CC1G_Msk                    (0x1U << ADTM_SWEVGR_CC1G_Pos)
#define ADTM_SWEVGR_CC1G                        ADTM_SWEVGR_CC1G_Msk
#define ADTM_SWEVGR_CC2G_Pos                    2U
#define ADTM_SWEVGR_CC2G_Msk                    (0x1U << ADTM_SWEVGR_CC2G_Pos)
#define ADTM_SWEVGR_CC2G                        ADTM_SWEVGR_CC2G_Msk
#define ADTM_SWEVGR_CC3G_Pos                    3U
#define ADTM_SWEVGR_CC3G_Msk                    (0x1U << ADTM_SWEVGR_CC3G_Pos)
#define ADTM_SWEVGR_CC3G                        ADTM_SWEVGR_CC3G_Msk
#define ADTM_SWEVGR_CC4G_Pos                    4U
#define ADTM_SWEVGR_CC4G_Msk                    (0x1U << ADTM_SWEVGR_CC4G_Pos)
#define ADTM_SWEVGR_CC4G                        ADTM_SWEVGR_CC4G_Msk
#define ADTM_SWEVGR_COMG_Pos                    5U
#define ADTM_SWEVGR_COMG_Msk                    (0x1U << ADTM_SWEVGR_COMG_Pos)
#define ADTM_SWEVGR_COMG                        ADTM_SWEVGR_COMG_Msk
#define ADTM_SWEVGR_TG_Pos                      6U
#define ADTM_SWEVGR_TG_Msk                      (0x1U << ADTM_SWEVGR_TG_Pos)
#define ADTM_SWEVGR_TG                          ADTM_SWEVGR_TG_Msk
#define ADTM_SWEVGR_BG_Pos                      7U
#define ADTM_SWEVGR_BG_Msk                      (0x1U << ADTM_SWEVGR_BG_Pos)
#define ADTM_SWEVGR_BG                          ADTM_SWEVGR_BG_Msk

/* ADTM_CHCTLR1_Input */
#define ADTM_CHCTLR1_Input_CC1S_Pos             0U
#define ADTM_CHCTLR1_Input_CC1S_Msk             (0x3U << ADTM_CHCTLR1_Input_CC1S_Pos)
#define ADTM_CHCTLR1_Input_CC1S                 ADTM_CHCTLR1_Input_CC1S_Msk
#define ADTM_CHCTLR1_Input_IC1PSC_Pos           2U
#define ADTM_CHCTLR1_Input_IC1PSC_Msk           (0x3U << ADTM_CHCTLR1_Input_IC1PSC_Pos)
#define ADTM_CHCTLR1_Input_IC1PSC               ADTM_CHCTLR1_Input_IC1PSC_Msk
#define ADTM_CHCTLR1_Input_IC1F_Pos             4U
#define ADTM_CHCTLR1_Input_IC1F_Msk             (0xFU << ADTM_CHCTLR1_Input_IC1F_Pos)
#define ADTM_CHCTLR1_Input_IC1F                 ADTM_CHCTLR1_Input_IC1F_Msk
#define ADTM_CHCTLR1_Input_CC2S_Pos             8U
#define ADTM_CHCTLR1_Input_CC2S_Msk             (0x3U << ADTM_CHCTLR1_Input_CC2S_Pos)
#define ADTM_CHCTLR1_Input_CC2S                 ADTM_CHCTLR1_Input_CC2S_Msk
#define ADTM_CHCTLR1_Input_IC2PCS_Pos           10U
#define ADTM_CHCTLR1_Input_IC2PCS_Msk           (0x3U << ADTM_CHCTLR1_Input_IC2PCS_Pos)
#define ADTM_CHCTLR1_Input_IC2PCS               ADTM_CHCTLR1_Input_IC2PCS_Msk
#define ADTM_CHCTLR1_Input_IC2F_Pos             12U
#define ADTM_CHCTLR1_Input_IC2F_Msk             (0xFU << ADTM_CHCTLR1_Input_IC2F_Pos)
#define ADTM_CHCTLR1_Input_IC2F                 ADTM_CHCTLR1_Input_IC2F_Msk

/* ADTM_CHCTLR1_Output */
#define ADTM_CHCTLR1_Output_CC1S_Pos            0U
#define ADTM_CHCTLR1_Output_CC1S_Msk            (0x3U << ADTM_CHCTLR1_Output_CC1S_Pos)
#define ADTM_CHCTLR1_Output_CC1S                ADTM_CHCTLR1_Output_CC1S_Msk
#define ADTM_CHCTLR1_Output_OC1FE_Pos           2U
#define ADTM_CHCTLR1_Output_OC1FE_Msk           (0x1U << ADTM_CHCTLR1_Output_OC1FE_Pos)
#define ADTM_CHCTLR1_Output_OC1FE               ADTM_CHCTLR1_Output_OC1FE_Msk
#define ADTM_CHCTLR1_Output_OC1PE_Pos           3U
#define ADTM_CHCTLR1_Output_OC1PE_Msk           (0x1U << ADTM_CHCTLR1_Output_OC1PE_Pos)
#define ADTM_CHCTLR1_Output_OC1PE               ADTM_CHCTLR1_Output_OC1PE_Msk
#define ADTM_CHCTLR1_Output_OC1M_Pos            4U
#define ADTM_CHCTLR1_Output_OC1M_Msk            (0x7U << ADTM_CHCTLR1_Output_OC1M_Pos)
#define ADTM_CHCTLR1_Output_OC1M                ADTM_CHCTLR1_Output_OC1M_Msk
#define ADTM_CHCTLR1_Output_OC1CE_Pos           7U
#define ADTM_CHCTLR1_Output_OC1CE_Msk           (0x1U << ADTM_CHCTLR1_Output_OC1CE_Pos)
#define ADTM_CHCTLR1_Output_OC1CE               ADTM_CHCTLR1_Output_OC1CE_Msk
#define ADTM_CHCTLR1_Output_CC2S_Pos            8U
#define ADTM_CHCTLR1_Output_CC2S_Msk            (0x3U << ADTM_CHCTLR1_Output_CC2S_Pos)
#define ADTM_CHCTLR1_Output_CC2S                ADTM_CHCTLR1_Output_CC2S_Msk
#define ADTM_CHCTLR1_Output_OC2FE_Pos           10U
#define ADTM_CHCTLR1_Output_OC2FE_Msk           (0x1U << ADTM_CHCTLR1_Output_OC2FE_Pos)
#define ADTM_CHCTLR1_Output_OC2FE               ADTM_CHCTLR1_Output_OC2FE_Msk
#define ADTM_CHCTLR1_Output_OC2PE_Pos           11U
#define ADTM_CHCTLR1_Output_OC2PE_Msk           (0x1U << ADTM_CHCTLR1_Output_OC2PE_Pos)
#define ADTM_CHCTLR1_Output_OC2PE               ADTM_CHCTLR1_Output_OC2PE_Msk
#define ADTM_CHCTLR1_Output_OC2M_Pos            12U
#define ADTM_CHCTLR1_Output_OC2M_Msk            (0x7U << ADTM_CHCTLR1_Output_OC2M_Pos)
#define ADTM_CHCTLR1_Output_OC2M                ADTM_CHCTLR1_Output_OC2M_Msk
#define ADTM_CHCTLR1_Output_OC2CE_Pos           15U
#define ADTM_CHCTLR1_Output_OC2CE_Msk           (0x1U << ADTM_CHCTLR1_Output_OC2CE_Pos)
#define ADTM_CHCTLR1_Output_OC2CE               ADTM_CHCTLR1_Output_OC2CE_Msk

/* ADTM_CHCTLR2_Input */
#define ADTM_CHCTLR2_Input_CC3S_Pos             0U
#define ADTM_CHCTLR2_Input_CC3S_Msk             (0x3U << ADTM_CHCTLR2_Input_CC3S_Pos)
#define ADTM_CHCTLR2_Input_CC3S                 ADTM_CHCTLR2_Input_CC3S_Msk
#define ADTM_CHCTLR2_Input_IC3PSC_Pos           2U
#define ADTM_CHCTLR2_Input_IC3PSC_Msk           (0x3U << ADTM_CHCTLR2_Input_IC3PSC_Pos)
#define ADTM_CHCTLR2_Input_IC3PSC               ADTM_CHCTLR2_Input_IC3PSC_Msk
#define ADTM_CHCTLR2_Input_IC3F_Pos             4U
#define ADTM_CHCTLR2_Input_IC3F_Msk             (0xFU << ADTM_CHCTLR2_Input_IC3F_Pos)
#define ADTM_CHCTLR2_Input_IC3F                 ADTM_CHCTLR2_Input_IC3F_Msk
#define ADTM_CHCTLR2_Input_CC4S_Pos             8U
#define ADTM_CHCTLR2_Input_CC4S_Msk             (0x3U << ADTM_CHCTLR2_Input_CC4S_Pos)
#define ADTM_CHCTLR2_Input_CC4S                 ADTM_CHCTLR2_Input_CC4S_Msk
#define ADTM_CHCTLR2_Input_IC4PSC_Pos           10U
#define ADTM_CHCTLR2_Input_IC4PSC_Msk           (0x3U << ADTM_CHCTLR2_Input_IC4PSC_Pos)
#define ADTM_CHCTLR2_Input_IC4PSC               ADTM_CHCTLR2_Input_IC4PSC_Msk
#define ADTM_CHCTLR2_Input_IC4F_Pos             12U
#define ADTM_CHCTLR2_Input_IC4F_Msk             (0xFU << ADTM_CHCTLR2_Input_IC4F_Pos)
#define ADTM_CHCTLR2_Input_IC4F                 ADTM_CHCTLR2_Input_IC4F_Msk

/* ADTM_CHCTLR2_Output */
#define ADTM_CHCTLR2_Output_CC3S_Pos            0U
#define ADTM_CHCTLR2_Output_CC3S_Msk            (0x3U << ADTM_CHCTLR2_Output_CC3S_Pos)
#define ADTM_CHCTLR2_Output_CC3S                ADTM_CHCTLR2_Output_CC3S_Msk
#define ADTM_CHCTLR2_Output_OC3FE_Pos           2U
#define ADTM_CHCTLR2_Output_OC3FE_Msk           (0x1U << ADTM_CHCTLR2_Output_OC3FE_Pos)
#define ADTM_CHCTLR2_Output_OC3FE               ADTM_CHCTLR2_Output_OC3FE_Msk
#define ADTM_CHCTLR2_Output_OC3PE_Pos           3U
#define ADTM_CHCTLR2_Output_OC3PE_Msk           (0x1U << ADTM_CHCTLR2_Output_OC3PE_Pos)
#define ADTM_CHCTLR2_Output_OC3PE               ADTM_CHCTLR2_Output_OC3PE_Msk
#define ADTM_CHCTLR2_Output_OC3M_Pos            4U
#define ADTM_CHCTLR2_Output_OC3M_Msk            (0x7U << ADTM_CHCTLR2_Output_OC3M_Pos)
#define ADTM_CHCTLR2_Output_OC3M                ADTM_CHCTLR2_Output_OC3M_Msk
#define ADTM_CHCTLR2_Output_OC3CE_Pos           7U
#define ADTM_CHCTLR2_Output_OC3CE_Msk           (0x1U << ADTM_CHCTLR2_Output_OC3CE_Pos)
#define ADTM_CHCTLR2_Output_OC3CE               ADTM_CHCTLR2_Output_OC3CE_Msk
#define ADTM_CHCTLR2_Output_CC4S_Pos            8U
#define ADTM_CHCTLR2_Output_CC4S_Msk            (0x3U << ADTM_CHCTLR2_Output_CC4S_Pos)
#define ADTM_CHCTLR2_Output_CC4S                ADTM_CHCTLR2_Output_CC4S_Msk
#define ADTM_CHCTLR2_Output_OC4FE_Pos           10U
#define ADTM_CHCTLR2_Output_OC4FE_Msk           (0x1U << ADTM_CHCTLR2_Output_OC4FE_Pos)
#define ADTM_CHCTLR2_Output_OC4FE               ADTM_CHCTLR2_Output_OC4FE_Msk
#define ADTM_CHCTLR2_Output_OC4PE_Pos           11U
#define ADTM_CHCTLR2_Output_OC4PE_Msk           (0x1U << ADTM_CHCTLR2_Output_OC4PE_Pos)
#define ADTM_CHCTLR2_Output_OC4PE               ADTM_CHCTLR2_Output_OC4PE_Msk
#define ADTM_CHCTLR2_Output_OC4M_Pos            12U
#define ADTM_CHCTLR2_Output_OC4M_Msk            (0x7U << ADTM_CHCTLR2_Output_OC4M_Pos)
#define ADTM_CHCTLR2_Output_OC4M                ADTM_CHCTLR2_Output_OC4M_Msk
#define ADTM_CHCTLR2_Output_OC4CE_Pos           15U
#define ADTM_CHCTLR2_Output_OC4CE_Msk           (0x1U << ADTM_CHCTLR2_Output_OC4CE_Pos)
#define ADTM_CHCTLR2_Output_OC4CE               ADTM_CHCTLR2_Output_OC4CE_Msk

/* ADTM_CCER */
#define ADTM_CCER_CC1E_Pos                      0U
#define ADTM_CCER_CC1E_Msk                      (0x1U << ADTM_CCER_CC1E_Pos)
#define ADTM_CCER_CC1E                          ADTM_CCER_CC1E_Msk
#define ADTM_CCER_CC1P_Pos                      1U
#define ADTM_CCER_CC1P_Msk                      (0x1U << ADTM_CCER_CC1P_Pos)
#define ADTM_CCER_CC1P                          ADTM_CCER_CC1P_Msk
#define ADTM_CCER_CC1NE_Pos                     2U
#define ADTM_CCER_CC1NE_Msk                     (0x1U << ADTM_CCER_CC1NE_Pos)
#define ADTM_CCER_CC1NE                         ADTM_CCER_CC1NE_Msk
#define ADTM_CCER_CC1NP_Pos                     3U
#define ADTM_CCER_CC1NP_Msk                     (0x1U << ADTM_CCER_CC1NP_Pos)
#define ADTM_CCER_CC1NP                         ADTM_CCER_CC1NP_Msk
#define ADTM_CCER_CC2E_Pos                      4U
#define ADTM_CCER_CC2E_Msk                      (0x1U << ADTM_CCER_CC2E_Pos)
#define ADTM_CCER_CC2E                          ADTM_CCER_CC2E_Msk
#define ADTM_CCER_CC2P_Pos                      5U
#define ADTM_CCER_CC2P_Msk                      (0x1U << ADTM_CCER_CC2P_Pos)
#define ADTM_CCER_CC2P                          ADTM_CCER_CC2P_Msk
#define ADTM_CCER_CC2NE_Pos                     6U
#define ADTM_CCER_CC2NE_Msk                     (0x1U << ADTM_CCER_CC2NE_Pos)
#define ADTM_CCER_CC2NE                         ADTM_CCER_CC2NE_Msk
#define ADTM_CCER_CC2NP_Pos                     7U
#define ADTM_CCER_CC2NP_Msk                     (0x1U << ADTM_CCER_CC2NP_Pos)
#define ADTM_CCER_CC2NP                         ADTM_CCER_CC2NP_Msk
#define ADTM_CCER_CC3E_Pos                      8U
#define ADTM_CCER_CC3E_Msk                      (0x1U << ADTM_CCER_CC3E_Pos)
#define ADTM_CCER_CC3E                          ADTM_CCER_CC3E_Msk
#define ADTM_CCER_CC3P_Pos                      9U
#define ADTM_CCER_CC3P_Msk                      (0x1U << ADTM_CCER_CC3P_Pos)
#define ADTM_CCER_CC3P                          ADTM_CCER_CC3P_Msk
#define ADTM_CCER_CC3NE_Pos                     10U
#define ADTM_CCER_CC3NE_Msk                     (0x1U << ADTM_CCER_CC3NE_Pos)
#define ADTM_CCER_CC3NE                         ADTM_CCER_CC3NE_Msk
#define ADTM_CCER_CC3NP_Pos                     11U
#define ADTM_CCER_CC3NP_Msk                     (0x1U << ADTM_CCER_CC3NP_Pos)
#define ADTM_CCER_CC3NP                         ADTM_CCER_CC3NP_Msk
#define ADTM_CCER_CC4E_Pos                      12U
#define ADTM_CCER_CC4E_Msk                      (0x1U << ADTM_CCER_CC4E_Pos)
#define ADTM_CCER_CC4E                          ADTM_CCER_CC4E_Msk
#define ADTM_CCER_CC4P_Pos                      13U
#define ADTM_CCER_CC4P_Msk                      (0x1U << ADTM_CCER_CC4P_Pos)
#define ADTM_CCER_CC4P                          ADTM_CCER_CC4P_Msk

/* ADTM_CNT */
#define ADTM_CNT_CNT_Pos                        0U
#define ADTM_CNT_CNT_Msk                        (0xFFFFU << ADTM_CNT_CNT_Pos)
#define ADTM_CNT_CNT                            ADTM_CNT_CNT_Msk

/* ADTM_PSC */
#define ADTM_PSC_PSC_Pos                        0U
#define ADTM_PSC_PSC_Msk                        (0xFFFFU << ADTM_PSC_PSC_Pos)
#define ADTM_PSC_PSC                            ADTM_PSC_PSC_Msk

/* ADTM_ATRLR */
#define ADTM_ATRLR_ARR_Pos                      0U
#define ADTM_ATRLR_ARR_Msk                      (0xFFFFU << ADTM_ATRLR_ARR_Pos)
#define ADTM_ATRLR_ARR                          ADTM_ATRLR_ARR_Msk

/* ADTM_RPTCR */
#define ADTM_RPTCR_REP_Pos                      0U
#define ADTM_RPTCR_REP_Msk                      (0xFFU << ADTM_RPTCR_REP_Pos)
#define ADTM_RPTCR_REP                          ADTM_RPTCR_REP_Msk

/* ADTM_CHCVR */
#define ADTM_CHCVR_CCR_Pos                      0U
#define ADTM_CHCVR_CCR_Msk                      (0xFFFFU << ADTM_CHCVR_CCR_Pos)
#define ADTM_CHCVR_CCR                          ADTM_CHCVR_CCR_Msk
#define ADTM_CHCVR_LEVEL_Pos                    16U
#define ADTM_CHCVR_LEVEL_Msk                    (0x1U << ADTM_CHCVR_LEVEL_Pos)
#define ADTM_CHCVR_LEVEL                        ADTM_CHCVR_LEVEL_Msk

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
#define ADTM_DMAADR_DMAB_Pos                    0U
#define ADTM_DMAADR_DMAB_Msk                    (0xFFFFFFFFU << ADTM_DMAADR_DMAB_Pos)
#define ADTM_DMAADR_DMAB                        ADTM_DMAADR_DMAB_Msk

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
#define GPTM_CTLR1_OPM_Pos                      3U
#define GPTM_CTLR1_OPM_Msk                      (0x1U << GPTM_CTLR1_OPM_Pos)
#define GPTM_CTLR1_OPM                          GPTM_CTLR1_OPM_Msk
#define GPTM_CTLR1_DIR_Pos                      4U
#define GPTM_CTLR1_DIR_Msk                      (0x1U << GPTM_CTLR1_DIR_Pos)
#define GPTM_CTLR1_DIR                          GPTM_CTLR1_DIR_Msk
#define GPTM_CTLR1_CMS_Pos                      5U
#define GPTM_CTLR1_CMS_Msk                      (0x3U << GPTM_CTLR1_CMS_Pos)
#define GPTM_CTLR1_CMS                          GPTM_CTLR1_CMS_Msk
#define GPTM_CTLR1_ARPE_Pos                     7U
#define GPTM_CTLR1_ARPE_Msk                     (0x1U << GPTM_CTLR1_ARPE_Pos)
#define GPTM_CTLR1_ARPE                         GPTM_CTLR1_ARPE_Msk
#define GPTM_CTLR1_CKD_Pos                      8U
#define GPTM_CTLR1_CKD_Msk                      (0x3U << GPTM_CTLR1_CKD_Pos)
#define GPTM_CTLR1_CKD                          GPTM_CTLR1_CKD_Msk
#define GPTM_CTLR1_TMR_CAP_OV_EN_Pos            14U
#define GPTM_CTLR1_TMR_CAP_OV_EN_Msk            (0x1U << GPTM_CTLR1_TMR_CAP_OV_EN_Pos)
#define GPTM_CTLR1_TMR_CAP_OV_EN                GPTM_CTLR1_TMR_CAP_OV_EN_Msk
#define GPTM_CTLR1_TMR_CAP_LVL_EN_Pos           15U
#define GPTM_CTLR1_TMR_CAP_LVL_EN_Msk           (0x1U << GPTM_CTLR1_TMR_CAP_LVL_EN_Pos)
#define GPTM_CTLR1_TMR_CAP_LVL_EN               GPTM_CTLR1_TMR_CAP_LVL_EN_Msk

/* GPTM_CTLR2 */
#define GPTM_CTLR2_CCDS_Pos                     3U
#define GPTM_CTLR2_CCDS_Msk                     (0x1U << GPTM_CTLR2_CCDS_Pos)
#define GPTM_CTLR2_CCDS                         GPTM_CTLR2_CCDS_Msk
#define GPTM_CTLR2_MMS_Pos                      4U
#define GPTM_CTLR2_MMS_Msk                      (0x7U << GPTM_CTLR2_MMS_Pos)
#define GPTM_CTLR2_MMS                          GPTM_CTLR2_MMS_Msk
#define GPTM_CTLR2_TI1S_Pos                     7U
#define GPTM_CTLR2_TI1S_Msk                     (0x1U << GPTM_CTLR2_TI1S_Pos)
#define GPTM_CTLR2_TI1S                         GPTM_CTLR2_TI1S_Msk

/* GPTM_SMCFGR */
#define GPTM_SMCFGR_SMS_Pos                     0U
#define GPTM_SMCFGR_SMS_Msk                     (0x7U << GPTM_SMCFGR_SMS_Pos)
#define GPTM_SMCFGR_SMS                         GPTM_SMCFGR_SMS_Msk
#define GPTM_SMCFGR_TS_Pos                      4U
#define GPTM_SMCFGR_TS_Msk                      (0x7U << GPTM_SMCFGR_TS_Pos)
#define GPTM_SMCFGR_TS                          GPTM_SMCFGR_TS_Msk
#define GPTM_SMCFGR_MSM_Pos                     7U
#define GPTM_SMCFGR_MSM_Msk                     (0x1U << GPTM_SMCFGR_MSM_Pos)
#define GPTM_SMCFGR_MSM                         GPTM_SMCFGR_MSM_Msk
#define GPTM_SMCFGR_ETF_Pos                     8U
#define GPTM_SMCFGR_ETF_Msk                     (0xFU << GPTM_SMCFGR_ETF_Pos)
#define GPTM_SMCFGR_ETF                         GPTM_SMCFGR_ETF_Msk
#define GPTM_SMCFGR_ETPS_Pos                    12U
#define GPTM_SMCFGR_ETPS_Msk                    (0x3U << GPTM_SMCFGR_ETPS_Pos)
#define GPTM_SMCFGR_ETPS                        GPTM_SMCFGR_ETPS_Msk
#define GPTM_SMCFGR_ECE_Pos                     14U
#define GPTM_SMCFGR_ECE_Msk                     (0x1U << GPTM_SMCFGR_ECE_Pos)
#define GPTM_SMCFGR_ECE                         GPTM_SMCFGR_ECE_Msk
#define GPTM_SMCFGR_ETP_Pos                     15U
#define GPTM_SMCFGR_ETP_Msk                     (0x1U << GPTM_SMCFGR_ETP_Pos)
#define GPTM_SMCFGR_ETP                         GPTM_SMCFGR_ETP_Msk

/* GPTM_DMAINTENR */
#define GPTM_DMAINTENR_UIE_Pos                  0U
#define GPTM_DMAINTENR_UIE_Msk                  (0x1U << GPTM_DMAINTENR_UIE_Pos)
#define GPTM_DMAINTENR_UIE                      GPTM_DMAINTENR_UIE_Msk
#define GPTM_DMAINTENR_CC1IE_Pos                1U
#define GPTM_DMAINTENR_CC1IE_Msk                (0x1U << GPTM_DMAINTENR_CC1IE_Pos)
#define GPTM_DMAINTENR_CC1IE                    GPTM_DMAINTENR_CC1IE_Msk
#define GPTM_DMAINTENR_CC2IE_Pos                2U
#define GPTM_DMAINTENR_CC2IE_Msk                (0x1U << GPTM_DMAINTENR_CC2IE_Pos)
#define GPTM_DMAINTENR_CC2IE                    GPTM_DMAINTENR_CC2IE_Msk
#define GPTM_DMAINTENR_CC3IE_Pos                3U
#define GPTM_DMAINTENR_CC3IE_Msk                (0x1U << GPTM_DMAINTENR_CC3IE_Pos)
#define GPTM_DMAINTENR_CC3IE                    GPTM_DMAINTENR_CC3IE_Msk
#define GPTM_DMAINTENR_CC4IE_Pos                4U
#define GPTM_DMAINTENR_CC4IE_Msk                (0x1U << GPTM_DMAINTENR_CC4IE_Pos)
#define GPTM_DMAINTENR_CC4IE                    GPTM_DMAINTENR_CC4IE_Msk
#define GPTM_DMAINTENR_TIE_Pos                  6U
#define GPTM_DMAINTENR_TIE_Msk                  (0x1U << GPTM_DMAINTENR_TIE_Pos)
#define GPTM_DMAINTENR_TIE                      GPTM_DMAINTENR_TIE_Msk
#define GPTM_DMAINTENR_UDE_Pos                  8U
#define GPTM_DMAINTENR_UDE_Msk                  (0x1U << GPTM_DMAINTENR_UDE_Pos)
#define GPTM_DMAINTENR_UDE                      GPTM_DMAINTENR_UDE_Msk
#define GPTM_DMAINTENR_CC1DE_Pos                9U
#define GPTM_DMAINTENR_CC1DE_Msk                (0x1U << GPTM_DMAINTENR_CC1DE_Pos)
#define GPTM_DMAINTENR_CC1DE                    GPTM_DMAINTENR_CC1DE_Msk
#define GPTM_DMAINTENR_CC2DE_Pos                10U
#define GPTM_DMAINTENR_CC2DE_Msk                (0x1U << GPTM_DMAINTENR_CC2DE_Pos)
#define GPTM_DMAINTENR_CC2DE                    GPTM_DMAINTENR_CC2DE_Msk
#define GPTM_DMAINTENR_CC3DE_Pos                11U
#define GPTM_DMAINTENR_CC3DE_Msk                (0x1U << GPTM_DMAINTENR_CC3DE_Pos)
#define GPTM_DMAINTENR_CC3DE                    GPTM_DMAINTENR_CC3DE_Msk
#define GPTM_DMAINTENR_CC4DE_Pos                12U
#define GPTM_DMAINTENR_CC4DE_Msk                (0x1U << GPTM_DMAINTENR_CC4DE_Pos)
#define GPTM_DMAINTENR_CC4DE                    GPTM_DMAINTENR_CC4DE_Msk
#define GPTM_DMAINTENR_TDE_Pos                  14U
#define GPTM_DMAINTENR_TDE_Msk                  (0x1U << GPTM_DMAINTENR_TDE_Pos)
#define GPTM_DMAINTENR_TDE                      GPTM_DMAINTENR_TDE_Msk

/* GPTM_INTFR */
#define GPTM_INTFR_UIF_Pos                      0U
#define GPTM_INTFR_UIF_Msk                      (0x1U << GPTM_INTFR_UIF_Pos)
#define GPTM_INTFR_UIF                          GPTM_INTFR_UIF_Msk
#define GPTM_INTFR_CC1IF_Pos                    1U
#define GPTM_INTFR_CC1IF_Msk                    (0x1U << GPTM_INTFR_CC1IF_Pos)
#define GPTM_INTFR_CC1IF                        GPTM_INTFR_CC1IF_Msk
#define GPTM_INTFR_CC2IF_Pos                    2U
#define GPTM_INTFR_CC2IF_Msk                    (0x1U << GPTM_INTFR_CC2IF_Pos)
#define GPTM_INTFR_CC2IF                        GPTM_INTFR_CC2IF_Msk
#define GPTM_INTFR_CC3IF_Pos                    3U
#define GPTM_INTFR_CC3IF_Msk                    (0x1U << GPTM_INTFR_CC3IF_Pos)
#define GPTM_INTFR_CC3IF                        GPTM_INTFR_CC3IF_Msk
#define GPTM_INTFR_CC4IF_Pos                    4U
#define GPTM_INTFR_CC4IF_Msk                    (0x1U << GPTM_INTFR_CC4IF_Pos)
#define GPTM_INTFR_CC4IF                        GPTM_INTFR_CC4IF_Msk
#define GPTM_INTFR_TIF_Pos                      6U
#define GPTM_INTFR_TIF_Msk                      (0x1U << GPTM_INTFR_TIF_Pos)
#define GPTM_INTFR_TIF                          GPTM_INTFR_TIF_Msk
#define GPTM_INTFR_CC1OF_Pos                    9U
#define GPTM_INTFR_CC1OF_Msk                    (0x1U << GPTM_INTFR_CC1OF_Pos)
#define GPTM_INTFR_CC1OF                        GPTM_INTFR_CC1OF_Msk
#define GPTM_INTFR_CC2OF_Pos                    10U
#define GPTM_INTFR_CC2OF_Msk                    (0x1U << GPTM_INTFR_CC2OF_Pos)
#define GPTM_INTFR_CC2OF                        GPTM_INTFR_CC2OF_Msk
#define GPTM_INTFR_CC3OF_Pos                    11U
#define GPTM_INTFR_CC3OF_Msk                    (0x1U << GPTM_INTFR_CC3OF_Pos)
#define GPTM_INTFR_CC3OF                        GPTM_INTFR_CC3OF_Msk
#define GPTM_INTFR_CC4OF_Pos                    12U
#define GPTM_INTFR_CC4OF_Msk                    (0x1U << GPTM_INTFR_CC4OF_Pos)
#define GPTM_INTFR_CC4OF                        GPTM_INTFR_CC4OF_Msk

/* GPTM_SWEVGR */
#define GPTM_SWEVGR_UG_Pos                      0U
#define GPTM_SWEVGR_UG_Msk                      (0x1U << GPTM_SWEVGR_UG_Pos)
#define GPTM_SWEVGR_UG                          GPTM_SWEVGR_UG_Msk
#define GPTM_SWEVGR_CC1G_Pos                    1U
#define GPTM_SWEVGR_CC1G_Msk                    (0x1U << GPTM_SWEVGR_CC1G_Pos)
#define GPTM_SWEVGR_CC1G                        GPTM_SWEVGR_CC1G_Msk
#define GPTM_SWEVGR_CC2G_Pos                    2U
#define GPTM_SWEVGR_CC2G_Msk                    (0x1U << GPTM_SWEVGR_CC2G_Pos)
#define GPTM_SWEVGR_CC2G                        GPTM_SWEVGR_CC2G_Msk
#define GPTM_SWEVGR_CC3G_Pos                    3U
#define GPTM_SWEVGR_CC3G_Msk                    (0x1U << GPTM_SWEVGR_CC3G_Pos)
#define GPTM_SWEVGR_CC3G                        GPTM_SWEVGR_CC3G_Msk
#define GPTM_SWEVGR_CC4G_Pos                    4U
#define GPTM_SWEVGR_CC4G_Msk                    (0x1U << GPTM_SWEVGR_CC4G_Pos)
#define GPTM_SWEVGR_CC4G                        GPTM_SWEVGR_CC4G_Msk
#define GPTM_SWEVGR_TG_Pos                      6U
#define GPTM_SWEVGR_TG_Msk                      (0x1U << GPTM_SWEVGR_TG_Pos)
#define GPTM_SWEVGR_TG                          GPTM_SWEVGR_TG_Msk

/* GPTM_CHCTLR1_Input */
#define GPTM_CHCTLR1_Input_CC1S_Pos             0U
#define GPTM_CHCTLR1_Input_CC1S_Msk             (0x3U << GPTM_CHCTLR1_Input_CC1S_Pos)
#define GPTM_CHCTLR1_Input_CC1S                 GPTM_CHCTLR1_Input_CC1S_Msk
#define GPTM_CHCTLR1_Input_IC1PSC_Pos           2U
#define GPTM_CHCTLR1_Input_IC1PSC_Msk           (0x3U << GPTM_CHCTLR1_Input_IC1PSC_Pos)
#define GPTM_CHCTLR1_Input_IC1PSC               GPTM_CHCTLR1_Input_IC1PSC_Msk
#define GPTM_CHCTLR1_Input_IC1F_Pos             4U
#define GPTM_CHCTLR1_Input_IC1F_Msk             (0xFU << GPTM_CHCTLR1_Input_IC1F_Pos)
#define GPTM_CHCTLR1_Input_IC1F                 GPTM_CHCTLR1_Input_IC1F_Msk
#define GPTM_CHCTLR1_Input_CC2S_Pos             8U
#define GPTM_CHCTLR1_Input_CC2S_Msk             (0x3U << GPTM_CHCTLR1_Input_CC2S_Pos)
#define GPTM_CHCTLR1_Input_CC2S                 GPTM_CHCTLR1_Input_CC2S_Msk
#define GPTM_CHCTLR1_Input_IC2PSC_Pos           10U
#define GPTM_CHCTLR1_Input_IC2PSC_Msk           (0x3U << GPTM_CHCTLR1_Input_IC2PSC_Pos)
#define GPTM_CHCTLR1_Input_IC2PSC               GPTM_CHCTLR1_Input_IC2PSC_Msk
#define GPTM_CHCTLR1_Input_IC2F_Pos             12U
#define GPTM_CHCTLR1_Input_IC2F_Msk             (0xFU << GPTM_CHCTLR1_Input_IC2F_Pos)
#define GPTM_CHCTLR1_Input_IC2F                 GPTM_CHCTLR1_Input_IC2F_Msk

/* GPTM_CHCTLR1_Output */
#define GPTM_CHCTLR1_Output_CC1S_Pos            0U
#define GPTM_CHCTLR1_Output_CC1S_Msk            (0x3U << GPTM_CHCTLR1_Output_CC1S_Pos)
#define GPTM_CHCTLR1_Output_CC1S                GPTM_CHCTLR1_Output_CC1S_Msk
#define GPTM_CHCTLR1_Output_OC1FE_Pos           2U
#define GPTM_CHCTLR1_Output_OC1FE_Msk           (0x1U << GPTM_CHCTLR1_Output_OC1FE_Pos)
#define GPTM_CHCTLR1_Output_OC1FE               GPTM_CHCTLR1_Output_OC1FE_Msk
#define GPTM_CHCTLR1_Output_OC1PE_Pos           3U
#define GPTM_CHCTLR1_Output_OC1PE_Msk           (0x1U << GPTM_CHCTLR1_Output_OC1PE_Pos)
#define GPTM_CHCTLR1_Output_OC1PE               GPTM_CHCTLR1_Output_OC1PE_Msk
#define GPTM_CHCTLR1_Output_OC1M_Pos            4U
#define GPTM_CHCTLR1_Output_OC1M_Msk            (0x7U << GPTM_CHCTLR1_Output_OC1M_Pos)
#define GPTM_CHCTLR1_Output_OC1M                GPTM_CHCTLR1_Output_OC1M_Msk
#define GPTM_CHCTLR1_Output_OC1CE_Pos           7U
#define GPTM_CHCTLR1_Output_OC1CE_Msk           (0x1U << GPTM_CHCTLR1_Output_OC1CE_Pos)
#define GPTM_CHCTLR1_Output_OC1CE               GPTM_CHCTLR1_Output_OC1CE_Msk
#define GPTM_CHCTLR1_Output_CC2S_Pos            8U
#define GPTM_CHCTLR1_Output_CC2S_Msk            (0x3U << GPTM_CHCTLR1_Output_CC2S_Pos)
#define GPTM_CHCTLR1_Output_CC2S                GPTM_CHCTLR1_Output_CC2S_Msk
#define GPTM_CHCTLR1_Output_OC2FE_Pos           10U
#define GPTM_CHCTLR1_Output_OC2FE_Msk           (0x1U << GPTM_CHCTLR1_Output_OC2FE_Pos)
#define GPTM_CHCTLR1_Output_OC2FE               GPTM_CHCTLR1_Output_OC2FE_Msk
#define GPTM_CHCTLR1_Output_OC2PE_Pos           11U
#define GPTM_CHCTLR1_Output_OC2PE_Msk           (0x1U << GPTM_CHCTLR1_Output_OC2PE_Pos)
#define GPTM_CHCTLR1_Output_OC2PE               GPTM_CHCTLR1_Output_OC2PE_Msk
#define GPTM_CHCTLR1_Output_OC2M_Pos            12U
#define GPTM_CHCTLR1_Output_OC2M_Msk            (0x7U << GPTM_CHCTLR1_Output_OC2M_Pos)
#define GPTM_CHCTLR1_Output_OC2M                GPTM_CHCTLR1_Output_OC2M_Msk
#define GPTM_CHCTLR1_Output_OC2CE_Pos           15U
#define GPTM_CHCTLR1_Output_OC2CE_Msk           (0x1U << GPTM_CHCTLR1_Output_OC2CE_Pos)
#define GPTM_CHCTLR1_Output_OC2CE               GPTM_CHCTLR1_Output_OC2CE_Msk

/* GPTM_CHCTLR2_Input */
#define GPTM_CHCTLR2_Input_CC3S_Pos             0U
#define GPTM_CHCTLR2_Input_CC3S_Msk             (0x3U << GPTM_CHCTLR2_Input_CC3S_Pos)
#define GPTM_CHCTLR2_Input_CC3S                 GPTM_CHCTLR2_Input_CC3S_Msk
#define GPTM_CHCTLR2_Input_IC3PSC_Pos           2U
#define GPTM_CHCTLR2_Input_IC3PSC_Msk           (0x3U << GPTM_CHCTLR2_Input_IC3PSC_Pos)
#define GPTM_CHCTLR2_Input_IC3PSC               GPTM_CHCTLR2_Input_IC3PSC_Msk
#define GPTM_CHCTLR2_Input_IC3F_Pos             4U
#define GPTM_CHCTLR2_Input_IC3F_Msk             (0xFU << GPTM_CHCTLR2_Input_IC3F_Pos)
#define GPTM_CHCTLR2_Input_IC3F                 GPTM_CHCTLR2_Input_IC3F_Msk
#define GPTM_CHCTLR2_Input_CC4S_Pos             8U
#define GPTM_CHCTLR2_Input_CC4S_Msk             (0x3U << GPTM_CHCTLR2_Input_CC4S_Pos)
#define GPTM_CHCTLR2_Input_CC4S                 GPTM_CHCTLR2_Input_CC4S_Msk
#define GPTM_CHCTLR2_Input_IC4PSC_Pos           10U
#define GPTM_CHCTLR2_Input_IC4PSC_Msk           (0x3U << GPTM_CHCTLR2_Input_IC4PSC_Pos)
#define GPTM_CHCTLR2_Input_IC4PSC               GPTM_CHCTLR2_Input_IC4PSC_Msk
#define GPTM_CHCTLR2_Input_IC4F_Pos             12U
#define GPTM_CHCTLR2_Input_IC4F_Msk             (0xFU << GPTM_CHCTLR2_Input_IC4F_Pos)
#define GPTM_CHCTLR2_Input_IC4F                 GPTM_CHCTLR2_Input_IC4F_Msk

/* GPTM_CHCTLR2_Output */
#define GPTM_CHCTLR2_Output_CC3S_Pos            0U
#define GPTM_CHCTLR2_Output_CC3S_Msk            (0x3U << GPTM_CHCTLR2_Output_CC3S_Pos)
#define GPTM_CHCTLR2_Output_CC3S                GPTM_CHCTLR2_Output_CC3S_Msk
#define GPTM_CHCTLR2_Output_OC3FE_Pos           2U
#define GPTM_CHCTLR2_Output_OC3FE_Msk           (0x1U << GPTM_CHCTLR2_Output_OC3FE_Pos)
#define GPTM_CHCTLR2_Output_OC3FE               GPTM_CHCTLR2_Output_OC3FE_Msk
#define GPTM_CHCTLR2_Output_OC3PE_Pos           3U
#define GPTM_CHCTLR2_Output_OC3PE_Msk           (0x1U << GPTM_CHCTLR2_Output_OC3PE_Pos)
#define GPTM_CHCTLR2_Output_OC3PE               GPTM_CHCTLR2_Output_OC3PE_Msk
#define GPTM_CHCTLR2_Output_OC3M_Pos            4U
#define GPTM_CHCTLR2_Output_OC3M_Msk            (0x7U << GPTM_CHCTLR2_Output_OC3M_Pos)
#define GPTM_CHCTLR2_Output_OC3M                GPTM_CHCTLR2_Output_OC3M_Msk
#define GPTM_CHCTLR2_Output_OC3CE_Pos           7U
#define GPTM_CHCTLR2_Output_OC3CE_Msk           (0x1U << GPTM_CHCTLR2_Output_OC3CE_Pos)
#define GPTM_CHCTLR2_Output_OC3CE               GPTM_CHCTLR2_Output_OC3CE_Msk
#define GPTM_CHCTLR2_Output_CC4S_Pos            8U
#define GPTM_CHCTLR2_Output_CC4S_Msk            (0x3U << GPTM_CHCTLR2_Output_CC4S_Pos)
#define GPTM_CHCTLR2_Output_CC4S                GPTM_CHCTLR2_Output_CC4S_Msk
#define GPTM_CHCTLR2_Output_OC4FE_Pos           10U
#define GPTM_CHCTLR2_Output_OC4FE_Msk           (0x1U << GPTM_CHCTLR2_Output_OC4FE_Pos)
#define GPTM_CHCTLR2_Output_OC4FE               GPTM_CHCTLR2_Output_OC4FE_Msk
#define GPTM_CHCTLR2_Output_OC4PE_Pos           11U
#define GPTM_CHCTLR2_Output_OC4PE_Msk           (0x1U << GPTM_CHCTLR2_Output_OC4PE_Pos)
#define GPTM_CHCTLR2_Output_OC4PE               GPTM_CHCTLR2_Output_OC4PE_Msk
#define GPTM_CHCTLR2_Output_OC4M_Pos            12U
#define GPTM_CHCTLR2_Output_OC4M_Msk            (0x7U << GPTM_CHCTLR2_Output_OC4M_Pos)
#define GPTM_CHCTLR2_Output_OC4M                GPTM_CHCTLR2_Output_OC4M_Msk
#define GPTM_CHCTLR2_Output_OC4CE_Pos           15U
#define GPTM_CHCTLR2_Output_OC4CE_Msk           (0x1U << GPTM_CHCTLR2_Output_OC4CE_Pos)
#define GPTM_CHCTLR2_Output_OC4CE               GPTM_CHCTLR2_Output_OC4CE_Msk

/* GPTM_CCER */
#define GPTM_CCER_CC1E_Pos                      0U
#define GPTM_CCER_CC1E_Msk                      (0x1U << GPTM_CCER_CC1E_Pos)
#define GPTM_CCER_CC1E                          GPTM_CCER_CC1E_Msk
#define GPTM_CCER_CC1P_Pos                      1U
#define GPTM_CCER_CC1P_Msk                      (0x1U << GPTM_CCER_CC1P_Pos)
#define GPTM_CCER_CC1P                          GPTM_CCER_CC1P_Msk
#define GPTM_CCER_CC2E_Pos                      4U
#define GPTM_CCER_CC2E_Msk                      (0x1U << GPTM_CCER_CC2E_Pos)
#define GPTM_CCER_CC2E                          GPTM_CCER_CC2E_Msk
#define GPTM_CCER_CC2P_Pos                      5U
#define GPTM_CCER_CC2P_Msk                      (0x1U << GPTM_CCER_CC2P_Pos)
#define GPTM_CCER_CC2P                          GPTM_CCER_CC2P_Msk
#define GPTM_CCER_CC3E_Pos                      8U
#define GPTM_CCER_CC3E_Msk                      (0x1U << GPTM_CCER_CC3E_Pos)
#define GPTM_CCER_CC3E                          GPTM_CCER_CC3E_Msk
#define GPTM_CCER_CC3P_Pos                      9U
#define GPTM_CCER_CC3P_Msk                      (0x1U << GPTM_CCER_CC3P_Pos)
#define GPTM_CCER_CC3P                          GPTM_CCER_CC3P_Msk
#define GPTM_CCER_CC4E_Pos                      12U
#define GPTM_CCER_CC4E_Msk                      (0x1U << GPTM_CCER_CC4E_Pos)
#define GPTM_CCER_CC4E                          GPTM_CCER_CC4E_Msk
#define GPTM_CCER_CC4P_Pos                      13U
#define GPTM_CCER_CC4P_Msk                      (0x1U << GPTM_CCER_CC4P_Pos)
#define GPTM_CCER_CC4P                          GPTM_CCER_CC4P_Msk

/* GPTM_CNT */
#define GPTM_CNT_CNT_Pos                        0U
#define GPTM_CNT_CNT_Msk                        (0xFFFFU << GPTM_CNT_CNT_Pos)
#define GPTM_CNT_CNT                            GPTM_CNT_CNT_Msk

/* GPTM_PSC */
#define GPTM_PSC_PSC_Pos                        0U
#define GPTM_PSC_PSC_Msk                        (0xFFFFU << GPTM_PSC_PSC_Pos)
#define GPTM_PSC_PSC                            GPTM_PSC_PSC_Msk

/* GPTM_ATRLR */
#define GPTM_ATRLR_ARR_Pos                      0U
#define GPTM_ATRLR_ARR_Msk                      (0xFFFFU << GPTM_ATRLR_ARR_Pos)
#define GPTM_ATRLR_ARR                          GPTM_ATRLR_ARR_Msk

/* GPTM_CHCVR */
#define GPTM_CHCVR_CCR_Pos                      0U
#define GPTM_CHCVR_CCR_Msk                      (0xFFFFU << GPTM_CHCVR_CCR_Pos)
#define GPTM_CHCVR_CCR                          GPTM_CHCVR_CCR_Msk
#define GPTM_CHCVR_LEVEL_Pos                    16U
#define GPTM_CHCVR_LEVEL_Msk                    (0x1U << GPTM_CHCVR_LEVEL_Pos)
#define GPTM_CHCVR_LEVEL                        GPTM_CHCVR_LEVEL_Msk

/* GPTM_DMACFGR */
#define GPTM_DMACFGR_DBA_Pos                    0U
#define GPTM_DMACFGR_DBA_Msk                    (0x1FU << GPTM_DMACFGR_DBA_Pos)
#define GPTM_DMACFGR_DBA                        GPTM_DMACFGR_DBA_Msk
#define GPTM_DMACFGR_DBL_Pos                    8U
#define GPTM_DMACFGR_DBL_Msk                    (0x1FU << GPTM_DMACFGR_DBL_Pos)
#define GPTM_DMACFGR_DBL                        GPTM_DMACFGR_DBL_Msk

/* GPTM_DMAADR */
#define GPTM_DMAADR_DMAB_Pos                    0U
#define GPTM_DMAADR_DMAB_Msk                    (0xFFFFFFFFU << GPTM_DMAADR_DMAB_Pos)
#define GPTM_DMAADR_DMAB                        GPTM_DMAADR_DMAB_Msk

/* GPTM32_CTLR1 */
#define GPTM32_CTLR1_CEN_Pos                    0U
#define GPTM32_CTLR1_CEN_Msk                    (0x1U << GPTM32_CTLR1_CEN_Pos)
#define GPTM32_CTLR1_CEN                        GPTM32_CTLR1_CEN_Msk
#define GPTM32_CTLR1_UDIS_Pos                   1U
#define GPTM32_CTLR1_UDIS_Msk                   (0x1U << GPTM32_CTLR1_UDIS_Pos)
#define GPTM32_CTLR1_UDIS                       GPTM32_CTLR1_UDIS_Msk
#define GPTM32_CTLR1_URS_Pos                    2U
#define GPTM32_CTLR1_URS_Msk                    (0x1U << GPTM32_CTLR1_URS_Pos)
#define GPTM32_CTLR1_URS                        GPTM32_CTLR1_URS_Msk
#define GPTM32_CTLR1_OPM_Pos                    3U
#define GPTM32_CTLR1_OPM_Msk                    (0x1U << GPTM32_CTLR1_OPM_Pos)
#define GPTM32_CTLR1_OPM                        GPTM32_CTLR1_OPM_Msk
#define GPTM32_CTLR1_DIR_Pos                    4U
#define GPTM32_CTLR1_DIR_Msk                    (0x1U << GPTM32_CTLR1_DIR_Pos)
#define GPTM32_CTLR1_DIR                        GPTM32_CTLR1_DIR_Msk
#define GPTM32_CTLR1_CMS_Pos                    5U
#define GPTM32_CTLR1_CMS_Msk                    (0x3U << GPTM32_CTLR1_CMS_Pos)
#define GPTM32_CTLR1_CMS                        GPTM32_CTLR1_CMS_Msk
#define GPTM32_CTLR1_ARPE_Pos                   7U
#define GPTM32_CTLR1_ARPE_Msk                   (0x1U << GPTM32_CTLR1_ARPE_Pos)
#define GPTM32_CTLR1_ARPE                       GPTM32_CTLR1_ARPE_Msk
#define GPTM32_CTLR1_CKD_Pos                    8U
#define GPTM32_CTLR1_CKD_Msk                    (0x3U << GPTM32_CTLR1_CKD_Pos)
#define GPTM32_CTLR1_CKD                        GPTM32_CTLR1_CKD_Msk
#define GPTM32_CTLR1_TMR_CAP_OV_EN_Pos          14U
#define GPTM32_CTLR1_TMR_CAP_OV_EN_Msk          (0x1U << GPTM32_CTLR1_TMR_CAP_OV_EN_Pos)
#define GPTM32_CTLR1_TMR_CAP_OV_EN              GPTM32_CTLR1_TMR_CAP_OV_EN_Msk
#define GPTM32_CTLR1_TMR_CAP_LVL_EN_Pos         15U
#define GPTM32_CTLR1_TMR_CAP_LVL_EN_Msk         (0x1U << GPTM32_CTLR1_TMR_CAP_LVL_EN_Pos)
#define GPTM32_CTLR1_TMR_CAP_LVL_EN             GPTM32_CTLR1_TMR_CAP_LVL_EN_Msk

/* GPTM32_CTLR2 */
#define GPTM32_CTLR2_CCDS_Pos                   3U
#define GPTM32_CTLR2_CCDS_Msk                   (0x1U << GPTM32_CTLR2_CCDS_Pos)
#define GPTM32_CTLR2_CCDS                       GPTM32_CTLR2_CCDS_Msk
#define GPTM32_CTLR2_MMS_Pos                    4U
#define GPTM32_CTLR2_MMS_Msk                    (0x7U << GPTM32_CTLR2_MMS_Pos)
#define GPTM32_CTLR2_MMS                        GPTM32_CTLR2_MMS_Msk
#define GPTM32_CTLR2_TI1S_Pos                   7U
#define GPTM32_CTLR2_TI1S_Msk                   (0x1U << GPTM32_CTLR2_TI1S_Pos)
#define GPTM32_CTLR2_TI1S                       GPTM32_CTLR2_TI1S_Msk

/* GPTM32_SMCFGR */
#define GPTM32_SMCFGR_SMS_Pos                   0U
#define GPTM32_SMCFGR_SMS_Msk                   (0x7U << GPTM32_SMCFGR_SMS_Pos)
#define GPTM32_SMCFGR_SMS                       GPTM32_SMCFGR_SMS_Msk
#define GPTM32_SMCFGR_TS_Pos                    4U
#define GPTM32_SMCFGR_TS_Msk                    (0x7U << GPTM32_SMCFGR_TS_Pos)
#define GPTM32_SMCFGR_TS                        GPTM32_SMCFGR_TS_Msk
#define GPTM32_SMCFGR_MSM_Pos                   7U
#define GPTM32_SMCFGR_MSM_Msk                   (0x1U << GPTM32_SMCFGR_MSM_Pos)
#define GPTM32_SMCFGR_MSM                       GPTM32_SMCFGR_MSM_Msk
#define GPTM32_SMCFGR_ETF_Pos                   8U
#define GPTM32_SMCFGR_ETF_Msk                   (0xFU << GPTM32_SMCFGR_ETF_Pos)
#define GPTM32_SMCFGR_ETF                       GPTM32_SMCFGR_ETF_Msk
#define GPTM32_SMCFGR_ETPS_Pos                  12U
#define GPTM32_SMCFGR_ETPS_Msk                  (0x3U << GPTM32_SMCFGR_ETPS_Pos)
#define GPTM32_SMCFGR_ETPS                      GPTM32_SMCFGR_ETPS_Msk
#define GPTM32_SMCFGR_ECE_Pos                   14U
#define GPTM32_SMCFGR_ECE_Msk                   (0x1U << GPTM32_SMCFGR_ECE_Pos)
#define GPTM32_SMCFGR_ECE                       GPTM32_SMCFGR_ECE_Msk
#define GPTM32_SMCFGR_ETP_Pos                   15U
#define GPTM32_SMCFGR_ETP_Msk                   (0x1U << GPTM32_SMCFGR_ETP_Pos)
#define GPTM32_SMCFGR_ETP                       GPTM32_SMCFGR_ETP_Msk

/* GPTM32_DMAINTENR */
#define GPTM32_DMAINTENR_UIE_Pos                0U
#define GPTM32_DMAINTENR_UIE_Msk                (0x1U << GPTM32_DMAINTENR_UIE_Pos)
#define GPTM32_DMAINTENR_UIE                    GPTM32_DMAINTENR_UIE_Msk
#define GPTM32_DMAINTENR_CC1IE_Pos              1U
#define GPTM32_DMAINTENR_CC1IE_Msk              (0x1U << GPTM32_DMAINTENR_CC1IE_Pos)
#define GPTM32_DMAINTENR_CC1IE                  GPTM32_DMAINTENR_CC1IE_Msk
#define GPTM32_DMAINTENR_CC2IE_Pos              2U
#define GPTM32_DMAINTENR_CC2IE_Msk              (0x1U << GPTM32_DMAINTENR_CC2IE_Pos)
#define GPTM32_DMAINTENR_CC2IE                  GPTM32_DMAINTENR_CC2IE_Msk
#define GPTM32_DMAINTENR_CC3IE_Pos              3U
#define GPTM32_DMAINTENR_CC3IE_Msk              (0x1U << GPTM32_DMAINTENR_CC3IE_Pos)
#define GPTM32_DMAINTENR_CC3IE                  GPTM32_DMAINTENR_CC3IE_Msk
#define GPTM32_DMAINTENR_CC4IE_Pos              4U
#define GPTM32_DMAINTENR_CC4IE_Msk              (0x1U << GPTM32_DMAINTENR_CC4IE_Pos)
#define GPTM32_DMAINTENR_CC4IE                  GPTM32_DMAINTENR_CC4IE_Msk
#define GPTM32_DMAINTENR_TIE_Pos                6U
#define GPTM32_DMAINTENR_TIE_Msk                (0x1U << GPTM32_DMAINTENR_TIE_Pos)
#define GPTM32_DMAINTENR_TIE                    GPTM32_DMAINTENR_TIE_Msk
#define GPTM32_DMAINTENR_UDE_Pos                8U
#define GPTM32_DMAINTENR_UDE_Msk                (0x1U << GPTM32_DMAINTENR_UDE_Pos)
#define GPTM32_DMAINTENR_UDE                    GPTM32_DMAINTENR_UDE_Msk
#define GPTM32_DMAINTENR_CC1DE_Pos              9U
#define GPTM32_DMAINTENR_CC1DE_Msk              (0x1U << GPTM32_DMAINTENR_CC1DE_Pos)
#define GPTM32_DMAINTENR_CC1DE                  GPTM32_DMAINTENR_CC1DE_Msk
#define GPTM32_DMAINTENR_CC2DE_Pos              10U
#define GPTM32_DMAINTENR_CC2DE_Msk              (0x1U << GPTM32_DMAINTENR_CC2DE_Pos)
#define GPTM32_DMAINTENR_CC2DE                  GPTM32_DMAINTENR_CC2DE_Msk
#define GPTM32_DMAINTENR_CC3DE_Pos              11U
#define GPTM32_DMAINTENR_CC3DE_Msk              (0x1U << GPTM32_DMAINTENR_CC3DE_Pos)
#define GPTM32_DMAINTENR_CC3DE                  GPTM32_DMAINTENR_CC3DE_Msk
#define GPTM32_DMAINTENR_CC4DE_Pos              12U
#define GPTM32_DMAINTENR_CC4DE_Msk              (0x1U << GPTM32_DMAINTENR_CC4DE_Pos)
#define GPTM32_DMAINTENR_CC4DE                  GPTM32_DMAINTENR_CC4DE_Msk
#define GPTM32_DMAINTENR_TDE_Pos                14U
#define GPTM32_DMAINTENR_TDE_Msk                (0x1U << GPTM32_DMAINTENR_TDE_Pos)
#define GPTM32_DMAINTENR_TDE                    GPTM32_DMAINTENR_TDE_Msk

/* GPTM32_INTFR */
#define GPTM32_INTFR_UIF_Pos                    0U
#define GPTM32_INTFR_UIF_Msk                    (0x1U << GPTM32_INTFR_UIF_Pos)
#define GPTM32_INTFR_UIF                        GPTM32_INTFR_UIF_Msk
#define GPTM32_INTFR_CC1IF_Pos                  1U
#define GPTM32_INTFR_CC1IF_Msk                  (0x1U << GPTM32_INTFR_CC1IF_Pos)
#define GPTM32_INTFR_CC1IF                      GPTM32_INTFR_CC1IF_Msk
#define GPTM32_INTFR_CC2IF_Pos                  2U
#define GPTM32_INTFR_CC2IF_Msk                  (0x1U << GPTM32_INTFR_CC2IF_Pos)
#define GPTM32_INTFR_CC2IF                      GPTM32_INTFR_CC2IF_Msk
#define GPTM32_INTFR_CC3IF_Pos                  3U
#define GPTM32_INTFR_CC3IF_Msk                  (0x1U << GPTM32_INTFR_CC3IF_Pos)
#define GPTM32_INTFR_CC3IF                      GPTM32_INTFR_CC3IF_Msk
#define GPTM32_INTFR_CC4IF_Pos                  4U
#define GPTM32_INTFR_CC4IF_Msk                  (0x1U << GPTM32_INTFR_CC4IF_Pos)
#define GPTM32_INTFR_CC4IF                      GPTM32_INTFR_CC4IF_Msk
#define GPTM32_INTFR_TIF_Pos                    6U
#define GPTM32_INTFR_TIF_Msk                    (0x1U << GPTM32_INTFR_TIF_Pos)
#define GPTM32_INTFR_TIF                        GPTM32_INTFR_TIF_Msk
#define GPTM32_INTFR_CC1OF_Pos                  9U
#define GPTM32_INTFR_CC1OF_Msk                  (0x1U << GPTM32_INTFR_CC1OF_Pos)
#define GPTM32_INTFR_CC1OF                      GPTM32_INTFR_CC1OF_Msk
#define GPTM32_INTFR_CC2OF_Pos                  10U
#define GPTM32_INTFR_CC2OF_Msk                  (0x1U << GPTM32_INTFR_CC2OF_Pos)
#define GPTM32_INTFR_CC2OF                      GPTM32_INTFR_CC2OF_Msk
#define GPTM32_INTFR_CC3OF_Pos                  11U
#define GPTM32_INTFR_CC3OF_Msk                  (0x1U << GPTM32_INTFR_CC3OF_Pos)
#define GPTM32_INTFR_CC3OF                      GPTM32_INTFR_CC3OF_Msk
#define GPTM32_INTFR_CC4OF_Pos                  12U
#define GPTM32_INTFR_CC4OF_Msk                  (0x1U << GPTM32_INTFR_CC4OF_Pos)
#define GPTM32_INTFR_CC4OF                      GPTM32_INTFR_CC4OF_Msk

/* GPTM32_SWEVGR */
#define GPTM32_SWEVGR_UG_Pos                    0U
#define GPTM32_SWEVGR_UG_Msk                    (0x1U << GPTM32_SWEVGR_UG_Pos)
#define GPTM32_SWEVGR_UG                        GPTM32_SWEVGR_UG_Msk
#define GPTM32_SWEVGR_CC1G_Pos                  1U
#define GPTM32_SWEVGR_CC1G_Msk                  (0x1U << GPTM32_SWEVGR_CC1G_Pos)
#define GPTM32_SWEVGR_CC1G                      GPTM32_SWEVGR_CC1G_Msk
#define GPTM32_SWEVGR_CC2G_Pos                  2U
#define GPTM32_SWEVGR_CC2G_Msk                  (0x1U << GPTM32_SWEVGR_CC2G_Pos)
#define GPTM32_SWEVGR_CC2G                      GPTM32_SWEVGR_CC2G_Msk
#define GPTM32_SWEVGR_CC3G_Pos                  3U
#define GPTM32_SWEVGR_CC3G_Msk                  (0x1U << GPTM32_SWEVGR_CC3G_Pos)
#define GPTM32_SWEVGR_CC3G                      GPTM32_SWEVGR_CC3G_Msk
#define GPTM32_SWEVGR_CC4G_Pos                  4U
#define GPTM32_SWEVGR_CC4G_Msk                  (0x1U << GPTM32_SWEVGR_CC4G_Pos)
#define GPTM32_SWEVGR_CC4G                      GPTM32_SWEVGR_CC4G_Msk
#define GPTM32_SWEVGR_TG_Pos                    6U
#define GPTM32_SWEVGR_TG_Msk                    (0x1U << GPTM32_SWEVGR_TG_Pos)
#define GPTM32_SWEVGR_TG                        GPTM32_SWEVGR_TG_Msk

/* GPTM32_CHCTLR1_Input */
#define GPTM32_CHCTLR1_Input_CC1S_Pos           0U
#define GPTM32_CHCTLR1_Input_CC1S_Msk           (0x3U << GPTM32_CHCTLR1_Input_CC1S_Pos)
#define GPTM32_CHCTLR1_Input_CC1S               GPTM32_CHCTLR1_Input_CC1S_Msk
#define GPTM32_CHCTLR1_Input_IC1PSC_Pos         2U
#define GPTM32_CHCTLR1_Input_IC1PSC_Msk         (0x3U << GPTM32_CHCTLR1_Input_IC1PSC_Pos)
#define GPTM32_CHCTLR1_Input_IC1PSC             GPTM32_CHCTLR1_Input_IC1PSC_Msk
#define GPTM32_CHCTLR1_Input_IC1F_Pos           4U
#define GPTM32_CHCTLR1_Input_IC1F_Msk           (0xFU << GPTM32_CHCTLR1_Input_IC1F_Pos)
#define GPTM32_CHCTLR1_Input_IC1F               GPTM32_CHCTLR1_Input_IC1F_Msk
#define GPTM32_CHCTLR1_Input_CC2S_Pos           8U
#define GPTM32_CHCTLR1_Input_CC2S_Msk           (0x3U << GPTM32_CHCTLR1_Input_CC2S_Pos)
#define GPTM32_CHCTLR1_Input_CC2S               GPTM32_CHCTLR1_Input_CC2S_Msk
#define GPTM32_CHCTLR1_Input_IC2PSC_Pos         10U
#define GPTM32_CHCTLR1_Input_IC2PSC_Msk         (0x3U << GPTM32_CHCTLR1_Input_IC2PSC_Pos)
#define GPTM32_CHCTLR1_Input_IC2PSC             GPTM32_CHCTLR1_Input_IC2PSC_Msk
#define GPTM32_CHCTLR1_Input_IC2F_Pos           12U
#define GPTM32_CHCTLR1_Input_IC2F_Msk           (0xFU << GPTM32_CHCTLR1_Input_IC2F_Pos)
#define GPTM32_CHCTLR1_Input_IC2F               GPTM32_CHCTLR1_Input_IC2F_Msk

/* GPTM32_CHCTLR1_Output */
#define GPTM32_CHCTLR1_Output_CC1S_Pos          0U
#define GPTM32_CHCTLR1_Output_CC1S_Msk          (0x3U << GPTM32_CHCTLR1_Output_CC1S_Pos)
#define GPTM32_CHCTLR1_Output_CC1S              GPTM32_CHCTLR1_Output_CC1S_Msk
#define GPTM32_CHCTLR1_Output_OC1FE_Pos         2U
#define GPTM32_CHCTLR1_Output_OC1FE_Msk         (0x1U << GPTM32_CHCTLR1_Output_OC1FE_Pos)
#define GPTM32_CHCTLR1_Output_OC1FE             GPTM32_CHCTLR1_Output_OC1FE_Msk
#define GPTM32_CHCTLR1_Output_OC1PE_Pos         3U
#define GPTM32_CHCTLR1_Output_OC1PE_Msk         (0x1U << GPTM32_CHCTLR1_Output_OC1PE_Pos)
#define GPTM32_CHCTLR1_Output_OC1PE             GPTM32_CHCTLR1_Output_OC1PE_Msk
#define GPTM32_CHCTLR1_Output_OC1M_Pos          4U
#define GPTM32_CHCTLR1_Output_OC1M_Msk          (0x7U << GPTM32_CHCTLR1_Output_OC1M_Pos)
#define GPTM32_CHCTLR1_Output_OC1M              GPTM32_CHCTLR1_Output_OC1M_Msk
#define GPTM32_CHCTLR1_Output_OC1CE_Pos         7U
#define GPTM32_CHCTLR1_Output_OC1CE_Msk         (0x1U << GPTM32_CHCTLR1_Output_OC1CE_Pos)
#define GPTM32_CHCTLR1_Output_OC1CE             GPTM32_CHCTLR1_Output_OC1CE_Msk
#define GPTM32_CHCTLR1_Output_CC2S_Pos          8U
#define GPTM32_CHCTLR1_Output_CC2S_Msk          (0x3U << GPTM32_CHCTLR1_Output_CC2S_Pos)
#define GPTM32_CHCTLR1_Output_CC2S              GPTM32_CHCTLR1_Output_CC2S_Msk
#define GPTM32_CHCTLR1_Output_OC2FE_Pos         10U
#define GPTM32_CHCTLR1_Output_OC2FE_Msk         (0x1U << GPTM32_CHCTLR1_Output_OC2FE_Pos)
#define GPTM32_CHCTLR1_Output_OC2FE             GPTM32_CHCTLR1_Output_OC2FE_Msk
#define GPTM32_CHCTLR1_Output_OC2PE_Pos         11U
#define GPTM32_CHCTLR1_Output_OC2PE_Msk         (0x1U << GPTM32_CHCTLR1_Output_OC2PE_Pos)
#define GPTM32_CHCTLR1_Output_OC2PE             GPTM32_CHCTLR1_Output_OC2PE_Msk
#define GPTM32_CHCTLR1_Output_OC2M_Pos          12U
#define GPTM32_CHCTLR1_Output_OC2M_Msk          (0x7U << GPTM32_CHCTLR1_Output_OC2M_Pos)
#define GPTM32_CHCTLR1_Output_OC2M              GPTM32_CHCTLR1_Output_OC2M_Msk
#define GPTM32_CHCTLR1_Output_OC2CE_Pos         15U
#define GPTM32_CHCTLR1_Output_OC2CE_Msk         (0x1U << GPTM32_CHCTLR1_Output_OC2CE_Pos)
#define GPTM32_CHCTLR1_Output_OC2CE             GPTM32_CHCTLR1_Output_OC2CE_Msk

/* GPTM32_CHCTLR2_Input */
#define GPTM32_CHCTLR2_Input_CC3S_Pos           0U
#define GPTM32_CHCTLR2_Input_CC3S_Msk           (0x3U << GPTM32_CHCTLR2_Input_CC3S_Pos)
#define GPTM32_CHCTLR2_Input_CC3S               GPTM32_CHCTLR2_Input_CC3S_Msk
#define GPTM32_CHCTLR2_Input_IC3PSC_Pos         2U
#define GPTM32_CHCTLR2_Input_IC3PSC_Msk         (0x3U << GPTM32_CHCTLR2_Input_IC3PSC_Pos)
#define GPTM32_CHCTLR2_Input_IC3PSC             GPTM32_CHCTLR2_Input_IC3PSC_Msk
#define GPTM32_CHCTLR2_Input_IC3F_Pos           4U
#define GPTM32_CHCTLR2_Input_IC3F_Msk           (0xFU << GPTM32_CHCTLR2_Input_IC3F_Pos)
#define GPTM32_CHCTLR2_Input_IC3F               GPTM32_CHCTLR2_Input_IC3F_Msk
#define GPTM32_CHCTLR2_Input_CC4S_Pos           8U
#define GPTM32_CHCTLR2_Input_CC4S_Msk           (0x3U << GPTM32_CHCTLR2_Input_CC4S_Pos)
#define GPTM32_CHCTLR2_Input_CC4S               GPTM32_CHCTLR2_Input_CC4S_Msk
#define GPTM32_CHCTLR2_Input_IC4PSC_Pos         10U
#define GPTM32_CHCTLR2_Input_IC4PSC_Msk         (0x3U << GPTM32_CHCTLR2_Input_IC4PSC_Pos)
#define GPTM32_CHCTLR2_Input_IC4PSC             GPTM32_CHCTLR2_Input_IC4PSC_Msk
#define GPTM32_CHCTLR2_Input_IC4F_Pos           12U
#define GPTM32_CHCTLR2_Input_IC4F_Msk           (0xFU << GPTM32_CHCTLR2_Input_IC4F_Pos)
#define GPTM32_CHCTLR2_Input_IC4F               GPTM32_CHCTLR2_Input_IC4F_Msk

/* GPTM32_CHCTLR2_Output */
#define GPTM32_CHCTLR2_Output_CC3S_Pos          0U
#define GPTM32_CHCTLR2_Output_CC3S_Msk          (0x3U << GPTM32_CHCTLR2_Output_CC3S_Pos)
#define GPTM32_CHCTLR2_Output_CC3S              GPTM32_CHCTLR2_Output_CC3S_Msk
#define GPTM32_CHCTLR2_Output_OC3FE_Pos         2U
#define GPTM32_CHCTLR2_Output_OC3FE_Msk         (0x1U << GPTM32_CHCTLR2_Output_OC3FE_Pos)
#define GPTM32_CHCTLR2_Output_OC3FE             GPTM32_CHCTLR2_Output_OC3FE_Msk
#define GPTM32_CHCTLR2_Output_OC3PE_Pos         3U
#define GPTM32_CHCTLR2_Output_OC3PE_Msk         (0x1U << GPTM32_CHCTLR2_Output_OC3PE_Pos)
#define GPTM32_CHCTLR2_Output_OC3PE             GPTM32_CHCTLR2_Output_OC3PE_Msk
#define GPTM32_CHCTLR2_Output_OC3M_Pos          4U
#define GPTM32_CHCTLR2_Output_OC3M_Msk          (0x7U << GPTM32_CHCTLR2_Output_OC3M_Pos)
#define GPTM32_CHCTLR2_Output_OC3M              GPTM32_CHCTLR2_Output_OC3M_Msk
#define GPTM32_CHCTLR2_Output_OC3CE_Pos         7U
#define GPTM32_CHCTLR2_Output_OC3CE_Msk         (0x1U << GPTM32_CHCTLR2_Output_OC3CE_Pos)
#define GPTM32_CHCTLR2_Output_OC3CE             GPTM32_CHCTLR2_Output_OC3CE_Msk
#define GPTM32_CHCTLR2_Output_CC4S_Pos          8U
#define GPTM32_CHCTLR2_Output_CC4S_Msk          (0x3U << GPTM32_CHCTLR2_Output_CC4S_Pos)
#define GPTM32_CHCTLR2_Output_CC4S              GPTM32_CHCTLR2_Output_CC4S_Msk
#define GPTM32_CHCTLR2_Output_OC4FE_Pos         10U
#define GPTM32_CHCTLR2_Output_OC4FE_Msk         (0x1U << GPTM32_CHCTLR2_Output_OC4FE_Pos)
#define GPTM32_CHCTLR2_Output_OC4FE             GPTM32_CHCTLR2_Output_OC4FE_Msk
#define GPTM32_CHCTLR2_Output_OC4PE_Pos         11U
#define GPTM32_CHCTLR2_Output_OC4PE_Msk         (0x1U << GPTM32_CHCTLR2_Output_OC4PE_Pos)
#define GPTM32_CHCTLR2_Output_OC4PE             GPTM32_CHCTLR2_Output_OC4PE_Msk
#define GPTM32_CHCTLR2_Output_OC4M_Pos          12U
#define GPTM32_CHCTLR2_Output_OC4M_Msk          (0x7U << GPTM32_CHCTLR2_Output_OC4M_Pos)
#define GPTM32_CHCTLR2_Output_OC4M              GPTM32_CHCTLR2_Output_OC4M_Msk
#define GPTM32_CHCTLR2_Output_OC4CE_Pos         15U
#define GPTM32_CHCTLR2_Output_OC4CE_Msk         (0x1U << GPTM32_CHCTLR2_Output_OC4CE_Pos)
#define GPTM32_CHCTLR2_Output_OC4CE             GPTM32_CHCTLR2_Output_OC4CE_Msk

/* GPTM32_CCER */
#define GPTM32_CCER_CC1E_Pos                    0U
#define GPTM32_CCER_CC1E_Msk                    (0x1U << GPTM32_CCER_CC1E_Pos)
#define GPTM32_CCER_CC1E                        GPTM32_CCER_CC1E_Msk
#define GPTM32_CCER_CC1P_Pos                    1U
#define GPTM32_CCER_CC1P_Msk                    (0x1U << GPTM32_CCER_CC1P_Pos)
#define GPTM32_CCER_CC1P                        GPTM32_CCER_CC1P_Msk
#define GPTM32_CCER_CC2E_Pos                    4U
#define GPTM32_CCER_CC2E_Msk                    (0x1U << GPTM32_CCER_CC2E_Pos)
#define GPTM32_CCER_CC2E                        GPTM32_CCER_CC2E_Msk
#define GPTM32_CCER_CC2P_Pos                    5U
#define GPTM32_CCER_CC2P_Msk                    (0x1U << GPTM32_CCER_CC2P_Pos)
#define GPTM32_CCER_CC2P                        GPTM32_CCER_CC2P_Msk
#define GPTM32_CCER_CC3E_Pos                    8U
#define GPTM32_CCER_CC3E_Msk                    (0x1U << GPTM32_CCER_CC3E_Pos)
#define GPTM32_CCER_CC3E                        GPTM32_CCER_CC3E_Msk
#define GPTM32_CCER_CC3P_Pos                    9U
#define GPTM32_CCER_CC3P_Msk                    (0x1U << GPTM32_CCER_CC3P_Pos)
#define GPTM32_CCER_CC3P                        GPTM32_CCER_CC3P_Msk
#define GPTM32_CCER_CC4E_Pos                    12U
#define GPTM32_CCER_CC4E_Msk                    (0x1U << GPTM32_CCER_CC4E_Pos)
#define GPTM32_CCER_CC4E                        GPTM32_CCER_CC4E_Msk
#define GPTM32_CCER_CC4P_Pos                    13U
#define GPTM32_CCER_CC4P_Msk                    (0x1U << GPTM32_CCER_CC4P_Pos)
#define GPTM32_CCER_CC4P                        GPTM32_CCER_CC4P_Msk

/* GPTM32_CNT */
#define GPTM32_CNT_CNT_Pos                      0U
#define GPTM32_CNT_CNT_Msk                      (0xFFFFFFFFU << GPTM32_CNT_CNT_Pos)
#define GPTM32_CNT_CNT                          GPTM32_CNT_CNT_Msk

/* GPTM32_PSC */
#define GPTM32_PSC_PSC_Pos                      0U
#define GPTM32_PSC_PSC_Msk                      (0xFFFFU << GPTM32_PSC_PSC_Pos)
#define GPTM32_PSC_PSC                          GPTM32_PSC_PSC_Msk

/* GPTM32_ATRLR */
#define GPTM32_ATRLR_ARR_Pos                    0U
#define GPTM32_ATRLR_ARR_Msk                    (0xFFFFFFFFU << GPTM32_ATRLR_ARR_Pos)
#define GPTM32_ATRLR_ARR                        GPTM32_ATRLR_ARR_Msk

/* GPTM32_CHCVR */
#define GPTM32_CHCVR_CCR_Pos                    0U
#define GPTM32_CHCVR_CCR_Msk                    (0xFFFFFFFFU << GPTM32_CHCVR_CCR_Pos)
#define GPTM32_CHCVR_CCR                        GPTM32_CHCVR_CCR_Msk

/* GPTM32_DMACFGR */
#define GPTM32_DMACFGR_DBA_Pos                  0U
#define GPTM32_DMACFGR_DBA_Msk                  (0x1FU << GPTM32_DMACFGR_DBA_Pos)
#define GPTM32_DMACFGR_DBA                      GPTM32_DMACFGR_DBA_Msk
#define GPTM32_DMACFGR_DBL_Pos                  8U
#define GPTM32_DMACFGR_DBL_Msk                  (0x1FU << GPTM32_DMACFGR_DBL_Pos)
#define GPTM32_DMACFGR_DBL                      GPTM32_DMACFGR_DBL_Msk

/* GPTM32_DMAADR */
#define GPTM32_DMAADR_DMAB_Pos                  0U
#define GPTM32_DMAADR_DMAB_Msk                  (0xFFFFFFFFU << GPTM32_DMAADR_DMAB_Pos)
#define GPTM32_DMAADR_DMAB                      GPTM32_DMAADR_DMAB_Msk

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
#define USART_CTLR1_OSMOD_Pos                   15U
#define USART_CTLR1_OSMOD_Msk                   (0x1U << USART_CTLR1_OSMOD_Pos)
#define USART_CTLR1_OSMOD                       USART_CTLR1_OSMOD_Msk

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
/* USB (v2fs) fields.                                                        */
/*===========================================================================*/

/* USB_USB_CTRL */
#define USB_USB_CTRL_DMA_EN_Pos                 0U
#define USB_USB_CTRL_DMA_EN_Msk                 (0x1U << USB_USB_CTRL_DMA_EN_Pos)
#define USB_USB_CTRL_DMA_EN                     USB_USB_CTRL_DMA_EN_Msk
#define USB_USB_CTRL_CLR_ALL_Pos                1U
#define USB_USB_CTRL_CLR_ALL_Msk                (0x1U << USB_USB_CTRL_CLR_ALL_Pos)
#define USB_USB_CTRL_CLR_ALL                    USB_USB_CTRL_CLR_ALL_Msk
#define USB_USB_CTRL_RESET_SIE_Pos              2U
#define USB_USB_CTRL_RESET_SIE_Msk              (0x1U << USB_USB_CTRL_RESET_SIE_Pos)
#define USB_USB_CTRL_RESET_SIE                  USB_USB_CTRL_RESET_SIE_Msk
#define USB_USB_CTRL_INT_BUSY_Pos               3U
#define USB_USB_CTRL_INT_BUSY_Msk               (0x1U << USB_USB_CTRL_INT_BUSY_Pos)
#define USB_USB_CTRL_INT_BUSY                   USB_USB_CTRL_INT_BUSY_Msk
#define USB_USB_CTRL_SYS_CTRL_Pos               4U
#define USB_USB_CTRL_SYS_CTRL_Msk               (0x3U << USB_USB_CTRL_SYS_CTRL_Pos)
#define USB_USB_CTRL_SYS_CTRL                   USB_USB_CTRL_SYS_CTRL_Msk
#define USB_USB_CTRL_DEV_PU_EN_Pos              5U
#define USB_USB_CTRL_DEV_PU_EN_Msk              (0x1U << USB_USB_CTRL_DEV_PU_EN_Pos)
#define USB_USB_CTRL_DEV_PU_EN                  USB_USB_CTRL_DEV_PU_EN_Msk
#define USB_USB_CTRL_LOW_SPEED_Pos              6U
#define USB_USB_CTRL_LOW_SPEED_Msk              (0x1U << USB_USB_CTRL_LOW_SPEED_Pos)
#define USB_USB_CTRL_LOW_SPEED                  USB_USB_CTRL_LOW_SPEED_Msk
#define USB_USB_CTRL_HOST_MODE_Pos              7U
#define USB_USB_CTRL_HOST_MODE_Msk              (0x1U << USB_USB_CTRL_HOST_MODE_Pos)
#define USB_USB_CTRL_HOST_MODE                  USB_USB_CTRL_HOST_MODE_Msk

/* USB_USB_INT_EN */
#define USB_USB_INT_EN_BUS_RST_Pos              0U
#define USB_USB_INT_EN_BUS_RST_Msk              (0x1U << USB_USB_INT_EN_BUS_RST_Pos)
#define USB_USB_INT_EN_BUS_RST                  USB_USB_INT_EN_BUS_RST_Msk
#define USB_USB_INT_EN_TRANSFER_Pos             1U
#define USB_USB_INT_EN_TRANSFER_Msk             (0x1U << USB_USB_INT_EN_TRANSFER_Pos)
#define USB_USB_INT_EN_TRANSFER                 USB_USB_INT_EN_TRANSFER_Msk
#define USB_USB_INT_EN_SUSPEND_Pos              2U
#define USB_USB_INT_EN_SUSPEND_Msk              (0x1U << USB_USB_INT_EN_SUSPEND_Pos)
#define USB_USB_INT_EN_SUSPEND                  USB_USB_INT_EN_SUSPEND_Msk
#define USB_USB_INT_EN_HST_SOF_Pos              3U
#define USB_USB_INT_EN_HST_SOF_Msk              (0x1U << USB_USB_INT_EN_HST_SOF_Pos)
#define USB_USB_INT_EN_HST_SOF                  USB_USB_INT_EN_HST_SOF_Msk
#define USB_USB_INT_EN_FIFO_OV_Pos              4U
#define USB_USB_INT_EN_FIFO_OV_Msk              (0x1U << USB_USB_INT_EN_FIFO_OV_Pos)
#define USB_USB_INT_EN_FIFO_OV                  USB_USB_INT_EN_FIFO_OV_Msk
#define USB_USB_INT_EN_DEV_NAK_Pos              6U
#define USB_USB_INT_EN_DEV_NAK_Msk              (0x1U << USB_USB_INT_EN_DEV_NAK_Pos)
#define USB_USB_INT_EN_DEV_NAK                  USB_USB_INT_EN_DEV_NAK_Msk
#define USB_USB_INT_EN_DEV_SOF_Pos              7U
#define USB_USB_INT_EN_DEV_SOF_Msk              (0x1U << USB_USB_INT_EN_DEV_SOF_Pos)
#define USB_USB_INT_EN_DEV_SOF                  USB_USB_INT_EN_DEV_SOF_Msk

/* USB_USB_DEV_AD */
#define USB_USB_DEV_AD_MASK_USB_ADDR_Pos        0U
#define USB_USB_DEV_AD_MASK_USB_ADDR_Msk        (0x7FU << USB_USB_DEV_AD_MASK_USB_ADDR_Pos)
#define USB_USB_DEV_AD_MASK_USB_ADDR            USB_USB_DEV_AD_MASK_USB_ADDR_Msk
#define USB_USB_DEV_AD_UDA_GP_BIT_Pos           7U
#define USB_USB_DEV_AD_UDA_GP_BIT_Msk           (0x1U << USB_USB_DEV_AD_UDA_GP_BIT_Pos)
#define USB_USB_DEV_AD_UDA_GP_BIT               USB_USB_DEV_AD_UDA_GP_BIT_Msk

/* USB_USB_MIS_ST */
#define USB_USB_MIS_ST_DEV_ATTACH_Pos           0U
#define USB_USB_MIS_ST_DEV_ATTACH_Msk           (0x1U << USB_USB_MIS_ST_DEV_ATTACH_Pos)
#define USB_USB_MIS_ST_DEV_ATTACH               USB_USB_MIS_ST_DEV_ATTACH_Msk
#define USB_USB_MIS_ST_DM_LEVEL_Pos             1U
#define USB_USB_MIS_ST_DM_LEVEL_Msk             (0x1U << USB_USB_MIS_ST_DM_LEVEL_Pos)
#define USB_USB_MIS_ST_DM_LEVEL                 USB_USB_MIS_ST_DM_LEVEL_Msk
#define USB_USB_MIS_ST_SUSPEND_Pos              2U
#define USB_USB_MIS_ST_SUSPEND_Msk              (0x1U << USB_USB_MIS_ST_SUSPEND_Pos)
#define USB_USB_MIS_ST_SUSPEND                  USB_USB_MIS_ST_SUSPEND_Msk
#define USB_USB_MIS_ST_BUS_RESET_Pos            3U
#define USB_USB_MIS_ST_BUS_RESET_Msk            (0x1U << USB_USB_MIS_ST_BUS_RESET_Pos)
#define USB_USB_MIS_ST_BUS_RESET                USB_USB_MIS_ST_BUS_RESET_Msk
#define USB_USB_MIS_ST_R_FIFO_RDY_Pos           4U
#define USB_USB_MIS_ST_R_FIFO_RDY_Msk           (0x1U << USB_USB_MIS_ST_R_FIFO_RDY_Pos)
#define USB_USB_MIS_ST_R_FIFO_RDY               USB_USB_MIS_ST_R_FIFO_RDY_Msk
#define USB_USB_MIS_ST_SIE_FREE_Pos             5U
#define USB_USB_MIS_ST_SIE_FREE_Msk             (0x1U << USB_USB_MIS_ST_SIE_FREE_Pos)
#define USB_USB_MIS_ST_SIE_FREE                 USB_USB_MIS_ST_SIE_FREE_Msk
#define USB_USB_MIS_ST_SOF_ACT_Pos              6U
#define USB_USB_MIS_ST_SOF_ACT_Msk              (0x1U << USB_USB_MIS_ST_SOF_ACT_Pos)
#define USB_USB_MIS_ST_SOF_ACT                  USB_USB_MIS_ST_SOF_ACT_Msk
#define USB_USB_MIS_ST_SOF_PRES_Pos             7U
#define USB_USB_MIS_ST_SOF_PRES_Msk             (0x1U << USB_USB_MIS_ST_SOF_PRES_Pos)
#define USB_USB_MIS_ST_SOF_PRES                 USB_USB_MIS_ST_SOF_PRES_Msk

/* USB_USB_INT_FG */
#define USB_USB_INT_FG_BUS_RST_Pos              0U
#define USB_USB_INT_FG_BUS_RST_Msk              (0x1U << USB_USB_INT_FG_BUS_RST_Pos)
#define USB_USB_INT_FG_BUS_RST                  USB_USB_INT_FG_BUS_RST_Msk
#define USB_USB_INT_FG_DETECT_Pos               0U
#define USB_USB_INT_FG_DETECT_Msk               (0x1U << USB_USB_INT_FG_DETECT_Pos)
#define USB_USB_INT_FG_DETECT                   USB_USB_INT_FG_DETECT_Msk
#define USB_USB_INT_FG_TRANSFER_Pos             1U
#define USB_USB_INT_FG_TRANSFER_Msk             (0x1U << USB_USB_INT_FG_TRANSFER_Pos)
#define USB_USB_INT_FG_TRANSFER                 USB_USB_INT_FG_TRANSFER_Msk
#define USB_USB_INT_FG_SUSPEND_Pos              2U
#define USB_USB_INT_FG_SUSPEND_Msk              (0x1U << USB_USB_INT_FG_SUSPEND_Pos)
#define USB_USB_INT_FG_SUSPEND                  USB_USB_INT_FG_SUSPEND_Msk
#define USB_USB_INT_FG_HST_SOF_Pos              3U
#define USB_USB_INT_FG_HST_SOF_Msk              (0x1U << USB_USB_INT_FG_HST_SOF_Pos)
#define USB_USB_INT_FG_HST_SOF                  USB_USB_INT_FG_HST_SOF_Msk
#define USB_USB_INT_FG_FIFO_OV_Pos              4U
#define USB_USB_INT_FG_FIFO_OV_Msk              (0x1U << USB_USB_INT_FG_FIFO_OV_Pos)
#define USB_USB_INT_FG_FIFO_OV                  USB_USB_INT_FG_FIFO_OV_Msk
#define USB_USB_INT_FG_SIE_FREE_Pos             5U
#define USB_USB_INT_FG_SIE_FREE_Msk             (0x1U << USB_USB_INT_FG_SIE_FREE_Pos)
#define USB_USB_INT_FG_SIE_FREE                 USB_USB_INT_FG_SIE_FREE_Msk
#define USB_USB_INT_FG_TOG_OK_Pos               6U
#define USB_USB_INT_FG_TOG_OK_Msk               (0x1U << USB_USB_INT_FG_TOG_OK_Pos)
#define USB_USB_INT_FG_TOG_OK                   USB_USB_INT_FG_TOG_OK_Msk
#define USB_USB_INT_FG_IS_NAK_Pos               7U
#define USB_USB_INT_FG_IS_NAK_Msk               (0x1U << USB_USB_INT_FG_IS_NAK_Pos)
#define USB_USB_INT_FG_IS_NAK                   USB_USB_INT_FG_IS_NAK_Msk

/* USB_USB_INT_ST */
#define USB_USB_INT_ST_MASK_H_RES_Pos           0U
#define USB_USB_INT_ST_MASK_H_RES_Msk           (0xFU << USB_USB_INT_ST_MASK_H_RES_Pos)
#define USB_USB_INT_ST_MASK_H_RES               USB_USB_INT_ST_MASK_H_RES_Msk
#define USB_USB_INT_ST_MASK_UIS_ENDP_Pos        0U
#define USB_USB_INT_ST_MASK_UIS_ENDP_Msk        (0xFU << USB_USB_INT_ST_MASK_UIS_ENDP_Pos)
#define USB_USB_INT_ST_MASK_UIS_ENDP            USB_USB_INT_ST_MASK_UIS_ENDP_Msk
#define USB_USB_INT_ST_MASK_TOKEN_Pos           4U
#define USB_USB_INT_ST_MASK_TOKEN_Msk           (0x3U << USB_USB_INT_ST_MASK_TOKEN_Pos)
#define USB_USB_INT_ST_MASK_TOKEN               USB_USB_INT_ST_MASK_TOKEN_Msk
#define USB_USB_INT_ST_MASK_TOKEN_OUT           (0U << USB_USB_INT_ST_MASK_TOKEN_Pos)
#define USB_USB_INT_ST_MASK_TOKEN_Rsvd          (1U << USB_USB_INT_ST_MASK_TOKEN_Pos)
#define USB_USB_INT_ST_MASK_TOKEN_IN            (2U << USB_USB_INT_ST_MASK_TOKEN_Pos)
#define USB_USB_INT_ST_MASK_TOKEN_SETUP         (3U << USB_USB_INT_ST_MASK_TOKEN_Pos)
#define USB_USB_INT_ST_TOG_OK_Pos               6U
#define USB_USB_INT_ST_TOG_OK_Msk               (0x1U << USB_USB_INT_ST_TOG_OK_Pos)
#define USB_USB_INT_ST_TOG_OK                   USB_USB_INT_ST_TOG_OK_Msk
#define USB_USB_INT_ST_IS_NAK_Pos               7U
#define USB_USB_INT_ST_IS_NAK_Msk               (0x1U << USB_USB_INT_ST_IS_NAK_Pos)
#define USB_USB_INT_ST_IS_NAK                   USB_USB_INT_ST_IS_NAK_Msk

/* USB_USB_RX_LEN */
#define USB_USB_RX_LEN_RX_LEN_Pos               0U
#define USB_USB_RX_LEN_RX_LEN_Msk               (0x3FFU << USB_USB_RX_LEN_RX_LEN_Pos)
#define USB_USB_RX_LEN_RX_LEN                   USB_USB_RX_LEN_RX_LEN_Msk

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

/* USBD_UEP5_6_MOD */
#define USBD_UEP5_6_MOD_BUF_MOD_Pos(n)          (0U + ((n) * 4U))
#define USBD_UEP5_6_MOD_BUF_MOD_Msk(n)          (0x1U << USBD_UEP5_6_MOD_BUF_MOD_Pos(n))
#define USBD_UEP5_6_MOD_TX_EN_Pos(n)            (2U + ((n) * 4U))
#define USBD_UEP5_6_MOD_TX_EN_Msk(n)            (0x1U << USBD_UEP5_6_MOD_TX_EN_Pos(n))
#define USBD_UEP5_6_MOD_RX_EN_Pos(n)            (3U + ((n) * 4U))
#define USBD_UEP5_6_MOD_RX_EN_Msk(n)            (0x1U << USBD_UEP5_6_MOD_RX_EN_Pos(n))

/* USBD_UEP7_MOD */
#define USBD_UEP7_MOD_BUF_MOD_Pos               0U
#define USBD_UEP7_MOD_BUF_MOD_Msk               (0x1U << USBD_UEP7_MOD_BUF_MOD_Pos)
#define USBD_UEP7_MOD_BUF_MOD                   USBD_UEP7_MOD_BUF_MOD_Msk
#define USBD_UEP7_MOD_BUF_MOD_SINGLE            (0U << USBD_UEP7_MOD_BUF_MOD_Pos)
#define USBD_UEP7_MOD_BUF_MOD_DOUBLE            (1U << USBD_UEP7_MOD_BUF_MOD_Pos)
#define USBD_UEP7_MOD_TX_EN_Pos                 2U
#define USBD_UEP7_MOD_TX_EN_Msk                 (0x1U << USBD_UEP7_MOD_TX_EN_Pos)
#define USBD_UEP7_MOD_TX_EN                     USBD_UEP7_MOD_TX_EN_Msk
#define USBD_UEP7_MOD_RX_EN_Pos                 3U
#define USBD_UEP7_MOD_RX_EN_Msk                 (0x1U << USBD_UEP7_MOD_RX_EN_Pos)
#define USBD_UEP7_MOD_RX_EN                     USBD_UEP7_MOD_RX_EN_Msk

/* USBD_UEP_T_LEN */
#define USBD_UEP_T_LEN_T_LEN_Pos                0U
#define USBD_UEP_T_LEN_T_LEN_Msk                (0x3FFU << USBD_UEP_T_LEN_T_LEN_Pos)
#define USBD_UEP_T_LEN_T_LEN                    USBD_UEP_T_LEN_T_LEN_Msk

/* USBD_UEP_TX_CTRL */
#define USBD_UEP_TX_CTRL_MASK_T_RES_Pos         0U
#define USBD_UEP_TX_CTRL_MASK_T_RES_Msk         (0x3U << USBD_UEP_TX_CTRL_MASK_T_RES_Pos)
#define USBD_UEP_TX_CTRL_MASK_T_RES             USBD_UEP_TX_CTRL_MASK_T_RES_Msk
#define USBD_UEP_TX_CTRL_MASK_T_RES_ACK         (0U << USBD_UEP_TX_CTRL_MASK_T_RES_Pos)
#define USBD_UEP_TX_CTRL_MASK_T_RES_None        (1U << USBD_UEP_TX_CTRL_MASK_T_RES_Pos)
#define USBD_UEP_TX_CTRL_MASK_T_RES_NAK         (2U << USBD_UEP_TX_CTRL_MASK_T_RES_Pos)
#define USBD_UEP_TX_CTRL_MASK_T_RES_STALL       (3U << USBD_UEP_TX_CTRL_MASK_T_RES_Pos)
#define USBD_UEP_TX_CTRL_T_TOG_Pos              2U
#define USBD_UEP_TX_CTRL_T_TOG_Msk              (0x1U << USBD_UEP_TX_CTRL_T_TOG_Pos)
#define USBD_UEP_TX_CTRL_T_TOG                  USBD_UEP_TX_CTRL_T_TOG_Msk
#define USBD_UEP_TX_CTRL_T_AUTO_TOG_Pos         3U
#define USBD_UEP_TX_CTRL_T_AUTO_TOG_Msk         (0x1U << USBD_UEP_TX_CTRL_T_AUTO_TOG_Pos)
#define USBD_UEP_TX_CTRL_T_AUTO_TOG             USBD_UEP_TX_CTRL_T_AUTO_TOG_Msk

/* USBD_UEP_RX_CTRL */
#define USBD_UEP_RX_CTRL_MASK_R_RES_Pos         0U
#define USBD_UEP_RX_CTRL_MASK_R_RES_Msk         (0x3U << USBD_UEP_RX_CTRL_MASK_R_RES_Pos)
#define USBD_UEP_RX_CTRL_MASK_R_RES             USBD_UEP_RX_CTRL_MASK_R_RES_Msk
#define USBD_UEP_RX_CTRL_MASK_R_RES_ACK         (0U << USBD_UEP_RX_CTRL_MASK_R_RES_Pos)
#define USBD_UEP_RX_CTRL_MASK_R_RES_None        (1U << USBD_UEP_RX_CTRL_MASK_R_RES_Pos)
#define USBD_UEP_RX_CTRL_MASK_R_RES_NAK         (2U << USBD_UEP_RX_CTRL_MASK_R_RES_Pos)
#define USBD_UEP_RX_CTRL_MASK_R_RES_STALL       (3U << USBD_UEP_RX_CTRL_MASK_R_RES_Pos)
#define USBD_UEP_RX_CTRL_R_TOG_Pos              2U
#define USBD_UEP_RX_CTRL_R_TOG_Msk              (0x1U << USBD_UEP_RX_CTRL_R_TOG_Pos)
#define USBD_UEP_RX_CTRL_R_TOG                  USBD_UEP_RX_CTRL_R_TOG_Msk
#define USBD_UEP_RX_CTRL_AUTO_TOG_Pos           3U
#define USBD_UEP_RX_CTRL_AUTO_TOG_Msk           (0x1U << USBD_UEP_RX_CTRL_AUTO_TOG_Pos)
#define USBD_UEP_RX_CTRL_AUTO_TOG               USBD_UEP_RX_CTRL_AUTO_TOG_Msk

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
#define USBH_SETUP_SOF_EN_Pos                   2U
#define USBH_SETUP_SOF_EN_Msk                   (0x1U << USBH_SETUP_SOF_EN_Pos)
#define USBH_SETUP_SOF_EN                       USBH_SETUP_SOF_EN_Msk
#define USBH_SETUP_PRE_PID_EN_Pos               10U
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
#define USBH_RX_CTRL_R_RES_Pos                  0U
#define USBH_RX_CTRL_R_RES_Msk                  (0x1U << USBH_RX_CTRL_R_RES_Pos)
#define USBH_RX_CTRL_R_RES                      USBH_RX_CTRL_R_RES_Msk
#define USBH_RX_CTRL_R_TOG_Pos                  2U
#define USBH_RX_CTRL_R_TOG_Msk                  (0x1U << USBH_RX_CTRL_R_TOG_Pos)
#define USBH_RX_CTRL_R_TOG                      USBH_RX_CTRL_R_TOG_Msk
#define USBH_RX_CTRL_R_AUTO_TOG_Pos             3U
#define USBH_RX_CTRL_R_AUTO_TOG_Msk             (0x1U << USBH_RX_CTRL_R_AUTO_TOG_Pos)
#define USBH_RX_CTRL_R_AUTO_TOG                 USBH_RX_CTRL_R_AUTO_TOG_Msk

/* USBH_TX_CTRL */
#define USBH_TX_CTRL_T_RES_Pos                  0U
#define USBH_TX_CTRL_T_RES_Msk                  (0x1U << USBH_TX_CTRL_T_RES_Pos)
#define USBH_TX_CTRL_T_RES                      USBH_TX_CTRL_T_RES_Msk
#define USBH_TX_CTRL_T_TOG_Pos                  2U
#define USBH_TX_CTRL_T_TOG_Msk                  (0x1U << USBH_TX_CTRL_T_TOG_Pos)
#define USBH_TX_CTRL_T_TOG                      USBH_TX_CTRL_T_TOG_Msk
#define USBH_TX_CTRL_T_AUTO_TOG_Pos             3U
#define USBH_TX_CTRL_T_AUTO_TOG_Msk             (0x1U << USBH_TX_CTRL_T_AUTO_TOG_Pos)
#define USBH_TX_CTRL_T_AUTO_TOG                 USBH_TX_CTRL_T_AUTO_TOG_Msk

/*===========================================================================*/
/* USBHS (v4x7) fields.                                                      */
/*===========================================================================*/

/* USBHS_USB_USB_CTRL */
#define USBHS_USB_USB_CTRL_UD_RST_LINK_Pos      0U
#define USBHS_USB_USB_CTRL_UD_RST_LINK_Msk      (0x1U << USBHS_USB_USB_CTRL_UD_RST_LINK_Pos)
#define USBHS_USB_USB_CTRL_UD_RST_LINK          USBHS_USB_USB_CTRL_UD_RST_LINK_Msk
#define USBHS_USB_USB_CTRL_UD_RST_SIE_Pos       1U
#define USBHS_USB_USB_CTRL_UD_RST_SIE_Msk       (0x1U << USBHS_USB_USB_CTRL_UD_RST_SIE_Pos)
#define USBHS_USB_USB_CTRL_UD_RST_SIE           USBHS_USB_USB_CTRL_UD_RST_SIE_Msk
#define USBHS_USB_USB_CTRL_UD_CLR_ALL_Pos       2U
#define USBHS_USB_USB_CTRL_UD_CLR_ALL_Msk       (0x1U << USBHS_USB_USB_CTRL_UD_CLR_ALL_Pos)
#define USBHS_USB_USB_CTRL_UD_CLR_ALL           USBHS_USB_USB_CTRL_UD_CLR_ALL_Msk
#define USBHS_USB_USB_CTRL_UD_PHY_SUSPENDM_Pos  3U
#define USBHS_USB_USB_CTRL_UD_PHY_SUSPENDM_Msk  (0x1U << USBHS_USB_USB_CTRL_UD_PHY_SUSPENDM_Pos)
#define USBHS_USB_USB_CTRL_UD_PHY_SUSPENDM      USBHS_USB_USB_CTRL_UD_PHY_SUSPENDM_Msk
#define USBHS_USB_USB_CTRL_UD_DMA_EN_Pos        4U
#define USBHS_USB_USB_CTRL_UD_DMA_EN_Msk        (0x1U << USBHS_USB_USB_CTRL_UD_DMA_EN_Pos)
#define USBHS_USB_USB_CTRL_UD_DMA_EN            USBHS_USB_USB_CTRL_UD_DMA_EN_Msk
#define USBHS_USB_USB_CTRL_UD_DEV_EN_Pos        5U
#define USBHS_USB_USB_CTRL_UD_DEV_EN_Msk        (0x1U << USBHS_USB_USB_CTRL_UD_DEV_EN_Pos)
#define USBHS_USB_USB_CTRL_UD_DEV_EN            USBHS_USB_USB_CTRL_UD_DEV_EN_Msk
#define USBHS_USB_USB_CTRL_UD_LPM_EN_Pos        7U
#define USBHS_USB_USB_CTRL_UD_LPM_EN_Msk        (0x1U << USBHS_USB_USB_CTRL_UD_LPM_EN_Pos)
#define USBHS_USB_USB_CTRL_UD_LPM_EN            USBHS_USB_USB_CTRL_UD_LPM_EN_Msk

/* USBHS_USB_USB_BASE_MODE */
#define USBHS_USB_USB_BASE_MODE_UD_SPEED_TYPE_Pos 0U
#define USBHS_USB_USB_BASE_MODE_UD_SPEED_TYPE_Msk (0x3U << USBHS_USB_USB_BASE_MODE_UD_SPEED_TYPE_Pos)
#define USBHS_USB_USB_BASE_MODE_UD_SPEED_TYPE   USBHS_USB_USB_BASE_MODE_UD_SPEED_TYPE_Msk

/* USBHS_USB_USB_INT_EN */
#define USBHS_USB_USB_INT_EN_UDIE_BUS_RST_Pos   0U
#define USBHS_USB_USB_INT_EN_UDIE_BUS_RST_Msk   (0x1U << USBHS_USB_USB_INT_EN_UDIE_BUS_RST_Pos)
#define USBHS_USB_USB_INT_EN_UDIE_BUS_RST       USBHS_USB_USB_INT_EN_UDIE_BUS_RST_Msk
#define USBHS_USB_USB_INT_EN_UDIE_SUSPEND_Pos   1U
#define USBHS_USB_USB_INT_EN_UDIE_SUSPEND_Msk   (0x1U << USBHS_USB_USB_INT_EN_UDIE_SUSPEND_Pos)
#define USBHS_USB_USB_INT_EN_UDIE_SUSPEND       USBHS_USB_USB_INT_EN_UDIE_SUSPEND_Msk
#define USBHS_USB_USB_INT_EN_UDIE_BUS_SLEEP_Pos 2U
#define USBHS_USB_USB_INT_EN_UDIE_BUS_SLEEP_Msk (0x1U << USBHS_USB_USB_INT_EN_UDIE_BUS_SLEEP_Pos)
#define USBHS_USB_USB_INT_EN_UDIE_BUS_SLEEP     USBHS_USB_USB_INT_EN_UDIE_BUS_SLEEP_Msk
#define USBHS_USB_USB_INT_EN_UDIE_LPM_ACT_Pos   3U
#define USBHS_USB_USB_INT_EN_UDIE_LPM_ACT_Msk   (0x1U << USBHS_USB_USB_INT_EN_UDIE_LPM_ACT_Pos)
#define USBHS_USB_USB_INT_EN_UDIE_LPM_ACT       USBHS_USB_USB_INT_EN_UDIE_LPM_ACT_Msk
#define USBHS_USB_USB_INT_EN_UDIE_TRANSFER_Pos  4U
#define USBHS_USB_USB_INT_EN_UDIE_TRANSFER_Msk  (0x1U << USBHS_USB_USB_INT_EN_UDIE_TRANSFER_Pos)
#define USBHS_USB_USB_INT_EN_UDIE_TRANSFER      USBHS_USB_USB_INT_EN_UDIE_TRANSFER_Msk
#define USBHS_USB_USB_INT_EN_UDIE_SOF_ACT_Pos   5U
#define USBHS_USB_USB_INT_EN_UDIE_SOF_ACT_Msk   (0x1U << USBHS_USB_USB_INT_EN_UDIE_SOF_ACT_Pos)
#define USBHS_USB_USB_INT_EN_UDIE_SOF_ACT       USBHS_USB_USB_INT_EN_UDIE_SOF_ACT_Msk
#define USBHS_USB_USB_INT_EN_UDIE_LINK_RDY_Pos  6U
#define USBHS_USB_USB_INT_EN_UDIE_LINK_RDY_Msk  (0x1U << USBHS_USB_USB_INT_EN_UDIE_LINK_RDY_Pos)
#define USBHS_USB_USB_INT_EN_UDIE_LINK_RDY      USBHS_USB_USB_INT_EN_UDIE_LINK_RDY_Msk
#define USBHS_USB_USB_INT_EN_UDIE_FIFO_OVER_Pos 7U
#define USBHS_USB_USB_INT_EN_UDIE_FIFO_OVER_Msk (0x1U << USBHS_USB_USB_INT_EN_UDIE_FIFO_OVER_Pos)
#define USBHS_USB_USB_INT_EN_UDIE_FIFO_OVER     USBHS_USB_USB_INT_EN_UDIE_FIFO_OVER_Msk

/* USBHS_USB_USB_DEV_AD */
#define USBHS_USB_USB_DEV_AD_MASK_USB_ADDR_Pos  0U
#define USBHS_USB_USB_DEV_AD_MASK_USB_ADDR_Msk  (0x7FU << USBHS_USB_USB_DEV_AD_MASK_USB_ADDR_Pos)
#define USBHS_USB_USB_DEV_AD_MASK_USB_ADDR      USBHS_USB_USB_DEV_AD_MASK_USB_ADDR_Msk

/* USBHS_USB_USB_WAKE_CTRL */
#define USBHS_USB_USB_WAKE_CTRL_UD_REMOTE_WKUP_Pos 0U
#define USBHS_USB_USB_WAKE_CTRL_UD_REMOTE_WKUP_Msk (0x1U << USBHS_USB_USB_WAKE_CTRL_UD_REMOTE_WKUP_Pos)
#define USBHS_USB_USB_WAKE_CTRL_UD_REMOTE_WKUP  USBHS_USB_USB_WAKE_CTRL_UD_REMOTE_WKUP_Msk

/* USBHS_USB_USB_TEST_MODE */
#define USBHS_USB_USB_TEST_MODE_UD_TEST_J_Pos   0U
#define USBHS_USB_USB_TEST_MODE_UD_TEST_J_Msk   (0x1U << USBHS_USB_USB_TEST_MODE_UD_TEST_J_Pos)
#define USBHS_USB_USB_TEST_MODE_UD_TEST_J       USBHS_USB_USB_TEST_MODE_UD_TEST_J_Msk
#define USBHS_USB_USB_TEST_MODE_UD_TEST_K_Pos   1U
#define USBHS_USB_USB_TEST_MODE_UD_TEST_K_Msk   (0x1U << USBHS_USB_USB_TEST_MODE_UD_TEST_K_Pos)
#define USBHS_USB_USB_TEST_MODE_UD_TEST_K       USBHS_USB_USB_TEST_MODE_UD_TEST_K_Msk
#define USBHS_USB_USB_TEST_MODE_UD_TEST_PKT_Pos 2U
#define USBHS_USB_USB_TEST_MODE_UD_TEST_PKT_Msk (0x1U << USBHS_USB_USB_TEST_MODE_UD_TEST_PKT_Pos)
#define USBHS_USB_USB_TEST_MODE_UD_TEST_PKT     USBHS_USB_USB_TEST_MODE_UD_TEST_PKT_Msk
#define USBHS_USB_USB_TEST_MODE_UD_TEST_SE0NAK_Pos 3U
#define USBHS_USB_USB_TEST_MODE_UD_TEST_SE0NAK_Msk (0x1U << USBHS_USB_USB_TEST_MODE_UD_TEST_SE0NAK_Pos)
#define USBHS_USB_USB_TEST_MODE_UD_TEST_SE0NAK  USBHS_USB_USB_TEST_MODE_UD_TEST_SE0NAK_Msk
#define USBHS_USB_USB_TEST_MODE_UD_TEST_EN_Pos  7U
#define USBHS_USB_USB_TEST_MODE_UD_TEST_EN_Msk  (0x1U << USBHS_USB_USB_TEST_MODE_UD_TEST_EN_Pos)
#define USBHS_USB_USB_TEST_MODE_UD_TEST_EN      USBHS_USB_USB_TEST_MODE_UD_TEST_EN_Msk

/* USBHS_USB_USB_LPM_DATA */
#define USBHS_USB_USB_LPM_DATA_UD_LPM_DATA_Pos  0U
#define USBHS_USB_USB_LPM_DATA_UD_LPM_DATA_Msk  (0x7FFU << USBHS_USB_USB_LPM_DATA_UD_LPM_DATA_Pos)
#define USBHS_USB_USB_LPM_DATA_UD_LPM_DATA      USBHS_USB_USB_LPM_DATA_UD_LPM_DATA_Msk
#define USBHS_USB_USB_LPM_DATA_UD_LPM_BUSY_Pos  15U
#define USBHS_USB_USB_LPM_DATA_UD_LPM_BUSY_Msk  (0x1U << USBHS_USB_USB_LPM_DATA_UD_LPM_BUSY_Pos)
#define USBHS_USB_USB_LPM_DATA_UD_LPM_BUSY      USBHS_USB_USB_LPM_DATA_UD_LPM_BUSY_Msk

/* USBHS_USB_USB_INT_FG */
#define USBHS_USB_USB_INT_FG_UDIF_BUS_RST_Pos   0U
#define USBHS_USB_USB_INT_FG_UDIF_BUS_RST_Msk   (0x1U << USBHS_USB_USB_INT_FG_UDIF_BUS_RST_Pos)
#define USBHS_USB_USB_INT_FG_UDIF_BUS_RST       USBHS_USB_USB_INT_FG_UDIF_BUS_RST_Msk
#define USBHS_USB_USB_INT_FG_UDIF_SUSPEND_Pos   1U
#define USBHS_USB_USB_INT_FG_UDIF_SUSPEND_Msk   (0x1U << USBHS_USB_USB_INT_FG_UDIF_SUSPEND_Pos)
#define USBHS_USB_USB_INT_FG_UDIF_SUSPEND       USBHS_USB_USB_INT_FG_UDIF_SUSPEND_Msk
#define USBHS_USB_USB_INT_FG_UDIF_BUS_SLEEP_Pos 2U
#define USBHS_USB_USB_INT_FG_UDIF_BUS_SLEEP_Msk (0x1U << USBHS_USB_USB_INT_FG_UDIF_BUS_SLEEP_Pos)
#define USBHS_USB_USB_INT_FG_UDIF_BUS_SLEEP     USBHS_USB_USB_INT_FG_UDIF_BUS_SLEEP_Msk
#define USBHS_USB_USB_INT_FG_UDIF_LPM_ACT_Pos   3U
#define USBHS_USB_USB_INT_FG_UDIF_LPM_ACT_Msk   (0x1U << USBHS_USB_USB_INT_FG_UDIF_LPM_ACT_Pos)
#define USBHS_USB_USB_INT_FG_UDIF_LPM_ACT       USBHS_USB_USB_INT_FG_UDIF_LPM_ACT_Msk
#define USBHS_USB_USB_INT_FG_UDIF_RTX_ACT_Pos   4U
#define USBHS_USB_USB_INT_FG_UDIF_RTX_ACT_Msk   (0x1U << USBHS_USB_USB_INT_FG_UDIF_RTX_ACT_Pos)
#define USBHS_USB_USB_INT_FG_UDIF_RTX_ACT       USBHS_USB_USB_INT_FG_UDIF_RTX_ACT_Msk
#define USBHS_USB_USB_INT_FG_UDIF_RX_SOF_Pos    5U
#define USBHS_USB_USB_INT_FG_UDIF_RX_SOF_Msk    (0x1U << USBHS_USB_USB_INT_FG_UDIF_RX_SOF_Pos)
#define USBHS_USB_USB_INT_FG_UDIF_RX_SOF        USBHS_USB_USB_INT_FG_UDIF_RX_SOF_Msk
#define USBHS_USB_USB_INT_FG_UDIF_LINK_RDY_Pos  6U
#define USBHS_USB_USB_INT_FG_UDIF_LINK_RDY_Msk  (0x1U << USBHS_USB_USB_INT_FG_UDIF_LINK_RDY_Pos)
#define USBHS_USB_USB_INT_FG_UDIF_LINK_RDY      USBHS_USB_USB_INT_FG_UDIF_LINK_RDY_Msk
#define USBHS_USB_USB_INT_FG_UDIF_FIFO_OV_Pos   7U
#define USBHS_USB_USB_INT_FG_UDIF_FIFO_OV_Msk   (0x1U << USBHS_USB_USB_INT_FG_UDIF_FIFO_OV_Pos)
#define USBHS_USB_USB_INT_FG_UDIF_FIFO_OV       USBHS_USB_USB_INT_FG_UDIF_FIFO_OV_Msk

/* USBHS_USB_USB_INT_ST */
#define USBHS_USB_USB_INT_ST_UDIS_EP_ID_MASK_Pos 0U
#define USBHS_USB_USB_INT_ST_UDIS_EP_ID_MASK_Msk (0x7U << USBHS_USB_USB_INT_ST_UDIS_EP_ID_MASK_Pos)
#define USBHS_USB_USB_INT_ST_UDIS_EP_ID_MASK    USBHS_USB_USB_INT_ST_UDIS_EP_ID_MASK_Msk
#define USBHS_USB_USB_INT_ST_UDIS_EP_DIR_Pos    4U
#define USBHS_USB_USB_INT_ST_UDIS_EP_DIR_Msk    (0x1U << USBHS_USB_USB_INT_ST_UDIS_EP_DIR_Pos)
#define USBHS_USB_USB_INT_ST_UDIS_EP_DIR        USBHS_USB_USB_INT_ST_UDIS_EP_DIR_Msk

/* USBHS_USB_USB_MIS_ST */
#define USBHS_USB_USB_MIS_ST_UDMS_READY_Pos     0U
#define USBHS_USB_USB_MIS_ST_UDMS_READY_Msk     (0x1U << USBHS_USB_USB_MIS_ST_UDMS_READY_Pos)
#define USBHS_USB_USB_MIS_ST_UDMS_READY         USBHS_USB_USB_MIS_ST_UDMS_READY_Msk
#define USBHS_USB_USB_MIS_ST_UDMS_SUSPEND_Pos   1U
#define USBHS_USB_USB_MIS_ST_UDMS_SUSPEND_Msk   (0x1U << USBHS_USB_USB_MIS_ST_UDMS_SUSPEND_Pos)
#define USBHS_USB_USB_MIS_ST_UDMS_SUSPEND       USBHS_USB_USB_MIS_ST_UDMS_SUSPEND_Msk
#define USBHS_USB_USB_MIS_ST_UDMS_SLEEP_Pos     2U
#define USBHS_USB_USB_MIS_ST_UDMS_SLEEP_Msk     (0x1U << USBHS_USB_USB_MIS_ST_UDMS_SLEEP_Pos)
#define USBHS_USB_USB_MIS_ST_UDMS_SLEEP         USBHS_USB_USB_MIS_ST_UDMS_SLEEP_Msk
#define USBHS_USB_USB_MIS_ST_UDMS_SIE_FREE_Pos  3U
#define USBHS_USB_USB_MIS_ST_UDMS_SIE_FREE_Msk  (0x1U << USBHS_USB_USB_MIS_ST_UDMS_SIE_FREE_Pos)
#define USBHS_USB_USB_MIS_ST_UDMS_SIE_FREE      USBHS_USB_USB_MIS_ST_UDMS_SIE_FREE_Msk
#define USBHS_USB_USB_MIS_ST_UDMS_SUSP_REQ_Pos  4U
#define USBHS_USB_USB_MIS_ST_UDMS_SUSP_REQ_Msk  (0x1U << USBHS_USB_USB_MIS_ST_UDMS_SUSP_REQ_Pos)
#define USBHS_USB_USB_MIS_ST_UDMS_SUSP_REQ      USBHS_USB_USB_MIS_ST_UDMS_SUSP_REQ_Msk
#define USBHS_USB_USB_MIS_ST_UDMS_HS_MOD_Pos    7U
#define USBHS_USB_USB_MIS_ST_UDMS_HS_MOD_Msk    (0x1U << USBHS_USB_USB_MIS_ST_UDMS_HS_MOD_Pos)
#define USBHS_USB_USB_MIS_ST_UDMS_HS_MOD        USBHS_USB_USB_MIS_ST_UDMS_HS_MOD_Msk

/* USBHS_USB_USB_FRAM_NO */
#define USBHS_USB_USB_FRAM_NO_UD_FRAME_NO_Pos   0U
#define USBHS_USB_USB_FRAM_NO_UD_FRAME_NO_Msk   (0x7FFU << USBHS_USB_USB_FRAM_NO_UD_FRAME_NO_Pos)
#define USBHS_USB_USB_FRAM_NO_UD_FRAME_NO       USBHS_USB_USB_FRAM_NO_UD_FRAME_NO_Msk
#define USBHS_USB_USB_FRAM_NO_UD_MFRAME_NO_Pos  13U
#define USBHS_USB_USB_FRAM_NO_UD_MFRAME_NO_Msk  (0x7U << USBHS_USB_USB_FRAM_NO_UD_MFRAME_NO_Pos)
#define USBHS_USB_USB_FRAM_NO_UD_MFRAME_NO      USBHS_USB_USB_FRAM_NO_UD_MFRAME_NO_Msk

/* USBHS_USB_USB_BUS */
#define USBHS_USB_USB_BUS_USB_WAKEUP_Pos        0U
#define USBHS_USB_USB_BUS_USB_WAKEUP_Msk        (0x1U << USBHS_USB_USB_BUS_USB_WAKEUP_Pos)
#define USBHS_USB_USB_BUS_USB_WAKEUP            USBHS_USB_USB_BUS_USB_WAKEUP_Msk
#define USBHS_USB_USB_BUS_USB_DP_ST_Pos         2U
#define USBHS_USB_USB_BUS_USB_DP_ST_Msk         (0x1U << USBHS_USB_USB_BUS_USB_DP_ST_Pos)
#define USBHS_USB_USB_BUS_USB_DP_ST             USBHS_USB_USB_BUS_USB_DP_ST_Msk
#define USBHS_USB_USB_BUS_USB_DM_ST_Pos         3U
#define USBHS_USB_USB_BUS_USB_DM_ST_Msk         (0x1U << USBHS_USB_USB_BUS_USB_DM_ST_Pos)
#define USBHS_USB_USB_BUS_USB_DM_ST             USBHS_USB_USB_BUS_USB_DM_ST_Msk

/* USB_DEVICE_UEP_TX_EN */
#define USB_DEVICE_UEP_TX_EN_UEP_TX_EN_Pos      0U
#define USB_DEVICE_UEP_TX_EN_UEP_TX_EN_Msk      (0xFFFFU << USB_DEVICE_UEP_TX_EN_UEP_TX_EN_Pos)
#define USB_DEVICE_UEP_TX_EN_UEP_TX_EN          USB_DEVICE_UEP_TX_EN_UEP_TX_EN_Msk

/* USB_DEVICE_UEP_RX_EN */
#define USB_DEVICE_UEP_RX_EN_UEP_RX_EN_Pos      0U
#define USB_DEVICE_UEP_RX_EN_UEP_RX_EN_Msk      (0xFFFFU << USB_DEVICE_UEP_RX_EN_UEP_RX_EN_Pos)
#define USB_DEVICE_UEP_RX_EN_UEP_RX_EN          USB_DEVICE_UEP_RX_EN_UEP_RX_EN_Msk

/* USB_DEVICE_UEP_T_TOG_AUTO */
#define USB_DEVICE_UEP_T_TOG_AUTO_UEP_T_TOG_AUTO_Pos 1U
#define USB_DEVICE_UEP_T_TOG_AUTO_UEP_T_TOG_AUTO_Msk (0x7FU << USB_DEVICE_UEP_T_TOG_AUTO_UEP_T_TOG_AUTO_Pos)
#define USB_DEVICE_UEP_T_TOG_AUTO_UEP_T_TOG_AUTO USB_DEVICE_UEP_T_TOG_AUTO_UEP_T_TOG_AUTO_Msk

/* USB_DEVICE_UEP_R_TOG_AUTO */
#define USB_DEVICE_UEP_R_TOG_AUTO_UEP_R_TOG_AUTO_Pos 1U
#define USB_DEVICE_UEP_R_TOG_AUTO_UEP_R_TOG_AUTO_Msk (0x7FU << USB_DEVICE_UEP_R_TOG_AUTO_UEP_R_TOG_AUTO_Pos)
#define USB_DEVICE_UEP_R_TOG_AUTO_UEP_R_TOG_AUTO USB_DEVICE_UEP_R_TOG_AUTO_UEP_R_TOG_AUTO_Msk

/* USB_DEVICE_UEP_T_BURST */
#define USB_DEVICE_UEP_T_BURST_UEP_T_BURST_EN_Pos 0U
#define USB_DEVICE_UEP_T_BURST_UEP_T_BURST_EN_Msk (0xFFU << USB_DEVICE_UEP_T_BURST_UEP_T_BURST_EN_Pos)
#define USB_DEVICE_UEP_T_BURST_UEP_T_BURST_EN   USB_DEVICE_UEP_T_BURST_UEP_T_BURST_EN_Msk

/* USB_DEVICE_UEP_T_BURST_MODE */
#define USB_DEVICE_UEP_T_BURST_MODE_UEP_T_BURST_MODE_Pos 0U
#define USB_DEVICE_UEP_T_BURST_MODE_UEP_T_BURST_MODE_Msk (0xFFU << USB_DEVICE_UEP_T_BURST_MODE_UEP_T_BURST_MODE_Pos)
#define USB_DEVICE_UEP_T_BURST_MODE_UEP_T_BURST_MODE USB_DEVICE_UEP_T_BURST_MODE_UEP_T_BURST_MODE_Msk

/* USB_DEVICE_UEP_R_BURST */
#define USB_DEVICE_UEP_R_BURST_UEP_R_BURST_EN_Pos 0U
#define USB_DEVICE_UEP_R_BURST_UEP_R_BURST_EN_Msk (0xFFU << USB_DEVICE_UEP_R_BURST_UEP_R_BURST_EN_Pos)
#define USB_DEVICE_UEP_R_BURST_UEP_R_BURST_EN   USB_DEVICE_UEP_R_BURST_UEP_R_BURST_EN_Msk

/* USB_DEVICE_UEP_R_RES_MODE */
#define USB_DEVICE_UEP_R_RES_MODE_UEP_R_RES_MODE_Pos 0U
#define USB_DEVICE_UEP_R_RES_MODE_UEP_R_RES_MODE_Msk (0xFFU << USB_DEVICE_UEP_R_RES_MODE_UEP_R_RES_MODE_Pos)
#define USB_DEVICE_UEP_R_RES_MODE_UEP_R_RES_MODE USB_DEVICE_UEP_R_RES_MODE_UEP_R_RES_MODE_Msk

/* USB_DEVICE_UEP_AF_MODE */
#define USB_DEVICE_UEP_AF_MODE_UEP_T_AF_Pos     1U
#define USB_DEVICE_UEP_AF_MODE_UEP_T_AF_Msk     (0x7FU << USB_DEVICE_UEP_AF_MODE_UEP_T_AF_Pos)
#define USB_DEVICE_UEP_AF_MODE_UEP_T_AF         USB_DEVICE_UEP_AF_MODE_UEP_T_AF_Msk

/* USB_DEVICE_UEP0_DMA */
#define USB_DEVICE_UEP0_DMA_UEP0_DMA_Pos        0U
#define USB_DEVICE_UEP0_DMA_UEP0_DMA_Msk        (0xFFFFFFFFU << USB_DEVICE_UEP0_DMA_UEP0_DMA_Pos)
#define USB_DEVICE_UEP0_DMA_UEP0_DMA            USB_DEVICE_UEP0_DMA_UEP0_DMA_Msk

/* USB_DEVICE_UEP_RX_DMA */
#define USB_DEVICE_UEP_RX_DMA_UEP_RX_DMA_Pos    0U
#define USB_DEVICE_UEP_RX_DMA_UEP_RX_DMA_Msk    (0xFFFFFFFFU << USB_DEVICE_UEP_RX_DMA_UEP_RX_DMA_Pos)
#define USB_DEVICE_UEP_RX_DMA_UEP_RX_DMA        USB_DEVICE_UEP_RX_DMA_UEP_RX_DMA_Msk

/* USB_DEVICE_UEP_TX_DMA */
#define USB_DEVICE_UEP_TX_DMA_UEP_TX_DMA_Pos    0U
#define USB_DEVICE_UEP_TX_DMA_UEP_TX_DMA_Msk    (0xFFFFFFFFU << USB_DEVICE_UEP_TX_DMA_UEP_TX_DMA_Pos)
#define USB_DEVICE_UEP_TX_DMA_UEP_TX_DMA        USB_DEVICE_UEP_TX_DMA_UEP_TX_DMA_Msk

/* USB_DEVICE_UEP0_MAX_LEN */
#define USB_DEVICE_UEP0_MAX_LEN_UEP0_MAX_LEN_Pos 0U
#define USB_DEVICE_UEP0_MAX_LEN_UEP0_MAX_LEN_Msk (0x7FU << USB_DEVICE_UEP0_MAX_LEN_UEP0_MAX_LEN_Pos)
#define USB_DEVICE_UEP0_MAX_LEN_UEP0_MAX_LEN    USB_DEVICE_UEP0_MAX_LEN_UEP0_MAX_LEN_Msk

/* USB_DEVICE_UEP_MAX_LEN */
#define USB_DEVICE_UEP_MAX_LEN_UEP_MAX_LEN_Pos  0U
#define USB_DEVICE_UEP_MAX_LEN_UEP_MAX_LEN_Msk  (0x7FFU << USB_DEVICE_UEP_MAX_LEN_UEP_MAX_LEN_Pos)
#define USB_DEVICE_UEP_MAX_LEN_UEP_MAX_LEN      USB_DEVICE_UEP_MAX_LEN_UEP_MAX_LEN_Msk

/* USB_DEVICE_UEP0_RX_LEN */
#define USB_DEVICE_UEP0_RX_LEN_UEP0_RX_LEN_Pos  0U
#define USB_DEVICE_UEP0_RX_LEN_UEP0_RX_LEN_Msk  (0x7FU << USB_DEVICE_UEP0_RX_LEN_UEP0_RX_LEN_Pos)
#define USB_DEVICE_UEP0_RX_LEN_UEP0_RX_LEN      USB_DEVICE_UEP0_RX_LEN_UEP0_RX_LEN_Msk

/* USB_DEVICE_UEP_RX_LEN */
#define USB_DEVICE_UEP_RX_LEN_UEP_RX_LEN_Pos    0U
#define USB_DEVICE_UEP_RX_LEN_UEP_RX_LEN_Msk    (0xFFFFU << USB_DEVICE_UEP_RX_LEN_UEP_RX_LEN_Pos)
#define USB_DEVICE_UEP_RX_LEN_UEP_RX_LEN        USB_DEVICE_UEP_RX_LEN_UEP_RX_LEN_Msk

/* USB_DEVICE_UEP_R_SIZE */
#define USB_DEVICE_UEP_R_SIZE_UEP_R_SIZE_Pos    0U
#define USB_DEVICE_UEP_R_SIZE_UEP_R_SIZE_Msk    (0xFFFFU << USB_DEVICE_UEP_R_SIZE_UEP_R_SIZE_Pos)
#define USB_DEVICE_UEP_R_SIZE_UEP_R_SIZE        USB_DEVICE_UEP_R_SIZE_UEP_R_SIZE_Msk

/* USB_DEVICE_UEP0_T_LEN */
#define USB_DEVICE_UEP0_T_LEN_UEP0_T_LEN_Pos    0U
#define USB_DEVICE_UEP0_T_LEN_UEP0_T_LEN_Msk    (0x7FU << USB_DEVICE_UEP0_T_LEN_UEP0_T_LEN_Pos)
#define USB_DEVICE_UEP0_T_LEN_UEP0_T_LEN        USB_DEVICE_UEP0_T_LEN_UEP0_T_LEN_Msk

/* USB_DEVICE_UEP0_TX_CTRL */
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_RES_MASK_Pos 0U
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_RES_MASK_Msk (0x3U << USB_DEVICE_UEP0_TX_CTRL_UEP_T_RES_MASK_Pos)
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_RES_MASK  USB_DEVICE_UEP0_TX_CTRL_UEP_T_RES_MASK_Msk
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_TOG_MASK_Pos 2U
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_TOG_MASK_Msk (0x1U << USB_DEVICE_UEP0_TX_CTRL_UEP_T_TOG_MASK_Pos)
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_TOG_MASK  USB_DEVICE_UEP0_TX_CTRL_UEP_T_TOG_MASK_Msk
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_NAK_ACT_Pos 6U
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_NAK_ACT_Msk (0x1U << USB_DEVICE_UEP0_TX_CTRL_UEP_T_NAK_ACT_Pos)
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_NAK_ACT   USB_DEVICE_UEP0_TX_CTRL_UEP_T_NAK_ACT_Msk
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_DONE_Pos  7U
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_DONE_Msk  (0x1U << USB_DEVICE_UEP0_TX_CTRL_UEP_T_DONE_Pos)
#define USB_DEVICE_UEP0_TX_CTRL_UEP_T_DONE      USB_DEVICE_UEP0_TX_CTRL_UEP_T_DONE_Msk

/* USB_DEVICE_UEP0_RX_CTRL */
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_RES_MASK_Pos 0U
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_RES_MASK_Msk (0x3U << USB_DEVICE_UEP0_RX_CTRL_UEP_R_RES_MASK_Pos)
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_RES_MASK  USB_DEVICE_UEP0_RX_CTRL_UEP_R_RES_MASK_Msk
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_TOG_MASK_Pos 2U
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_TOG_MASK_Msk (0x1U << USB_DEVICE_UEP0_RX_CTRL_UEP_R_TOG_MASK_Pos)
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_TOG_MASK  USB_DEVICE_UEP0_RX_CTRL_UEP_R_TOG_MASK_Msk
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_SETUP_IS_Pos 3U
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_SETUP_IS_Msk (0x1U << USB_DEVICE_UEP0_RX_CTRL_UEP_R_SETUP_IS_Pos)
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_SETUP_IS  USB_DEVICE_UEP0_RX_CTRL_UEP_R_SETUP_IS_Msk
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_TOG_MATCH_Pos 4U
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_TOG_MATCH_Msk (0x1U << USB_DEVICE_UEP0_RX_CTRL_UEP_R_TOG_MATCH_Pos)
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_TOG_MATCH USB_DEVICE_UEP0_RX_CTRL_UEP_R_TOG_MATCH_Msk
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_NAK_TOG_Pos 5U
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_NAK_TOG_Msk (0x1U << USB_DEVICE_UEP0_RX_CTRL_UEP_R_NAK_TOG_Pos)
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_NAK_TOG   USB_DEVICE_UEP0_RX_CTRL_UEP_R_NAK_TOG_Msk
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_NAK_ACT_Pos 6U
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_NAK_ACT_Msk (0x1U << USB_DEVICE_UEP0_RX_CTRL_UEP_R_NAK_ACT_Pos)
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_NAK_ACT   USB_DEVICE_UEP0_RX_CTRL_UEP_R_NAK_ACT_Msk
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_DONE_Pos  7U
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_DONE_Msk  (0x1U << USB_DEVICE_UEP0_RX_CTRL_UEP_R_DONE_Pos)
#define USB_DEVICE_UEP0_RX_CTRL_UEP_R_DONE      USB_DEVICE_UEP0_RX_CTRL_UEP_R_DONE_Msk

/* USB_DEVICE_UEP_T_LEN */
#define USB_DEVICE_UEP_T_LEN_UEP_T_LEN_Pos      0U
#define USB_DEVICE_UEP_T_LEN_UEP_T_LEN_Msk      (0xFFFFU << USB_DEVICE_UEP_T_LEN_UEP_T_LEN_Pos)
#define USB_DEVICE_UEP_T_LEN_UEP_T_LEN          USB_DEVICE_UEP_T_LEN_UEP_T_LEN_Msk

/* USB_DEVICE_UEP_TX_CTRL */
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_RES_MASK_Pos 0U
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_RES_MASK_Msk (0x3U << USB_DEVICE_UEP_TX_CTRL_UEP_T_RES_MASK_Pos)
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_RES_MASK   USB_DEVICE_UEP_TX_CTRL_UEP_T_RES_MASK_Msk
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_TOG_MASK_Pos 2U
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_TOG_MASK_Msk (0x3U << USB_DEVICE_UEP_TX_CTRL_UEP_T_TOG_MASK_Pos)
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_TOG_MASK   USB_DEVICE_UEP_TX_CTRL_UEP_T_TOG_MASK_Msk
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_NAK_ACT_Pos 6U
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_NAK_ACT_Msk (0x1U << USB_DEVICE_UEP_TX_CTRL_UEP_T_NAK_ACT_Pos)
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_NAK_ACT    USB_DEVICE_UEP_TX_CTRL_UEP_T_NAK_ACT_Msk
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_DONE_Pos   7U
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_DONE_Msk   (0x1U << USB_DEVICE_UEP_TX_CTRL_UEP_T_DONE_Pos)
#define USB_DEVICE_UEP_TX_CTRL_UEP_T_DONE       USB_DEVICE_UEP_TX_CTRL_UEP_T_DONE_Msk

/* USB_DEVICE_UEP_RX_CTRL */
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_RES_MASK_Pos 0U
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_RES_MASK_Msk (0x3U << USB_DEVICE_UEP_RX_CTRL_UEP_R_RES_MASK_Pos)
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_RES_MASK   USB_DEVICE_UEP_RX_CTRL_UEP_R_RES_MASK_Msk
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_TOG_MASK_Pos 2U
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_TOG_MASK_Msk (0x3U << USB_DEVICE_UEP_RX_CTRL_UEP_R_TOG_MASK_Pos)
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_TOG_MASK   USB_DEVICE_UEP_RX_CTRL_UEP_R_TOG_MASK_Msk
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_TOG_MATCH_Pos 4U
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_TOG_MATCH_Msk (0x1U << USB_DEVICE_UEP_RX_CTRL_UEP_R_TOG_MATCH_Pos)
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_TOG_MATCH  USB_DEVICE_UEP_RX_CTRL_UEP_R_TOG_MATCH_Msk
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_NAK_TOG_Pos 5U
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_NAK_TOG_Msk (0x1U << USB_DEVICE_UEP_RX_CTRL_UEP_R_NAK_TOG_Pos)
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_NAK_TOG    USB_DEVICE_UEP_RX_CTRL_UEP_R_NAK_TOG_Msk
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_NAK_ACT_Pos 6U
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_NAK_ACT_Msk (0x1U << USB_DEVICE_UEP_RX_CTRL_UEP_R_NAK_ACT_Pos)
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_NAK_ACT    USB_DEVICE_UEP_RX_CTRL_UEP_R_NAK_ACT_Msk
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_DONE_Pos   7U
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_DONE_Msk   (0x1U << USB_DEVICE_UEP_RX_CTRL_UEP_R_DONE_Pos)
#define USB_DEVICE_UEP_RX_CTRL_UEP_R_DONE       USB_DEVICE_UEP_RX_CTRL_UEP_R_DONE_Msk

/* USB_DEVICE_UEP_T_ISO */
#define USB_DEVICE_UEP_T_ISO_UEP_T_ISO_EN_Pos(n) (1U + ((n) * 1U))
#define USB_DEVICE_UEP_T_ISO_UEP_T_ISO_EN_Msk(n) (0x1U << USB_DEVICE_UEP_T_ISO_UEP_T_ISO_EN_Pos(n))

/* USB_DEVICE_UEP_R_ISO */
#define USB_DEVICE_UEP_R_ISO_UEP_R_ISO_EN_Pos(n) (1U + ((n) * 1U))
#define USB_DEVICE_UEP_R_ISO_UEP_R_ISO_EN_Msk(n) (0x1U << USB_DEVICE_UEP_R_ISO_UEP_R_ISO_EN_Pos(n))

/* USB_HOST_UH_CFG */
#define USB_HOST_UH_CFG_UH_RST_LINK_Pos         0U
#define USB_HOST_UH_CFG_UH_RST_LINK_Msk         (0x1U << USB_HOST_UH_CFG_UH_RST_LINK_Pos)
#define USB_HOST_UH_CFG_UH_RST_LINK             USB_HOST_UH_CFG_UH_RST_LINK_Msk
#define USB_HOST_UH_CFG_UH_RST_SIE_Pos          1U
#define USB_HOST_UH_CFG_UH_RST_SIE_Msk          (0x1U << USB_HOST_UH_CFG_UH_RST_SIE_Pos)
#define USB_HOST_UH_CFG_UH_RST_SIE              USB_HOST_UH_CFG_UH_RST_SIE_Msk
#define USB_HOST_UH_CFG_UH_CLR_ALL_Pos          2U
#define USB_HOST_UH_CFG_UH_CLR_ALL_Msk          (0x1U << USB_HOST_UH_CFG_UH_CLR_ALL_Pos)
#define USB_HOST_UH_CFG_UH_CLR_ALL              USB_HOST_UH_CFG_UH_CLR_ALL_Msk
#define USB_HOST_UH_CFG_UH_PHY_SUSPENDM_Pos     3U
#define USB_HOST_UH_CFG_UH_PHY_SUSPENDM_Msk     (0x1U << USB_HOST_UH_CFG_UH_PHY_SUSPENDM_Pos)
#define USB_HOST_UH_CFG_UH_PHY_SUSPENDM         USB_HOST_UH_CFG_UH_PHY_SUSPENDM_Msk
#define USB_HOST_UH_CFG_UH_DMA_EN_Pos           4U
#define USB_HOST_UH_CFG_UH_DMA_EN_Msk           (0x1U << USB_HOST_UH_CFG_UH_DMA_EN_Pos)
#define USB_HOST_UH_CFG_UH_DMA_EN               USB_HOST_UH_CFG_UH_DMA_EN_Msk
#define USB_HOST_UH_CFG_UH_SOF_EN_Pos           5U
#define USB_HOST_UH_CFG_UH_SOF_EN_Msk           (0x1U << USB_HOST_UH_CFG_UH_SOF_EN_Pos)
#define USB_HOST_UH_CFG_UH_SOF_EN               USB_HOST_UH_CFG_UH_SOF_EN_Msk
#define USB_HOST_UH_CFG_UH_FORCE_FS_Pos         6U
#define USB_HOST_UH_CFG_UH_FORCE_FS_Msk         (0x1U << USB_HOST_UH_CFG_UH_FORCE_FS_Pos)
#define USB_HOST_UH_CFG_UH_FORCE_FS             USB_HOST_UH_CFG_UH_FORCE_FS_Msk
#define USB_HOST_UH_CFG_UH_LPM_EN_Pos           7U
#define USB_HOST_UH_CFG_UH_LPM_EN_Msk           (0x1U << USB_HOST_UH_CFG_UH_LPM_EN_Pos)
#define USB_HOST_UH_CFG_UH_LPM_EN               USB_HOST_UH_CFG_UH_LPM_EN_Msk

/* USB_HOST_UH_INT_EN */
#define USB_HOST_UH_INT_EN_UHIE_WKUP_ACT_Pos    2U
#define USB_HOST_UH_INT_EN_UHIE_WKUP_ACT_Msk    (0x1U << USB_HOST_UH_INT_EN_UHIE_WKUP_ACT_Pos)
#define USB_HOST_UH_INT_EN_UHIE_WKUP_ACT        USB_HOST_UH_INT_EN_UHIE_WKUP_ACT_Msk
#define USB_HOST_UH_INT_EN_UHIE_RESUME_ACT_Pos  3U
#define USB_HOST_UH_INT_EN_UHIE_RESUME_ACT_Msk  (0x1U << USB_HOST_UH_INT_EN_UHIE_RESUME_ACT_Pos)
#define USB_HOST_UH_INT_EN_UHIE_RESUME_ACT      USB_HOST_UH_INT_EN_UHIE_RESUME_ACT_Msk
#define USB_HOST_UH_INT_EN_UHIE_TRANSFER_Pos    4U
#define USB_HOST_UH_INT_EN_UHIE_TRANSFER_Msk    (0x1U << USB_HOST_UH_INT_EN_UHIE_TRANSFER_Pos)
#define USB_HOST_UH_INT_EN_UHIE_TRANSFER        USB_HOST_UH_INT_EN_UHIE_TRANSFER_Msk
#define USB_HOST_UH_INT_EN_UHIE_SOF_ACT_Pos     5U
#define USB_HOST_UH_INT_EN_UHIE_SOF_ACT_Msk     (0x1U << USB_HOST_UH_INT_EN_UHIE_SOF_ACT_Pos)
#define USB_HOST_UH_INT_EN_UHIE_SOF_ACT         USB_HOST_UH_INT_EN_UHIE_SOF_ACT_Msk
#define USB_HOST_UH_INT_EN_UHIE_TX_HALT_Pos     6U
#define USB_HOST_UH_INT_EN_UHIE_TX_HALT_Msk     (0x1U << USB_HOST_UH_INT_EN_UHIE_TX_HALT_Pos)
#define USB_HOST_UH_INT_EN_UHIE_TX_HALT         USB_HOST_UH_INT_EN_UHIE_TX_HALT_Msk
#define USB_HOST_UH_INT_EN_UHIE_FIFO_OVER_Pos   7U
#define USB_HOST_UH_INT_EN_UHIE_FIFO_OVER_Msk   (0x1U << USB_HOST_UH_INT_EN_UHIE_FIFO_OVER_Pos)
#define USB_HOST_UH_INT_EN_UHIE_FIFO_OVER       USB_HOST_UH_INT_EN_UHIE_FIFO_OVER_Msk

/* USB_HOST_UH_DEV_AD */
#define USB_HOST_UH_DEV_AD_UH_DEV_ADDR_Pos      0U
#define USB_HOST_UH_DEV_AD_UH_DEV_ADDR_Msk      (0xFFU << USB_HOST_UH_DEV_AD_UH_DEV_ADDR_Pos)
#define USB_HOST_UH_DEV_AD_UH_DEV_ADDR          USB_HOST_UH_DEV_AD_UH_DEV_ADDR_Msk

/* USB_HOST_UH_CONTROL */
#define USB_HOST_UH_CONTROL_UH_T_TOKEN_MASK_Pos 0U
#define USB_HOST_UH_CONTROL_UH_T_TOKEN_MASK_Msk (0xFU << USB_HOST_UH_CONTROL_UH_T_TOKEN_MASK_Pos)
#define USB_HOST_UH_CONTROL_UH_T_TOKEN_MASK     USB_HOST_UH_CONTROL_UH_T_TOKEN_MASK_Msk
#define USB_HOST_UH_CONTROL_UH_T_ENDP_MASK_Pos  4U
#define USB_HOST_UH_CONTROL_UH_T_ENDP_MASK_Msk  (0xFU << USB_HOST_UH_CONTROL_UH_T_ENDP_MASK_Pos)
#define USB_HOST_UH_CONTROL_UH_T_ENDP_MASK      USB_HOST_UH_CONTROL_UH_T_ENDP_MASK_Msk
#define USB_HOST_UH_CONTROL_UH_T_TOG_MASK_Pos   8U
#define USB_HOST_UH_CONTROL_UH_T_TOG_MASK_Msk   (0x3U << USB_HOST_UH_CONTROL_UH_T_TOG_MASK_Pos)
#define USB_HOST_UH_CONTROL_UH_T_TOG_MASK       USB_HOST_UH_CONTROL_UH_T_TOG_MASK_Msk
#define USB_HOST_UH_CONTROL_UH_BUF_MODE_Pos     10U
#define USB_HOST_UH_CONTROL_UH_BUF_MODE_Msk     (0x1U << USB_HOST_UH_CONTROL_UH_BUF_MODE_Pos)
#define USB_HOST_UH_CONTROL_UH_BUF_MODE         USB_HOST_UH_CONTROL_UH_BUF_MODE_Msk
#define USB_HOST_UH_CONTROL_UH_HOST_ACTION_Pos  16U
#define USB_HOST_UH_CONTROL_UH_HOST_ACTION_Msk  (0x1U << USB_HOST_UH_CONTROL_UH_HOST_ACTION_Pos)
#define USB_HOST_UH_CONTROL_UH_HOST_ACTION      USB_HOST_UH_CONTROL_UH_HOST_ACTION_Msk
#define USB_HOST_UH_CONTROL_UH_LPM_VALID_Pos    17U
#define USB_HOST_UH_CONTROL_UH_LPM_VALID_Msk    (0x1U << USB_HOST_UH_CONTROL_UH_LPM_VALID_Pos)
#define USB_HOST_UH_CONTROL_UH_LPM_VALID        USB_HOST_UH_CONTROL_UH_LPM_VALID_Msk
#define USB_HOST_UH_CONTROL_UH_SPLIT_VALID_Pos  18U
#define USB_HOST_UH_CONTROL_UH_SPLIT_VALID_Msk  (0x1U << USB_HOST_UH_CONTROL_UH_SPLIT_VALID_Pos)
#define USB_HOST_UH_CONTROL_UH_SPLIT_VALID      USB_HOST_UH_CONTROL_UH_SPLIT_VALID_Msk
#define USB_HOST_UH_CONTROL_UH_PRE_PID_EN_Pos   19U
#define USB_HOST_UH_CONTROL_UH_PRE_PID_EN_Msk   (0x1U << USB_HOST_UH_CONTROL_UH_PRE_PID_EN_Pos)
#define USB_HOST_UH_CONTROL_UH_PRE_PID_EN       USB_HOST_UH_CONTROL_UH_PRE_PID_EN_Msk
#define USB_HOST_UH_CONTROL_UH_TX_NO_DATA_Pos   20U
#define USB_HOST_UH_CONTROL_UH_TX_NO_DATA_Msk   (0x1U << USB_HOST_UH_CONTROL_UH_TX_NO_DATA_Pos)
#define USB_HOST_UH_CONTROL_UH_TX_NO_DATA       USB_HOST_UH_CONTROL_UH_TX_NO_DATA_Msk
#define USB_HOST_UH_CONTROL_UH_RX_NO_DATA_Pos   21U
#define USB_HOST_UH_CONTROL_UH_RX_NO_DATA_Msk   (0x1U << USB_HOST_UH_CONTROL_UH_RX_NO_DATA_Pos)
#define USB_HOST_UH_CONTROL_UH_RX_NO_DATA       USB_HOST_UH_CONTROL_UH_RX_NO_DATA_Msk
#define USB_HOST_UH_CONTROL_UH_TX_NO_RES_Pos    22U
#define USB_HOST_UH_CONTROL_UH_TX_NO_RES_Msk    (0x1U << USB_HOST_UH_CONTROL_UH_TX_NO_RES_Pos)
#define USB_HOST_UH_CONTROL_UH_TX_NO_RES        USB_HOST_UH_CONTROL_UH_TX_NO_RES_Msk
#define USB_HOST_UH_CONTROL_UH_RX_NO_RES_Pos    23U
#define USB_HOST_UH_CONTROL_UH_RX_NO_RES_Msk    (0x1U << USB_HOST_UH_CONTROL_UH_RX_NO_RES_Pos)
#define USB_HOST_UH_CONTROL_UH_RX_NO_RES        USB_HOST_UH_CONTROL_UH_RX_NO_RES_Msk

/* USB_HOST_UH_INT_FLAG */
#define USB_HOST_UH_INT_FLAG_UHIF_WKUP_ACT_Pos  2U
#define USB_HOST_UH_INT_FLAG_UHIF_WKUP_ACT_Msk  (0x1U << USB_HOST_UH_INT_FLAG_UHIF_WKUP_ACT_Pos)
#define USB_HOST_UH_INT_FLAG_UHIF_WKUP_ACT      USB_HOST_UH_INT_FLAG_UHIF_WKUP_ACT_Msk
#define USB_HOST_UH_INT_FLAG_UHIF_RESUME_ACT_IF_Pos 3U
#define USB_HOST_UH_INT_FLAG_UHIF_RESUME_ACT_IF_Msk (0x1U << USB_HOST_UH_INT_FLAG_UHIF_RESUME_ACT_IF_Pos)
#define USB_HOST_UH_INT_FLAG_UHIF_RESUME_ACT_IF USB_HOST_UH_INT_FLAG_UHIF_RESUME_ACT_IF_Msk
#define USB_HOST_UH_INT_FLAG_UHIF_TRANSFER_Pos  4U
#define USB_HOST_UH_INT_FLAG_UHIF_TRANSFER_Msk  (0x1U << USB_HOST_UH_INT_FLAG_UHIF_TRANSFER_Pos)
#define USB_HOST_UH_INT_FLAG_UHIF_TRANSFER      USB_HOST_UH_INT_FLAG_UHIF_TRANSFER_Msk
#define USB_HOST_UH_INT_FLAG_UHIF_SOF_ACT_Pos   5U
#define USB_HOST_UH_INT_FLAG_UHIF_SOF_ACT_Msk   (0x1U << USB_HOST_UH_INT_FLAG_UHIF_SOF_ACT_Pos)
#define USB_HOST_UH_INT_FLAG_UHIF_SOF_ACT       USB_HOST_UH_INT_FLAG_UHIF_SOF_ACT_Msk
#define USB_HOST_UH_INT_FLAG_UHIF_TX_HALT_Pos   6U
#define USB_HOST_UH_INT_FLAG_UHIF_TX_HALT_Msk   (0x1U << USB_HOST_UH_INT_FLAG_UHIF_TX_HALT_Pos)
#define USB_HOST_UH_INT_FLAG_UHIF_TX_HALT       USB_HOST_UH_INT_FLAG_UHIF_TX_HALT_Msk
#define USB_HOST_UH_INT_FLAG_UHIF_FIFO_OVER_Pos 7U
#define USB_HOST_UH_INT_FLAG_UHIF_FIFO_OVER_Msk (0x1U << USB_HOST_UH_INT_FLAG_UHIF_FIFO_OVER_Pos)
#define USB_HOST_UH_INT_FLAG_UHIF_FIFO_OVER     USB_HOST_UH_INT_FLAG_UHIF_FIFO_OVER_Msk

/* USB_HOST_UH_INT_ST */
#define USB_HOST_UH_INT_ST_UH_R_TOKEN_MASK_Pos  0U
#define USB_HOST_UH_INT_ST_UH_R_TOKEN_MASK_Msk  (0xFU << USB_HOST_UH_INT_ST_UH_R_TOKEN_MASK_Pos)
#define USB_HOST_UH_INT_ST_UH_R_TOKEN_MASK      USB_HOST_UH_INT_ST_UH_R_TOKEN_MASK_Msk
#define USB_HOST_UH_INT_ST_UHIS_PORT_RX_RESUME_Pos 4U
#define USB_HOST_UH_INT_ST_UHIS_PORT_RX_RESUME_Msk (0x1U << USB_HOST_UH_INT_ST_UHIS_PORT_RX_RESUME_Pos)
#define USB_HOST_UH_INT_ST_UHIS_PORT_RX_RESUME  USB_HOST_UH_INT_ST_UHIS_PORT_RX_RESUME_Msk

/* USB_HOST_UH_MIS_ST */
#define USB_HOST_UH_MIS_ST_UHMS_SOF_FREE_Pos    0U
#define USB_HOST_UH_MIS_ST_UHMS_SOF_FREE_Msk    (0x1U << USB_HOST_UH_MIS_ST_UHMS_SOF_FREE_Pos)
#define USB_HOST_UH_MIS_ST_UHMS_SOF_FREE        USB_HOST_UH_MIS_ST_UHMS_SOF_FREE_Msk
#define USB_HOST_UH_MIS_ST_UHMS_SOF_PRE_Pos     1U
#define USB_HOST_UH_MIS_ST_UHMS_SOF_PRE_Msk     (0x1U << USB_HOST_UH_MIS_ST_UHMS_SOF_PRE_Pos)
#define USB_HOST_UH_MIS_ST_UHMS_SOF_PRE         USB_HOST_UH_MIS_ST_UHMS_SOF_PRE_Msk
#define USB_HOST_UH_MIS_ST_UHMS_SOF_ACT_Pos     2U
#define USB_HOST_UH_MIS_ST_UHMS_SOF_ACT_Msk     (0x1U << USB_HOST_UH_MIS_ST_UHMS_SOF_ACT_Pos)
#define USB_HOST_UH_MIS_ST_UHMS_SOF_ACT         USB_HOST_UH_MIS_ST_UHMS_SOF_ACT_Msk
#define USB_HOST_UH_MIS_ST_UHMS_USB_WAKEUP_Pos  3U
#define USB_HOST_UH_MIS_ST_UHMS_USB_WAKEUP_Msk  (0x1U << USB_HOST_UH_MIS_ST_UHMS_USB_WAKEUP_Pos)
#define USB_HOST_UH_MIS_ST_UHMS_USB_WAKEUP      USB_HOST_UH_MIS_ST_UHMS_USB_WAKEUP_Msk
#define USB_HOST_UH_MIS_ST_UHMS_LINESTATE_Pos   4U
#define USB_HOST_UH_MIS_ST_UHMS_LINESTATE_Msk   (0x3U << USB_HOST_UH_MIS_ST_UHMS_LINESTATE_Pos)
#define USB_HOST_UH_MIS_ST_UHMS_LINESTATE       USB_HOST_UH_MIS_ST_UHMS_LINESTATE_Msk
#define USB_HOST_UH_MIS_ST_UHMS_BUS_J_Pos       6U
#define USB_HOST_UH_MIS_ST_UHMS_BUS_J_Msk       (0x1U << USB_HOST_UH_MIS_ST_UHMS_BUS_J_Pos)
#define USB_HOST_UH_MIS_ST_UHMS_BUS_J           USB_HOST_UH_MIS_ST_UHMS_BUS_J_Msk
#define USB_HOST_UH_MIS_ST_UHMS_BUS_SE0_Pos     7U
#define USB_HOST_UH_MIS_ST_UHMS_BUS_SE0_Msk     (0x1U << USB_HOST_UH_MIS_ST_UHMS_BUS_SE0_Pos)
#define USB_HOST_UH_MIS_ST_UHMS_BUS_SE0         USB_HOST_UH_MIS_ST_UHMS_BUS_SE0_Msk

/* USB_HOST_UH_LPM_DATA */
#define USB_HOST_UH_LPM_DATA_UH_LPM_DATA_Pos    0U
#define USB_HOST_UH_LPM_DATA_UH_LPM_DATA_Msk    (0x7FFU << USB_HOST_UH_LPM_DATA_UH_LPM_DATA_Pos)
#define USB_HOST_UH_LPM_DATA_UH_LPM_DATA        USB_HOST_UH_LPM_DATA_UH_LPM_DATA_Msk

/* USB_HOST_UH_SPLIT_DATA */
#define USB_HOST_UH_SPLIT_DATA_UH_SPLIT_DATA_Pos 0U
#define USB_HOST_UH_SPLIT_DATA_UH_SPLIT_DATA_Msk (0x7FFFFU << USB_HOST_UH_SPLIT_DATA_UH_SPLIT_DATA_Pos)
#define USB_HOST_UH_SPLIT_DATA_UH_SPLIT_DATA    USB_HOST_UH_SPLIT_DATA_UH_SPLIT_DATA_Msk

/* USB_HOST_UH_FRAME */
#define USB_HOST_UH_FRAME_UH_FRAME_NO_Pos       0U
#define USB_HOST_UH_FRAME_UH_FRAME_NO_Msk       (0x7FFU << USB_HOST_UH_FRAME_UH_FRAME_NO_Pos)
#define USB_HOST_UH_FRAME_UH_FRAME_NO           USB_HOST_UH_FRAME_UH_FRAME_NO_Msk
#define USB_HOST_UH_FRAME_UH_MFRAME_NO_Pos      16U
#define USB_HOST_UH_FRAME_UH_MFRAME_NO_Msk      (0x7U << USB_HOST_UH_FRAME_UH_MFRAME_NO_Pos)
#define USB_HOST_UH_FRAME_UH_MFRAME_NO          USB_HOST_UH_FRAME_UH_MFRAME_NO_Msk
#define USB_HOST_UH_FRAME_UH_SOF_CNT_EN_Pos     24U
#define USB_HOST_UH_FRAME_UH_SOF_CNT_EN_Msk     (0x1U << USB_HOST_UH_FRAME_UH_SOF_CNT_EN_Pos)
#define USB_HOST_UH_FRAME_UH_SOF_CNT_EN         USB_HOST_UH_FRAME_UH_SOF_CNT_EN_Msk
#define USB_HOST_UH_FRAME_UH_SOF_CNT_CLR_Pos    25U
#define USB_HOST_UH_FRAME_UH_SOF_CNT_CLR_Msk    (0x1U << USB_HOST_UH_FRAME_UH_SOF_CNT_CLR_Pos)
#define USB_HOST_UH_FRAME_UH_SOF_CNT_CLR        USB_HOST_UH_FRAME_UH_SOF_CNT_CLR_Msk

/* USB_HOST_UH_TX_LEN */
#define USB_HOST_UH_TX_LEN_UH_TX_LEN_Pos        0U
#define USB_HOST_UH_TX_LEN_UH_TX_LEN_Msk        (0x7FFU << USB_HOST_UH_TX_LEN_UH_TX_LEN_Pos)
#define USB_HOST_UH_TX_LEN_UH_TX_LEN            USB_HOST_UH_TX_LEN_UH_TX_LEN_Msk

/* USB_HOST_UH_RX_LEN */
#define USB_HOST_UH_RX_LEN_UH_RX_LEN_Pos        0U
#define USB_HOST_UH_RX_LEN_UH_RX_LEN_Msk        (0x7FFU << USB_HOST_UH_RX_LEN_UH_RX_LEN_Pos)
#define USB_HOST_UH_RX_LEN_UH_RX_LEN            USB_HOST_UH_RX_LEN_UH_RX_LEN_Msk

/* USB_HOST_UH_RX_MAX_LEN */
#define USB_HOST_UH_RX_MAX_LEN_UH_RX_MAX_LEN_Pos 0U
#define USB_HOST_UH_RX_MAX_LEN_UH_RX_MAX_LEN_Msk (0x7FFU << USB_HOST_UH_RX_MAX_LEN_UH_RX_MAX_LEN_Pos)
#define USB_HOST_UH_RX_MAX_LEN_UH_RX_MAX_LEN    USB_HOST_UH_RX_MAX_LEN_UH_RX_MAX_LEN_Msk

/* USB_HOST_UH_RX_DMA */
#define USB_HOST_UH_RX_DMA_UH_RX_DMA_Pos        0U
#define USB_HOST_UH_RX_DMA_UH_RX_DMA_Msk        (0xFFFFFFFFU << USB_HOST_UH_RX_DMA_UH_RX_DMA_Pos)
#define USB_HOST_UH_RX_DMA_UH_RX_DMA            USB_HOST_UH_RX_DMA_UH_RX_DMA_Msk

/* USB_HOST_UH_TX_DMA */
#define USB_HOST_UH_TX_DMA_UH_TX_DMA_Pos        0U
#define USB_HOST_UH_TX_DMA_UH_TX_DMA_Msk        (0xFFFFFFFFU << USB_HOST_UH_TX_DMA_UH_TX_DMA_Pos)
#define USB_HOST_UH_TX_DMA_UH_TX_DMA            USB_HOST_UH_TX_DMA_UH_TX_DMA_Msk

/* USB_HOST_UH_PORT_CTRL */
#define USB_HOST_UH_PORT_CTRL_UH_SET_PORT_RESET_Pos 0U
#define USB_HOST_UH_PORT_CTRL_UH_SET_PORT_RESET_Msk (0x1U << USB_HOST_UH_PORT_CTRL_UH_SET_PORT_RESET_Pos)
#define USB_HOST_UH_PORT_CTRL_UH_SET_PORT_RESET USB_HOST_UH_PORT_CTRL_UH_SET_PORT_RESET_Msk
#define USB_HOST_UH_PORT_CTRL_UH_SET_PORT_SUSP_Pos 1U
#define USB_HOST_UH_PORT_CTRL_UH_SET_PORT_SUSP_Msk (0x1U << USB_HOST_UH_PORT_CTRL_UH_SET_PORT_SUSP_Pos)
#define USB_HOST_UH_PORT_CTRL_UH_SET_PORT_SUSP  USB_HOST_UH_PORT_CTRL_UH_SET_PORT_SUSP_Msk
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_SUSP_Pos 2U
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_SUSP_Msk (0x1U << USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_SUSP_Pos)
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_SUSP  USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_SUSP_Msk
#define USB_HOST_UH_PORT_CTRL_UH_SET_PORT_SLEEP_Pos 3U
#define USB_HOST_UH_PORT_CTRL_UH_SET_PORT_SLEEP_Msk (0x1U << USB_HOST_UH_PORT_CTRL_UH_SET_PORT_SLEEP_Pos)
#define USB_HOST_UH_PORT_CTRL_UH_SET_PORT_SLEEP USB_HOST_UH_PORT_CTRL_UH_SET_PORT_SLEEP_Msk
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_EN_Pos 4U
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_EN_Msk (0x1U << USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_EN_Pos)
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_EN    USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_EN_Msk
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_CONNECT_Pos 5U
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_CONNECT_Msk (0x1U << USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_CONNECT_Pos)
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_CONNECT USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_CONNECT_Msk
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_SLEEP_Pos 8U
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_SLEEP_Msk (0x1U << USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_SLEEP_Pos)
#define USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_SLEEP USB_HOST_UH_PORT_CTRL_UH_CLR_PORT_SLEEP_Msk
#define USB_HOST_UH_PORT_CTRL_UH_PORT_SLEEP_BESL_Pos 12U
#define USB_HOST_UH_PORT_CTRL_UH_PORT_SLEEP_BESL_Msk (0xFU << USB_HOST_UH_PORT_CTRL_UH_PORT_SLEEP_BESL_Pos)
#define USB_HOST_UH_PORT_CTRL_UH_PORT_SLEEP_BESL USB_HOST_UH_PORT_CTRL_UH_PORT_SLEEP_BESL_Msk
#define USB_HOST_UH_PORT_CTRL_UH_BUS_RST_LONG_Pos 16U
#define USB_HOST_UH_PORT_CTRL_UH_BUS_RST_LONG_Msk (0x1U << USB_HOST_UH_PORT_CTRL_UH_BUS_RST_LONG_Pos)
#define USB_HOST_UH_PORT_CTRL_UH_BUS_RST_LONG   USB_HOST_UH_PORT_CTRL_UH_BUS_RST_LONG_Msk

/* USB_HOST_UH_PORT_CFG */
#define USB_HOST_UH_PORT_CFG_UH_HOST_EN_Pos     0U
#define USB_HOST_UH_PORT_CFG_UH_HOST_EN_Msk     (0x1U << USB_HOST_UH_PORT_CFG_UH_HOST_EN_Pos)
#define USB_HOST_UH_PORT_CFG_UH_HOST_EN         USB_HOST_UH_PORT_CFG_UH_HOST_EN_Msk
#define USB_HOST_UH_PORT_CFG_UH_PD_EN_Pos       7U
#define USB_HOST_UH_PORT_CFG_UH_PD_EN_Msk       (0x1U << USB_HOST_UH_PORT_CFG_UH_PD_EN_Pos)
#define USB_HOST_UH_PORT_CFG_UH_PD_EN           USB_HOST_UH_PORT_CFG_UH_PD_EN_Msk

/* USB_HOST_UH_PORT_INT_EN */
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_CONNECT_Pos 0U
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_CONNECT_Msk (0x1U << USB_HOST_UH_PORT_INT_EN_UHIE_PORT_CONNECT_Pos)
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_CONNECT USB_HOST_UH_PORT_INT_EN_UHIE_PORT_CONNECT_Msk
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_EN_Pos 1U
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_EN_Msk (0x1U << USB_HOST_UH_PORT_INT_EN_UHIE_PORT_EN_Pos)
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_EN    USB_HOST_UH_PORT_INT_EN_UHIE_PORT_EN_Msk
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_SUSP_Pos 2U
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_SUSP_Msk (0x1U << USB_HOST_UH_PORT_INT_EN_UHIE_PORT_SUSP_Pos)
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_SUSP  USB_HOST_UH_PORT_INT_EN_UHIE_PORT_SUSP_Msk
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_RESET_Pos 4U
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_RESET_Msk (0x1U << USB_HOST_UH_PORT_INT_EN_UHIE_PORT_RESET_Pos)
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_RESET USB_HOST_UH_PORT_INT_EN_UHIE_PORT_RESET_Msk
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_SLP_Pos 5U
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_SLP_Msk (0x1U << USB_HOST_UH_PORT_INT_EN_UHIE_PORT_SLP_Pos)
#define USB_HOST_UH_PORT_INT_EN_UHIE_PORT_SLP   USB_HOST_UH_PORT_INT_EN_UHIE_PORT_SLP_Msk

/* USB_HOST_UH_PORT_TEST_CT */
#define USB_HOST_UH_PORT_TEST_CT_UH_TEST_J_Pos  0U
#define USB_HOST_UH_PORT_TEST_CT_UH_TEST_J_Msk  (0x1U << USB_HOST_UH_PORT_TEST_CT_UH_TEST_J_Pos)
#define USB_HOST_UH_PORT_TEST_CT_UH_TEST_J      USB_HOST_UH_PORT_TEST_CT_UH_TEST_J_Msk
#define USB_HOST_UH_PORT_TEST_CT_UH_TEST_K_Pos  1U
#define USB_HOST_UH_PORT_TEST_CT_UH_TEST_K_Msk  (0x1U << USB_HOST_UH_PORT_TEST_CT_UH_TEST_K_Pos)
#define USB_HOST_UH_PORT_TEST_CT_UH_TEST_K      USB_HOST_UH_PORT_TEST_CT_UH_TEST_K_Msk
#define USB_HOST_UH_PORT_TEST_CT_UH_TEST_FORCE_EN_Pos 2U
#define USB_HOST_UH_PORT_TEST_CT_UH_TEST_FORCE_EN_Msk (0x1U << USB_HOST_UH_PORT_TEST_CT_UH_TEST_FORCE_EN_Pos)
#define USB_HOST_UH_PORT_TEST_CT_UH_TEST_FORCE_EN USB_HOST_UH_PORT_TEST_CT_UH_TEST_FORCE_EN_Msk

/* USB_HOST_UH_PORT_ST */
#define USB_HOST_UH_PORT_ST_UHIS_PORT_C0NNECT_Pos 0U
#define USB_HOST_UH_PORT_ST_UHIS_PORT_C0NNECT_Msk (0x1U << USB_HOST_UH_PORT_ST_UHIS_PORT_C0NNECT_Pos)
#define USB_HOST_UH_PORT_ST_UHIS_PORT_C0NNECT   USB_HOST_UH_PORT_ST_UHIS_PORT_C0NNECT_Msk
#define USB_HOST_UH_PORT_ST_UHIS_PORT_EN_Pos    1U
#define USB_HOST_UH_PORT_ST_UHIS_PORT_EN_Msk    (0x1U << USB_HOST_UH_PORT_ST_UHIS_PORT_EN_Pos)
#define USB_HOST_UH_PORT_ST_UHIS_PORT_EN        USB_HOST_UH_PORT_ST_UHIS_PORT_EN_Msk
#define USB_HOST_UH_PORT_ST_UHIS_PORT_SUSP_Pos  2U
#define USB_HOST_UH_PORT_ST_UHIS_PORT_SUSP_Msk  (0x1U << USB_HOST_UH_PORT_ST_UHIS_PORT_SUSP_Pos)
#define USB_HOST_UH_PORT_ST_UHIS_PORT_SUSP      USB_HOST_UH_PORT_ST_UHIS_PORT_SUSP_Msk
#define USB_HOST_UH_PORT_ST_UHIS_PORT_RST_Pos   4U
#define USB_HOST_UH_PORT_ST_UHIS_PORT_RST_Msk   (0x1U << USB_HOST_UH_PORT_ST_UHIS_PORT_RST_Pos)
#define USB_HOST_UH_PORT_ST_UHIS_PORT_RST       USB_HOST_UH_PORT_ST_UHIS_PORT_RST_Msk
#define USB_HOST_UH_PORT_ST_UHIS_PORT_SLP_Pos   5U
#define USB_HOST_UH_PORT_ST_UHIS_PORT_SLP_Msk   (0x1U << USB_HOST_UH_PORT_ST_UHIS_PORT_SLP_Pos)
#define USB_HOST_UH_PORT_ST_UHIS_PORT_SLP       USB_HOST_UH_PORT_ST_UHIS_PORT_SLP_Msk
#define USB_HOST_UH_PORT_ST_UHIS_PORT_LS_Pos    9U
#define USB_HOST_UH_PORT_ST_UHIS_PORT_LS_Msk    (0x1U << USB_HOST_UH_PORT_ST_UHIS_PORT_LS_Pos)
#define USB_HOST_UH_PORT_ST_UHIS_PORT_LS        USB_HOST_UH_PORT_ST_UHIS_PORT_LS_Msk
#define USB_HOST_UH_PORT_ST_UHIS_PORT_HS_Pos    10U
#define USB_HOST_UH_PORT_ST_UHIS_PORT_HS_Msk    (0x1U << USB_HOST_UH_PORT_ST_UHIS_PORT_HS_Pos)
#define USB_HOST_UH_PORT_ST_UHIS_PORT_HS        USB_HOST_UH_PORT_ST_UHIS_PORT_HS_Msk
#define USB_HOST_UH_PORT_ST_UHIS_PORT_TEST_Pos  11U
#define USB_HOST_UH_PORT_ST_UHIS_PORT_TEST_Msk  (0x1U << USB_HOST_UH_PORT_ST_UHIS_PORT_TEST_Pos)
#define USB_HOST_UH_PORT_ST_UHIS_PORT_TEST      USB_HOST_UH_PORT_ST_UHIS_PORT_TEST_Msk

/* USB_HOST_UH_PORT_CHG */
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_CONNECT_Pos 0U
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_CONNECT_Msk (0x1U << USB_HOST_UH_PORT_CHG_UHIF_PORT_CONNECT_Pos)
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_CONNECT  USB_HOST_UH_PORT_CHG_UHIF_PORT_CONNECT_Msk
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_EN_Pos   1U
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_EN_Msk   (0x1U << USB_HOST_UH_PORT_CHG_UHIF_PORT_EN_Pos)
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_EN       USB_HOST_UH_PORT_CHG_UHIF_PORT_EN_Msk
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_SUSP_Pos 2U
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_SUSP_Msk (0x1U << USB_HOST_UH_PORT_CHG_UHIF_PORT_SUSP_Pos)
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_SUSP     USB_HOST_UH_PORT_CHG_UHIF_PORT_SUSP_Msk
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_RESET_Pos 4U
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_RESET_Msk (0x1U << USB_HOST_UH_PORT_CHG_UHIF_PORT_RESET_Pos)
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_RESET    USB_HOST_UH_PORT_CHG_UHIF_PORT_RESET_Msk
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_SLP_Pos  5U
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_SLP_Msk  (0x1U << USB_HOST_UH_PORT_CHG_UHIF_PORT_SLP_Pos)
#define USB_HOST_UH_PORT_CHG_UHIF_PORT_SLP      USB_HOST_UH_PORT_CHG_UHIF_PORT_SLP_Msk

/* USB_HOST_UH_BC_CTRL */
#define USB_HOST_UH_BC_CTRL_UDP_BC_CMPO_Pos     0U
#define USB_HOST_UH_BC_CTRL_UDP_BC_CMPO_Msk     (0x1U << USB_HOST_UH_BC_CTRL_UDP_BC_CMPO_Pos)
#define USB_HOST_UH_BC_CTRL_UDP_BC_CMPO         USB_HOST_UH_BC_CTRL_UDP_BC_CMPO_Msk
#define USB_HOST_UH_BC_CTRL_UDM_BC_CMPO_Pos     1U
#define USB_HOST_UH_BC_CTRL_UDM_BC_CMPO_Msk     (0x1U << USB_HOST_UH_BC_CTRL_UDM_BC_CMPO_Pos)
#define USB_HOST_UH_BC_CTRL_UDM_BC_CMPO         USB_HOST_UH_BC_CTRL_UDM_BC_CMPO_Msk
#define USB_HOST_UH_BC_CTRL_UDP_BC_CMPE_Pos     4U
#define USB_HOST_UH_BC_CTRL_UDP_BC_CMPE_Msk     (0x1U << USB_HOST_UH_BC_CTRL_UDP_BC_CMPE_Pos)
#define USB_HOST_UH_BC_CTRL_UDP_BC_CMPE         USB_HOST_UH_BC_CTRL_UDP_BC_CMPE_Msk
#define USB_HOST_UH_BC_CTRL_UDM_BC_CMPE_Pos     5U
#define USB_HOST_UH_BC_CTRL_UDM_BC_CMPE_Msk     (0x1U << USB_HOST_UH_BC_CTRL_UDM_BC_CMPE_Pos)
#define USB_HOST_UH_BC_CTRL_UDM_BC_CMPE         USB_HOST_UH_BC_CTRL_UDM_BC_CMPE_Msk
#define USB_HOST_UH_BC_CTRL_BC_AUTO_MODE_Pos    6U
#define USB_HOST_UH_BC_CTRL_BC_AUTO_MODE_Msk    (0x1U << USB_HOST_UH_BC_CTRL_BC_AUTO_MODE_Pos)
#define USB_HOST_UH_BC_CTRL_BC_AUTO_MODE        USB_HOST_UH_BC_CTRL_BC_AUTO_MODE_Msk
#define USB_HOST_UH_BC_CTRL_UDP_BC_VSRC_Pos     8U
#define USB_HOST_UH_BC_CTRL_UDP_BC_VSRC_Msk     (0x1U << USB_HOST_UH_BC_CTRL_UDP_BC_VSRC_Pos)
#define USB_HOST_UH_BC_CTRL_UDP_BC_VSRC         USB_HOST_UH_BC_CTRL_UDP_BC_VSRC_Msk
#define USB_HOST_UH_BC_CTRL_UDM_BC_VSRC_Pos     9U
#define USB_HOST_UH_BC_CTRL_UDM_BC_VSRC_Msk     (0x1U << USB_HOST_UH_BC_CTRL_UDM_BC_VSRC_Pos)
#define USB_HOST_UH_BC_CTRL_UDM_BC_VSRC         USB_HOST_UH_BC_CTRL_UDM_BC_VSRC_Msk
#define USB_HOST_UH_BC_CTRL_UDM_VSRC_ACT_Pos    10U
#define USB_HOST_UH_BC_CTRL_UDM_VSRC_ACT_Msk    (0x1U << USB_HOST_UH_BC_CTRL_UDM_VSRC_ACT_Pos)
#define USB_HOST_UH_BC_CTRL_UDM_VSRC_ACT        USB_HOST_UH_BC_CTRL_UDM_VSRC_ACT_Msk

/*===========================================================================*/
/* USBPD (l1) fields.                                                        */
/*===========================================================================*/

/* USBPD_CONFIG */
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
#define USBPD_CONFIG_MULTI_0_Pos                8U
#define USBPD_CONFIG_MULTI_0_Msk                (0x1U << USBPD_CONFIG_MULTI_0_Pos)
#define USBPD_CONFIG_MULTI_0                    USBPD_CONFIG_MULTI_0_Msk
#define USBPD_CONFIG_RTX_BIT0_Pos               9U
#define USBPD_CONFIG_RTX_BIT0_Msk               (0x1U << USBPD_CONFIG_RTX_BIT0_Pos)
#define USBPD_CONFIG_RTX_BIT0                   USBPD_CONFIG_RTX_BIT0_Msk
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
#define USBPD_CONTROL_RX_ST_L_Pos               6U
#define USBPD_CONTROL_RX_ST_L_Msk               (0x1U << USBPD_CONTROL_RX_ST_L_Pos)
#define USBPD_CONTROL_RX_ST_L                   USBPD_CONTROL_RX_ST_L_Msk
#define USBPD_CONTROL_RX_ST_H_Pos               7U
#define USBPD_CONTROL_RX_ST_H_Msk               (0x1U << USBPD_CONTROL_RX_ST_H_Pos)
#define USBPD_CONTROL_RX_ST_H                   USBPD_CONTROL_RX_ST_H_Msk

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
#define USBPD_PORT_CC1_CC_PD_Pos                1U
#define USBPD_PORT_CC1_CC_PD_Msk                (0x1U << USBPD_PORT_CC1_CC_PD_Pos)
#define USBPD_PORT_CC1_CC_PD                    USBPD_PORT_CC1_CC_PD_Msk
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
#define USBPD_PORT_CC2_CC_PD_Pos                1U
#define USBPD_PORT_CC2_CC_PD_Msk                (0x1U << USBPD_PORT_CC2_CC_PD_Pos)
#define USBPD_PORT_CC2_CC_PD                    USBPD_PORT_CC2_CC_PD_Msk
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

#endif /* CH32V205_H */

/** @} */
