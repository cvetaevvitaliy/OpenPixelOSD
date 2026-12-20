/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#ifndef SYSTEM_H
#define SYSTEM_H
#include "stm32g4xx_hal.h"

#include "stm32g4xx_hal.h"
#include "stm32g4xx_ll_comp.h"
#include "stm32g4xx_ll_exti.h"
#include "stm32g4xx_ll_dac.h"
#include "stm32g4xx_ll_dma.h"
#include "stm32g4xx_ll_opamp.h"
#include "stm32g4xx_ll_rcc.h"
#include "stm32g4xx_ll_bus.h"
#include "stm32g4xx_ll_crs.h"
#include "stm32g4xx_ll_system.h"
#include "stm32g4xx_ll_cortex.h"
#include "stm32g4xx_ll_utils.h"
#include "stm32g4xx_ll_pwr.h"
#include "stm32g4xx_ll_spi.h"
#include "stm32g4xx_ll_tim.h"
#include "stm32g4xx_ll_hrtim.h"
#include "stm32g4xx_ll_usart.h"
#include "stm32g4xx_ll_gpio.h"
#include "stm32g4xx_ll_adc.h"
#include "stm32g4xx_ll_rtc.h"
#include "trace.h"
#include "target.h"

#define SYSCLCKMHZ    170UL
#define IS_G5         0

#define TIM15_TRIGGER_TIM2_TRGO         LL_TIM_TS_ITR1
#define TIM15_TRIGGER_TIM3_TRGO         LL_TIM_TS_ITR2
#define TIM15_TRIGGER_TIM17_OC1         LL_TIM_TS_ITR8

#define TIM15_TRIGGER_TIM_SYNC_TRGO     TIM15_TRIGGER_TIM2_TRGO
#define TIM_SYNC                        TIM2
#define TIM_COLOR                       TIM3

#define TIM_SYNC_IRQHandler             TIM2_IRQHandler
#define TIM_COLOR_IRQHandler            TIM3_IRQHandler
#define TIM_VIDEO_GEN_IRQHandler        TIM1_TRG_COM_TIM17_IRQHandler

#define TIM_OC_SetCompareCH_ADC_INJ     LL_TIM_OC_SetCompareCH1

#define HRTIM_TIMER_OUT                 LL_HRTIM_TIMER_A
#define HRTIM_TIMER_SYNC                LL_HRTIM_TIMER_B
#define HRTIM_TIMER_REF                 LL_HRTIM_TIMER_C

#define HRTIM_RESETTRIG_SYNC            LL_HRTIM_RESETTRIG_OTHER2_CMP2
#define HRTIM_MOD_OUTPUT                LL_HRTIM_OUTPUT_TA1

#define ADC_READ_INJ()                  LL_ADC_INJ_ReadConversionData12(ADC1,LL_ADC_INJ_RANK_1)

#define OPAMP_OSD                       OPAMP1
#define DAC_OSD                         DAC3

#define OPAMP_CONST_FOLLOWER            ( OPAMP_CSR_OPAMPxEN                \
                                        | LL_OPAMP_POWERMODE_HIGHSPEED   \
                                        | LL_OPAMP_MODE_FOLLOWER )

#define OPAMP_CONST_PGA                 ( OPAMP_CSR_OPAMPxEN                \
                                        | LL_OPAMP_POWERMODE_HIGHSPEED   \
                                        | LL_OPAMP_MODE_PGA              \
                                        | LL_OPAMP_PGA_GAIN_2_OR_MINUS_1 )

#define OPAMP_CONST_DAC_COLOR           ( OPAMP_CSR_OPAMPxEN                \
                                        | LL_OPAMP_POWERMODE_HIGHSPEED   \
                                        | LL_OPAMP_MODE_PGA_IO0_BIAS     \
                                        | LL_OPAMP_PGA_GAIN_2_OR_MINUS_1 \
                                        | LL_OPAMP_INPUT_NONINVERT_IO3      )

#define OPAMP_CONST_IO0                 (((VIDEO_TOTAL_GAIN / VIDEO3_INPUT_GAIN) == 1 ? OPAMP_CONST_FOLLOWER : OPAMP_CONST_PGA)  | LL_OPAMP_INPUT_NONINVERT_IO0)
#define OPAMP_CONST_IO1                 (((VIDEO_TOTAL_GAIN / VIDEO2_INPUT_GAIN) == 1 ? OPAMP_CONST_FOLLOWER : OPAMP_CONST_PGA)  | LL_OPAMP_INPUT_NONINVERT_IO1)
#define OPAMP_CONST_IO2                 (((VIDEO_TOTAL_GAIN / VIDEO1_INPUT_GAIN) == 1 ? OPAMP_CONST_FOLLOWER : OPAMP_CONST_PGA)  | LL_OPAMP_INPUT_NONINVERT_IO2)
#define OPAMP_CONST_DAC                 (OPAMP_CONST_FOLLOWER | LL_OPAMP_INPUT_NONINVERT_IO3)



#define DMA_OSD_OPAMP                   DMA1, LL_DMA_CHANNEL_1
#define DMA_OSD_COLOR                   DMA1, LL_DMA_CHANNEL_8
#define DMA_OSD_DAC                     DMA2, LL_DMA_CHANNEL_1

#define DMA_ADC1                        DMA1, LL_DMA_CHANNEL_3
#define DMA_ADC2                        DMA1, LL_DMA_CHANNEL_4

#define DMA_VIDEO_GEN_DAC               DMA1, LL_DMA_CHANNEL_5
#define DMA_VIDEO_GEN_TIM               DMA1, LL_DMA_CHANNEL_6

#define DMA_USART1_TX                   DMA2, LL_DMA_CHANNEL_2
#define DMA_USART1_RX                   DMA2, LL_DMA_CHANNEL_3
#define DMA_USART3_TX                   DMA2, LL_DMA_CHANNEL_4
#define DMA_USART3_RX                   DMA2, LL_DMA_CHANNEL_6

#define DMA_RGBLED                      DMA2, LL_DMA_CHANNEL_5

#define RGBLED_TIM_CCR                  TIM8->CCR1

__STATIC_INLINE void LL_DMA_SetSrcAddress(DMA_TypeDef *DMAx, uint32_t Channel, uint32_t MemoryAddress) {
  LL_DMA_SetMemoryAddress(DMAx,  Channel, MemoryAddress);
}

__STATIC_INLINE void LL_DMA_SetDestAddress(DMA_TypeDef *DMAx, uint32_t Channel, uint32_t PeriphAddress) {
  LL_DMA_SetPeriphAddress(DMAx,  Channel, PeriphAddress);
}

__STATIC_INLINE void LL_DMA_SetBlkDataLength(DMA_TypeDef *DMAx, uint32_t Channel, uint32_t NbData) {
  LL_DMA_SetDataLength(DMAx,  Channel, NbData);
}

__STATIC_INLINE uint8_t DMA_VIDEO_GEN_DAC_halftransfer(void) {
    return DMA1_Channel5->CNDTR == 1;
}

#define EXEC_RAM __attribute__((section (".ccmram.text"), optimize("Ofast")))
#define CCMRAM_DATA __attribute__((section (".ccmram.data")))
#define CCMRAM_BSS __attribute__((section (".ccmram.bss"))) 

#define BOOTLOADER_ADDR  0x1FFF0000U
typedef void (*funcPtr)(void);

void system_init(void);
void Error_Handler(void);
void SystemClock_Config(void);
void check_bootloader(void);


#endif //SYSTEM_H
