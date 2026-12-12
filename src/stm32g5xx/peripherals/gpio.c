/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "main.h"


void gpio_init(void)
{
  /* Enable peripherals and GPIO Clocks #################################*/
  LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOA | LL_AHB4_GRP1_PERIPH_GPIOB | LL_AHB4_GRP1_PERIPH_GPIOC);

  //State LED
  LL_GPIO_WriteOutputPin(LED_STATE_GPIO_Port, LED_STATE_Pin, LL_GPIO_PIN_RESET);
  LL_GPIO_SetPinSpeed(LED_STATE_GPIO_Port, LED_STATE_Pin, LL_GPIO_SPEED_FREQ_LOW);
  LL_GPIO_SetPinOutputType(LED_STATE_GPIO_Port, LED_STATE_Pin, LL_GPIO_OUTPUT_PUSHPULL);
  LL_GPIO_SetPinPull(LED_STATE_GPIO_Port, LED_STATE_Pin, LL_GPIO_PULL_NO);
  LL_GPIO_SetPinMode(LED_STATE_GPIO_Port, LED_STATE_Pin, LL_GPIO_MODE_OUTPUT);

#if defined(BUILD_VARIANT_BLINKY)
    return;
#endif


#if defined(USE_VTX)
    /**/
    LL_GPIO_ResetOutputPin(SPI2_CS_GPIO_Port, SPI2_CS_Pin);

    /* Soft SPI for RTC6705 */
    LL_GPIO_WriteOutputPin(SPI2_CS_GPIO_Port, SPI2_CS_Pin, LL_GPIO_PIN_RESET);
    LL_GPIO_SetPinSpeed(SPI2_CS_GPIO_Port, SPI2_CS_Pin, LL_GPIO_SPEED_FREQ_LOW);
    LL_GPIO_SetPinOutputType(SPI2_CS_GPIO_Port, SPI2_CS_Pin, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(SPI2_CS_GPIO_Port, SPI2_CS_Pin, LL_GPIO_PULL_NO);
    LL_GPIO_SetPinMode(SPI2_CS_GPIO_Port, SPI2_CS_Pin, LL_GPIO_MODE_OUTPUT);
    
    LL_GPIO_WriteOutputPin(SPI2_MOSI_GPIO_Port, SPI2_MOSI_Pin, LL_GPIO_PIN_RESET);
    LL_GPIO_SetPinSpeed(SPI2_MOSI_GPIO_Port, SPI2_MOSI_Pin, LL_GPIO_SPEED_FREQ_LOW);
    LL_GPIO_SetPinOutputType(SPI2_MOSI_GPIO_Port, SPI2_MOSI_Pin, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(SPI2_MOSI_GPIO_Port, SPI2_MOSI_Pin, LL_GPIO_PULL_NO);
    LL_GPIO_SetPinMode(SPI2_MOSI_GPIO_Port, SPI2_MOSI_Pin, LL_GPIO_MODE_OUTPUT);

    LL_GPIO_SetPinSpeed(SPI2_SCK_GPIO_Port, SPI2_SCK_Pin, LL_GPIO_SPEED_FREQ_LOW);
    LL_GPIO_SetPinOutputType(SPI2_SCK_GPIO_Port, SPI2_SCK_Pin, LL_GPIO_OUTPUT_PUSHPULL);
    LL_GPIO_SetPinPull(SPI2_SCK_GPIO_Port, SPI2_SCK_Pin, LL_GPIO_PULL_NO);
    LL_GPIO_SetPinMode(SPI2_SCK_GPIO_Port, SPI2_SCK_Pin, LL_GPIO_MODE_OUTPUT);

#endif

#if defined(TP1_Pin)  
  LL_GPIO_WriteOutputPin(TP1_GPIO_Port, TP1_Pin, LL_GPIO_PIN_RESET);
  LL_GPIO_SetPinSpeed(TP1_GPIO_Port, TP1_Pin, LL_GPIO_SPEED_FREQ_LOW);
  LL_GPIO_SetPinOutputType(TP1_GPIO_Port, TP1_Pin, LL_GPIO_OUTPUT_PUSHPULL);
  LL_GPIO_SetPinPull(TP1_GPIO_Port, TP1_Pin, LL_GPIO_PULL_NO);
  LL_GPIO_SetPinMode(TP1_GPIO_Port, TP1_Pin, LL_GPIO_MODE_OUTPUT);
#endif

#if defined(TP2_Pin)
  LL_GPIO_WriteOutputPin(TP2_GPIO_Port, TP2_Pin, LL_GPIO_PIN_RESET);
  LL_GPIO_SetPinSpeed(TP2_GPIO_Port, TP2_Pin, LL_GPIO_SPEED_FREQ_LOW);
  LL_GPIO_SetPinOutputType(TP2_GPIO_Port, TP2_Pin, LL_GPIO_OUTPUT_PUSHPULL);
  LL_GPIO_SetPinPull(TP2_GPIO_Port, TP2_Pin, LL_GPIO_PULL_NO);
  LL_GPIO_SetPinMode(TP2_GPIO_Port, TP2_Pin, LL_GPIO_MODE_OUTPUT);
#endif


 


}
