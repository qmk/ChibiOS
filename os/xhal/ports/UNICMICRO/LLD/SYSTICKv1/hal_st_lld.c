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
 * @file    SYSTICKv1/hal_st_lld.c
 * @brief   UM324xF ST Driver subsystem low level driver code.
 *
 * @addtogroup ST
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

#if CH_CFG_ST_TIMEDELTA > 0

#if (CH_CFG_ST_RESOLUTION != 16) && (CH_CFG_ST_RESOLUTION != 32)
#error "unsupported ST resolution"
#endif

#if CH_CFG_ST_RESOLUTION == 32
#define ST_ARR_INIT                         0xFFFFFFFFU
#else
#define ST_ARR_INIT                         0x0000FFFFU
#endif

#define ST_TIM_DIER_IRQ_MASK                (TIM_DIER_CC1IE |               \
                                             TIM_DIER_CC2IE |               \
                                             TIM_DIER_CC3IE |               \
                                             TIM_DIER_CC4IE)

#if UM32_ST_USE_TIMER == 2

#if !UM32_HAS_TIM2
#error "TIM2 not present in the selected device"
#endif

#if (CH_CFG_ST_RESOLUTION == 32) && !UM32_TIM2_IS_32BITS
#error "TIM2 is not a 32-bit timer"
#endif

#define ST_HANDLER                          UM32_TIM2_HANDLER
#define ST_NUMBER                           UM32_TIM2_NUMBER
#define ST_CLOCK_SRC                        UM32_TIMCLK1
#define ST_ENABLE_CLOCK()                   do {                            \
                                              RCM->APB1CKENR |=             \
                                                RCM_APB1CKENR_TIM2EN;       \
                                              RCM->APB1RSTR |=              \
                                                RCM_APB1RSTR_TIM2RST;       \
                                              RCM->APB1RSTR &=              \
                                                ~RCM_APB1RSTR_TIM2RST;      \
                                            } while (false)

#elif UM32_ST_USE_TIMER == 3

#if !UM32_HAS_TIM3
#error "TIM3 not present in the selected device"
#endif

#if (CH_CFG_ST_RESOLUTION == 32) && !UM32_TIM3_IS_32BITS
#error "TIM3 is not a 32-bit timer"
#endif

#define ST_HANDLER                          UM32_TIM3_HANDLER
#define ST_NUMBER                           UM32_TIM3_NUMBER
#define ST_CLOCK_SRC                        UM32_TIMCLK1
#define ST_ENABLE_CLOCK()                   do {                            \
                                              RCM->APB1CKENR |=             \
                                                RCM_APB1CKENR_TIM3EN;       \
                                              RCM->APB1RSTR |=              \
                                                RCM_APB1RSTR_TIM3RST;       \
                                              RCM->APB1RSTR &=              \
                                                ~RCM_APB1RSTR_TIM3RST;      \
                                            } while (false)

#elif UM32_ST_USE_TIMER == 4

#if !UM32_HAS_TIM4
#error "TIM4 not present in the selected device"
#endif

#if (CH_CFG_ST_RESOLUTION == 32) && !UM32_TIM4_IS_32BITS
#error "TIM4 is not a 32-bit timer"
#endif

#define ST_HANDLER                          UM32_TIM4_HANDLER
#define ST_NUMBER                           UM32_TIM4_NUMBER
#define ST_CLOCK_SRC                        UM32_TIMCLK1
#define ST_ENABLE_CLOCK()                   do {                            \
                                              RCM->APB1CKENR |=             \
                                                RCM_APB1CKENR_TIM4EN;       \
                                              RCM->APB1RSTR |=              \
                                                RCM_APB1RSTR_TIM4RST;       \
                                              RCM->APB1RSTR &=              \
                                                ~RCM_APB1RSTR_TIM4RST;      \
                                            } while (false)

#elif UM32_ST_USE_TIMER == 5

#if !UM32_HAS_TIM5
#error "TIM5 not present in the selected device"
#endif

#if (CH_CFG_ST_RESOLUTION == 32) && !UM32_TIM5_IS_32BITS
#error "TIM5 is not a 32-bit timer"
#endif

#define ST_HANDLER                          UM32_TIM5_HANDLER
#define ST_NUMBER                           UM32_TIM5_NUMBER
#define ST_CLOCK_SRC                        UM32_TIMCLK1
#define ST_ENABLE_CLOCK()                   do {                            \
                                              RCM->APB1CKENR |=             \
                                                RCM_APB1CKENR_TIM5EN;       \
                                              RCM->APB1RSTR |=              \
                                                RCM_APB1RSTR_TIM5RST;       \
                                              RCM->APB1RSTR &=              \
                                                ~RCM_APB1RSTR_TIM5RST;      \
                                            } while (false)

#else
#error "UM32_ST_USE_TIMER specifies an unsupported timer"
#endif

#if (ST_CLOCK_SRC % CH_CFG_ST_FREQUENCY) != 0U
#error "the selected ST frequency is not obtainable because integer rounding"
#endif

#if ((ST_CLOCK_SRC / CH_CFG_ST_FREQUENCY) - 1U) > 0xFFFFU
#error "the selected ST frequency is not obtainable because TIM prescaler limits"
#endif

#endif /* CH_CFG_ST_TIMEDELTA > 0 */

#if CH_CFG_ST_TIMEDELTA == 0

#define ST_HANDLER                          SysTick_Handler
#define SYSTICK_CK                          UM32_HCLK

#if (SYSTICK_CK % CH_CFG_ST_FREQUENCY) != 0U
#error "the selected ST frequency is not obtainable because integer rounding"
#endif

#if ((SYSTICK_CK / CH_CFG_ST_FREQUENCY) - 1U) > 0xFFFFFFU
#error "the selected ST frequency is not obtainable because SysTick counter limits"
#endif

#endif /* CH_CFG_ST_TIMEDELTA == 0 */

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local types.                                                       */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

#if !defined(UM32_SYSTICK_SUPPRESS_ISR)
/**
 * @brief   Interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(ST_HANDLER) {

  CH_IRQ_PROLOGUE();

  st_lld_serve_interrupt();

  CH_IRQ_EPILOGUE();
}
#endif

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level ST driver initialization.
 *
 * @notapi
 */
void st_lld_init(void) {

#if CH_CFG_ST_TIMEDELTA > 0
  /* Free running counter mode.*/
  chDbgAssert((ST_CLOCK_SRC % CH_CFG_ST_FREQUENCY) == 0U,
              "clock rounding error");
  chDbgAssert(((ST_CLOCK_SRC / CH_CFG_ST_FREQUENCY) - 1U) < 0x10000U,
              "clock prescaler overflow");

  /* Enabling timer clock and debug halt freeze.*/
  ST_ENABLE_CLOCK();
  SYSCFG->TIMCFGR |= SYSCFG_TIMCFGR_TIMx_DEBUG_STOP;

  /* Initializing the counter in free running mode.*/
  UM32_ST_TIM->CR1   = 0U;
  UM32_ST_TIM->PSC   = (ST_CLOCK_SRC / CH_CFG_ST_FREQUENCY) - 1U;
  UM32_ST_TIM->ARR   = ST_ARR_INIT;
  UM32_ST_TIM->CCMR1 = 0U;
  UM32_ST_TIM->CCR1  = 0U;
#if ST_LLD_NUM_ALARMS > 1
  UM32_ST_TIM->CCR2  = 0U;
#endif
#if ST_LLD_NUM_ALARMS > 2
  UM32_ST_TIM->CCR3  = 0U;
#endif
#if ST_LLD_NUM_ALARMS > 3
  UM32_ST_TIM->CCR4  = 0U;
#endif
  UM32_ST_TIM->DIER  = 0U;
  UM32_ST_TIM->CR2   = 0U;
  UM32_ST_TIM->EGR   = TIM_EGR_UG;
  UM32_ST_TIM->SR    = 0U;
  UM32_ST_TIM->CR1   = TIM_CR1_CEN;

#if !defined(UM32_SYSTICK_SUPPRESS_ISR)
  nvicEnableVector(ST_NUMBER, UM32_ST_IRQ_PRIORITY);
#endif
#endif /* CH_CFG_ST_TIMEDELTA > 0 */

#if CH_CFG_ST_TIMEDELTA == 0
  /* Periodic SysTick mode using the Cortex-M4 internal SysTick timer.*/
  SysTick->LOAD = (SYSTICK_CK / CH_CFG_ST_FREQUENCY) - 1U;
  SysTick->VAL  = 0U;
  SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
                  SysTick_CTRL_ENABLE_Msk |
                  SysTick_CTRL_TICKINT_Msk;

  nvicSetSystemHandlerPriority(HANDLER_SYSTICK, UM32_ST_IRQ_PRIORITY);
#endif /* CH_CFG_ST_TIMEDELTA == 0 */
}

/**
 * @brief   IRQ handling code.
 *
 * @notapi
 */
void st_lld_serve_interrupt(void) {
#if CH_CFG_ST_TIMEDELTA > 0
  uint32_t sr;
  TIM_TypeDef *timp = UM32_ST_TIM;

  sr  = timp->SR;
  sr &= timp->DIER & ST_TIM_DIER_IRQ_MASK;
  timp->SR = ~sr;

  if ((sr & TIM_SR_CC1IF) != 0U)
#endif
  {
    chSysLockFromISR();
    chSysTimerHandlerI();
    chSysUnlockFromISR();
  }
#if CH_CFG_ST_TIMEDELTA > 0
#if ST_LLD_NUM_ALARMS > 1
  if ((sr & TIM_SR_CC2IF) != 0U) {
    if (st_callbacks[1] != NULL) {
      st_callbacks[1](1U);
    }
  }
#endif
#if ST_LLD_NUM_ALARMS > 2
  if ((sr & TIM_SR_CC3IF) != 0U) {
    if (st_callbacks[2] != NULL) {
      st_callbacks[2](2U);
    }
  }
#endif
#if ST_LLD_NUM_ALARMS > 3
  if ((sr & TIM_SR_CC4IF) != 0U) {
    if (st_callbacks[3] != NULL) {
      st_callbacks[3](3U);
    }
  }
#endif
#endif
}

/** @} */
