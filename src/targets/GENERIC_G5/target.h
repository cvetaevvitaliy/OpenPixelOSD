/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * targets/GENERIC/target.h — OSD-only board pin/resource definitions.
 *
 * No VTX of any kind: no RTC6705 (no SPI2 pins), no PA (USE_PA never
 * defined). Suitable for a plain video OSD board. For a board with an
 * RTC6705 VTX, see targets/GENERIC_VTX/target.h; for boards that also
 * have a PA stage, see targets/GENERIC_VTX_PA/target.h or
 * targets/GENERIC_VTX_PA_RTC76401/target.h.
 */
#ifndef TARGETS_GENERIC_G5_TARGET_H
#define TARGETS_GENERIC_G5_TARGET_H

typedef enum {
  ADC1_CH_RESERVED = 0,
  ADC1_CH_TEMP,
  ADC1_CH_VREF_INT,
  ADC1_CH_COUNT
} adc1_ch_t;

#define LED_STATE_Pin                           LL_GPIO_PIN_13
#define LED_STATE_GPIO_Port                     GPIOC

#define ADC_RESERVED_Pin                        LL_GPIO_PIN_2
#define ADC_RESERVED_GPIO_Port                  GPIOA
#define ADC_RESERVED_Channel                    LL_ADC_CHANNEL_3
#define ADC_RESERVED_INSTANCE                   ADC_INSTANCE_1

//Test point
#define TP1_Pin                                 LL_GPIO_PIN_11
#define TP1_GPIO_Port                           GPIOB
#define TP2_Pin                                 LL_GPIO_PIN_12
#define TP2_GPIO_Port                           GPIOB

// Video input 1 PB0
#define VIDEO1_INPUT_ENABLED                    true
#define VIDEO1_INPUT_GAIN                       1

// Video input 2 PB13
#define VIDEO2_INPUT_ENABLED                    true
#define VIDEO2_INPUT_GAIN                       2

// Video input 2 PA1
#define VIDEO3_INPUT_ENABLED                    true
#define VIDEO3_INPUT_GAIN                       1

#define VIDEO_TOTAL_GAIN                        2

//
// Reserved pins for future features
//

#define SPI2_CS_Pin                             LL_GPIO_PIN_5
#define SPI2_CS_GPIO_Port                       GPIOA
#define SPI2_SCK_Pin                            LL_GPIO_PIN_6
#define SPI2_SCK_GPIO_Port                      GPIOA
#define SPI2_MOSI_Pin                           LL_GPIO_PIN_7
#define SPI2_MOSI_GPIO_Port                     GPIOA

#define RGBLED_Pin                              LL_GPIO_PIN_9
#define RGBLED_GPIO_Port                        GPIOB

// If FRSKY PixelOSD protocol is added, a second UART can be used.
#define FRSKY_PIXEL_OSD_TX_USART3_TX_Pin        LL_GPIO_PIN_10
#define FRSKY_PIXEL_OSD_TX_USART3_TX_GPIO_Port  GPIOC
#define FRSKY_PIXEL_OSD_RX_USART3_RX_Pin        LL_GPIO_PIN_11
#define FRSKY_PIXEL_OSD_RX_USART3_RX_GPIO_Port  GPIOC


// USER_KEY only used in GPIO init code, currently only used by developers.
#define USER_KEY_Pin                            LL_GPIO_PIN_15
#define USER_KEY_GPIO_Port                      GPIOA

#endif //TARGETS_GENERIC_G5_TARGET_H
