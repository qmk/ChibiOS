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
 * @file    ADCv1/hal_adc_lld.h
 * @brief   WCH ADC subsystem low level driver header.
 *
 * @addtogroup HAL_ADC
 * @{
 */

#ifndef HAL_ADC_LLD_H
#define HAL_ADC_LLD_H

#if HAL_USE_ADC || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    Sampling rates
 * @note    A conversion takes 12.5 cycles more. The available sampling times
 *          depend on the device.
 * @{
 */
#if (CH32_ADC_SAMPLING_TYPE == 1) || defined(__DOXYGEN__)
#define ADC_SMPR_SMP_1P5        0U  /**< @brief 1.5 cycles sampling time.   */
#define ADC_SMPR_SMP_7P5        1U  /**< @brief 7.5 cycles sampling time.   */
#define ADC_SMPR_SMP_13P5       2U  /**< @brief 13.5 cycles sampling time.  */
#define ADC_SMPR_SMP_28P5       3U  /**< @brief 28.5 cycles sampling time.  */
#define ADC_SMPR_SMP_41P5       4U  /**< @brief 41.5 cycles sampling time.  */
#define ADC_SMPR_SMP_55P5       5U  /**< @brief 55.5 cycles sampling time.  */
#define ADC_SMPR_SMP_71P5       6U  /**< @brief 71.5 cycles sampling time.  */
#define ADC_SMPR_SMP_239P5      7U  /**< @brief 239.5 cycles sampling time. */
#elif CH32_ADC_SAMPLING_TYPE == 2
#define ADC_SMPR_SMP_3P5        0U  /**< @brief 3.5 cycles sampling time.   */
#define ADC_SMPR_SMP_5P5        1U  /**< @brief 5.5 cycles sampling time.   */
#define ADC_SMPR_SMP_7P5        2U  /**< @brief 7.5 cycles sampling time.   */
#define ADC_SMPR_SMP_11P5       3U  /**< @brief 11.5 cycles sampling time.  */
#define ADC_SMPR_SMP_13P5       4U  /**< @brief 13.5 cycles sampling time.  */
#define ADC_SMPR_SMP_28P5       5U  /**< @brief 28.5 cycles sampling time.  */
#define ADC_SMPR_SMP_41P5       6U  /**< @brief 41.5 cycles sampling time.  */
#define ADC_SMPR_SMP_239P5      7U  /**< @brief 239.5 cycles sampling time. */
#else
#error "invalid CH32_ADC_SAMPLING_TYPE value in registry"
#endif
/** @} */

#if (CH32_ADC_HAS_AUX == TRUE) || defined(__DOXYGEN__)
/**
 * @name    Sampling rates of the channels having their bit set in AUX
 * @{
 */
#define ADC_SMPR_SMP_AUX_2P5    4U  /**< @brief 2.5 cycles sampling time.   */
#define ADC_SMPR_SMP_AUX_3P5    5U  /**< @brief 3.5 cycles sampling time.   */
#define ADC_SMPR_SMP_AUX_4P5    6U  /**< @brief 4.5 cycles sampling time.   */
#define ADC_SMPR_SMP_AUX_5P5    7U  /**< @brief 5.5 cycles sampling time.   */
/** @} */
#endif

/**
 * @name    Available analog channels
 * @{
 */
#define ADC_CHANNEL_IN0         0U  /**< @brief External analog input 0.    */
#define ADC_CHANNEL_IN1         1U  /**< @brief External analog input 1.    */
#define ADC_CHANNEL_IN2         2U  /**< @brief External analog input 2.    */
#define ADC_CHANNEL_IN3         3U  /**< @brief External analog input 3.    */
#define ADC_CHANNEL_IN4         4U  /**< @brief External analog input 4.    */
#define ADC_CHANNEL_IN5         5U  /**< @brief External analog input 5.    */
#define ADC_CHANNEL_IN6         6U  /**< @brief External analog input 6.    */
#define ADC_CHANNEL_IN7         7U  /**< @brief External analog input 7.    */
#define ADC_CHANNEL_IN8         8U  /**< @brief External analog input 8.    */
#define ADC_CHANNEL_IN9         9U  /**< @brief External analog input 9.    */
#define ADC_CHANNEL_IN10        10U /**< @brief External analog input 10.   */
#define ADC_CHANNEL_IN11        11U /**< @brief External analog input 11.   */
#define ADC_CHANNEL_IN12        12U /**< @brief External analog input 12.   */
#define ADC_CHANNEL_IN13        13U /**< @brief External analog input 13.   */
#define ADC_CHANNEL_IN14        14U /**< @brief External analog input 14.   */
#define ADC_CHANNEL_IN15        15U /**< @brief External analog input 15.   */
#define ADC_CHANNEL_SENSOR      16U /**< @brief Internal temperature sensor,
                                         only on ADC1.                      */
#define ADC_CHANNEL_VREFINT     17U /**< @brief Internal reference, only on
                                         ADC1.                              */
/** @} */

/**
 * @name    ADC clock prescaler settings
 * @{
 */
#define CH32_ADC_ADCPRE_DIV2    0U  /**< @brief Bus clock divided by 2.     */
#define CH32_ADC_ADCPRE_DIV4    1U  /**< @brief Bus clock divided by 4.     */
#define CH32_ADC_ADCPRE_DIV6    2U  /**< @brief Bus clock divided by 6.     */
#define CH32_ADC_ADCPRE_DIV8    3U  /**< @brief Bus clock divided by 8.     */
/** @} */

/**
 * @name    Possible ADC errors mask bits
 * @{
 */
#define ADC_ERR_DMAFAILURE      1U  /**< @brief DMA operations failure.     */
#define ADC_ERR_AWD             2U  /**< @brief Watchdog triggered.         */
/** @} */

/*===========================================================================*/
/* Driver pre-compile time settings.                                         */
/*===========================================================================*/

/**
 * @name    Configuration options
 * @{
 */
/**
 * @brief   ADC1 driver enable switch.
 * @details If set to @p TRUE the support for ADC1 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_ADC_USE_ADC1) || defined(__DOXYGEN__)
#define CH32_ADC_USE_ADC1                   FALSE
#endif

/**
 * @brief   ADC2 driver enable switch.
 * @details If set to @p TRUE the support for ADC2 is included.
 * @note    The default is @p FALSE.
 */
#if !defined(CH32_ADC_USE_ADC2) || defined(__DOXYGEN__)
#define CH32_ADC_USE_ADC2                   FALSE
#endif

/**
 * @brief   ADC clock prescaler, it is common to all the units.
 */
#if !defined(CH32_ADC_ADCPRE) || defined(__DOXYGEN__)
#define CH32_ADC_ADCPRE                     CH32_ADC_ADCPRE_DIV8
#endif

/**
 * @brief   ADC1 DMA priority (0..3|lowest..highest).
 */
#if !defined(CH32_ADC_ADC1_DMA_PRIORITY) || defined(__DOXYGEN__)
#define CH32_ADC_ADC1_DMA_PRIORITY          2
#endif

/**
 * @brief   ADC2 DMA priority (0..3|lowest..highest).
 */
#if !defined(CH32_ADC_ADC2_DMA_PRIORITY) || defined(__DOXYGEN__)
#define CH32_ADC_ADC2_DMA_PRIORITY          2
#endif
/** @} */

/*===========================================================================*/
/* Derived constants and error checks.                                       */
/*===========================================================================*/

#if !defined(CH32_HAS_ADC1) || !defined(CH32_HAS_ADC2)
#error "CH32_HAS_ADCx not defined in registry"
#endif

#if !defined(CH32_ADC_BUS_CLOCK) || !defined(CH32_ADC_HAS_AUX)
#error "CH32_ADC_xxx attributes not defined in registry"
#endif

#if CH32_ADC_USE_ADC1 && (CH32_HAS_ADC1 == FALSE)
#error "ADC1 not present in the selected device"
#endif

#if CH32_ADC_USE_ADC2 && (CH32_HAS_ADC2 == FALSE)
#error "ADC2 not present in the selected device"
#endif

#if !CH32_ADC_USE_ADC1 && !CH32_ADC_USE_ADC2
#error "ADC driver activated but no ADC peripheral assigned"
#endif

#if CH32_ADC_USE_ADC1 &&                                                    \
    !CH32_DMA_IS_VALID_PRIORITY(CH32_ADC_ADC1_DMA_PRIORITY)
#error "Invalid DMA priority assigned to ADC1"
#endif

#if CH32_ADC_USE_ADC2 &&                                                    \
    !CH32_DMA_IS_VALID_PRIORITY(CH32_ADC_ADC2_DMA_PRIORITY)
#error "Invalid DMA priority assigned to ADC2"
#endif

#if (CH32_ADC_ADCPRE < 0) || (CH32_ADC_ADCPRE > 3)
#error "invalid CH32_ADC_ADCPRE value specified"
#endif

/**
 * @brief   ADC clock.
 */
#define CH32_ADCCLK                                                         \
  (CH32_ADC_BUS_CLOCK / ((CH32_ADC_ADCPRE + 1U) * 2U))

#if CH32_ADCCLK > CH32_ADCCLK_MAX
#error "CH32_ADCCLK exceeding maximum frequency (CH32_ADCCLK_MAX)"
#endif

#if !defined(CH32_DMA_REQUIRED)
#define CH32_DMA_REQUIRED
#endif

/*===========================================================================*/
/* Driver data structures and types.                                         */
/*===========================================================================*/

/**
 * @brief   ADC sample data type.
 */
typedef uint16_t adcsample_t;

/**
 * @brief   Channels number in a conversion group.
 */
typedef uint16_t adc_channels_num_t;

/**
 * @brief   Type of an ADC error mask.
 */
typedef uint32_t adcerror_t;

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @brief   Low level fields of the ADC driver structure.
 */
#define adc_lld_driver_fields                                               \
  /* Pointer to the ADCx registers block.*/                                 \
  ADC_TypeDef               *adc;                                           \
  /* Pointer to associated DMA channel.*/                                   \
  const ch32_dma_stream_t   *dmastp;                                        \
  /* DMA mode bit mask.*/                                                   \
  uint32_t                  dmamode

/**
 * @brief   Low level fields of the ADC configuration structure.
 */
#define adc_lld_config_fields                                               \
  /* Enables the temperature sensor and the internal reference, only        \
     meaningful for ADC1. The sensor needs some time after the driver has   \
     been started, see the data sheet.*/                                    \
  bool                      tsvrefe

/**
 * @brief   Register which is not present in all devices.
 */
#if (CH32_ADC_HAS_AUX == TRUE) || defined(__DOXYGEN__)
#define adc_lld_aux_field                                                   \
  /* ADC AUX register initialization data, channels using the alternate     \
     sampling rates.*/                                                      \
  uint32_t                  aux;
#else
#define adc_lld_aux_field
#endif

/**
 * @brief   Low level fields of the ADC configuration group structure.
 */
#define adc_lld_configuration_group_fields                                  \
  /* ADC CTLR1 register initialization data.                                \
     NOTE: The bit @p ADC_CTLR1_SCAN is enforced internally to the driver,  \
           the interrupts except @p ADC_CTLR1_AWDIE and the dual mode are   \
           not supported.*/                                                 \
  uint32_t                  ctlr1;                                          \
  /* ADC CTLR2 register initialization data.                                \
     NOTE: The conversion is started by software, and it is continuous,     \
           unless the bit @p ADC_CTLR2_EXTTRIG is specified together with   \
           the EXTSEL field. All the control bits are handled internally to \
           the driver.*/                                                    \
  uint32_t                  ctlr2;                                          \
  /* ADC SAMPTR1 register initialization data, channels 10...17.*/          \
  uint32_t                  samptr1;                                        \
  /* ADC SAMPTR2 register initialization data, channels 0...9.*/            \
  uint32_t                  samptr2;                                        \
  adc_lld_aux_field                                                         \
  /* ADC WDHTR register initialization data.*/                              \
  uint32_t                  wdhtr;                                          \
  /* ADC WDLTR register initialization data.*/                              \
  uint32_t                  wdltr;                                          \
  /* ADC RSQR1 register initialization data, channels 13...16 of the        \
     sequence.                                                              \
     NOTE: The length of the sequence is set from the field                 \
           @p num_channels.*/                                               \
  uint32_t                  rsqr1;                                          \
  /* ADC RSQR2 register initialization data, channels 7...12 of the         \
     sequence.*/                                                            \
  uint32_t                  rsqr2;                                          \
  /* ADC RSQR3 register initialization data, channels 1...6 of the          \
     sequence.*/                                                            \
  uint32_t                  rsqr3

/**
 * @name    Sequences building helper macros
 * @{
 */
#define ADC_RSQR3_SQ1_N(n)        ((n) << 0)   /**< @brief 1st channel in seq.  */
#define ADC_RSQR3_SQ2_N(n)        ((n) << 5)   /**< @brief 2nd channel in seq.  */
#define ADC_RSQR3_SQ3_N(n)        ((n) << 10)  /**< @brief 3rd channel in seq.  */
#define ADC_RSQR3_SQ4_N(n)        ((n) << 15)  /**< @brief 4th channel in seq.  */
#define ADC_RSQR3_SQ5_N(n)        ((n) << 20)  /**< @brief 5th channel in seq.  */
#define ADC_RSQR3_SQ6_N(n)        ((n) << 25)  /**< @brief 6th channel in seq.  */

#define ADC_RSQR2_SQ7_N(n)        ((n) << 0)   /**< @brief 7th channel in seq.  */
#define ADC_RSQR2_SQ8_N(n)        ((n) << 5)   /**< @brief 8th channel in seq.  */
#define ADC_RSQR2_SQ9_N(n)        ((n) << 10)  /**< @brief 9th channel in seq.  */
#define ADC_RSQR2_SQ10_N(n)       ((n) << 15)  /**< @brief 10th channel in seq. */
#define ADC_RSQR2_SQ11_N(n)       ((n) << 20)  /**< @brief 11th channel in seq. */
#define ADC_RSQR2_SQ12_N(n)       ((n) << 25)  /**< @brief 12th channel in seq. */

#define ADC_RSQR1_SQ13_N(n)       ((n) << 0)   /**< @brief 13th channel in seq. */
#define ADC_RSQR1_SQ14_N(n)       ((n) << 5)   /**< @brief 14th channel in seq. */
#define ADC_RSQR1_SQ15_N(n)       ((n) << 10)  /**< @brief 15th channel in seq. */
#define ADC_RSQR1_SQ16_N(n)       ((n) << 15)  /**< @brief 16th channel in seq. */
/** @} */

/**
 * @name    Sampling rate settings helper macros
 * @{
 */
#define ADC_SAMPTR2_SMP_AN0(n)    ((n) << 0)   /**< @brief AN0 sampling time.   */
#define ADC_SAMPTR2_SMP_AN1(n)    ((n) << 3)   /**< @brief AN1 sampling time.   */
#define ADC_SAMPTR2_SMP_AN2(n)    ((n) << 6)   /**< @brief AN2 sampling time.   */
#define ADC_SAMPTR2_SMP_AN3(n)    ((n) << 9)   /**< @brief AN3 sampling time.   */
#define ADC_SAMPTR2_SMP_AN4(n)    ((n) << 12)  /**< @brief AN4 sampling time.   */
#define ADC_SAMPTR2_SMP_AN5(n)    ((n) << 15)  /**< @brief AN5 sampling time.   */
#define ADC_SAMPTR2_SMP_AN6(n)    ((n) << 18)  /**< @brief AN6 sampling time.   */
#define ADC_SAMPTR2_SMP_AN7(n)    ((n) << 21)  /**< @brief AN7 sampling time.   */
#define ADC_SAMPTR2_SMP_AN8(n)    ((n) << 24)  /**< @brief AN8 sampling time.   */
#define ADC_SAMPTR2_SMP_AN9(n)    ((n) << 27)  /**< @brief AN9 sampling time.   */

#define ADC_SAMPTR1_SMP_AN10(n)   ((n) << 0)   /**< @brief AN10 sampling time.  */
#define ADC_SAMPTR1_SMP_AN11(n)   ((n) << 3)   /**< @brief AN11 sampling time.  */
#define ADC_SAMPTR1_SMP_AN12(n)   ((n) << 6)   /**< @brief AN12 sampling time.  */
#define ADC_SAMPTR1_SMP_AN13(n)   ((n) << 9)   /**< @brief AN13 sampling time.  */
#define ADC_SAMPTR1_SMP_AN14(n)   ((n) << 12)  /**< @brief AN14 sampling time.  */
#define ADC_SAMPTR1_SMP_AN15(n)   ((n) << 15)  /**< @brief AN15 sampling time.  */
#define ADC_SAMPTR1_SMP_AN16(n)   ((n) << 18)  /**< @brief AN16 sampling time.  */
#define ADC_SAMPTR1_SMP_AN17(n)   ((n) << 21)  /**< @brief AN17 sampling time.  */
/** @} */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if CH32_ADC_USE_ADC1 && !defined(__DOXYGEN__)
extern hal_adc_driver_c ADCD1;
#endif

#if CH32_ADC_USE_ADC2 && !defined(__DOXYGEN__)
extern hal_adc_driver_c ADCD2;
#endif

#ifdef __cplusplus
extern "C" {
#endif
  void adc_lld_init(void);
  msg_t adc_lld_start(hal_adc_driver_c *adcp);
  void adc_lld_stop(hal_adc_driver_c *adcp);
  const hal_adc_config_t *adc_lld_setcfg(hal_adc_driver_c *adcp,
                                         const hal_adc_config_t *config);
  const hal_adc_config_t *adc_lld_selcfg(hal_adc_driver_c *adcp,
                                         unsigned cfgnum);
  void adc_lld_set_callback(hal_adc_driver_c *adcp, drv_cb_t cb);
  msg_t adc_lld_start_conversion(hal_adc_driver_c *adcp, unsigned grpnum,
                                 adcsample_t *samples, size_t depth);
  void adc_lld_stop_conversion(hal_adc_driver_c *adcp);
  void adc_lld_serve_interrupt(hal_adc_driver_c *adcp);
#ifdef __cplusplus
}
#endif

#endif /* HAL_USE_ADC */

#endif /* HAL_ADC_LLD_H */

/** @} */
