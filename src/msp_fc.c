/* SPDX-License-Identifier: GPL-2.0-only */
/**
 * Copyright (C) 2025 Vitaliy N <vitaliy.nimych@gmail.com>
 */
#include <stdio.h>
#include <string.h>

#include "main.h"
#include "msp.h"

#include "msp_fc.h"

#include "video_overlay.h"
#include "settings.h"


uint16_t debug0;
uint16_t debug1;
uint16_t debug2;
uint16_t debug3;

extern uint16_t triggerLine;
extern videoMode_t videoMode;

#ifdef USE_COLOR
extern uint32_t phase_val[2][10];
extern float phaseOffset;
void set_color_phase(videoMode_t mode);
extern uint16_t colorDelay;
#endif



fc_t fc;
uint8_t boxIdIdx[3] = {0};

uint8_t mspStickpos(void) {
  uint8_t result = 0;
  for (uint8_t i = 0; i < 4; i++) {
    result >>= 2;
    if      (fc.rcChannel[i] > 500   && fc.rcChannel[i] < 1250  ) result |= 0x40;
    else if (fc.rcChannel[i] >= 1250 && fc.rcChannel[i] <= 1750 ) result |= 0x00;
    else if (fc.rcChannel[i] > 1750  && fc.rcChannel[i] < 2500  ) result |= 0x80;
    else result |= 0xc0;
  }
  return result;
}
__weak void cameraControl1_changed(bool value) {
  UNUSED(value);
}

__weak void cameraControl2_changed(bool value) {
  UNUSED(value);
}

__weak void cameraControl3_changed(bool value) {
  UNUSED(value);
}
void msp_reboot(uint8_t rebootMode)
{
    if (rebootMode >= MSP_REBOOT_COUNT)
        return;

#if IS_G5
    LL_PWR_DisableRTCDomainWriteProtection();
    LL_TAMP_BKP_SetRegister(LL_TAMP_BKP_DR1, rebootMode);
    LL_TAMP_BKP_GetRegister(LL_TAMP_BKP_DR1);
#else
    LL_RTC_BKP_SetRegister(RTC, LL_RTC_BKP_DR1, rebootMode);
#endif
    __disable_irq();
    NVIC_SystemReset();
}

bool msp_fc_handle_msp(uint8_t owner, uint16_t msp_cmd, uint16_t data_size, const uint8_t *payload)
{
    uint32_t status;
    UNUSED(owner);

    switch(msp_cmd) {
    case MSP_STATUS:
        if (data_size < 10) {
            break; // malformed/short -- not enough payload to read the status word
        }
        memcpy(&status,&payload[6],4);

        if ( !fc.status.armed && (status & 0x01)) {
            TRACE_INFO("FC ARMED\n");
            fc.status.armed = 1;
            if (settings.displayportEnabled) {
              setSyncMode(EXTERNAL);
            }
        } else if ( fc.status.armed && !(status & 0x01)) {
            TRACE_INFO("FC DISARMED\n");
            fc.status.armed = 0;
            if (settings.displayportEnabled) {
              setSyncMode(AUTOMATIC);
            }
        }

        if (boxIdIdx[0] && (fc.status.cameraControl1 != ((status>>boxIdIdx[0]) & 0x01))) {
          fc.status.cameraControl1 = ((status>>boxIdIdx[0]) & 0x01);
          cameraControl1_changed(fc.status.cameraControl1);
          TRACE_INFO("CAMERA_CONTROL_1 %i\n", fc.status.cameraControl1);
        }   
        if (boxIdIdx[1] && (fc.status.cameraControl2 != ((status>>boxIdIdx[1]) & 0x01))) {
          fc.status.cameraControl2 = ((status>>boxIdIdx[1]) & 0x01);
          cameraControl2_changed(fc.status.cameraControl2);
          TRACE_INFO("CAMERA_CONTROL_2 %i\n", fc.status.cameraControl2);
        }
        if (boxIdIdx[2] && (fc.status.cameraControl3 != ((status>>boxIdIdx[2]) & 0x01))) {
          fc.status.cameraControl3 = ((status>>boxIdIdx[2]) & 0x01);
          cameraControl3_changed(fc.status.cameraControl3);
          TRACE_INFO("CAMERA_CONTROL_3 %i\n", fc.status.cameraControl3);
        }
        break;

    case MSP_BOXIDS:
        for (uint16_t i = 0; i < data_size; i++) {
          if (payload[i] == MSP_BOXID_CAMERA_CONTROL_1) {
            boxIdIdx[0] = i;
            TRACE_INFO("BOXID CAMERA_CONTROL_1 %02x\n", i)
          }
          if (payload[i] == MSP_BOXID_CAMERA_CONTROL_2) {
            boxIdIdx[1] = i;
            TRACE_INFO("BOXID CAMERA_CONTROL_2 %02x\n", i)
          }
          if (payload[i] == MSP_BOXID_CAMERA_CONTROL_3) {
            boxIdIdx[2] = i;
            TRACE_INFO("BOXID CAMERA_CONTROL_3 %02x\n", i)
          }
        }
        break;

    case MSP_RC:
        memcpy(fc.rcChannel, (uint16_t*)payload, sizeof(fc.rcChannel));
        fc.stickPos = mspStickpos();
        break;
        
    case MSP_REBOOT:
        if(data_size > 0) {
          msp_reboot(payload[0]);
        }
        break;

    case MSP_DEBUG:
        debug0 = payload[0] + (uint16_t)(payload[1]<<8);
        debug1 = (uint16_t)payload[2];
        debug2 = payload[4] + (uint16_t)(payload[5]<<8);
        debug3 = payload[6] + (uint16_t)(payload[7]<<8);
        TRACE_INFO("target_debug %04x %04x %04x %04x\n", debug0, debug1, debug2, debug3);
        switch (debug1) {
        case 0:
#if defined(USE_VTX)
            rf_pa_set_vref_mv(debug0);
#endif
            break;
        case 1:
            
            break;
        case 2:
          #if defined(USE_COLOR)
            colorDelay = debug0;
            LL_TIM_OC_SetCompareCH1(TIM1, TIM1_AUTORELOAD - (debug0 % TIM1_AUTORELOAD));
          #endif
            break;
        case 3:
            LL_TIM_OC_SetCompareValue(TIM1, LL_TIM_OC_COMPARE_UNIT_2, debug0);
            break;
        case 4:
            triggerLine = debug0;
            break;
        case 5:
        case 6:

            break;
        case 7:
        case 8:
        case 9:

            break;
        default:
            break;
        }
        break;
    default:
        return false;
    }
    return true;
}
