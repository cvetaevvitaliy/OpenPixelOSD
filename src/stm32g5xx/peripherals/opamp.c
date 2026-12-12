/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "main.h"

void OPAMP3_Init(void)
{
  LL_APB3_GRP1_EnableClock(LL_APB3_GRP1_PERIPH_OPAMP3);

  /****************************************************************************/
  /* Configuration of basic features (mandatory)                              */
  /****************************************************************************/

  LL_OPAMP_SetConfig(OPAMP3, (LL_OPAMP_MODE_FUNCTIONAL
                              | LL_OPAMP_SPEED_MODE_NORMAL
                              | LL_OPAMP_MODE_FOLLOWER
                              | LL_OPAMP_INPUT_NONINVERT_IO2
                              | LL_OPAMP_INPUT_INVERT_INT_FOLLOWER
                              | LL_OPAMP_OUTPUT_CONNECT_EXTERNAL)
                    );
  
  LL_OPAMP_SetPGAGain(OPAMP3, LL_OPAMP_PGA_GAIN_2_OR_MINUS_1);
  LL_OPAMP_SetPGAExternalMode(OPAMP3, LL_OPAMP_PGA_EXT_BIAS);

  /* ### OPAMP3 GPIO Configuration ########################### */

  /* GPIO Clocks activation */
  LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOA);
  LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOB);

  /**
    [GPIO Pin] ------> [Signal Name]

       PB0     ------>   OPAMP3_VINP0   VIDEO_IN1
       PB13    ------>   OPAMP3_VINP1   VIDEO_IN2
       PA1     ------>   OPAMP3_VINP3   VIDEO_IN3
       PB2     ------>   OPAMP3_VINM0   COLOR_IN
       PB1     ------>   OPAMP3_VOUT    VIDEO_OUT
    **/

  /* Activate the Pull-up, Pull-down resistor, or No pull for the current IO */
  LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_0,  LL_GPIO_PULL_NO);
  LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_13, LL_GPIO_PULL_NO);
  LL_GPIO_SetPinPull(GPIOA, LL_GPIO_PIN_1,  LL_GPIO_PULL_NO);
  LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_2,  LL_GPIO_PULL_NO);
  LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_1,  LL_GPIO_PULL_NO);

  /* Configure IO direction mode (Input, Output, Alternate or Analog) */
  LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_0,  LL_GPIO_MODE_ANALOG);
  LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_13, LL_GPIO_MODE_ANALOG);
  LL_GPIO_SetPinMode(GPIOA, LL_GPIO_PIN_1,  LL_GPIO_MODE_ANALOG);
  LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_2,  LL_GPIO_MODE_ANALOG);
  LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_1,  LL_GPIO_MODE_ANALOG);

}

void OPAMP_Init(void)
{
    OPAMP3_Init();
    LL_OPAMP_Enable(OPAMP3);
}