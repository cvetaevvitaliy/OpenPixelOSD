/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "system.h"
#include "msp.h"

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}

void system_init(void)
{
  HAL_Init();
  SystemClock_Config();
}

void SystemClock_Config(void)
{
    LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_SYSCFG);
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);

    LL_FLASH_SetLatency(LL_FLASH_LATENCY_4);
    while(LL_FLASH_GetLatency() != LL_FLASH_LATENCY_4)
    {
    }
    LL_PWR_EnableRange1BoostMode();

#if defined(BUILD_VARIANT_NO_OSC)
    LL_RCC_HSI_SetCalibTrimming(64);
    LL_RCC_HSI_Enable();
    /* Wait till HSI48 is ready */
    while(LL_RCC_HSI48_IsReady() != 1)
    {
    }
#else
    LL_RCC_HSE_Enable();
    /* Wait till HSE is ready */
    while(LL_RCC_HSE_IsReady() != 1)
    {
    }
#endif

LL_RCC_HSI48_Enable();
    /* Wait till HSI48 is ready */
    while(LL_RCC_HSI48_IsReady() != 1)
    {
    }

#if defined(BUILD_VARIANT_NO_OSC)
    LL_RCC_PLL_ConfigDomain_SYS(LL_RCC_PLLSOURCE_HSI, LL_RCC_PLLM_DIV_4, 85, LL_RCC_PLLR_DIV_2);
#else
    LL_RCC_PLL_ConfigDomain_SYS(LL_RCC_PLLSOURCE_HSE, LL_RCC_PLLM_DIV_2, 85, LL_RCC_PLLR_DIV_2);
#endif
    LL_RCC_PLL_EnableDomain_SYS();
    LL_RCC_PLL_Enable();
    /* Wait till PLL is ready */
    while(LL_RCC_PLL_IsReady() != 1)
    {
    }

    LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_PLL);
    LL_RCC_SetAHBPrescaler(LL_RCC_SYSCLK_DIV_2);
    /* Wait till System clock is ready */
    while(LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_PLL)
    {
    }

    /* Insure 1us transition state at intermediate medium speed clock*/
    for (__IO uint32_t i = (170 >> 1); i !=0; i--);

    /* Set AHB prescaler*/
    LL_RCC_SetAHBPrescaler(LL_RCC_SYSCLK_DIV_1);
    LL_RCC_SetAPB1Prescaler(LL_RCC_APB1_DIV_1);
    LL_RCC_SetAPB2Prescaler(LL_RCC_APB2_DIV_1);
    LL_SetSystemCoreClock(170000000);

    /* Update the time base */
    if (HAL_InitTick (TICK_INT_PRIORITY) != HAL_OK)
    {
        Error_Handler();
    }
#if defined(BUILD_VARIANT_MCO)
    LL_RCC_ConfigMCO(LL_RCC_MCO1SOURCE_SYSCLK, LL_RCC_MCO1_DIV_16);
#endif
}

void check_bootloader(void) 
{
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);
  LL_PWR_EnableBkUpAccess();

  if(LL_RTC_BKP_GetRegister(RTC, LL_RTC_BKP_DR1) == MSP_REBOOT_BOOTLOADER_ROM) {
    LL_RTC_BKP_SetRegister(RTC, LL_RTC_BKP_DR1, MSP_REBOOT_FIRMWARE);
    __disable_irq();

    // 2. SysTick stoppen
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    LL_RCC_DeInit();
    LL_PWR_DisableBkUpAccess();
    LL_SYSCFG_SetRemapMemory(LL_SYSCFG_REMAP_SYSTEMFLASH);


    SCB->VTOR = BOOTLOADER_ADDR;

    uint32_t bootloaderStack = *(uint32_t *)(BOOTLOADER_ADDR);
    __set_MSP(bootloaderStack);

    uint32_t bootloaderEntryAddr = *(uint32_t *)(BOOTLOADER_ADDR + 4);
    funcPtr bootloaderEntry = (funcPtr)bootloaderEntryAddr;

    bootloaderEntry();
  }
}