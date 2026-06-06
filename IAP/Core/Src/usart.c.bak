/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   This file provides code for the configuration
  *          of the USART instances.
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
/* Includes ------------------------------------------------------------------*/
#include "usart.h"

/* USER CODE BEGIN 0 */
#include <stdio.h>

Queue_t queue;

char usart1_rx_buffer[200];
int usart1_rx_flag = 0;
int usart1_rx_len = 0;

/* USER CODE END 0 */

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart1_rx;
DMA_HandleTypeDef hdma_usart1_tx;
DMA_HandleTypeDef hdma_usart2_rx;
DMA_HandleTypeDef hdma_usart2_tx;

/* USART1 init function */

void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}
/* USART2 init function */

void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */
    /* USART1 clock enable */
    __HAL_RCC_USART1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART1 DMA Init */
    /* USART1_RX Init */
    hdma_usart1_rx.Instance = DMA1_Channel5;
    hdma_usart1_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart1_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_rx.Init.Mode = DMA_NORMAL;
    hdma_usart1_rx.Init.Priority = DMA_PRIORITY_LOW;
    if (HAL_DMA_Init(&hdma_usart1_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmarx,hdma_usart1_rx);

    /* USART1_TX Init */
    hdma_usart1_tx.Instance = DMA1_Channel4;
    hdma_usart1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart1_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_tx.Init.Mode = DMA_NORMAL;
    hdma_usart1_tx.Init.Priority = DMA_PRIORITY_LOW;
    if (HAL_DMA_Init(&hdma_usart1_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmatx,hdma_usart1_tx);

    /* USART1 interrupt Init */
    HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspInit 1 */

  /* USER CODE END USART1_MspInit 1 */
  }
  else if(uartHandle->Instance==USART2)
  {
  /* USER CODE BEGIN USART2_MspInit 0 */

  /* USER CODE END USART2_MspInit 0 */
    /* USART2 clock enable */
    __HAL_RCC_USART2_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART2 DMA Init */
    /* USART2_RX Init */
    hdma_usart2_rx.Instance = DMA1_Channel6;
    hdma_usart2_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart2_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart2_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart2_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart2_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart2_rx.Init.Mode = DMA_CIRCULAR;
    hdma_usart2_rx.Init.Priority = DMA_PRIORITY_LOW;
    if (HAL_DMA_Init(&hdma_usart2_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmarx,hdma_usart2_rx);

    /* USART2_TX Init */
    hdma_usart2_tx.Instance = DMA1_Channel7;
    hdma_usart2_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart2_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart2_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart2_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart2_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart2_tx.Init.Mode = DMA_NORMAL;
    hdma_usart2_tx.Init.Priority = DMA_PRIORITY_LOW;
    if (HAL_DMA_Init(&hdma_usart2_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmatx,hdma_usart2_tx);

    /* USART2 interrupt Init */
    HAL_NVIC_SetPriority(USART2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART2_IRQn);
  /* USER CODE BEGIN USART2_MspInit 1 */

  /* USER CODE END USART2_MspInit 1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();

    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9|GPIO_PIN_10);

    /* USART1 DMA DeInit */
    HAL_DMA_DeInit(uartHandle->hdmarx);
    HAL_DMA_DeInit(uartHandle->hdmatx);

    /* USART1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */
  }
  else if(uartHandle->Instance==USART2)
  {
  /* USER CODE BEGIN USART2_MspDeInit 0 */

  /* USER CODE END USART2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART2_CLK_DISABLE();

    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_2|GPIO_PIN_3);

    /* USART2 DMA DeInit */
    HAL_DMA_DeInit(uartHandle->hdmarx);
    HAL_DMA_DeInit(uartHandle->hdmatx);

    /* USART2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART2_IRQn);
  /* USER CODE BEGIN USART2_MspDeInit 1 */

  /* USER CODE END USART2_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
int fputc(int ch, FILE *f)
{
    while (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_TXE) == RESET);
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}

// 在你的工程中添加回调函数

// 全局变量：环形缓冲区读指针
uint16_t volatile dma_read_index = 0;
uint16_t volatile current_write_index = 0;
uint16_t volatile last_end_point = 0;

int extent_100_flag = 0;

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if(huart->Instance == USART2)
    {
        // 1. 清除空闲中断标志位
        __HAL_UART_CLEAR_IDLEFLAG(&huart2);

        dma_read_index = current_write_index;
        // 计算本次接收到的新数据长度（从上次读指针到当前写指针之间的长度）
        current_write_index = RX_BUFFER_LEN - __HAL_DMA_GET_COUNTER(&hdma_usart2_rx);
        if(current_write_index < dma_read_index){
            wifi_control.rx_flag = 1;
        }
        wifi_control.current_len = (current_write_index >= dma_read_index) ?
                       (current_write_index - dma_read_index) :
                       (RX_BUFFER_LEN - dma_read_index + current_write_index);
        if (wifi_control.current_len > 0) {
            wifi_control.rx_flag = 1;
            
            if(dma_read_index > current_write_index){
                int first_cpy_len = RX_BUFFER_LEN - dma_read_index;
                int second_cpy_len = current_write_index;
                if(first_cpy_len > (RX_BUFFER_LEN - data_process.end_point)){
                    int point_len1 = RX_BUFFER_LEN - data_process.end_point;
                    int point_len2 = first_cpy_len - RX_BUFFER_LEN - data_process.end_point;
                    memcpy(data_process.rx_buffer + data_process.end_point, wifi_control.rx_buffer + dma_read_index, point_len1);
                    memcpy(data_process.rx_buffer, wifi_control.rx_buffer + dma_read_index + point_len1, point_len2);
                }else{
                    memcpy(data_process.rx_buffer + data_process.end_point, wifi_control.rx_buffer + dma_read_index, first_cpy_len);
                }
                
                memcpy(data_process.rx_buffer + data_process.end_point + first_cpy_len, wifi_control.rx_buffer, second_cpy_len);
            }else{
                if(wifi_control.current_len > (RX_BUFFER_LEN - data_process.end_point)){
                    int point_len1 = RX_BUFFER_LEN - data_process.end_point;
                    int point_len2 = wifi_control.current_len - RX_BUFFER_LEN - data_process.end_point;
                    memcpy(data_process.rx_buffer + data_process.end_point, wifi_control.rx_buffer + dma_read_index, point_len1);
                    memcpy(data_process.rx_buffer, wifi_control.rx_buffer + dma_read_index + point_len1, point_len2);
                }else{
                    memcpy(data_process.rx_buffer + data_process.end_point, wifi_control.rx_buffer + dma_read_index, wifi_control.current_len);
                }
            }
            
            data_process.current_len += wifi_control.current_len;
            last_end_point = data_process.end_point;
            data_process.end_point += wifi_control.current_len;
            
            if(data_process.end_point >= RX_BUFFER_LEN){
                data_process.end_point -= RX_BUFFER_LEN;
            }
            dma_translate_info_t temp;
            temp.start = last_end_point;
            temp.end   = data_process.end_point;
            temp.len = wifi_control.current_len;
            Queue_EnQueue(&queue,&temp);
        }

    }else if(huart->Instance == USART1){
        // 1. 清除空闲中断标志位
        __HAL_UART_CLEAR_IDLEFLAG(&huart1);
        // 2. 停止 DMA 接收，计算数据长度
        HAL_UART_AbortReceive(&huart1);
        usart1_rx_len = RX_BUFFER_LEN - __HAL_DMA_GET_COUNTER(&hdma_usart1_rx);
        // 3. 标记接收完成
        if(usart1_rx_len > 0)
        {
            usart1_rx_flag = 1;
        }
        // 4. 重新启动 DMA 接收，准备下一次数据
        HAL_UARTEx_ReceiveToIdle_DMA(&huart1, (uint8_t *)usart1_rx_buffer, RX_BUFFER_LEN);
    }
}

// 原始的按字节 CRC16 Modbus 函数
uint16_t crc16_modbus(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFF,temp = 0;
    const uint16_t poly = 0x8005;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 0x0001)
                crc = (crc >> 1) ^ poly;
            else
                crc >>= 1;
        }
    }
    return crc;
}

// 原始的按字节 CRC16 Modbus 函数
uint16_t crc16_modbus_circle(const uint8_t *data, uint16_t start, uint16_t end)
{ 
    printf("change after\r\n");
    printf(" head_point:%d\r\n end_point :%d\r\n",start,end);
    uint16_t crc = 0xFFFF,temp = 0,len = 0;
    if(end < start){
        len = end + RX_BUFFER_LEN - start;
    }else{
        len = end - start;
    }
    printf("\r\n");
    const uint16_t poly = 0x8005;
    for (size_t i = start; i < len + start; i++) {
        temp = i;
        if(temp >= RX_BUFFER_LEN){
            temp -= RX_BUFFER_LEN;
        }
        printf("0x%02X ",data[temp]);
        crc ^= data[temp];
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 0x0001)
                crc = (crc >> 1) ^ poly;
            else
                crc >>= 1;
        }
    }
    printf("\r\n");
    return crc;
}

// 对 16 位整数数组计算 CRC（小端模式：低字节在前）
uint16_t crc16_modbus_words(const uint16_t *words, size_t word_count)
{
    // 准备临时字节缓冲区（每个 16 位整数占 2 字节）
    uint8_t *bytes = (uint8_t*)malloc(sizeof(uint8_t)*word_count*2);
    for (size_t i = 0; i < word_count; i++) {
        bytes[i*2]   = (uint8_t)(words[i] & 0xFF);      // 低字节
        bytes[i*2+1] = (uint8_t)((words[i] >> 8) & 0xFF); // 高字节
    }
    uint16_t crc = crc16_modbus(bytes, word_count * 2);
    free(bytes);
    return crc;
}

uint16_t protect_movement(uint16_t origin, uint16_t offset,char mode)
{
    uint16_t result = 0;
    if(mode == '+'){
        result = origin + offset;
        if(result >= RX_BUFFER_LEN){
            result -= RX_BUFFER_LEN;
        }
        if(result >= RX_BUFFER_LEN){
            result -= RX_BUFFER_LEN;
        }
    }else if(mode == '-'){
        if(origin < offset){
            result = RX_BUFFER_LEN + origin - offset;
        }else{
            result = origin - offset;
        }
        if(result >= RX_BUFFER_LEN){
            result -= RX_BUFFER_LEN;
        }
    }
    return result;
}
/* 寻找指定字符串内是否存在指定字符 */
uint16_t compare_str_on_circle(const uint8_t *data, uint16_t start, uint16_t end, const uint8_t *data1)
{ 
    int len = 0,len1 = 0,i = 0,j = 0,flag = 0;
    if(start > end){
        len = end + RX_BUFFER_LEN - start;
    }else{
        len = end - start;
    }
    len1 = strlen((const char *)data1);
    if(len < len1){
        return 1;
    }
//    printf("compare start : %d\r\n",start);
//    printf("compare end : %d\r\n",end);
//    printf("length : %d\r\n",len);
    if(len1 > 30 || len > 30){
        printf("The length of the array is too long\r\n");
        return 1;
    }
    uint8_t str_temp[len];
    if(start + len < RX_BUFFER_LEN){
        memcpy(str_temp, data + start, len);
    }else{
        uint16_t first_part_len = 0;
        uint16_t second_part_len = 0;
        first_part_len = RX_BUFFER_LEN - start;
        second_part_len = len - first_part_len;
        memcpy(str_temp, data + start, first_part_len);
        memcpy(str_temp + first_part_len, data, second_part_len);
    }
    for(int i = 0;i < len - len1 + 1;i++){
        flag = 0;
        for(j = i;j < len1 + i;j++){
            if(str_temp[j] == data1[j]){
                flag++;
            }else{
                flag = 0;
                break;
            }
        }
        if(flag == len1){
            return 0;
        }
    }
    return 1;
}

/* USER CODE END 1 */
