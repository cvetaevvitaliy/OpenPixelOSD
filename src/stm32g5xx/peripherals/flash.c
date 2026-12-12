/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "main.h"
#include <stdbool.h>
#include <string.h>
#include "eeprom.h"
//#include "stm32g5xx_ll_flash.h"
//#include "stm32g5xx_ll_cortex.h"
#include "system.h"

/* Konfiguration für Bank 2, letzte 4 Sektoren (Sektor 28..31) */
#define EDATA_BANK2_START_OFFSET   4U           /* Bereich 0..7 laut LL_FLASH_OB_SetEDATAAreaStartPage */


extern uint8_t __eeprom_start[];
extern uint8_t __eeprom_size[];

extern uint8_t eccDetect;

static hal_flash_handle_t hflash;

#define FLASH_BANK1_BASE          0x08040000U

#define FLASH_EEPROM_ADDRESS      ((uint32_t)&__eeprom_start)
#define FLASH_EEPROM_SIZE         ((uint32_t)&__eeprom_size)
#define FLASH_EEPROM_START_PAGE   ((FLASH_EEPROM_ADDRESS - FLASH_BANK1_BASE) / FLASH_PAGE_SIZE)
#define FLASH_EEPROM_NB_PAGES     (FLASH_EEPROM_SIZE / FLASH_PAGE_SIZE)
#define FLASH_BANK_NUMBER(addr)   (((addr) < (FLASH_BANK1_BASE + 0x40000U)) ? 1U : 2U)
#define FLASH_BLOCKS_PER_PAGE     (FLASH_EDATA_PAGE_SIZE / sizeof(flashBlock_t))

#define FLASH_TIMEOUT_MS          1000U
#define EDATA_BANK2_START_PAGE    (FLASH_EEPROM_NB_PAGES - 1)

#define EDATA_ACTIVE_SIZE_BYTES   (FLASH_EEPROM_NB_PAGES * FLASH_EDATA_PAGE_SIZE)
#define EDATA_BANK2_START_ADDR    (FLASH_EDATA_BASE + FLASH_EDATA_SIZE - EDATA_ACTIVE_SIZE_BYTES)

#define FLASH_INIT_DOUBLEWORD     (0xdeadbeff)

const uint32_t flashMagic = FLASH_INIT_DOUBLEWORD;

flashBlock_t* flashBlock;
extern flashBlock_t eeprom[];



hal_status_t flash_EDATA_HAL_Write64(uint32_t target_addr, uint32_t* data)
{
    if (EDATA_BANK2_START_ADDR == 0U)
    {
        return HAL_ERROR;
    }

    //uint32_t data_words[2];
    //data_words[0] = (uint32_t)(data64 & 0xFFFFFFFFULL);
    //data_words[1] = (uint32_t)((data64 >> 32U) & 0xFFFFFFFFULL);

    /* 32-Bit Word-Modus setzen (laut HAL_FLASH_EDATA_ProgramByAddr erlaubt) */
    if (HAL_FLASH_SetProgrammingMode(&hflash, HAL_FLASH_PROGRAM_WORD) != HAL_OK)
    {
        return HAL_ERROR;
    }

    HAL_FLASH_ITF_Unlock(HAL_FLASH);

    hal_status_t ret = HAL_FLASH_EDATA_ProgramByAddr(&hflash,
                                                     target_addr,
                                                     data,
                                                     sizeof(uint64_t),
                                                     FLASH_TIMEOUT_MS);

    HAL_FLASH_ITF_Lock(HAL_FLASH);
    return ret;
}

uint64_t flash_EDATA_HAL_Read64(uint32_t target_addr)
{
    uint32_t *ptr = (uint32_t *)(target_addr);
    uint64_t low  = ptr[0];
    uint64_t high = ptr[1];
    return (high << 32U) | low;
}

hal_status_t flash_erase() {
    hal_status_t ret;

    HAL_FLASH_ITF_Unlock(HAL_FLASH);
    ret = HAL_FLASH_EDATA_ErasePage(&hflash, HAL_FLASH_BANK_2, 0, FLASH_EEPROM_NB_PAGES, FLASH_TIMEOUT_MS);
    HAL_FLASH_ITF_Lock(HAL_FLASH);

    uint32_t data[2] = {FLASH_INIT_DOUBLEWORD,0xffffffff};

    flash_EDATA_HAL_Write64(EDATA_BANK2_START_ADDR, data);

    return ret;
}

flashBlock_t* flash_seek(uint8_t idx) {
  uint16_t x = (FLASH_BLOCKS_PER_PAGE * FLASH_EEPROM_NB_PAGES) - 1;
  volatile uint32_t val; 

  do {
    //TRACE_DEBUG("seek %08lx \n", &flashBlock[x]);
    val = *(uint32_t*)&flashBlock[x];
    if ((val & 0xff) == idx) {
      TRACE_DEBUG("seek %08lx \n", (uint32_t)&flashBlock[x]);
      return &flashBlock[x];;
    }
  } while (x--);

  return NULL;
}

uint16_t flash_free(void) {
  uint16_t ret = 0;

  for (uint16_t x = 1; x < (FLASH_BLOCKS_PER_PAGE * FLASH_EEPROM_NB_PAGES); x++) {
    if (*((uint64_t*)&flashBlock[x]) == 0xffffffffffffffff) {
      ret++;
    }
  }

  return ret;
}

uint16_t flash_blocks(void) {
  return FLASH_BLOCKS_PER_PAGE * FLASH_EEPROM_NB_PAGES - 1;
}

uint16_t flash_modified(void) {
  flashBlock_t* foundBlock;
  uint16_t ret = 0;

  for (uint8_t idx = 0; idx < FLASH_EEPROM_NB_BLOCKS; idx++) {
    if (eeprom[idx].idx == idx) {
      foundBlock = flash_seek(idx);
      if (foundBlock == NULL) {
        ret++;
      } else {
        uint64_t* source = (uint64_t*)foundBlock;
        uint64_t* dest = (uint64_t*)&eeprom[idx];
        if (*dest != *source) {
          ret++;
        } 
      }
    }
  }

  return ret;
}

uint8_t flash_push(flashBlock_t* block) {
  uint16_t x = 0;
  flashBlock_t* foundBlock;

  foundBlock = flash_seek(block->idx);
  if (foundBlock) {
    uint64_t fb = flash_EDATA_HAL_Read64((uint32_t)foundBlock);
    TRACE_DEBUG("found %08lx: %08lx %08lx \n",(uint32_t)foundBlock, (uint32_t)fb , (uint32_t)(fb>>32));
    if (memcmp(&fb, block, sizeof(flashBlock_t)) == 0) {
      TRACE_DEBUG("FLASH match %lx: \n",(uint32_t)foundBlock);
      return 1;
    }
  }

  for (x = 1; x < (FLASH_BLOCKS_PER_PAGE * FLASH_EEPROM_NB_PAGES); x++) {
    if (*((uint64_t*)&flashBlock[x]) == 0xffffffffffffffff) {
      break;
    }
  }
  
  if( x == FLASH_BLOCKS_PER_PAGE * FLASH_EEPROM_NB_PAGES) {
    TRACE_DEBUG("FLASH full\n");
    return 0;
  }

  #if !defined(NOTRACE)
  TRACE_DEBUG("FLASH write block %i: %lx: ",x ,(uint32_t)&flashBlock[x]);

  for (uint8_t i=0; i<sizeof(flashBlock_t); i++) {
    uint8_t* b = (uint8_t*)block;
    TRACE_DEBUG_WP("%x ", b[i]);
  }
  #endif  

  uint32_t destAddr = (uint32_t)&flashBlock[x];
  TRACE_DEBUG_WP("\n");

  if (flash_EDATA_HAL_Write64(destAddr, (uint32_t*)block) != HAL_OK) {
    TRACE_DEBUG("flash write error \n");
  }

  return 1;
}

void flash_init(void) {

  //TRACE_DEBUG("FLASH_EEPROM_ADDRESS %08lx\n", FLASH_EEPROM_ADDRESS);
  //TRACE_DEBUG("FLASH_EEPROM_SIZE %08lx\n", FLASH_EEPROM_SIZE);
  //TRACE_DEBUG("FLASH_EEPROM_START_PAGE %i\n", FLASH_EEPROM_START_PAGE);
  //TRACE_DEBUG("FLASH_EEPROM_NB_PAGES %i\n", FLASH_EEPROM_NB_PAGES);
  //TRACE_DEBUG("FLASH_BLOCKS_PER_PAGE %i\n", FLASH_BLOCKS_PER_PAGE);

    if (HAL_FLASH_Init(&hflash, HAL_FLASH) != HAL_OK)
    {
      TRACE_DEBUG("HAL_FLASH_Init fail \n");  
      return;
    }

    hal_flash_itf_ob_edata_area_status_t status = HAL_FLASH_ITF_OB_IsEnabledEDATAArea(HAL_FLASH, HAL_FLASH_BANK_2);
    uint32_t current_start_page = HAL_FLASH_ITF_OB_GetEDATAPageArea(HAL_FLASH, HAL_FLASH_BANK_2);

    if ((status != HAL_FLASH_ITF_OB_EDATA_AREA_ENABLED) || (current_start_page != EDATA_BANK2_START_PAGE))
    {
        HAL_FLASH_ITF_Unlock(HAL_FLASH);
        HAL_FLASH_ITF_OB_Unlock(HAL_FLASH);

        HAL_FLASH_ITF_OB_EnableEDATAArea(HAL_FLASH, HAL_FLASH_BANK_2);
        HAL_FLASH_ITF_OB_SetEDATAPageArea(HAL_FLASH, HAL_FLASH_BANK_2, EDATA_BANK2_START_PAGE);

        if (HAL_FLASH_ITF_OB_Program(HAL_FLASH) != HAL_OK)
        {
            HAL_FLASH_ITF_OB_Lock(HAL_FLASH);
            HAL_FLASH_ITF_Lock(HAL_FLASH);
            TRACE_DEBUG("HAL_FLASH_ITF_OB_Program fail \n"); 
            return;
        }

        HAL_FLASH_ITF_OB_Lock(HAL_FLASH);
        HAL_FLASH_ITF_Lock(HAL_FLASH);

        NVIC_SystemReset();
    }

    flashBlock = (flashBlock_t*)EDATA_BANK2_START_ADDR;

  if (*(uint32_t*)EDATA_BANK2_START_ADDR != FLASH_INIT_DOUBLEWORD) {
    flash_erase();
    TRACE_DEBUG("EEPROM erase %08lx  %08lx \n", EDATA_BANK2_START_ADDR, *(uint32_t*)EDATA_BANK2_START_ADDR);
  } else {
    TRACE_DEBUG("Magic found %08lx  %08lx \n", EDATA_BANK2_START_ADDR, *(uint32_t*)EDATA_BANK2_START_ADDR);
  }

}
