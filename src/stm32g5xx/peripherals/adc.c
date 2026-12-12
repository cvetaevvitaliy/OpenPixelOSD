/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "main.h"

/* If your VDDA is not 3.3 V, override this (in mV) for better temp approximation */
#ifndef ADC_VDDA_ASSUMED_mV
#define ADC_VDDA_ASSUMED_mV         3300u
#endif

#define USE_VREF_IN_CHANNEL         1

#define ADC_RANK_TABLE_LEN 6
static const uint32_t g_adc_reg_rank[ADC_RANK_TABLE_LEN] = {
    LL_ADC_REG_RANK_1, LL_ADC_REG_RANK_2, LL_ADC_REG_RANK_3, LL_ADC_REG_RANK_4,
};

__attribute__((section("non_cacheable_area"), aligned(8)))
static uint32_t DMA_ADC1_LLi_reg[LL_DMA_NODE_REGISTER_NUM];

static const uint32_t g_adc_reg_seq_len[ADC_RANK_TABLE_LEN] = {
    LL_ADC_REG_SEQ_SCAN_DISABLE,        // 1 channel
    LL_ADC_REG_SEQ_SCAN_ENABLE_2RANKS,
    LL_ADC_REG_SEQ_SCAN_ENABLE_3RANKS,
    LL_ADC_REG_SEQ_SCAN_ENABLE_4RANKS,
    LL_ADC_REG_SEQ_SCAN_ENABLE_5RANKS,
    LL_ADC_REG_SEQ_SCAN_ENABLE_6RANKS,
};

static volatile uint16_t g_adc1_dma_buf[ADC1_CH_COUNT];
#if defined(ADC2_NEEDED)
static volatile uint16_t g_adc2_dma_buf[ADC2_CH_COUNT];
#endif

uint16_t adc1_read_raw(adc1_ch_t ch)
{
    if ((uint32_t)ch >= ADC1_CH_COUNT) return 0;
    return g_adc1_dma_buf[ch];
}

uint16_t adc1_read_mv(adc1_ch_t ch)
{
    return (uint16_t)DAC12BIT_TO_MV(adc1_read_raw(ch));
}

#if defined(ADC2_NEEDED)
uint16_t adc2_read_raw(adc2_ch_t ch)
{
    if ((uint32_t)ch >= ADC2_CH_COUNT) return 0;
    return g_adc2_dma_buf[ch];
}

uint16_t adc2_read_mv(adc2_ch_t ch)
{
    return (uint16_t)DAC12BIT_TO_MV(adc2_read_raw(ch));
}

/* ADC2, free-running via its own DMA channel, independent of ADC1's
 * sequence below. Registers whichever of RESERVED/NTC/PA_VDET actually
 * claimed ADC2 on this target */
static void adc2_init(void)
{
    LL_ADC_InitTypeDef ADC_InitStruct = {0};
    LL_ADC_REG_InitTypeDef ADC_REG_InitStruct = {0};
    LL_ADC_CommonInitTypeDef ADC_CommonInitStruct = {0};

    uint8_t adc2_ch_count = 0;
#if defined(ADC_RESERVED_INSTANCE) && ADC_RESERVED_INSTANCE == ADC_INSTANCE_2
    adc2_ch_count++;
#endif
#if defined(ADC_NTC_INSTANCE) && ADC_NTC_INSTANCE == ADC_INSTANCE_2
    adc2_ch_count++;
#endif
#if defined(ADC_PA_VDET_INSTANCE) && ADC_PA_VDET_INSTANCE == ADC_INSTANCE_2
    adc2_ch_count++;
#endif

    LL_DMA_SetPeriphRequest(DMA1, LL_DMA_CHANNEL_3, LL_DMAMUX_REQ_ADC2);
    LL_DMA_SetDataTransferDirection(DMA1, LL_DMA_CHANNEL_3, LL_DMA_DIRECTION_PERIPH_TO_MEMORY);
    LL_DMA_SetChannelPriorityLevel(DMA1, LL_DMA_CHANNEL_3, LL_DMA_PRIORITY_LOW);
    LL_DMA_SetMode(DMA1, LL_DMA_CHANNEL_3, LL_DMA_MODE_CIRCULAR);
    LL_DMA_SetPeriphIncMode(DMA1, LL_DMA_CHANNEL_3, LL_DMA_PERIPH_NOINCREMENT);
    LL_DMA_SetMemoryIncMode(DMA1, LL_DMA_CHANNEL_3, LL_DMA_MEMORY_INCREMENT);
    LL_DMA_SetPeriphSize(DMA1, LL_DMA_CHANNEL_3, LL_DMA_PDATAALIGN_HALFWORD);
    LL_DMA_SetMemorySize(DMA1, LL_DMA_CHANNEL_3, LL_DMA_MDATAALIGN_HALFWORD);
    LL_DMA_SetPeriphAddress(DMA1, LL_DMA_CHANNEL_3, (uint32_t)&ADC2->DR);
    LL_DMA_SetMemoryAddress(DMA1, LL_DMA_CHANNEL_3, (uint32_t)g_adc2_dma_buf);
    LL_DMA_SetDataLength(DMA1, LL_DMA_CHANNEL_3, adc2_ch_count);

    ADC_InitStruct.Resolution = LL_ADC_RESOLUTION_12B;
    ADC_InitStruct.DataAlignment = LL_ADC_DATA_ALIGN_RIGHT;
    ADC_InitStruct.LowPowerMode = LL_ADC_LP_MODE_NONE;
    LL_ADC_Init(ADC2, &ADC_InitStruct);

    ADC_REG_InitStruct.TriggerSource = LL_ADC_REG_TRIG_SOFTWARE;
    ADC_REG_InitStruct.SequencerLength = g_adc_reg_seq_len[adc2_ch_count - 1];
    ADC_REG_InitStruct.SequencerDiscont = LL_ADC_REG_SEQ_DISCONT_DISABLE;
    ADC_REG_InitStruct.ContinuousMode = LL_ADC_REG_CONV_CONTINUOUS;
    ADC_REG_InitStruct.DMATransfer = LL_ADC_REG_DMA_TRANSFER_UNLIMITED;
    ADC_REG_InitStruct.Overrun = LL_ADC_REG_OVR_DATA_PRESERVED;
    LL_ADC_REG_Init(ADC2, &ADC_REG_InitStruct);
    LL_ADC_SetGainCompensation(ADC2, 0);
    LL_ADC_SetOverSamplingScope(ADC2, LL_ADC_OVS_DISABLE);

    ADC_CommonInitStruct.CommonClock = LL_ADC_CLOCK_SYNC_PCLK_DIV4;
    ADC_CommonInitStruct.Multimode = LL_ADC_MULTI_INDEPENDENT;
    LL_ADC_CommonInit(__LL_ADC_COMMON_INSTANCE(ADC2), &ADC_CommonInitStruct);

    LL_ADC_REG_SetSequencerLength(ADC2, g_adc_reg_seq_len[adc2_ch_count - 1]);

    uint8_t adc2_rank_idx = 0;

#if defined(ADC_RESERVED_INSTANCE) && ADC_RESERVED_INSTANCE == ADC_INSTANCE_2
    LL_ADC_REG_SetSequencerRanks(ADC2, g_adc_reg_rank[adc2_rank_idx], ADC_RESERVED_Channel);
    LL_ADC_SetChannelSamplingTime(ADC2, ADC_RESERVED_Channel, LL_ADC_SAMPLINGTIME_92CYCLES_5);
    LL_ADC_SetChannelSingleDiff(ADC2, ADC_RESERVED_Channel, LL_ADC_SINGLE_ENDED);
    adc2_rank_idx++;
#endif

#if defined(ADC_NTC_INSTANCE) && ADC_NTC_INSTANCE == ADC_INSTANCE_2
    LL_ADC_REG_SetSequencerRanks(ADC2, g_adc_reg_rank[adc2_rank_idx], ADC_NTC_Channel);
    LL_ADC_SetChannelSamplingTime(ADC2, ADC_NTC_Channel, LL_ADC_SAMPLINGTIME_92CYCLES_5);
    LL_ADC_SetChannelSingleDiff(ADC2, ADC_NTC_Channel, LL_ADC_SINGLE_ENDED);
    adc2_rank_idx++;
#endif

#if defined(ADC_PA_VDET_INSTANCE) && ADC_PA_VDET_INSTANCE == ADC_INSTANCE_2
    LL_ADC_REG_SetSequencerRanks(ADC2, g_adc_reg_rank[adc2_rank_idx], ADC_PA_VDET_Channel);
    LL_ADC_SetChannelSamplingTime(ADC2, ADC_PA_VDET_Channel, LL_ADC_SAMPLINGTIME_92CYCLES_5);
    LL_ADC_SetChannelSingleDiff(ADC2, ADC_PA_VDET_Channel, LL_ADC_SINGLE_ENDED);
    adc2_rank_idx++;
#endif

    NVIC_SetPriority(DMA1_Channel3_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 0, 0));
    NVIC_EnableIRQ(DMA1_Channel3_IRQn);

    if (LL_ADC_IsEnabled(ADC2)) {
        LL_ADC_Disable(ADC2);
        while (LL_ADC_IsEnabled(ADC2)) { /* wait */ }
    }

    LL_ADC_DisableDeepPowerDown(ADC2); // was missing -- ADC2 defaults to deep-power-down on reset same as ADC1; without clearing it first, EnableInternalRegulator/calibration can appear to complete (ADRDY sets, no hang) while the analog front-end never actually powers up, leaving every conversion reading 0
    LL_ADC_EnableInternalRegulator(ADC2);
    for (volatile uint32_t i = 0; i < 2000; ++i) { __NOP(); } // crude ~>20 us

    LL_ADC_StartCalibration(ADC2, LL_ADC_SINGLE_ENDED);
    while (LL_ADC_IsCalibrationOnGoing(ADC2)) { /* wait */ }
    for (volatile uint32_t i = 0; i < 2000; ++i) { __NOP(); }

    LL_DMA_EnableChannel(DMA1, LL_DMA_CHANNEL_3);

    LL_ADC_Enable(ADC2);
    while (!LL_ADC_IsActiveFlag_ADRDY(ADC2)) { /* wait */ }

    LL_ADC_REG_StartConversion(ADC2);
}

void adc2_vdet_debug_status(bool *adc_enabled, bool *adc_ready, bool *dma_enabled, uint16_t *dma_remaining)
{
    *adc_enabled = LL_ADC_IsEnabled(ADC2);
    *adc_ready = LL_ADC_IsActiveFlag_ADRDY(ADC2);
    *dma_enabled = LL_DMA_IsEnabledChannel(DMA1, LL_DMA_CHANNEL_3);
    *dma_remaining = LL_DMA_GetDataLength(DMA1, LL_DMA_CHANNEL_3);
}
#endif // ADC2_NEEDED


void adc_init(void)
{

#if defined(ADC_RESERVED_INSTANCE)
    LL_GPIO_SetPinPull(ADC_RESERVED_GPIO_Port, ADC_RESERVED_Pin, LL_GPIO_PULL_NO);
    LL_GPIO_SetPinMode(ADC_RESERVED_GPIO_Port, ADC_RESERVED_Pin, LL_GPIO_MODE_ANALOG);
#endif

#if defined(ADC_NTC_INSTANCE)
    LL_GPIO_SetPinPull(ADC_NTC_GPIO_Port, ADC_NTC_Pin, LL_GPIO_PULL_NO);
    LL_GPIO_SetPinMode(ADC_NTC_GPIO_Port, ADC_NTC_Pin, LL_GPIO_MODE_ANALOG);
#endif

#if defined(ADC_PA_VDET_INSTANCE)
    LL_GPIO_SetPinPull(ADC_PA_VDET_GPIO_Port, ADC_PA_VDET_Pin, LL_GPIO_PULL_NO);
    LL_GPIO_SetPinMode(ADC_PA_VDET_GPIO_Port, ADC_PA_VDET_Pin, LL_GPIO_MODE_ANALOG);
#endif

    LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_ADC12);
    LL_RCC_SetADCClockSource(LL_RCC_ADC_CLKSOURCE_HSI);

    /****************************************************************************/
    /* Configuration of basic features (mandatory)                              */
    /****************************************************************************/

    /* ==================== ADC common instance ==================== */
    LL_ADC_SetCommonPathInternalCh(ADC_COMMON_INSTANCE(ADC1),
                                   (LL_ADC_CHANNEL_TEMPSENSOR | LL_ADC_CHANNEL_VREFINT));

    /* ==================== ADC instance ==================== */
    LL_ADC_SetResolution(ADC1, LL_ADC_RESOLUTION_12B);
    LL_ADC_SetSamplingMode(ADC1, LL_ADC_SAMPLING_MODE_NORMAL);
    LL_ADC_REG_SetDataTransferMode(ADC1, LL_ADC_REG_DMA_TRANSFER_UNLIMITED);

    /* ==================== Group Regular ==================== */
    LL_ADC_REG_SetContinuousMode(ADC1, LL_ADC_REG_CONV_CONTINUOUS);
    LL_ADC_REG_SetTriggerSource(ADC1, LL_ADC_REG_TRIG_SOFTWARE);

    LL_ADC_REG_SetOverrun(ADC1, LL_ADC_REG_OVR_DATA_OVERWRITTEN);
    LL_ADC_REG_SetSequencerDiscont(ADC1, LL_ADC_REG_SEQ_DISCONT_DISABLE);
    LL_ADC_REG_SetSequencerLength(ADC1, g_adc_reg_seq_len[ADC1_CH_COUNT - 1]);

    uint8_t adc1_rank_idx = 0;

#if defined(ADC_RESERVED_INSTANCE) && ADC_RESERVED_INSTANCE == ADC_INSTANCE_1
    LL_ADC_REG_SetSequencerRanks(ADC1, g_adc_reg_rank[adc1_rank_idx], ADC_RESERVED_Channel);
    LL_ADC_SetChannelSamplingTime(ADC1, ADC_RESERVED_Channel, LL_ADC_SAMPLINGTIME_256CYCLES_5);
    LL_ADC_SetChannelSingleDiff(ADC1, ADC_RESERVED_Channel, LL_ADC_IN_SINGLE_ENDED);
    LL_ADC_SetChannelPreselection(ADC1, ADC_RESERVED_Channel);

    adc1_rank_idx++;
#endif

#if defined(ADC_NTC_INSTANCE) && ADC_NTC_INSTANCE == ADC_INSTANCE_1
    LL_ADC_REG_SetSequencerRanks(ADC1, g_adc_reg_rank[adc1_rank_idx], ADC_NTC_Channel);
    LL_ADC_SetChannelSamplingTime(ADC1, ADC_NTC_Channel, LL_ADC_SAMPLINGTIME_256CYCLES_5);
    LL_ADC_SetChannelSingleDiff(ADC1, ADC_NTC_Channel, LL_ADC_IN_SINGLE_ENDED);
    LL_ADC_SetChannelPreselection(ADC1, ADC_NTC_Channel);

    adc1_rank_idx++;
#endif

#if defined(ADC_PA_VDET_INSTANCE) && ADC_PA_VDET_INSTANCE == ADC_INSTANCE_1
    LL_ADC_REG_SetSequencerRanks(ADC1, g_adc_reg_rank[adc1_rank_idx], ADC_PA_VDET_Channel);
    LL_ADC_SetChannelSamplingTime(ADC1, ADC_PA_VDET_Channel, LL_ADC_SAMPLINGTIME_256CYCLES_5);
    LL_ADC_SetChannelSingleDiff(ADC1, ADC_PA_VDET_Channel, LL_ADC_IN_SINGLE_ENDED);
    LL_ADC_SetChannelPreselection(ADC1, ADC_PA_VDET_Channel);

    adc1_rank_idx++;
#endif

    LL_ADC_REG_SetSequencerRanks(ADC1, g_adc_reg_rank[adc1_rank_idx], LL_ADC_CHANNEL_TEMPSENSOR);
    LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_TEMPSENSOR, LL_ADC_SAMPLINGTIME_848CYCLES_5);
    LL_ADC_SetChannelSingleDiff(ADC1, LL_ADC_CHANNEL_TEMPSENSOR, LL_ADC_IN_SINGLE_ENDED);
    LL_ADC_SetCommonPathInternalChAdd(ADC_COMMON_INSTANCE(ADC1), LL_ADC_CHANNEL_TEMPSENSOR);
    
    adc1_rank_idx++;

    LL_ADC_REG_SetSequencerRanks(ADC1, g_adc_reg_rank[adc1_rank_idx], LL_ADC_CHANNEL_VREFINT);
    LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_VREFINT, LL_ADC_SAMPLINGTIME_256CYCLES_5);
    LL_ADC_SetChannelSingleDiff(ADC1, LL_ADC_CHANNEL_VREFINT, LL_ADC_IN_SINGLE_ENDED);
    LL_ADC_SetCommonPathInternalChAdd(ADC_COMMON_INSTANCE(ADC1), LL_ADC_CHANNEL_VREFINT);


     /* ==================== Group Injected ==================== */
    LL_ADC_INJ_SetTrigAuto(ADC1, LL_ADC_INJ_TRIG_INDEPENDENT);
    LL_ADC_INJ_SetTriggerSource(ADC1, LL_ADC_INJ_TRIG_TIM3_OC4);
    LL_ADC_INJ_SetTriggerEdge(ADC1, LL_ADC_INJ_TRIG_FALLING);

    LL_ADC_INJ_SetSequencerDiscont(ADC1, LL_ADC_INJ_SEQ_DISCONT_DISABLE);
    LL_ADC_INJ_SetSequencerLength(ADC1, LL_ADC_INJ_SEQ_SCAN_DISABLE);

    /* Configure the ADC injected group sequencer */
    LL_ADC_INJ_SetSequencerRanks(ADC1, LL_ADC_INJ_RANK_1, LL_ADC_CHANNEL_12);
    LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_12, LL_ADC_SAMPLINGTIME_12CYCLES_5);
    LL_ADC_SetChannelSingleDiff(ADC1, LL_ADC_CHANNEL_12, LL_ADC_IN_SINGLE_ENDED);
    LL_ADC_SetChannelPreselection(ADC1, LL_ADC_CHANNEL_12);


    /* ################################################## ADC1 DMA configuration */

    LL_DMA_DisableChannel(DMA_ADC1);

    DMA_ADC1_LLi_reg[LL_DMA_NODE_CTR1_REG_OFFSET] = LL_DMA_SRC_ADDR_FIXED | LL_DMA_SRC_DATA_WIDTH_HALFWORD | \
                                                      LL_DMA_DEST_ADDR_INCREMENTED | LL_DMA_DEST_DATA_WIDTH_HALFWORD;
    DMA_ADC1_LLi_reg[LL_DMA_NODE_CTR2_REG_OFFSET] = LL_GPDMA1_REQUEST_ADC1 | LL_DMA_HARDWARE_REQUEST_BURST | LL_DMA_DIRECTION_PERIPH_TO_MEMORY;
    DMA_ADC1_LLi_reg[LL_DMA_NODE_CBR1_REG_OFFSET] = sizeof(g_adc1_dma_buf);
    DMA_ADC1_LLi_reg[LL_DMA_NODE_CSAR_REG_OFFSET] = (uint32_t)&ADC1->DR;
    DMA_ADC1_LLi_reg[LL_DMA_NODE_CDAR_REG_OFFSET] = (uint32_t)g_adc1_dma_buf;
    if (IS_DMA_2D_ADDRESSING_INSTANCE(DMA_ADC1) != 0U)
    {
      DMA_ADC1_LLi_reg[LL_DMA_NODE_CBR2_REG_OFFSET] = 0;
      DMA_ADC1_LLi_reg[LL_DMA_NODE_CTR3_REG_OFFSET] = 0;
      DMA_ADC1_LLi_reg[LL_DMA_NODE_CLLR_REG_OFFSET] = LL_DMA_UPDATE_ALL | ((uint32_t)&DMA_ADC1_LLi_reg & DMA_CLLR_LA);
    }
    else
    {
      DMA_ADC1_LLi_reg[LL_DMA_NODE_CLLR_REG_OFFSET - 2U] = LL_DMA_UPDATE_ALL | ((uint32_t)&DMA_ADC1_LLi_reg & DMA_CLLR_LA);
    }
    
     /* Configure DMA channel control parameters */
    LL_DMA_ConfigControl(DMA_ADC1, LL_DMA_PRIORITY_LOW_WEIGHT_LOW | LL_DMA_LINK_ALLOCATED_PORT0 | LL_DMA_LINKEDLIST_EXECUTION_Q);
    LL_DMA_SetTransferEventMode(DMA_ADC1, LL_DMA_LINKEDLIST_XFER_EVENT_Q);
    LL_DMA_SetBlkDataLength(DMA_ADC1, 0U);
    LL_DMA_SetLinkedListBaseAddr(DMA_ADC1, (uint32_t)&DMA_ADC1_LLi_reg);
    LL_DMA_ConfigLinkUpdate(DMA_ADC1, LL_DMA_UPDATE_ALL, (uint32_t)&DMA_ADC1_LLi_reg);

    LL_DMA_EnableChannel(DMA_ADC1);

    /* Disable ADC deep power down (enabled by default after reset state) */
    LL_ADC_DisableDeepPowerDown(ADC1);
    /* Enable ADC internal voltage regulator */
    LL_ADC_EnableInternalRegulator(ADC1);
    /* Delay for ADC internal voltage regulator stabilization. */
    /* Compute number of CPU cycles to wait for, from delay in us. */
    /* Note: Variable divided by 2 to compensate partially */
    /* CPU processing cycles (depends on compilation optimization). */
    /* Note: If system core clock frequency is below 200kHz, wait time */
    /* is only a few CPU processing cycles. */
    uint32_t wait_loop_index;
    wait_loop_index = ((LL_ADC_DELAY_INTERNAL_REGUL_STAB_US * (SystemCoreClock / (100000 * 2))) / 10);
    while(wait_loop_index != 0)
    {
        wait_loop_index--;
    }

    /* Make sure ADC is disabled before configuration */
    if (LL_ADC_IsEnabled(ADC1)) {
        LL_ADC_Disable(ADC1);
        while (LL_ADC_IsEnabled(ADC1)) { /* wait */ }
    }


    /* Enable ADC internal regulator and wait t ADCVREG_STUP (~20 µs) */
    LL_ADC_EnableInternalRegulator(ADC1);
    for (volatile uint32_t i = 0; i < 2000; ++i) { __NOP(); } // crude ~>20 µs

    /* Calibrate (single-ended) */
    LL_ADC_StartCalibration(ADC1, LL_ADC_IN_SINGLE_ENDED);
    while (LL_ADC_IsCalibrationOnGoing(ADC1)) { /* wait */ }
    for (volatile uint32_t i = 0; i < 2000; ++i) { __NOP(); } // stabilization


    /* Enable ADC and wait ready */
    LL_ADC_ClearFlag_ADRDY(ADC1);
    LL_ADC_Enable(ADC1);
    while (!LL_ADC_IsActiveFlag_ADRDY(ADC1)) { /* wait */ }

    /* Temp sensor stabilization (>10 µs) */
    for (volatile uint32_t i = 0; i < 2000; ++i) { __NOP(); }

    LL_ADC_REG_StartConversion(ADC1);
    LL_ADC_INJ_StartConversion(ADC1);


#if defined(ADC2_NEEDED)
    adc2_init();
#endif
}


uint32_t adc_read_vdda_mv(void)
{
    const uint16_t vref_cal = *LL_ADC_VREFINT_CAL_ADDR;
    const uint16_t vref_raw = adc1_read_raw(ADC1_CH_VREF_INT);
    if (vref_raw == 0) return 3300u;
    // VDDA ≈ 3000mV * VREFINT_CAL / VREFINT_NOW
    return (uint32_t)LL_ADC_VREFINT_CAL_VREF * (uint32_t)vref_cal / (uint32_t)vref_raw;
}

#define __LL_ADC_CALC_TEMPERATURE_DECIDEGREES(__VREFANALOG_VOLTAGE__,\
                                              __TEMPSENSOR_ADC_DATA__,\
                                              __ADC_RESOLUTION__)\
((((int32_t)*LL_ADC_TEMPSENSOR_CAL2_ADDR - (int32_t)*LL_ADC_TEMPSENSOR_CAL1_ADDR) != 0) ?       \
 (((( ((int32_t)((LL_ADC_CONVERT_DATA_RESOLUTION((__TEMPSENSOR_ADC_DATA__),     \
                                                   (__ADC_RESOLUTION__),          \
                                                   LL_ADC_RESOLUTION_12B)         \
                  * (__VREFANALOG_VOLTAGE__))                                     \
                 / LL_ADC_TEMPSENSOR_CAL_VREF)                                     \
       - (int32_t) *LL_ADC_TEMPSENSOR_CAL1_ADDR)                                         \
    ) * (int32_t)(LL_ADC_TEMPSENSOR_CAL2_TEMP - LL_ADC_TEMPSENSOR_CAL1_TEMP) * 10               \
   ) / (int32_t)((int32_t)*LL_ADC_TEMPSENSOR_CAL2_ADDR - (int32_t)*LL_ADC_TEMPSENSOR_CAL1_ADDR) \
  ) + (LL_ADC_TEMPSENSOR_CAL1_TEMP * 10)                                                 \
 )                                                                                \
 :                                                                                \
 ((int32_t)LL_ADC_TEMPERATURE_CALC_ERROR)                                         \
)

/* __LL_ADC_CALC_TEMPERATURE (used previously here) returns whole-degree
 * Celsius only.
 *
 * This replicates the same linear-interpolation formula between the two factory
 * calibration points (TEMPSENSOR_CAL1_ADDR/CAL2_ADDR, at
 * TEMPSENSOR_CAL1_TEMP/CAL2_TEMP) that the macro itself uses internally,
 * but carries one extra digit of precision through the division instead
 * of losing it, so the result is in tenths of a degree C (deci-degrees)
 */
float adc_read_mcu_temp_c(void)
{
    const uint16_t ts_raw = adc1_read_raw(ADC1_CH_TEMP);
#if USE_VREF_IN_CHANNEL
    const uint32_t vdda_mv = adc_read_vdda_mv();
#else
    const uint32_t vdda_mv = ADC_VDDA_ASSUMED_mV;
#endif
    const int32_t t_x10 = __LL_ADC_CALC_TEMPERATURE_DECIDEGREES(vdda_mv, ts_raw, LL_ADC_RESOLUTION_12B);

    return (float)t_x10 / 10.0f;
}
