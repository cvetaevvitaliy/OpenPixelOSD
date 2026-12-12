/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "main.h"

void COMP1_Init(void)
{
  LL_APB3_GRP1_EnableClock(LL_APB3_GRP1_PERIPH_COMP1);

  /* LL_COMP_SetCommonWindowMode(LL_COMP_COMMON_INSTANCE(COMP1), LL_COMP_WINDOW_DISABLE); */
  /* LL_COMP_SetCommonWindowOutput(LL_COMP_COMMON_INSTANCE(COMP1), LL_COMP_WINDOW_OUTPUT_INDEPT); */
  LL_COMP_ConfigInputs(COMP1, LL_COMP_INPUT_MINUS_DAC8_CH1, LL_COMP_INPUT_PLUS_IO1);
  LL_COMP_SetInputHysteresis(COMP1, LL_COMP_HYSTERESIS_30MV);
  LL_COMP_SetOutputPolarity(COMP1, LL_COMP_OUTPUTPOL_NONINVERTED);

  /* Configuration of EXTI line used by comparator to generate an event */
  LL_EXTI_EnableRisingTrig_32_63(LL_EXTI_LINE_33);
}

void COMP4_Init(void)
{
  LL_APB3_GRP1_EnableClock(LL_APB3_GRP1_PERIPH_COMP4);

  /* LL_COMP_SetCommonWindowMode(LL_COMP_COMMON_INSTANCE(COMP4), LL_COMP_WINDOW_DISABLE); */
  /* LL_COMP_SetCommonWindowOutput(LL_COMP_COMMON_INSTANCE(COMP4), LL_COMP_WINDOW_OUTPUT_INDEPT); */
  LL_COMP_ConfigInputs(COMP4, LL_COMP_INPUT_MINUS_DAC10_CH1, LL_COMP_INPUT_PLUS_IO1);
  LL_COMP_SetInputHysteresis(COMP4, LL_COMP_HYSTERESIS_30MV);
  LL_COMP_SetOutputPolarity(COMP4, LL_COMP_OUTPUTPOL_NONINVERTED);

  /* Configuration of EXTI line used by comparator to generate an event */
  LL_EXTI_EnableRisingTrig_32_63(LL_EXTI_LINE_36);
}

void COMP5_Init(void)
{
  LL_APB3_GRP1_EnableClock(LL_APB3_GRP1_PERIPH_COMP5);

  /* LL_COMP_SetCommonWindowMode(LL_COMP_COMMON_INSTANCE(COMP5), LL_COMP_WINDOW_DISABLE); */
  /* LL_COMP_SetCommonWindowOutput(LL_COMP_COMMON_INSTANCE(COMP5), LL_COMP_WINDOW_OUTPUT_INDEPT); */
  LL_COMP_ConfigInputs(COMP5, LL_COMP_INPUT_MINUS_DAC10_CH1, LL_COMP_INPUT_PLUS_IO1);
  LL_COMP_SetInputHysteresis(COMP5, LL_COMP_HYSTERESIS_30MV);
  LL_COMP_SetOutputPolarity(COMP5, LL_COMP_OUTPUTPOL_NONINVERTED);

  /* Configuration of EXTI line used by comparator to generate an event */
  LL_EXTI_EnableRisingTrig_32_63(LL_EXTI_LINE_54);

}

void COMP8_Init(void)
{
  LL_APB3_GRP1_EnableClock(LL_APB3_GRP1_PERIPH_COMP8);

  /* LL_COMP_SetCommonWindowMode(LL_COMP_COMMON_INSTANCE(COMP8), LL_COMP_WINDOW_DISABLE); */
  /* LL_COMP_SetCommonWindowOutput(LL_COMP_COMMON_INSTANCE(COMP8), LL_COMP_WINDOW_OUTPUT_INDEPT); */
  LL_COMP_ConfigInputs(COMP8, LL_COMP_INPUT_MINUS_VREFINT, LL_COMP_INPUT_PLUS_IO2);
  LL_COMP_SetInputHysteresis(COMP8, LL_COMP_HYSTERESIS_NONE);
  LL_COMP_SetOutputPolarity(COMP8, LL_COMP_OUTPUTPOL_NONINVERTED);
}

void COMP_Init(void)
{
  COMP1_Init();
  COMP4_Init();
  COMP5_Init();
  COMP8_Init();

  LL_COMP_Enable(COMP1);
  LL_COMP_Enable(COMP4);
  LL_COMP_Enable(COMP5);
  LL_COMP_Enable(COMP8);

}

void COMP_set_sync(const videoInput_t *input)
{

    if(input == NULL) {
      LL_TIM_IC_SetSource(TIM_SYNC, LL_TIM_TIM3_TI2_GPIO);
      LL_TIM_SetETRSource(TIM_SYNC, LL_TIM_TIM3_ETR_IN_GPIO);
      return;
    }


    LL_COMP_SetInputPlus(input->comp, input->compInput);

    if(input->comp == COMP4) {
      LL_TIM_IC_SetSource(TIM_SYNC, LL_TIM_TIM3_TI2_COMP4_OUT);
      LL_TIM_SetETRSource(TIM_SYNC, LL_TIM_TIM3_ETR_IN_COMP4_OUT);
      LL_TIM_DisableIT_CC1(TIM_SYNC);
      LL_TIM_EnableIT_CC2(TIM_SYNC);
      LL_TIM_CC_EnableChannel(TIM_SYNC, LL_TIM_CHANNEL_CH2);
      LL_TIM_CC_DisableChannel(TIM_SYNC, LL_TIM_CHANNEL_CH1);
      
      LL_TIM_SetETRSource(TIM_COLOR, LL_TIM_TIM3_ETR_IN_COMP4_OUT);

    } else if (input->comp == COMP5) {
      LL_TIM_IC_SetSource(TIM_SYNC, LL_TIM_TIM3_TI1_COMP5_OUT);
      LL_TIM_SetETRSource(TIM_SYNC, LL_TIM_TIM3_ETR_IN_COMP5_OUT);
      LL_TIM_DisableIT_CC2(TIM_SYNC);
      LL_TIM_EnableIT_CC1(TIM_SYNC);
      LL_TIM_CC_DisableChannel(TIM_SYNC, LL_TIM_CHANNEL_CH2);
      LL_TIM_CC_EnableChannel(TIM_SYNC, LL_TIM_CHANNEL_CH1);
      
      LL_TIM_SetETRSource(TIM_COLOR, LL_TIM_TIM2_ETR_IN_COMP5_OUT);

    } else if (input->comp == COMP1) {
      LL_TIM_IC_SetSource(TIM_SYNC, LL_TIM_TIM3_TI1_COMP1_OUT);
      LL_TIM_SetETRSource(TIM_SYNC, LL_TIM_TIM3_ETR_IN_COMP1_OUT);
      LL_TIM_DisableIT_CC2(TIM_SYNC);
      LL_TIM_EnableIT_CC1(TIM_SYNC);
      LL_TIM_CC_DisableChannel(TIM_SYNC, LL_TIM_CHANNEL_CH2);
      LL_TIM_CC_EnableChannel(TIM_SYNC, LL_TIM_CHANNEL_CH1);

      LL_TIM_SetETRSource(TIM_COLOR, LL_TIM_TIM3_ETR_IN_COMP1_OUT);

    }
}