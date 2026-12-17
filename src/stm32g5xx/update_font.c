/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "update_font.h"
#include "main.h"
#include "stm32g5xx.h"
#include <string.h>
#include "system.h"

#define FLASH_BANK1_BASE        0x08000000U

// extern from linker script
extern uint8_t __font_start;
extern uint8_t __font_end;

hal_flash_handle_t* flash_handle();

#define FLASH_FONT_ADDRESS      ((uint32_t)&__font_start)
#define FLASH_FONT_SIZE         ((uint32_t)(&__font_end - &__font_start))
#define FONT_CHARS_SIZE         64U // 64 bytes per char
#define FONT_CHARS_COUNT        256U // 256 charters (0x00 - 0xFF)

#define FLASH_FONT_START_PAGE   ((FLASH_FONT_ADDRESS - FLASH_BANK1_BASE) / FLASH_PAGE_SIZE)
#define FLASH_FONT_NB_PAGES     (FLASH_FONT_SIZE / FLASH_PAGE_SIZE)

#define FLASH_BANK_NUMBER(addr) (((addr) < (FLASH_BANK1_BASE + 0x40000U)) ? 1U : 2U)

#define FLASH_TIMEOUT_MS          1000U


int update_font_symbol_write(uint8_t char_index, const uint8_t *data_64bytes, size_t data_size)
{
    return update_font_symbol_write_bulk(char_index, data_64bytes, data_size);
}

int update_font_symbol_write_bulk(uint8_t char_index, const uint8_t *data_64bytes, size_t data_size)
{

    if (data_size != FONT_CHARS_SIZE || data_64bytes == NULL) return UPDATE_FONT_ERR_INVALID_SIZE;

    uint32_t char_offset = char_index * FONT_CHARS_SIZE;
    if (char_offset + FONT_CHARS_SIZE > FLASH_FONT_SIZE) return UPDATE_FONT_ERR_OUT_OF_RANGE;

    // Address of the char in flash
    uint32_t char_flash_addr = FLASH_FONT_ADDRESS + char_offset;

    // Determine the base address of the flash page where the symbol is located
    uint32_t page_start_addr = char_flash_addr & ~(FLASH_PAGE_SIZE - 1);

    // Buffer for copying the font char
    uint32_t font_buffer[FONT_CHARS_SIZE/sizeof(uint32_t)]; 

    // Copy the font char into the char buffer
    memcpy(font_buffer, data_64bytes, FONT_CHARS_SIZE);

    // Unlocking flash memory
    hal_status_t status = HAL_FLASH_ITF_Unlock(HAL_FLASH);;
    if (status != HAL_OK) return UPDATE_FONT_ERR_FLASH_UNLOCK;

    // Erase the flash page if char is the first char in the page
    if (char_flash_addr == page_start_addr) {
      uint32_t start_page = (page_start_addr - FLASH_BANK1_BASE) / FLASH_PAGE_SIZE;
      uint32_t status = HAL_FLASH_ErasePage(flash_handle(), HAL_FLASH_BANK_2, start_page, 1, FLASH_TIMEOUT_MS);
      if (status != HAL_OK) {
        HAL_FLASH_ITF_Lock(HAL_FLASH);
        return UPDATE_FONT_ERR_FLASH_ERASE;
      }
    }
   
    // Write the font char
    status = HAL_FLASH_ProgramByAddr(flash_handle(),
                                     char_flash_addr,
                                     font_buffer,
                                     data_size,
                                     FLASH_TIMEOUT_MS);
    if (status != HAL_OK) {
        HAL_FLASH_ITF_Lock(HAL_FLASH);
        return UPDATE_FONT_ERR_FLASH_WRITE;
    }
        
    HAL_FLASH_ITF_Lock(HAL_FLASH);
    return UPDATE_FONT_OK;
}