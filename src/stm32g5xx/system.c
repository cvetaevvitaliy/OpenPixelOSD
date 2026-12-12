/**
  ******************************************************************************
  * @file           : mx_system.c
  * @brief          : STM32 system program body
  *                   Applicative target system level initialization
  *                   (system clock, cache, TZ...) and system level peripherals
  *                   initialization. mx_system_init() service is called by the main
  *                   before jumping the example entry point.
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

/* Includes ------------------------------------------------------------------*/
#include "system.h"
#include "mx_usbx_app.h"
#include "ux_dcd_stm32.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private functions prototype------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

system_status_t system_init(void)
{
  if (pre_system_init_hook() != SYSTEM_OK)
  {
    return SYSTEM_PRESYSTEM_ERROR;
  }

  /*
    CORTEX MPU initialization in case of isolation is not activated
  */
  if (mx_cortex_mpu_init() != SYSTEM_OK)
  {
    return SYSTEM_RESOURCES_ISOLATION_ERROR;
  }

  /*
    startup system section
  */
  if (HAL_Init() != HAL_OK)
  {
    return SYSTEM_STARTUP_ERROR;
  }

  /*
    Interruptions section
  */
  if (mx_cortex_nvic_init() != SYSTEM_OK)
  {
    return SYSTEM_INTERRUPTS_ERROR;
  }

  /*
    ICACHE section
  */
  if (mx_icache_init() == NULL)
  {
    return SYSTEM_STARTUP_ERROR;
  }

  /* ICACHE automatically started at startup */
  if (HAL_ICACHE_Start(mx_icache_gethandle(), HAL_ICACHE_IT_NONE) != HAL_OK)
  {
    return SYSTEM_STARTUP_ERROR;
  }

  /*
    Clock system section
  */

  /* Initialize RCC peripheral */
  if (mx_rcc_init() != SYSTEM_OK)
  {
    return SYSTEM_CLOCK_ERROR;
  }

  /* peripherals clock configuration and activation
    is centralized: no clock activation/deactivation in pppi_init */

  if (mx_rcc_peripherals_clock_config() != SYSTEM_OK)
  {
    return SYSTEM_CLOCK_ERROR;
  }

  /*
    Peripheral init section
  */

  /** Cortex_Systick: _init() has not been generated */

  /** Cortex_DEBUG */
  if (mx_cortex_debug_init() != SYSTEM_OK)
  {
    return SYSTEM_PERIPHERAL_ERROR;
  }

  if (post_system_init_hook() != SYSTEM_OK)
  {
    return SYSTEM_POSTSYSTEM_ERROR;
  }

  return SYSTEM_OK;
}

/******************************************************************************/
/*                            Systick Handler                                 */
/******************************************************************************/
/**
  * @brief   This function handles SysTick Handler
  * @warning Systick_Handler is generated as NVIC peripheral has not been activated
  *          By default it is generated in HAL.
  *          It must be located into mx_cortex_nvic.c file
  */
void SysTick_Handler(void)
{
  HAL_IncTick();
  HAL_CORTEX_SYSTICK_IRQHandler();
}

/**
  * @brief  User hook function called before the HAL_Init() function
  * @retval system_status_t System status
  */
__WEAK system_status_t pre_system_init_hook(void)
{
  /* NOTE : This function must not be modified. When the callback is needed,
            the pre_system_init_hook can be implemented in the user file
   */
  return SYSTEM_OK;
}

/**
  * @brief  User hook function called after the HAL_Init() and Peripheral init functions
  * @retval system_status_t System status
  */
__WEAK system_status_t post_system_init_hook(void)
{
  /* NOTE : This function must not be modified. When the callback is needed,
            the post_system_init_hook can be implemented in the user file
   */
  return SYSTEM_OK;
}



void HardFault_Handler(void) __attribute__((naked));
void HardFault_Handler(void) {
    __asm volatile (
        "tst lr, #4\n"
        "ite eq\n"
        "mrseq r0, msp\n"
        "mrsne r0, psp\n"
        "b HardFault_Handler_C\n"
    );
}

void HardFault_Handler_C(uint32_t *stacked_regs) {
    //volatile uint32_t r0  = stacked_regs[0];
    //volatile uint32_t r1  = stacked_regs[1];
    //volatile uint32_t r2  = stacked_regs[2];
    //volatile uint32_t r3  = stacked_regs[3];
    //volatile uint32_t r12 = stacked_regs[4];
    volatile uint32_t lr  = stacked_regs[5];
    volatile uint32_t pc  = stacked_regs[6];
    //volatile uint32_t psr = stacked_regs[7];

    volatile uint32_t cfsr  = SCB->CFSR;
    //volatile uint32_t hfsr  = SCB->HFSR;
    //volatile uint32_t mmfar = SCB->MMFAR;
    volatile uint32_t bfar  = SCB->BFAR;
    //volatile uint32_t eccdr  = FLASH->ECCDR;

    UNUSED(lr);
    UNUSED(pc);
    UNUSED(cfsr);
    UNUSED(bfar);

    TRACE_FATAL("HardFault!\nPC = 0x%08lX\nLR = 0x%08lX\nCFSR = 0x%08lX\nBFAR = %08lx\n", pc, lr, cfsr, bfar );

    while (1); 
}

volatile uint8_t eccDetect = 0;

void NMI_Handler(void)
{
  if((FLASH->ECCDR & 0xFF))
 {
 //the memory is empty 
 //ECC error due to access to uninitialized memory
 eccDetect = 1;
 //Clear the ECCD flag
 FLASH->ECCDETR |= (1<<31);
 }
 else
 {
 //ECC error detected a true failure

 HardFault_Handler();
 }
}

void check_bootloader(void) 
{
  //todo
#if 0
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
#endif
}
