/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "eeprom.h"
#include "main.h"
#include <stdbool.h>
#include <string.h>

extern uint8_t __eeprom_start[];
extern uint8_t __eeprom_size[];

bool flash_erase(void);
flashBlock_t* flash_seek(uint8_t idx);
uint16_t flash_free(void);
uint16_t flash_modified(void);
uint16_t flash_blocks(void);
uint8_t flash_push(flashBlock_t* block);
void flash_init(void);

CCMRAM_BSS flashBlock_t eeprom[FLASH_EEPROM_NB_BLOCKS];


bool eeprom_read(flashBlock_t* val) {
  if(val->idx >= FLASH_EEPROM_NB_BLOCKS) {
    return false;
  }
  
  if (eeprom[val->idx].idx == val->idx) {
    memcpy(val, &eeprom[val->idx], sizeof(flashBlock_t));
    return true;
  }
  return false;

}

void eeprom_write(flashBlock_t* val) {
  if(val->idx >= FLASH_EEPROM_NB_BLOCKS) {
    return;
  }
  memcpy(&eeprom[val->idx] ,val, sizeof(flashBlock_t));

}


void eeprom_save(void) {
  TRACE_DEBUG_WP("FLASH modified blocks: %i  free blocks: %i/%i\n\n",flash_modified(), flash_free(), flash_blocks());

  if (flash_modified() > flash_free()) {
    flash_erase();
    TRACE_DEBUG("EEPROM FLASH reorg\n");
  }

  for (uint8_t idx = 0; idx < FLASH_EEPROM_NB_BLOCKS; idx++) {
    if (eeprom[idx].idx == idx) {
      TRACE_DEBUG("EEPROM save block %i\n", idx);
      flash_push((flashBlock_t*)&eeprom[idx]);
    }
  }
  
}


void eeprom_dump(void) {
#if !defined(NOTRACE)
  TRACE_DEBUG("");
  for (uint8_t idx = 0; idx < FLASH_EEPROM_NB_BLOCKS; idx++) {
    TRACE_DEBUG_WP("%02x ", eeprom[idx].idx);
    for (uint8_t i=0; i<7; i++) {
      TRACE_DEBUG_WP("%02x ", eeprom[idx].value[i]);
    }
    if ((idx & 0x03) == 0x03) {
      TRACE_DEBUG_WP("\n");
      TRACE_DEBUG("");
    } else {
      TRACE_DEBUG_WP("  ");
    }
  }
  TRACE_DEBUG_WP("\n");
  TRACE_DEBUG_WP("FLASH modified blocks: %i  free blocks: %i/%i\n\n",flash_modified(), flash_free(), flash_blocks());
  //TRACE_DEBUG_WP("FLASH modified blocks: %i  free blocks: %i/%i\n\n",0, flash_free(), flash_blocks());
#endif
}


void eeprom_init(void) {
  flashBlock_t* block;
  
  flash_init();

  memset(eeprom, 0xff, sizeof(flashBlock_t) * FLASH_EEPROM_NB_BLOCKS);
  
  for (uint8_t idx = 0; idx < FLASH_EEPROM_NB_BLOCKS; idx++) {
    block = flash_seek(idx);
    if (block) {
      TRACE_DEBUG("EEPROM load block %i\n", idx);
      uint64_t* source = (uint64_t*)block;
      uint64_t* dest = (uint64_t*)&eeprom[idx];
      *dest = *source;
    }
  }

  eeprom_dump();
}
