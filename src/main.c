/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include "main.h"
#include "msp.h"
#include "msp_displayport.h"
#include "system.h"
#include "usb.h"
#include "video_gen.h"
#include "video_overlay.h"
#include "canvas_char.h"

#include "eeprom.h"
#include "led.h"
#include "settings.h"
#include "settingsMenu.h"
#if defined(USE_VTX)
#include "rtc6705.h"
#include "rf_pa.h"
#include "vtx_msp.h"
#endif
#if defined(USE_SWO)
#include "dbgu.h"
#endif
#include <stdio.h>
#include <string.h>

#if defined(USE_GRAPHICS)
#include "video_graphics.h"
#endif

#define LED_BLINK_INTERVAL 500 // milliseconds
#define DEBUG_LOOP_INTERVAL 200 // milliseconds
#define LOGO_TIMEOUT_MS 4000 // 4 seconds

void led_blink(void);
void logo_timeout_check(void);

//extern volatile uint16_t sync_voltage;
//extern uint16_t sync_voltage_low;
//#if defined(USE_VTX)
//extern double rf_detector;
//#endif



extern uint16_t sync_voltage_black;
extern uint16_t sync_voltage_low;

void debug_print_loop(void)
{
    static uint32_t last_tick = 0;
    char buffer[31];

    if ((HAL_GetTick() - last_tick) >= DEBUG_LOOP_INTERVAL) {
        last_tick = HAL_GetTick();

        snprintf(buffer, 30, "TEMP:%2.1f    ", adc_read_mcu_temp_c());
        canvas_char_write(1, 11, buffer, strlen(buffer),0);

        snprintf(buffer, 30, "ADC1:%i    ", adc1_read_mv(0));
        canvas_char_write(1, 12, buffer, strlen(buffer),1);
        
        //snprintf(buffer, 30, "ADC2:%i    ", adc1_read_mv(1));
        //canvas_char_write(1, 12, buffer, strlen(buffer),2);
        
        snprintf(buffer, 30, "SYNC:%i/%i   ", sync_voltage_black, sync_voltage_low);
        canvas_char_write(1, 13, buffer, strlen(buffer),3);       

        TRACE_INFO("ADC1: %i ADC2: %i ADC3: %i temp: %2.1f VDDA: %lu \n",
          adc1_read_mv(0), 
          adc1_read_raw(1), 
          adc1_read_raw(2),
          adc_read_mcu_temp_c(),
          adc_read_vdda_mv()
          ); // Loop debug printf here
          
    }
}

#if defined(BUILD_VARIANT_BLINKY)
int main (void)
{
    mx_system_init();
    gpio_init();

    while (1) {
        led_blink();
    }
}
#endif

#if !defined(BUILD_VARIANT_BLINKY)
int main (void)
{
    check_bootloader();
    system_init();
#ifdef USE_SWO
    SWO_Init();
    TRACE_INFO_WP("\n");
    TRACE_INFO("OpenPixelOSD\n");
    TRACE_INFO("Compiled: %s %s --\n", __DATE__, __TIME__);
#endif
    gpio_init();

    usb_init();
    dma_init();
    led_init();
    adc_init();
    eeprom_init();              // before anything reads/writes EEPROM
    settings_load();
#if defined(USE_PA)
    vtx_power_levels_init();   // after flash_init(), before rf_pa_init()/first MSP config
#endif
    led_set(0, RGB_WHITE);    
    led_set(2, RGB_RED);
    led_set(1, RGB_GREEN);
    video_overlay_init();

#if defined(USE_GRAPHICS)
    video_graphics_init();
    video_draw_text_system_font(FONT_SYSTEM_WIDTH * 2, VIDEO_HEIGHT - FONT_SYSTEM_HEIGHT, "WAITING MSP...");
    video_graphics_draw_complete();
#endif
    msp_init();

#if defined(USE_VTX)
    if(rtc6705_init()) {
        printf("rtc6705 detected\r\n");

#if defined(USE_PA)
        rf_pa_init(); // must run before rtc6705_set_frequency(): that call
                      // gates rf_pa_disable()/rf_pa_enable() around retuning,
                      // which need PA_ON_Pin already in output mode and
                      // DAC1 ch2 already enabled.
#endif

        rtc6705_set_frequency(5880); // TODO: remove after implementing configuration saving to flash
    }
#endif

    bool last_new_field = new_field;
    while (1)
    {
        bool field_edge_flag = new_field == false && last_new_field == true;
        (void)field_edge_flag;

        last_new_field = new_field;

        msp_loop_process();
        led_blink();
        debug_print_loop();
        logo_timeout_check();
        video_sync_loop();
        usb_loop();
        msp_menu();

#if defined(USE_VTX) && defined(USE_PA)
        rf_pa_loop(field_edge_flag);
        vtx_power_levels_flush_if_dirty(); // deferred EEPROM write
#endif

#if 0 // TODO: remove later
// For test only - 3D cube animation
#if defined(USE_GRAPHICS)
        if (field_edge_flag) {
            video_draw_3d_cube_animation();
        }
#endif
#endif

    }
}
#endif

void led_blink(void)
{
    static uint32_t last_tick = 0;

    if ((HAL_GetTick() - last_tick) >= LED_BLINK_INTERVAL) {
      led_toggle(LED_STATE);
      led_toggle(2);
      last_tick = HAL_GetTick();
    }
}

void logo_timeout_check(void)
{
    static uint32_t boot_time = 0;
    static bool timeout_checked = false;
    extern bool show_logo;

    // Initialize boot time on first call
    if (boot_time == 0) {
        boot_time = HAL_GetTick();
    }

    // Check if LOGO_TIMEOUT_MS has elapsed, clear logo and version string if so
    if (!timeout_checked && (HAL_GetTick() - boot_time) >= LOGO_TIMEOUT_MS) {
        show_logo = false;
        // Clear the canvas to remove version string
        //canvas_char_clean();
        //canvas_char_draw_complete();
        timeout_checked = true;
    }
}
