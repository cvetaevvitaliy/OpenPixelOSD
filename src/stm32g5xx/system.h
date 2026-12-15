/**
  ******************************************************************************
  * @file           : mx_system.h
  * @brief          : Exporting peripherals initialization
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the mx_stm32g5xx_hal_drivers_license.md file
  * in the same directory as the generated code.
  * If no mx_stm32g5xx_hal_drivers_license.md file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef MX_SYSTEM_H
#define MX_SYSTEM_H

/* Includes ------------------------------------------------------------------*/
#include "mx_hal_def.h"

#include "stm32g5xx_hal.h"
#include "stm32g5xx_ll_comp.h"
#include "stm32g5xx_ll_exti.h"
#include "stm32g5xx_ll_dac.h"
#include "stm32g5xx_ll_dma.h"
#include "stm32g5xx_ll_opamp.h"
#include "stm32g5xx_ll_rcc.h"
#include "stm32g5xx_ll_bus.h"
#include "stm32g5xx_ll_crs.h"
#include "stm32g5xx_ll_system.h"
#include "stm32g5xx_ll_flash.h"
#include "stm32g5xx_ll_utils.h"
#include "stm32g5xx_ll_pwr.h"
#include "stm32g5xx_ll_spi.h"
#include "stm32g5xx_ll_tim.h"
#include "stm32g5xx_ll_hrtim.h"
#include "stm32g5xx_ll_usart.h"
#include "stm32g5xx_ll_gpio.h"
#include "stm32g5xx_ll_adc.h"
#include "stm32g5xx_ll_rtc.h"
#include "stm32g5xx_ll_tamp.h"
#include "trace.h"
#include "target.h"

#include "stm32_hal.h"
#include "mx_def.h"

#define SYSCLCKMHZ    280UL
#define IS_G5         1

#define TIM15_TRIGGER_TIM2_TRGO         LL_TIM_TS_ITR2
#define TIM15_TRIGGER_TIM3_TRGO         LL_TIM_TS_ITR3
#define TIM15_TRIGGER_TIM17_OC1         LL_TIM_TS_ITR16

#define TIM15_TRIGGER_TIM_SYNC_TRGO     TIM15_TRIGGER_TIM3_TRGO
#define TIM_SYNC                        TIM3
#define TIM_COLOR                       TIM2

#define TIM_SYNC_IRQHandler             TIM3_IRQHandler
#define TIM_COLOR_IRQHandler            TIM2_IRQHandler
#define TIM_VIDEO_GEN_IRQHandler        TIM17_IRQHandler

#define TIM_OC_SetCompareCH_ADC_INJ     LL_TIM_OC_SetCompareCH4

#define HRTIM_TIMER_OUT                 LL_HRTIM_TIMA
#define HRTIM_TIMER_SYNC                LL_HRTIM_TIMB
#define HRTIM_TIMER_REF                 LL_HRTIM_TIMC

#define HRTIM_RESETTRIG_SYNC            LL_HRTIM_RESETTRIG_TIMC_TBCMP2
#define HRTIM_MOD_OUTPUT                LL_HRTIM_OUTPUT_CHA1

#define ADC_READ_INJ()                  LL_ADC_INJ_ReadConversionDataRank(ADC1,LL_ADC_INJ_RANK_1)

#define OPAMP_OSD                       OPAMP3
#define DAC_OSD                         DAC6

#define OPAMP_CONST_FOLLOWER            ( OPAMP_CSR_OPAEN \
                                        | LL_OPAMP_SPEED_MODE_HIGH \
                                        | LL_OPAMP_MODE_FOLLOWER \
                                        | LL_OPAMP_INPUT_INVERT_INT_FOLLOWER \
                                        | LL_OPAMP_OUTPUT_CONNECT_EXTERNAL )

#define OPAMP_CONST_PGA                 ( OPAMP_CSR_OPAEN \
                                        | LL_OPAMP_SPEED_MODE_HIGH \
                                        | LL_OPAMP_MODE_PGA \
                                        | LL_OPAMP_INPUT_INVERT_INT_PGA \
                                        | LL_OPAMP_OUTPUT_CONNECT_EXTERNAL )

#define OPAMP_CONST_DAC_COLOR           ( OPAMP_CSR_OPAEN \
                                        | LL_OPAMP_SPEED_MODE_HIGH \
                                        | LL_OPAMP_MODE_PGA \
                                        | LL_OPAMP_INPUT_NONINVERT_IO3 \
                                        | LL_OPAMP_INPUT_INVERT_INT_PGA \
                                        | LL_OPAMP_PGA_EXT_BIAS \
                                        | LL_OPAMP_OUTPUT_CONNECT_EXTERNAL )

#define OPAMP_CONST_IO0                 (((VIDEO_TOTAL_GAIN / VIDEO1_INPUT_GAIN) == 1 ? OPAMP_CONST_FOLLOWER : OPAMP_CONST_PGA)  | LL_OPAMP_INPUT_NONINVERT_IO0)
#define OPAMP_CONST_IO1                 (((VIDEO_TOTAL_GAIN / VIDEO2_INPUT_GAIN) == 1 ? OPAMP_CONST_FOLLOWER : OPAMP_CONST_PGA)  | LL_OPAMP_INPUT_NONINVERT_IO1)
#define OPAMP_CONST_IO2                 (((VIDEO_TOTAL_GAIN / VIDEO3_INPUT_GAIN) == 1 ? OPAMP_CONST_FOLLOWER : OPAMP_CONST_PGA)  | LL_OPAMP_INPUT_NONINVERT_IO2)
#define OPAMP_CONST_DAC                 (OPAMP_CONST_FOLLOWER | LL_OPAMP_INPUT_NONINVERT_IO3)

/*DMA allocation

GPDMA1_CH0
GPDMA1_CH1    OSD generator OPAMP1 control/status register
GPDMA1_CH2
GPDMA1_CH3    ADC2 g_adc2_dma_buf
GPDMA1_CH4    ADC1 g_adc1_dma_buf
GPDMA1_CH5    Video generator DAC3 data holding register
GPDMA1_CH6    Video generator TIM17 sync pulse timing
GPDMA1_CH7    HRTIM1 color carrier generator

GPDMA2_CH0
GPDMA2_CH1    OSD generator DAC3 data holding register
GPDMA2_CH2    USART1 TX
GPDMA2_CH3    USART1 RX
GPDMA2_CH4    USART3 TX
GPDMA2_CH5    TIM8 RGBLED
GPDMA2_CH6    USART3 RX
GPDMA2_CH7
*/

#define DMA_OSD_OPAMP                   GPDMA1_CH1
#define DMA_OSD_COLOR                   GPDMA1_CH7
#define DMA_OSD_DAC                     GPDMA2_CH1

#define DMA_ADC2                        DMA1, LL_DMA_CHANNEL_3
#define DMA_ADC1                        GPDMA1_CH4

#define DMA_VIDEO_GEN_DAC               GPDMA1_CH5
#define DMA_VIDEO_GEN_TIM               GPDMA1_CH6

#define DMA_USART1_TX                   GPDMA2_CH2
#define DMA_USART1_RX                   GPDMA2_CH3
#define DMA_USART3_TX                   DMA2, LL_DMA_CHANNEL_4
#define DMA_USART3_RX                   DMA2, LL_DMA_CHANNEL_6

#define DMA_RGBLED                      GPDMA2_CH5

#define RGBLED_TIM_CCR1                 TIM8->CCR1

#define EXEC_RAM __attribute__(( optimize("Ofast")))
#define CCMRAM_DATA 
#define CCMRAM_BSS

__STATIC_INLINE void dma_init(void)
{
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPDMA1);
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPDMA2);
}

extern uint16_t sync_levels[];

__STATIC_INLINE uint8_t DMA_VIDEO_GEN_DAC_halftransfer(void) {
    return DAC6->DHR12R1 == sync_levels[1];
}

void check_bootloader(void);

/**
  * @brief  System initialization
  * @retval Status
  */
system_status_t system_init(void);

void SysTick_Handler(void);

system_status_t pre_system_init_hook(void);

system_status_t post_system_init_hook(void);


#endif /* MX_SYSTEM_H */
