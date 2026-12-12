/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "main.h"


void DAC1_Init(void)
{

    LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_DAC1);

    LL_RCC_SetDACClockSource(LL_RCC_DAC1_CLKSOURCE_TIM);

    /****************************************************************************/
    /* Initialization of DAC instance                                           */
    /****************************************************************************/
    LL_DAC_SetHighFrequencyMode(DAC1, LL_DAC_HIGH_FREQ_MODE_DISABLED);

    /****************************************************************************/
    /* Configuration of DAC channel                                             */
    /****************************************************************************/

    /* ========== Channel 1 ========== */
    LL_DAC_DisableTrigger(DAC1, LL_DAC_CHANNEL_1);
    LL_DAC_SetTriggerSource(DAC1, LL_DAC_CHANNEL_1, LL_DAC_TRIGGER_SOFTWARE);
    LL_DAC_ConfigOutput(DAC1, LL_DAC_CHANNEL_1, LL_DAC_OUTPUT_MODE_NORMAL, LL_DAC_OUTPUT_BUFFER_ENABLE, LL_DAC_OUTPUT_CONNECT_EXTERNAL);
    LL_DAC_SetSignedFormat(DAC1, LL_DAC_CHANNEL_1, LL_DAC_SIGN_FORMAT_UNSIGNED);

    /****************************************************************************/
    /* Configuration of GPIO                                                    */
    /****************************************************************************/

    /* ### DAC1 GPIO Configuration ########################### */

    /* GPIO Clocks activation */
    LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOA);

    /**
      [GPIO Pin] ------> [Signal Name]

        PA4     ------>   DAC1_OUT1
      **/

    /* Activate the Pull-up, Pull-down resistor, or No pull for the current IO */
    LL_GPIO_SetPinPull(GPIOA, LL_GPIO_PIN_4, LL_GPIO_PULL_NO);

    /* Configure IO direction mode (Input, Output, Alternate or Analog) */
    LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_4, LL_GPIO_MODE_ANALOG);

}

void DAC6_Init(void)
{
    LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_DAC6);

    LL_RCC_SetDACClockSource(LL_RCC_DAC6_CLKSOURCE_TIM);

    /****************************************************************************/
    /* Initialization of DAC instance                                           */
    /****************************************************************************/
    LL_DAC_SetHighFrequencyMode(DAC6, LL_DAC_HIGH_FREQ_MODE_DISABLED);

    /****************************************************************************/
    /* Configuration of DAC channel                                             */
    /****************************************************************************/

    /* ========== Channel 1 ========== */
    LL_DAC_DisableTrigger(DAC6, LL_DAC_CHANNEL_1);
    LL_DAC_SetTriggerSource(DAC6, LL_DAC_CHANNEL_1, LL_DAC_TRIGGER_SOFTWARE);
    LL_DAC_ConfigOutput(DAC6, LL_DAC_CHANNEL_1, LL_DAC_OUTPUT_MODE_NORMAL, LL_DAC_OUTPUT_BUFFER_DISABLE, LL_DAC_OUTPUT_CONNECT_INTERNAL);
    LL_DAC_SetSignedFormat(DAC6, LL_DAC_CHANNEL_1, LL_DAC_SIGN_FORMAT_UNSIGNED);


}

void DAC8_Init(void)
{
    LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_DAC8);

    LL_RCC_SetDACClockSource(LL_RCC_DAC8_CLKSOURCE_TIM);

    /****************************************************************************/
    /* Initialization of DAC instance                                           */
    /****************************************************************************/
    LL_DAC_SetHighFrequencyMode(DAC8, LL_DAC_HIGH_FREQ_MODE_DISABLED);

    /****************************************************************************/
    /* Configuration of DAC channel                                             */
    /****************************************************************************/

    /* ========== Channel 1 ========== */
    LL_DAC_DisableTrigger(DAC8, LL_DAC_CHANNEL_1);
    LL_DAC_SetTriggerSource(DAC8, LL_DAC_CHANNEL_1, LL_DAC_TRIGGER_SOFTWARE);
    LL_DAC_ConfigOutput(DAC8, LL_DAC_CHANNEL_1, LL_DAC_OUTPUT_MODE_NORMAL, LL_DAC_OUTPUT_BUFFER_DISABLE, LL_DAC_OUTPUT_CONNECT_INTERNAL);
    LL_DAC_SetSignedFormat(DAC8, LL_DAC_CHANNEL_1, LL_DAC_SIGN_FORMAT_UNSIGNED);
}

void DAC10_Init(void)
{
    LL_AHB2_GRP1_EnableClock(LL_AHB2_GRP1_PERIPH_DAC10);

    LL_RCC_SetDACClockSource(LL_RCC_DAC10_CLKSOURCE_TIM);

    /****************************************************************************/
    /* Initialization of DAC instance                                           */
    /****************************************************************************/
    LL_DAC_SetHighFrequencyMode(DAC10, LL_DAC_HIGH_FREQ_MODE_DISABLED);

    /****************************************************************************/
    /* Configuration of DAC channel                                             */
    /****************************************************************************/

    /* ========== Channel 1 ========== */
    LL_DAC_DisableTrigger(DAC10, LL_DAC_CHANNEL_1);
    LL_DAC_SetTriggerSource(DAC10, LL_DAC_CHANNEL_1, LL_DAC_TRIGGER_SOFTWARE);
    LL_DAC_ConfigOutput(DAC10, LL_DAC_CHANNEL_1, LL_DAC_OUTPUT_MODE_NORMAL, LL_DAC_OUTPUT_BUFFER_DISABLE, LL_DAC_OUTPUT_CONNECT_INTERNAL);
    LL_DAC_SetSignedFormat(DAC10, LL_DAC_CHANNEL_1, LL_DAC_SIGN_FORMAT_UNSIGNED);
}

void DAC_Init(void) {
    DAC1_Init(); 
    DAC6_Init(); 
    DAC8_Init(); 
    DAC10_Init(); 

    LL_DAC_Enable(DAC1, LL_DAC_CHANNEL_1);
    LL_DAC_Enable(DAC6, LL_DAC_CHANNEL_1);
    LL_DAC_Enable(DAC8, LL_DAC_CHANNEL_1);
    LL_DAC_Enable(DAC10, LL_DAC_CHANNEL_1);
}
