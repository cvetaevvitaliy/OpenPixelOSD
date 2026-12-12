/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "main.h"
#include "led.h"

void COMP2_Init(void)
{
    LL_COMP_InitTypeDef COMP_InitStruct = {0};

    //COMP_InitStruct.InputPlus = VIDEO_SYNC_COMP_IMPUT;
    COMP_InitStruct.InputMinus = LL_COMP_INPUT_MINUS_DAC3_CH2;
    COMP_InitStruct.InputHysteresis = LL_COMP_HYSTERESIS_30MV;
    COMP_InitStruct.OutputPolarity = LL_COMP_OUTPUTPOL_NONINVERTED;
    COMP_InitStruct.OutputBlankingSource = LL_COMP_BLANKINGSRC_NONE;
    LL_COMP_Init(COMP2, &COMP_InitStruct);

    /* Wait loop initialization and execution */
    /* Note: Variable divided by 2 to compensate partially CPU processing cycles */
    __IO uint32_t wait_loop_index = 0;
    wait_loop_index = (LL_COMP_DELAY_VOLTAGE_SCALER_STAB_US * (SystemCoreClock / (1000000 * 2)));
    while(wait_loop_index != 0)
    {
      wait_loop_index--;
    }
    LL_EXTI_EnableRisingTrig_0_31(LL_EXTI_LINE_22);
    LL_EXTI_DisableFallingTrig_0_31(LL_EXTI_LINE_22);
    LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_22);
    LL_EXTI_EnableEvent_0_31(LL_EXTI_LINE_22);
    LL_EXTI_DisableIT_0_31(LL_EXTI_LINE_22);

    #if 0
    LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = LL_GPIO_PIN_9;
    GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
    GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
    GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
    GPIO_InitStruct.Alternate = LL_GPIO_AF_8;
    LL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    #endif
  }

void COMP3_Init(void)
{
    LL_COMP_InitTypeDef COMP_InitStruct = {0};

    COMP_InitStruct.InputPlus = LL_COMP_INPUT_PLUS_IO1;
    COMP_InitStruct.InputMinus = LL_COMP_INPUT_MINUS_DAC1_CH1;
    COMP_InitStruct.InputHysteresis = LL_COMP_HYSTERESIS_LOW;
    COMP_InitStruct.OutputPolarity = LL_COMP_OUTPUTPOL_NONINVERTED;
    COMP_InitStruct.OutputBlankingSource = LL_COMP_BLANKINGSRC_NONE;
    LL_COMP_Init(COMP3, &COMP_InitStruct);

    /* Wait loop initialization and execution */
    /* Note: Variable divided by 2 to compensate partially CPU processing cycles */
    __IO uint32_t wait_loop_index = 0;
    wait_loop_index = (LL_COMP_DELAY_VOLTAGE_SCALER_STAB_US * (SystemCoreClock / (1000000 * 2)));
    while(wait_loop_index != 0)
    {
        wait_loop_index--;
    }
    LL_EXTI_EnableRisingTrig_0_31(LL_EXTI_LINE_29);
    LL_EXTI_DisableFallingTrig_0_31(LL_EXTI_LINE_29);
    LL_EXTI_ClearFlag_0_31(LL_EXTI_LINE_29);
    LL_EXTI_EnableEvent_0_31(LL_EXTI_LINE_29);
    LL_EXTI_DisableIT_0_31(LL_EXTI_LINE_29);
}

void COMP_Init(void)
{
  COMP2_Init();
  COMP3_Init();

  LL_COMP_Enable(COMP2);
  LL_COMP_Enable(COMP3);

}

EXEC_RAM void COMP_set_sync(const videoInput_t *input)
{
    //todo
    if(input == NULL) {
      LL_TIM_SetETRSource(TIM_SYNC, LL_TIM_TIM2_ETRSOURCE_COMP3);
      LL_TIM_SetRemap(TIM_SYNC, LL_TIM_TIM2_TI2_RMP_COMP3);
      return;
    } 
    
    LL_COMP_SetInputPlus(input->comp, input->compInput);

    if (input->comp == COMP2) {
      LL_TIM_SetETRSource(TIM_SYNC, LL_TIM_TIM3_ETRSOURCE_COMP2);
      LL_TIM_SetRemap(TIM_SYNC, LL_TIM_TIM3_TI2_RMP_COMP2);
      LL_TIM_EnableIT_CC2(TIM_SYNC);
      LL_TIM_CC_EnableChannel(TIM_SYNC, LL_TIM_CHANNEL_CH2);
      
      LL_TIM_SetETRSource(TIM_COLOR, LL_TIM_TIM2_ETRSOURCE_COMP2);
    }

}
