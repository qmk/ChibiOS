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
 * @file    TIMv1/ch32_tim.h
 * @brief   CH32 TIM units common header.
 * @note    This file requires definitions from the WCH CH32 header file.
 *
 * @addtogroup CH32_TIMv1
 * @{
 */

#ifndef CH32_TIM_H
#define CH32_TIM_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    TIM_CTLR1 register
 * @{
 */
#define CH32_TIM_CTLR1_CEN                  (1U << 0)
#define CH32_TIM_CTLR1_UDIS                 (1U << 1)
#define CH32_TIM_CTLR1_URS                  (1U << 2)
#define CH32_TIM_CTLR1_OPM                  (1U << 3)
#define CH32_TIM_CTLR1_DIR                  (1U << 4)

#define CH32_TIM_CTLR1_CMS_MASK             (3U << 5)
#define CH32_TIM_CTLR1_CMS(n)               ((n) << 5)

#define CH32_TIM_CTLR1_ARPE                 (1U << 7)

#define CH32_TIM_CTLR1_CKD_MASK             (3U << 8)
#define CH32_TIM_CTLR1_CKD(n)               ((n) << 8)

/** @} */

/**
 * @name    TIM_CTLR2 register
 * @{
 */
#define CH32_TIM_CTLR2_CCPC                 (1U << 0)
#define CH32_TIM_CTLR2_CCUS                 (1U << 2)
#define CH32_TIM_CTLR2_CCDS                 (1U << 3)

#define CH32_TIM_CTLR2_MMS_MASK             (7U << 4)
#define CH32_TIM_CTLR2_MMS(n)               ((n) << 4)

#define CH32_TIM_CTLR2_TI1S                 (1U << 7)
#define CH32_TIM_CTLR2_OIS1                 (1U << 8)
#define CH32_TIM_CTLR2_OIS1N                (1U << 9)
#define CH32_TIM_CTLR2_OIS2                 (1U << 10)
#define CH32_TIM_CTLR2_OIS2N                (1U << 11)
#define CH32_TIM_CTLR2_OIS3                 (1U << 12)
#define CH32_TIM_CTLR2_OIS3N                (1U << 13)
#define CH32_TIM_CTLR2_OIS4                 (1U << 14)

/** @} */

/**
 * @name    TIM_SMCFGR register
 * @{
 */
#define CH32_TIM_SMCFGR_SMS_MASK            (7U << 0)
#define CH32_TIM_SMCFGR_SMS(n)              ((n) << 0)

#define CH32_TIM_SMCFGR_TS_MASK             (7U << 4)
#define CH32_TIM_SMCFGR_TS(n)               ((n) << 4)

#define CH32_TIM_SMCFGR_MSM                 (1U << 7)

#define CH32_TIM_SMCFGR_ETF_MASK            (15U << 8)
#define CH32_TIM_SMCFGR_ETF(n)              ((n) << 8)

#define CH32_TIM_SMCFGR_ETPS_MASK           (3U << 12)
#define CH32_TIM_SMCFGR_ETPS(n)             ((n) << 12)

#define CH32_TIM_SMCFGR_ECE                 (1U << 14)
#define CH32_TIM_SMCFGR_ETP                 (1U << 15)
/** @} */

/**
 * @name    TIM_DMAINTENR register
 * @{
 */
#define CH32_TIM_DMAINTENR_UIE              (1U << 0)
#define CH32_TIM_DMAINTENR_CC1IE            (1U << 1)
#define CH32_TIM_DMAINTENR_CC2IE            (1U << 2)
#define CH32_TIM_DMAINTENR_CC3IE            (1U << 3)
#define CH32_TIM_DMAINTENR_CC4IE            (1U << 4)
#define CH32_TIM_DMAINTENR_COMIE            (1U << 5)
#define CH32_TIM_DMAINTENR_TIE              (1U << 6)
#define CH32_TIM_DMAINTENR_BIE              (1U << 7)
#define CH32_TIM_DMAINTENR_UDE              (1U << 8)
#define CH32_TIM_DMAINTENR_CC1DE            (1U << 9)
#define CH32_TIM_DMAINTENR_CC2DE            (1U << 10)
#define CH32_TIM_DMAINTENR_CC3DE            (1U << 11)
#define CH32_TIM_DMAINTENR_CC4DE            (1U << 12)
#define CH32_TIM_DMAINTENR_COMDE            (1U << 13)
#define CH32_TIM_DMAINTENR_TDE              (1U << 14)

#define CH32_TIM_DMAINTENR_IRQ_MASK         (CH32_TIM_DMAINTENR_UIE   |     \
                                             CH32_TIM_DMAINTENR_CC1IE |     \
                                             CH32_TIM_DMAINTENR_CC2IE |     \
                                             CH32_TIM_DMAINTENR_CC3IE |     \
                                             CH32_TIM_DMAINTENR_CC4IE |     \
                                             CH32_TIM_DMAINTENR_COMIE |     \
                                             CH32_TIM_DMAINTENR_TIE   |     \
                                             CH32_TIM_DMAINTENR_BIE)

/** @} */

/**
 * @name    TIM_INTFR register
 * @{
 */
#define CH32_TIM_INTFR_UIF                  (1U << 0)
#define CH32_TIM_INTFR_CC1IF                (1U << 1)
#define CH32_TIM_INTFR_CC2IF                (1U << 2)
#define CH32_TIM_INTFR_CC3IF                (1U << 3)
#define CH32_TIM_INTFR_CC4IF                (1U << 4)
#define CH32_TIM_INTFR_COMIF                (1U << 5)
#define CH32_TIM_INTFR_TIF                  (1U << 6)
#define CH32_TIM_INTFR_BIF                  (1U << 7)
#define CH32_TIM_INTFR_CC1OF                (1U << 9)
#define CH32_TIM_INTFR_CC2OF                (1U << 10)
#define CH32_TIM_INTFR_CC3OF                (1U << 11)
#define CH32_TIM_INTFR_CC4OF                (1U << 12)
/** @} */

/**
 * @name    TIM_SWEVGR register
 * @{
 */
#define CH32_TIM_SWEVGR_UG                  (1U << 0)
#define CH32_TIM_SWEVGR_CC1G                (1U << 1)
#define CH32_TIM_SWEVGR_CC2G                (1U << 2)
#define CH32_TIM_SWEVGR_CC3G                (1U << 3)
#define CH32_TIM_SWEVGR_CC4G                (1U << 4)
#define CH32_TIM_SWEVGR_COMG                (1U << 5)
#define CH32_TIM_SWEVGR_TG                  (1U << 6)
#define CH32_TIM_SWEVGR_BG                  (1U << 7)
/** @} */

/**
 * @name    TIM_CHCTLR1 register (output)
 * @{
 */
#define CH32_TIM_CHCTLR1_CC1S_MASK          (3U << 0)
#define CH32_TIM_CHCTLR1_CC1S(n)            ((n) << 0)

#define CH32_TIM_CHCTLR1_OC1FE              (1U << 2)
#define CH32_TIM_CHCTLR1_OC1PE              (1U << 3)

#define CH32_TIM_CHCTLR1_OC1M_MASK          (7U << 4)
#define CH32_TIM_CHCTLR1_OC1M(n)            ((n) << 4)

#define CH32_TIM_CHCTLR1_OC1CE              (1U << 7)

#define CH32_TIM_CHCTLR1_CC2S_MASK          (3U << 8)
#define CH32_TIM_CHCTLR1_CC2S(n)            ((n) << 8)

#define CH32_TIM_CHCTLR1_OC2FE              (1U << 10)
#define CH32_TIM_CHCTLR1_OC2PE              (1U << 11)

#define CH32_TIM_CHCTLR1_OC2M_MASK          (7U << 12)
#define CH32_TIM_CHCTLR1_OC2M(n)            ((n) << 12)

#define CH32_TIM_CHCTLR1_OC2CE              (1U << 15)
/** @} */

/**
 * @name    CHCTLR1 register (input)
 * @{
 */
#define CH32_TIM_CHCTLR1_IC1PSC_MASK        (3U << 2)
#define CH32_TIM_CHCTLR1_IC1PSC(n)          ((n) << 2)

#define CH32_TIM_CHCTLR1_IC1F_MASK          (15U << 4)
#define CH32_TIM_CHCTLR1_IC1F(n)            ((n) << 4)

#define CH32_TIM_CHCTLR1_IC2PSC_MASK        (3U << 10)
#define CH32_TIM_CHCTLR1_IC2PSC(n)          ((n) << 10)

#define CH32_TIM_CHCTLR1_IC2F_MASK          (15U << 12)
#define CH32_TIM_CHCTLR1_IC2F(n)            ((n) << 12)
/** @} */

/**
 * @name    TIM_CHCTLR2 register (output)
 * @{
 */
#define CH32_TIM_CHCTLR2_CC3S_MASK          (3U << 0)
#define CH32_TIM_CHCTLR2_CC3S(n)            ((n) << 0)

#define CH32_TIM_CHCTLR2_OC3FE              (1U << 2)
#define CH32_TIM_CHCTLR2_OC3PE              (1U << 3)

#define CH32_TIM_CHCTLR2_OC3M_MASK          (7U << 4)
#define CH32_TIM_CHCTLR2_OC3M(n)            ((n) << 4)

#define CH32_TIM_CHCTLR2_OC3CE              (1U << 7)

#define CH32_TIM_CHCTLR2_CC4S_MASK          (3U << 8)
#define CH32_TIM_CHCTLR2_CC4S(n)            ((n) << 8)

#define CH32_TIM_CHCTLR2_OC4FE              (1U << 10)
#define CH32_TIM_CHCTLR2_OC4PE              (1U << 11)

#define CH32_TIM_CHCTLR2_OC4M_MASK          (7U << 12)
#define CH32_TIM_CHCTLR2_OC4M(n)            ((n) << 12)

#define CH32_TIM_CHCTLR2_OC4CE              (1U << 15)
/** @} */

/**
 * @name    TIM_CHCTLR2 register (input)
 * @{
 */
#define CH32_TIM_CHCTLR2_IC3PSC_MASK        (3U << 2)
#define CH32_TIM_CHCTLR2_IC3PSC(n)          ((n) << 2)

#define CH32_TIM_CHCTLR2_IC3F_MASK          (15U << 4)
#define CH32_TIM_CHCTLR2_IC3F(n)            ((n) << 4)

#define CH32_TIM_CHCTLR2_IC4PSC_MASK        (3U << 10)
#define CH32_TIM_CHCTLR2_IC4PSC(n)          ((n) << 10)

#define CH32_TIM_CHCTLR2_IC4F_MASK          (15U << 12)
#define CH32_TIM_CHCTLR2_IC4F(n)            ((n) << 12)
/** @} */

/**
 * @name    TIM_CCER register
 * @{
 */
#define CH32_TIM_CCER_CC1E                  (1U << 0)
#define CH32_TIM_CCER_CC1P                  (1U << 1)
#define CH32_TIM_CCER_CC1NE                 (1U << 2)
#define CH32_TIM_CCER_CC1NP                 (1U << 3)
#define CH32_TIM_CCER_CC2E                  (1U << 4)
#define CH32_TIM_CCER_CC2P                  (1U << 5)
#define CH32_TIM_CCER_CC2NE                 (1U << 6)
#define CH32_TIM_CCER_CC2NP                 (1U << 7)
#define CH32_TIM_CCER_CC3E                  (1U << 8)
#define CH32_TIM_CCER_CC3P                  (1U << 9)
#define CH32_TIM_CCER_CC3NE                 (1U << 10)
#define CH32_TIM_CCER_CC3NP                 (1U << 11)
#define CH32_TIM_CCER_CC4E                  (1U << 12)
#define CH32_TIM_CCER_CC4P                  (1U << 13)
/** @} */

/**
 * @name    TIM_BDTR register
 * @{
 */
#define CH32_TIM_BDTR_DTG_MASK              (255U << 0)
#define CH32_TIM_BDTR_DTG(n)                ((n) << 0)

#define CH32_TIM_BDTR_LOCK_MASK             (3U << 8)
#define CH32_TIM_BDTR_LOCK(n)               ((n) << 8)

#define CH32_TIM_BDTR_OSSI                  (1U << 10)
#define CH32_TIM_BDTR_OSSR                  (1U << 11)
#define CH32_TIM_BDTR_BKE                   (1U << 12)
#define CH32_TIM_BDTR_BKP                   (1U << 13)
#define CH32_TIM_BDTR_AOE                   (1U << 14)
#define CH32_TIM_BDTR_MOE                   (1U << 15)

/** @} */

/**
 * @name    TIM_DMACFGR register
 * @{
 */
#define CH32_TIM_DMACFGR_DBA_MASK           (31U << 0)
#define CH32_TIM_DMACFGR_DBA(n)             ((n) << 0)

#define CH32_TIM_DMACFGR_DBL_MASK           (31U << 8)
#define CH32_TIM_DMACFGR_DBL(n)             ((n) << 8)
/** @} */

/**
 * @name    TIM units references
 * @{
 */
#define CH32_TIM1       ((ch32_tim_t *)TIM1_BASE)
#define CH32_TIM2       ((ch32_tim_t *)TIM2_BASE)
#define CH32_TIM3       ((ch32_tim_t *)TIM3_BASE)
#define CH32_TIM4       ((ch32_tim_t *)TIM4_BASE)
#define CH32_TIM5       ((ch32_tim_t *)TIM5_BASE)
#define CH32_TIM6       ((ch32_tim_t *)TIM6_BASE)
#define CH32_TIM7       ((ch32_tim_t *)TIM7_BASE)
#define CH32_TIM8       ((ch32_tim_t *)TIM8_BASE)

/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   CH32 TIM registers block.
 * @note    This is the most general known form, not all timers have
 *          necessarily all registers and bits. The width of the counter is in
 *          the @p CH32_TIMx_IS_32BITS capabilities of the device.
 */
typedef struct {
  volatile uint32_t     CTLR1;
  volatile uint32_t     CTLR2;
  volatile uint32_t     SMCFGR;
  volatile uint32_t     DMAINTENR;
  volatile uint32_t     INTFR;
  volatile uint32_t     SWEVGR;
  volatile uint32_t     CHCTLR1;
  volatile uint32_t     CHCTLR2;
  volatile uint32_t     CCER;
  volatile uint32_t     CNT;
  volatile uint32_t     PSC;
  volatile uint32_t     ATRLR;
  volatile uint32_t     RPTCR;
  volatile uint32_t     CHCVR[4];
  volatile uint32_t     BDTR;
  volatile uint32_t     DMACFGR;
  volatile uint32_t     DMAADR;
  volatile uint32_t     AUX;
} ch32_tim_t;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#endif /* CH32_TIM_H */

/** @} */
