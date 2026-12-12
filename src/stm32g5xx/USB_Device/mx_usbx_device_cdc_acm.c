/**
  ******************************************************************************
  * @file    mx_usbx_device_cdc_acm.c
  * @brief   USBX Device CDC ACM applicative source file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025-2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the mx_usbx_license.md file
  * in the same directory as the generated code.
  * If no mx_usbx_license.md file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "mx_usbx_device_cdc_acm.h"
#include "mx_usbx_app.h"
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define CDC_RX_BUFFER_SIZE  64U

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
static UX_SLAVE_CLASS_CDC_ACM *cdc_acm = UX_NULL;

/* RX-Status & Puffer */
static UCHAR rx_buffer[CDC_RX_BUFFER_SIZE];
static ULONG rx_actual_length = 0;

/* TX-Status (Zero-Copy Pointer auf deinen externen Puffer) */
static uint8_t *tx_ptr = NULL;
static ULONG tx_len = 0;
static ULONG tx_actual_length = 0;
static uint8_t tx_busy = 0;

/* Private function prototypes -----------------------------------------------*/

/**
  * @brief  usbd_cdc_acm_activate
  *         This function is called when insertion of a CDC ACM device.
  * @param  cdc_acm_instance: Pointer to the cdc acm class instance.
  * @retval none
  */
VOID usbd_cdc_acm_activate(VOID *cdc_acm_instance)
{
  cdc_acm = (UX_SLAVE_CLASS_CDC_ACM *)cdc_acm_instance;
  tx_busy = 0;
  tx_ptr = NULL;
}

/**
  * @brief  usbd_cdc_acm_deactivate
  *         This function is called when extraction of a CDC ACM device.
  * @param  cdc_acm_instance: Pointer to the cdc acm class instance.
  * @retval none
  */
VOID usbd_cdc_acm_deactivate(VOID *cdc_acm_instance)
{
  UX_PARAMETER_NOT_USED(cdc_acm_instance);
  cdc_acm = UX_NULL;
  tx_busy = 0;
  tx_ptr = NULL;
}

/**
  * @brief  usbd_cdc_acm_ParameterChange
  *         This function is invoked to manage the CDC ACM class requests.
  * @param  cdc_acm_instance: Pointer to the cdc acm class instance.
  * @retval none
  */
VOID usbd_cdc_acm_ParameterChange(VOID *cdc_acm_instance)
{
  UX_PARAMETER_NOT_USED(cdc_acm_instance);

  return;
}

uint8_t CDC_Transmit_FS(uint8_t *Buf, uint32_t Len)
{
  if ((cdc_acm == UX_NULL) || (tx_busy != 0U) || (Buf == NULL) || (Len == 0U))
  {
    return USBD_BUSY;
  }

  if ((cdc_acm == UX_NULL) || (Buf == NULL) || (Len == 0U))
  {
    return USBD_FAIL;
  }

  tx_ptr = Buf;
  tx_len = (ULONG)Len;
  tx_actual_length = 0;
  tx_busy = 1U;

  return USBD_OK;
}

/**
  * @brief  Zyklische Polling-Funktion für RX und TX (in main()-while(1) aufrufen)
  */
VOID CDC_Process(VOID)
{
  UINT status;

  if (cdc_acm == UX_NULL)
  {
    return;
  }

  /* 1. RX behandeln */
  status = ux_device_class_cdc_acm_read_run(cdc_acm,
                                            rx_buffer,
                                            CDC_RX_BUFFER_SIZE,
                                            &rx_actual_length);

  if ((status == UX_STATE_NEXT) && (rx_actual_length > 0U))
  {
    uint32_t received_len = (uint32_t)rx_actual_length;
    CDC_Receive_FS(rx_buffer, &received_len);
  }

  /* 2. TX behandeln (nur wenn ein Auftrag über CDC_Send_Data gestartet wurde) */
  if (tx_busy != 0U)
  {
    status = ux_device_class_cdc_acm_write_run(cdc_acm,
                                               (UCHAR *)tx_ptr,
                                               tx_len,
                                               &tx_actual_length);

    if (status == UX_STATE_NEXT)
    {
      uint32_t sent_len = (uint32_t)tx_actual_length;
      tx_busy = 0U;
      tx_ptr = NULL;
      CDC_TransmitCplt_FS(&sent_len);
    }
    else if (status != UX_STATE_WAIT)
    {
      /* Fehler oder Abbruch (z. B. Kabel getrennt) */
      tx_busy = 0U;
      tx_ptr = NULL;
    }
  }
}

uint8_t CDC_Is_Connected(VOID)
{
  if (cdc_acm == UX_NULL)
  {
    return 0U;
  }

  if (cdc_acm->ux_slave_class_cdc_acm_data_dtr_state == 0U)
  {
    return 0U;
  }

  return 1U;
}

/**
  * @brief  Weak-Callbacks (kannst du direkt in deiner main.c oder User-Datei definieren)
  */
__WEAK int8_t CDC_Receive_FS(uint8_t *Buf, uint32_t *Len)
{
  UX_PARAMETER_NOT_USED(Buf);
  UX_PARAMETER_NOT_USED(Len);
  return 0;
}

__WEAK int8_t CDC_TransmitCplt_FS(uint32_t *Len)
{
  UX_PARAMETER_NOT_USED(Len);
  return 0;
}
