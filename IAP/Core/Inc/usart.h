/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.h
  * @brief   This file contains all the function prototypes for
  *          the usart.c file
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
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USART_H__
#define __USART_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#include "wifi.h"
#include "queue.h"
#include <stdlib.h>
#include <string.h>
/* USER CODE END Includes */

extern UART_HandleTypeDef huart1;

extern UART_HandleTypeDef huart2;

/* USER CODE BEGIN Private defines */
extern DMA_HandleTypeDef hdma_usart1_rx;
extern DMA_HandleTypeDef hdma_usart1_tx;
extern DMA_HandleTypeDef hdma_usart2_rx;
extern DMA_HandleTypeDef hdma_usart2_tx;
    
extern char usart1_rx_buffer[200];
extern int usart1_rx_flag;
extern int usart1_rx_len;
    
extern int extent_100_flag;

extern uint16_t volatile dma_read_index;
extern uint16_t volatile current_write_index;

extern Queue_t queue;

/* USER CODE END Private defines */

void MX_USART1_UART_Init(void);
void MX_USART2_UART_Init(void);

/* USER CODE BEGIN Prototypes */

uint16_t crc16_modbus(const uint8_t *data, size_t len);
uint16_t crc16_modbus_circle(const uint8_t *data, uint16_t start, uint16_t end);
uint16_t crc16_modbus_words(const uint16_t *words, size_t word_count);
uint16_t compare_str_on_circle(const uint8_t *data, uint16_t start, uint16_t end, const uint8_t *data1);

uint16_t protect_movement(uint16_t origin, uint16_t offset,char mode);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */

