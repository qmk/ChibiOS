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
 * @file    DMAv1/ch32_dma.c
 * @brief   DMA helper driver code.
 *
 * @addtogroup CH32_DMA
 * @details DMA sharing helper driver. In the CH32 the DMA streams are a
 *          shared resource, this driver allows to allocate and free DMA
 *          streams at runtime in order to allow all the other device
 *          drivers to coordinate the access to the resource.
 * @note    The DMA ISR handlers are all declared into this module because
 *          sharing, the various device drivers can associate a callback to
 *          ISRs when allocating streams.
 * @{
 */

#include "hal.h"

/* The following macro is only defined if some driver requiring DMA services
   has been enabled.*/
#if defined(CH32_DMA_REQUIRED) || defined(__DOXYGEN__)

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   Mask of the DMA1 streams in the allocation mask.
 */
#define CH32_DMA1_STREAMS_MASK      ((1U << CH32_DMA1_NUM_CHANNELS) - 1U)

/**
 * @brief   Mask of the DMA2 streams in the allocation mask.
 */
#define CH32_DMA2_STREAMS_MASK      (((1U << CH32_DMA2_NUM_CHANNELS) -      \
                                      1U) << CH32_DMA1_NUM_CHANNELS)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/**
 * @brief   DMA streams descriptors.
 * @details The channels from 8 on have their own flags registers, channel 8
 *          is at bit zero.
 * @note    Don't use this array directly, use the appropriate wrapper macros
 *          instead: @p CH32_DMA1_STREAM1, @p CH32_DMA1_STREAM2 etc.
 */
const ch32_dma_stream_t _ch32_dma_streams[CH32_DMA_STREAMS] = {
  {&DMA1->INTFR, &DMA1->INTFCR, &DMA1->CH0, 0U, 0U,
   CH32_DMA1_CH1_NUMBER},
  {&DMA1->INTFR, &DMA1->INTFCR, &DMA1->CH1, 4U, 1U,
   CH32_DMA1_CH2_NUMBER},
  {&DMA1->INTFR, &DMA1->INTFCR, &DMA1->CH2, 8U, 2U,
   CH32_DMA1_CH3_NUMBER},
  {&DMA1->INTFR, &DMA1->INTFCR, &DMA1->CH3, 12U, 3U,
   CH32_DMA1_CH4_NUMBER},
  {&DMA1->INTFR, &DMA1->INTFCR, &DMA1->CH4, 16U, 4U,
   CH32_DMA1_CH5_NUMBER},
  {&DMA1->INTFR, &DMA1->INTFCR, &DMA1->CH5, 20U, 5U,
   CH32_DMA1_CH6_NUMBER},
  {&DMA1->INTFR, &DMA1->INTFCR, &DMA1->CH6, 24U, 6U,
   CH32_DMA1_CH7_NUMBER},
  {&DMA1->EXTEM_INTFR, &DMA1->EXTEM_INTFCR, &DMA1->ECH[0], 0U, 7U,
   CH32_DMA1_CH8_NUMBER},
  {&DMA1->EXTEM_INTFR, &DMA1->EXTEM_INTFCR, &DMA1->ECH[1], 4U, 8U,
   CH32_DMA1_CH9_NUMBER},
  {&DMA1->EXTEM_INTFR, &DMA1->EXTEM_INTFCR, &DMA1->ECH[2], 8U, 9U,
   CH32_DMA1_CH10_NUMBER},
  {&DMA1->EXTEM_INTFR, &DMA1->EXTEM_INTFCR, &DMA1->ECH[3], 12U, 10U,
   CH32_DMA1_CH11_NUMBER},
  {&DMA1->EXTEM_INTFR, &DMA1->EXTEM_INTFCR, &DMA1->ECH[4], 16U, 11U,
   CH32_DMA1_CH12_NUMBER},
  {&DMA1->EXTEM_INTFR, &DMA1->EXTEM_INTFCR, &DMA1->ECH[5], 20U, 12U,
   CH32_DMA1_CH13_NUMBER},
  {&DMA2->INTFR, &DMA2->INTFCR, &DMA2->CH0, 0U, 13U,
   CH32_DMA2_CH1_NUMBER},
  {&DMA2->INTFR, &DMA2->INTFCR, &DMA2->CH1, 4U, 14U,
   CH32_DMA2_CH2_NUMBER},
  {&DMA2->INTFR, &DMA2->INTFCR, &DMA2->CH2, 8U, 15U,
   CH32_DMA2_CH3_NUMBER},
  {&DMA2->INTFR, &DMA2->INTFCR, &DMA2->CH3, 12U, 16U,
   CH32_DMA2_CH4_NUMBER},
  {&DMA2->INTFR, &DMA2->INTFCR, &DMA2->CH4, 16U, 17U,
   CH32_DMA2_CH5_NUMBER},
  {&DMA2->INTFR, &DMA2->INTFCR, &DMA2->CH5, 20U, 18U,
   CH32_DMA2_CH6_NUMBER},
  {&DMA2->INTFR, &DMA2->INTFCR, &DMA2->CH6, 24U, 19U,
   CH32_DMA2_CH7_NUMBER},
  {&DMA2->EXTEM_INTFR, &DMA2->EXTEM_INTFCR, &DMA2->ECH[0], 0U, 20U,
   CH32_DMA2_CH8_NUMBER},
  {&DMA2->EXTEM_INTFR, &DMA2->EXTEM_INTFCR, &DMA2->ECH[1], 4U, 21U,
   CH32_DMA2_CH9_NUMBER},
  {&DMA2->EXTEM_INTFR, &DMA2->EXTEM_INTFCR, &DMA2->ECH[2], 8U, 22U,
   CH32_DMA2_CH10_NUMBER},
  {&DMA2->EXTEM_INTFR, &DMA2->EXTEM_INTFCR, &DMA2->ECH[3], 12U, 23U,
   CH32_DMA2_CH11_NUMBER}
};

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/**
 * @brief   Global DMA-related data structures.
 */
static struct {
  /**
   * @brief   Mask of the allocated streams.
   */
  uint32_t              allocated_mask;
  /**
   * @brief   DMA IRQ redirectors.
   */
  struct {
    /**
     * @brief   DMA callback function.
     */
    ch32_dmaisr_t       func;
    /**
     * @brief   DMA callback parameter.
     */
    void                *param;
  } streams[CH32_DMA_STREAMS];
} dma;

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/**
 * @brief   DMA1 channel 1 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH1_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM1);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 2 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH2_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM2);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 3 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH3_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM3);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 4 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH4_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM4);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 5 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH5_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM5);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 6 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH6_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM6);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 7 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH7_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM7);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 8 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH8_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM8);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 9 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH9_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM9);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 10 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH10_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM10);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 11 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH11_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM11);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 12 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH12_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM12);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA1 channel 13 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA1_CH13_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA1_STREAM13);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA2 channel 1 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA2_CH1_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA2_STREAM1);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA2 channel 2 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA2_CH2_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA2_STREAM2);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA2 channel 3 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA2_CH3_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA2_STREAM3);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA2 channel 4 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA2_CH4_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA2_STREAM4);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA2 channel 5 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA2_CH5_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA2_STREAM5);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA2 channel 6 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA2_CH6_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA2_STREAM6);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA2 channel 7 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA2_CH7_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA2_STREAM7);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA2 channel 8 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA2_CH8_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA2_STREAM8);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA2 channel 9 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA2_CH9_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA2_STREAM9);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA2 channel 10 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA2_CH10_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA2_STREAM10);

  CH_IRQ_EPILOGUE();
}

/**
 * @brief   DMA2 channel 11 interrupt handler.
 *
 * @isr
 */
CH_IRQ_HANDLER(CH32_DMA2_CH11_HANDLER) {

  CH_IRQ_PROLOGUE();

  dmaServeInterrupt(CH32_DMA2_STREAM11);

  CH_IRQ_EPILOGUE();
}

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   CH32 DMA helper initialization.
 *
 * @init
 */
void dmaInit(void) {
  uint32_t i;

  dma.allocated_mask = 0U;
  for (i = 0U; i < CH32_DMA_STREAMS; i++) {
    dma.streams[i].func  = NULL;
    dma.streams[i].param = NULL;
  }

  /* The controllers have no reset bit, the channels are stopped one by one:
     a bootloader could have left them running.*/
  rccEnableDMA1(true);
  rccEnableDMA2(true);
  for (i = 0U; i < CH32_DMA_STREAMS; i++) {
    _ch32_dma_streams[i].channel->CFGR = CH32_DMA_CFGR_RESET_VALUE;
    *_ch32_dma_streams[i].intfcr = 0xFU << _ch32_dma_streams[i].shift;
  }
  rccDisableDMA1();
  rccDisableDMA2();
}

/**
 * @brief   Allocates a DMA stream.
 * @details The stream is allocated and, if required, the DMA clock enabled.
 *          If a callback is specified the associated IRQ vector is enabled
 *          with the requested priority.
 * @note    There is no request multiplexer: a peripheral only works with the
 *          streams its requests are wired to, all the requests of a stream
 *          are combined in OR.
 *
 * @param[in] id        numeric identifier of the stream
 * @param[in] priority  requested IRQ priority for the DMA stream
 * @param[in] func      handling function pointer, can be @p NULL
 * @param[in] param     a parameter to be passed to the handling function
 * @return              Pointer to the allocated @p ch32_dma_stream_t
 *                      structure.
 * @retval NULL         if a/the stream is not available.
 *
 * @iclass
 */
const ch32_dma_stream_t *dmaStreamAllocI(uint32_t id,
                                         uint32_t priority,
                                         ch32_dmaisr_t func,
                                         void *param) {
  const ch32_dma_stream_t *dmastp;
  uint32_t mask;

  chDbgCheckClassI();
  chDbgCheck(id < CH32_DMA_STREAMS);

  mask = 1U << id;
  if ((dma.allocated_mask & mask) != 0U) {
    return NULL;
  }
  dmastp = CH32_DMA_STREAM(id);

  /* Installs the DMA handler.*/
  dma.streams[id].func  = func;
  dma.streams[id].param = param;
  dma.allocated_mask   |= mask;

  /* Enabling the clock of the controller, it could be already enabled.*/
  if ((CH32_DMA1_STREAMS_MASK & mask) != 0U) {
    rccEnableDMA1(true);
  }
  else {
    rccEnableDMA2(true);
  }

  /* Putting the stream in a known state.*/
  dmaStreamDisable(dmastp);
  dmastp->channel->CFGR = CH32_DMA_CFGR_RESET_VALUE;

  /* Enables the associated IRQ vector if a callback is defined.*/
  if (func != NULL) {
    pficEnableVector(dmastp->vector, priority);
  }

  return dmastp;
}

/**
 * @brief   Allocates a DMA stream.
 * @details The stream is allocated and, if required, the DMA clock enabled.
 *          If a callback is specified the associated IRQ vector is enabled
 *          with the requested priority.
 * @note    There is no request multiplexer: a peripheral only works with the
 *          streams its requests are wired to, all the requests of a stream
 *          are combined in OR.
 *
 * @param[in] id        numeric identifier of the stream
 * @param[in] priority  requested IRQ priority for the DMA stream
 * @param[in] func      handling function pointer, can be @p NULL
 * @param[in] param     a parameter to be passed to the handling function
 * @return              Pointer to the allocated @p ch32_dma_stream_t
 *                      structure.
 * @retval NULL         if a/the stream is not available.
 *
 * @api
 */
const ch32_dma_stream_t *dmaStreamAlloc(uint32_t id,
                                        uint32_t priority,
                                        ch32_dmaisr_t func,
                                        void *param) {
  const ch32_dma_stream_t *dmastp;

  chSysLock();
  dmastp = dmaStreamAllocI(id, priority, func, param);
  chSysUnlock();

  return dmastp;
}

/**
 * @brief   Releases a DMA stream.
 * @details The stream is freed and, if required, the DMA clock disabled.
 *          Trying to release a unallocated stream is an illegal operation
 *          and is trapped if assertions are enabled.
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 *
 * @iclass
 */
void dmaStreamFreeI(const ch32_dma_stream_t *dmastp) {
  uint32_t selfindex, mask;

  chDbgCheckClassI();
  chDbgCheck(dmastp != NULL);

  selfindex = (uint32_t)dmastp->selfindex;
  mask      = 1U << selfindex;

  /* Check if the streams is not taken.*/
  chDbgAssert((dma.allocated_mask & mask) != 0U, "not allocated");

  /* Disables the associated IRQ vector.*/
  if (dma.streams[selfindex].func != NULL) {
    pficDisableVector(dmastp->vector);
  }

  /* Marks the stream as not allocated.*/
  dma.allocated_mask &= ~mask;

  /* Removes the DMA handler.*/
  dma.streams[selfindex].func  = NULL;
  dma.streams[selfindex].param = NULL;

  /* Shutting down the clock of the controller if no more required.*/
  if ((dma.allocated_mask & CH32_DMA1_STREAMS_MASK) == 0U) {
    rccDisableDMA1();
  }
  if ((dma.allocated_mask & CH32_DMA2_STREAMS_MASK) == 0U) {
    rccDisableDMA2();
  }
}

/**
 * @brief   Releases a DMA stream.
 * @details The stream is freed and, if required, the DMA clock disabled.
 *          Trying to release a unallocated stream is an illegal operation
 *          and is trapped if assertions are enabled.
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 *
 * @api
 */
void dmaStreamFree(const ch32_dma_stream_t *dmastp) {

  chSysLock();
  dmaStreamFreeI(dmastp);
  chSysUnlock();
}

/**
 * @brief   Serves a DMA IRQ.
 *
 * @param[in] dmastp    pointer to a ch32_dma_stream_t structure
 *
 * @special
 */
void dmaServeInterrupt(const ch32_dma_stream_t *dmastp) {
  uint32_t flags, pending;
  uint32_t selfindex = (uint32_t)dmastp->selfindex;

  /* Clear all captured flags, but report only enabled interrupt sources.*/
  flags = (*dmastp->intfr >> dmastp->shift) & CH32_DMA_ISR_MASK;
  *dmastp->intfcr = flags << dmastp->shift;
  pending = flags & dmastp->channel->CFGR;
  if ((pending != 0U) && (dma.streams[selfindex].func != NULL)) {
    dma.streams[selfindex].func(dma.streams[selfindex].param, pending);
  }
}

#endif /* CH32_DMA_REQUIRED */

/** @} */
