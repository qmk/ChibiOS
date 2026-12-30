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
 * @file    WCH/ch32v407.h
 * @brief   Device file for the WCH CH32V407.
 * @note    Register data derived from ch32-data
 *          (https://github.com/ch32-rs/ch32-data), Copyright (c) 2023
 *          Andelf, used under the Apache License 2.0. Generated from its
 *          revision 26fca36 by tools/wch/gen_ch32_header.py, with the
 *          corrections listed there, and with the register names of the
 *          CH32V407 reference manual. Change the generator and regenerate,
 *          do not edit by hand.
 * @note    The core peripherals, PFIC and SysTick, are defined by the
 *          RISCV-QINGKE kernel port.
 *
 * @defgroup CMSIS_CH32V407 CH32V407 Device File
 * @ingroup CMSIS_DEVICE
 * @{
 */

#ifndef CH32V407_H
#define CH32V407_H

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
#define DMA1_CHANNEL1_IRQn                      27U
#define DMA1_CHANNEL2_IRQn                      28U
#define DMA1_CHANNEL3_IRQn                      29U
#define DMA1_CHANNEL4_IRQn                      30U
#define DMA1_CHANNEL5_IRQn                      31U
#define DMA1_CHANNEL6_IRQn                      32U
#define DMA1_CHANNEL7_IRQn                      33U
#define ADC1_2_IRQn                             34U
#define CAN1_TX_IRQn                            35U
#define CAN1_RX0_IRQn                           36U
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
#define I2C_EV_IRQn                             47U
#define I2C_ER_IRQn                             48U
#define I3C_EV_IRQn                             49U
#define I3C_ER_IRQn                             50U
#define SPI1_IRQn                               51U
#define SPI2_IRQn                               52U
#define USART1_IRQn                             53U
#define USART2_IRQn                             54U
#define USART3_IRQn                             55U
#define EXTI15_10_IRQn                          56U
#define RTCAlarm_IRQn                           57U
#define USBHS1WakeUP_IRQn                       58U
#define TIM8_BRK_IRQn                           59U
#define TIM8_UP_IRQn                            60U
#define TIM8_TRG_COM_IRQn                       61U
#define TIM8_CC_IRQn                            62U
#define RNG_IRQn                                63U
#define SDIO_IRQn                               65U
#define TIM5_IRQn                               66U
#define SPI3_IRQn                               67U
#define USART4_IRQn                             68U
#define USART5_IRQn                             69U
#define TIM6_IRQn                               70U
#define TIM7_IRQn                               71U
#define DMA2_CHANNEL1_IRQn                      72U
#define DMA2_CHANNEL2_IRQn                      73U
#define DMA2_CHANNEL3_IRQn                      74U
#define DMA2_CHANNEL4_IRQn                      75U
#define DMA2_CHANNEL5_IRQn                      76U
#define ETH_IRQn                                77U
#define ETH_WKUP_IRQn                           78U
#define LTDC_IRQn                               79U
#define PSRAM_IRQn                              80U
#define USART9_IRQn                             81U
#define USART10_IRQn                            82U
#define USBHS1_IRQn                             83U
#define USBHS2WakeUP_IRQn                       84U
#define USBHS2_IRQn                             85U
#define DVP_IRQn                                86U
#define USART6_IRQn                             87U
#define USART7_IRQn                             88U
#define USART8_IRQn                             89U
#define DMA1_CHANNEL8_IRQn                      90U
#define DMA1_CHANNEL9_IRQn                      91U
#define DMA1_CHANNEL10_IRQn                     92U
#define DMA1_CHANNEL11_IRQn                     93U
#define DMA1_CHANNEL12_IRQn                     94U
#define DMA1_CHANNEL13_IRQn                     95U
#define I3CWakeUP_IRQn                          96U
#define ARGB_IRQn                               97U
#define DMA2_CHANNEL6_IRQn                      98U
#define DMA2_CHANNEL7_IRQn                      99U
#define DMA2_CHANNEL8_IRQn                      100U
#define DMA2_CHANNEL9_IRQn                      101U
#define DMA2_CHANNEL10_IRQn                     102U
#define DMA2_CHANNEL11_IRQn                     103U
/** @} */

/*===========================================================================*/
/* Register blocks.                                                          */
/*===========================================================================*/

/**
 * @brief   General purpose timer, 16bit.
 */
typedef struct {
  __IO uint32_t  CTLR1;  /* 0x00 control register 1. */
  __IO uint32_t  CTLR2;  /* 0x04 control register 2. */
  __IO uint32_t  SMCFGR;  /* 0x08 slave mode control register. */
  __IO uint32_t  DMAINTENR;  /* 0x0C DMA/Interrupt enable register. */
  __IO uint32_t  INTFR;  /* 0x10 status register. */
  __IO uint32_t  SWEVGR;  /* 0x14 event generation register. */
  union {
    __IO uint32_t  CHCTLR_Input[2];  /* 0x18 capture/compare mode register 1 (input mode). */
    __IO uint32_t  CHCTLR_Output[2];  /* 0x18 capture/compare mode register 1 (output mode). */
  };
  __IO uint32_t  CCER;  /* 0x20 capture/compare enable register. */
  __IO uint16_t  CNT;  /* 0x24 counter. */
       uint16_t  RESERVED0;
  __IO uint16_t  PSC;  /* 0x28 prescaler. */
       uint16_t  RESERVED1;
  __IO uint16_t  ATRLR;  /* 0x2C auto-reload register. */
       uint16_t  RESERVED2;
       uint32_t  RESERVED3;
  __IO uint16_t  CHCVR0;  /* 0x34 capture/compare register 1. */
       uint16_t  RESERVED4;
  __IO uint16_t  CHCVR1;  /* 0x38 capture/compare register 1. */
       uint16_t  RESERVED5;
  __IO uint16_t  CHCVR2;  /* 0x3C capture/compare register 1. */
       uint16_t  RESERVED6;
  __IO uint16_t  CHCVR3;  /* 0x40 capture/compare register 1. */
       uint16_t  RESERVED7;
       uint32_t  RESERVED8;
  __IO uint32_t  DMACFGR;  /* 0x48 DMA control register. */
  __IO uint32_t  DMAADR;  /* 0x4C DMA address for full transfer. */
  __IO uint16_t  AUX;  /* 0x50 Dual edge capture register. */
} GPTM_TypeDef;

/**
 * @brief   Basic timer.
 */
typedef struct {
  __IO uint32_t  CTLR1;  /* 0x00 control register 1. */
  __IO uint32_t  CTLR2;  /* 0x04 control register 2. */
       uint32_t  RESERVED0;
  __IO uint32_t  DMAINTENR;  /* 0x0C DMA/Interrupt enable register. */
  __IO uint32_t  INTFR;  /* 0x10 status register. */
  __IO uint32_t  SWEVGR;  /* 0x14 event generation register. */
       uint32_t  RESERVED1[3];
  __IO uint16_t  CNT;  /* 0x24 counter. */
       uint16_t  RESERVED2;
  __IO uint16_t  PSC;  /* 0x28 prescaler. */
       uint16_t  RESERVED3;
  __IO uint16_t  ATRLR;  /* 0x2C auto-reload register. */
} BCTM_TypeDef;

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
  __IO uint32_t  CTLR4;  /* 0x1C Control register 4. */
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
  __IO uint32_t  CTLR;  /* 0x00 Control register (WWDG_CR). */
  __IO uint32_t  CFGR;  /* 0x04 Configuration register (WWDG_CFGR). */
  __IO uint32_t  STATR;  /* 0x08 Status register (WWDG_SR). */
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
  __IO uint32_t  I2S_CFGR;  /* 0x1C SPI_I2S configure register. */
  __IO uint32_t  I2SPR;  /* 0x20 SPI_I2S prescaler register. */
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
  __IO uint32_t  CTLR;  /* 0x00 CAN master control register. */
  __IO uint32_t  STATR;  /* 0x04 CAN master status register. */
  __IO uint32_t  TSTATR;  /* 0x08 CAN transmit status register. */
  __IO uint32_t  RFIFO[2];  /* 0x0C CAN receive FIFO register. */
  __IO uint32_t  INTENR;  /* 0x14 CAN interrupt enable register. */
  __IO uint32_t  ERRSR;  /* 0x18 CAN error status register. */
  __IO uint32_t  BTIMR;  /* 0x1C CAN bit timing register. */
  __IO uint32_t  TTCTLR;  /* 0x20 CAN time trigger control register. */
  __IO uint16_t  TTCNT;  /* 0x24 CAN time trigger count value register. */
       uint16_t  RESERVED0;
  __IO uint32_t  TERR_CNT;  /* 0x28 CAN offline recovery error counter. */
       uint32_t  RESERVED1[85];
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
  __I  uint32_t  RXMIR0;  /* 0x1B0 CAN receive FIFO mailbox identifier register. */
  __I  uint32_t  RXMDTR0;  /* 0x1B4 CAN receive FIFO mailbox data length control and time stamp register. */
  __I  uint32_t  RXMDLR0;  /* 0x1B8 CAN receive FIFO mailbox data low register. */
  __I  uint32_t  RXMDHR0;  /* 0x1BC CAN receive FIFO mailbox data high register. */
  __I  uint32_t  RXMIR1;  /* 0x1C0 CAN receive FIFO mailbox identifier register. */
  __I  uint32_t  RXMDTR1;  /* 0x1C4 CAN receive FIFO mailbox data length control and time stamp register. */
  __I  uint32_t  RXMDLR1;  /* 0x1C8 CAN receive FIFO mailbox data low register. */
  __I  uint32_t  RXMDHR1;  /* 0x1CC CAN receive FIFO mailbox data high register. */
       uint32_t  RESERVED2[12];
  __IO uint32_t  FCTLR;  /* 0x200 CAN filter master register. */
  __IO uint32_t  FMCFGR;  /* 0x204 CAN filter mode register. */
       uint32_t  RESERVED3;
  __IO uint32_t  FSCFGR;  /* 0x20C CAN filter scale register. */
       uint32_t  RESERVED4;
  __IO uint32_t  FAFIFOR;  /* 0x214 CAN filter FIFO assignment register. */
       uint32_t  RESERVED5;
  __IO uint32_t  FWR;  /* 0x21C CAN filter activation register. */
       uint32_t  RESERVED6[8];
  __IO uint32_t  FR[28];  /* 0x240 Filter bank 0 register 1, F0R1 to F13R2. */
} CAN_TypeDef;

/**
 * @brief   Backup registers.
 */
typedef struct {
       uint32_t  RESERVED0;
  __IO uint32_t  DATAR[10];  /* 0x04 Backup data register 1. Index 0 is DATAR1. */
  __IO uint32_t  OCTLR;  /* 0x2C RTC clock calibration register. */
  __IO uint32_t  TPCTLR;  /* 0x30 Tamper control register. */
  __IO uint32_t  TPCSR;  /* 0x34 Tamper control/status register. */
       uint32_t  RESERVED1[2];
  __IO uint32_t  DATAR_H[32];  /* 0x40 Backup data register 11. Index 0 is DATAR11. */
} BKP_TypeDef;

/**
 * @brief   Power control.
 */
typedef struct {
  __IO uint32_t  CTLR;  /* 0x00 Power control register (PWR_CTLR). */
  __I  uint32_t  CSR;  /* 0x04 Power control/status register (PWR_CSR). */
} PWR_TypeDef;

/**
 * @brief   Digital-to-analog converter
 */
typedef struct {
  __IO uint32_t  CR;  /* 0x00 control register */
  __O  uint32_t  SWTRIGR;  /* 0x04 software trigger register */
  __IO uint32_t  DHR12R0;  /* 0x08 channel 12-bit right-aligned data holding register */
  __IO uint32_t  DHR12L0;  /* 0x0C channel 12-bit left-aligned data holding register */
  __IO uint32_t  DHR8R0;  /* 0x10 channel 8-bit right-aligned data holding register */
  __IO uint32_t  DHR12R1;  /* 0x14 channel 12-bit right-aligned data holding register */
  __IO uint32_t  DHR12L1;  /* 0x18 channel 12-bit left-aligned data holding register */
  __IO uint32_t  DHR8R1;  /* 0x1C channel 8-bit right-aligned data holding register */
  __IO uint32_t  DHR12RD;  /* 0x20 dual 12-bit right-aligned data holding register */
  __IO uint32_t  DHR12LD;  /* 0x24 dual 12-bit left aligned data holding register */
  __IO uint32_t  DHR8RD;  /* 0x28 dual 8-bit right aligned data holding register */
  __I  uint32_t  DOR[2];  /* 0x2C channel data output register */
} DAC_TypeDef;

/**
 * @brief   Alternate function I/O.
 */
typedef struct {
  __IO uint32_t  ECR;  /* 0x00 Event Control Register (AFIO_ECR). */
  __IO uint32_t  PCFR1;  /* 0x04 AF remap and debug I/O configuration register (AFIO_PCFR1). */
  __IO uint32_t  EXTICR[4];  /* 0x08 External interrupt configuration registers (AFIO_EXTICRs). */
       uint32_t  RESERVED0;
  __IO uint32_t  PCFR2;  /* 0x1C AF remap and debug I/O configuration register (AFIO_PCFR2). */
} AFIO_TypeDef;

/**
 * @brief   CH32V407/CH32V467 external interrupt and event controller, lines 0..21.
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
 * @brief   Analog to digital converter.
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
  __I  uint32_t  IDATAR1;  /* 0x3C injected data register 1. */
  __I  uint32_t  IDATAR2;  /* 0x40 injected data register x. */
  __I  uint32_t  IDATAR3;  /* 0x44 injected data register x. */
  __I  uint32_t  IDATAR4;  /* 0x48 injected data register x. */
  __I  uint32_t  RDATAR;  /* 0x4C regular data register. */
       uint32_t  RESERVED0;
  __IO uint32_t  AUX;  /* 0x54 ADC time register. */
} ADC_TypeDef;

/**
 * @brief   Advanced timer.
 */
typedef struct {
  __IO uint32_t  CTLR1;  /* 0x00 control register 1. */
  __IO uint32_t  CTLR2;  /* 0x04 control register 2. */
  __IO uint32_t  SMCFGR;  /* 0x08 slave mode control register. */
  __IO uint32_t  DMAINTENR;  /* 0x0C DMA/Interrupt enable register. */
  __IO uint32_t  INTFR;  /* 0x10 status register. */
  __IO uint32_t  SWEVGR;  /* 0x14 event generation register. */
  union {
    __IO uint32_t  CHCTLR_Input[2];  /* 0x18 capture/compare mode register 1 (input mode). */
    __IO uint32_t  CHCTLR_Output[2];  /* 0x18 capture/compare mode register (output mode). */
  };
  __IO uint32_t  CCER;  /* 0x20 capture/compare enable register. */
  __IO uint16_t  CNT;  /* 0x24 counter. */
       uint16_t  RESERVED0;
  __IO uint16_t  PSC;  /* 0x28 prescaler. */
       uint16_t  RESERVED1;
  __IO uint16_t  ATRLR;  /* 0x2C auto-reload register. */
       uint16_t  RESERVED2;
  __IO uint32_t  RPTCR;  /* 0x30 repetition counter register. */
  __IO uint16_t  CHCVR0;  /* 0x34 capture/compare register 1. */
       uint16_t  RESERVED3;
  __IO uint16_t  CHCVR1;  /* 0x38 capture/compare register 1. */
       uint16_t  RESERVED4;
  __IO uint16_t  CHCVR2;  /* 0x3C capture/compare register 1. */
       uint16_t  RESERVED5;
  __IO uint16_t  CHCVR3;  /* 0x40 capture/compare register 1. */
       uint16_t  RESERVED6;
  __IO uint32_t  BDTR;  /* 0x44 break and dead-time register. */
  __IO uint32_t  DMACFGR;  /* 0x48 DMA control register. */
  __IO uint32_t  DMAADR;  /* 0x4C DMA address for full transfer. */
  __IO uint16_t  AUX;  /* 0x50 Dual edge capture register. */
} ADTM_TypeDef;

/**
 * @brief   Secure digital input/output interface.
 */
typedef struct {
  __IO uint32_t  POWER;  /* 0x00 Bits 1:0 = PWRCTRL: Power supply control bits. */
  __IO uint32_t  CLKCR;  /* 0x04 SDI clock control register (SDIO_CLKCR). */
  __IO uint32_t  ARG;  /* 0x08 Bits 31:0 = : Command argument. */
  __IO uint32_t  CMD;  /* 0x0C SDIO command register (SDIO_CMD). */
  __I  uint32_t  RESPCMD;  /* 0x10 SDIO command register. */
  __I  uint32_t  RESP[4];  /* 0x14 Bits 31:0 = CARDSTATUS1. */
  __IO uint32_t  DTIMER;  /* 0x24 Bits 31:0 = DATATIME: Data timeout period. */
  __IO uint32_t  DLEN;  /* 0x28 Bits 24:0 = DATALENGTH: Data length value. */
  __IO uint32_t  DCTRL;  /* 0x2C SDIO data control register (SDIO_DCTRL). */
  __I  uint32_t  DCOUNT;  /* 0x30 Bits 24:0 = DATACOUNT: Data count value. */
  __I  uint32_t  STA;  /* 0x34 SDIO status register (SDIO_STA). */
  __IO uint32_t  ICR;  /* 0x38 SDIO interrupt clear register (SDIO_ICR). */
  __IO uint32_t  MASK;  /* 0x3C SDIO mask register (SDIO_MASK). */
       uint32_t  RESERVED0[2];
  __I  uint32_t  FIFOCNT;  /* 0x48 Bits 23:0 = FIFOCOUNT: Remaining number of words to be written to or read from the FIFO. */
       uint32_t  RESERVED1[5];
  __IO uint32_t  DCTRL2;  /* 0x60 Data control register 2. */
       uint32_t  RESERVED2[7];
  __IO uint32_t  FIFO;  /* 0x80 bits 31:0 = FIFOData: Receive and transmit FIFO data. */
} SDIO_TypeDef;

/**
 * @brief   Channel cluster: CFGR, CNTR, PADDR and MADDR registers.
 */
typedef struct {
  __IO uint32_t  CFGR;  /* 0x00 DMA channel configuration register. */
  __IO uint32_t  CNTR;  /* 0x04 DMA channel number of data register. */
  __IO uint32_t  PADDR;  /* 0x08 DMA channel peripheral address register. */
  __IO uint32_t  MADDR;  /* 0x0C DMA channel memory address register. */
} DMA_CH_TypeDef;

/**
 * @brief   DMA1 controller (13 channels).
 */
typedef struct {
  __I  uint32_t  INTFR;  /* 0x00 DMA1 interrupt status register. */
  __O  uint32_t  INTFCR;  /* 0x04 DMA1 interrupt flag clear register. */
       DMA_CH_TypeDef CH0;
       uint32_t  RESERVED0;
       DMA_CH_TypeDef CH1;
       uint32_t  RESERVED1;
       DMA_CH_TypeDef CH2;
       uint32_t  RESERVED2;
       DMA_CH_TypeDef CH3;
       uint32_t  RESERVED3;
       DMA_CH_TypeDef CH4;
       uint32_t  RESERVED4;
       DMA_CH_TypeDef CH5;
       uint32_t  RESERVED5;
       DMA_CH_TypeDef CH6;
       DMA_CH_TypeDef ECH[6];
  __I  uint32_t  EXTEM_INTFR;  /* 0xF0 DMA1 extended interrupt status register. */
  __O  uint32_t  EXTEM_INTFCR;  /* 0xF4 DMA1 extended interrupt flag clear register. */
} DMA_TypeDef;

/**
 * @brief   DMA2 controller (11 channels).
 */
typedef struct {
  __I  uint32_t  INTFR;  /* 0x00 DMA2 interrupt status register. */
  __O  uint32_t  INTFCR;  /* 0x04 DMA2 interrupt flag clear register. */
       DMA_CH_TypeDef CH0;
       uint32_t  RESERVED0;
       DMA_CH_TypeDef CH1;
       uint32_t  RESERVED1;
       DMA_CH_TypeDef CH2;
       uint32_t  RESERVED2;
       DMA_CH_TypeDef CH3;
       uint32_t  RESERVED3;
       DMA_CH_TypeDef CH4;
       uint32_t  RESERVED4;
       DMA_CH_TypeDef CH5;
       uint32_t  RESERVED5;
       DMA_CH_TypeDef CH6;
       DMA_CH_TypeDef ECH[4];
  __I  uint32_t  EXTEM_INTFR;  /* 0xD0 DMA2 extended interrupt status register. */
  __O  uint32_t  EXTEM_INTFCR;  /* 0xD4 DMA2 extended interrupt flag clear register. */
} DMA2_TypeDef;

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
  __IO uint32_t  HBRSTR;  /* 0x28 HB reset register (RCC_PHBRSTR). */
  __IO uint32_t  CFGR2;  /* 0x2C Clock configuration register2 (RCC_CFGR2). */
  __IO uint32_t  CFGR3;  /* 0x30 Clock configuration register3 (RCC_CFGR3). */
} RCC_TypeDef;

/**
 * @brief   FLASH.
 */
typedef struct {
       uint32_t  RESERVED0;
  __O  uint32_t  KEYR;  /* 0x04 Flash key register. */
  __O  uint32_t  OBKEYR;  /* 0x08 Flash option key register. */
  __IO uint32_t  STATR;  /* 0x0C Status register. */
  __IO uint32_t  CTLR;  /* 0x10 Control register. */
  __O  uint32_t  ADDR;  /* 0x14 Flash address register. */
       uint32_t  RESERVED1;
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
} USB_TypeDef;

/**
 * @brief   Extend configuration.
 */
typedef struct {
  __IO uint32_t  CTR;  /* 0x00 Extension control register. */
  __IO uint32_t  OPA;  /* 0x04 OPA configuration register. */
} EXTEND_TypeDef;

/**
 * @brief   OPA configuration register block.
 */
typedef struct {
  __IO uint32_t  CTLR;  /* 0x00 OPA configuration register. */
} OPA_TypeDef;

/**
 * @brief   Random number generator.
 */
typedef struct {
  __IO uint32_t  CR;  /* 0x00 control register. */
  __IO uint32_t  SR;  /* 0x04 status register. */
  __I  uint32_t  DR;  /* 0x08 data register. */
} RNG_TypeDef;

/**
 * @brief   LCD-TFT Controller.
 */
typedef struct {
  __IO uint32_t  SSCR;  /* 0x00 Synchronization Size Configuration Register. */
  __IO uint32_t  BPCR;  /* 0x04 Back Porch Configuration Register. */
  __IO uint32_t  AWCR;  /* 0x08 Active Width Configuration Register. */
  __IO uint32_t  TWCR;  /* 0x0C Total Width Configuration Register. */
  __IO uint32_t  GCR;  /* 0x10 Global Control Register. */
  __IO uint32_t  SRCR;  /* 0x14 Shadow Reload Configuration Register. */
  __IO uint32_t  BCCR;  /* 0x18 Background Color Configuration Register. */
  __IO uint32_t  IER;  /* 0x1C Interrupt Enable Register. */
  __I  uint32_t  ISR;  /* 0x20 Interrupt Status Register. */
  __O  uint32_t  ICR;  /* 0x24 Interrupt Clear Register. */
  __IO uint32_t  LIPCR;  /* 0x28 Line Interrupt Position Configuration Register. */
  __IO uint32_t  CPSR;  /* 0x2C Current Position Status Register. */
  __I  uint32_t  CDSR;  /* 0x30 Current Display Status Register. */
  __IO uint32_t  L1CR;  /* 0x34 Layerx Control Register. */
  __IO uint32_t  LWHPCR;  /* 0x38 Layerx Window Horizontal Position Configuration Register. */
  __IO uint32_t  LWVPCR;  /* 0x3C Layerx Window Vertical Position Configuration Register. */
  __IO uint32_t  LCKCR;  /* 0x40 Layerx Color Keying Configuration Register. */
  __IO uint32_t  LPFCR;  /* 0x44 Layerx Pixel Format Configuration Register. */
       uint32_t  RESERVED0;
  __IO uint32_t  LDCCR;  /* 0x4C Layerx Default Color Configuration Register. */
       uint32_t  RESERVED1;
  __IO uint32_t  LCFBAR;  /* 0x54 Layerx Color Frame Buffer Address Register. */
  __IO uint32_t  LCFBLR;  /* 0x58 Layerx Color Frame Buffer Length Register. */
  __IO uint32_t  LCFBLNR;  /* 0x5C Layerx ColorFrame Buffer Line Number Register. */
  __O  uint32_t  LCLUTWR;  /* 0x60 Layerx CLUT Write Register. */
} LTDC_TypeDef;

/**
 * @brief   Improved inter-integrated circuit.
 */
typedef struct {
  union {
    __IO uint32_t  CTLR;  /* 0x00 Control register, master message form. */
    __IO uint32_t  CTLR_CCC;  /* 0x00 Control register, CCC message form. */
  };
  __IO uint32_t  CFGR;  /* 0x04 Configuration register. */
       uint32_t  RESERVED0[2];
  __I  uint32_t  RDR;  /* 0x10 Receive data byte register. */
       uint32_t  RESERVED1;
  __O  uint32_t  TDR;  /* 0x18 Transmit data byte register. */
       uint32_t  RESERVED2;
  __IO uint32_t  IBIDR;  /* 0x20 IBI payload data register. */
       uint32_t  RESERVED3[2];
  __O  uint32_t  RESET;  /* 0x2C Reset register. */
  __I  uint32_t  STATR;  /* 0x30 Status register. */
  __I  uint32_t  STATER;  /* 0x34 Status error register. */
       uint32_t  RESERVED4[2];
  __I  uint32_t  RMR;  /* 0x40 Received message register. */
       uint32_t  RESERVED5[3];
  __I  uint32_t  EVR;  /* 0x50 Event register. */
  __IO uint32_t  INTENR;  /* 0x54 Interrupt enable register. */
  __O  uint32_t  CEVR;  /* 0x58 Clear event register. */
       uint32_t  RESERVED6;
  __IO uint32_t  OWNDEVR;  /* 0x60 Own device characteristics register. */
  __IO uint32_t  DEVR[2];  /* 0x64 Target device characteristics register 1. Index 0 is DEVR1. */
  __IO uint32_t  DEVRX[2];  /* 0x6C Target device characteristics register 3. Index 0 is DEVR3. */
       uint32_t  RESERVED7[11];
  __IO uint32_t  TIMINGR0;  /* 0xA0 Timing register 0. */
  __IO uint32_t  TIMINGR1;  /* 0xA4 Timing register 1. */
  __IO uint32_t  TIMINGR2;  /* 0xA8 Timing register 2. */
       uint32_t  RESERVED8[9];
  __I  uint32_t  GETMDSR;  /* 0xD0 Get maximum data speed register. */
} I3C_TypeDef;

/**
 * @brief   ARGB.
 */
typedef struct {
  __IO uint32_t  CTLR;  /* 0x00 ARGB Control Register. */
  __IO uint32_t  DAT_ARR;  /* 0x04 ARGB 0/1 Code Period Configuration Register. */
  __IO uint32_t  RST_ARR;  /* 0x08 ARGB RESET Code Width Configuration Register. */
  __IO uint32_t  CCRL;  /* 0x0C High Level T0H Width Configuration Register. */
  __IO uint32_t  CCRH;  /* 0x10 1-yard high-level T1H width configuration register for ARGB. */
  __IO uint32_t  DAT_CYC;  /* 0x14 ARGB Data Refresh Cycle Length Configuration Register. */
  __IO uint32_t  DATAR;  /* 0x18 ARGB Data Register. */
  __I  uint32_t  STATR;  /* 0x1C ARGB State Register. */
  __I  uint32_t  CNTR;  /* 0x20 ARGB Counter Register. */
} ARGB_TypeDef;

/**
 * @brief   Ethernet MAC, integrated PHY, MMC and IEEE 1588.
 */
typedef struct {
  __IO uint32_t  MACCR;  /* 0x00 Ethernet MAC configuration register */
  __IO uint32_t  MACFFR;  /* 0x04 Ethernet MAC frame filter register */
  __IO uint32_t  MACHTHR;  /* 0x08 Ethernet MAC hash table high register */
  __IO uint32_t  MACHTLR;  /* 0x0C Ethernet MAC hash table low register */
  __IO uint32_t  MACMIIAR;  /* 0x10 Ethernet MAC MII address register */
  __IO uint32_t  MACMIIDR;  /* 0x14 Ethernet MAC MII data register */
  __IO uint32_t  MACFCR;  /* 0x18 Ethernet MAC flow control register */
  __IO uint32_t  MACVLANTR;  /* 0x1C Ethernet MAC VLAN tag register */
       uint32_t  RESERVED0[2];
  __IO uint32_t  MACRWUFFR;  /* 0x28 Ethernet MAC remote wakeup frame filter register */
  __IO uint32_t  MACPMTCSR;  /* 0x2C Ethernet MAC PMT control and status register */
       uint32_t  RESERVED1[2];
  __IO uint32_t  MACSR;  /* 0x38 Ethernet MAC interrupt status register */
  __IO uint32_t  MACIMR;  /* 0x3C Ethernet MAC interrupt mask register */
  __IO uint32_t  MACA0HR;  /* 0x40 Ethernet MAC address 0 high register */
  __IO uint32_t  MACA0LR;  /* 0x44 Ethernet MAC address 0 low register */
  __IO uint32_t  MACA1HR;  /* 0x48 Ethernet MAC address 1 high register */
  __IO uint32_t  MACA1LR;  /* 0x4C Ethernet MAC address 1 low register */
  __IO uint32_t  MACA2HR;  /* 0x50 Ethernet MAC address 2 high register */
  __IO uint32_t  MACA2LR;  /* 0x54 Ethernet MAC address 2 low register */
  __IO uint32_t  MACA3HR;  /* 0x58 Ethernet MAC address 3 high register */
  __IO uint32_t  MACA3LR;  /* 0x5C Ethernet MAC address 3 low register */
       uint32_t  RESERVED2[8];
  __IO uint32_t  PHY_CR;  /* 0x80 PHY configure register. */
       uint32_t  RESERVED3[31];
  __IO uint32_t  MMCCR;  /* 0x100 Ethernet MMC control register (ETH_MMCCR). */
  __IO uint32_t  MMCRIR;  /* 0x104 Ethernet MMC receive interrupt register (ETH_MMCRIR). */
  __IO uint32_t  MMCTIR;  /* 0x108 Ethernet MMC transmit interrupt register (ETH_MMCTIR). */
  __IO uint32_t  MMCRIMR;  /* 0x10C Ethernet MMC receive interrupt mask register (ETH_MMCRIMR). */
  __IO uint32_t  MMCTIMR;  /* 0x110 Ethernet MMC transmit interrupt mask register (ETH_MMCTIMR). */
       uint32_t  RESERVED4[14];
  __I  uint32_t  MMCTGFSCCR;  /* 0x14C Ethernet MMC transmitted good frames after a single collision counter. */
  __I  uint32_t  MMCTGFMSCCR;  /* 0x150 Ethernet MMC transmitted good frames after more than a single collision. */
       uint32_t  RESERVED5[5];
  __I  uint32_t  MMCTGFCR;  /* 0x168 Ethernet MMC transmitted good frames counter register. */
       uint32_t  RESERVED6[10];
  __I  uint32_t  MMCRFCECR;  /* 0x194 Ethernet MMC received frames with CRC error counter register. */
  __I  uint32_t  MMCRFAECR;  /* 0x198 Ethernet MMC received frames with alignment error counter register. */
  __I  uint32_t  MMCRAFCR;  /* 0x19C Ethernet MMC received frames counter register. */
  __I  uint32_t  STATE;  /* 0x1A0 Ethernet state machine register. */
       uint32_t  RESERVED7[8];
  __I  uint32_t  MMCRGUFCR;  /* 0x1C4 MMC received good unicast frames counter register. */
       uint32_t  RESERVED8[334];
  __IO uint32_t  PTPTSCR;  /* 0x700 Ethernet PTP time stamp control register (ETH_PTPTSCR). */
  __IO uint32_t  PTPSSIR;  /* 0x704 Ethernet PTP subsecond increment register. */
  __I  uint32_t  PTPTSHR;  /* 0x708 Ethernet PTP time stamp high register. */
  __I  uint32_t  PTPTSLR;  /* 0x70C Ethernet PTP time stamp low register (ETH_PTPTSLR). */
  __IO uint32_t  PTPTSHUR;  /* 0x710 Ethernet PTP time stamp high update register. */
  __IO uint32_t  PTPTSLUR;  /* 0x714 Ethernet PTP time stamp low update register (ETH_PTPTSLUR). */
  __IO uint32_t  PTPTSAR;  /* 0x718 Ethernet PTP time stamp addend register. */
  __IO uint32_t  PTPTTHR;  /* 0x71C Ethernet PTP target time high register. */
  __IO uint32_t  PTPTTLR;  /* 0x720 Ethernet PTP target time low register. */
       uint32_t  RESERVED9[567];
  __IO uint32_t  DMABMR;  /* 0x1000 Ethernet DMA bus mode register */
  __IO uint32_t  DMATPDR;  /* 0x1004 Ethernet DMA transmit poll demand register */
  __IO uint32_t  DMARPDR;  /* 0x1008 Ethernet DMA receive poll demand register */
  __IO uint32_t  DMARDLAR;  /* 0x100C Ethernet DMA receive descriptor list address register */
  __IO uint32_t  DMATDLAR;  /* 0x1010 Ethernet DMA transmit descriptor list address register */
  __IO uint32_t  DMASR;  /* 0x1014 Ethernet DMA status register */
  __IO uint32_t  DMAOMR;  /* 0x1018 Ethernet DMA operation mode register */
  __IO uint32_t  DMAIER;  /* 0x101C Ethernet DMA interrupt enable register */
  __I  uint32_t  DMAMFBOCR;  /* 0x1020 Ethernet DMA missed frame and buffer overflow counter register */
       uint32_t  RESERVED10[9];
  __I  uint32_t  DMACHTDR;  /* 0x1048 Ethernet DMA current host transmit descriptor register */
  __I  uint32_t  DMACHRDR;  /* 0x104C Ethernet DMA current host receive descriptor register */
  __I  uint32_t  DMACHTBAR;  /* 0x1050 Ethernet DMA current host transmit buffer address register */
  __I  uint32_t  DMACHRBAR;  /* 0x1054 Ethernet DMA current host receive buffer address register */
} ETH_TypeDef;

/**
 * @brief   Digital Video Port.
 */
typedef struct {
  __IO uint8_t   CR0;  /* 0x00 Digital Video control register. (DVP_CR0). */
  __IO uint8_t   CR1;  /* 0x01 Digital Video control register. (DVP_CR1). */
  __IO uint8_t   IER;  /* 0x02 Digital Video Interrupt register. (DVP_IER). */
       uint8_t   RESERVED0;
  __IO uint16_t  ROW_NUM;  /* 0x04 Image line count configuration register. (DVP_ROW_NUM). */
  __IO uint16_t  COL_NUM;  /* 0x06 Image column number configuration register. (DVP_COL_NUM). */
  __IO uint32_t  DMA_BUF0;  /* 0x08 Digital Video DMA address register. (DVP_DMA_BUF0). */
  __IO uint32_t  DMA_BUF1;  /* 0x0C Digital Video DMA address register. (DVP_DMA_BUF1). */
  __IO uint8_t   IFR;  /* 0x10 Digital Video Flag register. (DVP_IFR). */
  __I  uint8_t   STATUS;  /* 0x11 Digital Video STATUS register. (DVP_STATUS). */
       uint16_t  RESERVED1;
  __I  uint16_t  ROW_CNT;  /* 0x14 Digital Video line counter register. (DVP_ROW_CNT). */
       uint16_t  RESERVED2;
  __IO uint16_t  HOFFCNT;  /* 0x18 Digital Video horizontal displacement register. (DVP_HOFFCNT). */
  __IO uint16_t  VST;  /* 0x1A Digital Video line number register. (DVP_VST). */
  __IO uint16_t  CAPCNT;  /* 0x1C Digital Video Capture count register. (DVP_CAPCNT). */
  __IO uint16_t  VLINE;  /* 0x1E Digital Video Vertical line count register. (DVP_VLINE). */
  __I  uint32_t  DR;  /* 0x20 Digital Video Data register. (DVP_DR). */
} DVP_TypeDef;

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
#define TIM5_BASE                               0x40000C00U
#define TIM6_BASE                               0x40001000U
#define TIM7_BASE                               0x40001400U
#define USART6_BASE                             0x40001800U
#define USART7_BASE                             0x40001C00U
#define USART8_BASE                             0x40002000U
#define RTC_BASE                                0x40002800U
#define WWDG_BASE                               0x40002C00U
#define IWDG_BASE                               0x40003000U
#define SPI2_BASE                               0x40003800U
#define SPI3_BASE                               0x40003C00U
#define USART2_BASE                             0x40004400U
#define USART3_BASE                             0x40004800U
#define USART4_BASE                             0x40004C00U
#define USART5_BASE                             0x40005000U
#define I2C_BASE                                0x40005400U
#define CAN1_BASE                               0x40006400U
#define BKP_BASE                                0x40006C00U
#define PWR_BASE                                0x40007000U
#define DAC1_BASE                               0x40007400U
#define USART9_BASE                             0x40007800U
#define USART10_BASE                            0x40007C00U
#define AFIO_BASE                               0x40010000U
#define EXTI_BASE                               0x40010400U
#define GPIOA_BASE                              0x40010800U
#define GPIOB_BASE                              0x40010C00U
#define GPIOC_BASE                              0x40011000U
#define GPIOD_BASE                              0x40011400U
#define GPIOE_BASE                              0x40011800U
#define ADC1_BASE                               0x40012400U
#define ADC2_BASE                               0x40012800U
#define TIM1_BASE                               0x40012C00U
#define SPI1_BASE                               0x40013000U
#define TIM8_BASE                               0x40013400U
#define USART1_BASE                             0x40013800U
#define SDIO_BASE                               0x40018000U
#define DMA1_BASE                               0x40020000U
#define DMA2_BASE                               0x40020400U
#define RCC_BASE                                0x40021000U
#define FLASH_BASE                              0x40022000U
#define CRC_BASE                                0x40023000U
#define USBHS2_BASE                             0x40023400U
#define EXTEND_BASE                             0x40023800U
#define OPA_BASE                                0x40023804U
#define RNG_BASE                                0x40023C00U
#define USBHS1_BASE                             0x40024000U
#define LTDC_BASE                               0x40024800U
#define I3C_BASE                                0x40024C00U
#define ARGB_BASE                               0x40025000U
#define ETH_BASE                                0x40028000U
#define DVP_BASE                                0x50050000U
#define FSMC_BASE                               0xA0000000U

#define TIM2                                    ((GPTM_TypeDef *)TIM2_BASE)
#define TIM3                                    ((GPTM_TypeDef *)TIM3_BASE)
#define TIM4                                    ((GPTM_TypeDef *)TIM4_BASE)
#define TIM5                                    ((GPTM_TypeDef *)TIM5_BASE)
#define TIM6                                    ((BCTM_TypeDef *)TIM6_BASE)
#define TIM7                                    ((BCTM_TypeDef *)TIM7_BASE)
#define USART6                                  ((USART_TypeDef *)USART6_BASE)
#define USART7                                  ((USART_TypeDef *)USART7_BASE)
#define USART8                                  ((USART_TypeDef *)USART8_BASE)
#define RTC                                     ((RTC_TypeDef *)RTC_BASE)
#define WWDG                                    ((WWDG_TypeDef *)WWDG_BASE)
#define IWDG                                    ((IWDG_TypeDef *)IWDG_BASE)
#define SPI2                                    ((SPI_TypeDef *)SPI2_BASE)
#define SPI3                                    ((SPI_TypeDef *)SPI3_BASE)
#define USART2                                  ((USART_TypeDef *)USART2_BASE)
#define USART3                                  ((USART_TypeDef *)USART3_BASE)
#define USART4                                  ((USART_TypeDef *)USART4_BASE)
#define USART5                                  ((USART_TypeDef *)USART5_BASE)
#define I2C                                     ((I2C_TypeDef *)I2C_BASE)
#define CAN1                                    ((CAN_TypeDef *)CAN1_BASE)
#define BKP                                     ((BKP_TypeDef *)BKP_BASE)
#define PWR                                     ((PWR_TypeDef *)PWR_BASE)
#define DAC1                                    ((DAC_TypeDef *)DAC1_BASE)
#define USART9                                  ((USART_TypeDef *)USART9_BASE)
#define USART10                                 ((USART_TypeDef *)USART10_BASE)
#define AFIO                                    ((AFIO_TypeDef *)AFIO_BASE)
#define EXTI                                    ((EXTI_TypeDef *)EXTI_BASE)
#define GPIOA                                   ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB                                   ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC                                   ((GPIO_TypeDef *)GPIOC_BASE)
#define GPIOD                                   ((GPIO_TypeDef *)GPIOD_BASE)
#define GPIOE                                   ((GPIO_TypeDef *)GPIOE_BASE)
#define ADC1                                    ((ADC_TypeDef *)ADC1_BASE)
#define ADC2                                    ((ADC_TypeDef *)ADC2_BASE)
#define TIM1                                    ((ADTM_TypeDef *)TIM1_BASE)
#define SPI1                                    ((SPI_TypeDef *)SPI1_BASE)
#define TIM8                                    ((ADTM_TypeDef *)TIM8_BASE)
#define USART1                                  ((USART_TypeDef *)USART1_BASE)
#define SDIO                                    ((SDIO_TypeDef *)SDIO_BASE)
#define DMA1                                    ((DMA_TypeDef *)DMA1_BASE)
#define DMA2                                    ((DMA2_TypeDef *)DMA2_BASE)
#define RCC                                     ((RCC_TypeDef *)RCC_BASE)
#define FLASH                                   ((FLASH_TypeDef *)FLASH_BASE)
#define CRC                                     ((CRC_TypeDef *)CRC_BASE)
#define USBHS2                                  ((USB_TypeDef *)USBHS2_BASE)
#define EXTEND                                  ((EXTEND_TypeDef *)EXTEND_BASE)
#define OPA                                     ((OPA_TypeDef *)OPA_BASE)
#define RNG                                     ((RNG_TypeDef *)RNG_BASE)
#define USBHS1                                  ((USB_TypeDef *)USBHS1_BASE)
#define LTDC                                    ((LTDC_TypeDef *)LTDC_BASE)
#define I3C                                     ((I3C_TypeDef *)I3C_BASE)
#define ARGB                                    ((ARGB_TypeDef *)ARGB_BASE)
#define ETH                                     ((ETH_TypeDef *)ETH_BASE)
#define DVP                                     ((DVP_TypeDef *)DVP_BASE)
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
/* ADC (v4x7) fields.                                                        */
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
#define ADC_STATR_RSTN_Pos                      31U
#define ADC_STATR_RSTN_Msk                      (0x1U << ADC_STATR_RSTN_Pos)
#define ADC_STATR_RSTN                          ADC_STATR_RSTN_Msk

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
#define ADC_CTLR1_DUALMOD_Pos                   16U
#define ADC_CTLR1_DUALMOD_Msk                   (0xFU << ADC_CTLR1_DUALMOD_Pos)
#define ADC_CTLR1_DUALMOD                       ADC_CTLR1_DUALMOD_Msk
#define ADC_CTLR1_JAWDEN_Pos                    22U
#define ADC_CTLR1_JAWDEN_Msk                    (0x1U << ADC_CTLR1_JAWDEN_Pos)
#define ADC_CTLR1_JAWDEN                        ADC_CTLR1_JAWDEN_Msk
#define ADC_CTLR1_AWDEN_Pos                     23U
#define ADC_CTLR1_AWDEN_Msk                     (0x1U << ADC_CTLR1_AWDEN_Pos)
#define ADC_CTLR1_AWDEN                         ADC_CTLR1_AWDEN_Msk
#define ADC_CTLR1_ANA_RST_Pos                   30U
#define ADC_CTLR1_ANA_RST_Msk                   (0x1U << ADC_CTLR1_ANA_RST_Pos)
#define ADC_CTLR1_ANA_RST                       ADC_CTLR1_ANA_RST_Msk
#define ADC_CTLR1_SW_PRE_Pos                    31U
#define ADC_CTLR1_SW_PRE_Msk                    (0x1U << ADC_CTLR1_SW_PRE_Pos)
#define ADC_CTLR1_SW_PRE                        ADC_CTLR1_SW_PRE_Msk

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
#define ADC_CTLR2_SWSTART_Pos                   22U
#define ADC_CTLR2_SWSTART_Msk                   (0x1U << ADC_CTLR2_SWSTART_Pos)
#define ADC_CTLR2_SWSTART                       ADC_CTLR2_SWSTART_Msk
#define ADC_CTLR2_TSVREFE_Pos                   23U
#define ADC_CTLR2_TSVREFE_Msk                   (0x1U << ADC_CTLR2_TSVREFE_Pos)
#define ADC_CTLR2_TSVREFE                       ADC_CTLR2_TSVREFE_Msk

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

/* ADC_IDATAR1 */
#define ADC_IDATAR1_JDATA_Pos                   0U
#define ADC_IDATAR1_JDATA_Msk                   (0xFFFFU << ADC_IDATAR1_JDATA_Pos)
#define ADC_IDATAR1_JDATA                       ADC_IDATAR1_JDATA_Msk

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
#define ADC_RDATAR_ADC2DATA_Pos                 16U
#define ADC_RDATAR_ADC2DATA_Msk                 (0xFFFFU << ADC_RDATAR_ADC2DATA_Pos)
#define ADC_RDATAR_ADC2DATA                     ADC_RDATAR_ADC2DATA_Msk

/* ADC_AUX */
#define ADC_AUX_ADC_SMP_SEL0_Pos                0U
#define ADC_AUX_ADC_SMP_SEL0_Msk                (0x1U << ADC_AUX_ADC_SMP_SEL0_Pos)
#define ADC_AUX_ADC_SMP_SEL0                    ADC_AUX_ADC_SMP_SEL0_Msk
#define ADC_AUX_ADC_SMP_SEL1_Pos                1U
#define ADC_AUX_ADC_SMP_SEL1_Msk                (0x1U << ADC_AUX_ADC_SMP_SEL1_Pos)
#define ADC_AUX_ADC_SMP_SEL1                    ADC_AUX_ADC_SMP_SEL1_Msk
#define ADC_AUX_ADC_SMP_SEL2_Pos                2U
#define ADC_AUX_ADC_SMP_SEL2_Msk                (0x1U << ADC_AUX_ADC_SMP_SEL2_Pos)
#define ADC_AUX_ADC_SMP_SEL2                    ADC_AUX_ADC_SMP_SEL2_Msk
#define ADC_AUX_ADC_SMP_SEL3_Pos                3U
#define ADC_AUX_ADC_SMP_SEL3_Msk                (0x1U << ADC_AUX_ADC_SMP_SEL3_Pos)
#define ADC_AUX_ADC_SMP_SEL3                    ADC_AUX_ADC_SMP_SEL3_Msk
#define ADC_AUX_ADC_SMP_SEL4_Pos                4U
#define ADC_AUX_ADC_SMP_SEL4_Msk                (0x1U << ADC_AUX_ADC_SMP_SEL4_Pos)
#define ADC_AUX_ADC_SMP_SEL4                    ADC_AUX_ADC_SMP_SEL4_Msk
#define ADC_AUX_ADC_SMP_SEL5_Pos                5U
#define ADC_AUX_ADC_SMP_SEL5_Msk                (0x1U << ADC_AUX_ADC_SMP_SEL5_Pos)
#define ADC_AUX_ADC_SMP_SEL5                    ADC_AUX_ADC_SMP_SEL5_Msk
#define ADC_AUX_ADC_SMP_SEL6_Pos                6U
#define ADC_AUX_ADC_SMP_SEL6_Msk                (0x1U << ADC_AUX_ADC_SMP_SEL6_Pos)
#define ADC_AUX_ADC_SMP_SEL6                    ADC_AUX_ADC_SMP_SEL6_Msk
#define ADC_AUX_ADC_SMP_SEL7_Pos                7U
#define ADC_AUX_ADC_SMP_SEL7_Msk                (0x1U << ADC_AUX_ADC_SMP_SEL7_Pos)
#define ADC_AUX_ADC_SMP_SEL7                    ADC_AUX_ADC_SMP_SEL7_Msk
#define ADC_AUX_ADC_SMP_SEL8_Pos                8U
#define ADC_AUX_ADC_SMP_SEL8_Msk                (0x1U << ADC_AUX_ADC_SMP_SEL8_Pos)
#define ADC_AUX_ADC_SMP_SEL8                    ADC_AUX_ADC_SMP_SEL8_Msk
#define ADC_AUX_ADC_SMP_SEL9_Pos                9U
#define ADC_AUX_ADC_SMP_SEL9_Msk                (0x1U << ADC_AUX_ADC_SMP_SEL9_Pos)
#define ADC_AUX_ADC_SMP_SEL9                    ADC_AUX_ADC_SMP_SEL9_Msk
#define ADC_AUX_ADC_SMP_SEL10_Pos               10U
#define ADC_AUX_ADC_SMP_SEL10_Msk               (0x1U << ADC_AUX_ADC_SMP_SEL10_Pos)
#define ADC_AUX_ADC_SMP_SEL10                   ADC_AUX_ADC_SMP_SEL10_Msk
#define ADC_AUX_ADC_SMP_SEL11_Pos               11U
#define ADC_AUX_ADC_SMP_SEL11_Msk               (0x1U << ADC_AUX_ADC_SMP_SEL11_Pos)
#define ADC_AUX_ADC_SMP_SEL11                   ADC_AUX_ADC_SMP_SEL11_Msk
#define ADC_AUX_ADC_SMP_SEL12_Pos               12U
#define ADC_AUX_ADC_SMP_SEL12_Msk               (0x1U << ADC_AUX_ADC_SMP_SEL12_Pos)
#define ADC_AUX_ADC_SMP_SEL12                   ADC_AUX_ADC_SMP_SEL12_Msk
#define ADC_AUX_ADC_SMP_SEL13_Pos               13U
#define ADC_AUX_ADC_SMP_SEL13_Msk               (0x1U << ADC_AUX_ADC_SMP_SEL13_Pos)
#define ADC_AUX_ADC_SMP_SEL13                   ADC_AUX_ADC_SMP_SEL13_Msk
#define ADC_AUX_ADC_SMP_SEL14_Pos               14U
#define ADC_AUX_ADC_SMP_SEL14_Msk               (0x1U << ADC_AUX_ADC_SMP_SEL14_Pos)
#define ADC_AUX_ADC_SMP_SEL14                   ADC_AUX_ADC_SMP_SEL14_Msk
#define ADC_AUX_ADC_SMP_SEL15_Pos               15U
#define ADC_AUX_ADC_SMP_SEL15_Msk               (0x1U << ADC_AUX_ADC_SMP_SEL15_Pos)
#define ADC_AUX_ADC_SMP_SEL15                   ADC_AUX_ADC_SMP_SEL15_Msk
#define ADC_AUX_ADC_SMP_SEL16_Pos               16U
#define ADC_AUX_ADC_SMP_SEL16_Msk               (0x1U << ADC_AUX_ADC_SMP_SEL16_Pos)
#define ADC_AUX_ADC_SMP_SEL16                   ADC_AUX_ADC_SMP_SEL16_Msk
#define ADC_AUX_ADC_SMP_SEL17_Pos               17U
#define ADC_AUX_ADC_SMP_SEL17_Msk               (0x1U << ADC_AUX_ADC_SMP_SEL17_Pos)
#define ADC_AUX_ADC_SMP_SEL17                   ADC_AUX_ADC_SMP_SEL17_Msk

/*===========================================================================*/
/* AFIO (v4x7) fields.                                                       */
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
#define AFIO_PCFR1_SPI1_RM_Pos                  0U
#define AFIO_PCFR1_SPI1_RM_Msk                  (0x1U << AFIO_PCFR1_SPI1_RM_Pos)
#define AFIO_PCFR1_SPI1_RM                      AFIO_PCFR1_SPI1_RM_Msk
#define AFIO_PCFR1_I2C_RM_Pos                   1U
#define AFIO_PCFR1_I2C_RM_Msk                   (0x1U << AFIO_PCFR1_I2C_RM_Pos)
#define AFIO_PCFR1_I2C_RM                       AFIO_PCFR1_I2C_RM_Msk
#define AFIO_PCFR1_USART1_RM_Pos                2U
#define AFIO_PCFR1_USART1_RM_Msk                (0x1U << AFIO_PCFR1_USART1_RM_Pos)
#define AFIO_PCFR1_USART1_RM                    AFIO_PCFR1_USART1_RM_Msk
#define AFIO_PCFR1_USART2_RM_Pos                3U
#define AFIO_PCFR1_USART2_RM_Msk                (0x1U << AFIO_PCFR1_USART2_RM_Pos)
#define AFIO_PCFR1_USART2_RM                    AFIO_PCFR1_USART2_RM_Msk
#define AFIO_PCFR1_USART3_RM_Pos                4U
#define AFIO_PCFR1_USART3_RM_Msk                (0x3U << AFIO_PCFR1_USART3_RM_Pos)
#define AFIO_PCFR1_USART3_RM                    AFIO_PCFR1_USART3_RM_Msk
#define AFIO_PCFR1_TIM1_RM_Pos                  6U
#define AFIO_PCFR1_TIM1_RM_Msk                  (0x3U << AFIO_PCFR1_TIM1_RM_Pos)
#define AFIO_PCFR1_TIM1_RM                      AFIO_PCFR1_TIM1_RM_Msk
#define AFIO_PCFR1_TIM2_RM_Pos                  8U
#define AFIO_PCFR1_TIM2_RM_Msk                  (0x3U << AFIO_PCFR1_TIM2_RM_Pos)
#define AFIO_PCFR1_TIM2_RM                      AFIO_PCFR1_TIM2_RM_Msk
#define AFIO_PCFR1_TIM3_RM_Pos                  10U
#define AFIO_PCFR1_TIM3_RM_Msk                  (0x3U << AFIO_PCFR1_TIM3_RM_Pos)
#define AFIO_PCFR1_TIM3_RM                      AFIO_PCFR1_TIM3_RM_Msk
#define AFIO_PCFR1_TIM4_RM_Pos                  12U
#define AFIO_PCFR1_TIM4_RM_Msk                  (0x1U << AFIO_PCFR1_TIM4_RM_Pos)
#define AFIO_PCFR1_TIM4_RM                      AFIO_PCFR1_TIM4_RM_Msk
#define AFIO_PCFR1_CAN1_RM_Pos                  13U
#define AFIO_PCFR1_CAN1_RM_Msk                  (0x3U << AFIO_PCFR1_CAN1_RM_Pos)
#define AFIO_PCFR1_CAN1_RM                      AFIO_PCFR1_CAN1_RM_Msk
#define AFIO_PCFR1_PD0PD1_RM_Pos                15U
#define AFIO_PCFR1_PD0PD1_RM_Msk                (0x1U << AFIO_PCFR1_PD0PD1_RM_Pos)
#define AFIO_PCFR1_PD0PD1_RM                    AFIO_PCFR1_PD0PD1_RM_Msk
#define AFIO_PCFR1_TIM5CH4_RM_Pos               16U
#define AFIO_PCFR1_TIM5CH4_RM_Msk               (0x1U << AFIO_PCFR1_TIM5CH4_RM_Pos)
#define AFIO_PCFR1_TIM5CH4_RM                   AFIO_PCFR1_TIM5CH4_RM_Msk
#define AFIO_PCFR1_ADC1_ETRGINJ_RM_Pos          17U
#define AFIO_PCFR1_ADC1_ETRGINJ_RM_Msk          (0x1U << AFIO_PCFR1_ADC1_ETRGINJ_RM_Pos)
#define AFIO_PCFR1_ADC1_ETRGINJ_RM              AFIO_PCFR1_ADC1_ETRGINJ_RM_Msk
#define AFIO_PCFR1_ADC1_ETRGREG_RM_Pos          18U
#define AFIO_PCFR1_ADC1_ETRGREG_RM_Msk          (0x1U << AFIO_PCFR1_ADC1_ETRGREG_RM_Pos)
#define AFIO_PCFR1_ADC1_ETRGREG_RM              AFIO_PCFR1_ADC1_ETRGREG_RM_Msk
#define AFIO_PCFR1_ADC2_ETRGINJ_RM_Pos          19U
#define AFIO_PCFR1_ADC2_ETRGINJ_RM_Msk          (0x1U << AFIO_PCFR1_ADC2_ETRGINJ_RM_Pos)
#define AFIO_PCFR1_ADC2_ETRGINJ_RM              AFIO_PCFR1_ADC2_ETRGINJ_RM_Msk
#define AFIO_PCFR1_ADC2_ETRGREG_RM_Pos          20U
#define AFIO_PCFR1_ADC2_ETRGREG_RM_Msk          (0x1U << AFIO_PCFR1_ADC2_ETRGREG_RM_Pos)
#define AFIO_PCFR1_ADC2_ETRGREG_RM              AFIO_PCFR1_ADC2_ETRGREG_RM_Msk
#define AFIO_PCFR1_SW_CFG_Pos                   24U
#define AFIO_PCFR1_SW_CFG_Msk                   (0x7U << AFIO_PCFR1_SW_CFG_Pos)
#define AFIO_PCFR1_SW_CFG                       AFIO_PCFR1_SW_CFG_Msk
#define AFIO_PCFR1_SPI3_RM_Pos                  28U
#define AFIO_PCFR1_SPI3_RM_Msk                  (0x1U << AFIO_PCFR1_SPI3_RM_Pos)
#define AFIO_PCFR1_SPI3_RM                      AFIO_PCFR1_SPI3_RM_Msk
#define AFIO_PCFR1_TIM2ITR1_RM_Pos              29U
#define AFIO_PCFR1_TIM2ITR1_RM_Msk              (0x1U << AFIO_PCFR1_TIM2ITR1_RM_Pos)
#define AFIO_PCFR1_TIM2ITR1_RM                  AFIO_PCFR1_TIM2ITR1_RM_Msk
#define AFIO_PCFR1_PTP_PPS_RM_Pos               30U
#define AFIO_PCFR1_PTP_PPS_RM_Msk               (0x1U << AFIO_PCFR1_PTP_PPS_RM_Pos)
#define AFIO_PCFR1_PTP_PPS_RM                   AFIO_PCFR1_PTP_PPS_RM_Msk
#define AFIO_PCFR1_ETHPHY_LED_RM_Pos            31U
#define AFIO_PCFR1_ETHPHY_LED_RM_Msk            (0x1U << AFIO_PCFR1_ETHPHY_LED_RM_Pos)
#define AFIO_PCFR1_ETHPHY_LED_RM                AFIO_PCFR1_ETHPHY_LED_RM_Msk

/* AFIO_EXTICR */
#define AFIO_EXTICR_EXTI_Pos(n)                 (0U + ((n) * 4U))
#define AFIO_EXTICR_EXTI_Msk(n)                 (0xFU << AFIO_EXTICR_EXTI_Pos(n))

/* AFIO_PCFR2 */
#define AFIO_PCFR2_FSMC_RM_Pos                  0U
#define AFIO_PCFR2_FSMC_RM_Msk                  (0x1U << AFIO_PCFR2_FSMC_RM_Pos)
#define AFIO_PCFR2_FSMC_RM                      AFIO_PCFR2_FSMC_RM_Msk
#define AFIO_PCFR2_TIM8_RM_Pos                  2U
#define AFIO_PCFR2_TIM8_RM_Msk                  (0x1U << AFIO_PCFR2_TIM8_RM_Pos)
#define AFIO_PCFR2_TIM8_RM                      AFIO_PCFR2_TIM8_RM_Msk
#define AFIO_PCFR2_FSMC_NADV_Pos                10U
#define AFIO_PCFR2_FSMC_NADV_Msk                (0x1U << AFIO_PCFR2_FSMC_NADV_Pos)
#define AFIO_PCFR2_FSMC_NADV                    AFIO_PCFR2_FSMC_NADV_Msk
#define AFIO_PCFR2_LTDC_RM_Pos                  11U
#define AFIO_PCFR2_LTDC_RM_Msk                  (0x1U << AFIO_PCFR2_LTDC_RM_Pos)
#define AFIO_PCFR2_LTDC_RM                      AFIO_PCFR2_LTDC_RM_Msk
#define AFIO_PCFR2_SDIO_RM_Pos                  12U
#define AFIO_PCFR2_SDIO_RM_Msk                  (0x1U << AFIO_PCFR2_SDIO_RM_Pos)
#define AFIO_PCFR2_SDIO_RM                      AFIO_PCFR2_SDIO_RM_Msk
#define AFIO_PCFR2_DVP_RM_Pos                   13U
#define AFIO_PCFR2_DVP_RM_Msk                   (0x1U << AFIO_PCFR2_DVP_RM_Pos)
#define AFIO_PCFR2_DVP_RM                       AFIO_PCFR2_DVP_RM_Msk
#define AFIO_PCFR2_I3C_RM_Pos                   14U
#define AFIO_PCFR2_I3C_RM_Msk                   (0x1U << AFIO_PCFR2_I3C_RM_Pos)
#define AFIO_PCFR2_I3C_RM                       AFIO_PCFR2_I3C_RM_Msk
#define AFIO_PCFR2_USART4_RM_Pos                16U
#define AFIO_PCFR2_USART4_RM_Msk                (0x3U << AFIO_PCFR2_USART4_RM_Pos)
#define AFIO_PCFR2_USART4_RM                    AFIO_PCFR2_USART4_RM_Msk
#define AFIO_PCFR2_USART5_RM_Pos                18U
#define AFIO_PCFR2_USART5_RM_Msk                (0x3U << AFIO_PCFR2_USART5_RM_Pos)
#define AFIO_PCFR2_USART5_RM                    AFIO_PCFR2_USART5_RM_Msk
#define AFIO_PCFR2_USART6_RM_Pos                20U
#define AFIO_PCFR2_USART6_RM_Msk                (0x3U << AFIO_PCFR2_USART6_RM_Pos)
#define AFIO_PCFR2_USART6_RM                    AFIO_PCFR2_USART6_RM_Msk
#define AFIO_PCFR2_USART7_RM_Pos                22U
#define AFIO_PCFR2_USART7_RM_Msk                (0x3U << AFIO_PCFR2_USART7_RM_Pos)
#define AFIO_PCFR2_USART7_RM                    AFIO_PCFR2_USART7_RM_Msk
#define AFIO_PCFR2_USART8_RM_Pos                24U
#define AFIO_PCFR2_USART8_RM_Msk                (0x3U << AFIO_PCFR2_USART8_RM_Pos)
#define AFIO_PCFR2_USART8_RM                    AFIO_PCFR2_USART8_RM_Msk
#define AFIO_PCFR2_USART1_RM1_Pos               26U
#define AFIO_PCFR2_USART1_RM1_Msk               (0x1U << AFIO_PCFR2_USART1_RM1_Pos)
#define AFIO_PCFR2_USART1_RM1                   AFIO_PCFR2_USART1_RM1_Msk
#define AFIO_PCFR2_USART9_RM_Pos                28U
#define AFIO_PCFR2_USART9_RM_Msk                (0x3U << AFIO_PCFR2_USART9_RM_Pos)
#define AFIO_PCFR2_USART9_RM                    AFIO_PCFR2_USART9_RM_Msk
#define AFIO_PCFR2_USART10_RM_Pos               30U
#define AFIO_PCFR2_USART10_RM_Msk               (0x3U << AFIO_PCFR2_USART10_RM_Pos)
#define AFIO_PCFR2_USART10_RM                   AFIO_PCFR2_USART10_RM_Msk

/*===========================================================================*/
/* ARGB (v4x7) fields.                                                       */
/*===========================================================================*/

/* ARGB_CTLR */
#define ARGB_CTLR_TE_Pos                        0U
#define ARGB_CTLR_TE_Msk                        (0x1U << ARGB_CTLR_TE_Pos)
#define ARGB_CTLR_TE                            ARGB_CTLR_TE_Msk
#define ARGB_CTLR_DMAEN_Pos                     1U
#define ARGB_CTLR_DMAEN_Msk                     (0x1U << ARGB_CTLR_DMAEN_Pos)
#define ARGB_CTLR_DMAEN                         ARGB_CTLR_DMAEN_Msk
#define ARGB_CTLR_MODE_Pos                      2U
#define ARGB_CTLR_MODE_Msk                      (0x1U << ARGB_CTLR_MODE_Pos)
#define ARGB_CTLR_MODE                          ARGB_CTLR_MODE_Msk
#define ARGB_CTLR_LSB_Pos                       3U
#define ARGB_CTLR_LSB_Msk                       (0x1U << ARGB_CTLR_LSB_Pos)
#define ARGB_CTLR_LSB                           ARGB_CTLR_LSB_Msk
#define ARGB_CTLR_FRHIE_Pos                     8U
#define ARGB_CTLR_FRHIE_Msk                     (0x1U << ARGB_CTLR_FRHIE_Pos)
#define ARGB_CTLR_FRHIE                         ARGB_CTLR_FRHIE_Msk
#define ARGB_CTLR_RSTIE_Pos                     9U
#define ARGB_CTLR_RSTIE_Msk                     (0x1U << ARGB_CTLR_RSTIE_Pos)
#define ARGB_CTLR_RSTIE                         ARGB_CTLR_RSTIE_Msk
#define ARGB_CTLR_TCIE_Pos                      10U
#define ARGB_CTLR_TCIE_Msk                      (0x1U << ARGB_CTLR_TCIE_Pos)
#define ARGB_CTLR_TCIE                          ARGB_CTLR_TCIE_Msk
#define ARGB_CTLR_BYTEIE_Pos                    11U
#define ARGB_CTLR_BYTEIE_Msk                    (0x1U << ARGB_CTLR_BYTEIE_Pos)
#define ARGB_CTLR_BYTEIE                        ARGB_CTLR_BYTEIE_Msk
#define ARGB_CTLR_HALFIE_Pos                    12U
#define ARGB_CTLR_HALFIE_Msk                    (0x1U << ARGB_CTLR_HALFIE_Pos)
#define ARGB_CTLR_HALFIE                        ARGB_CTLR_HALFIE_Msk
#define ARGB_CTLR_TXEIE_Pos                     13U
#define ARGB_CTLR_TXEIE_Msk                     (0x1U << ARGB_CTLR_TXEIE_Pos)
#define ARGB_CTLR_TXEIE                         ARGB_CTLR_TXEIE_Msk

/* ARGB_DAT_ARR */
#define ARGB_DAT_ARR_DAT_ARR_Pos                0U
#define ARGB_DAT_ARR_DAT_ARR_Msk                (0x3FFU << ARGB_DAT_ARR_DAT_ARR_Pos)
#define ARGB_DAT_ARR_DAT_ARR                    ARGB_DAT_ARR_DAT_ARR_Msk

/* ARGB_RST_ARR */
#define ARGB_RST_ARR_RST_ARR_Pos                0U
#define ARGB_RST_ARR_RST_ARR_Msk                (0x1FFFFU << ARGB_RST_ARR_RST_ARR_Pos)
#define ARGB_RST_ARR_RST_ARR                    ARGB_RST_ARR_RST_ARR_Msk

/* ARGB_CCRL */
#define ARGB_CCRL_CCRL_Pos                      0U
#define ARGB_CCRL_CCRL_Msk                      (0x3FFU << ARGB_CCRL_CCRL_Pos)
#define ARGB_CCRL_CCRL                          ARGB_CCRL_CCRL_Msk

/* ARGB_CCRH */
#define ARGB_CCRH_CCRH_Pos                      0U
#define ARGB_CCRH_CCRH_Msk                      (0x3FFU << ARGB_CCRH_CCRH_Pos)
#define ARGB_CCRH_CCRH                          ARGB_CCRH_CCRH_Msk

/* ARGB_DAT_CYC */
#define ARGB_DAT_CYC_DAT_CYC_Pos                0U
#define ARGB_DAT_CYC_DAT_CYC_Msk                (0xFFFFU << ARGB_DAT_CYC_DAT_CYC_Pos)
#define ARGB_DAT_CYC_DAT_CYC                    ARGB_DAT_CYC_DAT_CYC_Msk

/* ARGB_DATAR */
#define ARGB_DATAR_DATA_Pos                     0U
#define ARGB_DATAR_DATA_Msk                     (0xFFU << ARGB_DATAR_DATA_Pos)
#define ARGB_DATAR_DATA                         ARGB_DATAR_DATA_Msk

/* ARGB_STATR */
#define ARGB_STATR_FRHIF_Pos                    0U
#define ARGB_STATR_FRHIF_Msk                    (0x1U << ARGB_STATR_FRHIF_Pos)
#define ARGB_STATR_FRHIF                        ARGB_STATR_FRHIF_Msk
#define ARGB_STATR_RSTIF_Pos                    1U
#define ARGB_STATR_RSTIF_Msk                    (0x1U << ARGB_STATR_RSTIF_Pos)
#define ARGB_STATR_RSTIF                        ARGB_STATR_RSTIF_Msk
#define ARGB_STATR_TCIF_Pos                     2U
#define ARGB_STATR_TCIF_Msk                     (0x1U << ARGB_STATR_TCIF_Pos)
#define ARGB_STATR_TCIF                         ARGB_STATR_TCIF_Msk
#define ARGB_STATR_BYTEIF_Pos                   3U
#define ARGB_STATR_BYTEIF_Msk                   (0x1U << ARGB_STATR_BYTEIF_Pos)
#define ARGB_STATR_BYTEIF                       ARGB_STATR_BYTEIF_Msk
#define ARGB_STATR_HALFIF_Pos                   4U
#define ARGB_STATR_HALFIF_Msk                   (0x1U << ARGB_STATR_HALFIF_Pos)
#define ARGB_STATR_HALFIF                       ARGB_STATR_HALFIF_Msk
#define ARGB_STATR_TXEIF_Pos                    5U
#define ARGB_STATR_TXEIF_Msk                    (0x1U << ARGB_STATR_TXEIF_Pos)
#define ARGB_STATR_TXEIF                        ARGB_STATR_TXEIF_Msk
#define ARGB_STATR_STATE_Pos                    6U
#define ARGB_STATR_STATE_Msk                    (0x3U << ARGB_STATR_STATE_Pos)
#define ARGB_STATR_STATE                        ARGB_STATR_STATE_Msk
#define ARGB_STATR_BIT_CNT_Pos                  8U
#define ARGB_STATR_BIT_CNT_Msk                  (0x7U << ARGB_STATR_BIT_CNT_Pos)
#define ARGB_STATR_BIT_CNT                      ARGB_STATR_BIT_CNT_Msk
#define ARGB_STATR_BYTE_CNT_Pos                 16U
#define ARGB_STATR_BYTE_CNT_Msk                 (0xFFFFU << ARGB_STATR_BYTE_CNT_Pos)
#define ARGB_STATR_BYTE_CNT                     ARGB_STATR_BYTE_CNT_Msk

/* ARGB_CNTR */
#define ARGB_CNTR_CNT_Pos                       0U
#define ARGB_CNTR_CNT_Msk                       (0x1FFFFU << ARGB_CNTR_CNT_Pos)
#define ARGB_CNTR_CNT                           ARGB_CNTR_CNT_Msk

/*===========================================================================*/
/* BKP (v4x7) fields.                                                        */
/*===========================================================================*/

/* BKP_DATAR */
#define BKP_DATAR_D_Pos                         0U
#define BKP_DATAR_D_Msk                         (0xFFFFU << BKP_DATAR_D_Pos)
#define BKP_DATAR_D                             BKP_DATAR_D_Msk

/* BKP_OCTLR */
#define BKP_OCTLR_CAL_Pos                       0U
#define BKP_OCTLR_CAL_Msk                       (0x7FU << BKP_OCTLR_CAL_Pos)
#define BKP_OCTLR_CAL                           BKP_OCTLR_CAL_Msk
#define BKP_OCTLR_CCO_Pos                       7U
#define BKP_OCTLR_CCO_Msk                       (0x1U << BKP_OCTLR_CCO_Pos)
#define BKP_OCTLR_CCO                           BKP_OCTLR_CCO_Msk
#define BKP_OCTLR_ASOE_Pos                      8U
#define BKP_OCTLR_ASOE_Msk                      (0x1U << BKP_OCTLR_ASOE_Pos)
#define BKP_OCTLR_ASOE                          BKP_OCTLR_ASOE_Msk
#define BKP_OCTLR_ASOS_Pos                      9U
#define BKP_OCTLR_ASOS_Msk                      (0x1U << BKP_OCTLR_ASOS_Pos)
#define BKP_OCTLR_ASOS                          BKP_OCTLR_ASOS_Msk

/* BKP_TPCTLR */
#define BKP_TPCTLR_TPE_Pos                      0U
#define BKP_TPCTLR_TPE_Msk                      (0x1U << BKP_TPCTLR_TPE_Pos)
#define BKP_TPCTLR_TPE                          BKP_TPCTLR_TPE_Msk
#define BKP_TPCTLR_TPAL_Pos                     1U
#define BKP_TPCTLR_TPAL_Msk                     (0x1U << BKP_TPCTLR_TPAL_Pos)
#define BKP_TPCTLR_TPAL                         BKP_TPCTLR_TPAL_Msk

/* BKP_TPCSR */
#define BKP_TPCSR_CTE_Pos                       0U
#define BKP_TPCSR_CTE_Msk                       (0x1U << BKP_TPCSR_CTE_Pos)
#define BKP_TPCSR_CTE                           BKP_TPCSR_CTE_Msk
#define BKP_TPCSR_CTI_Pos                       1U
#define BKP_TPCSR_CTI_Msk                       (0x1U << BKP_TPCSR_CTI_Pos)
#define BKP_TPCSR_CTI                           BKP_TPCSR_CTI_Msk
#define BKP_TPCSR_TPIE_Pos                      2U
#define BKP_TPCSR_TPIE_Msk                      (0x1U << BKP_TPCSR_TPIE_Pos)
#define BKP_TPCSR_TPIE                          BKP_TPCSR_TPIE_Msk
#define BKP_TPCSR_TEF_Pos                       8U
#define BKP_TPCSR_TEF_Msk                       (0x1U << BKP_TPCSR_TEF_Pos)
#define BKP_TPCSR_TEF                           BKP_TPCSR_TEF_Msk
#define BKP_TPCSR_TIF_Pos                       9U
#define BKP_TPCSR_TIF_Msk                       (0x1U << BKP_TPCSR_TIF_Pos)
#define BKP_TPCSR_TIF                           BKP_TPCSR_TIF_Msk

/* BKP_DATAR_H */
#define BKP_DATAR_H_D_Pos                       0U
#define BKP_DATAR_H_D_Msk                       (0xFFFFU << BKP_DATAR_H_D_Pos)
#define BKP_DATAR_H_D                           BKP_DATAR_H_D_Msk

/*===========================================================================*/
/* CAN (v4x7) fields.                                                        */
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
#define CAN_TSTATR_RQCP_Pos(n)                  (0U + ((n) * 8U))
#define CAN_TSTATR_RQCP_Msk(n)                  (0x1U << CAN_TSTATR_RQCP_Pos(n))
#define CAN_TSTATR_TXOK_Pos(n)                  (1U + ((n) * 8U))
#define CAN_TSTATR_TXOK_Msk(n)                  (0x1U << CAN_TSTATR_TXOK_Pos(n))
#define CAN_TSTATR_ALST_Pos(n)                  (2U + ((n) * 8U))
#define CAN_TSTATR_ALST_Msk(n)                  (0x1U << CAN_TSTATR_ALST_Pos(n))
#define CAN_TSTATR_TERR_Pos(n)                  (3U + ((n) * 8U))
#define CAN_TSTATR_TERR_Msk(n)                  (0x1U << CAN_TSTATR_TERR_Pos(n))
#define CAN_TSTATR_ABRQ_Pos(n)                  (7U + ((n) * 8U))
#define CAN_TSTATR_ABRQ_Msk(n)                  (0x1U << CAN_TSTATR_ABRQ_Pos(n))
#define CAN_TSTATR_CODE_Pos                     24U
#define CAN_TSTATR_CODE_Msk                     (0x3U << CAN_TSTATR_CODE_Pos)
#define CAN_TSTATR_CODE                         CAN_TSTATR_CODE_Msk
#define CAN_TSTATR_TME_Pos(n)                   (26U + ((n) * 1U))
#define CAN_TSTATR_TME_Msk(n)                   (0x1U << CAN_TSTATR_TME_Pos(n))
#define CAN_TSTATR_LOW_Pos(n)                   (29U + ((n) * 1U))
#define CAN_TSTATR_LOW_Msk(n)                   (0x1U << CAN_TSTATR_LOW_Pos(n))

/* CAN_RFIFO */
#define CAN_RFIFO_FMP_Pos                       0U
#define CAN_RFIFO_FMP_Msk                       (0x3U << CAN_RFIFO_FMP_Pos)
#define CAN_RFIFO_FMP                           CAN_RFIFO_FMP_Msk
#define CAN_RFIFO_FULL_Pos                      3U
#define CAN_RFIFO_FULL_Msk                      (0x1U << CAN_RFIFO_FULL_Pos)
#define CAN_RFIFO_FULL                          CAN_RFIFO_FULL_Msk
#define CAN_RFIFO_FOVR_Pos                      4U
#define CAN_RFIFO_FOVR_Msk                      (0x1U << CAN_RFIFO_FOVR_Pos)
#define CAN_RFIFO_FOVR                          CAN_RFIFO_FOVR_Msk
#define CAN_RFIFO_RFOM_Pos                      5U
#define CAN_RFIFO_RFOM_Msk                      (0x1U << CAN_RFIFO_RFOM_Pos)
#define CAN_RFIFO_RFOM                          CAN_RFIFO_RFOM_Msk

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
#define CAN_TXMDLR_DATA_Pos(n)                  (0U + ((n) * 8U))
#define CAN_TXMDLR_DATA_Msk(n)                  (0xFFU << CAN_TXMDLR_DATA_Pos(n))

/* CAN_TXMDHR */
#define CAN_TXMDHR_DATA_Pos(n)                  (0U + ((n) * 8U))
#define CAN_TXMDHR_DATA_Msk(n)                  (0xFFU << CAN_TXMDHR_DATA_Pos(n))

/* CAN_RXMIR */
#define CAN_RXMIR_FDF_Pos                       0U
#define CAN_RXMIR_FDF_Msk                       (0x1U << CAN_RXMIR_FDF_Pos)
#define CAN_RXMIR_FDF                           CAN_RXMIR_FDF_Msk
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
#define CAN_RXMDLR_DATA_Pos(n)                  (0U + ((n) * 8U))
#define CAN_RXMDLR_DATA_Msk(n)                  (0xFFU << CAN_RXMDLR_DATA_Pos(n))

/* CAN_RXMDHR */
#define CAN_RXMDHR_DATA_Pos(n)                  (0U + ((n) * 8U))
#define CAN_RXMDHR_DATA_Msk(n)                  (0xFFU << CAN_RXMDHR_DATA_Pos(n))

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
/* DAC (v3) fields.                                                          */
/*===========================================================================*/

/* DAC_CR */
#define DAC_CR_EN_Pos(n)                        (0U + ((n) * 16U))
#define DAC_CR_EN_Msk(n)                        (0x1U << DAC_CR_EN_Pos(n))
#define DAC_CR_BOFF_Pos(n)                      (1U + ((n) * 16U))
#define DAC_CR_BOFF_Msk(n)                      (0x1U << DAC_CR_BOFF_Pos(n))
#define DAC_CR_TEN_Pos(n)                       (2U + ((n) * 16U))
#define DAC_CR_TEN_Msk(n)                       (0x1U << DAC_CR_TEN_Pos(n))
#define DAC_CR_TSEL_Pos(n)                      (3U + ((n) * 16U))
#define DAC_CR_TSEL_Msk(n)                      (0x7U << DAC_CR_TSEL_Pos(n))
#define DAC_CR_WAVE_Pos(n)                      (6U + ((n) * 16U))
#define DAC_CR_WAVE_Msk(n)                      (0x3U << DAC_CR_WAVE_Pos(n))
#define DAC_CR_MAMP_Pos(n)                      (8U + ((n) * 16U))
#define DAC_CR_MAMP_Msk(n)                      (0xFU << DAC_CR_MAMP_Pos(n))
#define DAC_CR_DMAEN_Pos(n)                     (12U + ((n) * 16U))
#define DAC_CR_DMAEN_Msk(n)                     (0x1U << DAC_CR_DMAEN_Pos(n))

/* DAC_SWTRIGR */
#define DAC_SWTRIGR_SWTRIG_Pos(n)               (0U + ((n) * 1U))
#define DAC_SWTRIGR_SWTRIG_Msk(n)               (0x1U << DAC_SWTRIGR_SWTRIG_Pos(n))

/* DAC_DHR12R */
#define DAC_DHR12R_DHR_Pos                      0U
#define DAC_DHR12R_DHR_Msk                      (0xFFFU << DAC_DHR12R_DHR_Pos)
#define DAC_DHR12R_DHR                          DAC_DHR12R_DHR_Msk

/* DAC_DHR12L */
#define DAC_DHR12L_DHR_Pos                      4U
#define DAC_DHR12L_DHR_Msk                      (0xFFFU << DAC_DHR12L_DHR_Pos)
#define DAC_DHR12L_DHR                          DAC_DHR12L_DHR_Msk

/* DAC_DHR8R */
#define DAC_DHR8R_DHR_Pos                       0U
#define DAC_DHR8R_DHR_Msk                       (0xFFU << DAC_DHR8R_DHR_Pos)
#define DAC_DHR8R_DHR                           DAC_DHR8R_DHR_Msk

/* DAC_DHR12RD */
#define DAC_DHR12RD_DHR_Pos(n)                  (0U + ((n) * 16U))
#define DAC_DHR12RD_DHR_Msk(n)                  (0xFFFU << DAC_DHR12RD_DHR_Pos(n))

/* DAC_DHR12LD */
#define DAC_DHR12LD_DHR_Pos(n)                  (4U + ((n) * 16U))
#define DAC_DHR12LD_DHR_Msk(n)                  (0xFFFU << DAC_DHR12LD_DHR_Pos(n))

/* DAC_DHR8RD */
#define DAC_DHR8RD_DHR_Pos(n)                   (0U + ((n) * 8U))
#define DAC_DHR8RD_DHR_Msk(n)                   (0xFFU << DAC_DHR8RD_DHR_Pos(n))

/* DAC_DOR */
#define DAC_DOR_DOR_Pos                         0U
#define DAC_DOR_DOR_Msk                         (0xFFFU << DAC_DOR_DOR_Pos)
#define DAC_DOR_DOR                             DAC_DOR_DOR_Msk

/*===========================================================================*/
/* DMA (v4x7) fields.                                                        */
/*===========================================================================*/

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
#define DMA_CH_CFGR_DIR_FROMPERIPHERAL          (0U << DMA_CH_CFGR_DIR_Pos)
#define DMA_CH_CFGR_DIR_FROMMEMORY              (1U << DMA_CH_CFGR_DIR_Pos)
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
#define DMA_CH_CFGR_PSIZE_Bits8                 (0U << DMA_CH_CFGR_PSIZE_Pos)
#define DMA_CH_CFGR_PSIZE_Bits16                (1U << DMA_CH_CFGR_PSIZE_Pos)
#define DMA_CH_CFGR_PSIZE_Bits32                (2U << DMA_CH_CFGR_PSIZE_Pos)
#define DMA_CH_CFGR_PSIZE_Bits64                (3U << DMA_CH_CFGR_PSIZE_Pos)
#define DMA_CH_CFGR_MSIZE_Pos                   10U
#define DMA_CH_CFGR_MSIZE_Msk                   (0x3U << DMA_CH_CFGR_MSIZE_Pos)
#define DMA_CH_CFGR_MSIZE                       DMA_CH_CFGR_MSIZE_Msk
#define DMA_CH_CFGR_MSIZE_Bits8                 (0U << DMA_CH_CFGR_MSIZE_Pos)
#define DMA_CH_CFGR_MSIZE_Bits16                (1U << DMA_CH_CFGR_MSIZE_Pos)
#define DMA_CH_CFGR_MSIZE_Bits32                (2U << DMA_CH_CFGR_MSIZE_Pos)
#define DMA_CH_CFGR_MSIZE_Bits64                (3U << DMA_CH_CFGR_MSIZE_Pos)
#define DMA_CH_CFGR_PL_Pos                      12U
#define DMA_CH_CFGR_PL_Msk                      (0x3U << DMA_CH_CFGR_PL_Pos)
#define DMA_CH_CFGR_PL                          DMA_CH_CFGR_PL_Msk
#define DMA_CH_CFGR_PL_Low                      (0U << DMA_CH_CFGR_PL_Pos)
#define DMA_CH_CFGR_PL_Medium                   (1U << DMA_CH_CFGR_PL_Pos)
#define DMA_CH_CFGR_PL_High                     (2U << DMA_CH_CFGR_PL_Pos)
#define DMA_CH_CFGR_PL_VERYHIGH                 (3U << DMA_CH_CFGR_PL_Pos)
#define DMA_CH_CFGR_MEM2MEM_Pos                 14U
#define DMA_CH_CFGR_MEM2MEM_Msk                 (0x1U << DMA_CH_CFGR_MEM2MEM_Pos)
#define DMA_CH_CFGR_MEM2MEM                     DMA_CH_CFGR_MEM2MEM_Msk

/* DMA_CH_CNTR */
#define DMA_CH_CNTR_NDT_Pos                     0U
#define DMA_CH_CNTR_NDT_Msk                     (0xFFFFU << DMA_CH_CNTR_NDT_Pos)
#define DMA_CH_CNTR_NDT                         DMA_CH_CNTR_NDT_Msk

/* DMA_INTFR */
#define DMA_INTFR_GIF_Pos(n)                    (0U + ((n) * 4U))
#define DMA_INTFR_GIF_Msk(n)                    (0x1U << DMA_INTFR_GIF_Pos(n))
#define DMA_INTFR_TCIF_Pos(n)                   (1U + ((n) * 4U))
#define DMA_INTFR_TCIF_Msk(n)                   (0x1U << DMA_INTFR_TCIF_Pos(n))
#define DMA_INTFR_HTIF_Pos(n)                   (2U + ((n) * 4U))
#define DMA_INTFR_HTIF_Msk(n)                   (0x1U << DMA_INTFR_HTIF_Pos(n))
#define DMA_INTFR_TEIF_Pos(n)                   (3U + ((n) * 4U))
#define DMA_INTFR_TEIF_Msk(n)                   (0x1U << DMA_INTFR_TEIF_Pos(n))

/* DMA_INTFCR */
#define DMA_INTFCR_GIF_Pos(n)                   (0U + ((n) * 4U))
#define DMA_INTFCR_GIF_Msk(n)                   (0x1U << DMA_INTFCR_GIF_Pos(n))
#define DMA_INTFCR_TCIF_Pos(n)                  (1U + ((n) * 4U))
#define DMA_INTFCR_TCIF_Msk(n)                  (0x1U << DMA_INTFCR_TCIF_Pos(n))
#define DMA_INTFCR_HTIF_Pos(n)                  (2U + ((n) * 4U))
#define DMA_INTFCR_HTIF_Msk(n)                  (0x1U << DMA_INTFCR_HTIF_Pos(n))
#define DMA_INTFCR_TEIF_Pos(n)                  (3U + ((n) * 4U))
#define DMA_INTFCR_TEIF_Msk(n)                  (0x1U << DMA_INTFCR_TEIF_Pos(n))

/* DMA_EXTEM_INTFR */
#define DMA_EXTEM_INTFR_GIF_Pos(n)              (0U + ((n) * 4U))
#define DMA_EXTEM_INTFR_GIF_Msk(n)              (0x1U << DMA_EXTEM_INTFR_GIF_Pos(n))
#define DMA_EXTEM_INTFR_TCIF_Pos(n)             (1U + ((n) * 4U))
#define DMA_EXTEM_INTFR_TCIF_Msk(n)             (0x1U << DMA_EXTEM_INTFR_TCIF_Pos(n))
#define DMA_EXTEM_INTFR_HTIF_Pos(n)             (2U + ((n) * 4U))
#define DMA_EXTEM_INTFR_HTIF_Msk(n)             (0x1U << DMA_EXTEM_INTFR_HTIF_Pos(n))
#define DMA_EXTEM_INTFR_TEIF_Pos(n)             (3U + ((n) * 4U))
#define DMA_EXTEM_INTFR_TEIF_Msk(n)             (0x1U << DMA_EXTEM_INTFR_TEIF_Pos(n))

/* DMA_EXTEM_INTFCR */
#define DMA_EXTEM_INTFCR_GIF_Pos(n)             (0U + ((n) * 4U))
#define DMA_EXTEM_INTFCR_GIF_Msk(n)             (0x1U << DMA_EXTEM_INTFCR_GIF_Pos(n))
#define DMA_EXTEM_INTFCR_TCIF_Pos(n)            (1U + ((n) * 4U))
#define DMA_EXTEM_INTFCR_TCIF_Msk(n)            (0x1U << DMA_EXTEM_INTFCR_TCIF_Pos(n))
#define DMA_EXTEM_INTFCR_HTIF_Pos(n)            (2U + ((n) * 4U))
#define DMA_EXTEM_INTFCR_HTIF_Msk(n)            (0x1U << DMA_EXTEM_INTFCR_HTIF_Pos(n))
#define DMA_EXTEM_INTFCR_TEIF_Pos(n)            (3U + ((n) * 4U))
#define DMA_EXTEM_INTFCR_TEIF_Msk(n)            (0x1U << DMA_EXTEM_INTFCR_TEIF_Pos(n))

/* DMA2_INTFR */
#define DMA2_INTFR_GIF_Pos(n)                   (0U + ((n) * 4U))
#define DMA2_INTFR_GIF_Msk(n)                   (0x1U << DMA2_INTFR_GIF_Pos(n))
#define DMA2_INTFR_TCIF_Pos(n)                  (1U + ((n) * 4U))
#define DMA2_INTFR_TCIF_Msk(n)                  (0x1U << DMA2_INTFR_TCIF_Pos(n))
#define DMA2_INTFR_HTIF_Pos(n)                  (2U + ((n) * 4U))
#define DMA2_INTFR_HTIF_Msk(n)                  (0x1U << DMA2_INTFR_HTIF_Pos(n))
#define DMA2_INTFR_TEIF_Pos(n)                  (3U + ((n) * 4U))
#define DMA2_INTFR_TEIF_Msk(n)                  (0x1U << DMA2_INTFR_TEIF_Pos(n))

/* DMA2_INTFCR */
#define DMA2_INTFCR_GIF_Pos(n)                  (0U + ((n) * 4U))
#define DMA2_INTFCR_GIF_Msk(n)                  (0x1U << DMA2_INTFCR_GIF_Pos(n))
#define DMA2_INTFCR_TCIF_Pos(n)                 (1U + ((n) * 4U))
#define DMA2_INTFCR_TCIF_Msk(n)                 (0x1U << DMA2_INTFCR_TCIF_Pos(n))
#define DMA2_INTFCR_HTIF_Pos(n)                 (2U + ((n) * 4U))
#define DMA2_INTFCR_HTIF_Msk(n)                 (0x1U << DMA2_INTFCR_HTIF_Pos(n))
#define DMA2_INTFCR_TEIF_Pos(n)                 (3U + ((n) * 4U))
#define DMA2_INTFCR_TEIF_Msk(n)                 (0x1U << DMA2_INTFCR_TEIF_Pos(n))

/* DMA2_EXTEM_INTFR */
#define DMA2_EXTEM_INTFR_GIF_Pos(n)             (0U + ((n) * 4U))
#define DMA2_EXTEM_INTFR_GIF_Msk(n)             (0x1U << DMA2_EXTEM_INTFR_GIF_Pos(n))
#define DMA2_EXTEM_INTFR_TCIF_Pos(n)            (1U + ((n) * 4U))
#define DMA2_EXTEM_INTFR_TCIF_Msk(n)            (0x1U << DMA2_EXTEM_INTFR_TCIF_Pos(n))
#define DMA2_EXTEM_INTFR_HTIF_Pos(n)            (2U + ((n) * 4U))
#define DMA2_EXTEM_INTFR_HTIF_Msk(n)            (0x1U << DMA2_EXTEM_INTFR_HTIF_Pos(n))
#define DMA2_EXTEM_INTFR_TEIF_Pos(n)            (3U + ((n) * 4U))
#define DMA2_EXTEM_INTFR_TEIF_Msk(n)            (0x1U << DMA2_EXTEM_INTFR_TEIF_Pos(n))

/* DMA2_EXTEM_INTFCR */
#define DMA2_EXTEM_INTFCR_GIF_Pos(n)            (0U + ((n) * 4U))
#define DMA2_EXTEM_INTFCR_GIF_Msk(n)            (0x1U << DMA2_EXTEM_INTFCR_GIF_Pos(n))
#define DMA2_EXTEM_INTFCR_TCIF_Pos(n)           (1U + ((n) * 4U))
#define DMA2_EXTEM_INTFCR_TCIF_Msk(n)           (0x1U << DMA2_EXTEM_INTFCR_TCIF_Pos(n))
#define DMA2_EXTEM_INTFCR_HTIF_Pos(n)           (2U + ((n) * 4U))
#define DMA2_EXTEM_INTFCR_HTIF_Msk(n)           (0x1U << DMA2_EXTEM_INTFCR_HTIF_Pos(n))
#define DMA2_EXTEM_INTFCR_TEIF_Pos(n)           (3U + ((n) * 4U))
#define DMA2_EXTEM_INTFCR_TEIF_Msk(n)           (0x1U << DMA2_EXTEM_INTFCR_TEIF_Pos(n))

/*===========================================================================*/
/* DVP (v3) fields.                                                          */
/*===========================================================================*/

/* DVP_CR0 */
#define DVP_CR0_ENABLE_Pos                      0U
#define DVP_CR0_ENABLE_Msk                      (0x1U << DVP_CR0_ENABLE_Pos)
#define DVP_CR0_ENABLE                          DVP_CR0_ENABLE_Msk
#define DVP_CR0_V_POLAR_Pos                     1U
#define DVP_CR0_V_POLAR_Msk                     (0x1U << DVP_CR0_V_POLAR_Pos)
#define DVP_CR0_V_POLAR                         DVP_CR0_V_POLAR_Msk
#define DVP_CR0_V_POLAR_ACTIVE_LOW              (0U << DVP_CR0_V_POLAR_Pos)
#define DVP_CR0_V_POLAR_ACTIVE_HIGH             (1U << DVP_CR0_V_POLAR_Pos)
#define DVP_CR0_H_POLAR_Pos                     2U
#define DVP_CR0_H_POLAR_Msk                     (0x1U << DVP_CR0_H_POLAR_Pos)
#define DVP_CR0_H_POLAR                         DVP_CR0_H_POLAR_Msk
#define DVP_CR0_H_POLAR_ACTIVE_LOW              (1U << DVP_CR0_H_POLAR_Pos)
#define DVP_CR0_H_POLAR_ACTIVE_HIGH             (0U << DVP_CR0_H_POLAR_Pos)
#define DVP_CR0_P_POLAR_Pos                     3U
#define DVP_CR0_P_POLAR_Msk                     (0x1U << DVP_CR0_P_POLAR_Pos)
#define DVP_CR0_P_POLAR                         DVP_CR0_P_POLAR_Msk
#define DVP_CR0_P_POLAR_FALLING_EDGE            (1U << DVP_CR0_P_POLAR_Pos)
#define DVP_CR0_P_POLAR_RISING_EDGE             (0U << DVP_CR0_P_POLAR_Pos)
#define DVP_CR0_MSK_DAT_MOD_Pos                 4U
#define DVP_CR0_MSK_DAT_MOD_Msk                 (0x3U << DVP_CR0_MSK_DAT_MOD_Pos)
#define DVP_CR0_MSK_DAT_MOD                     DVP_CR0_MSK_DAT_MOD_Msk
#define DVP_CR0_MSK_DAT_MOD__8BIT               (0U << DVP_CR0_MSK_DAT_MOD_Pos)
#define DVP_CR0_MSK_DAT_MOD__10BIT              (1U << DVP_CR0_MSK_DAT_MOD_Pos)
#define DVP_CR0_MSK_DAT_MOD__12BIT              (2U << DVP_CR0_MSK_DAT_MOD_Pos)
#define DVP_CR0_JPEG_Pos                        6U
#define DVP_CR0_JPEG_Msk                        (0x1U << DVP_CR0_JPEG_Pos)
#define DVP_CR0_JPEG                            DVP_CR0_JPEG_Msk
#define DVP_CR0_JPEG_RAW                        (0U << DVP_CR0_JPEG_Pos)
#define DVP_CR0_JPEG_JPEG                       (1U << DVP_CR0_JPEG_Pos)

/* DVP_CR1 */
#define DVP_CR1_DMA_EN_Pos                      0U
#define DVP_CR1_DMA_EN_Msk                      (0x1U << DVP_CR1_DMA_EN_Pos)
#define DVP_CR1_DMA_EN                          DVP_CR1_DMA_EN_Msk
#define DVP_CR1_ALL_CLR_Pos                     1U
#define DVP_CR1_ALL_CLR_Msk                     (0x1U << DVP_CR1_ALL_CLR_Pos)
#define DVP_CR1_ALL_CLR                         DVP_CR1_ALL_CLR_Msk
#define DVP_CR1_RCV_CLR_Pos                     2U
#define DVP_CR1_RCV_CLR_Msk                     (0x1U << DVP_CR1_RCV_CLR_Pos)
#define DVP_CR1_RCV_CLR                         DVP_CR1_RCV_CLR_Msk
#define DVP_CR1_BUF_TOG_Pos                     3U
#define DVP_CR1_BUF_TOG_Msk                     (0x1U << DVP_CR1_BUF_TOG_Pos)
#define DVP_CR1_BUF_TOG                         DVP_CR1_BUF_TOG_Msk
#define DVP_CR1_CM_Pos                          4U
#define DVP_CR1_CM_Msk                          (0x1U << DVP_CR1_CM_Pos)
#define DVP_CR1_CM                              DVP_CR1_CM_Msk
#define DVP_CR1_CROP_Pos                        5U
#define DVP_CR1_CROP_Msk                        (0x1U << DVP_CR1_CROP_Pos)
#define DVP_CR1_CROP                            DVP_CR1_CROP_Msk
#define DVP_CR1_FCRC_Pos                        6U
#define DVP_CR1_FCRC_Msk                        (0x3U << DVP_CR1_FCRC_Pos)
#define DVP_CR1_FCRC                            DVP_CR1_FCRC_Msk
#define DVP_CR1_FCRC_ALL                        (0U << DVP_CR1_FCRC_Pos)
#define DVP_CR1_FCRC_HALF                       (1U << DVP_CR1_FCRC_Pos)
#define DVP_CR1_FCRC_QUARTER                    (2U << DVP_CR1_FCRC_Pos)

/* DVP_IER */
#define DVP_IER_IE_STR_FRM_Pos                  0U
#define DVP_IER_IE_STR_FRM_Msk                  (0x1U << DVP_IER_IE_STR_FRM_Pos)
#define DVP_IER_IE_STR_FRM                      DVP_IER_IE_STR_FRM_Msk
#define DVP_IER_IE_ROW_DONE_Pos                 1U
#define DVP_IER_IE_ROW_DONE_Msk                 (0x1U << DVP_IER_IE_ROW_DONE_Pos)
#define DVP_IER_IE_ROW_DONE                     DVP_IER_IE_ROW_DONE_Msk
#define DVP_IER_IE_FRM_DONE_Pos                 2U
#define DVP_IER_IE_FRM_DONE_Msk                 (0x1U << DVP_IER_IE_FRM_DONE_Pos)
#define DVP_IER_IE_FRM_DONE                     DVP_IER_IE_FRM_DONE_Msk
#define DVP_IER_IE_FIFO_OV_Pos                  3U
#define DVP_IER_IE_FIFO_OV_Msk                  (0x1U << DVP_IER_IE_FIFO_OV_Pos)
#define DVP_IER_IE_FIFO_OV                      DVP_IER_IE_FIFO_OV_Msk
#define DVP_IER_IE_STP_FRM_Pos                  4U
#define DVP_IER_IE_STP_FRM_Msk                  (0x1U << DVP_IER_IE_STP_FRM_Pos)
#define DVP_IER_IE_STP_FRM                      DVP_IER_IE_STP_FRM_Msk

/* DVP_ROW_NUM */
#define DVP_ROW_NUM_ROW_NUM_Pos                 0U
#define DVP_ROW_NUM_ROW_NUM_Msk                 (0xFFFFU << DVP_ROW_NUM_ROW_NUM_Pos)
#define DVP_ROW_NUM_ROW_NUM                     DVP_ROW_NUM_ROW_NUM_Msk

/* DVP_COL_NUM */
#define DVP_COL_NUM_COL_NUM_Pos                 0U
#define DVP_COL_NUM_COL_NUM_Msk                 (0xFFFFU << DVP_COL_NUM_COL_NUM_Pos)
#define DVP_COL_NUM_COL_NUM                     DVP_COL_NUM_COL_NUM_Msk

/* DVP_DMA_BUF0 */
#define DVP_DMA_BUF0_DMA_BUF0_Pos               0U
#define DVP_DMA_BUF0_DMA_BUF0_Msk               (0xFFFFFFFFU << DVP_DMA_BUF0_DMA_BUF0_Pos)
#define DVP_DMA_BUF0_DMA_BUF0                   DVP_DMA_BUF0_DMA_BUF0_Msk

/* DVP_DMA_BUF1 */
#define DVP_DMA_BUF1_DMA_BUF1_Pos               0U
#define DVP_DMA_BUF1_DMA_BUF1_Msk               (0xFFFFFFFFU << DVP_DMA_BUF1_DMA_BUF1_Pos)
#define DVP_DMA_BUF1_DMA_BUF1                   DVP_DMA_BUF1_DMA_BUF1_Msk

/* DVP_IFR */
#define DVP_IFR_IF_STR_FRM_Pos                  0U
#define DVP_IFR_IF_STR_FRM_Msk                  (0x1U << DVP_IFR_IF_STR_FRM_Pos)
#define DVP_IFR_IF_STR_FRM                      DVP_IFR_IF_STR_FRM_Msk
#define DVP_IFR_IF_ROW_DONE_Pos                 1U
#define DVP_IFR_IF_ROW_DONE_Msk                 (0x1U << DVP_IFR_IF_ROW_DONE_Pos)
#define DVP_IFR_IF_ROW_DONE                     DVP_IFR_IF_ROW_DONE_Msk
#define DVP_IFR_IF_FRM_DONE_Pos                 2U
#define DVP_IFR_IF_FRM_DONE_Msk                 (0x1U << DVP_IFR_IF_FRM_DONE_Pos)
#define DVP_IFR_IF_FRM_DONE                     DVP_IFR_IF_FRM_DONE_Msk
#define DVP_IFR_IF_FIFO_OV_Pos                  3U
#define DVP_IFR_IF_FIFO_OV_Msk                  (0x1U << DVP_IFR_IF_FIFO_OV_Pos)
#define DVP_IFR_IF_FIFO_OV                      DVP_IFR_IF_FIFO_OV_Msk
#define DVP_IFR_IF_STP_FRM_Pos                  4U
#define DVP_IFR_IF_STP_FRM_Msk                  (0x1U << DVP_IFR_IF_STP_FRM_Pos)
#define DVP_IFR_IF_STP_FRM                      DVP_IFR_IF_STP_FRM_Msk

/* DVP_STATUS */
#define DVP_STATUS_FIFO_RDY_Pos                 0U
#define DVP_STATUS_FIFO_RDY_Msk                 (0x1U << DVP_STATUS_FIFO_RDY_Pos)
#define DVP_STATUS_FIFO_RDY                     DVP_STATUS_FIFO_RDY_Msk
#define DVP_STATUS_FIFO_FULL_Pos                1U
#define DVP_STATUS_FIFO_FULL_Msk                (0x1U << DVP_STATUS_FIFO_FULL_Pos)
#define DVP_STATUS_FIFO_FULL                    DVP_STATUS_FIFO_FULL_Msk
#define DVP_STATUS_FIFO_OV_Pos                  2U
#define DVP_STATUS_FIFO_OV_Msk                  (0x1U << DVP_STATUS_FIFO_OV_Pos)
#define DVP_STATUS_FIFO_OV                      DVP_STATUS_FIFO_OV_Msk
#define DVP_STATUS_MSK_FIFO_CNT_Pos             4U
#define DVP_STATUS_MSK_FIFO_CNT_Msk             (0x7U << DVP_STATUS_MSK_FIFO_CNT_Pos)
#define DVP_STATUS_MSK_FIFO_CNT                 DVP_STATUS_MSK_FIFO_CNT_Msk

/* DVP_ROW_CNT */
#define DVP_ROW_CNT_ROW_CNT_Pos                 0U
#define DVP_ROW_CNT_ROW_CNT_Msk                 (0xFFFFU << DVP_ROW_CNT_ROW_CNT_Pos)
#define DVP_ROW_CNT_ROW_CNT                     DVP_ROW_CNT_ROW_CNT_Msk

/* DVP_HOFFCNT */
#define DVP_HOFFCNT_HOFFCNT_Pos                 0U
#define DVP_HOFFCNT_HOFFCNT_Msk                 (0xFFFFU << DVP_HOFFCNT_HOFFCNT_Pos)
#define DVP_HOFFCNT_HOFFCNT                     DVP_HOFFCNT_HOFFCNT_Msk

/* DVP_VST */
#define DVP_VST_VST_Pos                         0U
#define DVP_VST_VST_Msk                         (0xFFFFU << DVP_VST_VST_Pos)
#define DVP_VST_VST                             DVP_VST_VST_Msk

/* DVP_CAPCNT */
#define DVP_CAPCNT_CAPCNT_Pos                   0U
#define DVP_CAPCNT_CAPCNT_Msk                   (0xFFFFU << DVP_CAPCNT_CAPCNT_Pos)
#define DVP_CAPCNT_CAPCNT                       DVP_CAPCNT_CAPCNT_Msk

/* DVP_VLINE */
#define DVP_VLINE_VLINE_Pos                     0U
#define DVP_VLINE_VLINE_Msk                     (0xFFFFU << DVP_VLINE_VLINE_Pos)
#define DVP_VLINE_VLINE                         DVP_VLINE_VLINE_Msk

/* DVP_DR */
#define DVP_DR_DR_Pos                           0U
#define DVP_DR_DR_Msk                           (0xFFFFFFFFU << DVP_DR_DR_Pos)
#define DVP_DR_DR                               DVP_DR_DR_Msk

/*===========================================================================*/
/* EMAC (v4x7) fields.                                                       */
/*===========================================================================*/

/* ETH_MACCR */
#define ETH_MACCR_RE_Pos                        2U
#define ETH_MACCR_RE_Msk                        (0x1U << ETH_MACCR_RE_Pos)
#define ETH_MACCR_RE                            ETH_MACCR_RE_Msk
#define ETH_MACCR_TE_Pos                        3U
#define ETH_MACCR_TE_Msk                        (0x1U << ETH_MACCR_TE_Pos)
#define ETH_MACCR_TE                            ETH_MACCR_TE_Msk
#define ETH_MACCR_APCS_Pos                      7U
#define ETH_MACCR_APCS_Msk                      (0x1U << ETH_MACCR_APCS_Pos)
#define ETH_MACCR_APCS                          ETH_MACCR_APCS_Msk
#define ETH_MACCR_RD_Pos                        9U
#define ETH_MACCR_RD_Msk                        (0x1U << ETH_MACCR_RD_Pos)
#define ETH_MACCR_RD                            ETH_MACCR_RD_Msk
#define ETH_MACCR_IPCO_Pos                      10U
#define ETH_MACCR_IPCO_Msk                      (0x1U << ETH_MACCR_IPCO_Pos)
#define ETH_MACCR_IPCO                          ETH_MACCR_IPCO_Msk
#define ETH_MACCR_DM_Pos                        11U
#define ETH_MACCR_DM_Msk                        (0x1U << ETH_MACCR_DM_Pos)
#define ETH_MACCR_DM                            ETH_MACCR_DM_Msk
#define ETH_MACCR_FES_Pos                       14U
#define ETH_MACCR_FES_Msk                       (0x1U << ETH_MACCR_FES_Pos)
#define ETH_MACCR_FES                           ETH_MACCR_FES_Msk
#define ETH_MACCR_IFG_Pos                       17U
#define ETH_MACCR_IFG_Msk                       (0x7U << ETH_MACCR_IFG_Pos)
#define ETH_MACCR_IFG                           ETH_MACCR_IFG_Msk
#define ETH_MACCR_JD_Pos                        22U
#define ETH_MACCR_JD_Msk                        (0x1U << ETH_MACCR_JD_Pos)
#define ETH_MACCR_JD                            ETH_MACCR_JD_Msk
#define ETH_MACCR_WD_Pos                        23U
#define ETH_MACCR_WD_Msk                        (0x1U << ETH_MACCR_WD_Pos)
#define ETH_MACCR_WD                            ETH_MACCR_WD_Msk

/* ETH_MACFFR */
#define ETH_MACFFR_PM_Pos                       0U
#define ETH_MACFFR_PM_Msk                       (0x1U << ETH_MACFFR_PM_Pos)
#define ETH_MACFFR_PM                           ETH_MACFFR_PM_Msk
#define ETH_MACFFR_HU_Pos                       1U
#define ETH_MACFFR_HU_Msk                       (0x1U << ETH_MACFFR_HU_Pos)
#define ETH_MACFFR_HU                           ETH_MACFFR_HU_Msk
#define ETH_MACFFR_HM_Pos                       2U
#define ETH_MACFFR_HM_Msk                       (0x1U << ETH_MACFFR_HM_Pos)
#define ETH_MACFFR_HM                           ETH_MACFFR_HM_Msk
#define ETH_MACFFR_DAIF_Pos                     3U
#define ETH_MACFFR_DAIF_Msk                     (0x1U << ETH_MACFFR_DAIF_Pos)
#define ETH_MACFFR_DAIF                         ETH_MACFFR_DAIF_Msk
#define ETH_MACFFR_PAM_Pos                      4U
#define ETH_MACFFR_PAM_Msk                      (0x1U << ETH_MACFFR_PAM_Pos)
#define ETH_MACFFR_PAM                          ETH_MACFFR_PAM_Msk
#define ETH_MACFFR_BFD_Pos                      5U
#define ETH_MACFFR_BFD_Msk                      (0x1U << ETH_MACFFR_BFD_Pos)
#define ETH_MACFFR_BFD                          ETH_MACFFR_BFD_Msk
#define ETH_MACFFR_PCF_Pos                      6U
#define ETH_MACFFR_PCF_Msk                      (0x3U << ETH_MACFFR_PCF_Pos)
#define ETH_MACFFR_PCF                          ETH_MACFFR_PCF_Msk
#define ETH_MACFFR_SAIF_Pos                     8U
#define ETH_MACFFR_SAIF_Msk                     (0x1U << ETH_MACFFR_SAIF_Pos)
#define ETH_MACFFR_SAIF                         ETH_MACFFR_SAIF_Msk
#define ETH_MACFFR_SAF_Pos                      9U
#define ETH_MACFFR_SAF_Msk                      (0x1U << ETH_MACFFR_SAF_Pos)
#define ETH_MACFFR_SAF                          ETH_MACFFR_SAF_Msk
#define ETH_MACFFR_HPF_Pos                      10U
#define ETH_MACFFR_HPF_Msk                      (0x1U << ETH_MACFFR_HPF_Pos)
#define ETH_MACFFR_HPF                          ETH_MACFFR_HPF_Msk
#define ETH_MACFFR_RA_Pos                       31U
#define ETH_MACFFR_RA_Msk                       (0x1U << ETH_MACFFR_RA_Pos)
#define ETH_MACFFR_RA                           ETH_MACFFR_RA_Msk

/* ETH_MACHTHR */
#define ETH_MACHTHR_HTH_Pos                     0U
#define ETH_MACHTHR_HTH_Msk                     (0xFFFFFFFFU << ETH_MACHTHR_HTH_Pos)
#define ETH_MACHTHR_HTH                         ETH_MACHTHR_HTH_Msk

/* ETH_MACHTLR */
#define ETH_MACHTLR_HTL_Pos                     0U
#define ETH_MACHTLR_HTL_Msk                     (0xFFFFFFFFU << ETH_MACHTLR_HTL_Pos)
#define ETH_MACHTLR_HTL                         ETH_MACHTLR_HTL_Msk

/* ETH_MACMIIAR */
#define ETH_MACMIIAR_MB_Pos                     0U
#define ETH_MACMIIAR_MB_Msk                     (0x1U << ETH_MACMIIAR_MB_Pos)
#define ETH_MACMIIAR_MB                         ETH_MACMIIAR_MB_Msk
#define ETH_MACMIIAR_MW_Pos                     1U
#define ETH_MACMIIAR_MW_Msk                     (0x1U << ETH_MACMIIAR_MW_Pos)
#define ETH_MACMIIAR_MW                         ETH_MACMIIAR_MW_Msk
#define ETH_MACMIIAR_CR_Pos                     2U
#define ETH_MACMIIAR_CR_Msk                     (0x7U << ETH_MACMIIAR_CR_Pos)
#define ETH_MACMIIAR_CR                         ETH_MACMIIAR_CR_Msk
#define ETH_MACMIIAR_MR_Pos                     6U
#define ETH_MACMIIAR_MR_Msk                     (0x1FU << ETH_MACMIIAR_MR_Pos)
#define ETH_MACMIIAR_MR                         ETH_MACMIIAR_MR_Msk
#define ETH_MACMIIAR_PA_Pos                     11U
#define ETH_MACMIIAR_PA_Msk                     (0x1FU << ETH_MACMIIAR_PA_Pos)
#define ETH_MACMIIAR_PA                         ETH_MACMIIAR_PA_Msk

/* ETH_MACMIIDR */
#define ETH_MACMIIDR_MD_Pos                     0U
#define ETH_MACMIIDR_MD_Msk                     (0xFFFFU << ETH_MACMIIDR_MD_Pos)
#define ETH_MACMIIDR_MD                         ETH_MACMIIDR_MD_Msk

/* ETH_MACFCR */
#define ETH_MACFCR_FCB_Pos                      0U
#define ETH_MACFCR_FCB_Msk                      (0x1U << ETH_MACFCR_FCB_Pos)
#define ETH_MACFCR_FCB                          ETH_MACFCR_FCB_Msk
#define ETH_MACFCR_TFCE_Pos                     1U
#define ETH_MACFCR_TFCE_Msk                     (0x1U << ETH_MACFCR_TFCE_Pos)
#define ETH_MACFCR_TFCE                         ETH_MACFCR_TFCE_Msk
#define ETH_MACFCR_RFCE_Pos                     2U
#define ETH_MACFCR_RFCE_Msk                     (0x1U << ETH_MACFCR_RFCE_Pos)
#define ETH_MACFCR_RFCE                         ETH_MACFCR_RFCE_Msk
#define ETH_MACFCR_UPFD_Pos                     3U
#define ETH_MACFCR_UPFD_Msk                     (0x1U << ETH_MACFCR_UPFD_Pos)
#define ETH_MACFCR_UPFD                         ETH_MACFCR_UPFD_Msk
#define ETH_MACFCR_PT_Pos                       16U
#define ETH_MACFCR_PT_Msk                       (0xFFFFU << ETH_MACFCR_PT_Pos)
#define ETH_MACFCR_PT                           ETH_MACFCR_PT_Msk

/* ETH_MACVLANTR */
#define ETH_MACVLANTR_VLANTI_Pos                0U
#define ETH_MACVLANTR_VLANTI_Msk                (0xFFFFU << ETH_MACVLANTR_VLANTI_Pos)
#define ETH_MACVLANTR_VLANTI                    ETH_MACVLANTR_VLANTI_Msk
#define ETH_MACVLANTR_VLANTC_Pos                16U
#define ETH_MACVLANTR_VLANTC_Msk                (0x1U << ETH_MACVLANTR_VLANTC_Pos)
#define ETH_MACVLANTR_VLANTC                    ETH_MACVLANTR_VLANTC_Msk

/* ETH_MACPMTCSR */
#define ETH_MACPMTCSR_PD_Pos                    0U
#define ETH_MACPMTCSR_PD_Msk                    (0x1U << ETH_MACPMTCSR_PD_Pos)
#define ETH_MACPMTCSR_PD                        ETH_MACPMTCSR_PD_Msk
#define ETH_MACPMTCSR_MPE_Pos                   1U
#define ETH_MACPMTCSR_MPE_Msk                   (0x1U << ETH_MACPMTCSR_MPE_Pos)
#define ETH_MACPMTCSR_MPE                       ETH_MACPMTCSR_MPE_Msk
#define ETH_MACPMTCSR_WFE_Pos                   2U
#define ETH_MACPMTCSR_WFE_Msk                   (0x1U << ETH_MACPMTCSR_WFE_Pos)
#define ETH_MACPMTCSR_WFE                       ETH_MACPMTCSR_WFE_Msk
#define ETH_MACPMTCSR_PHYE_Pos                  3U
#define ETH_MACPMTCSR_PHYE_Msk                  (0x1U << ETH_MACPMTCSR_PHYE_Pos)
#define ETH_MACPMTCSR_PHYE                      ETH_MACPMTCSR_PHYE_Msk
#define ETH_MACPMTCSR_MPR_Pos                   5U
#define ETH_MACPMTCSR_MPR_Msk                   (0x1U << ETH_MACPMTCSR_MPR_Pos)
#define ETH_MACPMTCSR_MPR                       ETH_MACPMTCSR_MPR_Msk
#define ETH_MACPMTCSR_WFR_Pos                   6U
#define ETH_MACPMTCSR_WFR_Msk                   (0x1U << ETH_MACPMTCSR_WFR_Pos)
#define ETH_MACPMTCSR_WFR                       ETH_MACPMTCSR_WFR_Msk
#define ETH_MACPMTCSR_PHYR_Pos                  7U
#define ETH_MACPMTCSR_PHYR_Msk                  (0x1U << ETH_MACPMTCSR_PHYR_Pos)
#define ETH_MACPMTCSR_PHYR                      ETH_MACPMTCSR_PHYR_Msk
#define ETH_MACPMTCSR_GU_Pos                    9U
#define ETH_MACPMTCSR_GU_Msk                    (0x1U << ETH_MACPMTCSR_GU_Pos)
#define ETH_MACPMTCSR_GU                        ETH_MACPMTCSR_GU_Msk
#define ETH_MACPMTCSR_WFFRPR_Pos                31U
#define ETH_MACPMTCSR_WFFRPR_Msk                (0x1U << ETH_MACPMTCSR_WFFRPR_Pos)
#define ETH_MACPMTCSR_WFFRPR                    ETH_MACPMTCSR_WFFRPR_Msk

/* ETH_MACSR */
#define ETH_MACSR_PMTS_Pos                      3U
#define ETH_MACSR_PMTS_Msk                      (0x1U << ETH_MACSR_PMTS_Pos)
#define ETH_MACSR_PMTS                          ETH_MACSR_PMTS_Msk
#define ETH_MACSR_MMCS_Pos                      4U
#define ETH_MACSR_MMCS_Msk                      (0x1U << ETH_MACSR_MMCS_Pos)
#define ETH_MACSR_MMCS                          ETH_MACSR_MMCS_Msk
#define ETH_MACSR_MMCRS_Pos                     5U
#define ETH_MACSR_MMCRS_Msk                     (0x1U << ETH_MACSR_MMCRS_Pos)
#define ETH_MACSR_MMCRS                         ETH_MACSR_MMCRS_Msk
#define ETH_MACSR_MMCTS_Pos                     6U
#define ETH_MACSR_MMCTS_Msk                     (0x1U << ETH_MACSR_MMCTS_Pos)
#define ETH_MACSR_MMCTS                         ETH_MACSR_MMCTS_Msk
#define ETH_MACSR_TSTS_Pos                      9U
#define ETH_MACSR_TSTS_Msk                      (0x1U << ETH_MACSR_TSTS_Pos)
#define ETH_MACSR_TSTS                          ETH_MACSR_TSTS_Msk

/* ETH_MACIMR */
#define ETH_MACIMR_PMTIM_Pos                    3U
#define ETH_MACIMR_PMTIM_Msk                    (0x1U << ETH_MACIMR_PMTIM_Pos)
#define ETH_MACIMR_PMTIM                        ETH_MACIMR_PMTIM_Msk
#define ETH_MACIMR_TSTIM_Pos                    9U
#define ETH_MACIMR_TSTIM_Msk                    (0x1U << ETH_MACIMR_TSTIM_Pos)
#define ETH_MACIMR_TSTIM                        ETH_MACIMR_TSTIM_Msk

/* ETH_MACA0HR */
#define ETH_MACA0HR_MACA0H_Pos                  0U
#define ETH_MACA0HR_MACA0H_Msk                  (0xFFFFU << ETH_MACA0HR_MACA0H_Pos)
#define ETH_MACA0HR_MACA0H                      ETH_MACA0HR_MACA0H_Msk
#define ETH_MACA0HR_MO_Pos                      31U
#define ETH_MACA0HR_MO_Msk                      (0x1U << ETH_MACA0HR_MO_Pos)
#define ETH_MACA0HR_MO                          ETH_MACA0HR_MO_Msk

/* ETH_MACA0LR */
#define ETH_MACA0LR_MACA0L_Pos                  0U
#define ETH_MACA0LR_MACA0L_Msk                  (0xFFFFFFFFU << ETH_MACA0LR_MACA0L_Pos)
#define ETH_MACA0LR_MACA0L                      ETH_MACA0LR_MACA0L_Msk

/* ETH_MACA1HR */
#define ETH_MACA1HR_MACA1H_Pos                  0U
#define ETH_MACA1HR_MACA1H_Msk                  (0xFFFFU << ETH_MACA1HR_MACA1H_Pos)
#define ETH_MACA1HR_MACA1H                      ETH_MACA1HR_MACA1H_Msk
#define ETH_MACA1HR_MBC_Pos                     24U
#define ETH_MACA1HR_MBC_Msk                     (0x3FU << ETH_MACA1HR_MBC_Pos)
#define ETH_MACA1HR_MBC                         ETH_MACA1HR_MBC_Msk
#define ETH_MACA1HR_SA_Pos                      30U
#define ETH_MACA1HR_SA_Msk                      (0x1U << ETH_MACA1HR_SA_Pos)
#define ETH_MACA1HR_SA                          ETH_MACA1HR_SA_Msk
#define ETH_MACA1HR_AE_Pos                      31U
#define ETH_MACA1HR_AE_Msk                      (0x1U << ETH_MACA1HR_AE_Pos)
#define ETH_MACA1HR_AE                          ETH_MACA1HR_AE_Msk

/* ETH_MACA1LR */
#define ETH_MACA1LR_MACA1L_Pos                  0U
#define ETH_MACA1LR_MACA1L_Msk                  (0xFFFFFFFFU << ETH_MACA1LR_MACA1L_Pos)
#define ETH_MACA1LR_MACA1L                      ETH_MACA1LR_MACA1L_Msk

/* ETH_MACA2HR */
#define ETH_MACA2HR_MACA2H_Pos                  0U
#define ETH_MACA2HR_MACA2H_Msk                  (0xFFFFU << ETH_MACA2HR_MACA2H_Pos)
#define ETH_MACA2HR_MACA2H                      ETH_MACA2HR_MACA2H_Msk
#define ETH_MACA2HR_MBC_Pos                     24U
#define ETH_MACA2HR_MBC_Msk                     (0x3FU << ETH_MACA2HR_MBC_Pos)
#define ETH_MACA2HR_MBC                         ETH_MACA2HR_MBC_Msk
#define ETH_MACA2HR_SA_Pos                      30U
#define ETH_MACA2HR_SA_Msk                      (0x1U << ETH_MACA2HR_SA_Pos)
#define ETH_MACA2HR_SA                          ETH_MACA2HR_SA_Msk
#define ETH_MACA2HR_AE_Pos                      31U
#define ETH_MACA2HR_AE_Msk                      (0x1U << ETH_MACA2HR_AE_Pos)
#define ETH_MACA2HR_AE                          ETH_MACA2HR_AE_Msk

/* ETH_MACA2LR */
#define ETH_MACA2LR_MACA2L_Pos                  0U
#define ETH_MACA2LR_MACA2L_Msk                  (0xFFFFFFFFU << ETH_MACA2LR_MACA2L_Pos)
#define ETH_MACA2LR_MACA2L                      ETH_MACA2LR_MACA2L_Msk

/* ETH_MACA3HR */
#define ETH_MACA3HR_MACA3H_Pos                  0U
#define ETH_MACA3HR_MACA3H_Msk                  (0xFFFFU << ETH_MACA3HR_MACA3H_Pos)
#define ETH_MACA3HR_MACA3H                      ETH_MACA3HR_MACA3H_Msk
#define ETH_MACA3HR_MBC_Pos                     24U
#define ETH_MACA3HR_MBC_Msk                     (0x3FU << ETH_MACA3HR_MBC_Pos)
#define ETH_MACA3HR_MBC                         ETH_MACA3HR_MBC_Msk
#define ETH_MACA3HR_SA_Pos                      30U
#define ETH_MACA3HR_SA_Msk                      (0x1U << ETH_MACA3HR_SA_Pos)
#define ETH_MACA3HR_SA                          ETH_MACA3HR_SA_Msk
#define ETH_MACA3HR_AE_Pos                      31U
#define ETH_MACA3HR_AE_Msk                      (0x1U << ETH_MACA3HR_AE_Pos)
#define ETH_MACA3HR_AE                          ETH_MACA3HR_AE_Msk

/* ETH_MACA3LR */
#define ETH_MACA3LR_MACA3L_Pos                  0U
#define ETH_MACA3LR_MACA3L_Msk                  (0xFFFFFFFFU << ETH_MACA3LR_MACA3L_Pos)
#define ETH_MACA3LR_MACA3L                      ETH_MACA3LR_MACA3L_Msk

/* ETH_PHY_CR */
#define ETH_PHY_CR_REPHYADDR_Pos                0U
#define ETH_PHY_CR_REPHYADDR_Msk                (0x1FU << ETH_PHY_CR_REPHYADDR_Pos)
#define ETH_PHY_CR_REPHYADDR                    ETH_PHY_CR_REPHYADDR_Msk
#define ETH_PHY_CR_PHYADDR_EN_Pos               7U
#define ETH_PHY_CR_PHYADDR_EN_Msk               (0x1U << ETH_PHY_CR_PHYADDR_EN_Pos)
#define ETH_PHY_CR_PHYADDR_EN                   ETH_PHY_CR_PHYADDR_EN_Msk
#define ETH_PHY_CR_SPEED_Pos                    9U
#define ETH_PHY_CR_SPEED_Msk                    (0x1U << ETH_PHY_CR_SPEED_Pos)
#define ETH_PHY_CR_SPEED                        ETH_PHY_CR_SPEED_Msk
#define ETH_PHY_CR_DUPLEX_Pos                   10U
#define ETH_PHY_CR_DUPLEX_Msk                   (0x1U << ETH_PHY_CR_DUPLEX_Pos)
#define ETH_PHY_CR_DUPLEX                       ETH_PHY_CR_DUPLEX_Msk
#define ETH_PHY_CR_PHY_PD_Pos                   30U
#define ETH_PHY_CR_PHY_PD_Msk                   (0x1U << ETH_PHY_CR_PHY_PD_Pos)
#define ETH_PHY_CR_PHY_PD                       ETH_PHY_CR_PHY_PD_Msk
#define ETH_PHY_CR_PHY_RSTN_Pos                 31U
#define ETH_PHY_CR_PHY_RSTN_Msk                 (0x1U << ETH_PHY_CR_PHY_RSTN_Pos)
#define ETH_PHY_CR_PHY_RSTN                     ETH_PHY_CR_PHY_RSTN_Msk

/* ETH_MMCCR */
#define ETH_MMCCR_CR_Pos                        0U
#define ETH_MMCCR_CR_Msk                        (0x1U << ETH_MMCCR_CR_Pos)
#define ETH_MMCCR_CR                            ETH_MMCCR_CR_Msk
#define ETH_MMCCR_CSR_Pos                       1U
#define ETH_MMCCR_CSR_Msk                       (0x1U << ETH_MMCCR_CSR_Pos)
#define ETH_MMCCR_CSR                           ETH_MMCCR_CSR_Msk
#define ETH_MMCCR_ROR_Pos                       2U
#define ETH_MMCCR_ROR_Msk                       (0x1U << ETH_MMCCR_ROR_Pos)
#define ETH_MMCCR_ROR                           ETH_MMCCR_ROR_Msk
#define ETH_MMCCR_MCF_Pos                       3U
#define ETH_MMCCR_MCF_Msk                       (0x1U << ETH_MMCCR_MCF_Pos)
#define ETH_MMCCR_MCF                           ETH_MMCCR_MCF_Msk

/* ETH_MMCRIR */
#define ETH_MMCRIR_RFCES_Pos                    5U
#define ETH_MMCRIR_RFCES_Msk                    (0x1U << ETH_MMCRIR_RFCES_Pos)
#define ETH_MMCRIR_RFCES                        ETH_MMCRIR_RFCES_Msk
#define ETH_MMCRIR_RGUFS_Pos                    17U
#define ETH_MMCRIR_RGUFS_Msk                    (0x1U << ETH_MMCRIR_RGUFS_Pos)
#define ETH_MMCRIR_RGUFS                        ETH_MMCRIR_RGUFS_Msk

/* ETH_MMCTIR */
#define ETH_MMCTIR_TGFSGS_Pos                   14U
#define ETH_MMCTIR_TGFSGS_Msk                   (0x1U << ETH_MMCTIR_TGFSGS_Pos)
#define ETH_MMCTIR_TGFSGS                       ETH_MMCTIR_TGFSGS_Msk
#define ETH_MMCTIR_TGFMSCS_Pos                  15U
#define ETH_MMCTIR_TGFMSCS_Msk                  (0x1U << ETH_MMCTIR_TGFMSCS_Pos)
#define ETH_MMCTIR_TGFMSCS                      ETH_MMCTIR_TGFMSCS_Msk
#define ETH_MMCTIR_TGFS_Pos                     21U
#define ETH_MMCTIR_TGFS_Msk                     (0x1U << ETH_MMCTIR_TGFS_Pos)
#define ETH_MMCTIR_TGFS                         ETH_MMCTIR_TGFS_Msk

/* ETH_MMCRIMR */
#define ETH_MMCRIMR_RFCEM_Pos                   5U
#define ETH_MMCRIMR_RFCEM_Msk                   (0x1U << ETH_MMCRIMR_RFCEM_Pos)
#define ETH_MMCRIMR_RFCEM                       ETH_MMCRIMR_RFCEM_Msk
#define ETH_MMCRIMR_RFAEM_Pos                   6U
#define ETH_MMCRIMR_RFAEM_Msk                   (0x1U << ETH_MMCRIMR_RFAEM_Pos)
#define ETH_MMCRIMR_RFAEM                       ETH_MMCRIMR_RFAEM_Msk
#define ETH_MMCRIMR_RGUFM_Pos                   17U
#define ETH_MMCRIMR_RGUFM_Msk                   (0x1U << ETH_MMCRIMR_RGUFM_Pos)
#define ETH_MMCRIMR_RGUFM                       ETH_MMCRIMR_RGUFM_Msk

/* ETH_MMCTIMR */
#define ETH_MMCTIMR_TGFSCM_Pos                  14U
#define ETH_MMCTIMR_TGFSCM_Msk                  (0x1U << ETH_MMCTIMR_TGFSCM_Pos)
#define ETH_MMCTIMR_TGFSCM                      ETH_MMCTIMR_TGFSCM_Msk
#define ETH_MMCTIMR_TGFMSCM_Pos                 15U
#define ETH_MMCTIMR_TGFMSCM_Msk                 (0x1U << ETH_MMCTIMR_TGFMSCM_Pos)
#define ETH_MMCTIMR_TGFMSCM                     ETH_MMCTIMR_TGFMSCM_Msk
#define ETH_MMCTIMR_TGFM_Pos                    21U
#define ETH_MMCTIMR_TGFM_Msk                    (0x1U << ETH_MMCTIMR_TGFM_Pos)
#define ETH_MMCTIMR_TGFM                        ETH_MMCTIMR_TGFM_Msk

/* ETH_MMCTGFSCCR */
#define ETH_MMCTGFSCCR_TGFSCCR_Pos              0U
#define ETH_MMCTGFSCCR_TGFSCCR_Msk              (0xFFFFFFFFU << ETH_MMCTGFSCCR_TGFSCCR_Pos)
#define ETH_MMCTGFSCCR_TGFSCCR                  ETH_MMCTGFSCCR_TGFSCCR_Msk

/* ETH_MMCTGFMSCCR */
#define ETH_MMCTGFMSCCR_TGFMSCCR_Pos            0U
#define ETH_MMCTGFMSCCR_TGFMSCCR_Msk            (0xFFFFFFFFU << ETH_MMCTGFMSCCR_TGFMSCCR_Pos)
#define ETH_MMCTGFMSCCR_TGFMSCCR                ETH_MMCTGFMSCCR_TGFMSCCR_Msk

/* ETH_MMCTGFCR */
#define ETH_MMCTGFCR_TGFC_Pos                   0U
#define ETH_MMCTGFCR_TGFC_Msk                   (0xFFFFFFFFU << ETH_MMCTGFCR_TGFC_Pos)
#define ETH_MMCTGFCR_TGFC                       ETH_MMCTGFCR_TGFC_Msk

/* ETH_MMCRFCECR */
#define ETH_MMCRFCECR_RFCFCR_Pos                0U
#define ETH_MMCRFCECR_RFCFCR_Msk                (0xFFFFFFFFU << ETH_MMCRFCECR_RFCFCR_Pos)
#define ETH_MMCRFCECR_RFCFCR                    ETH_MMCRFCECR_RFCFCR_Msk

/* ETH_MMCRFAECR */
#define ETH_MMCRFAECR_RFAECR_Pos                0U
#define ETH_MMCRFAECR_RFAECR_Msk                (0xFFFFFFFFU << ETH_MMCRFAECR_RFAECR_Pos)
#define ETH_MMCRFAECR_RFAECR                    ETH_MMCRFAECR_RFAECR_Msk

/* ETH_MMCRAFCR */
#define ETH_MMCRAFCR_RAFCR_Pos                  0U
#define ETH_MMCRAFCR_RAFCR_Msk                  (0xFFFFFFFFU << ETH_MMCRAFCR_RAFCR_Pos)
#define ETH_MMCRAFCR_RAFCR                      ETH_MMCRAFCR_RAFCR_Msk

/* ETH_STATE */
#define ETH_STATE_ETX_STATE_Pos                 0U
#define ETH_STATE_ETX_STATE_Msk                 (0x7U << ETH_STATE_ETX_STATE_Pos)
#define ETH_STATE_ETX_STATE                     ETH_STATE_ETX_STATE_Msk
#define ETH_STATE_ERX_STATE_Pos                 8U
#define ETH_STATE_ERX_STATE_Msk                 (0x7U << ETH_STATE_ERX_STATE_Pos)
#define ETH_STATE_ERX_STATE                     ETH_STATE_ERX_STATE_Msk

/* ETH_MMCRGUFCR */
#define ETH_MMCRGUFCR_RGUFC_Pos                 0U
#define ETH_MMCRGUFCR_RGUFC_Msk                 (0xFFFFFFFFU << ETH_MMCRGUFCR_RGUFC_Pos)
#define ETH_MMCRGUFCR_RGUFC                     ETH_MMCRGUFCR_RGUFC_Msk

/* ETH_PTPTSCR */
#define ETH_PTPTSCR_TSE_Pos                     0U
#define ETH_PTPTSCR_TSE_Msk                     (0x1U << ETH_PTPTSCR_TSE_Pos)
#define ETH_PTPTSCR_TSE                         ETH_PTPTSCR_TSE_Msk
#define ETH_PTPTSCR_TSFCU_Pos                   1U
#define ETH_PTPTSCR_TSFCU_Msk                   (0x1U << ETH_PTPTSCR_TSFCU_Pos)
#define ETH_PTPTSCR_TSFCU                       ETH_PTPTSCR_TSFCU_Msk
#define ETH_PTPTSCR_TSSTI_Pos                   2U
#define ETH_PTPTSCR_TSSTI_Msk                   (0x1U << ETH_PTPTSCR_TSSTI_Pos)
#define ETH_PTPTSCR_TSSTI                       ETH_PTPTSCR_TSSTI_Msk
#define ETH_PTPTSCR_TSSTU_Pos                   3U
#define ETH_PTPTSCR_TSSTU_Msk                   (0x1U << ETH_PTPTSCR_TSSTU_Pos)
#define ETH_PTPTSCR_TSSTU                       ETH_PTPTSCR_TSSTU_Msk
#define ETH_PTPTSCR_TSITE_Pos                   4U
#define ETH_PTPTSCR_TSITE_Msk                   (0x1U << ETH_PTPTSCR_TSITE_Pos)
#define ETH_PTPTSCR_TSITE                       ETH_PTPTSCR_TSITE_Msk
#define ETH_PTPTSCR_TSARU_Pos                   5U
#define ETH_PTPTSCR_TSARU_Msk                   (0x1U << ETH_PTPTSCR_TSARU_Pos)
#define ETH_PTPTSCR_TSARU                       ETH_PTPTSCR_TSARU_Msk

/* ETH_PTPSSIR */
#define ETH_PTPSSIR_STSSI_Pos                   0U
#define ETH_PTPSSIR_STSSI_Msk                   (0xFFU << ETH_PTPSSIR_STSSI_Pos)
#define ETH_PTPSSIR_STSSI                       ETH_PTPSSIR_STSSI_Msk

/* ETH_PTPTSHR */
#define ETH_PTPTSHR_STS_Pos                     0U
#define ETH_PTPTSHR_STS_Msk                     (0xFFFFFFFFU << ETH_PTPTSHR_STS_Pos)
#define ETH_PTPTSHR_STS                         ETH_PTPTSHR_STS_Msk

/* ETH_PTPTSLR */
#define ETH_PTPTSLR_STSS_Pos                    0U
#define ETH_PTPTSLR_STSS_Msk                    (0x7FFFFFFFU << ETH_PTPTSLR_STSS_Pos)
#define ETH_PTPTSLR_STSS                        ETH_PTPTSLR_STSS_Msk
#define ETH_PTPTSLR_STPNS_Pos                   31U
#define ETH_PTPTSLR_STPNS_Msk                   (0x1U << ETH_PTPTSLR_STPNS_Pos)
#define ETH_PTPTSLR_STPNS                       ETH_PTPTSLR_STPNS_Msk

/* ETH_PTPTSHUR */
#define ETH_PTPTSHUR_TSUS_Pos                   0U
#define ETH_PTPTSHUR_TSUS_Msk                   (0xFFFFFFFFU << ETH_PTPTSHUR_TSUS_Pos)
#define ETH_PTPTSHUR_TSUS                       ETH_PTPTSHUR_TSUS_Msk

/* ETH_PTPTSLUR */
#define ETH_PTPTSLUR_TSUSS_Pos                  0U
#define ETH_PTPTSLUR_TSUSS_Msk                  (0xFFFFFFFFU << ETH_PTPTSLUR_TSUSS_Pos)
#define ETH_PTPTSLUR_TSUSS                      ETH_PTPTSLUR_TSUSS_Msk

/* ETH_PTPTSAR */
#define ETH_PTPTSAR_TSA_Pos                     0U
#define ETH_PTPTSAR_TSA_Msk                     (0xFFFFFFFFU << ETH_PTPTSAR_TSA_Pos)
#define ETH_PTPTSAR_TSA                         ETH_PTPTSAR_TSA_Msk

/* ETH_PTPTTHR */
#define ETH_PTPTTHR_TTSH_Pos                    0U
#define ETH_PTPTTHR_TTSH_Msk                    (0xFFFFFFFFU << ETH_PTPTTHR_TTSH_Pos)
#define ETH_PTPTTHR_TTSH                        ETH_PTPTTHR_TTSH_Msk

/* ETH_PTPTTLR */
#define ETH_PTPTTLR_TTSL_Pos                    0U
#define ETH_PTPTTLR_TTSL_Msk                    (0xFFFFFFFFU << ETH_PTPTTLR_TTSL_Pos)
#define ETH_PTPTTLR_TTSL                        ETH_PTPTTLR_TTSL_Msk

/* ETH_DMABMR */
#define ETH_DMABMR_SR_Pos                       0U
#define ETH_DMABMR_SR_Msk                       (0x1U << ETH_DMABMR_SR_Pos)
#define ETH_DMABMR_SR                           ETH_DMABMR_SR_Msk
#define ETH_DMABMR_DSL_Pos                      2U
#define ETH_DMABMR_DSL_Msk                      (0x1FU << ETH_DMABMR_DSL_Pos)
#define ETH_DMABMR_DSL                          ETH_DMABMR_DSL_Msk

/* ETH_DMATPDR */
#define ETH_DMATPDR_TPD_Pos                     0U
#define ETH_DMATPDR_TPD_Msk                     (0xFFFFFFFFU << ETH_DMATPDR_TPD_Pos)
#define ETH_DMATPDR_TPD                         ETH_DMATPDR_TPD_Msk

/* ETH_DMARPDR */
#define ETH_DMARPDR_RPD_Pos                     0U
#define ETH_DMARPDR_RPD_Msk                     (0xFFFFFFFFU << ETH_DMARPDR_RPD_Pos)
#define ETH_DMARPDR_RPD                         ETH_DMARPDR_RPD_Msk

/* ETH_DMARDLAR */
#define ETH_DMARDLAR_SRL_Pos                    0U
#define ETH_DMARDLAR_SRL_Msk                    (0xFFFFFFFFU << ETH_DMARDLAR_SRL_Pos)
#define ETH_DMARDLAR_SRL                        ETH_DMARDLAR_SRL_Msk

/* ETH_DMATDLAR */
#define ETH_DMATDLAR_STL_Pos                    0U
#define ETH_DMATDLAR_STL_Msk                    (0xFFFFFFFFU << ETH_DMATDLAR_STL_Pos)
#define ETH_DMATDLAR_STL                        ETH_DMATDLAR_STL_Msk

/* ETH_DMASR */
#define ETH_DMASR_TS_Pos                        0U
#define ETH_DMASR_TS_Msk                        (0x1U << ETH_DMASR_TS_Pos)
#define ETH_DMASR_TS                            ETH_DMASR_TS_Msk
#define ETH_DMASR_TPSS_Pos                      1U
#define ETH_DMASR_TPSS_Msk                      (0x1U << ETH_DMASR_TPSS_Pos)
#define ETH_DMASR_TPSS                          ETH_DMASR_TPSS_Msk
#define ETH_DMASR_TBUS_Pos                      2U
#define ETH_DMASR_TBUS_Msk                      (0x1U << ETH_DMASR_TBUS_Pos)
#define ETH_DMASR_TBUS                          ETH_DMASR_TBUS_Msk
#define ETH_DMASR_TJTS_Pos                      3U
#define ETH_DMASR_TJTS_Msk                      (0x1U << ETH_DMASR_TJTS_Pos)
#define ETH_DMASR_TJTS                          ETH_DMASR_TJTS_Msk
#define ETH_DMASR_ROS_Pos                       4U
#define ETH_DMASR_ROS_Msk                       (0x1U << ETH_DMASR_ROS_Pos)
#define ETH_DMASR_ROS                           ETH_DMASR_ROS_Msk
#define ETH_DMASR_TUS_Pos                       5U
#define ETH_DMASR_TUS_Msk                       (0x1U << ETH_DMASR_TUS_Pos)
#define ETH_DMASR_TUS                           ETH_DMASR_TUS_Msk
#define ETH_DMASR_RS_Pos                        6U
#define ETH_DMASR_RS_Msk                        (0x1U << ETH_DMASR_RS_Pos)
#define ETH_DMASR_RS                            ETH_DMASR_RS_Msk
#define ETH_DMASR_RBUS_Pos                      7U
#define ETH_DMASR_RBUS_Msk                      (0x1U << ETH_DMASR_RBUS_Pos)
#define ETH_DMASR_RBUS                          ETH_DMASR_RBUS_Msk
#define ETH_DMASR_RPSS_Pos                      8U
#define ETH_DMASR_RPSS_Msk                      (0x1U << ETH_DMASR_RPSS_Pos)
#define ETH_DMASR_RPSS                          ETH_DMASR_RPSS_Msk
#define ETH_DMASR_RWTS_Pos                      9U
#define ETH_DMASR_RWTS_Msk                      (0x1U << ETH_DMASR_RWTS_Pos)
#define ETH_DMASR_RWTS                          ETH_DMASR_RWTS_Msk
#define ETH_DMASR_ETS_Pos                       10U
#define ETH_DMASR_ETS_Msk                       (0x1U << ETH_DMASR_ETS_Pos)
#define ETH_DMASR_ETS                           ETH_DMASR_ETS_Msk
#define ETH_DMASR_PHYLINK_SR_Pos                11U
#define ETH_DMASR_PHYLINK_SR_Msk                (0x1U << ETH_DMASR_PHYLINK_SR_Pos)
#define ETH_DMASR_PHYLINK_SR                    ETH_DMASR_PHYLINK_SR_Msk
#define ETH_DMASR_ERS_Pos                       14U
#define ETH_DMASR_ERS_Msk                       (0x1U << ETH_DMASR_ERS_Pos)
#define ETH_DMASR_ERS                           ETH_DMASR_ERS_Msk
#define ETH_DMASR_AIS_Pos                       15U
#define ETH_DMASR_AIS_Msk                       (0x1U << ETH_DMASR_AIS_Pos)
#define ETH_DMASR_AIS                           ETH_DMASR_AIS_Msk
#define ETH_DMASR_NIS_Pos                       16U
#define ETH_DMASR_NIS_Msk                       (0x1U << ETH_DMASR_NIS_Pos)
#define ETH_DMASR_NIS                           ETH_DMASR_NIS_Msk
#define ETH_DMASR_RPS_Pos                       17U
#define ETH_DMASR_RPS_Msk                       (0x7U << ETH_DMASR_RPS_Pos)
#define ETH_DMASR_RPS                           ETH_DMASR_RPS_Msk
#define ETH_DMASR_TPS_Pos                       20U
#define ETH_DMASR_TPS_Msk                       (0x7U << ETH_DMASR_TPS_Pos)
#define ETH_DMASR_TPS                           ETH_DMASR_TPS_Msk
#define ETH_DMASR_EBS_Pos                       23U
#define ETH_DMASR_EBS_Msk                       (0x7U << ETH_DMASR_EBS_Pos)
#define ETH_DMASR_EBS                           ETH_DMASR_EBS_Msk
#define ETH_DMASR_MMCS_Pos                      27U
#define ETH_DMASR_MMCS_Msk                      (0x1U << ETH_DMASR_MMCS_Pos)
#define ETH_DMASR_MMCS                          ETH_DMASR_MMCS_Msk
#define ETH_DMASR_PMTS_Pos                      28U
#define ETH_DMASR_PMTS_Msk                      (0x1U << ETH_DMASR_PMTS_Pos)
#define ETH_DMASR_PMTS                          ETH_DMASR_PMTS_Msk
#define ETH_DMASR_TSTS_Pos                      29U
#define ETH_DMASR_TSTS_Msk                      (0x1U << ETH_DMASR_TSTS_Pos)
#define ETH_DMASR_TSTS                          ETH_DMASR_TSTS_Msk

/* ETH_DMAOMR */
#define ETH_DMAOMR_SR_Pos                       1U
#define ETH_DMAOMR_SR_Msk                       (0x1U << ETH_DMAOMR_SR_Pos)
#define ETH_DMAOMR_SR                           ETH_DMAOMR_SR_Msk
#define ETH_DMAOMR_FUGF_Pos                     6U
#define ETH_DMAOMR_FUGF_Msk                     (0x1U << ETH_DMAOMR_FUGF_Pos)
#define ETH_DMAOMR_FUGF                         ETH_DMAOMR_FUGF_Msk
#define ETH_DMAOMR_FEF_Pos                      7U
#define ETH_DMAOMR_FEF_Msk                      (0x1U << ETH_DMAOMR_FEF_Pos)
#define ETH_DMAOMR_FEF                          ETH_DMAOMR_FEF_Msk
#define ETH_DMAOMR_ST_Pos                       13U
#define ETH_DMAOMR_ST_Msk                       (0x1U << ETH_DMAOMR_ST_Pos)
#define ETH_DMAOMR_ST                           ETH_DMAOMR_ST_Msk
#define ETH_DMAOMR_FTF_Pos                      20U
#define ETH_DMAOMR_FTF_Msk                      (0x1U << ETH_DMAOMR_FTF_Pos)
#define ETH_DMAOMR_FTF                          ETH_DMAOMR_FTF_Msk
#define ETH_DMAOMR_TSF_Pos                      21U
#define ETH_DMAOMR_TSF_Msk                      (0x1U << ETH_DMAOMR_TSF_Pos)
#define ETH_DMAOMR_TSF                          ETH_DMAOMR_TSF_Msk
#define ETH_DMAOMR_DTCEFD_Pos                   26U
#define ETH_DMAOMR_DTCEFD_Msk                   (0x1U << ETH_DMAOMR_DTCEFD_Pos)
#define ETH_DMAOMR_DTCEFD                       ETH_DMAOMR_DTCEFD_Msk

/* ETH_DMAIER */
#define ETH_DMAIER_TIE_Pos                      0U
#define ETH_DMAIER_TIE_Msk                      (0x1U << ETH_DMAIER_TIE_Pos)
#define ETH_DMAIER_TIE                          ETH_DMAIER_TIE_Msk
#define ETH_DMAIER_TPSIE_Pos                    1U
#define ETH_DMAIER_TPSIE_Msk                    (0x1U << ETH_DMAIER_TPSIE_Pos)
#define ETH_DMAIER_TPSIE                        ETH_DMAIER_TPSIE_Msk
#define ETH_DMAIER_TBUIE_Pos                    2U
#define ETH_DMAIER_TBUIE_Msk                    (0x1U << ETH_DMAIER_TBUIE_Pos)
#define ETH_DMAIER_TBUIE                        ETH_DMAIER_TBUIE_Msk
#define ETH_DMAIER_TJTIE_Pos                    3U
#define ETH_DMAIER_TJTIE_Msk                    (0x1U << ETH_DMAIER_TJTIE_Pos)
#define ETH_DMAIER_TJTIE                        ETH_DMAIER_TJTIE_Msk
#define ETH_DMAIER_ROIE_Pos                     4U
#define ETH_DMAIER_ROIE_Msk                     (0x1U << ETH_DMAIER_ROIE_Pos)
#define ETH_DMAIER_ROIE                         ETH_DMAIER_ROIE_Msk
#define ETH_DMAIER_TUIE_Pos                     5U
#define ETH_DMAIER_TUIE_Msk                     (0x1U << ETH_DMAIER_TUIE_Pos)
#define ETH_DMAIER_TUIE                         ETH_DMAIER_TUIE_Msk
#define ETH_DMAIER_RIE_Pos                      6U
#define ETH_DMAIER_RIE_Msk                      (0x1U << ETH_DMAIER_RIE_Pos)
#define ETH_DMAIER_RIE                          ETH_DMAIER_RIE_Msk
#define ETH_DMAIER_RBUIE_Pos                    7U
#define ETH_DMAIER_RBUIE_Msk                    (0x1U << ETH_DMAIER_RBUIE_Pos)
#define ETH_DMAIER_RBUIE                        ETH_DMAIER_RBUIE_Msk
#define ETH_DMAIER_RPSIE_Pos                    8U
#define ETH_DMAIER_RPSIE_Msk                    (0x1U << ETH_DMAIER_RPSIE_Pos)
#define ETH_DMAIER_RPSIE                        ETH_DMAIER_RPSIE_Msk
#define ETH_DMAIER_RWTIE_Pos                    9U
#define ETH_DMAIER_RWTIE_Msk                    (0x1U << ETH_DMAIER_RWTIE_Pos)
#define ETH_DMAIER_RWTIE                        ETH_DMAIER_RWTIE_Msk
#define ETH_DMAIER_ETIE_Pos                     10U
#define ETH_DMAIER_ETIE_Msk                     (0x1U << ETH_DMAIER_ETIE_Pos)
#define ETH_DMAIER_ETIE                         ETH_DMAIER_ETIE_Msk
#define ETH_DMAIER_PHYLINK_IER_Pos              11U
#define ETH_DMAIER_PHYLINK_IER_Msk              (0x1U << ETH_DMAIER_PHYLINK_IER_Pos)
#define ETH_DMAIER_PHYLINK_IER                  ETH_DMAIER_PHYLINK_IER_Msk
#define ETH_DMAIER_ERIE_Pos                     14U
#define ETH_DMAIER_ERIE_Msk                     (0x1U << ETH_DMAIER_ERIE_Pos)
#define ETH_DMAIER_ERIE                         ETH_DMAIER_ERIE_Msk
#define ETH_DMAIER_AISE_Pos                     15U
#define ETH_DMAIER_AISE_Msk                     (0x1U << ETH_DMAIER_AISE_Pos)
#define ETH_DMAIER_AISE                         ETH_DMAIER_AISE_Msk
#define ETH_DMAIER_NISE_Pos                     16U
#define ETH_DMAIER_NISE_Msk                     (0x1U << ETH_DMAIER_NISE_Pos)
#define ETH_DMAIER_NISE                         ETH_DMAIER_NISE_Msk

/* ETH_DMAMFBOCR */
#define ETH_DMAMFBOCR_MFC_Pos                   0U
#define ETH_DMAMFBOCR_MFC_Msk                   (0xFFFFU << ETH_DMAMFBOCR_MFC_Pos)
#define ETH_DMAMFBOCR_MFC                       ETH_DMAMFBOCR_MFC_Msk
#define ETH_DMAMFBOCR_OMFC_Pos                  16U
#define ETH_DMAMFBOCR_OMFC_Msk                  (0x1U << ETH_DMAMFBOCR_OMFC_Pos)
#define ETH_DMAMFBOCR_OMFC                      ETH_DMAMFBOCR_OMFC_Msk
#define ETH_DMAMFBOCR_MFA_Pos                   17U
#define ETH_DMAMFBOCR_MFA_Msk                   (0x7FFU << ETH_DMAMFBOCR_MFA_Pos)
#define ETH_DMAMFBOCR_MFA                       ETH_DMAMFBOCR_MFA_Msk
#define ETH_DMAMFBOCR_OFOC_Pos                  28U
#define ETH_DMAMFBOCR_OFOC_Msk                  (0x1U << ETH_DMAMFBOCR_OFOC_Pos)
#define ETH_DMAMFBOCR_OFOC                      ETH_DMAMFBOCR_OFOC_Msk

/* ETH_DMACHTDR */
#define ETH_DMACHTDR_HTDAP_Pos                  0U
#define ETH_DMACHTDR_HTDAP_Msk                  (0xFFFFFFFFU << ETH_DMACHTDR_HTDAP_Pos)
#define ETH_DMACHTDR_HTDAP                      ETH_DMACHTDR_HTDAP_Msk

/* ETH_DMACHRDR */
#define ETH_DMACHRDR_HRDAP_Pos                  0U
#define ETH_DMACHRDR_HRDAP_Msk                  (0xFFFFFFFFU << ETH_DMACHRDR_HRDAP_Pos)
#define ETH_DMACHRDR_HRDAP                      ETH_DMACHRDR_HRDAP_Msk

/* ETH_DMACHTBAR */
#define ETH_DMACHTBAR_HTBAP_Pos                 0U
#define ETH_DMACHTBAR_HTBAP_Msk                 (0xFFFFFFFFU << ETH_DMACHTBAR_HTBAP_Pos)
#define ETH_DMACHTBAR_HTBAP                     ETH_DMACHTBAR_HTBAP_Msk

/* ETH_DMACHRBAR */
#define ETH_DMACHRBAR_HRBAP_Pos                 0U
#define ETH_DMACHRBAR_HRBAP_Msk                 (0xFFFFFFFFU << ETH_DMACHRBAR_HRBAP_Pos)
#define ETH_DMACHRBAR_HRBAP                     ETH_DMACHRBAR_HRBAP_Msk

/*===========================================================================*/
/* EXTEND (v4x7) fields.                                                     */
/*===========================================================================*/

/* EXTEND_CTR */
#define EXTEND_CTR_LKUPEN_Pos                   6U
#define EXTEND_CTR_LKUPEN_Msk                   (0x1U << EXTEND_CTR_LKUPEN_Pos)
#define EXTEND_CTR_LKUPEN                       EXTEND_CTR_LKUPEN_Msk
#define EXTEND_CTR_LKUPRST_Pos                  7U
#define EXTEND_CTR_LKUPRST_Msk                  (0x1U << EXTEND_CTR_LKUPRST_Pos)
#define EXTEND_CTR_LKUPRST                      EXTEND_CTR_LKUPRST_Msk
#define EXTEND_CTR_ULLDOTRIM_Pos                8U
#define EXTEND_CTR_ULLDOTRIM_Msk                (0x3U << EXTEND_CTR_ULLDOTRIM_Pos)
#define EXTEND_CTR_ULLDOTRIM                    EXTEND_CTR_ULLDOTRIM_Msk
#define EXTEND_CTR_LDO18_ADJ_Pos                12U
#define EXTEND_CTR_LDO18_ADJ_Msk                (0x1U << EXTEND_CTR_LDO18_ADJ_Pos)
#define EXTEND_CTR_LDO18_ADJ                    EXTEND_CTR_LDO18_ADJ_Msk

/* EXTEND_OPA */
#define EXTEND_OPA_EN1_Pos                      0U
#define EXTEND_OPA_EN1_Msk                      (0x1U << EXTEND_OPA_EN1_Pos)
#define EXTEND_OPA_EN1                          EXTEND_OPA_EN1_Msk
#define EXTEND_OPA_MODE1_Pos                    1U
#define EXTEND_OPA_MODE1_Msk                    (0x1U << EXTEND_OPA_MODE1_Pos)
#define EXTEND_OPA_MODE1                        EXTEND_OPA_MODE1_Msk
#define EXTEND_OPA_NSEL1_Pos                    2U
#define EXTEND_OPA_NSEL1_Msk                    (0x7U << EXTEND_OPA_NSEL1_Pos)
#define EXTEND_OPA_NSEL1                        EXTEND_OPA_NSEL1_Msk
#define EXTEND_OPA_PSEL1_Pos                    5U
#define EXTEND_OPA_PSEL1_Msk                    (0x1U << EXTEND_OPA_PSEL1_Pos)
#define EXTEND_OPA_PSEL1                        EXTEND_OPA_PSEL1_Msk
#define EXTEND_OPA_PGADIF1_Pos                  6U
#define EXTEND_OPA_PGADIF1_Msk                  (0x1U << EXTEND_OPA_PGADIF1_Pos)
#define EXTEND_OPA_PGADIF1                      EXTEND_OPA_PGADIF1_Msk
#define EXTEND_OPA_FB_EN1_Pos                   7U
#define EXTEND_OPA_FB_EN1_Msk                   (0x1U << EXTEND_OPA_FB_EN1_Pos)
#define EXTEND_OPA_FB_EN1                       EXTEND_OPA_FB_EN1_Msk
#define EXTEND_OPA_HS1_Pos                      8U
#define EXTEND_OPA_HS1_Msk                      (0x1U << EXTEND_OPA_HS1_Pos)
#define EXTEND_OPA_HS1                          EXTEND_OPA_HS1_Msk

/* OPA_CTLR */
#define OPA_CTLR_EN1_Pos                        0U
#define OPA_CTLR_EN1_Msk                        (0x1U << OPA_CTLR_EN1_Pos)
#define OPA_CTLR_EN1                            OPA_CTLR_EN1_Msk
#define OPA_CTLR_MODE1_Pos                      1U
#define OPA_CTLR_MODE1_Msk                      (0x1U << OPA_CTLR_MODE1_Pos)
#define OPA_CTLR_MODE1                          OPA_CTLR_MODE1_Msk
#define OPA_CTLR_NSEL1_Pos                      2U
#define OPA_CTLR_NSEL1_Msk                      (0x7U << OPA_CTLR_NSEL1_Pos)
#define OPA_CTLR_NSEL1                          OPA_CTLR_NSEL1_Msk
#define OPA_CTLR_PSEL1_Pos                      5U
#define OPA_CTLR_PSEL1_Msk                      (0x1U << OPA_CTLR_PSEL1_Pos)
#define OPA_CTLR_PSEL1                          OPA_CTLR_PSEL1_Msk
#define OPA_CTLR_PGADIF1_Pos                    6U
#define OPA_CTLR_PGADIF1_Msk                    (0x1U << OPA_CTLR_PGADIF1_Pos)
#define OPA_CTLR_PGADIF1                        OPA_CTLR_PGADIF1_Msk
#define OPA_CTLR_FB_EN1_Pos                     7U
#define OPA_CTLR_FB_EN1_Msk                     (0x1U << OPA_CTLR_FB_EN1_Pos)
#define OPA_CTLR_FB_EN1                         OPA_CTLR_FB_EN1_Msk
#define OPA_CTLR_HS1_Pos                        8U
#define OPA_CTLR_HS1_Msk                        (0x1U << OPA_CTLR_HS1_Pos)
#define OPA_CTLR_HS1                            OPA_CTLR_HS1_Msk

/*===========================================================================*/
/* EXTI (v4x7) fields.                                                       */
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
/* FLASH (v4x7) fields.                                                      */
/*===========================================================================*/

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
#define FLASH_STATR_WR_BSY_Pos                  1U
#define FLASH_STATR_WR_BSY_Msk                  (0x1U << FLASH_STATR_WR_BSY_Pos)
#define FLASH_STATR_WR_BSY                      FLASH_STATR_WR_BSY_Msk
#define FLASH_STATR_WRPRTERR_Pos                4U
#define FLASH_STATR_WRPRTERR_Msk                (0x1U << FLASH_STATR_WRPRTERR_Pos)
#define FLASH_STATR_WRPRTERR                    FLASH_STATR_WRPRTERR_Msk
#define FLASH_STATR_EOP_Pos                     5U
#define FLASH_STATR_EOP_Msk                     (0x1U << FLASH_STATR_EOP_Pos)
#define FLASH_STATR_EOP                         FLASH_STATR_EOP_Msk
#define FLASH_STATR_ENHANCE_MOD_STA_Pos         7U
#define FLASH_STATR_ENHANCE_MOD_STA_Msk         (0x1U << FLASH_STATR_ENHANCE_MOD_STA_Pos)
#define FLASH_STATR_ENHANCE_MOD_STA             FLASH_STATR_ENHANCE_MOD_STA_Msk

/* FLASH_CTLR */
#define FLASH_CTLR_PG_Pos                       0U
#define FLASH_CTLR_PG_Msk                       (0x1U << FLASH_CTLR_PG_Pos)
#define FLASH_CTLR_PG                           FLASH_CTLR_PG_Msk
#define FLASH_CTLR_PER_Pos                      1U
#define FLASH_CTLR_PER_Msk                      (0x1U << FLASH_CTLR_PER_Pos)
#define FLASH_CTLR_PER                          FLASH_CTLR_PER_Msk
#define FLASH_CTLR_MER_Pos                      2U
#define FLASH_CTLR_MER_Msk                      (0x1U << FLASH_CTLR_MER_Pos)
#define FLASH_CTLR_MER                          FLASH_CTLR_MER_Msk
#define FLASH_CTLR_OBPG_Pos                     4U
#define FLASH_CTLR_OBPG_Msk                     (0x1U << FLASH_CTLR_OBPG_Pos)
#define FLASH_CTLR_OBPG                         FLASH_CTLR_OBPG_Msk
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
#define FLASH_CTLR_FLOCK_Pos                    15U
#define FLASH_CTLR_FLOCK_Msk                    (0x1U << FLASH_CTLR_FLOCK_Pos)
#define FLASH_CTLR_FLOCK                        FLASH_CTLR_FLOCK_Msk
#define FLASH_CTLR_FTPG_Pos                     16U
#define FLASH_CTLR_FTPG_Msk                     (0x1U << FLASH_CTLR_FTPG_Pos)
#define FLASH_CTLR_FTPG                         FLASH_CTLR_FTPG_Msk
#define FLASH_CTLR_BER32_Pos                    18U
#define FLASH_CTLR_BER32_Msk                    (0x1U << FLASH_CTLR_BER32_Pos)
#define FLASH_CTLR_BER32                        FLASH_CTLR_BER32_Msk
#define FLASH_CTLR_PGSTRT_Pos                   21U
#define FLASH_CTLR_PGSTRT_Msk                   (0x1U << FLASH_CTLR_PGSTRT_Pos)
#define FLASH_CTLR_PGSTRT                       FLASH_CTLR_PGSTRT_Msk
#define FLASH_CTLR_RSENACT_Pos                  22U
#define FLASH_CTLR_RSENACT_Msk                  (0x1U << FLASH_CTLR_RSENACT_Pos)
#define FLASH_CTLR_RSENACT                      FLASH_CTLR_RSENACT_Msk
#define FLASH_CTLR_EHMOD_Pos                    24U
#define FLASH_CTLR_EHMOD_Msk                    (0x1U << FLASH_CTLR_EHMOD_Pos)
#define FLASH_CTLR_EHMOD                        FLASH_CTLR_EHMOD_Msk
#define FLASH_CTLR_SCKMOD_Pos                   25U
#define FLASH_CTLR_SCKMOD_Msk                   (0x3U << FLASH_CTLR_SCKMOD_Pos)
#define FLASH_CTLR_SCKMOD                       FLASH_CTLR_SCKMOD_Msk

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
#define FLASH_OBR_RAM_CODE_MOD_Pos              8U
#define FLASH_OBR_RAM_CODE_MOD_Msk              (0x1U << FLASH_OBR_RAM_CODE_MOD_Pos)
#define FLASH_OBR_RAM_CODE_MOD                  FLASH_OBR_RAM_CODE_MOD_Msk
#define FLASH_OBR_RAM_CODE_MOD_C512_R200        (0U << FLASH_OBR_RAM_CODE_MOD_Pos)
#define FLASH_OBR_RAM_CODE_MOD_C576_R136        (1U << FLASH_OBR_RAM_CODE_MOD_Pos)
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
#define FSMC_BWTR1_BUSTURN_Pos                  16U
#define FSMC_BWTR1_BUSTURN_Msk                  (0xFU << FSMC_BWTR1_BUSTURN_Pos)
#define FSMC_BWTR1_BUSTURN                      FSMC_BWTR1_BUSTURN_Msk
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
/* I3C (v4x7) fields.                                                        */
/*===========================================================================*/

/* I3C_CTLR */
#define I3C_CTLR_DCNT_Pos                       0U
#define I3C_CTLR_DCNT_Msk                       (0xFFFFU << I3C_CTLR_DCNT_Pos)
#define I3C_CTLR_DCNT                           I3C_CTLR_DCNT_Msk
#define I3C_CTLR_RNW_Pos                        16U
#define I3C_CTLR_RNW_Msk                        (0x1U << I3C_CTLR_RNW_Pos)
#define I3C_CTLR_RNW                            I3C_CTLR_RNW_Msk
#define I3C_CTLR_ADD_Pos                        17U
#define I3C_CTLR_ADD_Msk                        (0x7FU << I3C_CTLR_ADD_Pos)
#define I3C_CTLR_ADD                            I3C_CTLR_ADD_Msk
#define I3C_CTLR_MTYPE_Pos                      27U
#define I3C_CTLR_MTYPE_Msk                      (0xFU << I3C_CTLR_MTYPE_Pos)
#define I3C_CTLR_MTYPE                          I3C_CTLR_MTYPE_Msk
#define I3C_CTLR_MEND_Pos                       31U
#define I3C_CTLR_MEND_Msk                       (0x1U << I3C_CTLR_MEND_Pos)
#define I3C_CTLR_MEND                           I3C_CTLR_MEND_Msk

/* I3C_CTLR_CCC */
#define I3C_CTLR_CCC_DCNT_Pos                   0U
#define I3C_CTLR_CCC_DCNT_Msk                   (0xFFFFU << I3C_CTLR_CCC_DCNT_Pos)
#define I3C_CTLR_CCC_DCNT                       I3C_CTLR_CCC_DCNT_Msk
#define I3C_CTLR_CCC_CCC_Pos                    16U
#define I3C_CTLR_CCC_CCC_Msk                    (0xFFU << I3C_CTLR_CCC_CCC_Pos)
#define I3C_CTLR_CCC_CCC                        I3C_CTLR_CCC_CCC_Msk
#define I3C_CTLR_CCC_MTYPE_Pos                  27U
#define I3C_CTLR_CCC_MTYPE_Msk                  (0xFU << I3C_CTLR_CCC_MTYPE_Pos)
#define I3C_CTLR_CCC_MTYPE                      I3C_CTLR_CCC_MTYPE_Msk
#define I3C_CTLR_CCC_MEND_Pos                   31U
#define I3C_CTLR_CCC_MEND_Msk                   (0x1U << I3C_CTLR_CCC_MEND_Pos)
#define I3C_CTLR_CCC_MEND                       I3C_CTLR_CCC_MEND_Msk

/* I3C_CFGR */
#define I3C_CFGR_EN_Pos                         0U
#define I3C_CFGR_EN_Msk                         (0x1U << I3C_CFGR_EN_Pos)
#define I3C_CFGR_EN                             I3C_CFGR_EN_Msk
#define I3C_CFGR_CRINIT_Pos                     1U
#define I3C_CFGR_CRINIT_Msk                     (0x1U << I3C_CFGR_CRINIT_Pos)
#define I3C_CFGR_CRINIT                         I3C_CFGR_CRINIT_Msk
#define I3C_CFGR_NOARBH_Pos                     2U
#define I3C_CFGR_NOARBH_Msk                     (0x1U << I3C_CFGR_NOARBH_Pos)
#define I3C_CFGR_NOARBH                         I3C_CFGR_NOARBH_Msk
#define I3C_CFGR_RSTPTRN_Pos                    3U
#define I3C_CFGR_RSTPTRN_Msk                    (0x1U << I3C_CFGR_RSTPTRN_Pos)
#define I3C_CFGR_RSTPTRN                        I3C_CFGR_RSTPTRN_Msk
#define I3C_CFGR_EXITPTRN_Pos                   4U
#define I3C_CFGR_EXITPTRN_Msk                   (0x1U << I3C_CFGR_EXITPTRN_Pos)
#define I3C_CFGR_EXITPTRN                       I3C_CFGR_EXITPTRN_Msk
#define I3C_CFGR_PULLUP_EN_Pos                  6U
#define I3C_CFGR_PULLUP_EN_Msk                  (0x1U << I3C_CFGR_PULLUP_EN_Pos)
#define I3C_CFGR_PULLUP_EN                      I3C_CFGR_PULLUP_EN_Msk
#define I3C_CFGR_HJACK_Pos                      7U
#define I3C_CFGR_HJACK_Msk                      (0x1U << I3C_CFGR_HJACK_Pos)
#define I3C_CFGR_HJACK                          I3C_CFGR_HJACK_Msk
#define I3C_CFGR_RXDMAEN_Pos                    8U
#define I3C_CFGR_RXDMAEN_Msk                    (0x1U << I3C_CFGR_RXDMAEN_Pos)
#define I3C_CFGR_RXDMAEN                        I3C_CFGR_RXDMAEN_Msk
#define I3C_CFGR_RXFLUSH_Pos                    9U
#define I3C_CFGR_RXFLUSH_Msk                    (0x1U << I3C_CFGR_RXFLUSH_Pos)
#define I3C_CFGR_RXFLUSH                        I3C_CFGR_RXFLUSH_Msk
#define I3C_CFGR_RXTHRES_Pos                    10U
#define I3C_CFGR_RXTHRES_Msk                    (0x1U << I3C_CFGR_RXTHRES_Pos)
#define I3C_CFGR_RXTHRES                        I3C_CFGR_RXTHRES_Msk
#define I3C_CFGR_TXDMAEN_Pos                    12U
#define I3C_CFGR_TXDMAEN_Msk                    (0x1U << I3C_CFGR_TXDMAEN_Pos)
#define I3C_CFGR_TXDMAEN                        I3C_CFGR_TXDMAEN_Msk
#define I3C_CFGR_TXFLUSH_Pos                    13U
#define I3C_CFGR_TXFLUSH_Msk                    (0x1U << I3C_CFGR_TXFLUSH_Pos)
#define I3C_CFGR_TXFLUSH                        I3C_CFGR_TXFLUSH_Msk
#define I3C_CFGR_TXTHRES_Pos                    14U
#define I3C_CFGR_TXTHRES_Msk                    (0x1U << I3C_CFGR_TXTHRES_Pos)
#define I3C_CFGR_TXTHRES                        I3C_CFGR_TXTHRES_Msk
#define I3C_CFGR_TMODE_Pos                      19U
#define I3C_CFGR_TMODE_Msk                      (0x1U << I3C_CFGR_TMODE_Pos)
#define I3C_CFGR_TMODE                          I3C_CFGR_TMODE_Msk
#define I3C_CFGR_CDMAEN_Pos                     20U
#define I3C_CFGR_CDMAEN_Msk                     (0x1U << I3C_CFGR_CDMAEN_Pos)
#define I3C_CFGR_CDMAEN                         I3C_CFGR_CDMAEN_Msk
#define I3C_CFGR_CFLUSH_Pos                     21U
#define I3C_CFGR_CFLUSH_Msk                     (0x1U << I3C_CFGR_CFLUSH_Pos)
#define I3C_CFGR_CFLUSH                         I3C_CFGR_CFLUSH_Msk
#define I3C_CFGR_TSFSET_Pos                     30U
#define I3C_CFGR_TSFSET_Msk                     (0x1U << I3C_CFGR_TSFSET_Pos)
#define I3C_CFGR_TSFSET                         I3C_CFGR_TSFSET_Msk

/* I3C_RDR */
#define I3C_RDR_RDB_Pos                         0U
#define I3C_RDR_RDB_Msk                         (0xFFU << I3C_RDR_RDB_Pos)
#define I3C_RDR_RDB                             I3C_RDR_RDB_Msk

/* I3C_TDR */
#define I3C_TDR_TDB_Pos                         0U
#define I3C_TDR_TDB_Msk                         (0xFFU << I3C_TDR_TDB_Pos)
#define I3C_TDR_TDB                             I3C_TDR_TDB_Msk

/* I3C_IBIDR */
#define I3C_IBIDR_IBIDB_Pos(n)                  (0U + ((n) * 8U))
#define I3C_IBIDR_IBIDB_Msk(n)                  (0xFFU << I3C_IBIDR_IBIDB_Pos(n))

/* I3C_RESET */
#define I3C_RESET_HST_SIE_RST_Pos               24U
#define I3C_RESET_HST_SIE_RST_Msk               (0x1U << I3C_RESET_HST_SIE_RST_Pos)
#define I3C_RESET_HST_SIE_RST                   I3C_RESET_HST_SIE_RST_Msk

/* I3C_STATR */
#define I3C_STATR_XDCNT_Pos                     0U
#define I3C_STATR_XDCNT_Msk                     (0xFFFFU << I3C_STATR_XDCNT_Pos)
#define I3C_STATR_XDCNT                         I3C_STATR_XDCNT_Msk
#define I3C_STATR_ABT_Pos                       17U
#define I3C_STATR_ABT_Msk                       (0x1U << I3C_STATR_ABT_Pos)
#define I3C_STATR_ABT                           I3C_STATR_ABT_Msk
#define I3C_STATR_DIR_Pos                       18U
#define I3C_STATR_DIR_Msk                       (0x1U << I3C_STATR_DIR_Pos)
#define I3C_STATR_DIR                           I3C_STATR_DIR_Msk
#define I3C_STATR_MID_Pos                       24U
#define I3C_STATR_MID_Msk                       (0xFFU << I3C_STATR_MID_Pos)
#define I3C_STATR_MID                           I3C_STATR_MID_Msk

/* I3C_STATER */
#define I3C_STATER_CODERR_Pos                   0U
#define I3C_STATER_CODERR_Msk                   (0xFU << I3C_STATER_CODERR_Pos)
#define I3C_STATER_CODERR                       I3C_STATER_CODERR_Msk
#define I3C_STATER_PERR_Pos                     4U
#define I3C_STATER_PERR_Msk                     (0x1U << I3C_STATER_PERR_Pos)
#define I3C_STATER_PERR                         I3C_STATER_PERR_Msk
#define I3C_STATER_DOVR_Pos                     6U
#define I3C_STATER_DOVR_Msk                     (0x1U << I3C_STATER_DOVR_Pos)
#define I3C_STATER_DOVR                         I3C_STATER_DOVR_Msk
#define I3C_STATER_COVR_Pos                     7U
#define I3C_STATER_COVR_Msk                     (0x1U << I3C_STATER_COVR_Pos)
#define I3C_STATER_COVR                         I3C_STATER_COVR_Msk
#define I3C_STATER_ANACK_Pos                    8U
#define I3C_STATER_ANACK_Msk                    (0x1U << I3C_STATER_ANACK_Pos)
#define I3C_STATER_ANACK                        I3C_STATER_ANACK_Msk
#define I3C_STATER_DNACK_Pos                    9U
#define I3C_STATER_DNACK_Msk                    (0x1U << I3C_STATER_DNACK_Pos)
#define I3C_STATER_DNACK                        I3C_STATER_DNACK_Msk
#define I3C_STATER_DERR_Pos                     10U
#define I3C_STATER_DERR_Msk                     (0x1U << I3C_STATER_DERR_Pos)
#define I3C_STATER_DERR                         I3C_STATER_DERR_Msk

/* I3C_RMR */
#define I3C_RMR_IBIRDCNT_Pos                    0U
#define I3C_RMR_IBIRDCNT_Msk                    (0x7U << I3C_RMR_IBIRDCNT_Pos)
#define I3C_RMR_IBIRDCNT                        I3C_RMR_IBIRDCNT_Msk
#define I3C_RMR_RCODE_Pos                       8U
#define I3C_RMR_RCODE_Msk                       (0xFFU << I3C_RMR_RCODE_Pos)
#define I3C_RMR_RCODE                           I3C_RMR_RCODE_Msk
#define I3C_RMR_RADD_Pos                        17U
#define I3C_RMR_RADD_Msk                        (0x7FU << I3C_RMR_RADD_Pos)
#define I3C_RMR_RADD                            I3C_RMR_RADD_Msk

/* I3C_EVR */
#define I3C_EVR_CFEF_Pos                        0U
#define I3C_EVR_CFEF_Msk                        (0x1U << I3C_EVR_CFEF_Pos)
#define I3C_EVR_CFEF                            I3C_EVR_CFEF_Msk
#define I3C_EVR_TXFEF_Pos                       1U
#define I3C_EVR_TXFEF_Msk                       (0x1U << I3C_EVR_TXFEF_Pos)
#define I3C_EVR_TXFEF                           I3C_EVR_TXFEF_Msk
#define I3C_EVR_CFNFF_Pos                       2U
#define I3C_EVR_CFNFF_Msk                       (0x1U << I3C_EVR_CFNFF_Pos)
#define I3C_EVR_CFNFF                           I3C_EVR_CFNFF_Msk
#define I3C_EVR_TXFNFF_Pos                      4U
#define I3C_EVR_TXFNFF_Msk                      (0x1U << I3C_EVR_TXFNFF_Pos)
#define I3C_EVR_TXFNFF                          I3C_EVR_TXFNFF_Msk
#define I3C_EVR_RXFNEF_Pos                      5U
#define I3C_EVR_RXFNEF_Msk                      (0x1U << I3C_EVR_RXFNEF_Pos)
#define I3C_EVR_RXFNEF                          I3C_EVR_RXFNEF_Msk
#define I3C_EVR_TXLASTF_Pos                     6U
#define I3C_EVR_TXLASTF_Msk                     (0x1U << I3C_EVR_TXLASTF_Pos)
#define I3C_EVR_TXLASTF                         I3C_EVR_TXLASTF_Msk
#define I3C_EVR_RXLASTF_Pos                     7U
#define I3C_EVR_RXLASTF_Msk                     (0x1U << I3C_EVR_RXLASTF_Pos)
#define I3C_EVR_RXLASTF                         I3C_EVR_RXLASTF_Msk
#define I3C_EVR_FCF_Pos                         9U
#define I3C_EVR_FCF_Msk                         (0x1U << I3C_EVR_FCF_Pos)
#define I3C_EVR_FCF                             I3C_EVR_FCF_Msk
#define I3C_EVR_RXTGTENDF_Pos                   10U
#define I3C_EVR_RXTGTENDF_Msk                   (0x1U << I3C_EVR_RXTGTENDF_Pos)
#define I3C_EVR_RXTGTENDF                       I3C_EVR_RXTGTENDF_Msk
#define I3C_EVR_ERRF_Pos                        11U
#define I3C_EVR_ERRF_Msk                        (0x1U << I3C_EVR_ERRF_Pos)
#define I3C_EVR_ERRF                            I3C_EVR_ERRF_Msk
#define I3C_EVR_IBIF_Pos                        15U
#define I3C_EVR_IBIF_Msk                        (0x1U << I3C_EVR_IBIF_Pos)
#define I3C_EVR_IBIF                            I3C_EVR_IBIF_Msk
#define I3C_EVR_HJF_Pos                         19U
#define I3C_EVR_HJF_Msk                         (0x1U << I3C_EVR_HJF_Pos)
#define I3C_EVR_HJF                             I3C_EVR_HJF_Msk

/* I3C_INTENR */
#define I3C_INTENR_CFNFIE_Pos                   2U
#define I3C_INTENR_CFNFIE_Msk                   (0x1U << I3C_INTENR_CFNFIE_Pos)
#define I3C_INTENR_CFNFIE                       I3C_INTENR_CFNFIE_Msk
#define I3C_INTENR_SFNEIE_Pos                   3U
#define I3C_INTENR_SFNEIE_Msk                   (0x1U << I3C_INTENR_SFNEIE_Pos)
#define I3C_INTENR_SFNEIE                       I3C_INTENR_SFNEIE_Msk
#define I3C_INTENR_TXFNFIE_Pos                  4U
#define I3C_INTENR_TXFNFIE_Msk                  (0x1U << I3C_INTENR_TXFNFIE_Pos)
#define I3C_INTENR_TXFNFIE                      I3C_INTENR_TXFNFIE_Msk
#define I3C_INTENR_RXFNEIE_Pos                  5U
#define I3C_INTENR_RXFNEIE_Msk                  (0x1U << I3C_INTENR_RXFNEIE_Pos)
#define I3C_INTENR_RXFNEIE                      I3C_INTENR_RXFNEIE_Msk
#define I3C_INTENR_FCIE_Pos                     9U
#define I3C_INTENR_FCIE_Msk                     (0x1U << I3C_INTENR_FCIE_Pos)
#define I3C_INTENR_FCIE                         I3C_INTENR_FCIE_Msk
#define I3C_INTENR_RXTGTENDIE_Pos               10U
#define I3C_INTENR_RXTGTENDIE_Msk               (0x1U << I3C_INTENR_RXTGTENDIE_Pos)
#define I3C_INTENR_RXTGTENDIE                   I3C_INTENR_RXTGTENDIE_Msk
#define I3C_INTENR_ERRIE_Pos                    11U
#define I3C_INTENR_ERRIE_Msk                    (0x1U << I3C_INTENR_ERRIE_Pos)
#define I3C_INTENR_ERRIE                        I3C_INTENR_ERRIE_Msk
#define I3C_INTENR_IBIIE_Pos                    15U
#define I3C_INTENR_IBIIE_Msk                    (0x1U << I3C_INTENR_IBIIE_Pos)
#define I3C_INTENR_IBIIE                        I3C_INTENR_IBIIE_Msk
#define I3C_INTENR_IBIENDIE_Pos                 16U
#define I3C_INTENR_IBIENDIE_Msk                 (0x1U << I3C_INTENR_IBIENDIE_Pos)
#define I3C_INTENR_IBIENDIE                     I3C_INTENR_IBIENDIE_Msk
#define I3C_INTENR_CRIE_Pos                     17U
#define I3C_INTENR_CRIE_Msk                     (0x1U << I3C_INTENR_CRIE_Pos)
#define I3C_INTENR_CRIE                         I3C_INTENR_CRIE_Msk
#define I3C_INTENR_CRUPDIE_Pos                  18U
#define I3C_INTENR_CRUPDIE_Msk                  (0x1U << I3C_INTENR_CRUPDIE_Pos)
#define I3C_INTENR_CRUPDIE                      I3C_INTENR_CRUPDIE_Msk
#define I3C_INTENR_HJIE_Pos                     19U
#define I3C_INTENR_HJIE_Msk                     (0x1U << I3C_INTENR_HJIE_Pos)
#define I3C_INTENR_HJIE                         I3C_INTENR_HJIE_Msk

/* I3C_CEVR */
#define I3C_CEVR_CFCF_Pos                       9U
#define I3C_CEVR_CFCF_Msk                       (0x1U << I3C_CEVR_CFCF_Pos)
#define I3C_CEVR_CFCF                           I3C_CEVR_CFCF_Msk
#define I3C_CEVR_CRXTGTENDF_Pos                 10U
#define I3C_CEVR_CRXTGTENDF_Msk                 (0x1U << I3C_CEVR_CRXTGTENDF_Pos)
#define I3C_CEVR_CRXTGTENDF                     I3C_CEVR_CRXTGTENDF_Msk
#define I3C_CEVR_CERRF_Pos                      11U
#define I3C_CEVR_CERRF_Msk                      (0x1U << I3C_CEVR_CERRF_Pos)
#define I3C_CEVR_CERRF                          I3C_CEVR_CERRF_Msk
#define I3C_CEVR_CIBIF_Pos                      15U
#define I3C_CEVR_CIBIF_Msk                      (0x1U << I3C_CEVR_CIBIF_Pos)
#define I3C_CEVR_CIBIF                          I3C_CEVR_CIBIF_Msk
#define I3C_CEVR_CHJF_Pos                       19U
#define I3C_CEVR_CHJF_Msk                       (0x1U << I3C_CEVR_CHJF_Pos)
#define I3C_CEVR_CHJF                           I3C_CEVR_CHJF_Msk

/* I3C_OWNDEVR */
#define I3C_OWNDEVR_DAVAL_Pos                   0U
#define I3C_OWNDEVR_DAVAL_Msk                   (0x1U << I3C_OWNDEVR_DAVAL_Pos)
#define I3C_OWNDEVR_DAVAL                       I3C_OWNDEVR_DAVAL_Msk
#define I3C_OWNDEVR_DA_Pos                      1U
#define I3C_OWNDEVR_DA_Msk                      (0x7FU << I3C_OWNDEVR_DA_Pos)
#define I3C_OWNDEVR_DA                          I3C_OWNDEVR_DA_Msk

/* I3C_DEVR */
#define I3C_DEVR_DA_Pos                         1U
#define I3C_DEVR_DA_Msk                         (0x7FU << I3C_DEVR_DA_Pos)
#define I3C_DEVR_DA                             I3C_DEVR_DA_Msk
#define I3C_DEVR_IBIACK_Pos                     16U
#define I3C_DEVR_IBIACK_Msk                     (0x1U << I3C_DEVR_IBIACK_Pos)
#define I3C_DEVR_IBIACK                         I3C_DEVR_IBIACK_Msk
#define I3C_DEVR_IBIDEN_Pos                     18U
#define I3C_DEVR_IBIDEN_Msk                     (0x1U << I3C_DEVR_IBIDEN_Pos)
#define I3C_DEVR_IBIDEN                         I3C_DEVR_IBIDEN_Msk
#define I3C_DEVR_SUSP_Pos                       19U
#define I3C_DEVR_SUSP_Msk                       (0x1U << I3C_DEVR_SUSP_Pos)
#define I3C_DEVR_SUSP                           I3C_DEVR_SUSP_Msk
#define I3C_DEVR_DIS_Pos                        31U
#define I3C_DEVR_DIS_Msk                        (0x1U << I3C_DEVR_DIS_Pos)
#define I3C_DEVR_DIS                            I3C_DEVR_DIS_Msk

/* I3C_DEVRX */
#define I3C_DEVRX_DA_Pos                        1U
#define I3C_DEVRX_DA_Msk                        (0x7FU << I3C_DEVRX_DA_Pos)
#define I3C_DEVRX_DA                            I3C_DEVRX_DA_Msk
#define I3C_DEVRX_IBIACK_Pos                    16U
#define I3C_DEVRX_IBIACK_Msk                    (0x1U << I3C_DEVRX_IBIACK_Pos)
#define I3C_DEVRX_IBIACK                        I3C_DEVRX_IBIACK_Msk
#define I3C_DEVRX_CRACK_Pos                     17U
#define I3C_DEVRX_CRACK_Msk                     (0x1U << I3C_DEVRX_CRACK_Pos)
#define I3C_DEVRX_CRACK                         I3C_DEVRX_CRACK_Msk
#define I3C_DEVRX_IBIDEN_Pos                    18U
#define I3C_DEVRX_IBIDEN_Msk                    (0x1U << I3C_DEVRX_IBIDEN_Pos)
#define I3C_DEVRX_IBIDEN                        I3C_DEVRX_IBIDEN_Msk
#define I3C_DEVRX_SUSP_Pos                      19U
#define I3C_DEVRX_SUSP_Msk                      (0x1U << I3C_DEVRX_SUSP_Pos)
#define I3C_DEVRX_SUSP                          I3C_DEVRX_SUSP_Msk
#define I3C_DEVRX_DIS_Pos                       31U
#define I3C_DEVRX_DIS_Msk                       (0x1U << I3C_DEVRX_DIS_Pos)
#define I3C_DEVRX_DIS                           I3C_DEVRX_DIS_Msk

/* I3C_TIMINGR0 */
#define I3C_TIMINGR0_SCLL_PP_Pos                0U
#define I3C_TIMINGR0_SCLL_PP_Msk                (0xFFU << I3C_TIMINGR0_SCLL_PP_Pos)
#define I3C_TIMINGR0_SCLL_PP                    I3C_TIMINGR0_SCLL_PP_Msk
#define I3C_TIMINGR0_SCLH_I3C_Pos               8U
#define I3C_TIMINGR0_SCLH_I3C_Msk               (0xFFU << I3C_TIMINGR0_SCLH_I3C_Pos)
#define I3C_TIMINGR0_SCLH_I3C                   I3C_TIMINGR0_SCLH_I3C_Msk
#define I3C_TIMINGR0_SCLL_OD_Pos                16U
#define I3C_TIMINGR0_SCLL_OD_Msk                (0xFFU << I3C_TIMINGR0_SCLL_OD_Pos)
#define I3C_TIMINGR0_SCLL_OD                    I3C_TIMINGR0_SCLL_OD_Msk
#define I3C_TIMINGR0_SCLH_I2C_Pos               24U
#define I3C_TIMINGR0_SCLH_I2C_Msk               (0xFFU << I3C_TIMINGR0_SCLH_I2C_Pos)
#define I3C_TIMINGR0_SCLH_I2C                   I3C_TIMINGR0_SCLH_I2C_Msk

/* I3C_TIMINGR1 */
#define I3C_TIMINGR1_AVAL_Pos                   0U
#define I3C_TIMINGR1_AVAL_Msk                   (0xFFU << I3C_TIMINGR1_AVAL_Pos)
#define I3C_TIMINGR1_AVAL                       I3C_TIMINGR1_AVAL_Msk
#define I3C_TIMINGR1_ASNCR_Pos                  8U
#define I3C_TIMINGR1_ASNCR_Msk                  (0x3U << I3C_TIMINGR1_ASNCR_Pos)
#define I3C_TIMINGR1_ASNCR                      I3C_TIMINGR1_ASNCR_Msk
#define I3C_TIMINGR1_FREE_Pos                   16U
#define I3C_TIMINGR1_FREE_Msk                   (0x7FU << I3C_TIMINGR1_FREE_Pos)
#define I3C_TIMINGR1_FREE                       I3C_TIMINGR1_FREE_Msk
#define I3C_TIMINGR1_SDA_HD_Pos                 28U
#define I3C_TIMINGR1_SDA_HD_Msk                 (0x1U << I3C_TIMINGR1_SDA_HD_Pos)
#define I3C_TIMINGR1_SDA_HD                     I3C_TIMINGR1_SDA_HD_Msk

/* I3C_TIMINGR2 */
#define I3C_TIMINGR2_STALLT_Pos                 0U
#define I3C_TIMINGR2_STALLT_Msk                 (0x1U << I3C_TIMINGR2_STALLT_Pos)
#define I3C_TIMINGR2_STALLT                     I3C_TIMINGR2_STALLT_Msk
#define I3C_TIMINGR2_STALLD_Pos                 1U
#define I3C_TIMINGR2_STALLD_Msk                 (0x1U << I3C_TIMINGR2_STALLD_Pos)
#define I3C_TIMINGR2_STALLD                     I3C_TIMINGR2_STALLD_Msk
#define I3C_TIMINGR2_STALLC_Pos                 2U
#define I3C_TIMINGR2_STALLC_Msk                 (0x1U << I3C_TIMINGR2_STALLC_Pos)
#define I3C_TIMINGR2_STALLC                     I3C_TIMINGR2_STALLC_Msk
#define I3C_TIMINGR2_STALLA_Pos                 3U
#define I3C_TIMINGR2_STALLA_Msk                 (0x1U << I3C_TIMINGR2_STALLA_Pos)
#define I3C_TIMINGR2_STALLA                     I3C_TIMINGR2_STALLA_Msk
#define I3C_TIMINGR2_STALL_Pos                  8U
#define I3C_TIMINGR2_STALL_Msk                  (0xFFU << I3C_TIMINGR2_STALL_Pos)
#define I3C_TIMINGR2_STALL                      I3C_TIMINGR2_STALL_Msk

/* I3C_GETMDSR */
#define I3C_GETMDSR_TSCO_Pos                    24U
#define I3C_GETMDSR_TSCO_Msk                    (0x1U << I3C_GETMDSR_TSCO_Pos)
#define I3C_GETMDSR_TSCO                        I3C_GETMDSR_TSCO_Msk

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
/* LTDC (v4x7) fields.                                                       */
/*===========================================================================*/

/* LTDC_SSCR */
#define LTDC_SSCR_VSH_Pos                       0U
#define LTDC_SSCR_VSH_Msk                       (0x7FFU << LTDC_SSCR_VSH_Pos)
#define LTDC_SSCR_VSH                           LTDC_SSCR_VSH_Msk
#define LTDC_SSCR_HSW_Pos                       16U
#define LTDC_SSCR_HSW_Msk                       (0xFFFU << LTDC_SSCR_HSW_Pos)
#define LTDC_SSCR_HSW                           LTDC_SSCR_HSW_Msk

/* LTDC_BPCR */
#define LTDC_BPCR_AVBP_Pos                      0U
#define LTDC_BPCR_AVBP_Msk                      (0x7FFU << LTDC_BPCR_AVBP_Pos)
#define LTDC_BPCR_AVBP                          LTDC_BPCR_AVBP_Msk
#define LTDC_BPCR_AHBP_Pos                      16U
#define LTDC_BPCR_AHBP_Msk                      (0xFFFU << LTDC_BPCR_AHBP_Pos)
#define LTDC_BPCR_AHBP                          LTDC_BPCR_AHBP_Msk

/* LTDC_AWCR */
#define LTDC_AWCR_AAH_Pos                       0U
#define LTDC_AWCR_AAH_Msk                       (0x7FFU << LTDC_AWCR_AAH_Pos)
#define LTDC_AWCR_AAH                           LTDC_AWCR_AAH_Msk
#define LTDC_AWCR_AAW_Pos                       16U
#define LTDC_AWCR_AAW_Msk                       (0xFFFU << LTDC_AWCR_AAW_Pos)
#define LTDC_AWCR_AAW                           LTDC_AWCR_AAW_Msk

/* LTDC_TWCR */
#define LTDC_TWCR_TOTALH_Pos                    0U
#define LTDC_TWCR_TOTALH_Msk                    (0x7FFU << LTDC_TWCR_TOTALH_Pos)
#define LTDC_TWCR_TOTALH                        LTDC_TWCR_TOTALH_Msk
#define LTDC_TWCR_TOTALW_Pos                    16U
#define LTDC_TWCR_TOTALW_Msk                    (0xFFFU << LTDC_TWCR_TOTALW_Pos)
#define LTDC_TWCR_TOTALW                        LTDC_TWCR_TOTALW_Msk

/* LTDC_GCR */
#define LTDC_GCR_LTDCEN_Pos                     0U
#define LTDC_GCR_LTDCEN_Msk                     (0x1U << LTDC_GCR_LTDCEN_Pos)
#define LTDC_GCR_LTDCEN                         LTDC_GCR_LTDCEN_Msk
#define LTDC_GCR_PCPOL_Pos                      28U
#define LTDC_GCR_PCPOL_Msk                      (0x1U << LTDC_GCR_PCPOL_Pos)
#define LTDC_GCR_PCPOL                          LTDC_GCR_PCPOL_Msk
#define LTDC_GCR_DEPOL_Pos                      29U
#define LTDC_GCR_DEPOL_Msk                      (0x1U << LTDC_GCR_DEPOL_Pos)
#define LTDC_GCR_DEPOL                          LTDC_GCR_DEPOL_Msk
#define LTDC_GCR_VSPOL_Pos                      30U
#define LTDC_GCR_VSPOL_Msk                      (0x1U << LTDC_GCR_VSPOL_Pos)
#define LTDC_GCR_VSPOL                          LTDC_GCR_VSPOL_Msk
#define LTDC_GCR_HSPOL_Pos                      31U
#define LTDC_GCR_HSPOL_Msk                      (0x1U << LTDC_GCR_HSPOL_Pos)
#define LTDC_GCR_HSPOL                          LTDC_GCR_HSPOL_Msk

/* LTDC_SRCR */
#define LTDC_SRCR_IMR_Pos                       0U
#define LTDC_SRCR_IMR_Msk                       (0x1U << LTDC_SRCR_IMR_Pos)
#define LTDC_SRCR_IMR                           LTDC_SRCR_IMR_Msk
#define LTDC_SRCR_VBR_Pos                       1U
#define LTDC_SRCR_VBR_Msk                       (0x1U << LTDC_SRCR_VBR_Pos)
#define LTDC_SRCR_VBR                           LTDC_SRCR_VBR_Msk

/* LTDC_BCCR */
#define LTDC_BCCR_BCBLUE_Pos                    0U
#define LTDC_BCCR_BCBLUE_Msk                    (0xFFU << LTDC_BCCR_BCBLUE_Pos)
#define LTDC_BCCR_BCBLUE                        LTDC_BCCR_BCBLUE_Msk
#define LTDC_BCCR_BCGREEN_Pos                   8U
#define LTDC_BCCR_BCGREEN_Msk                   (0xFFU << LTDC_BCCR_BCGREEN_Pos)
#define LTDC_BCCR_BCGREEN                       LTDC_BCCR_BCGREEN_Msk
#define LTDC_BCCR_BCRED_Pos                     16U
#define LTDC_BCCR_BCRED_Msk                     (0xFFU << LTDC_BCCR_BCRED_Pos)
#define LTDC_BCCR_BCRED                         LTDC_BCCR_BCRED_Msk

/* LTDC_IER */
#define LTDC_IER_LIE_Pos                        0U
#define LTDC_IER_LIE_Msk                        (0x1U << LTDC_IER_LIE_Pos)
#define LTDC_IER_LIE                            LTDC_IER_LIE_Msk
#define LTDC_IER_FUIE_Pos                       1U
#define LTDC_IER_FUIE_Msk                       (0x1U << LTDC_IER_FUIE_Pos)
#define LTDC_IER_FUIE                           LTDC_IER_FUIE_Msk
#define LTDC_IER_DMA_DISABLE_Pos                2U
#define LTDC_IER_DMA_DISABLE_Msk                (0x1U << LTDC_IER_DMA_DISABLE_Pos)
#define LTDC_IER_DMA_DISABLE                    LTDC_IER_DMA_DISABLE_Msk
#define LTDC_IER_RRIE_Pos                       3U
#define LTDC_IER_RRIE_Msk                       (0x1U << LTDC_IER_RRIE_Pos)
#define LTDC_IER_RRIE                           LTDC_IER_RRIE_Msk

/* LTDC_ISR */
#define LTDC_ISR_LIF_Pos                        0U
#define LTDC_ISR_LIF_Msk                        (0x1U << LTDC_ISR_LIF_Pos)
#define LTDC_ISR_LIF                            LTDC_ISR_LIF_Msk
#define LTDC_ISR_FUIF_Pos                       1U
#define LTDC_ISR_FUIF_Msk                       (0x1U << LTDC_ISR_FUIF_Pos)
#define LTDC_ISR_FUIF                           LTDC_ISR_FUIF_Msk
#define LTDC_ISR_RRIF_Pos                       3U
#define LTDC_ISR_RRIF_Msk                       (0x1U << LTDC_ISR_RRIF_Pos)
#define LTDC_ISR_RRIF                           LTDC_ISR_RRIF_Msk

/* LTDC_ICR */
#define LTDC_ICR_CLIF_Pos                       0U
#define LTDC_ICR_CLIF_Msk                       (0x1U << LTDC_ICR_CLIF_Pos)
#define LTDC_ICR_CLIF                           LTDC_ICR_CLIF_Msk
#define LTDC_ICR_CFUIF_Pos                      1U
#define LTDC_ICR_CFUIF_Msk                      (0x1U << LTDC_ICR_CFUIF_Pos)
#define LTDC_ICR_CFUIF                          LTDC_ICR_CFUIF_Msk
#define LTDC_ICR_CRRIF_Pos                      3U
#define LTDC_ICR_CRRIF_Msk                      (0x1U << LTDC_ICR_CRRIF_Pos)
#define LTDC_ICR_CRRIF                          LTDC_ICR_CRRIF_Msk

/* LTDC_LIPCR */
#define LTDC_LIPCR_LIPOS_Pos                    0U
#define LTDC_LIPCR_LIPOS_Msk                    (0x7FFU << LTDC_LIPCR_LIPOS_Pos)
#define LTDC_LIPCR_LIPOS                        LTDC_LIPCR_LIPOS_Msk

/* LTDC_CPSR */
#define LTDC_CPSR_CYPOS_Pos                     0U
#define LTDC_CPSR_CYPOS_Msk                     (0xFFFFU << LTDC_CPSR_CYPOS_Pos)
#define LTDC_CPSR_CYPOS                         LTDC_CPSR_CYPOS_Msk
#define LTDC_CPSR_CXPOS_Pos                     16U
#define LTDC_CPSR_CXPOS_Msk                     (0xFFFFU << LTDC_CPSR_CXPOS_Pos)
#define LTDC_CPSR_CXPOS                         LTDC_CPSR_CXPOS_Msk

/* LTDC_CDSR */
#define LTDC_CDSR_VDES_Pos                      0U
#define LTDC_CDSR_VDES_Msk                      (0x1U << LTDC_CDSR_VDES_Pos)
#define LTDC_CDSR_VDES                          LTDC_CDSR_VDES_Msk
#define LTDC_CDSR_HDES_Pos                      1U
#define LTDC_CDSR_HDES_Msk                      (0x1U << LTDC_CDSR_HDES_Pos)
#define LTDC_CDSR_HDES                          LTDC_CDSR_HDES_Msk
#define LTDC_CDSR_VSYNCS_Pos                    2U
#define LTDC_CDSR_VSYNCS_Msk                    (0x1U << LTDC_CDSR_VSYNCS_Pos)
#define LTDC_CDSR_VSYNCS                        LTDC_CDSR_VSYNCS_Msk
#define LTDC_CDSR_HSYNCS_Pos                    3U
#define LTDC_CDSR_HSYNCS_Msk                    (0x1U << LTDC_CDSR_HSYNCS_Pos)
#define LTDC_CDSR_HSYNCS                        LTDC_CDSR_HSYNCS_Msk

/* LTDC_L1CR */
#define LTDC_L1CR_LEN_Pos                       0U
#define LTDC_L1CR_LEN_Msk                       (0x1U << LTDC_L1CR_LEN_Pos)
#define LTDC_L1CR_LEN                           LTDC_L1CR_LEN_Msk
#define LTDC_L1CR_COLKEN_Pos                    1U
#define LTDC_L1CR_COLKEN_Msk                    (0x1U << LTDC_L1CR_COLKEN_Pos)
#define LTDC_L1CR_COLKEN                        LTDC_L1CR_COLKEN_Msk
#define LTDC_L1CR_CLUTEN_Pos                    4U
#define LTDC_L1CR_CLUTEN_Msk                    (0x1U << LTDC_L1CR_CLUTEN_Pos)
#define LTDC_L1CR_CLUTEN                        LTDC_L1CR_CLUTEN_Msk

/* LTDC_LWHPCR */
#define LTDC_LWHPCR_WHSTPOS_Pos                 0U
#define LTDC_LWHPCR_WHSTPOS_Msk                 (0xFFFU << LTDC_LWHPCR_WHSTPOS_Pos)
#define LTDC_LWHPCR_WHSTPOS                     LTDC_LWHPCR_WHSTPOS_Msk
#define LTDC_LWHPCR_WHSPPOS_Pos                 16U
#define LTDC_LWHPCR_WHSPPOS_Msk                 (0xFFFU << LTDC_LWHPCR_WHSPPOS_Pos)
#define LTDC_LWHPCR_WHSPPOS                     LTDC_LWHPCR_WHSPPOS_Msk

/* LTDC_LWVPCR */
#define LTDC_LWVPCR_WVSTPOS_Pos                 0U
#define LTDC_LWVPCR_WVSTPOS_Msk                 (0x7FFU << LTDC_LWVPCR_WVSTPOS_Pos)
#define LTDC_LWVPCR_WVSTPOS                     LTDC_LWVPCR_WVSTPOS_Msk
#define LTDC_LWVPCR_WVSPPOS_Pos                 16U
#define LTDC_LWVPCR_WVSPPOS_Msk                 (0x7FFU << LTDC_LWVPCR_WVSPPOS_Pos)
#define LTDC_LWVPCR_WVSPPOS                     LTDC_LWVPCR_WVSPPOS_Msk

/* LTDC_LCKCR */
#define LTDC_LCKCR_CKBLUE_Pos                   0U
#define LTDC_LCKCR_CKBLUE_Msk                   (0xFFU << LTDC_LCKCR_CKBLUE_Pos)
#define LTDC_LCKCR_CKBLUE                       LTDC_LCKCR_CKBLUE_Msk
#define LTDC_LCKCR_CKGREEN_Pos                  8U
#define LTDC_LCKCR_CKGREEN_Msk                  (0xFFU << LTDC_LCKCR_CKGREEN_Pos)
#define LTDC_LCKCR_CKGREEN                      LTDC_LCKCR_CKGREEN_Msk
#define LTDC_LCKCR_CKRED_Pos                    16U
#define LTDC_LCKCR_CKRED_Msk                    (0xFFU << LTDC_LCKCR_CKRED_Pos)
#define LTDC_LCKCR_CKRED                        LTDC_LCKCR_CKRED_Msk

/* LTDC_LPFCR */
#define LTDC_LPFCR_PF_Pos                       0U
#define LTDC_LPFCR_PF_Msk                       (0x7U << LTDC_LPFCR_PF_Pos)
#define LTDC_LPFCR_PF                           LTDC_LPFCR_PF_Msk

/* LTDC_LDCCR */
#define LTDC_LDCCR_DCBLUE_Pos                   0U
#define LTDC_LDCCR_DCBLUE_Msk                   (0xFFU << LTDC_LDCCR_DCBLUE_Pos)
#define LTDC_LDCCR_DCBLUE                       LTDC_LDCCR_DCBLUE_Msk
#define LTDC_LDCCR_DCGREEN_Pos                  8U
#define LTDC_LDCCR_DCGREEN_Msk                  (0xFFU << LTDC_LDCCR_DCGREEN_Pos)
#define LTDC_LDCCR_DCGREEN                      LTDC_LDCCR_DCGREEN_Msk
#define LTDC_LDCCR_DCRED_Pos                    16U
#define LTDC_LDCCR_DCRED_Msk                    (0xFFU << LTDC_LDCCR_DCRED_Pos)
#define LTDC_LDCCR_DCRED                        LTDC_LDCCR_DCRED_Msk

/* LTDC_LCFBAR */
#define LTDC_LCFBAR_CFBADD_Pos                  0U
#define LTDC_LCFBAR_CFBADD_Msk                  (0xFFFFFFFFU << LTDC_LCFBAR_CFBADD_Pos)
#define LTDC_LCFBAR_CFBADD                      LTDC_LCFBAR_CFBADD_Msk

/* LTDC_LCFBLR */
#define LTDC_LCFBLR_CFBLL_Pos                   0U
#define LTDC_LCFBLR_CFBLL_Msk                   (0x1FFFU << LTDC_LCFBLR_CFBLL_Pos)
#define LTDC_LCFBLR_CFBLL                       LTDC_LCFBLR_CFBLL_Msk
#define LTDC_LCFBLR_CFBP_Pos                    16U
#define LTDC_LCFBLR_CFBP_Msk                    (0x1FFFU << LTDC_LCFBLR_CFBP_Pos)
#define LTDC_LCFBLR_CFBP                        LTDC_LCFBLR_CFBP_Msk

/* LTDC_LCFBLNR */
#define LTDC_LCFBLNR_CFBLNBR_Pos                0U
#define LTDC_LCFBLNR_CFBLNBR_Msk                (0x7FFU << LTDC_LCFBLNR_CFBLNBR_Pos)
#define LTDC_LCFBLNR_CFBLNBR                    LTDC_LCFBLNR_CFBLNBR_Msk

/* LTDC_LCLUTWR */
#define LTDC_LCLUTWR_BLUE_Pos                   0U
#define LTDC_LCLUTWR_BLUE_Msk                   (0xFFU << LTDC_LCLUTWR_BLUE_Pos)
#define LTDC_LCLUTWR_BLUE                       LTDC_LCLUTWR_BLUE_Msk
#define LTDC_LCLUTWR_GREEN_Pos                  8U
#define LTDC_LCLUTWR_GREEN_Msk                  (0xFFU << LTDC_LCLUTWR_GREEN_Pos)
#define LTDC_LCLUTWR_GREEN                      LTDC_LCLUTWR_GREEN_Msk
#define LTDC_LCLUTWR_RED_Pos                    16U
#define LTDC_LCLUTWR_RED_Msk                    (0xFFU << LTDC_LCLUTWR_RED_Pos)
#define LTDC_LCLUTWR_RED                        LTDC_LCLUTWR_RED_Msk
#define LTDC_LCLUTWR_CLUTADD_Pos                24U
#define LTDC_LCLUTWR_CLUTADD_Msk                (0xFFU << LTDC_LCLUTWR_CLUTADD_Pos)
#define LTDC_LCLUTWR_CLUTADD                    LTDC_LCLUTWR_CLUTADD_Msk

/*===========================================================================*/
/* PWR (v4x7) fields.                                                        */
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
#define PWR_CTLR_PLS_Msk                        (0x3U << PWR_CTLR_PLS_Pos)
#define PWR_CTLR_PLS                            PWR_CTLR_PLS_Msk
#define PWR_CTLR_DBP_Pos                        8U
#define PWR_CTLR_DBP_Msk                        (0x1U << PWR_CTLR_DBP_Pos)
#define PWR_CTLR_DBP                            PWR_CTLR_DBP_Msk
#define PWR_CTLR_LDO18_EN_Pos                   9U
#define PWR_CTLR_LDO18_EN_Msk                   (0x1U << PWR_CTLR_LDO18_EN_Pos)
#define PWR_CTLR_LDO18_EN                       PWR_CTLR_LDO18_EN_Msk
#define PWR_CTLR_R32KSTY_Pos                    16U
#define PWR_CTLR_R32KSTY_Msk                    (0x1U << PWR_CTLR_R32KSTY_Pos)
#define PWR_CTLR_R32KSTY                        PWR_CTLR_R32KSTY_Msk
#define PWR_CTLR_R32KVBAT_Pos                   18U
#define PWR_CTLR_R32KVBAT_Msk                   (0x1U << PWR_CTLR_R32KVBAT_Pos)
#define PWR_CTLR_R32KVBAT                       PWR_CTLR_R32KVBAT_Msk
#define PWR_CTLR_RAMLV_Pos                      20U
#define PWR_CTLR_RAMLV_Msk                      (0x1U << PWR_CTLR_RAMLV_Pos)
#define PWR_CTLR_RAMLV                          PWR_CTLR_RAMLV_Msk
#define PWR_CTLR_LDO_VDDK_Pos                   24U
#define PWR_CTLR_LDO_VDDK_Msk                   (0x7U << PWR_CTLR_LDO_VDDK_Pos)
#define PWR_CTLR_LDO_VDDK                       PWR_CTLR_LDO_VDDK_Msk
#define PWR_CTLR_LDO_VDD12A_Pos                 27U
#define PWR_CTLR_LDO_VDD12A_Msk                 (0x7U << PWR_CTLR_LDO_VDD12A_Pos)
#define PWR_CTLR_LDO_VDD12A                     PWR_CTLR_LDO_VDD12A_Msk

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
/* RCC (v4x7) fields.                                                        */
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
#define RCC_CTLR_USBHS_PLLON_Pos                20U
#define RCC_CTLR_USBHS_PLLON_Msk                (0x1U << RCC_CTLR_USBHS_PLLON_Pos)
#define RCC_CTLR_USBHS_PLLON                    RCC_CTLR_USBHS_PLLON_Msk
#define RCC_CTLR_USBHS_PLLRDY_Pos               21U
#define RCC_CTLR_USBHS_PLLRDY_Msk               (0x1U << RCC_CTLR_USBHS_PLLRDY_Pos)
#define RCC_CTLR_USBHS_PLLRDY                   RCC_CTLR_USBHS_PLLRDY_Msk
#define RCC_CTLR_ETH_PLLON_Pos                  22U
#define RCC_CTLR_ETH_PLLON_Msk                  (0x1U << RCC_CTLR_ETH_PLLON_Pos)
#define RCC_CTLR_ETH_PLLON                      RCC_CTLR_ETH_PLLON_Msk
#define RCC_CTLR_ETH_PLLRDY_Pos                 23U
#define RCC_CTLR_ETH_PLLRDY_Msk                 (0x1U << RCC_CTLR_ETH_PLLRDY_Pos)
#define RCC_CTLR_ETH_PLLRDY                     RCC_CTLR_ETH_PLLRDY_Msk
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
#define RCC_CFGR0_SWS_Pos                       2U
#define RCC_CFGR0_SWS_Msk                       (0x3U << RCC_CFGR0_SWS_Pos)
#define RCC_CFGR0_SWS                           RCC_CFGR0_SWS_Msk
#define RCC_CFGR0_HPRE_Pos                      4U
#define RCC_CFGR0_HPRE_Msk                      (0xFU << RCC_CFGR0_HPRE_Pos)
#define RCC_CFGR0_HPRE                          RCC_CFGR0_HPRE_Msk
#define RCC_CFGR0_PPRE1_Pos                     8U
#define RCC_CFGR0_PPRE1_Msk                     (0x7U << RCC_CFGR0_PPRE1_Pos)
#define RCC_CFGR0_PPRE1                         RCC_CFGR0_PPRE1_Msk
#define RCC_CFGR0_PPRE2_Pos                     11U
#define RCC_CFGR0_PPRE2_Msk                     (0x7U << RCC_CFGR0_PPRE2_Pos)
#define RCC_CFGR0_PPRE2                         RCC_CFGR0_PPRE2_Msk
#define RCC_CFGR0_ADCPRE_Pos                    14U
#define RCC_CFGR0_ADCPRE_Msk                    (0x3U << RCC_CFGR0_ADCPRE_Pos)
#define RCC_CFGR0_ADCPRE                        RCC_CFGR0_ADCPRE_Msk
#define RCC_CFGR0_PLLSRC_Pos                    16U
#define RCC_CFGR0_PLLSRC_Msk                    (0x1U << RCC_CFGR0_PLLSRC_Pos)
#define RCC_CFGR0_PLLSRC                        RCC_CFGR0_PLLSRC_Msk
#define RCC_CFGR0_PLLMUL_Pos                    17U
#define RCC_CFGR0_PLLMUL_Msk                    (0x1FU << RCC_CFGR0_PLLMUL_Pos)
#define RCC_CFGR0_PLLMUL                        RCC_CFGR0_PLLMUL_Msk
#define RCC_CFGR0_MCO_Pos                       24U
#define RCC_CFGR0_MCO_Msk                       (0xFU << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO                           RCC_CFGR0_MCO_Msk
#define RCC_CFGR0_MCO_NO_CLK                    (0U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_SYSCLK                    (4U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_HSI                       (5U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_HSE                       (6U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_UTMI                      (7U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_ETH_PLL_DIV8              (8U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_MCO_XT1                       (10U << RCC_CFGR0_MCO_Pos)
#define RCC_CFGR0_ADCSRC_Pos                    28U
#define RCC_CFGR0_ADCSRC_Msk                    (0x1U << RCC_CFGR0_ADCSRC_Pos)
#define RCC_CFGR0_ADCSRC                        RCC_CFGR0_ADCSRC_Msk
#define RCC_CFGR0_ADC_DUTY_SEL_Pos              29U
#define RCC_CFGR0_ADC_DUTY_SEL_Msk              (0x3U << RCC_CFGR0_ADC_DUTY_SEL_Pos)
#define RCC_CFGR0_ADC_DUTY_SEL                  RCC_CFGR0_ADC_DUTY_SEL_Msk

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
#define RCC_PB2PRSTR_ADC1RST_Pos                9U
#define RCC_PB2PRSTR_ADC1RST_Msk                (0x1U << RCC_PB2PRSTR_ADC1RST_Pos)
#define RCC_PB2PRSTR_ADC1RST                    RCC_PB2PRSTR_ADC1RST_Msk
#define RCC_PB2PRSTR_ADC2RST_Pos                10U
#define RCC_PB2PRSTR_ADC2RST_Msk                (0x1U << RCC_PB2PRSTR_ADC2RST_Pos)
#define RCC_PB2PRSTR_ADC2RST                    RCC_PB2PRSTR_ADC2RST_Msk
#define RCC_PB2PRSTR_TIM1RST_Pos                11U
#define RCC_PB2PRSTR_TIM1RST_Msk                (0x1U << RCC_PB2PRSTR_TIM1RST_Pos)
#define RCC_PB2PRSTR_TIM1RST                    RCC_PB2PRSTR_TIM1RST_Msk
#define RCC_PB2PRSTR_SPI1RST_Pos                12U
#define RCC_PB2PRSTR_SPI1RST_Msk                (0x1U << RCC_PB2PRSTR_SPI1RST_Pos)
#define RCC_PB2PRSTR_SPI1RST                    RCC_PB2PRSTR_SPI1RST_Msk
#define RCC_PB2PRSTR_TIM8RST_Pos                13U
#define RCC_PB2PRSTR_TIM8RST_Msk                (0x1U << RCC_PB2PRSTR_TIM8RST_Pos)
#define RCC_PB2PRSTR_TIM8RST                    RCC_PB2PRSTR_TIM8RST_Msk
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
#define RCC_PB1PRSTR_TIM5RST_Pos                3U
#define RCC_PB1PRSTR_TIM5RST_Msk                (0x1U << RCC_PB1PRSTR_TIM5RST_Pos)
#define RCC_PB1PRSTR_TIM5RST                    RCC_PB1PRSTR_TIM5RST_Msk
#define RCC_PB1PRSTR_TIM6RST_Pos                4U
#define RCC_PB1PRSTR_TIM6RST_Msk                (0x1U << RCC_PB1PRSTR_TIM6RST_Pos)
#define RCC_PB1PRSTR_TIM6RST                    RCC_PB1PRSTR_TIM6RST_Msk
#define RCC_PB1PRSTR_TIM7RST_Pos                5U
#define RCC_PB1PRSTR_TIM7RST_Msk                (0x1U << RCC_PB1PRSTR_TIM7RST_Pos)
#define RCC_PB1PRSTR_TIM7RST                    RCC_PB1PRSTR_TIM7RST_Msk
#define RCC_PB1PRSTR_USART6RST_Pos              6U
#define RCC_PB1PRSTR_USART6RST_Msk              (0x1U << RCC_PB1PRSTR_USART6RST_Pos)
#define RCC_PB1PRSTR_USART6RST                  RCC_PB1PRSTR_USART6RST_Msk
#define RCC_PB1PRSTR_USART7RST_Pos              7U
#define RCC_PB1PRSTR_USART7RST_Msk              (0x1U << RCC_PB1PRSTR_USART7RST_Pos)
#define RCC_PB1PRSTR_USART7RST                  RCC_PB1PRSTR_USART7RST_Msk
#define RCC_PB1PRSTR_USART8RST_Pos              8U
#define RCC_PB1PRSTR_USART8RST_Msk              (0x1U << RCC_PB1PRSTR_USART8RST_Pos)
#define RCC_PB1PRSTR_USART8RST                  RCC_PB1PRSTR_USART8RST_Msk
#define RCC_PB1PRSTR_USART9RST_Pos              9U
#define RCC_PB1PRSTR_USART9RST_Msk              (0x1U << RCC_PB1PRSTR_USART9RST_Pos)
#define RCC_PB1PRSTR_USART9RST                  RCC_PB1PRSTR_USART9RST_Msk
#define RCC_PB1PRSTR_USART10RST_Pos             10U
#define RCC_PB1PRSTR_USART10RST_Msk             (0x1U << RCC_PB1PRSTR_USART10RST_Pos)
#define RCC_PB1PRSTR_USART10RST                 RCC_PB1PRSTR_USART10RST_Msk
#define RCC_PB1PRSTR_WWDGRST_Pos                11U
#define RCC_PB1PRSTR_WWDGRST_Msk                (0x1U << RCC_PB1PRSTR_WWDGRST_Pos)
#define RCC_PB1PRSTR_WWDGRST                    RCC_PB1PRSTR_WWDGRST_Msk
#define RCC_PB1PRSTR_SPI2RST_Pos                14U
#define RCC_PB1PRSTR_SPI2RST_Msk                (0x1U << RCC_PB1PRSTR_SPI2RST_Pos)
#define RCC_PB1PRSTR_SPI2RST                    RCC_PB1PRSTR_SPI2RST_Msk
#define RCC_PB1PRSTR_SPI3RST_Pos                15U
#define RCC_PB1PRSTR_SPI3RST_Msk                (0x1U << RCC_PB1PRSTR_SPI3RST_Pos)
#define RCC_PB1PRSTR_SPI3RST                    RCC_PB1PRSTR_SPI3RST_Msk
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
#define RCC_PB1PRSTR_I2CRST_Pos                 21U
#define RCC_PB1PRSTR_I2CRST_Msk                 (0x1U << RCC_PB1PRSTR_I2CRST_Pos)
#define RCC_PB1PRSTR_I2CRST                     RCC_PB1PRSTR_I2CRST_Msk
#define RCC_PB1PRSTR_CAN1RST_Pos                25U
#define RCC_PB1PRSTR_CAN1RST_Msk                (0x1U << RCC_PB1PRSTR_CAN1RST_Pos)
#define RCC_PB1PRSTR_CAN1RST                    RCC_PB1PRSTR_CAN1RST_Msk
#define RCC_PB1PRSTR_BKPRST_Pos                 27U
#define RCC_PB1PRSTR_BKPRST_Msk                 (0x1U << RCC_PB1PRSTR_BKPRST_Pos)
#define RCC_PB1PRSTR_BKPRST                     RCC_PB1PRSTR_BKPRST_Msk
#define RCC_PB1PRSTR_PWRRST_Pos                 28U
#define RCC_PB1PRSTR_PWRRST_Msk                 (0x1U << RCC_PB1PRSTR_PWRRST_Pos)
#define RCC_PB1PRSTR_PWRRST                     RCC_PB1PRSTR_PWRRST_Msk
#define RCC_PB1PRSTR_DACRST_Pos                 29U
#define RCC_PB1PRSTR_DACRST_Msk                 (0x1U << RCC_PB1PRSTR_DACRST_Pos)
#define RCC_PB1PRSTR_DACRST                     RCC_PB1PRSTR_DACRST_Msk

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
#define RCC_HBPCENR_LTDCEN_Pos                  3U
#define RCC_HBPCENR_LTDCEN_Msk                  (0x1U << RCC_HBPCENR_LTDCEN_Pos)
#define RCC_HBPCENR_LTDCEN                      RCC_HBPCENR_LTDCEN_Msk
#define RCC_HBPCENR_PSRAMEN_Pos                 4U
#define RCC_HBPCENR_PSRAMEN_Msk                 (0x1U << RCC_HBPCENR_PSRAMEN_Pos)
#define RCC_HBPCENR_PSRAMEN                     RCC_HBPCENR_PSRAMEN_Msk
#define RCC_HBPCENR_I3CEN_Pos                   5U
#define RCC_HBPCENR_I3CEN_Msk                   (0x1U << RCC_HBPCENR_I3CEN_Pos)
#define RCC_HBPCENR_I3CEN                       RCC_HBPCENR_I3CEN_Msk
#define RCC_HBPCENR_CRCEN_Pos                   6U
#define RCC_HBPCENR_CRCEN_Msk                   (0x1U << RCC_HBPCENR_CRCEN_Pos)
#define RCC_HBPCENR_CRCEN                       RCC_HBPCENR_CRCEN_Msk
#define RCC_HBPCENR_ARGBEN_Pos                  7U
#define RCC_HBPCENR_ARGBEN_Msk                  (0x1U << RCC_HBPCENR_ARGBEN_Pos)
#define RCC_HBPCENR_ARGBEN                      RCC_HBPCENR_ARGBEN_Msk
#define RCC_HBPCENR_FSMCEN_Pos                  8U
#define RCC_HBPCENR_FSMCEN_Msk                  (0x1U << RCC_HBPCENR_FSMCEN_Pos)
#define RCC_HBPCENR_FSMCEN                      RCC_HBPCENR_FSMCEN_Msk
#define RCC_HBPCENR_TRNGEN_Pos                  9U
#define RCC_HBPCENR_TRNGEN_Msk                  (0x1U << RCC_HBPCENR_TRNGEN_Pos)
#define RCC_HBPCENR_TRNGEN                      RCC_HBPCENR_TRNGEN_Msk
#define RCC_HBPCENR_SDIOEN_Pos                  10U
#define RCC_HBPCENR_SDIOEN_Msk                  (0x1U << RCC_HBPCENR_SDIOEN_Pos)
#define RCC_HBPCENR_SDIOEN                      RCC_HBPCENR_SDIOEN_Msk
#define RCC_HBPCENR_USBHS2EN_Pos                11U
#define RCC_HBPCENR_USBHS2EN_Msk                (0x1U << RCC_HBPCENR_USBHS2EN_Pos)
#define RCC_HBPCENR_USBHS2EN                    RCC_HBPCENR_USBHS2EN_Msk
#define RCC_HBPCENR_USBHS1EN_Pos                12U
#define RCC_HBPCENR_USBHS1EN_Msk                (0x1U << RCC_HBPCENR_USBHS1EN_Pos)
#define RCC_HBPCENR_USBHS1EN                    RCC_HBPCENR_USBHS1EN_Msk
#define RCC_HBPCENR_DVPEN_Pos                   13U
#define RCC_HBPCENR_DVPEN_Msk                   (0x1U << RCC_HBPCENR_DVPEN_Pos)
#define RCC_HBPCENR_DVPEN                       RCC_HBPCENR_DVPEN_Msk
#define RCC_HBPCENR_ETHMACEN_Pos                14U
#define RCC_HBPCENR_ETHMACEN_Msk                (0x1U << RCC_HBPCENR_ETHMACEN_Pos)
#define RCC_HBPCENR_ETHMACEN                    RCC_HBPCENR_ETHMACEN_Msk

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
#define RCC_PB2PCENR_ADC1EN_Pos                 9U
#define RCC_PB2PCENR_ADC1EN_Msk                 (0x1U << RCC_PB2PCENR_ADC1EN_Pos)
#define RCC_PB2PCENR_ADC1EN                     RCC_PB2PCENR_ADC1EN_Msk
#define RCC_PB2PCENR_ADC2EN_Pos                 10U
#define RCC_PB2PCENR_ADC2EN_Msk                 (0x1U << RCC_PB2PCENR_ADC2EN_Pos)
#define RCC_PB2PCENR_ADC2EN                     RCC_PB2PCENR_ADC2EN_Msk
#define RCC_PB2PCENR_TIM1EN_Pos                 11U
#define RCC_PB2PCENR_TIM1EN_Msk                 (0x1U << RCC_PB2PCENR_TIM1EN_Pos)
#define RCC_PB2PCENR_TIM1EN                     RCC_PB2PCENR_TIM1EN_Msk
#define RCC_PB2PCENR_SPI1EN_Pos                 12U
#define RCC_PB2PCENR_SPI1EN_Msk                 (0x1U << RCC_PB2PCENR_SPI1EN_Pos)
#define RCC_PB2PCENR_SPI1EN                     RCC_PB2PCENR_SPI1EN_Msk
#define RCC_PB2PCENR_TIM8EN_Pos                 13U
#define RCC_PB2PCENR_TIM8EN_Msk                 (0x1U << RCC_PB2PCENR_TIM8EN_Pos)
#define RCC_PB2PCENR_TIM8EN                     RCC_PB2PCENR_TIM8EN_Msk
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
#define RCC_PB1PCENR_TIM5EN_Pos                 3U
#define RCC_PB1PCENR_TIM5EN_Msk                 (0x1U << RCC_PB1PCENR_TIM5EN_Pos)
#define RCC_PB1PCENR_TIM5EN                     RCC_PB1PCENR_TIM5EN_Msk
#define RCC_PB1PCENR_TIM6EN_Pos                 4U
#define RCC_PB1PCENR_TIM6EN_Msk                 (0x1U << RCC_PB1PCENR_TIM6EN_Pos)
#define RCC_PB1PCENR_TIM6EN                     RCC_PB1PCENR_TIM6EN_Msk
#define RCC_PB1PCENR_TIM7EN_Pos                 5U
#define RCC_PB1PCENR_TIM7EN_Msk                 (0x1U << RCC_PB1PCENR_TIM7EN_Pos)
#define RCC_PB1PCENR_TIM7EN                     RCC_PB1PCENR_TIM7EN_Msk
#define RCC_PB1PCENR_USART6EN_Pos               6U
#define RCC_PB1PCENR_USART6EN_Msk               (0x1U << RCC_PB1PCENR_USART6EN_Pos)
#define RCC_PB1PCENR_USART6EN                   RCC_PB1PCENR_USART6EN_Msk
#define RCC_PB1PCENR_USART7EN_Pos               7U
#define RCC_PB1PCENR_USART7EN_Msk               (0x1U << RCC_PB1PCENR_USART7EN_Pos)
#define RCC_PB1PCENR_USART7EN                   RCC_PB1PCENR_USART7EN_Msk
#define RCC_PB1PCENR_USART8EN_Pos               8U
#define RCC_PB1PCENR_USART8EN_Msk               (0x1U << RCC_PB1PCENR_USART8EN_Pos)
#define RCC_PB1PCENR_USART8EN                   RCC_PB1PCENR_USART8EN_Msk
#define RCC_PB1PCENR_USART9EN_Pos               9U
#define RCC_PB1PCENR_USART9EN_Msk               (0x1U << RCC_PB1PCENR_USART9EN_Pos)
#define RCC_PB1PCENR_USART9EN                   RCC_PB1PCENR_USART9EN_Msk
#define RCC_PB1PCENR_USART10EN_Pos              10U
#define RCC_PB1PCENR_USART10EN_Msk              (0x1U << RCC_PB1PCENR_USART10EN_Pos)
#define RCC_PB1PCENR_USART10EN                  RCC_PB1PCENR_USART10EN_Msk
#define RCC_PB1PCENR_WWDGEN_Pos                 11U
#define RCC_PB1PCENR_WWDGEN_Msk                 (0x1U << RCC_PB1PCENR_WWDGEN_Pos)
#define RCC_PB1PCENR_WWDGEN                     RCC_PB1PCENR_WWDGEN_Msk
#define RCC_PB1PCENR_SPI2EN_Pos                 14U
#define RCC_PB1PCENR_SPI2EN_Msk                 (0x1U << RCC_PB1PCENR_SPI2EN_Pos)
#define RCC_PB1PCENR_SPI2EN                     RCC_PB1PCENR_SPI2EN_Msk
#define RCC_PB1PCENR_SPI3EN_Pos                 15U
#define RCC_PB1PCENR_SPI3EN_Msk                 (0x1U << RCC_PB1PCENR_SPI3EN_Pos)
#define RCC_PB1PCENR_SPI3EN                     RCC_PB1PCENR_SPI3EN_Msk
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
#define RCC_PB1PCENR_I2CEN_Pos                  21U
#define RCC_PB1PCENR_I2CEN_Msk                  (0x1U << RCC_PB1PCENR_I2CEN_Pos)
#define RCC_PB1PCENR_I2CEN                      RCC_PB1PCENR_I2CEN_Msk
#define RCC_PB1PCENR_CAN1EN_Pos                 25U
#define RCC_PB1PCENR_CAN1EN_Msk                 (0x1U << RCC_PB1PCENR_CAN1EN_Pos)
#define RCC_PB1PCENR_CAN1EN                     RCC_PB1PCENR_CAN1EN_Msk
#define RCC_PB1PCENR_BKPEN_Pos                  27U
#define RCC_PB1PCENR_BKPEN_Msk                  (0x1U << RCC_PB1PCENR_BKPEN_Pos)
#define RCC_PB1PCENR_BKPEN                      RCC_PB1PCENR_BKPEN_Msk
#define RCC_PB1PCENR_PWREN_Pos                  28U
#define RCC_PB1PCENR_PWREN_Msk                  (0x1U << RCC_PB1PCENR_PWREN_Pos)
#define RCC_PB1PCENR_PWREN                      RCC_PB1PCENR_PWREN_Msk
#define RCC_PB1PCENR_DACEN_Pos                  29U
#define RCC_PB1PCENR_DACEN_Msk                  (0x1U << RCC_PB1PCENR_DACEN_Pos)
#define RCC_PB1PCENR_DACEN                      RCC_PB1PCENR_DACEN_Msk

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
#define RCC_HBRSTR_LTDCRST_Pos                  3U
#define RCC_HBRSTR_LTDCRST_Msk                  (0x1U << RCC_HBRSTR_LTDCRST_Pos)
#define RCC_HBRSTR_LTDCRST                      RCC_HBRSTR_LTDCRST_Msk
#define RCC_HBRSTR_PSRAMRST_Pos                 4U
#define RCC_HBRSTR_PSRAMRST_Msk                 (0x1U << RCC_HBRSTR_PSRAMRST_Pos)
#define RCC_HBRSTR_PSRAMRST                     RCC_HBRSTR_PSRAMRST_Msk
#define RCC_HBRSTR_I3CRST_Pos                   5U
#define RCC_HBRSTR_I3CRST_Msk                   (0x1U << RCC_HBRSTR_I3CRST_Pos)
#define RCC_HBRSTR_I3CRST                       RCC_HBRSTR_I3CRST_Msk
#define RCC_HBRSTR_ARGBRST_Pos                  7U
#define RCC_HBRSTR_ARGBRST_Msk                  (0x1U << RCC_HBRSTR_ARGBRST_Pos)
#define RCC_HBRSTR_ARGBRST                      RCC_HBRSTR_ARGBRST_Msk
#define RCC_HBRSTR_USBHS2RST_Pos                11U
#define RCC_HBRSTR_USBHS2RST_Msk                (0x1U << RCC_HBRSTR_USBHS2RST_Pos)
#define RCC_HBRSTR_USBHS2RST                    RCC_HBRSTR_USBHS2RST_Msk
#define RCC_HBRSTR_USBHS1RST_Pos                12U
#define RCC_HBRSTR_USBHS1RST_Msk                (0x1U << RCC_HBRSTR_USBHS1RST_Pos)
#define RCC_HBRSTR_USBHS1RST                    RCC_HBRSTR_USBHS1RST_Msk
#define RCC_HBRSTR_DVPRST_Pos                   13U
#define RCC_HBRSTR_DVPRST_Msk                   (0x1U << RCC_HBRSTR_DVPRST_Pos)
#define RCC_HBRSTR_DVPRST                       RCC_HBRSTR_DVPRST_Msk
#define RCC_HBRSTR_ETHMACRST_Pos                14U
#define RCC_HBRSTR_ETHMACRST_Msk                (0x1U << RCC_HBRSTR_ETHMACRST_Pos)
#define RCC_HBRSTR_ETHMACRST                    RCC_HBRSTR_ETHMACRST_Msk

/* RCC_CFGR2 */
#define RCC_CFGR2_LTDCDIV_Pos                   0U
#define RCC_CFGR2_LTDCDIV_Msk                   (0x3FU << RCC_CFGR2_LTDCDIV_Pos)
#define RCC_CFGR2_LTDCDIV                       RCC_CFGR2_LTDCDIV_Msk
#define RCC_CFGR2_LTDCSRC_Pos                   6U
#define RCC_CFGR2_LTDCSRC_Msk                   (0x1U << RCC_CFGR2_LTDCSRC_Pos)
#define RCC_CFGR2_LTDCSRC                       RCC_CFGR2_LTDCSRC_Msk
#define RCC_CFGR2_I2SPLLSRC_Pos                 7U
#define RCC_CFGR2_I2SPLLSRC_Msk                 (0x1U << RCC_CFGR2_I2SPLLSRC_Pos)
#define RCC_CFGR2_I2SPLLSRC                     RCC_CFGR2_I2SPLLSRC_Msk
#define RCC_CFGR2_SYSPLLDIV_Pos                 8U
#define RCC_CFGR2_SYSPLLDIV_Msk                 (0x7U << RCC_CFGR2_SYSPLLDIV_Pos)
#define RCC_CFGR2_SYSPLLDIV                     RCC_CFGR2_SYSPLLDIV_Msk
#define RCC_CFGR2_SYSPLL_GATE_Pos               12U
#define RCC_CFGR2_SYSPLL_GATE_Msk               (0x1U << RCC_CFGR2_SYSPLL_GATE_Pos)
#define RCC_CFGR2_SYSPLL_GATE                   RCC_CFGR2_SYSPLL_GATE_Msk
#define RCC_CFGR2_SYSPLLSRC_Pos                 13U
#define RCC_CFGR2_SYSPLLSRC_Msk                 (0x7U << RCC_CFGR2_SYSPLLSRC_Pos)
#define RCC_CFGR2_SYSPLLSRC                     RCC_CFGR2_SYSPLLSRC_Msk
#define RCC_CFGR2_I2S2SRC_Pos                   17U
#define RCC_CFGR2_I2S2SRC_Msk                   (0x1U << RCC_CFGR2_I2S2SRC_Pos)
#define RCC_CFGR2_I2S2SRC                       RCC_CFGR2_I2S2SRC_Msk
#define RCC_CFGR2_I2S3SRC_Pos                   18U
#define RCC_CFGR2_I2S3SRC_Msk                   (0x1U << RCC_CFGR2_I2S3SRC_Pos)
#define RCC_CFGR2_I2S3SRC                       RCC_CFGR2_I2S3SRC_Msk
#define RCC_CFGR2_RNGSRC_Pos                    19U
#define RCC_CFGR2_RNGSRC_Msk                    (0x1U << RCC_CFGR2_RNGSRC_Pos)
#define RCC_CFGR2_RNGSRC                        RCC_CFGR2_RNGSRC_Msk
#define RCC_CFGR2_USBHSPLLSRC_Pos               26U
#define RCC_CFGR2_USBHSPLLSRC_Msk               (0x3U << RCC_CFGR2_USBHSPLLSRC_Pos)
#define RCC_CFGR2_USBHSPLLSRC                   RCC_CFGR2_USBHSPLLSRC_Msk
#define RCC_CFGR2_USBHSPLLCLK_Pos               28U
#define RCC_CFGR2_USBHSPLLCLK_Msk               (0x3U << RCC_CFGR2_USBHSPLLCLK_Pos)
#define RCC_CFGR2_USBHSPLLCLK                   RCC_CFGR2_USBHSPLLCLK_Msk
#define RCC_CFGR2_UTMI1ON_Pos                   30U
#define RCC_CFGR2_UTMI1ON_Msk                   (0x1U << RCC_CFGR2_UTMI1ON_Pos)
#define RCC_CFGR2_UTMI1ON                       RCC_CFGR2_UTMI1ON_Msk
#define RCC_CFGR2_UTMI2ON_Pos                   31U
#define RCC_CFGR2_UTMI2ON_Msk                   (0x1U << RCC_CFGR2_UTMI2ON_Pos)
#define RCC_CFGR2_UTMI2ON                       RCC_CFGR2_UTMI2ON_Msk

/* RCC_CFGR3 */
#define RCC_CFGR3_ADC_CLKDIV_Pos                0U
#define RCC_CFGR3_ADC_CLKDIV_Msk                (0x1FU << RCC_CFGR3_ADC_CLKDIV_Pos)
#define RCC_CFGR3_ADC_CLKDIV                    RCC_CFGR3_ADC_CLKDIV_Msk

/*===========================================================================*/
/* RNG (v3) fields.                                                          */
/*===========================================================================*/

/* RNG_CR */
#define RNG_CR_RNGEN_Pos                        2U
#define RNG_CR_RNGEN_Msk                        (0x1U << RNG_CR_RNGEN_Pos)
#define RNG_CR_RNGEN                            RNG_CR_RNGEN_Msk
#define RNG_CR_IE_Pos                           3U
#define RNG_CR_IE_Msk                           (0x1U << RNG_CR_IE_Pos)
#define RNG_CR_IE                               RNG_CR_IE_Msk

/* RNG_SR */
#define RNG_SR_DRDY_Pos                         0U
#define RNG_SR_DRDY_Msk                         (0x1U << RNG_SR_DRDY_Pos)
#define RNG_SR_DRDY                             RNG_SR_DRDY_Msk
#define RNG_SR_CECS_Pos                         1U
#define RNG_SR_CECS_Msk                         (0x1U << RNG_SR_CECS_Pos)
#define RNG_SR_CECS                             RNG_SR_CECS_Msk
#define RNG_SR_SECS_Pos                         2U
#define RNG_SR_SECS_Msk                         (0x1U << RNG_SR_SECS_Pos)
#define RNG_SR_SECS                             RNG_SR_SECS_Msk
#define RNG_SR_CEIS_Pos                         5U
#define RNG_SR_CEIS_Msk                         (0x1U << RNG_SR_CEIS_Pos)
#define RNG_SR_CEIS                             RNG_SR_CEIS_Msk
#define RNG_SR_SEIS_Pos                         6U
#define RNG_SR_SEIS_Msk                         (0x1U << RNG_SR_SEIS_Pos)
#define RNG_SR_SEIS                             RNG_SR_SEIS_Msk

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
/* SDIO (v4x7) fields.                                                       */
/*===========================================================================*/

/* SDIO_POWER */
#define SDIO_POWER_PWRCTRL_Pos                  0U
#define SDIO_POWER_PWRCTRL_Msk                  (0x3U << SDIO_POWER_PWRCTRL_Pos)
#define SDIO_POWER_PWRCTRL                      SDIO_POWER_PWRCTRL_Msk

/* SDIO_CLKCR */
#define SDIO_CLKCR_CLKDIV_Pos                   0U
#define SDIO_CLKCR_CLKDIV_Msk                   (0xFFU << SDIO_CLKCR_CLKDIV_Pos)
#define SDIO_CLKCR_CLKDIV                       SDIO_CLKCR_CLKDIV_Msk
#define SDIO_CLKCR_CLKEN_Pos                    8U
#define SDIO_CLKCR_CLKEN_Msk                    (0x1U << SDIO_CLKCR_CLKEN_Pos)
#define SDIO_CLKCR_CLKEN                        SDIO_CLKCR_CLKEN_Msk
#define SDIO_CLKCR_PWRSAV_Pos                   9U
#define SDIO_CLKCR_PWRSAV_Msk                   (0x1U << SDIO_CLKCR_PWRSAV_Pos)
#define SDIO_CLKCR_PWRSAV                       SDIO_CLKCR_PWRSAV_Msk
#define SDIO_CLKCR_BYPASS_Pos                   10U
#define SDIO_CLKCR_BYPASS_Msk                   (0x1U << SDIO_CLKCR_BYPASS_Pos)
#define SDIO_CLKCR_BYPASS                       SDIO_CLKCR_BYPASS_Msk
#define SDIO_CLKCR_WIDBUS_Pos                   11U
#define SDIO_CLKCR_WIDBUS_Msk                   (0x3U << SDIO_CLKCR_WIDBUS_Pos)
#define SDIO_CLKCR_WIDBUS                       SDIO_CLKCR_WIDBUS_Msk
#define SDIO_CLKCR_NEGEDGE_Pos                  13U
#define SDIO_CLKCR_NEGEDGE_Msk                  (0x1U << SDIO_CLKCR_NEGEDGE_Pos)
#define SDIO_CLKCR_NEGEDGE                      SDIO_CLKCR_NEGEDGE_Msk
#define SDIO_CLKCR_HWFC_EN_Pos                  14U
#define SDIO_CLKCR_HWFC_EN_Msk                  (0x1U << SDIO_CLKCR_HWFC_EN_Pos)
#define SDIO_CLKCR_HWFC_EN                      SDIO_CLKCR_HWFC_EN_Msk

/* SDIO_ARG */
#define SDIO_ARG_CMDARG_Pos                     0U
#define SDIO_ARG_CMDARG_Msk                     (0xFFFFFFFFU << SDIO_ARG_CMDARG_Pos)
#define SDIO_ARG_CMDARG                         SDIO_ARG_CMDARG_Msk

/* SDIO_CMD */
#define SDIO_CMD_CMDINDEX_Pos                   0U
#define SDIO_CMD_CMDINDEX_Msk                   (0x3FU << SDIO_CMD_CMDINDEX_Pos)
#define SDIO_CMD_CMDINDEX                       SDIO_CMD_CMDINDEX_Msk
#define SDIO_CMD_WAITRESP_Pos                   6U
#define SDIO_CMD_WAITRESP_Msk                   (0x3U << SDIO_CMD_WAITRESP_Pos)
#define SDIO_CMD_WAITRESP                       SDIO_CMD_WAITRESP_Msk
#define SDIO_CMD_WAITINT_Pos                    8U
#define SDIO_CMD_WAITINT_Msk                    (0x1U << SDIO_CMD_WAITINT_Pos)
#define SDIO_CMD_WAITINT                        SDIO_CMD_WAITINT_Msk
#define SDIO_CMD_WAITPEND_Pos                   9U
#define SDIO_CMD_WAITPEND_Msk                   (0x1U << SDIO_CMD_WAITPEND_Pos)
#define SDIO_CMD_WAITPEND                       SDIO_CMD_WAITPEND_Msk
#define SDIO_CMD_CPSMEN_Pos                     10U
#define SDIO_CMD_CPSMEN_Msk                     (0x1U << SDIO_CMD_CPSMEN_Pos)
#define SDIO_CMD_CPSMEN                         SDIO_CMD_CPSMEN_Msk
#define SDIO_CMD_SDIOSUSPEND_Pos                11U
#define SDIO_CMD_SDIOSUSPEND_Msk                (0x1U << SDIO_CMD_SDIOSUSPEND_Pos)
#define SDIO_CMD_SDIOSUSPEND                    SDIO_CMD_SDIOSUSPEND_Msk
#define SDIO_CMD_ENCMDCOMPL_Pos                 12U
#define SDIO_CMD_ENCMDCOMPL_Msk                 (0x1U << SDIO_CMD_ENCMDCOMPL_Pos)
#define SDIO_CMD_ENCMDCOMPL                     SDIO_CMD_ENCMDCOMPL_Msk
#define SDIO_CMD_nIEN_Pos                       13U
#define SDIO_CMD_nIEN_Msk                       (0x1U << SDIO_CMD_nIEN_Pos)
#define SDIO_CMD_nIEN                           SDIO_CMD_nIEN_Msk
#define SDIO_CMD_CE_ATACMD_Pos                  14U
#define SDIO_CMD_CE_ATACMD_Msk                  (0x1U << SDIO_CMD_CE_ATACMD_Pos)
#define SDIO_CMD_CE_ATACMD                      SDIO_CMD_CE_ATACMD_Msk

/* SDIO_RESPCMD */
#define SDIO_RESPCMD_RESPCMD_Pos                0U
#define SDIO_RESPCMD_RESPCMD_Msk                (0x3FU << SDIO_RESPCMD_RESPCMD_Pos)
#define SDIO_RESPCMD_RESPCMD                    SDIO_RESPCMD_RESPCMD_Msk

/* SDIO_RESP */
#define SDIO_RESP_CARDSTATUS_Pos                0U
#define SDIO_RESP_CARDSTATUS_Msk                (0xFFFFFFFFU << SDIO_RESP_CARDSTATUS_Pos)
#define SDIO_RESP_CARDSTATUS                    SDIO_RESP_CARDSTATUS_Msk

/* SDIO_DTIMER */
#define SDIO_DTIMER_DATATIME_Pos                0U
#define SDIO_DTIMER_DATATIME_Msk                (0xFFFFFFFFU << SDIO_DTIMER_DATATIME_Pos)
#define SDIO_DTIMER_DATATIME                    SDIO_DTIMER_DATATIME_Msk

/* SDIO_DLEN */
#define SDIO_DLEN_DATALENGTH_Pos                0U
#define SDIO_DLEN_DATALENGTH_Msk                (0x1FFFFFFU << SDIO_DLEN_DATALENGTH_Pos)
#define SDIO_DLEN_DATALENGTH                    SDIO_DLEN_DATALENGTH_Msk

/* SDIO_DCTRL */
#define SDIO_DCTRL_DTEN_Pos                     0U
#define SDIO_DCTRL_DTEN_Msk                     (0x1U << SDIO_DCTRL_DTEN_Pos)
#define SDIO_DCTRL_DTEN                         SDIO_DCTRL_DTEN_Msk
#define SDIO_DCTRL_DTDIR_Pos                    1U
#define SDIO_DCTRL_DTDIR_Msk                    (0x1U << SDIO_DCTRL_DTDIR_Pos)
#define SDIO_DCTRL_DTDIR                        SDIO_DCTRL_DTDIR_Msk
#define SDIO_DCTRL_DTMODE_Pos                   2U
#define SDIO_DCTRL_DTMODE_Msk                   (0x1U << SDIO_DCTRL_DTMODE_Pos)
#define SDIO_DCTRL_DTMODE                       SDIO_DCTRL_DTMODE_Msk
#define SDIO_DCTRL_DMAEN_Pos                    3U
#define SDIO_DCTRL_DMAEN_Msk                    (0x1U << SDIO_DCTRL_DMAEN_Pos)
#define SDIO_DCTRL_DMAEN                        SDIO_DCTRL_DMAEN_Msk
#define SDIO_DCTRL_DBLOCKSIZE_Pos               4U
#define SDIO_DCTRL_DBLOCKSIZE_Msk               (0xFU << SDIO_DCTRL_DBLOCKSIZE_Pos)
#define SDIO_DCTRL_DBLOCKSIZE                   SDIO_DCTRL_DBLOCKSIZE_Msk
#define SDIO_DCTRL_RWSTART_Pos                  8U
#define SDIO_DCTRL_RWSTART_Msk                  (0x1U << SDIO_DCTRL_RWSTART_Pos)
#define SDIO_DCTRL_RWSTART                      SDIO_DCTRL_RWSTART_Msk
#define SDIO_DCTRL_RWSTOP_Pos                   9U
#define SDIO_DCTRL_RWSTOP_Msk                   (0x1U << SDIO_DCTRL_RWSTOP_Pos)
#define SDIO_DCTRL_RWSTOP                       SDIO_DCTRL_RWSTOP_Msk
#define SDIO_DCTRL_RWMOD_Pos                    10U
#define SDIO_DCTRL_RWMOD_Msk                    (0x1U << SDIO_DCTRL_RWMOD_Pos)
#define SDIO_DCTRL_RWMOD                        SDIO_DCTRL_RWMOD_Msk
#define SDIO_DCTRL_SDIOEN_Pos                   11U
#define SDIO_DCTRL_SDIOEN_Msk                   (0x1U << SDIO_DCTRL_SDIOEN_Pos)
#define SDIO_DCTRL_SDIOEN                       SDIO_DCTRL_SDIOEN_Msk

/* SDIO_DCOUNT */
#define SDIO_DCOUNT_DATACOUNT_Pos               0U
#define SDIO_DCOUNT_DATACOUNT_Msk               (0x1FFFFFFU << SDIO_DCOUNT_DATACOUNT_Pos)
#define SDIO_DCOUNT_DATACOUNT                   SDIO_DCOUNT_DATACOUNT_Msk

/* SDIO_STA */
#define SDIO_STA_CCRCFAIL_Pos                   0U
#define SDIO_STA_CCRCFAIL_Msk                   (0x1U << SDIO_STA_CCRCFAIL_Pos)
#define SDIO_STA_CCRCFAIL                       SDIO_STA_CCRCFAIL_Msk
#define SDIO_STA_DCRCFAIL_Pos                   1U
#define SDIO_STA_DCRCFAIL_Msk                   (0x1U << SDIO_STA_DCRCFAIL_Pos)
#define SDIO_STA_DCRCFAIL                       SDIO_STA_DCRCFAIL_Msk
#define SDIO_STA_CTIMEOUT_Pos                   2U
#define SDIO_STA_CTIMEOUT_Msk                   (0x1U << SDIO_STA_CTIMEOUT_Pos)
#define SDIO_STA_CTIMEOUT                       SDIO_STA_CTIMEOUT_Msk
#define SDIO_STA_DTIMEOUT_Pos                   3U
#define SDIO_STA_DTIMEOUT_Msk                   (0x1U << SDIO_STA_DTIMEOUT_Pos)
#define SDIO_STA_DTIMEOUT                       SDIO_STA_DTIMEOUT_Msk
#define SDIO_STA_TXUNDERR_Pos                   4U
#define SDIO_STA_TXUNDERR_Msk                   (0x1U << SDIO_STA_TXUNDERR_Pos)
#define SDIO_STA_TXUNDERR                       SDIO_STA_TXUNDERR_Msk
#define SDIO_STA_RXOVERR_Pos                    5U
#define SDIO_STA_RXOVERR_Msk                    (0x1U << SDIO_STA_RXOVERR_Pos)
#define SDIO_STA_RXOVERR                        SDIO_STA_RXOVERR_Msk
#define SDIO_STA_CMDREND_Pos                    6U
#define SDIO_STA_CMDREND_Msk                    (0x1U << SDIO_STA_CMDREND_Pos)
#define SDIO_STA_CMDREND                        SDIO_STA_CMDREND_Msk
#define SDIO_STA_CMDSENT_Pos                    7U
#define SDIO_STA_CMDSENT_Msk                    (0x1U << SDIO_STA_CMDSENT_Pos)
#define SDIO_STA_CMDSENT                        SDIO_STA_CMDSENT_Msk
#define SDIO_STA_DATAEND_Pos                    8U
#define SDIO_STA_DATAEND_Msk                    (0x1U << SDIO_STA_DATAEND_Pos)
#define SDIO_STA_DATAEND                        SDIO_STA_DATAEND_Msk
#define SDIO_STA_STBITERR_Pos                   9U
#define SDIO_STA_STBITERR_Msk                   (0x1U << SDIO_STA_STBITERR_Pos)
#define SDIO_STA_STBITERR                       SDIO_STA_STBITERR_Msk
#define SDIO_STA_DBCKEND_Pos                    10U
#define SDIO_STA_DBCKEND_Msk                    (0x1U << SDIO_STA_DBCKEND_Pos)
#define SDIO_STA_DBCKEND                        SDIO_STA_DBCKEND_Msk
#define SDIO_STA_CMDACT_Pos                     11U
#define SDIO_STA_CMDACT_Msk                     (0x1U << SDIO_STA_CMDACT_Pos)
#define SDIO_STA_CMDACT                         SDIO_STA_CMDACT_Msk
#define SDIO_STA_TXACT_Pos                      12U
#define SDIO_STA_TXACT_Msk                      (0x1U << SDIO_STA_TXACT_Pos)
#define SDIO_STA_TXACT                          SDIO_STA_TXACT_Msk
#define SDIO_STA_RXACT_Pos                      13U
#define SDIO_STA_RXACT_Msk                      (0x1U << SDIO_STA_RXACT_Pos)
#define SDIO_STA_RXACT                          SDIO_STA_RXACT_Msk
#define SDIO_STA_TXFIFOHE_Pos                   14U
#define SDIO_STA_TXFIFOHE_Msk                   (0x1U << SDIO_STA_TXFIFOHE_Pos)
#define SDIO_STA_TXFIFOHE                       SDIO_STA_TXFIFOHE_Msk
#define SDIO_STA_RXFIFOHF_Pos                   15U
#define SDIO_STA_RXFIFOHF_Msk                   (0x1U << SDIO_STA_RXFIFOHF_Pos)
#define SDIO_STA_RXFIFOHF                       SDIO_STA_RXFIFOHF_Msk
#define SDIO_STA_TXFIFOF_Pos                    16U
#define SDIO_STA_TXFIFOF_Msk                    (0x1U << SDIO_STA_TXFIFOF_Pos)
#define SDIO_STA_TXFIFOF                        SDIO_STA_TXFIFOF_Msk
#define SDIO_STA_RXFIFOF_Pos                    17U
#define SDIO_STA_RXFIFOF_Msk                    (0x1U << SDIO_STA_RXFIFOF_Pos)
#define SDIO_STA_RXFIFOF                        SDIO_STA_RXFIFOF_Msk
#define SDIO_STA_TXFIFOE_Pos                    18U
#define SDIO_STA_TXFIFOE_Msk                    (0x1U << SDIO_STA_TXFIFOE_Pos)
#define SDIO_STA_TXFIFOE                        SDIO_STA_TXFIFOE_Msk
#define SDIO_STA_RXFIFOE_Pos                    19U
#define SDIO_STA_RXFIFOE_Msk                    (0x1U << SDIO_STA_RXFIFOE_Pos)
#define SDIO_STA_RXFIFOE                        SDIO_STA_RXFIFOE_Msk
#define SDIO_STA_TXDAVL_Pos                     20U
#define SDIO_STA_TXDAVL_Msk                     (0x1U << SDIO_STA_TXDAVL_Pos)
#define SDIO_STA_TXDAVL                         SDIO_STA_TXDAVL_Msk
#define SDIO_STA_RXDAVL_Pos                     21U
#define SDIO_STA_RXDAVL_Msk                     (0x1U << SDIO_STA_RXDAVL_Pos)
#define SDIO_STA_RXDAVL                         SDIO_STA_RXDAVL_Msk
#define SDIO_STA_SDIOIT_Pos                     22U
#define SDIO_STA_SDIOIT_Msk                     (0x1U << SDIO_STA_SDIOIT_Pos)
#define SDIO_STA_SDIOIT                         SDIO_STA_SDIOIT_Msk
#define SDIO_STA_CEATAEND_Pos                   23U
#define SDIO_STA_CEATAEND_Msk                   (0x1U << SDIO_STA_CEATAEND_Pos)
#define SDIO_STA_CEATAEND                       SDIO_STA_CEATAEND_Msk

/* SDIO_ICR */
#define SDIO_ICR_CCRCFAILC_Pos                  0U
#define SDIO_ICR_CCRCFAILC_Msk                  (0x1U << SDIO_ICR_CCRCFAILC_Pos)
#define SDIO_ICR_CCRCFAILC                      SDIO_ICR_CCRCFAILC_Msk
#define SDIO_ICR_DCRCFAILC_Pos                  1U
#define SDIO_ICR_DCRCFAILC_Msk                  (0x1U << SDIO_ICR_DCRCFAILC_Pos)
#define SDIO_ICR_DCRCFAILC                      SDIO_ICR_DCRCFAILC_Msk
#define SDIO_ICR_CTIMEOUTC_Pos                  2U
#define SDIO_ICR_CTIMEOUTC_Msk                  (0x1U << SDIO_ICR_CTIMEOUTC_Pos)
#define SDIO_ICR_CTIMEOUTC                      SDIO_ICR_CTIMEOUTC_Msk
#define SDIO_ICR_DTIMEOUTC_Pos                  3U
#define SDIO_ICR_DTIMEOUTC_Msk                  (0x1U << SDIO_ICR_DTIMEOUTC_Pos)
#define SDIO_ICR_DTIMEOUTC                      SDIO_ICR_DTIMEOUTC_Msk
#define SDIO_ICR_TXUNDERRC_Pos                  4U
#define SDIO_ICR_TXUNDERRC_Msk                  (0x1U << SDIO_ICR_TXUNDERRC_Pos)
#define SDIO_ICR_TXUNDERRC                      SDIO_ICR_TXUNDERRC_Msk
#define SDIO_ICR_RXOVERRC_Pos                   5U
#define SDIO_ICR_RXOVERRC_Msk                   (0x1U << SDIO_ICR_RXOVERRC_Pos)
#define SDIO_ICR_RXOVERRC                       SDIO_ICR_RXOVERRC_Msk
#define SDIO_ICR_CMDRENDC_Pos                   6U
#define SDIO_ICR_CMDRENDC_Msk                   (0x1U << SDIO_ICR_CMDRENDC_Pos)
#define SDIO_ICR_CMDRENDC                       SDIO_ICR_CMDRENDC_Msk
#define SDIO_ICR_CMDSENTC_Pos                   7U
#define SDIO_ICR_CMDSENTC_Msk                   (0x1U << SDIO_ICR_CMDSENTC_Pos)
#define SDIO_ICR_CMDSENTC                       SDIO_ICR_CMDSENTC_Msk
#define SDIO_ICR_DATAENDC_Pos                   8U
#define SDIO_ICR_DATAENDC_Msk                   (0x1U << SDIO_ICR_DATAENDC_Pos)
#define SDIO_ICR_DATAENDC                       SDIO_ICR_DATAENDC_Msk
#define SDIO_ICR_STBITERRC_Pos                  9U
#define SDIO_ICR_STBITERRC_Msk                  (0x1U << SDIO_ICR_STBITERRC_Pos)
#define SDIO_ICR_STBITERRC                      SDIO_ICR_STBITERRC_Msk
#define SDIO_ICR_DBCKENDC_Pos                   10U
#define SDIO_ICR_DBCKENDC_Msk                   (0x1U << SDIO_ICR_DBCKENDC_Pos)
#define SDIO_ICR_DBCKENDC                       SDIO_ICR_DBCKENDC_Msk
#define SDIO_ICR_SDIOITC_Pos                    22U
#define SDIO_ICR_SDIOITC_Msk                    (0x1U << SDIO_ICR_SDIOITC_Pos)
#define SDIO_ICR_SDIOITC                        SDIO_ICR_SDIOITC_Msk
#define SDIO_ICR_CEATAENDC_Pos                  23U
#define SDIO_ICR_CEATAENDC_Msk                  (0x1U << SDIO_ICR_CEATAENDC_Pos)
#define SDIO_ICR_CEATAENDC                      SDIO_ICR_CEATAENDC_Msk

/* SDIO_MASK */
#define SDIO_MASK_CCRCFAILIE_Pos                0U
#define SDIO_MASK_CCRCFAILIE_Msk                (0x1U << SDIO_MASK_CCRCFAILIE_Pos)
#define SDIO_MASK_CCRCFAILIE                    SDIO_MASK_CCRCFAILIE_Msk
#define SDIO_MASK_DCRCFAILIE_Pos                1U
#define SDIO_MASK_DCRCFAILIE_Msk                (0x1U << SDIO_MASK_DCRCFAILIE_Pos)
#define SDIO_MASK_DCRCFAILIE                    SDIO_MASK_DCRCFAILIE_Msk
#define SDIO_MASK_CTIMEOUTIE_Pos                2U
#define SDIO_MASK_CTIMEOUTIE_Msk                (0x1U << SDIO_MASK_CTIMEOUTIE_Pos)
#define SDIO_MASK_CTIMEOUTIE                    SDIO_MASK_CTIMEOUTIE_Msk
#define SDIO_MASK_DTIMEOUTIE_Pos                3U
#define SDIO_MASK_DTIMEOUTIE_Msk                (0x1U << SDIO_MASK_DTIMEOUTIE_Pos)
#define SDIO_MASK_DTIMEOUTIE                    SDIO_MASK_DTIMEOUTIE_Msk
#define SDIO_MASK_TXUNDERRIE_Pos                4U
#define SDIO_MASK_TXUNDERRIE_Msk                (0x1U << SDIO_MASK_TXUNDERRIE_Pos)
#define SDIO_MASK_TXUNDERRIE                    SDIO_MASK_TXUNDERRIE_Msk
#define SDIO_MASK_RXOVERRIE_Pos                 5U
#define SDIO_MASK_RXOVERRIE_Msk                 (0x1U << SDIO_MASK_RXOVERRIE_Pos)
#define SDIO_MASK_RXOVERRIE                     SDIO_MASK_RXOVERRIE_Msk
#define SDIO_MASK_CMDRENDIE_Pos                 6U
#define SDIO_MASK_CMDRENDIE_Msk                 (0x1U << SDIO_MASK_CMDRENDIE_Pos)
#define SDIO_MASK_CMDRENDIE                     SDIO_MASK_CMDRENDIE_Msk
#define SDIO_MASK_CMDSENTIE_Pos                 7U
#define SDIO_MASK_CMDSENTIE_Msk                 (0x1U << SDIO_MASK_CMDSENTIE_Pos)
#define SDIO_MASK_CMDSENTIE                     SDIO_MASK_CMDSENTIE_Msk
#define SDIO_MASK_DATAENDIE_Pos                 8U
#define SDIO_MASK_DATAENDIE_Msk                 (0x1U << SDIO_MASK_DATAENDIE_Pos)
#define SDIO_MASK_DATAENDIE                     SDIO_MASK_DATAENDIE_Msk
#define SDIO_MASK_STBITERRIE_Pos                9U
#define SDIO_MASK_STBITERRIE_Msk                (0x1U << SDIO_MASK_STBITERRIE_Pos)
#define SDIO_MASK_STBITERRIE                    SDIO_MASK_STBITERRIE_Msk
#define SDIO_MASK_DBCKENDIE_Pos                 10U
#define SDIO_MASK_DBCKENDIE_Msk                 (0x1U << SDIO_MASK_DBCKENDIE_Pos)
#define SDIO_MASK_DBCKENDIE                     SDIO_MASK_DBCKENDIE_Msk
#define SDIO_MASK_CMDACTIE_Pos                  11U
#define SDIO_MASK_CMDACTIE_Msk                  (0x1U << SDIO_MASK_CMDACTIE_Pos)
#define SDIO_MASK_CMDACTIE                      SDIO_MASK_CMDACTIE_Msk
#define SDIO_MASK_TXACTIE_Pos                   12U
#define SDIO_MASK_TXACTIE_Msk                   (0x1U << SDIO_MASK_TXACTIE_Pos)
#define SDIO_MASK_TXACTIE                       SDIO_MASK_TXACTIE_Msk
#define SDIO_MASK_RXACTIE_Pos                   13U
#define SDIO_MASK_RXACTIE_Msk                   (0x1U << SDIO_MASK_RXACTIE_Pos)
#define SDIO_MASK_RXACTIE                       SDIO_MASK_RXACTIE_Msk
#define SDIO_MASK_TXFIFOHEIE_Pos                14U
#define SDIO_MASK_TXFIFOHEIE_Msk                (0x1U << SDIO_MASK_TXFIFOHEIE_Pos)
#define SDIO_MASK_TXFIFOHEIE                    SDIO_MASK_TXFIFOHEIE_Msk
#define SDIO_MASK_RXFIFOHFIE_Pos                15U
#define SDIO_MASK_RXFIFOHFIE_Msk                (0x1U << SDIO_MASK_RXFIFOHFIE_Pos)
#define SDIO_MASK_RXFIFOHFIE                    SDIO_MASK_RXFIFOHFIE_Msk
#define SDIO_MASK_TXFIFOFIE_Pos                 16U
#define SDIO_MASK_TXFIFOFIE_Msk                 (0x1U << SDIO_MASK_TXFIFOFIE_Pos)
#define SDIO_MASK_TXFIFOFIE                     SDIO_MASK_TXFIFOFIE_Msk
#define SDIO_MASK_RXFIFOFIE_Pos                 17U
#define SDIO_MASK_RXFIFOFIE_Msk                 (0x1U << SDIO_MASK_RXFIFOFIE_Pos)
#define SDIO_MASK_RXFIFOFIE                     SDIO_MASK_RXFIFOFIE_Msk
#define SDIO_MASK_TXFIFOEIE_Pos                 18U
#define SDIO_MASK_TXFIFOEIE_Msk                 (0x1U << SDIO_MASK_TXFIFOEIE_Pos)
#define SDIO_MASK_TXFIFOEIE                     SDIO_MASK_TXFIFOEIE_Msk
#define SDIO_MASK_RXFIFOEIE_Pos                 19U
#define SDIO_MASK_RXFIFOEIE_Msk                 (0x1U << SDIO_MASK_RXFIFOEIE_Pos)
#define SDIO_MASK_RXFIFOEIE                     SDIO_MASK_RXFIFOEIE_Msk
#define SDIO_MASK_TXDAVLIE_Pos                  20U
#define SDIO_MASK_TXDAVLIE_Msk                  (0x1U << SDIO_MASK_TXDAVLIE_Pos)
#define SDIO_MASK_TXDAVLIE                      SDIO_MASK_TXDAVLIE_Msk
#define SDIO_MASK_RXDAVLIE_Pos                  21U
#define SDIO_MASK_RXDAVLIE_Msk                  (0x1U << SDIO_MASK_RXDAVLIE_Pos)
#define SDIO_MASK_RXDAVLIE                      SDIO_MASK_RXDAVLIE_Msk
#define SDIO_MASK_SDIOITIE_Pos                  22U
#define SDIO_MASK_SDIOITIE_Msk                  (0x1U << SDIO_MASK_SDIOITIE_Pos)
#define SDIO_MASK_SDIOITIE                      SDIO_MASK_SDIOITIE_Msk
#define SDIO_MASK_CEATAENDIE_Pos                23U
#define SDIO_MASK_CEATAENDIE_Msk                (0x1U << SDIO_MASK_CEATAENDIE_Pos)
#define SDIO_MASK_CEATAENDIE                    SDIO_MASK_CEATAENDIE_Msk

/* SDIO_FIFOCNT */
#define SDIO_FIFOCNT_FIFOCOUNT_Pos              0U
#define SDIO_FIFOCNT_FIFOCOUNT_Msk              (0xFFFFFFFFU << SDIO_FIFOCNT_FIFOCOUNT_Pos)
#define SDIO_FIFOCNT_FIFOCOUNT                  SDIO_FIFOCNT_FIFOCOUNT_Msk

/* SDIO_DCTRL2 */
#define SDIO_DCTRL2_DBLOCKSIZE2_Pos             0U
#define SDIO_DCTRL2_DBLOCKSIZE2_Msk             (0xFFFU << SDIO_DCTRL2_DBLOCKSIZE2_Pos)
#define SDIO_DCTRL2_DBLOCKSIZE2                 SDIO_DCTRL2_DBLOCKSIZE2_Msk
#define SDIO_DCTRL2_RANDOM_LEN_EN_Pos           16U
#define SDIO_DCTRL2_RANDOM_LEN_EN_Msk           (0x1U << SDIO_DCTRL2_RANDOM_LEN_EN_Pos)
#define SDIO_DCTRL2_RANDOM_LEN_EN               SDIO_DCTRL2_RANDOM_LEN_EN_Msk
#define SDIO_DCTRL2_SLV_MODE_Pos                24U
#define SDIO_DCTRL2_SLV_MODE_Msk                (0x1U << SDIO_DCTRL2_SLV_MODE_Pos)
#define SDIO_DCTRL2_SLV_MODE                    SDIO_DCTRL2_SLV_MODE_Msk
#define SDIO_DCTRL2_SLV_FORCE_ERR_Pos           25U
#define SDIO_DCTRL2_SLV_FORCE_ERR_Msk           (0x1U << SDIO_DCTRL2_SLV_FORCE_ERR_Pos)
#define SDIO_DCTRL2_SLV_FORCE_ERR               SDIO_DCTRL2_SLV_FORCE_ERR_Msk
#define SDIO_DCTRL2_SLV_CK_PHASE_Pos            26U
#define SDIO_DCTRL2_SLV_CK_PHASE_Msk            (0x1U << SDIO_DCTRL2_SLV_CK_PHASE_Pos)
#define SDIO_DCTRL2_SLV_CK_PHASE                SDIO_DCTRL2_SLV_CK_PHASE_Msk

/* SDIO_FIFO */
#define SDIO_FIFO_FIFODATA_Pos                  0U
#define SDIO_FIFO_FIFODATA_Msk                  (0xFFFFFFFFU << SDIO_FIFO_FIFODATA_Pos)
#define SDIO_FIFO_FIFODATA                      SDIO_FIFO_FIFODATA_Msk

/*===========================================================================*/
/* SPI (v4x7) fields.                                                        */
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
#define SPI_DATAR_DR_Pos                        0U
#define SPI_DATAR_DR_Msk                        (0xFFFFU << SPI_DATAR_DR_Pos)
#define SPI_DATAR_DR                            SPI_DATAR_DR_Msk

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

/* SPI_I2S_CFGR */
#define SPI_I2S_CFGR_CHLEN_Pos                  0U
#define SPI_I2S_CFGR_CHLEN_Msk                  (0x1U << SPI_I2S_CFGR_CHLEN_Pos)
#define SPI_I2S_CFGR_CHLEN                      SPI_I2S_CFGR_CHLEN_Msk
#define SPI_I2S_CFGR_CHLEN_BIT16                (0U << SPI_I2S_CFGR_CHLEN_Pos)
#define SPI_I2S_CFGR_CHLEN_BIT32                (1U << SPI_I2S_CFGR_CHLEN_Pos)
#define SPI_I2S_CFGR_DATLEN_Pos                 1U
#define SPI_I2S_CFGR_DATLEN_Msk                 (0x3U << SPI_I2S_CFGR_DATLEN_Pos)
#define SPI_I2S_CFGR_DATLEN                     SPI_I2S_CFGR_DATLEN_Msk
#define SPI_I2S_CFGR_DATLEN_BIT16               (0U << SPI_I2S_CFGR_DATLEN_Pos)
#define SPI_I2S_CFGR_DATLEN_BIT24               (1U << SPI_I2S_CFGR_DATLEN_Pos)
#define SPI_I2S_CFGR_DATLEN_BIT32               (2U << SPI_I2S_CFGR_DATLEN_Pos)
#define SPI_I2S_CFGR_CKPOL_Pos                  3U
#define SPI_I2S_CFGR_CKPOL_Msk                  (0x1U << SPI_I2S_CFGR_CKPOL_Pos)
#define SPI_I2S_CFGR_CKPOL                      SPI_I2S_CFGR_CKPOL_Msk
#define SPI_I2S_CFGR_I2SSTD_Pos                 4U
#define SPI_I2S_CFGR_I2SSTD_Msk                 (0x3U << SPI_I2S_CFGR_I2SSTD_Pos)
#define SPI_I2S_CFGR_I2SSTD                     SPI_I2S_CFGR_I2SSTD_Msk
#define SPI_I2S_CFGR_I2SSTD_PHILIPS             (0U << SPI_I2S_CFGR_I2SSTD_Pos)
#define SPI_I2S_CFGR_I2SSTD_MSB                 (1U << SPI_I2S_CFGR_I2SSTD_Pos)
#define SPI_I2S_CFGR_I2SSTD_LSB                 (2U << SPI_I2S_CFGR_I2SSTD_Pos)
#define SPI_I2S_CFGR_I2SSTD_PCM                 (3U << SPI_I2S_CFGR_I2SSTD_Pos)
#define SPI_I2S_CFGR_PCMSYNC_Pos                7U
#define SPI_I2S_CFGR_PCMSYNC_Msk                (0x1U << SPI_I2S_CFGR_PCMSYNC_Pos)
#define SPI_I2S_CFGR_PCMSYNC                    SPI_I2S_CFGR_PCMSYNC_Msk
#define SPI_I2S_CFGR_I2SCFG_Pos                 8U
#define SPI_I2S_CFGR_I2SCFG_Msk                 (0x3U << SPI_I2S_CFGR_I2SCFG_Pos)
#define SPI_I2S_CFGR_I2SCFG                     SPI_I2S_CFGR_I2SCFG_Msk
#define SPI_I2S_CFGR_I2SCFG_SLAVETX             (0U << SPI_I2S_CFGR_I2SCFG_Pos)
#define SPI_I2S_CFGR_I2SCFG_SLAVERX             (1U << SPI_I2S_CFGR_I2SCFG_Pos)
#define SPI_I2S_CFGR_I2SCFG_MASTERTX            (2U << SPI_I2S_CFGR_I2SCFG_Pos)
#define SPI_I2S_CFGR_I2SCFG_MASTERRX            (3U << SPI_I2S_CFGR_I2SCFG_Pos)
#define SPI_I2S_CFGR_I2SE_Pos                   10U
#define SPI_I2S_CFGR_I2SE_Msk                   (0x1U << SPI_I2S_CFGR_I2SE_Pos)
#define SPI_I2S_CFGR_I2SE                       SPI_I2S_CFGR_I2SE_Msk
#define SPI_I2S_CFGR_I2SMOD_Pos                 11U
#define SPI_I2S_CFGR_I2SMOD_Msk                 (0x1U << SPI_I2S_CFGR_I2SMOD_Pos)
#define SPI_I2S_CFGR_I2SMOD                     SPI_I2S_CFGR_I2SMOD_Msk

/* SPI_I2SPR */
#define SPI_I2SPR_I2SDIV_Pos                    0U
#define SPI_I2SPR_I2SDIV_Msk                    (0xFFU << SPI_I2SPR_I2SDIV_Pos)
#define SPI_I2SPR_I2SDIV                        SPI_I2SPR_I2SDIV_Msk
#define SPI_I2SPR_ODD_Pos                       8U
#define SPI_I2SPR_ODD_Msk                       (0x1U << SPI_I2SPR_ODD_Pos)
#define SPI_I2SPR_ODD                           SPI_I2SPR_ODD_Msk
#define SPI_I2SPR_MCKOE_Pos                     9U
#define SPI_I2SPR_MCKOE_Msk                     (0x1U << SPI_I2SPR_MCKOE_Pos)
#define SPI_I2SPR_MCKOE                         SPI_I2SPR_MCKOE_Msk

/* SPI_HSCR */
#define SPI_HSCR_HSRXEN_Pos                     0U
#define SPI_HSCR_HSRXEN_Msk                     (0x1U << SPI_HSCR_HSRXEN_Pos)
#define SPI_HSCR_HSRXEN                         SPI_HSCR_HSRXEN_Msk
#define SPI_HSCR_HSRXEN2_Pos                    2U
#define SPI_HSCR_HSRXEN2_Msk                    (0x1U << SPI_HSCR_HSRXEN2_Pos)
#define SPI_HSCR_HSRXEN2                        SPI_HSCR_HSRXEN2_Msk
#define SPI_HSCR_I2S_WS_SYNC_Pos                3U
#define SPI_HSCR_I2S_WS_SYNC_Msk                (0x1U << SPI_HSCR_I2S_WS_SYNC_Pos)
#define SPI_HSCR_I2S_WS_SYNC                    SPI_HSCR_I2S_WS_SYNC_Msk

/*===========================================================================*/
/* TIMER (v4x7) fields.                                                      */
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
#define ADTM_CTLR2_MMS_Reset                    (0U << ADTM_CTLR2_MMS_Pos)
#define ADTM_CTLR2_MMS_Enable                   (1U << ADTM_CTLR2_MMS_Pos)
#define ADTM_CTLR2_MMS_Update                   (2U << ADTM_CTLR2_MMS_Pos)
#define ADTM_CTLR2_MMS_Compare_Pulse            (3U << ADTM_CTLR2_MMS_Pos)
#define ADTM_CTLR2_MMS_Compare_OC1REF           (4U << ADTM_CTLR2_MMS_Pos)
#define ADTM_CTLR2_MMS_Compare_OC2REF           (5U << ADTM_CTLR2_MMS_Pos)
#define ADTM_CTLR2_MMS_Compare_OC3REF           (6U << ADTM_CTLR2_MMS_Pos)
#define ADTM_CTLR2_MMS_Compare_OC4REF           (7U << ADTM_CTLR2_MMS_Pos)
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
#define ADTM_SMCFGR_ETPS_Div_1                  (0U << ADTM_SMCFGR_ETPS_Pos)
#define ADTM_SMCFGR_ETPS_Div_2                  (1U << ADTM_SMCFGR_ETPS_Pos)
#define ADTM_SMCFGR_ETPS_Div_4                  (2U << ADTM_SMCFGR_ETPS_Pos)
#define ADTM_SMCFGR_ETPS_Div_8                  (3U << ADTM_SMCFGR_ETPS_Pos)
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

/* ADTM_AUX */
#define ADTM_AUX_CAP_ED_CH2_Pos                 0U
#define ADTM_AUX_CAP_ED_CH2_Msk                 (0x1U << ADTM_AUX_CAP_ED_CH2_Pos)
#define ADTM_AUX_CAP_ED_CH2                     ADTM_AUX_CAP_ED_CH2_Msk
#define ADTM_AUX_CAP_ED_CH3_Pos                 1U
#define ADTM_AUX_CAP_ED_CH3_Msk                 (0x1U << ADTM_AUX_CAP_ED_CH3_Pos)
#define ADTM_AUX_CAP_ED_CH3                     ADTM_AUX_CAP_ED_CH3_Msk
#define ADTM_AUX_CAP_ED_CH4_Pos                 2U
#define ADTM_AUX_CAP_ED_CH4_Msk                 (0x1U << ADTM_AUX_CAP_ED_CH4_Pos)
#define ADTM_AUX_CAP_ED_CH4                     ADTM_AUX_CAP_ED_CH4_Msk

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
#define GPTM_CTLR1_DIR_Pos                      4U
#define GPTM_CTLR1_DIR_Msk                      (0x1U << GPTM_CTLR1_DIR_Pos)
#define GPTM_CTLR1_DIR                          GPTM_CTLR1_DIR_Msk
#define GPTM_CTLR1_DIR_Up                       (0U << GPTM_CTLR1_DIR_Pos)
#define GPTM_CTLR1_DIR_Down                     (1U << GPTM_CTLR1_DIR_Pos)
#define GPTM_CTLR1_CMS_Pos                      5U
#define GPTM_CTLR1_CMS_Msk                      (0x3U << GPTM_CTLR1_CMS_Pos)
#define GPTM_CTLR1_CMS                          GPTM_CTLR1_CMS_Msk
#define GPTM_CTLR1_CMS_EDGEALIGNED              (0U << GPTM_CTLR1_CMS_Pos)
#define GPTM_CTLR1_CMS_CENTERALIGNED1           (1U << GPTM_CTLR1_CMS_Pos)
#define GPTM_CTLR1_CMS_CENTERALIGNED2           (2U << GPTM_CTLR1_CMS_Pos)
#define GPTM_CTLR1_CMS_CENTERALIGNED3           (3U << GPTM_CTLR1_CMS_Pos)
#define GPTM_CTLR1_ARPE_Pos                     7U
#define GPTM_CTLR1_ARPE_Msk                     (0x1U << GPTM_CTLR1_ARPE_Pos)
#define GPTM_CTLR1_ARPE                         GPTM_CTLR1_ARPE_Msk
#define GPTM_CTLR1_CKD_Pos                      8U
#define GPTM_CTLR1_CKD_Msk                      (0x3U << GPTM_CTLR1_CKD_Pos)
#define GPTM_CTLR1_CKD                          GPTM_CTLR1_CKD_Msk
#define GPTM_CTLR1_CKD_Div_1                    (0U << GPTM_CTLR1_CKD_Pos)
#define GPTM_CTLR1_CKD_Div_2                    (1U << GPTM_CTLR1_CKD_Pos)
#define GPTM_CTLR1_CKD_Div_4                    (2U << GPTM_CTLR1_CKD_Pos)

/* GPTM_CTLR2 */
#define GPTM_CTLR2_CCPC_Pos                     0U
#define GPTM_CTLR2_CCPC_Msk                     (0x1U << GPTM_CTLR2_CCPC_Pos)
#define GPTM_CTLR2_CCPC                         GPTM_CTLR2_CCPC_Msk
#define GPTM_CTLR2_CCUS_Pos                     2U
#define GPTM_CTLR2_CCUS_Msk                     (0x1U << GPTM_CTLR2_CCUS_Pos)
#define GPTM_CTLR2_CCUS                         GPTM_CTLR2_CCUS_Msk
#define GPTM_CTLR2_CCDS_Pos                     3U
#define GPTM_CTLR2_CCDS_Msk                     (0x1U << GPTM_CTLR2_CCDS_Pos)
#define GPTM_CTLR2_CCDS                         GPTM_CTLR2_CCDS_Msk
#define GPTM_CTLR2_CCDS_ONCOMPARE               (0U << GPTM_CTLR2_CCDS_Pos)
#define GPTM_CTLR2_CCDS_ONUPDATE                (1U << GPTM_CTLR2_CCDS_Pos)
#define GPTM_CTLR2_MMS_Pos                      4U
#define GPTM_CTLR2_MMS_Msk                      (0x7U << GPTM_CTLR2_MMS_Pos)
#define GPTM_CTLR2_MMS                          GPTM_CTLR2_MMS_Msk
#define GPTM_CTLR2_MMS_Reset                    (0U << GPTM_CTLR2_MMS_Pos)
#define GPTM_CTLR2_MMS_Enable                   (1U << GPTM_CTLR2_MMS_Pos)
#define GPTM_CTLR2_MMS_Update                   (2U << GPTM_CTLR2_MMS_Pos)
#define GPTM_CTLR2_MMS_Compare_Pulse            (3U << GPTM_CTLR2_MMS_Pos)
#define GPTM_CTLR2_MMS_Compare_OC1REF           (4U << GPTM_CTLR2_MMS_Pos)
#define GPTM_CTLR2_MMS_Compare_OC2REF           (5U << GPTM_CTLR2_MMS_Pos)
#define GPTM_CTLR2_MMS_Compare_OC3REF           (6U << GPTM_CTLR2_MMS_Pos)
#define GPTM_CTLR2_MMS_Compare_OC4REF           (7U << GPTM_CTLR2_MMS_Pos)
#define GPTM_CTLR2_TI1S_Pos                     7U
#define GPTM_CTLR2_TI1S_Msk                     (0x1U << GPTM_CTLR2_TI1S_Pos)
#define GPTM_CTLR2_TI1S                         GPTM_CTLR2_TI1S_Msk
#define GPTM_CTLR2_OIS_Pos(n)                   (8U + ((n) * 2U))
#define GPTM_CTLR2_OIS_Msk(n)                   (0x1U << GPTM_CTLR2_OIS_Pos(n))
#define GPTM_CTLR2_OISN_Pos(n)                  (9U + ((n) * 2U))
#define GPTM_CTLR2_OISN_Msk(n)                  (0x1U << GPTM_CTLR2_OISN_Pos(n))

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
#define GPTM_SMCFGR_ETPS_Div_1                  (0U << GPTM_SMCFGR_ETPS_Pos)
#define GPTM_SMCFGR_ETPS_Div_2                  (1U << GPTM_SMCFGR_ETPS_Pos)
#define GPTM_SMCFGR_ETPS_Div_4                  (2U << GPTM_SMCFGR_ETPS_Pos)
#define GPTM_SMCFGR_ETPS_Div_8                  (3U << GPTM_SMCFGR_ETPS_Pos)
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
#define GPTM_DMAINTENR_CCIE_Pos(n)              (1U + ((n) * 1U))
#define GPTM_DMAINTENR_CCIE_Msk(n)              (0x1U << GPTM_DMAINTENR_CCIE_Pos(n))
#define GPTM_DMAINTENR_COMIE_Pos                5U
#define GPTM_DMAINTENR_COMIE_Msk                (0x1U << GPTM_DMAINTENR_COMIE_Pos)
#define GPTM_DMAINTENR_COMIE                    GPTM_DMAINTENR_COMIE_Msk
#define GPTM_DMAINTENR_TIE_Pos                  6U
#define GPTM_DMAINTENR_TIE_Msk                  (0x1U << GPTM_DMAINTENR_TIE_Pos)
#define GPTM_DMAINTENR_TIE                      GPTM_DMAINTENR_TIE_Msk
#define GPTM_DMAINTENR_BIE_Pos                  7U
#define GPTM_DMAINTENR_BIE_Msk                  (0x1U << GPTM_DMAINTENR_BIE_Pos)
#define GPTM_DMAINTENR_BIE                      GPTM_DMAINTENR_BIE_Msk
#define GPTM_DMAINTENR_UDE_Pos                  8U
#define GPTM_DMAINTENR_UDE_Msk                  (0x1U << GPTM_DMAINTENR_UDE_Pos)
#define GPTM_DMAINTENR_UDE                      GPTM_DMAINTENR_UDE_Msk
#define GPTM_DMAINTENR_CCDE_Pos(n)              (9U + ((n) * 1U))
#define GPTM_DMAINTENR_CCDE_Msk(n)              (0x1U << GPTM_DMAINTENR_CCDE_Pos(n))
#define GPTM_DMAINTENR_COMDE_Pos                13U
#define GPTM_DMAINTENR_COMDE_Msk                (0x1U << GPTM_DMAINTENR_COMDE_Pos)
#define GPTM_DMAINTENR_COMDE                    GPTM_DMAINTENR_COMDE_Msk
#define GPTM_DMAINTENR_TDE_Pos                  14U
#define GPTM_DMAINTENR_TDE_Msk                  (0x1U << GPTM_DMAINTENR_TDE_Pos)
#define GPTM_DMAINTENR_TDE                      GPTM_DMAINTENR_TDE_Msk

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
#define GPTM_SWEVGR_COMG_Pos                    5U
#define GPTM_SWEVGR_COMG_Msk                    (0x1U << GPTM_SWEVGR_COMG_Pos)
#define GPTM_SWEVGR_COMG                        GPTM_SWEVGR_COMG_Msk
#define GPTM_SWEVGR_TG_Pos                      6U
#define GPTM_SWEVGR_TG_Msk                      (0x1U << GPTM_SWEVGR_TG_Pos)
#define GPTM_SWEVGR_TG                          GPTM_SWEVGR_TG_Msk
#define GPTM_SWEVGR_BG_Pos                      7U
#define GPTM_SWEVGR_BG_Msk                      (0x1U << GPTM_SWEVGR_BG_Pos)
#define GPTM_SWEVGR_BG                          GPTM_SWEVGR_BG_Msk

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
#define GPTM_CCER_CCNE_Pos(n)                   (2U + ((n) * 4U))
#define GPTM_CCER_CCNE_Msk(n)                   (0x1U << GPTM_CCER_CCNE_Pos(n))
#define GPTM_CCER_CCNP_Pos(n)                   (3U + ((n) * 4U))
#define GPTM_CCER_CCNP_Msk(n)                   (0x1U << GPTM_CCER_CCNP_Pos(n))

/* GPTM_DMACFGR */
#define GPTM_DMACFGR_DBA_Pos                    0U
#define GPTM_DMACFGR_DBA_Msk                    (0x1FU << GPTM_DMACFGR_DBA_Pos)
#define GPTM_DMACFGR_DBA                        GPTM_DMACFGR_DBA_Msk
#define GPTM_DMACFGR_DBL_Pos                    8U
#define GPTM_DMACFGR_DBL_Msk                    (0x1FU << GPTM_DMACFGR_DBL_Pos)
#define GPTM_DMACFGR_DBL                        GPTM_DMACFGR_DBL_Msk

/* GPTM_DMAADR */
#define GPTM_DMAADR_DMAADR_Pos                  0U
#define GPTM_DMAADR_DMAADR_Msk                  (0xFFFFU << GPTM_DMAADR_DMAADR_Pos)
#define GPTM_DMAADR_DMAADR                      GPTM_DMAADR_DMAADR_Msk

/* GPTM_AUX */
#define GPTM_AUX_CAP_ED_CH2_Pos                 0U
#define GPTM_AUX_CAP_ED_CH2_Msk                 (0x1U << GPTM_AUX_CAP_ED_CH2_Pos)
#define GPTM_AUX_CAP_ED_CH2                     GPTM_AUX_CAP_ED_CH2_Msk
#define GPTM_AUX_CAP_ED_CH3_Pos                 1U
#define GPTM_AUX_CAP_ED_CH3_Msk                 (0x1U << GPTM_AUX_CAP_ED_CH3_Pos)
#define GPTM_AUX_CAP_ED_CH3                     GPTM_AUX_CAP_ED_CH3_Msk
#define GPTM_AUX_CAP_ED_CH4_Pos                 2U
#define GPTM_AUX_CAP_ED_CH4_Msk                 (0x1U << GPTM_AUX_CAP_ED_CH4_Pos)
#define GPTM_AUX_CAP_ED_CH4                     GPTM_AUX_CAP_ED_CH4_Msk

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
#define GPTM32_CTLR1_URS_ANYEVENT               (0U << GPTM32_CTLR1_URS_Pos)
#define GPTM32_CTLR1_URS_COUNTERONLY            (1U << GPTM32_CTLR1_URS_Pos)
#define GPTM32_CTLR1_OPM_Pos                    3U
#define GPTM32_CTLR1_OPM_Msk                    (0x1U << GPTM32_CTLR1_OPM_Pos)
#define GPTM32_CTLR1_OPM                        GPTM32_CTLR1_OPM_Msk
#define GPTM32_CTLR1_DIR_Pos                    4U
#define GPTM32_CTLR1_DIR_Msk                    (0x1U << GPTM32_CTLR1_DIR_Pos)
#define GPTM32_CTLR1_DIR                        GPTM32_CTLR1_DIR_Msk
#define GPTM32_CTLR1_DIR_Up                     (0U << GPTM32_CTLR1_DIR_Pos)
#define GPTM32_CTLR1_DIR_Down                   (1U << GPTM32_CTLR1_DIR_Pos)
#define GPTM32_CTLR1_CMS_Pos                    5U
#define GPTM32_CTLR1_CMS_Msk                    (0x3U << GPTM32_CTLR1_CMS_Pos)
#define GPTM32_CTLR1_CMS                        GPTM32_CTLR1_CMS_Msk
#define GPTM32_CTLR1_CMS_EDGEALIGNED            (0U << GPTM32_CTLR1_CMS_Pos)
#define GPTM32_CTLR1_CMS_CENTERALIGNED1         (1U << GPTM32_CTLR1_CMS_Pos)
#define GPTM32_CTLR1_CMS_CENTERALIGNED2         (2U << GPTM32_CTLR1_CMS_Pos)
#define GPTM32_CTLR1_CMS_CENTERALIGNED3         (3U << GPTM32_CTLR1_CMS_Pos)
#define GPTM32_CTLR1_ARPE_Pos                   7U
#define GPTM32_CTLR1_ARPE_Msk                   (0x1U << GPTM32_CTLR1_ARPE_Pos)
#define GPTM32_CTLR1_ARPE                       GPTM32_CTLR1_ARPE_Msk
#define GPTM32_CTLR1_CKD_Pos                    8U
#define GPTM32_CTLR1_CKD_Msk                    (0x3U << GPTM32_CTLR1_CKD_Pos)
#define GPTM32_CTLR1_CKD                        GPTM32_CTLR1_CKD_Msk
#define GPTM32_CTLR1_CKD_Div_1                  (0U << GPTM32_CTLR1_CKD_Pos)
#define GPTM32_CTLR1_CKD_Div_2                  (1U << GPTM32_CTLR1_CKD_Pos)
#define GPTM32_CTLR1_CKD_Div_4                  (2U << GPTM32_CTLR1_CKD_Pos)

/* GPTM32_CTLR2 */
#define GPTM32_CTLR2_CCPC_Pos                   0U
#define GPTM32_CTLR2_CCPC_Msk                   (0x1U << GPTM32_CTLR2_CCPC_Pos)
#define GPTM32_CTLR2_CCPC                       GPTM32_CTLR2_CCPC_Msk
#define GPTM32_CTLR2_CCUS_Pos                   2U
#define GPTM32_CTLR2_CCUS_Msk                   (0x1U << GPTM32_CTLR2_CCUS_Pos)
#define GPTM32_CTLR2_CCUS                       GPTM32_CTLR2_CCUS_Msk
#define GPTM32_CTLR2_CCDS_Pos                   3U
#define GPTM32_CTLR2_CCDS_Msk                   (0x1U << GPTM32_CTLR2_CCDS_Pos)
#define GPTM32_CTLR2_CCDS                       GPTM32_CTLR2_CCDS_Msk
#define GPTM32_CTLR2_CCDS_ONCOMPARE             (0U << GPTM32_CTLR2_CCDS_Pos)
#define GPTM32_CTLR2_CCDS_ONUPDATE              (1U << GPTM32_CTLR2_CCDS_Pos)
#define GPTM32_CTLR2_MMS_Pos                    4U
#define GPTM32_CTLR2_MMS_Msk                    (0x7U << GPTM32_CTLR2_MMS_Pos)
#define GPTM32_CTLR2_MMS                        GPTM32_CTLR2_MMS_Msk
#define GPTM32_CTLR2_MMS_Reset                  (0U << GPTM32_CTLR2_MMS_Pos)
#define GPTM32_CTLR2_MMS_Enable                 (1U << GPTM32_CTLR2_MMS_Pos)
#define GPTM32_CTLR2_MMS_Update                 (2U << GPTM32_CTLR2_MMS_Pos)
#define GPTM32_CTLR2_MMS_Compare_Pulse          (3U << GPTM32_CTLR2_MMS_Pos)
#define GPTM32_CTLR2_MMS_Compare_OC1REF         (4U << GPTM32_CTLR2_MMS_Pos)
#define GPTM32_CTLR2_MMS_Compare_OC2REF         (5U << GPTM32_CTLR2_MMS_Pos)
#define GPTM32_CTLR2_MMS_Compare_OC3REF         (6U << GPTM32_CTLR2_MMS_Pos)
#define GPTM32_CTLR2_MMS_Compare_OC4REF         (7U << GPTM32_CTLR2_MMS_Pos)
#define GPTM32_CTLR2_TI1S_Pos                   7U
#define GPTM32_CTLR2_TI1S_Msk                   (0x1U << GPTM32_CTLR2_TI1S_Pos)
#define GPTM32_CTLR2_TI1S                       GPTM32_CTLR2_TI1S_Msk
#define GPTM32_CTLR2_OIS_Pos(n)                 (8U + ((n) * 2U))
#define GPTM32_CTLR2_OIS_Msk(n)                 (0x1U << GPTM32_CTLR2_OIS_Pos(n))
#define GPTM32_CTLR2_OISN_Pos(n)                (9U + ((n) * 2U))
#define GPTM32_CTLR2_OISN_Msk(n)                (0x1U << GPTM32_CTLR2_OISN_Pos(n))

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
#define GPTM32_SMCFGR_ETPS_Div_1                (0U << GPTM32_SMCFGR_ETPS_Pos)
#define GPTM32_SMCFGR_ETPS_Div_2                (1U << GPTM32_SMCFGR_ETPS_Pos)
#define GPTM32_SMCFGR_ETPS_Div_4                (2U << GPTM32_SMCFGR_ETPS_Pos)
#define GPTM32_SMCFGR_ETPS_Div_8                (3U << GPTM32_SMCFGR_ETPS_Pos)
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
#define GPTM32_DMAINTENR_CCIE_Pos(n)            (1U + ((n) * 1U))
#define GPTM32_DMAINTENR_CCIE_Msk(n)            (0x1U << GPTM32_DMAINTENR_CCIE_Pos(n))
#define GPTM32_DMAINTENR_COMIE_Pos              5U
#define GPTM32_DMAINTENR_COMIE_Msk              (0x1U << GPTM32_DMAINTENR_COMIE_Pos)
#define GPTM32_DMAINTENR_COMIE                  GPTM32_DMAINTENR_COMIE_Msk
#define GPTM32_DMAINTENR_TIE_Pos                6U
#define GPTM32_DMAINTENR_TIE_Msk                (0x1U << GPTM32_DMAINTENR_TIE_Pos)
#define GPTM32_DMAINTENR_TIE                    GPTM32_DMAINTENR_TIE_Msk
#define GPTM32_DMAINTENR_BIE_Pos                7U
#define GPTM32_DMAINTENR_BIE_Msk                (0x1U << GPTM32_DMAINTENR_BIE_Pos)
#define GPTM32_DMAINTENR_BIE                    GPTM32_DMAINTENR_BIE_Msk
#define GPTM32_DMAINTENR_UDE_Pos                8U
#define GPTM32_DMAINTENR_UDE_Msk                (0x1U << GPTM32_DMAINTENR_UDE_Pos)
#define GPTM32_DMAINTENR_UDE                    GPTM32_DMAINTENR_UDE_Msk
#define GPTM32_DMAINTENR_CCDE_Pos(n)            (9U + ((n) * 1U))
#define GPTM32_DMAINTENR_CCDE_Msk(n)            (0x1U << GPTM32_DMAINTENR_CCDE_Pos(n))
#define GPTM32_DMAINTENR_COMDE_Pos              13U
#define GPTM32_DMAINTENR_COMDE_Msk              (0x1U << GPTM32_DMAINTENR_COMDE_Pos)
#define GPTM32_DMAINTENR_COMDE                  GPTM32_DMAINTENR_COMDE_Msk
#define GPTM32_DMAINTENR_TDE_Pos                14U
#define GPTM32_DMAINTENR_TDE_Msk                (0x1U << GPTM32_DMAINTENR_TDE_Pos)
#define GPTM32_DMAINTENR_TDE                    GPTM32_DMAINTENR_TDE_Msk

/* GPTM32_INTFR */
#define GPTM32_INTFR_UIF_Pos                    0U
#define GPTM32_INTFR_UIF_Msk                    (0x1U << GPTM32_INTFR_UIF_Pos)
#define GPTM32_INTFR_UIF                        GPTM32_INTFR_UIF_Msk
#define GPTM32_INTFR_CCIF_Pos(n)                (1U + ((n) * 1U))
#define GPTM32_INTFR_CCIF_Msk(n)                (0x1U << GPTM32_INTFR_CCIF_Pos(n))
#define GPTM32_INTFR_COMIF_Pos                  5U
#define GPTM32_INTFR_COMIF_Msk                  (0x1U << GPTM32_INTFR_COMIF_Pos)
#define GPTM32_INTFR_COMIF                      GPTM32_INTFR_COMIF_Msk
#define GPTM32_INTFR_TIF_Pos                    6U
#define GPTM32_INTFR_TIF_Msk                    (0x1U << GPTM32_INTFR_TIF_Pos)
#define GPTM32_INTFR_TIF                        GPTM32_INTFR_TIF_Msk
#define GPTM32_INTFR_BIF_Pos                    7U
#define GPTM32_INTFR_BIF_Msk                    (0x1U << GPTM32_INTFR_BIF_Pos)
#define GPTM32_INTFR_BIF                        GPTM32_INTFR_BIF_Msk
#define GPTM32_INTFR_CCOF_Pos(n)                (9U + ((n) * 1U))
#define GPTM32_INTFR_CCOF_Msk(n)                (0x1U << GPTM32_INTFR_CCOF_Pos(n))

/* GPTM32_SWEVGR */
#define GPTM32_SWEVGR_UG_Pos                    0U
#define GPTM32_SWEVGR_UG_Msk                    (0x1U << GPTM32_SWEVGR_UG_Pos)
#define GPTM32_SWEVGR_UG                        GPTM32_SWEVGR_UG_Msk
#define GPTM32_SWEVGR_CCG_Pos(n)                (1U + ((n) * 1U))
#define GPTM32_SWEVGR_CCG_Msk(n)                (0x1U << GPTM32_SWEVGR_CCG_Pos(n))
#define GPTM32_SWEVGR_COMG_Pos                  5U
#define GPTM32_SWEVGR_COMG_Msk                  (0x1U << GPTM32_SWEVGR_COMG_Pos)
#define GPTM32_SWEVGR_COMG                      GPTM32_SWEVGR_COMG_Msk
#define GPTM32_SWEVGR_TG_Pos                    6U
#define GPTM32_SWEVGR_TG_Msk                    (0x1U << GPTM32_SWEVGR_TG_Pos)
#define GPTM32_SWEVGR_TG                        GPTM32_SWEVGR_TG_Msk
#define GPTM32_SWEVGR_BG_Pos                    7U
#define GPTM32_SWEVGR_BG_Msk                    (0x1U << GPTM32_SWEVGR_BG_Pos)
#define GPTM32_SWEVGR_BG                        GPTM32_SWEVGR_BG_Msk

/* GPTM32_CHCTLR_Input */
#define GPTM32_CHCTLR_Input_CCS_Pos(n)          (0U + ((n) * 8U))
#define GPTM32_CHCTLR_Input_CCS_Msk(n)          (0x3U << GPTM32_CHCTLR_Input_CCS_Pos(n))
#define GPTM32_CHCTLR_Input_ICPSC_Pos(n)        (2U + ((n) * 8U))
#define GPTM32_CHCTLR_Input_ICPSC_Msk(n)        (0x3U << GPTM32_CHCTLR_Input_ICPSC_Pos(n))
#define GPTM32_CHCTLR_Input_ICF_Pos(n)          (4U + ((n) * 8U))
#define GPTM32_CHCTLR_Input_ICF_Msk(n)          (0xFU << GPTM32_CHCTLR_Input_ICF_Pos(n))

/* GPTM32_CHCTLR_Output */
#define GPTM32_CHCTLR_Output_CCS_Pos(n)         (0U + ((n) * 8U))
#define GPTM32_CHCTLR_Output_CCS_Msk(n)         (0x3U << GPTM32_CHCTLR_Output_CCS_Pos(n))
#define GPTM32_CHCTLR_Output_IOCFE_Pos(n)       (2U + ((n) * 8U))
#define GPTM32_CHCTLR_Output_IOCFE_Msk(n)       (0x1U << GPTM32_CHCTLR_Output_IOCFE_Pos(n))
#define GPTM32_CHCTLR_Output_OCPE_Pos(n)        (3U + ((n) * 8U))
#define GPTM32_CHCTLR_Output_OCPE_Msk(n)        (0x1U << GPTM32_CHCTLR_Output_OCPE_Pos(n))
#define GPTM32_CHCTLR_Output_OCM_Pos(n)         (4U + ((n) * 8U))
#define GPTM32_CHCTLR_Output_OCM_Msk(n)         (0x7U << GPTM32_CHCTLR_Output_OCM_Pos(n))
#define GPTM32_CHCTLR_Output_OCCE_Pos(n)        (7U + ((n) * 8U))
#define GPTM32_CHCTLR_Output_OCCE_Msk(n)        (0x1U << GPTM32_CHCTLR_Output_OCCE_Pos(n))

/* GPTM32_CCER */
#define GPTM32_CCER_CCE_Pos(n)                  (0U + ((n) * 4U))
#define GPTM32_CCER_CCE_Msk(n)                  (0x1U << GPTM32_CCER_CCE_Pos(n))
#define GPTM32_CCER_CCP_Pos(n)                  (1U + ((n) * 4U))
#define GPTM32_CCER_CCP_Msk(n)                  (0x1U << GPTM32_CCER_CCP_Pos(n))
#define GPTM32_CCER_CCNE_Pos(n)                 (2U + ((n) * 4U))
#define GPTM32_CCER_CCNE_Msk(n)                 (0x1U << GPTM32_CCER_CCNE_Pos(n))
#define GPTM32_CCER_CCNP_Pos(n)                 (3U + ((n) * 4U))
#define GPTM32_CCER_CCNP_Msk(n)                 (0x1U << GPTM32_CCER_CCNP_Pos(n))

/* GPTM32_DMACFGR */
#define GPTM32_DMACFGR_DBA_Pos                  0U
#define GPTM32_DMACFGR_DBA_Msk                  (0x1FU << GPTM32_DMACFGR_DBA_Pos)
#define GPTM32_DMACFGR_DBA                      GPTM32_DMACFGR_DBA_Msk
#define GPTM32_DMACFGR_DBL_Pos                  8U
#define GPTM32_DMACFGR_DBL_Msk                  (0x1FU << GPTM32_DMACFGR_DBL_Pos)
#define GPTM32_DMACFGR_DBL                      GPTM32_DMACFGR_DBL_Msk

/* GPTM32_DMAADR */
#define GPTM32_DMAADR_DMAADR_Pos                0U
#define GPTM32_DMAADR_DMAADR_Msk                (0xFFFFU << GPTM32_DMAADR_DMAADR_Pos)
#define GPTM32_DMAADR_DMAADR                    GPTM32_DMAADR_DMAADR_Msk

/* GPTM32_AUX */
#define GPTM32_AUX_CAP_ED_CH2_Pos               0U
#define GPTM32_AUX_CAP_ED_CH2_Msk               (0x1U << GPTM32_AUX_CAP_ED_CH2_Pos)
#define GPTM32_AUX_CAP_ED_CH2                   GPTM32_AUX_CAP_ED_CH2_Msk
#define GPTM32_AUX_CAP_ED_CH3_Pos               1U
#define GPTM32_AUX_CAP_ED_CH3_Msk               (0x1U << GPTM32_AUX_CAP_ED_CH3_Pos)
#define GPTM32_AUX_CAP_ED_CH3                   GPTM32_AUX_CAP_ED_CH3_Msk
#define GPTM32_AUX_CAP_ED_CH4_Pos               2U
#define GPTM32_AUX_CAP_ED_CH4_Msk               (0x1U << GPTM32_AUX_CAP_ED_CH4_Pos)
#define GPTM32_AUX_CAP_ED_CH4                   GPTM32_AUX_CAP_ED_CH4_Msk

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
#define BCTM_CTLR1_DIR_Pos                      4U
#define BCTM_CTLR1_DIR_Msk                      (0x1U << BCTM_CTLR1_DIR_Pos)
#define BCTM_CTLR1_DIR                          BCTM_CTLR1_DIR_Msk
#define BCTM_CTLR1_DIR_Up                       (0U << BCTM_CTLR1_DIR_Pos)
#define BCTM_CTLR1_DIR_Down                     (1U << BCTM_CTLR1_DIR_Pos)
#define BCTM_CTLR1_CMS_Pos                      5U
#define BCTM_CTLR1_CMS_Msk                      (0x3U << BCTM_CTLR1_CMS_Pos)
#define BCTM_CTLR1_CMS                          BCTM_CTLR1_CMS_Msk
#define BCTM_CTLR1_CMS_EDGEALIGNED              (0U << BCTM_CTLR1_CMS_Pos)
#define BCTM_CTLR1_CMS_CENTERALIGNED1           (1U << BCTM_CTLR1_CMS_Pos)
#define BCTM_CTLR1_CMS_CENTERALIGNED2           (2U << BCTM_CTLR1_CMS_Pos)
#define BCTM_CTLR1_CMS_CENTERALIGNED3           (3U << BCTM_CTLR1_CMS_Pos)
#define BCTM_CTLR1_ARPE_Pos                     7U
#define BCTM_CTLR1_ARPE_Msk                     (0x1U << BCTM_CTLR1_ARPE_Pos)
#define BCTM_CTLR1_ARPE                         BCTM_CTLR1_ARPE_Msk
#define BCTM_CTLR1_CKD_Pos                      8U
#define BCTM_CTLR1_CKD_Msk                      (0x3U << BCTM_CTLR1_CKD_Pos)
#define BCTM_CTLR1_CKD                          BCTM_CTLR1_CKD_Msk
#define BCTM_CTLR1_CKD_Div_1                    (0U << BCTM_CTLR1_CKD_Pos)
#define BCTM_CTLR1_CKD_Div_2                    (1U << BCTM_CTLR1_CKD_Pos)
#define BCTM_CTLR1_CKD_Div_4                    (2U << BCTM_CTLR1_CKD_Pos)

/* BCTM_CTLR2 */
#define BCTM_CTLR2_CCPC_Pos                     0U
#define BCTM_CTLR2_CCPC_Msk                     (0x1U << BCTM_CTLR2_CCPC_Pos)
#define BCTM_CTLR2_CCPC                         BCTM_CTLR2_CCPC_Msk
#define BCTM_CTLR2_CCUS_Pos                     2U
#define BCTM_CTLR2_CCUS_Msk                     (0x1U << BCTM_CTLR2_CCUS_Pos)
#define BCTM_CTLR2_CCUS                         BCTM_CTLR2_CCUS_Msk
#define BCTM_CTLR2_CCDS_Pos                     3U
#define BCTM_CTLR2_CCDS_Msk                     (0x1U << BCTM_CTLR2_CCDS_Pos)
#define BCTM_CTLR2_CCDS                         BCTM_CTLR2_CCDS_Msk
#define BCTM_CTLR2_CCDS_ONCOMPARE               (0U << BCTM_CTLR2_CCDS_Pos)
#define BCTM_CTLR2_CCDS_ONUPDATE                (1U << BCTM_CTLR2_CCDS_Pos)
#define BCTM_CTLR2_MMS_Pos                      4U
#define BCTM_CTLR2_MMS_Msk                      (0x7U << BCTM_CTLR2_MMS_Pos)
#define BCTM_CTLR2_MMS                          BCTM_CTLR2_MMS_Msk
#define BCTM_CTLR2_MMS_Reset                    (0U << BCTM_CTLR2_MMS_Pos)
#define BCTM_CTLR2_MMS_Enable                   (1U << BCTM_CTLR2_MMS_Pos)
#define BCTM_CTLR2_MMS_Update                   (2U << BCTM_CTLR2_MMS_Pos)
#define BCTM_CTLR2_MMS_Compare_Pulse            (3U << BCTM_CTLR2_MMS_Pos)
#define BCTM_CTLR2_MMS_Compare_OC1REF           (4U << BCTM_CTLR2_MMS_Pos)
#define BCTM_CTLR2_MMS_Compare_OC2REF           (5U << BCTM_CTLR2_MMS_Pos)
#define BCTM_CTLR2_MMS_Compare_OC3REF           (6U << BCTM_CTLR2_MMS_Pos)
#define BCTM_CTLR2_MMS_Compare_OC4REF           (7U << BCTM_CTLR2_MMS_Pos)
#define BCTM_CTLR2_TI1S_Pos                     7U
#define BCTM_CTLR2_TI1S_Msk                     (0x1U << BCTM_CTLR2_TI1S_Pos)
#define BCTM_CTLR2_TI1S                         BCTM_CTLR2_TI1S_Msk
#define BCTM_CTLR2_OIS_Pos(n)                   (8U + ((n) * 2U))
#define BCTM_CTLR2_OIS_Msk(n)                   (0x1U << BCTM_CTLR2_OIS_Pos(n))
#define BCTM_CTLR2_OISN_Pos(n)                  (9U + ((n) * 2U))
#define BCTM_CTLR2_OISN_Msk(n)                  (0x1U << BCTM_CTLR2_OISN_Pos(n))

/* BCTM_DMAINTENR */
#define BCTM_DMAINTENR_UIE_Pos                  0U
#define BCTM_DMAINTENR_UIE_Msk                  (0x1U << BCTM_DMAINTENR_UIE_Pos)
#define BCTM_DMAINTENR_UIE                      BCTM_DMAINTENR_UIE_Msk
#define BCTM_DMAINTENR_CCIE_Pos(n)              (1U + ((n) * 1U))
#define BCTM_DMAINTENR_CCIE_Msk(n)              (0x1U << BCTM_DMAINTENR_CCIE_Pos(n))
#define BCTM_DMAINTENR_COMIE_Pos                5U
#define BCTM_DMAINTENR_COMIE_Msk                (0x1U << BCTM_DMAINTENR_COMIE_Pos)
#define BCTM_DMAINTENR_COMIE                    BCTM_DMAINTENR_COMIE_Msk
#define BCTM_DMAINTENR_TIE_Pos                  6U
#define BCTM_DMAINTENR_TIE_Msk                  (0x1U << BCTM_DMAINTENR_TIE_Pos)
#define BCTM_DMAINTENR_TIE                      BCTM_DMAINTENR_TIE_Msk
#define BCTM_DMAINTENR_BIE_Pos                  7U
#define BCTM_DMAINTENR_BIE_Msk                  (0x1U << BCTM_DMAINTENR_BIE_Pos)
#define BCTM_DMAINTENR_BIE                      BCTM_DMAINTENR_BIE_Msk
#define BCTM_DMAINTENR_UDE_Pos                  8U
#define BCTM_DMAINTENR_UDE_Msk                  (0x1U << BCTM_DMAINTENR_UDE_Pos)
#define BCTM_DMAINTENR_UDE                      BCTM_DMAINTENR_UDE_Msk
#define BCTM_DMAINTENR_CCDE_Pos(n)              (9U + ((n) * 1U))
#define BCTM_DMAINTENR_CCDE_Msk(n)              (0x1U << BCTM_DMAINTENR_CCDE_Pos(n))
#define BCTM_DMAINTENR_COMDE_Pos                13U
#define BCTM_DMAINTENR_COMDE_Msk                (0x1U << BCTM_DMAINTENR_COMDE_Pos)
#define BCTM_DMAINTENR_COMDE                    BCTM_DMAINTENR_COMDE_Msk
#define BCTM_DMAINTENR_TDE_Pos                  14U
#define BCTM_DMAINTENR_TDE_Msk                  (0x1U << BCTM_DMAINTENR_TDE_Pos)
#define BCTM_DMAINTENR_TDE                      BCTM_DMAINTENR_TDE_Msk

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
#define BCTM_SWEVGR_COMG_Pos                    5U
#define BCTM_SWEVGR_COMG_Msk                    (0x1U << BCTM_SWEVGR_COMG_Pos)
#define BCTM_SWEVGR_COMG                        BCTM_SWEVGR_COMG_Msk
#define BCTM_SWEVGR_TG_Pos                      6U
#define BCTM_SWEVGR_TG_Msk                      (0x1U << BCTM_SWEVGR_TG_Pos)
#define BCTM_SWEVGR_TG                          BCTM_SWEVGR_TG_Msk
#define BCTM_SWEVGR_BG_Pos                      7U
#define BCTM_SWEVGR_BG_Msk                      (0x1U << BCTM_SWEVGR_BG_Pos)
#define BCTM_SWEVGR_BG                          BCTM_SWEVGR_BG_Msk

/*===========================================================================*/
/* USART (v4x7) fields.                                                      */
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
#define USART_STATR_RX_BUSY_Pos                 10U
#define USART_STATR_RX_BUSY_Msk                 (0x1U << USART_STATR_RX_BUSY_Pos)
#define USART_STATR_RX_BUSY                     USART_STATR_RX_BUSY_Msk
#define USART_STATR_MS_ERR_Pos                  11U
#define USART_STATR_MS_ERR_Msk                  (0x1U << USART_STATR_MS_ERR_Pos)
#define USART_STATR_MS_ERR                      USART_STATR_MS_ERR_Msk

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
#define USART_CTLR1_M_EXT_Pos                   14U
#define USART_CTLR1_M_EXT_Msk                   (0x3U << USART_CTLR1_M_EXT_Pos)
#define USART_CTLR1_M_EXT                       USART_CTLR1_M_EXT_Msk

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

/* USART_CTLR4 */
#define USART_CTLR4_MS_ERRIE_Pos                1U
#define USART_CTLR4_MS_ERRIE_Msk                (0x1U << USART_CTLR4_MS_ERRIE_Pos)
#define USART_CTLR4_MS_ERRIE                    USART_CTLR4_MS_ERRIE_Msk
#define USART_CTLR4_CHECK_SEL_Pos               2U
#define USART_CTLR4_CHECK_SEL_Msk               (0x3U << USART_CTLR4_CHECK_SEL_Pos)
#define USART_CTLR4_CHECK_SEL                   USART_CTLR4_CHECK_SEL_Msk

/*===========================================================================*/
/* USBHS (v4x7) fields.                                                      */
/*===========================================================================*/

/* USB_USB_CTRL */
#define USB_USB_CTRL_UD_RST_LINK_Pos            0U
#define USB_USB_CTRL_UD_RST_LINK_Msk            (0x1U << USB_USB_CTRL_UD_RST_LINK_Pos)
#define USB_USB_CTRL_UD_RST_LINK                USB_USB_CTRL_UD_RST_LINK_Msk
#define USB_USB_CTRL_UD_RST_SIE_Pos             1U
#define USB_USB_CTRL_UD_RST_SIE_Msk             (0x1U << USB_USB_CTRL_UD_RST_SIE_Pos)
#define USB_USB_CTRL_UD_RST_SIE                 USB_USB_CTRL_UD_RST_SIE_Msk
#define USB_USB_CTRL_UD_CLR_ALL_Pos             2U
#define USB_USB_CTRL_UD_CLR_ALL_Msk             (0x1U << USB_USB_CTRL_UD_CLR_ALL_Pos)
#define USB_USB_CTRL_UD_CLR_ALL                 USB_USB_CTRL_UD_CLR_ALL_Msk
#define USB_USB_CTRL_UD_PHY_SUSPENDM_Pos        3U
#define USB_USB_CTRL_UD_PHY_SUSPENDM_Msk        (0x1U << USB_USB_CTRL_UD_PHY_SUSPENDM_Pos)
#define USB_USB_CTRL_UD_PHY_SUSPENDM            USB_USB_CTRL_UD_PHY_SUSPENDM_Msk
#define USB_USB_CTRL_UD_DMA_EN_Pos              4U
#define USB_USB_CTRL_UD_DMA_EN_Msk              (0x1U << USB_USB_CTRL_UD_DMA_EN_Pos)
#define USB_USB_CTRL_UD_DMA_EN                  USB_USB_CTRL_UD_DMA_EN_Msk
#define USB_USB_CTRL_UD_DEV_EN_Pos              5U
#define USB_USB_CTRL_UD_DEV_EN_Msk              (0x1U << USB_USB_CTRL_UD_DEV_EN_Pos)
#define USB_USB_CTRL_UD_DEV_EN                  USB_USB_CTRL_UD_DEV_EN_Msk
#define USB_USB_CTRL_UD_LPM_EN_Pos              7U
#define USB_USB_CTRL_UD_LPM_EN_Msk              (0x1U << USB_USB_CTRL_UD_LPM_EN_Pos)
#define USB_USB_CTRL_UD_LPM_EN                  USB_USB_CTRL_UD_LPM_EN_Msk

/* USB_USB_BASE_MODE */
#define USB_USB_BASE_MODE_UD_SPEED_TYPE_Pos     0U
#define USB_USB_BASE_MODE_UD_SPEED_TYPE_Msk     (0x3U << USB_USB_BASE_MODE_UD_SPEED_TYPE_Pos)
#define USB_USB_BASE_MODE_UD_SPEED_TYPE         USB_USB_BASE_MODE_UD_SPEED_TYPE_Msk

/* USB_USB_INT_EN */
#define USB_USB_INT_EN_UDIE_BUS_RST_Pos         0U
#define USB_USB_INT_EN_UDIE_BUS_RST_Msk         (0x1U << USB_USB_INT_EN_UDIE_BUS_RST_Pos)
#define USB_USB_INT_EN_UDIE_BUS_RST             USB_USB_INT_EN_UDIE_BUS_RST_Msk
#define USB_USB_INT_EN_UDIE_SUSPEND_Pos         1U
#define USB_USB_INT_EN_UDIE_SUSPEND_Msk         (0x1U << USB_USB_INT_EN_UDIE_SUSPEND_Pos)
#define USB_USB_INT_EN_UDIE_SUSPEND             USB_USB_INT_EN_UDIE_SUSPEND_Msk
#define USB_USB_INT_EN_UDIE_BUS_SLEEP_Pos       2U
#define USB_USB_INT_EN_UDIE_BUS_SLEEP_Msk       (0x1U << USB_USB_INT_EN_UDIE_BUS_SLEEP_Pos)
#define USB_USB_INT_EN_UDIE_BUS_SLEEP           USB_USB_INT_EN_UDIE_BUS_SLEEP_Msk
#define USB_USB_INT_EN_UDIE_LPM_ACT_Pos         3U
#define USB_USB_INT_EN_UDIE_LPM_ACT_Msk         (0x1U << USB_USB_INT_EN_UDIE_LPM_ACT_Pos)
#define USB_USB_INT_EN_UDIE_LPM_ACT             USB_USB_INT_EN_UDIE_LPM_ACT_Msk
#define USB_USB_INT_EN_UDIE_TRANSFER_Pos        4U
#define USB_USB_INT_EN_UDIE_TRANSFER_Msk        (0x1U << USB_USB_INT_EN_UDIE_TRANSFER_Pos)
#define USB_USB_INT_EN_UDIE_TRANSFER            USB_USB_INT_EN_UDIE_TRANSFER_Msk
#define USB_USB_INT_EN_UDIE_SOF_ACT_Pos         5U
#define USB_USB_INT_EN_UDIE_SOF_ACT_Msk         (0x1U << USB_USB_INT_EN_UDIE_SOF_ACT_Pos)
#define USB_USB_INT_EN_UDIE_SOF_ACT             USB_USB_INT_EN_UDIE_SOF_ACT_Msk
#define USB_USB_INT_EN_UDIE_LINK_RDY_Pos        6U
#define USB_USB_INT_EN_UDIE_LINK_RDY_Msk        (0x1U << USB_USB_INT_EN_UDIE_LINK_RDY_Pos)
#define USB_USB_INT_EN_UDIE_LINK_RDY            USB_USB_INT_EN_UDIE_LINK_RDY_Msk
#define USB_USB_INT_EN_UDIE_FIFO_OVER_Pos       7U
#define USB_USB_INT_EN_UDIE_FIFO_OVER_Msk       (0x1U << USB_USB_INT_EN_UDIE_FIFO_OVER_Pos)
#define USB_USB_INT_EN_UDIE_FIFO_OVER           USB_USB_INT_EN_UDIE_FIFO_OVER_Msk

/* USB_USB_DEV_AD */
#define USB_USB_DEV_AD_MASK_USB_ADDR_Pos        0U
#define USB_USB_DEV_AD_MASK_USB_ADDR_Msk        (0x7FU << USB_USB_DEV_AD_MASK_USB_ADDR_Pos)
#define USB_USB_DEV_AD_MASK_USB_ADDR            USB_USB_DEV_AD_MASK_USB_ADDR_Msk

/* USB_USB_WAKE_CTRL */
#define USB_USB_WAKE_CTRL_UD_REMOTE_WKUP_Pos    0U
#define USB_USB_WAKE_CTRL_UD_REMOTE_WKUP_Msk    (0x1U << USB_USB_WAKE_CTRL_UD_REMOTE_WKUP_Pos)
#define USB_USB_WAKE_CTRL_UD_REMOTE_WKUP        USB_USB_WAKE_CTRL_UD_REMOTE_WKUP_Msk

/* USB_USB_TEST_MODE */
#define USB_USB_TEST_MODE_UD_TEST_J_Pos         0U
#define USB_USB_TEST_MODE_UD_TEST_J_Msk         (0x1U << USB_USB_TEST_MODE_UD_TEST_J_Pos)
#define USB_USB_TEST_MODE_UD_TEST_J             USB_USB_TEST_MODE_UD_TEST_J_Msk
#define USB_USB_TEST_MODE_UD_TEST_K_Pos         1U
#define USB_USB_TEST_MODE_UD_TEST_K_Msk         (0x1U << USB_USB_TEST_MODE_UD_TEST_K_Pos)
#define USB_USB_TEST_MODE_UD_TEST_K             USB_USB_TEST_MODE_UD_TEST_K_Msk
#define USB_USB_TEST_MODE_UD_TEST_PKT_Pos       2U
#define USB_USB_TEST_MODE_UD_TEST_PKT_Msk       (0x1U << USB_USB_TEST_MODE_UD_TEST_PKT_Pos)
#define USB_USB_TEST_MODE_UD_TEST_PKT           USB_USB_TEST_MODE_UD_TEST_PKT_Msk
#define USB_USB_TEST_MODE_UD_TEST_SE0NAK_Pos    3U
#define USB_USB_TEST_MODE_UD_TEST_SE0NAK_Msk    (0x1U << USB_USB_TEST_MODE_UD_TEST_SE0NAK_Pos)
#define USB_USB_TEST_MODE_UD_TEST_SE0NAK        USB_USB_TEST_MODE_UD_TEST_SE0NAK_Msk
#define USB_USB_TEST_MODE_UD_TEST_EN_Pos        7U
#define USB_USB_TEST_MODE_UD_TEST_EN_Msk        (0x1U << USB_USB_TEST_MODE_UD_TEST_EN_Pos)
#define USB_USB_TEST_MODE_UD_TEST_EN            USB_USB_TEST_MODE_UD_TEST_EN_Msk

/* USB_USB_LPM_DATA */
#define USB_USB_LPM_DATA_UD_LPM_DATA_Pos        0U
#define USB_USB_LPM_DATA_UD_LPM_DATA_Msk        (0x7FFU << USB_USB_LPM_DATA_UD_LPM_DATA_Pos)
#define USB_USB_LPM_DATA_UD_LPM_DATA            USB_USB_LPM_DATA_UD_LPM_DATA_Msk
#define USB_USB_LPM_DATA_UD_LPM_BUSY_Pos        15U
#define USB_USB_LPM_DATA_UD_LPM_BUSY_Msk        (0x1U << USB_USB_LPM_DATA_UD_LPM_BUSY_Pos)
#define USB_USB_LPM_DATA_UD_LPM_BUSY            USB_USB_LPM_DATA_UD_LPM_BUSY_Msk

/* USB_USB_INT_FG */
#define USB_USB_INT_FG_UDIF_BUS_RST_Pos         0U
#define USB_USB_INT_FG_UDIF_BUS_RST_Msk         (0x1U << USB_USB_INT_FG_UDIF_BUS_RST_Pos)
#define USB_USB_INT_FG_UDIF_BUS_RST             USB_USB_INT_FG_UDIF_BUS_RST_Msk
#define USB_USB_INT_FG_UDIF_SUSPEND_Pos         1U
#define USB_USB_INT_FG_UDIF_SUSPEND_Msk         (0x1U << USB_USB_INT_FG_UDIF_SUSPEND_Pos)
#define USB_USB_INT_FG_UDIF_SUSPEND             USB_USB_INT_FG_UDIF_SUSPEND_Msk
#define USB_USB_INT_FG_UDIF_BUS_SLEEP_Pos       2U
#define USB_USB_INT_FG_UDIF_BUS_SLEEP_Msk       (0x1U << USB_USB_INT_FG_UDIF_BUS_SLEEP_Pos)
#define USB_USB_INT_FG_UDIF_BUS_SLEEP           USB_USB_INT_FG_UDIF_BUS_SLEEP_Msk
#define USB_USB_INT_FG_UDIF_LPM_ACT_Pos         3U
#define USB_USB_INT_FG_UDIF_LPM_ACT_Msk         (0x1U << USB_USB_INT_FG_UDIF_LPM_ACT_Pos)
#define USB_USB_INT_FG_UDIF_LPM_ACT             USB_USB_INT_FG_UDIF_LPM_ACT_Msk
#define USB_USB_INT_FG_UDIF_RTX_ACT_Pos         4U
#define USB_USB_INT_FG_UDIF_RTX_ACT_Msk         (0x1U << USB_USB_INT_FG_UDIF_RTX_ACT_Pos)
#define USB_USB_INT_FG_UDIF_RTX_ACT             USB_USB_INT_FG_UDIF_RTX_ACT_Msk
#define USB_USB_INT_FG_UDIF_RX_SOF_Pos          5U
#define USB_USB_INT_FG_UDIF_RX_SOF_Msk          (0x1U << USB_USB_INT_FG_UDIF_RX_SOF_Pos)
#define USB_USB_INT_FG_UDIF_RX_SOF              USB_USB_INT_FG_UDIF_RX_SOF_Msk
#define USB_USB_INT_FG_UDIF_LINK_RDY_Pos        6U
#define USB_USB_INT_FG_UDIF_LINK_RDY_Msk        (0x1U << USB_USB_INT_FG_UDIF_LINK_RDY_Pos)
#define USB_USB_INT_FG_UDIF_LINK_RDY            USB_USB_INT_FG_UDIF_LINK_RDY_Msk
#define USB_USB_INT_FG_UDIF_FIFO_OV_Pos         7U
#define USB_USB_INT_FG_UDIF_FIFO_OV_Msk         (0x1U << USB_USB_INT_FG_UDIF_FIFO_OV_Pos)
#define USB_USB_INT_FG_UDIF_FIFO_OV             USB_USB_INT_FG_UDIF_FIFO_OV_Msk

/* USB_USB_INT_ST */
#define USB_USB_INT_ST_UDIS_EP_ID_MASK_Pos      0U
#define USB_USB_INT_ST_UDIS_EP_ID_MASK_Msk      (0x7U << USB_USB_INT_ST_UDIS_EP_ID_MASK_Pos)
#define USB_USB_INT_ST_UDIS_EP_ID_MASK          USB_USB_INT_ST_UDIS_EP_ID_MASK_Msk
#define USB_USB_INT_ST_UDIS_EP_DIR_Pos          4U
#define USB_USB_INT_ST_UDIS_EP_DIR_Msk          (0x1U << USB_USB_INT_ST_UDIS_EP_DIR_Pos)
#define USB_USB_INT_ST_UDIS_EP_DIR              USB_USB_INT_ST_UDIS_EP_DIR_Msk

/* USB_USB_MIS_ST */
#define USB_USB_MIS_ST_UDMS_READY_Pos           0U
#define USB_USB_MIS_ST_UDMS_READY_Msk           (0x1U << USB_USB_MIS_ST_UDMS_READY_Pos)
#define USB_USB_MIS_ST_UDMS_READY               USB_USB_MIS_ST_UDMS_READY_Msk
#define USB_USB_MIS_ST_UDMS_SUSPEND_Pos         1U
#define USB_USB_MIS_ST_UDMS_SUSPEND_Msk         (0x1U << USB_USB_MIS_ST_UDMS_SUSPEND_Pos)
#define USB_USB_MIS_ST_UDMS_SUSPEND             USB_USB_MIS_ST_UDMS_SUSPEND_Msk
#define USB_USB_MIS_ST_UDMS_SLEEP_Pos           2U
#define USB_USB_MIS_ST_UDMS_SLEEP_Msk           (0x1U << USB_USB_MIS_ST_UDMS_SLEEP_Pos)
#define USB_USB_MIS_ST_UDMS_SLEEP               USB_USB_MIS_ST_UDMS_SLEEP_Msk
#define USB_USB_MIS_ST_UDMS_SIE_FREE_Pos        3U
#define USB_USB_MIS_ST_UDMS_SIE_FREE_Msk        (0x1U << USB_USB_MIS_ST_UDMS_SIE_FREE_Pos)
#define USB_USB_MIS_ST_UDMS_SIE_FREE            USB_USB_MIS_ST_UDMS_SIE_FREE_Msk
#define USB_USB_MIS_ST_UDMS_SUSP_REQ_Pos        4U
#define USB_USB_MIS_ST_UDMS_SUSP_REQ_Msk        (0x1U << USB_USB_MIS_ST_UDMS_SUSP_REQ_Pos)
#define USB_USB_MIS_ST_UDMS_SUSP_REQ            USB_USB_MIS_ST_UDMS_SUSP_REQ_Msk
#define USB_USB_MIS_ST_UDMS_HS_MOD_Pos          7U
#define USB_USB_MIS_ST_UDMS_HS_MOD_Msk          (0x1U << USB_USB_MIS_ST_UDMS_HS_MOD_Pos)
#define USB_USB_MIS_ST_UDMS_HS_MOD              USB_USB_MIS_ST_UDMS_HS_MOD_Msk

/* USB_USB_FRAM_NO */
#define USB_USB_FRAM_NO_UD_FRAME_NO_Pos         0U
#define USB_USB_FRAM_NO_UD_FRAME_NO_Msk         (0x7FFU << USB_USB_FRAM_NO_UD_FRAME_NO_Pos)
#define USB_USB_FRAM_NO_UD_FRAME_NO             USB_USB_FRAM_NO_UD_FRAME_NO_Msk
#define USB_USB_FRAM_NO_UD_MFRAME_NO_Pos        13U
#define USB_USB_FRAM_NO_UD_MFRAME_NO_Msk        (0x7U << USB_USB_FRAM_NO_UD_MFRAME_NO_Pos)
#define USB_USB_FRAM_NO_UD_MFRAME_NO            USB_USB_FRAM_NO_UD_MFRAME_NO_Msk

/* USB_USB_BUS */
#define USB_USB_BUS_USB_WAKEUP_Pos              0U
#define USB_USB_BUS_USB_WAKEUP_Msk              (0x1U << USB_USB_BUS_USB_WAKEUP_Pos)
#define USB_USB_BUS_USB_WAKEUP                  USB_USB_BUS_USB_WAKEUP_Msk
#define USB_USB_BUS_USB_DP_ST_Pos               2U
#define USB_USB_BUS_USB_DP_ST_Msk               (0x1U << USB_USB_BUS_USB_DP_ST_Pos)
#define USB_USB_BUS_USB_DP_ST                   USB_USB_BUS_USB_DP_ST_Msk
#define USB_USB_BUS_USB_DM_ST_Pos               3U
#define USB_USB_BUS_USB_DM_ST_Msk               (0x1U << USB_USB_BUS_USB_DM_ST_Pos)
#define USB_USB_BUS_USB_DM_ST                   USB_USB_BUS_USB_DM_ST_Msk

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
/* WWDG (common) fields.                                                     */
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

#endif /* CH32V407_H */

/** @} */
