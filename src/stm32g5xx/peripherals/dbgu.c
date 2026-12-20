/* Includes ------------------------------------------------------------------*/
//#include <stm32f103xb.h>
#include <stdio.h>
#include "stm32g5xx_hal.h"
#include "stm32_ll.h"
//#include "mx_def.h"
#include "stm32g5xx.h"
#include "SEGGER_RTT.h"

#ifdef USE_SWO
//signed int fputs(const char *pStr, FILE *pStream)
int _write(int file, char *ptr, int len)
{
    (void)file;
    SEGGER_RTT_Write(0, ptr, len);
    return len;
}
#endif


uint32_t _ITMPort = 0; // The stimulus port from which SWO data is received and displayed.


void SWO_Init(void) {
  
}

