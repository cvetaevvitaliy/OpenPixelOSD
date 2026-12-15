/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "main.h"
#include "video_overlay.h"

void TIM1_Init(void)
{
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_TIM1);
    
    /* OPAMP - TIM1 cc2 DMA configuration */
    LL_DMA_SetPeriphRequest(DMA_OSD_OPAMP, LL_GPDMA1_REQUEST_TIM1_CC2);
    LL_DMA_SetDataTransferDirection(DMA_OSD_OPAMP, LL_DMA_DIRECTION_MEMORY_TO_PERIPH);
    LL_DMA_SetChannelPriorityLevel(DMA_OSD_OPAMP, LL_DMA_PRIORITY_HIGH);
    LL_DMA_ConfigTransfer(DMA_OSD_OPAMP,
                          (LL_DMA_SRC_ADDR_INCREMENTED | LL_DMA_SRC_DATA_WIDTH_WORD | \
                          LL_DMA_DEST_ADDR_FIXED | LL_DMA_DEST_DATA_WIDTH_WORD));
    LL_DMA_SetHWRequestMode(DMA_OSD_OPAMP, LL_DMA_HARDWARE_REQUEST_BURST);
    LL_DMA_SetDestAddress(DMA_OSD_OPAMP, (uint32_t)&OPAMP3->CSR);


    /* DAC - TIM1 UPD DMA configuration */
    LL_DMA_SetPeriphRequest(DMA_OSD_DAC, LL_GPDMA1_REQUEST_TIM1_UPD);
    LL_DMA_SetDataTransferDirection(DMA_OSD_DAC, LL_DMA_DIRECTION_MEMORY_TO_PERIPH);
    LL_DMA_SetChannelPriorityLevel(DMA_OSD_DAC, LL_DMA_PRIORITY_HIGH);
    LL_DMA_ConfigTransfer(DMA_OSD_DAC,
                          (LL_DMA_SRC_ADDR_INCREMENTED | LL_DMA_SRC_DATA_WIDTH_HALFWORD | \
                          LL_DMA_DEST_ADDR_FIXED | LL_DMA_DEST_DATA_WIDTH_WORD));
    LL_DMA_SetHWRequestMode(DMA_OSD_DAC, LL_DMA_HARDWARE_REQUEST_BURST);
    LL_DMA_SetDestAddress(DMA_OSD_DAC, (uint32_t)&DAC6->DHR12R1);


    /* Timer configuration */
    LL_TIM_SetPrescaler(TIM1, 0);
    LL_TIM_SetCounterMode(TIM1, LL_TIM_COUNTERMODE_UP);
    LL_TIM_SetAutoReload(TIM1, TIM1_AUTORELOAD);
    LL_TIM_SetClockDivision(TIM1, LL_TIM_CLOCKDIVISION_DIV1);
    LL_TIM_SetClockDivision2(TIM1, LL_TIM_CLOCKDIVISION2_DIV1);
    LL_TIM_SetClockSource(TIM1, LL_TIM_CLK_INTERNAL);

    /* Compare Unit 1 Configuration */
    LL_TIM_OC_SetMode(TIM1, LL_TIM_CHANNEL_CH1, LL_TIM_OCMODE_PWM1);
    LL_TIM_OC_SetCompareValue(TIM1, LL_TIM_OC_COMPARE_UNIT_1, TIM1_AUTORELOAD/2);
    //LL_TIM_OC_EnablePreload(TIM1, LL_TIM_CHANNEL_CH1);

    /* Compare Unit 2 Configuration */
    LL_TIM_OC_SetMode(TIM1, LL_TIM_CHANNEL_CH2, LL_TIM_OCMODE_PWM1);
    LL_TIM_OC_SetCompareValue(TIM1, LL_TIM_OC_COMPARE_UNIT_2, OPAMP_DELAY);
    //LL_TIM_OC_EnablePreload(TIM1, LL_TIM_CHANNEL_CH2);

    /* Disable update interrupt with update generation (UG)
      by changing update request source (URS) to avoid update flag (UIF) */
    LL_TIM_SetUpdateSource(TIM1, LL_TIM_UPDATESOURCE_COUNTER);
    /* Generate an update event to reload the prescaler
      and the repetition counter (if applicable) values immediately */
    //LL_TIM_GenerateEvent_UPDATE(TIM1);

    /* Slave Mode Configuration */
    LL_TIM_SetSlaveMode(TIM1, LL_TIM_SLAVEMODE_COMBINED_RESET_TRIGGER);
    LL_TIM_SetTriggerInput(TIM1, LL_TIM_TS_ITR14);

    /* Master Mode Configuration */
    //LL_TIM_SetTriggerOutput(TIM1, LL_TIM_TRGO_UPDATE);
    

    //LL_TIM_CC_EnableChannel(TIM1, LL_TIM_CHANNEL_CH1);
    //LL_TIM_CC_EnableChannel(TIM1, LL_TIM_CHANNEL_CH2);
    //LL_TIM_EnableCounter(TIM1);

}

void TIM3_Init(void)
{
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_TIM3);

  /* Timer configuration to reach the output frequency at 0 Hz */
    LL_TIM_SetPrescaler(TIM3, 0);
    LL_TIM_SetCounterMode(TIM3, LL_TIM_COUNTERMODE_UP);
    LL_TIM_SetAutoReload(TIM3, 4294967295); 
    LL_TIM_SetClockDivision(TIM3, LL_TIM_CLOCKDIVISION_DIV1);
    LL_TIM_SetClockDivision2(TIM3, LL_TIM_CLOCKDIVISION2_DIV1);
    LL_TIM_SetClockSource(TIM3, LL_TIM_CLK_INTERNAL);

    /* Channel 1 Configuration */
    LL_TIM_IC_SetSource(TIM3, LL_TIM_TIM3_TI1_COMP5_OUT);
    LL_TIM_IC_Config(TIM3, LL_TIM_CHANNEL_CH1, LL_TIM_ACTIVEINPUT_DIRECT | LL_TIM_ICPSC_DIV1 | LL_TIM_IC_FILTER_FDIV8_N6 | LL_TIM_IC_POLARITY_RISING);

    /* Channel 2 Configuration */
    LL_TIM_IC_SetSource(TIM3, LL_TIM_TIM3_TI2_COMP4_OUT);
    LL_TIM_IC_Config(TIM3, LL_TIM_CHANNEL_CH2, LL_TIM_ACTIVEINPUT_DIRECT | LL_TIM_ICPSC_DIV1 | LL_TIM_IC_FILTER_FDIV8_N6 | LL_TIM_IC_POLARITY_RISING);

    /* Compare Unit 3 Configuration */
    LL_TIM_OC_SetMode(TIM3, LL_TIM_CHANNEL_CH3, LL_TIM_OCMODE_PWM1);
    LL_TIM_OC_SetCompareValue(TIM3, LL_TIM_OC_COMPARE_UNIT_3, NS_TO_TICKS(VISIBLE_LINE_END_NS));
    LL_TIM_OC_EnablePreload(TIM3, LL_TIM_CHANNEL_CH3);

    /* Compare Unit 4 Configuration */
    LL_TIM_OC_SetMode(TIM3, LL_TIM_CHANNEL_CH4, LL_TIM_OCMODE_PWM1);
    LL_TIM_OC_SetCompareValue(TIM3, LL_TIM_OC_COMPARE_UNIT_4, NS_TO_TICKS(BLACK_LEVEL_ADC_DELAY_NS));
    LL_TIM_OC_EnableFast(TIM3, LL_TIM_CHANNEL_CH4);

    /* Disable update interrupt with update generation (UG)
      by changing update request source (URS) to avoid update flag (UIF) */
    LL_TIM_SetUpdateSource(TIM3, LL_TIM_UPDATESOURCE_COUNTER);
    /* Generate an update event to reload the prescaler
      and the repetition counter (if applicable) values immediately */
    LL_TIM_GenerateEvent_UPDATE(TIM3);

    /* Update Event Management */
    LL_TIM_EnableUpdateEvent(TIM3);

    /* External Trigger Configuration */
    LL_TIM_SetETRSource(TIM3, LL_TIM_TIM3_ETR_IN_COMP4_OUT);
    LL_TIM_ConfigETR(TIM3, LL_TIM_ETR_POLARITY_NONINVERTED, LL_TIM_ETR_PRESCALER_DIV1 | LL_TIM_ETR_SYNC_PRESCALER_DIV1, LL_TIM_ETR_FILTER_FDIV8_N8);

    /* Slave Mode Configuration */
    LL_TIM_SetSlaveMode(TIM3, LL_TIM_SLAVEMODE_RESET);
    LL_TIM_SetTriggerInput(TIM3, LL_TIM_TS_ETRF);

    /* Master Mode Configuration */
    LL_TIM_SetTriggerOutput(TIM3, LL_TIM_TRGO_RESET);


    /* Enable the Timer global interrupt */
    NVIC_SetPriority(TIM3_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 1, 0));
    NVIC_EnableIRQ(TIM3_IRQn);


    LL_TIM_DisableIT_TRIG(TIM3);
    LL_TIM_DisableDMAReq_TRIG(TIM3);
    LL_TIM_DisableMasterSlaveMode(TIM3);
    

    LL_TIM_CC_EnableChannel(TIM3, LL_TIM_CHANNEL_CH3);
    LL_TIM_CC_EnableChannel(TIM3, LL_TIM_CHANNEL_CH4);
    LL_TIM_EnableAllOutputs(TIM3);


}

#ifdef USE_COLOR
void TIM2_Init(void)
{
  
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_TIM2);

  /* Timer configuration to reach the output frequency at 0 Hz */
  LL_TIM_SetPrescaler(TIM2, 0);
  LL_TIM_SetCounterMode(TIM2, LL_TIM_COUNTERMODE_UP);
  LL_TIM_SetAutoReload(TIM2, 4294967295);
  LL_TIM_SetClockDivision(TIM2, LL_TIM_CLOCKDIVISION_DIV1);
  LL_TIM_SetClockDivision2(TIM2, LL_TIM_CLOCKDIVISION2_DIV1);
  LL_TIM_SetClockSource(TIM2, LL_TIM_CLK_INTERNAL);

  /* Compare Unit 1 Configuration */
  LL_TIM_OC_SetMode(TIM2, LL_TIM_CHANNEL_CH1, LL_TIM_OCMODE_PWM1);
  LL_TIM_OC_SetCompareValue(TIM2, LL_TIM_OC_COMPARE_UNIT_1, NS_TO_TICKS(COLOR_BURST_SYNC_GATE_CLOSE_NS));
  LL_TIM_OC_EnablePreload(TIM2, LL_TIM_CHANNEL_CH1);

  /* Compare Unit 1 Configuration */
  LL_TIM_OC_SetMode(TIM2, LL_TIM_CHANNEL_CH2, LL_TIM_OCMODE_PWM1);
  LL_TIM_OC_SetCompareValue(TIM2, LL_TIM_OC_COMPARE_UNIT_2, 1);
  LL_TIM_OC_EnablePreload(TIM2, LL_TIM_CHANNEL_CH2);

  /* Disable update interrupt with update generation (UG)
     by changing update request source (URS) to avoid update flag (UIF) */
  LL_TIM_SetUpdateSource(TIM2, LL_TIM_UPDATESOURCE_COUNTER);
  /* Generate an update event to reload the prescaler
     and the repetition counter (if applicable) values immediately */
  LL_TIM_GenerateEvent_UPDATE(TIM2);

  /* Update Event Management */
  LL_TIM_SetUpdateSource(TIM2, LL_TIM_UPDATESOURCE_REGULAR);
  LL_TIM_EnableUpdateEvent(TIM2);

  /* External Trigger Configuration */
  LL_TIM_SetETRSource(TIM2, LL_TIM_TIM2_ETR_IN_COMP5_OUT);
  LL_TIM_ConfigETR(TIM2, LL_TIM_ETR_POLARITY_NONINVERTED, LL_TIM_ETR_PRESCALER_DIV1 | LL_TIM_ETR_SYNC_PRESCALER_DIV1, LL_TIM_ETR_FILTER_FDIV8_N8);

  /* Slave Mode Configuration */
  LL_TIM_SetSlaveMode(TIM2, LL_TIM_SLAVEMODE_RESET);
  LL_TIM_SetTriggerInput(TIM2, LL_TIM_TS_ETRF);

    /* Master Mode Configuration */
  LL_TIM_SetTriggerOutput(TIM2, LL_TIM_TRGO_CC1IF);

  /* No GPIO configuration required for TIM2 */

  /* Enable the Timer global interrupt */
  NVIC_SetPriority(TIM2_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 0, 0));
  NVIC_EnableIRQ(TIM2_IRQn);

}
#endif

void TIM7_Init(void)
{
    
}

void TIM8_Init(void)
{
  LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_TIM8);

  /* Timer configuration to reach the output frequency at 800 kHz */
  LL_TIM_SetPrescaler(TIM8, 0);
  LL_TIM_SetCounterMode(TIM8, LL_TIM_COUNTERMODE_UP);
  LL_TIM_SetAutoReload(TIM8, 349);
  LL_TIM_SetClockDivision(TIM8, LL_TIM_CLOCKDIVISION_DIV1);
  LL_TIM_SetClockDivision2(TIM8, LL_TIM_CLOCKDIVISION2_DIV1);
  LL_TIM_SetClockSource(TIM8, LL_TIM_CLK_INTERNAL);

  /* Channel 3 Configuration */
  LL_TIM_OC_SetPolarity(TIM8, LL_TIM_CHANNEL_CH3, LL_TIM_OCPOLARITY_HIGH);
  LL_TIM_OC_SetIdleState(TIM8, LL_TIM_CHANNEL_CH3, LL_TIM_OCIDLESTATE_RESET);
  LL_TIM_OC_SetOverrideState(TIM8, LL_TIM_CHANNEL_CH3, LL_TIM_OCOVERRIDE_RESET);
  LL_TIM_OC_SetBreakMode(TIM8, LL_TIM_CHANNEL_CH3, LL_TIM_OCBREAKMODE_IMMEDIATE);

  /* Compare Unit 3 Configuration */
  LL_TIM_OC_SetMode(TIM8, LL_TIM_CHANNEL_CH3, LL_TIM_OCMODE_PWM1);
  LL_TIM_OC_SetCompareValue(TIM8, LL_TIM_OC_COMPARE_UNIT_3, 50);
  LL_TIM_OC_EnablePreload(TIM8, LL_TIM_CHANNEL_CH3);

  /* Disable update interrupt with update generation (UG)
     by changing update request source (URS) to avoid update flag (UIF) */
  LL_TIM_SetUpdateSource(TIM8, LL_TIM_UPDATESOURCE_COUNTER);
  /* Generate an update event to reload the prescaler
     and the repetition counter (if applicable) values immediately */
  LL_TIM_GenerateEvent_UPDATE(TIM8);


  /* Master Mode Configuration */
  LL_TIM_SetTriggerOutput(TIM8, LL_TIM_TRGO_UPDATE);
  LL_TIM_SetTriggerOutput2(TIM8, LL_TIM_TRGO2_RESET);
  //LL_TIM_SetTriggerOutput2Postscaler(TIM8, 0);


  LL_TIM_EnableCounter(TIM8);
  LL_TIM_CC_EnableChannel(TIM8, LL_TIM_CHANNEL_CH3);
  LL_TIM_EnableAllOutputs(TIM8);

  LL_TIM_EnableDMAReq_UPDATE(TIM8);


  /* ### TIM8 GPIO Configuration ########################### */
  LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOB);
  /**
    [GPIO Pin] ------> [Signal Name]
       PB9     ------>   TIM8_CH3
    **/

  LL_GPIO_SetPinSpeed(GPIOB, LL_GPIO_PIN_9, LL_GPIO_SPEED_FREQ_LOW);
  LL_GPIO_SetPinOutputType(GPIOB, LL_GPIO_PIN_9, LL_GPIO_OUTPUT_PUSHPULL);
  LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_9, LL_GPIO_PULL_NO);
  LL_GPIO_SetAFPin_8_15(GPIOB, LL_GPIO_PIN_9, LL_GPIO_AF_10);
  LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_9, LL_GPIO_MODE_ALTERNATE);


  /* RGB LED DMA */
  LL_DMA_SetPeriphRequest(DMA_RGBLED, LL_GPDMA2_REQUEST_TIM8_UPD);
  LL_DMA_SetDataTransferDirection(DMA_RGBLED, LL_DMA_DIRECTION_MEMORY_TO_PERIPH);
  LL_DMA_SetChannelPriorityLevel(DMA_RGBLED, LL_DMA_PRIORITY_LOW_WEIGHT_LOW);
  LL_DMA_ConfigTransfer(DMA_RGBLED,
                        (LL_DMA_SRC_ADDR_INCREMENTED | LL_DMA_SRC_DATA_WIDTH_BYTE | \
                         LL_DMA_DEST_ADDR_FIXED | LL_DMA_DEST_DATA_WIDTH_WORD));
  LL_DMA_SetHWRequestMode(DMA_RGBLED, LL_DMA_HARDWARE_REQUEST_BURST);


}

void TIM15_Init(void)
{
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_TIM15);

    /* Timer configuration to reach the output frequency at 1.939393 MHz */
    LL_TIM_SetPrescaler(TIM15, 0);
    LL_TIM_SetCounterMode(TIM15, LL_TIM_COUNTERMODE_UP);
    LL_TIM_SetAutoReload(TIM15, LINE_START_DELAY);
    LL_TIM_SetClockDivision(TIM15, LL_TIM_CLOCKDIVISION_DIV1);
    LL_TIM_SetClockDivision2(TIM15, LL_TIM_CLOCKDIVISION2_DIV1);
    LL_TIM_SetClockSource(TIM15, LL_TIM_CLK_INTERNAL);

    LL_TIM_EnableOnePulseMode(TIM15);

    /* Disable update interrupt with update generation (UG)
      by changing update request source (URS) to avoid update flag (UIF) */
    LL_TIM_SetUpdateSource(TIM15, LL_TIM_UPDATESOURCE_COUNTER);
    /* Generate an update event to reload the prescaler
      and the repetition counter (if applicable) values immediately */
    LL_TIM_GenerateEvent_UPDATE(TIM15);

    /* Update Event Management */
    LL_TIM_EnableUpdateEvent(TIM15);

    /* Slave Mode Configuration */
    LL_TIM_SetSlaveMode(TIM15, LL_TIM_SLAVEMODE_COMBINED_RESET_TRIGGER);
    LL_TIM_SetTriggerInput(TIM15, LL_TIM_TS_ITR2);

    /* Master Mode Configuration */
    LL_TIM_SetTriggerOutput(TIM15, LL_TIM_TRGO_UPDATE);

    LL_TIM_EnableDMAReq_UPDATE(TIM15);

}

__attribute__((section("non_cacheable_area"), aligned(8)))
static uint32_t DMA_VIDEO_GEN_DAC_LLi_reg[LL_DMA_NODE_REGISTER_NUM] = {0};

uint32_t *DMA_VIDEO_GEN_DAC_get_lli_reg(void)
{
  return DMA_VIDEO_GEN_DAC_LLi_reg;
}

__attribute__((section("non_cacheable_area"), aligned(8)))
static uint32_t DMA_VIDEO_GEN_TIM_LLi_reg[LL_DMA_NODE_REGISTER_NUM] = {0};

uint32_t *DMA_VIDEO_GEN_TIM_get_lli_reg(void)
{
  return DMA_VIDEO_GEN_TIM_LLi_reg;
}



void TIM17_Init(void)
{
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_TIM17);

    /* Sync generator DMA1 CH5*/
    DMA_VIDEO_GEN_DAC_LLi_reg[LL_DMA_NODE_CTR1_REG_OFFSET] = LL_DMA_SRC_ADDR_INCREMENTED | LL_DMA_SRC_DATA_WIDTH_HALFWORD | \
                                                      LL_DMA_DEST_ADDR_FIXED | LL_DMA_DEST_DATA_WIDTH_WORD;
    DMA_VIDEO_GEN_DAC_LLi_reg[LL_DMA_NODE_CTR2_REG_OFFSET] = LL_GPDMA1_REQUEST_TIM17_CC1 | LL_DMA_HARDWARE_REQUEST_BURST | LL_DMA_DIRECTION_MEMORY_TO_PERIPH;
    DMA_VIDEO_GEN_DAC_LLi_reg[LL_DMA_NODE_CLLR_REG_OFFSET - 2U] = LL_DMA_UPDATE_ALL | ((uint32_t)&DMA_VIDEO_GEN_DAC_LLi_reg & DMA_CLLR_LA);
    if (IS_DMA_2D_ADDRESSING_INSTANCE(DMA_VIDEO_GEN_DAC) != 0U)
    {
      DMA_VIDEO_GEN_DAC_LLi_reg[LL_DMA_NODE_CBR2_REG_OFFSET] = 0;
      DMA_VIDEO_GEN_DAC_LLi_reg[LL_DMA_NODE_CTR3_REG_OFFSET] = 0;
      DMA_VIDEO_GEN_DAC_LLi_reg[LL_DMA_NODE_CLLR_REG_OFFSET] = LL_DMA_UPDATE_ALL | ((uint32_t)&DMA_VIDEO_GEN_DAC_LLi_reg & DMA_CLLR_LA);
    }
    else
    {
      DMA_VIDEO_GEN_DAC_LLi_reg[LL_DMA_NODE_CLLR_REG_OFFSET - 2U] = LL_DMA_UPDATE_ALL | ((uint32_t)&DMA_VIDEO_GEN_DAC_LLi_reg & DMA_CLLR_LA);
    }


    LL_DMA_ConfigControl(DMA_VIDEO_GEN_DAC, LL_DMA_PRIORITY_LOW_WEIGHT_MID | LL_DMA_LINK_ALLOCATED_PORT0 | LL_DMA_LINKEDLIST_EXECUTION_Q);
    LL_DMA_SetTransferEventMode(DMA_VIDEO_GEN_DAC, LL_DMA_LINKEDLIST_XFER_EVENT_Q);
    LL_DMA_SetBlkDataLength(DMA_VIDEO_GEN_DAC, 0U);
    LL_DMA_SetLinkedListBaseAddr(DMA_VIDEO_GEN_DAC, (uint32_t)&DMA_VIDEO_GEN_DAC_LLi_reg);
    LL_DMA_ConfigLinkUpdate(DMA_VIDEO_GEN_DAC, LL_DMA_UPDATE_ALL, (uint32_t)&DMA_VIDEO_GEN_DAC_LLi_reg);
    

    /* Video timing DMA1 CH6 */
    DMA_VIDEO_GEN_TIM_LLi_reg[LL_DMA_NODE_CTR1_REG_OFFSET] = LL_DMA_SRC_ADDR_INCREMENTED | LL_DMA_SRC_DATA_WIDTH_HALFWORD | \
                                                      LL_DMA_DEST_ADDR_FIXED | LL_DMA_DEST_DATA_WIDTH_WORD;
    DMA_VIDEO_GEN_TIM_LLi_reg[LL_DMA_NODE_CTR2_REG_OFFSET] = LL_GPDMA1_REQUEST_TIM17_UPD| LL_DMA_HARDWARE_REQUEST_BURST | LL_DMA_DIRECTION_MEMORY_TO_PERIPH;
    if (IS_DMA_2D_ADDRESSING_INSTANCE(DMA_VIDEO_GEN_TIM) != 0U)
    {
      DMA_VIDEO_GEN_TIM_LLi_reg[LL_DMA_NODE_CBR2_REG_OFFSET] = 0;
      DMA_VIDEO_GEN_TIM_LLi_reg[LL_DMA_NODE_CTR3_REG_OFFSET] = 0;
      DMA_VIDEO_GEN_TIM_LLi_reg[LL_DMA_NODE_CLLR_REG_OFFSET] = LL_DMA_UPDATE_ALL | ((uint32_t)&DMA_VIDEO_GEN_TIM_LLi_reg & DMA_CLLR_LA);
    }
    else
    {
      DMA_VIDEO_GEN_TIM_LLi_reg[LL_DMA_NODE_CLLR_REG_OFFSET - 2U] = LL_DMA_UPDATE_ALL | ((uint32_t)&DMA_VIDEO_GEN_TIM_LLi_reg & DMA_CLLR_LA);
    }

    LL_DMA_ConfigControl(DMA_VIDEO_GEN_TIM, LL_DMA_PRIORITY_LOW_WEIGHT_MID | LL_DMA_LINK_ALLOCATED_PORT0 | LL_DMA_LINKEDLIST_EXECUTION_Q);
    LL_DMA_SetTransferEventMode(DMA_VIDEO_GEN_TIM, LL_DMA_LINKEDLIST_XFER_EVENT_Q);
    LL_DMA_SetBlkDataLength(DMA_VIDEO_GEN_TIM, 0U);
    LL_DMA_SetLinkedListBaseAddr(DMA_VIDEO_GEN_TIM, (uint32_t)&DMA_VIDEO_GEN_TIM_LLi_reg);
    LL_DMA_ConfigLinkUpdate(DMA_VIDEO_GEN_TIM, LL_DMA_UPDATE_ALL, (uint32_t)&DMA_VIDEO_GEN_TIM_LLi_reg);


    /* Timer configuration to reach the output frequency at 11.84 kHz */
    LL_TIM_SetPrescaler(TIM17, 0);
    LL_TIM_SetCounterMode(TIM17, LL_TIM_COUNTERMODE_UP);
    LL_TIM_SetAutoReload(TIM17, 5000);
    LL_TIM_SetClockDivision(TIM17, LL_TIM_CLOCKDIVISION_DIV1);
    LL_TIM_SetClockDivision2(TIM17, LL_TIM_CLOCKDIVISION2_DIV1);
    LL_TIM_SetClockSource(TIM17, LL_TIM_CLK_INTERNAL);

    /* Compare Unit 1 Configuration */
    LL_TIM_OC_SetMode(TIM17, LL_TIM_CHANNEL_CH1, LL_TIM_OCMODE_PWM1);
    LL_TIM_OC_SetCompareValue(TIM17, LL_TIM_OC_COMPARE_UNIT_1, 5);
    LL_TIM_OC_EnablePreload(TIM17, LL_TIM_CHANNEL_CH1);

    /* Disable update interrupt with update generation (UG)
      by changing update request source (URS) to avoid update flag (UIF) */
    LL_TIM_SetUpdateSource(TIM17, LL_TIM_UPDATESOURCE_COUNTER);
    /* Generate an update event to reload the prescaler
      and the repetition counter (if applicable) values immediately */
    LL_TIM_GenerateEvent_UPDATE(TIM17);


    /* Update Event Management */
    LL_TIM_SetUpdateSource(TIM17, LL_TIM_UPDATESOURCE_REGULAR);
    LL_TIM_EnableUpdateEvent(TIM17);
    
      /* Enable the Timer global interrupt */
    NVIC_SetPriority(TIM17_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 1, 0));
    NVIC_EnableIRQ(TIM17_IRQn);
    
    LL_TIM_DisableIT_CC1(TIM17);
    LL_TIM_EnableDMAReq_CC1(TIM17);
    LL_TIM_EnableDMAReq_UPDATE(TIM17);


}



#ifdef USE_COLOR
void HRTIM1_Init(void)
{ 
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_HRTIM1);

    /* HRTIM - TIM1 cc1 DMA configuration */
    LL_DMA_SetPeriphRequest(DMA_OSD_COLOR, LL_GPDMA1_REQUEST_TIM1_CC1);
    LL_DMA_SetDataTransferDirection(DMA_OSD_COLOR, LL_DMA_DIRECTION_MEMORY_TO_PERIPH);
    LL_DMA_SetChannelPriorityLevel(DMA_OSD_COLOR, LL_DMA_PRIORITY_HIGH);
    LL_DMA_ConfigTransfer(DMA_OSD_COLOR,
                          (LL_DMA_SRC_ADDR_INCREMENTED | LL_DMA_SRC_DATA_WIDTH_WORD | \
                          LL_DMA_DEST_ADDR_FIXED | LL_DMA_DEST_DATA_WIDTH_WORD));
    LL_DMA_SetHWRequestMode(DMA_OSD_COLOR, LL_DMA_HARDWARE_REQUEST_BURST);
    LL_DMA_SetDestAddress(DMA_OSD_COLOR, (uint32_t)&HRTIM1->sTimerxRegs[1].CMP1CxR);


    LL_HRTIM_SetSyncOutSrc(HRTIM1, LL_HRTIM_SYNCOUT_SRC_TIMA_CMP1);
    LL_HRTIM_SetSyncOutConfig(HRTIM1, LL_HRTIM_SYNCOUT_POSITIVE_PULSE);
    //LL_HRTIM_SetSyncInSrc(HRTIM1, LL_HRTIM_SYNCIN_SRC_EXTERNAL_EVENT);
    //LL_HRTIM_ConfigDLLCalibration(HRTIM1, LL_HRTIM_DLLCALIBRATION_MODE_SINGLESHOT, LL_HRTIM_DLLCALIBRATION_RATE_0);
    LL_HRTIM_SetDLLCalibrationRate(HRTIM1, LL_HRTIM_DLLCALIBRATION_RATE_0);
    LL_HRTIM_StartDLLCalibration(HRTIM1);

    while(LL_HRTIM_IsActiveFlag_DLLRDY(HRTIM1) == 0UL){}

      /* HRTIM external events configuration */
    LL_HRTIM_EE_SetPrescaler(HRTIM1, LL_HRTIM_EE_PRESCALER_DIV1);

    LL_HRTIM_EE_SetSrc(HRTIM1, LL_HRTIM_EEV2, LL_HRTIM_EEV2SRC_COMP4);
    LL_HRTIM_EE_SetSensitivity(HRTIM1, LL_HRTIM_EEV2, LL_HRTIM_EE_SENSITIVITY_LEVEL);
    LL_HRTIM_EE_SetPolarity(HRTIM1, LL_HRTIM_EEV2, LL_HRTIM_EE_POLARITY_HIGH);
    LL_HRTIM_EE_SetFastMode(HRTIM1, LL_HRTIM_EEV2, LL_HRTIM_EE_FASTMODE_DISABLE);

    LL_HRTIM_EE_SetSrc(HRTIM1, LL_HRTIM_EEV4, LL_HRTIM_EEV4SRC_COMP5);
    LL_HRTIM_EE_SetSensitivity(HRTIM1, LL_HRTIM_EEV4, LL_HRTIM_EE_SENSITIVITY_LEVEL);
    LL_HRTIM_EE_SetPolarity(HRTIM1, LL_HRTIM_EEV4, LL_HRTIM_EE_POLARITY_HIGH);
    LL_HRTIM_EE_SetFastMode(HRTIM1, LL_HRTIM_EEV4, LL_HRTIM_EE_FASTMODE_DISABLE);

    LL_HRTIM_EE_SetSrc(HRTIM1, LL_HRTIM_EEV6, LL_HRTIM_EEV6SRC_COMP1);
    LL_HRTIM_EE_SetSensitivity(HRTIM1, LL_HRTIM_EEV6, LL_HRTIM_EE_SENSITIVITY_LEVEL);
    LL_HRTIM_EE_SetPolarity(HRTIM1, LL_HRTIM_EEV6, LL_HRTIM_EE_POLARITY_HIGH);
    LL_HRTIM_EE_SetFilter(HRTIM1, LL_HRTIM_EEV6, LL_HRTIM_FDIV1);

    while(LL_HRTIM_IsActiveFlag_DLLRDY(HRTIM1) == 0UL){}

    /* Timer A configuration */
    LL_HRTIM_TIM_SetPrescaler(HRTIM1, LL_HRTIM_TIMA, LL_HRTIM_PRESCALERRATIO_MUL32);
    LL_HRTIM_TIM_SetPeriod(HRTIM1, LL_HRTIM_TIMA, 2021);
    LL_HRTIM_TIM_SetCounterMode(HRTIM1, LL_HRTIM_TIMA, LL_HRTIM_MODE_CONTINUOUS);
    LL_HRTIM_TIM_SetCountingMode(HRTIM1, LL_HRTIM_TIMA, LL_HRTIM_COUNTING_MODE_UP);

    LL_HRTIM_TIM_EnableStartOnSync(HRTIM1, LL_HRTIM_TIMA);
    LL_HRTIM_TIM_EnableResetOnSync(HRTIM1, LL_HRTIM_TIMA);
    LL_HRTIM_TIM_DisableStartOnSync(HRTIM1, LL_HRTIM_TIMA);
    LL_HRTIM_TIM_DisableResetOnSync(HRTIM1, LL_HRTIM_TIMA);
    LL_HRTIM_TIM_SetUpdateTrig(HRTIM1, LL_HRTIM_TIMA, LL_HRTIM_UPDATETRIG_RESET);
    LL_HRTIM_TIM_SetResetTrig(HRTIM1, LL_HRTIM_TIMA, LL_HRTIM_RESETTRIG_TIMA_TBCMP1);

    LL_HRTIM_TIM_DisablePreload(HRTIM1, LL_HRTIM_TIMA);
    LL_HRTIM_TIM_EnableResyncUpdate(HRTIM1, LL_HRTIM_TIMA);
    LL_HRTIM_TIM_SetCompareValue(HRTIM1, LL_HRTIM_TIMA, LL_HRTIM_COMPARE_UNIT_1, 100);
    LL_HRTIM_TIM_SetCompareValue(HRTIM1, LL_HRTIM_TIMA, LL_HRTIM_COMPARE_UNIT_2, 1000);

    LL_HRTIM_ForceUpdate(HRTIM1, LL_HRTIM_TIMA);
    LL_HRTIM_TIM_CounterEnable(HRTIM1, LL_HRTIM_TIMA);


    // TIMER B (phase sync timer)
    LL_HRTIM_TIM_SetPrescaler(HRTIM1, LL_HRTIM_TIMB, LL_HRTIM_PRESCALERRATIO_MUL32);
    LL_HRTIM_TIM_SetPeriod(HRTIM1, LL_HRTIM_TIMB, 2021);
    LL_HRTIM_TIM_SetCounterMode(HRTIM1, LL_HRTIM_TIMB, LL_HRTIM_MODE_CONTINUOUS);
    LL_HRTIM_TIM_SetCountingMode(HRTIM1, LL_HRTIM_TIMB, LL_HRTIM_COUNTING_MODE_UP);

    LL_HRTIM_TIM_EnableStartOnSync(HRTIM1, LL_HRTIM_TIMB);
    LL_HRTIM_TIM_EnableResetOnSync(HRTIM1, LL_HRTIM_TIMB);
    LL_HRTIM_TIM_SetUpdateTrig(HRTIM1, LL_HRTIM_TIMB, LL_HRTIM_UPDATETRIG_NONE);
    LL_HRTIM_TIM_SetResetTrig(HRTIM1, LL_HRTIM_TIMB, LL_HRTIM_RESETTRIG_EEVD);

    LL_HRTIM_TIM_DisablePreload(HRTIM1, LL_HRTIM_TIMB);
    LL_HRTIM_TIM_EnableResyncUpdate(HRTIM1, LL_HRTIM_TIMB);
    LL_HRTIM_TIM_SetCompareValue(HRTIM1, LL_HRTIM_TIMB, LL_HRTIM_COMPARE_UNIT_1, 1010);
    LL_HRTIM_TIM_SetCompareValue(HRTIM1, LL_HRTIM_TIMB, LL_HRTIM_COMPARE_UNIT_2, 1010);
    LL_HRTIM_TIM_SetCaptureTrig(HRTIM1, LL_HRTIM_TIMB, LL_HRTIM_CAPTURE_UNIT_1, LL_HRTIM_CAPTURETRIG_TIMB_TCCMP1);

    LL_HRTIM_ForceUpdate(HRTIM1, LL_HRTIM_TIMB);
    LL_HRTIM_TIM_CounterEnable(HRTIM1, LL_HRTIM_TIMB);

    while(LL_HRTIM_IsActiveFlag_DLLRDY(HRTIM1) == 0){}


    // TIMER C (phase shift reference timer)
    LL_HRTIM_TIM_SetPrescaler(HRTIM1, LL_HRTIM_TIMC, LL_HRTIM_PRESCALERRATIO_MUL32);
    LL_HRTIM_TIM_SetCounterMode(HRTIM1, LL_HRTIM_TIMC, LL_HRTIM_MODE_CONTINUOUS);
    LL_HRTIM_TIM_SetPeriod(HRTIM1, LL_HRTIM_TIMC, 2021);
    LL_HRTIM_TIM_SetCountingMode(HRTIM1, LL_HRTIM_TIMC, LL_HRTIM_COUNTING_MODE_UP);

    LL_HRTIM_TIM_DisableStartOnSync(HRTIM1, LL_HRTIM_TIMC);
    LL_HRTIM_TIM_EnableResetOnSync(HRTIM1, LL_HRTIM_TIMC);
    LL_HRTIM_TIM_SetUpdateTrig(HRTIM1, LL_HRTIM_TIMC, LL_HRTIM_UPDATETRIG_NONE);
    LL_HRTIM_TIM_SetResetTrig(HRTIM1, LL_HRTIM_TIMC, LL_HRTIM_RESETTRIG_TIMC_TBCMP2);

    LL_HRTIM_TIM_DisablePreload(HRTIM1, LL_HRTIM_TIMC);
    LL_HRTIM_TIM_EnableResyncUpdate(HRTIM1, LL_HRTIM_TIMC);
    LL_HRTIM_TIM_SetCompareValue(HRTIM1, LL_HRTIM_TIMC, LL_HRTIM_COMPARE_UNIT_1, 1010);
    LL_HRTIM_TIM_SetCompareValue(HRTIM1, LL_HRTIM_TIMC, LL_HRTIM_COMPARE_UNIT_2, 1010);
    LL_HRTIM_TIM_SetCompareValue(HRTIM1, LL_HRTIM_TIMC, LL_HRTIM_COMPARE_UNIT_3, 100);

    LL_HRTIM_ForceUpdate(HRTIM1, LL_HRTIM_TIMC);
    LL_HRTIM_TIM_CounterEnable(HRTIM1, LL_HRTIM_TIMC);


    /* HRTIM output channels configuration */
    LL_HRTIM_OUT_SetOutputSetSrc(HRTIM1, LL_HRTIM_OUTPUT_CHA1, LL_HRTIM_OUTPUTSET_CMP1);
    LL_HRTIM_OUT_SetOutputResetSrc(HRTIM1, LL_HRTIM_OUTPUT_CHA1, LL_HRTIM_OUTPUTRESET_CMP2);
    LL_HRTIM_OUT_SetPolarity(HRTIM1, LL_HRTIM_OUTPUT_CHA1, LL_HRTIM_OUT_POSITIVE_POLARITY);
    LL_HRTIM_OUT_SetIdleLevel(HRTIM1, LL_HRTIM_OUTPUT_CHA1, LL_HRTIM_OUT_IDLELEVEL_INACTIVE);
    LL_HRTIM_OUT_SetFaultState(HRTIM1, LL_HRTIM_OUTPUT_CHA1, LL_HRTIM_OUT_FAULTSTATE_NONE);

    // Phase output
    LL_GPIO_SetPinSpeed(GPIOB, LL_GPIO_PIN_5, LL_GPIO_SPEED_FREQ_LOW);
    LL_GPIO_SetPinOutputType(GPIOB, LL_GPIO_PIN_5, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_5, LL_GPIO_PULL_NO);
    LL_GPIO_SetAFPin_0_7(GPIOB, LL_GPIO_PIN_5, LL_GPIO_AF_12);
    LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_5, LL_GPIO_MODE_ALTERNATE);

    LL_HRTIM_EnableOutput(HRTIM1, LL_HRTIM_OUTPUT_CHA1);

    /*LL_GPIO_SetPinSpeed(GPIOB, LL_GPIO_PIN_6, LL_GPIO_SPEED_FREQ_LOW);
    LL_GPIO_SetPinOutputType(GPIOB, LL_GPIO_PIN_6, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_6, LL_GPIO_PULL_NO);
    LL_GPIO_SetAFPin_0_7(GPIOB, LL_GPIO_PIN_6, LL_GPIO_AF_11);
    LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_6, LL_GPIO_MODE_ALTERNATE);

    LL_HRTIM_EnableOutput(HRTIM1, LL_HRTIM_OUTPUT_CHA2);

    LL_GPIO_SetPinSpeed(GPIOB, LL_GPIO_PIN_7, LL_GPIO_SPEED_FREQ_LOW);
    LL_GPIO_SetPinOutputType(GPIOB, LL_GPIO_PIN_7, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_7, LL_GPIO_PULL_NO);
    LL_GPIO_SetAFPin_0_7(GPIOB, LL_GPIO_PIN_7, LL_GPIO_AF_1);
    LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_7, LL_GPIO_MODE_ALTERNATE);
    
    LL_HRTIM_EnableOutput(HRTIM1, LL_HRTIM_OUTPUT_CHB1);*/

}

void TIM_color_init(void) 
{
    TIM2_Init();
    HRTIM1_Init();
}
#endif


void TIM_OSD_init(void) 
{
    TIM1_Init(); // TIM1 for video line generation
    TIM3_Init(); // TIM3 detect HSYNC VSYNC video input
    TIM15_Init(); // TIM15 delay for video line generation start
    TIM17_Init(); // TIM17 for video generator
    
    LL_TIM_EnableIT_CC2(TIM_SYNC);
    LL_TIM_EnableIT_CC3(TIM_SYNC);
    LL_TIM_EnableCounter(TIM_SYNC);
    LL_TIM_CC_EnableChannel(TIM_SYNC, LL_TIM_CHANNEL_CH2);

    LL_TIM_EnableIT_UPDATE(TIM17);
}
