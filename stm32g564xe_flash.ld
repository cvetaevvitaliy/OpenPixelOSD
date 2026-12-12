/**
******************************************************************************
* @file    stm32g564xe_flash.ld
* @brief   Linker File
******************************************************************************
* @attention
*
* Copyright (c) 2026 STMicroelectronics.
* All rights reserved.
*
* This software is licensed under terms that can be found in the LICENSE file
* in the root directory of this software component.
* If no LICENSE file comes with this software, it is provided AS-IS.
*
******************************************************************************
*/

/* Entry Point */
ENTRY(Reset_Handler)

HEAP_SIZE = 0x1000;
STACK_SIZE = 0x1000;

__eeprom_size = 0x4000;             /* 16K */
__msp_font_size = 0x8000;           /* 32K */
__flash_logo_size = 0x2000;         /* 8K */
__flash_sys_font_size = 0x4000;     /* 16K */

MEMORY
{
  ROM (rx) : org = 0x8000000, len = 0x80000 - __eeprom_size - __msp_font_size - __flash_logo_size - __flash_sys_font_size
  RAM (xrw) : org = 0x20000000, len = 96k
  FLASH_SYS_FONT (rx) : ORIGIN = 0x08000000 + (0x80000 - __eeprom_size - __msp_font_size - __flash_logo_size - __flash_sys_font_size), LENGTH = __flash_sys_font_size
  FLASH_LOGO (rx)     : ORIGIN = 0x08000000 + (0x80000 - __eeprom_size - __msp_font_size - __flash_logo_size), LENGTH = __flash_logo_size
  FLASH_MSP_FONT (rx) : ORIGIN = 0x08000000 + (0x80000 - __eeprom_size - __msp_font_size), LENGTH = __msp_font_size
  FLASH_EEPROM (rx)   : ORIGIN = 0x08000000 + (0x80000 - __eeprom_size), LENGTH = __eeprom_size
}

SECTIONS
{
  .vectors :
  {
    . = ALIGN(8);
    KEEP(*(.vectors));
    . = ALIGN(8);
  } > ROM

  .text :
  {
    . = ALIGN(8);
    *(.text);
    *(.text*);
    *(.glue_7);
    *(.glue_7t);
    *(.eh_frame);
    KEEP (*(.init));
    KEEP (*(.fini));
    . = ALIGN(8);
    _etext = .;
  } > ROM

  .rodata :
  {
    . = ALIGN(8);
    *(.rodata);
    *(.rodata*);
    . = ALIGN(8);
  } > ROM

  .ARM.extab (READONLY) :
  {
    . = ALIGN(8);
    *(.ARM.extab* .gnu.linkonce.armextab.*)
    . = ALIGN(8);
  } > ROM

  .ARM (READONLY) :
  {
    . = ALIGN(8);
    __exidx_start = .;
    *(.ARM.exidx*);
    __exidx_end = .;
    . = ALIGN(8);
  } > ROM

  .preinit_array (READONLY) :
  {
    . = ALIGN(8);
    PROVIDE_HIDDEN (__preinit_array_start = .);
    KEEP (*(.preinit_array*));
    PROVIDE_HIDDEN (__preinit_array_end = .);
    . = ALIGN(8);
  } > ROM

  .init_array (READONLY) :
  {
    . = ALIGN(8);
    PROVIDE_HIDDEN (__init_array_start = .);
    KEEP (*(SORT(.init_array.*)));
    KEEP (*(.init_array*));
    PROVIDE_HIDDEN (__init_array_end = .);
    . = ALIGN(8);
  } > ROM

  .fini_array (READONLY) :
  {
    . = ALIGN(8);
    PROVIDE_HIDDEN (__fini_array_start = .);
    KEEP (*(SORT(.fini_array.*)));
    KEEP (*(.fini_array*));
    PROVIDE_HIDDEN (__fini_array_end = .);
    . = ALIGN(8);
  } > ROM

  .copy.table (READONLY) :
  {
    . = ALIGN(8);
    __copy_table_start__ = .;
    LONG(LOADADDR(.data));
    LONG (ADDR(.data));
    LONG (SIZEOF(.data) / 4);
    __copy_table_end__ = .;
  } > ROM

  .zero.table (READONLY) :
  {
    . = ALIGN(8);
    __zero_table_start__ = .;
    LONG (ADDR(.bss));
    LONG (SIZEOF(.bss) / 4);
    __zero_table_end__ = .;
  } > ROM

  .data :
  {
    . = ALIGN(8);
    _sidata = LOADADDR(.data);
    __data_start__ = .;
    _sdata = .;
    *(.data);
    *(.data*);
    . = ALIGN(8);
    _edata = .;
  } > RAM AT> ROM

  .bss :
  {
    . = ALIGN(8);
    _sbss = .;
    __bss_start__ = _sbss;
    *(.bss);
    *(.bss*);
    *(COMMON);
    . = ALIGN(8);
    _ebss = .;
    __bss_end__ = _ebss;
  } > RAM

  .heap (NOLOAD) :
  {
    . = ALIGN(8);
    __end__ = .;
    PROVIDE (end = .);
    _heap_start = .;
    . += HEAP_SIZE;
    . = ALIGN(8);
    _heap_end = .;
    __HeapLimit = .;
  } > RAM

  .stack (NOLOAD) :
  {
    . = ALIGN(8);
    __StackLimit = .;
    . += STACK_SIZE;
    . = ALIGN(8);
    __StackTop = .;
    _estack = .;
    __stack = .;
  } > RAM


  /* === Separate section for the font, aligned to 4 bytes === */
  .system_font :
    {
      . = ALIGN(4);
      __system_font_start = .;
      KEEP(*(.system_font))
      KEEP(*(.system_font.*))
      . = ALIGN(4);
      __system_font_end = .;
    } > FLASH_SYS_FONT

  .font :
  {
    . = ALIGN(4);         /* start of the section – align to 4 bytes */
    __font_start = .;
    KEEP(*(.font))        /* capture everything from the .font section */
    KEEP(*(.font.*))      /* also capture subsections .font.* */
    . = ALIGN(4);         /* end of the section – align to 4 bytes */
    __font_end = .;
  } > FLASH_MSP_FONT         /* place in the FLASH_FONT region */


  /* === Separate section for the eeprom, aligned to 4 bytes === */
  .eeprom (NOLOAD):
  {
    . = ALIGN(4);         /* start of the section – align to 4 bytes */
    __eeprom_start = .;
    KEEP(*(.eeprom))       /* capture everything from the .eeprom section */
    KEEP(*(.eeprom.*))     /* also capture subsections .eeprom.* */
    . = ALIGN(4);         /* end of the section – align to 4 bytes */
    __eeprom_end = .;
  } > FLASH_EEPROM         /* place in the FLASH_EEPROM region */

  /* === Separate section for the logo, aligned to 4 bytes === */
  .logo :
  {
    . = ALIGN(4);         /* start of the section – align to 4 bytes */
    __logo_start = .;
    KEEP(*(.logo))        /* capture everything from the .font section */
    KEEP(*(.logo.*))      /* also capture subsections .font.* */
    . = ALIGN(4);         /* end of the section – align to 4 bytes */
    __logo_end = .;
  } > FLASH_LOGO         /* place in the FLASH_LOGO region */


  /DISCARD/ :
  {
    libc.a ( * )
    libm.a ( * )
    libgcc.a ( * )
  }

  .ARM.attributes 0 :
  {
    *(.ARM.attributes)
  }
}
