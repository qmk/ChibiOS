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

#include "hal.h"

#include "portab.h"

/* The update event is the trigger output of TIM3.*/
const hal_gpt_config_t portab_gptcfg1 = {
  .frequency                   = 1000000U,
  .ctlr2                       = CH32_TIM_CTLR2_MMS(2U),
  .dmaintenr                   = 0U
};

static const adc_conversion_groups_t portab_adcgrps1 = {
  .grpsnum                     = 3U,
  .grps                        = {
    [ADC_GRP1] = {
      .num_channels            = ADC_GRP1_NUM_CHANNELS,
      .ctlr1                   = 0U,
      .ctlr2                   = 0U,
      .samptr1                 = 0U,
      .samptr2                 = ADC_SAMPTR2_SMP_AN1(ADC_SMPR_SMP_239P5) |
                                 ADC_SAMPTR2_SMP_AN2(ADC_SMPR_SMP_239P5),
      .aux                     = 0U,
      .wdhtr                   = 0xFFFU,
      .wdltr                   = 0U,
      .rsqr1                   = 0U,
      .rsqr2                   = 0U,
      .rsqr3                   = ADC_RSQR3_SQ1_N(ADC_CHANNEL_IN1) |
                                 ADC_RSQR3_SQ2_N(ADC_CHANNEL_IN2)
    },
    [ADC_GRP2] = {
      .num_channels            = ADC_GRP2_NUM_CHANNELS,
      .ctlr1                   = 0U,
      .ctlr2                   = 0U,
      .samptr1                 = 0U,
      .samptr2                 = ADC_SAMPTR2_SMP_AN1(ADC_SMPR_SMP_239P5) |
                                 ADC_SAMPTR2_SMP_AN2(ADC_SMPR_SMP_239P5),
      .aux                     = 0U,
      .wdhtr                   = 0xFFFU,
      .wdltr                   = 0U,
      .rsqr1                   = 0U,
      .rsqr2                   = 0U,
      .rsqr3                   = ADC_RSQR3_SQ1_N(ADC_CHANNEL_IN1) |
                                 ADC_RSQR3_SQ2_N(ADC_CHANNEL_IN2)
    },
    /* Triggered by the TIM3 trigger output.*/
    [ADC_GRP3] = {
      .num_channels            = ADC_GRP3_NUM_CHANNELS,
      .ctlr1                   = 0U,
      .ctlr2                   = ADC_CTLR2_EXTTRIG |
                                 (4U << ADC_CTLR2_EXTSEL_Pos),
      .samptr1                 = 0U,
      .samptr2                 = ADC_SAMPTR2_SMP_AN1(ADC_SMPR_SMP_239P5) |
                                 ADC_SAMPTR2_SMP_AN2(ADC_SMPR_SMP_239P5),
      .aux                     = 0U,
      .wdhtr                   = 0xFFFU,
      .wdltr                   = 0U,
      .rsqr1                   = 0U,
      .rsqr2                   = 0U,
      .rsqr3                   = ADC_RSQR3_SQ1_N(ADC_CHANNEL_IN1) |
                                 ADC_RSQR3_SQ2_N(ADC_CHANNEL_IN2)
    }
  }
};

const hal_adc_config_t portab_adccfg1 = {
  .grps                        = &portab_adcgrps1,
  .tsvrefe                     = false
};

void portab_setup(void) {

  palSetLineMode(PORTAB_LINE_BUTTON, PAL_MODE_INPUT_PULLDOWN);

  /* ADC inputs, PA1 is IN1 and PA2 is IN2.*/
  palSetPadMode(GPIOA, 1U, PAL_MODE_INPUT_ANALOG);
  palSetPadMode(GPIOA, 2U, PAL_MODE_INPUT_ANALOG);
}
