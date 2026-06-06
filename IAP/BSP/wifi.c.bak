#include "wifi.h"

wifi_control_t wifi_control;

data_process_t data_process;

dma_translate_info_t dma_translate_info[10];

void WIFI_Init(void)
{
    wifi_control.rx_flag = 0;
    wifi_control.wifi_usart = &huart2;
    wifi_control.current_len = 0;
    
    data_process.current_len = 0;
    data_process.start_point = 0;
    data_process.end_point = 0;
    
    __HAL_UART_ENABLE_IT(&huart2, UART_IT_IDLE);
    HAL_UARTEx_ReceiveToIdle_DMA(&huart2, (uint8_t *)wifi_control.rx_buffer, RX_BUFFER_LEN);
}

void operation(void *pUser, void *pData)
{
    Queue_t *q = (Queue_t *)pUser;
    dma_translate_info_t *q1 = q->pData[q->rear];
    dma_translate_info_t *p = (dma_translate_info_t *)pData;
    q1->start = p->start;
    q1->end = p->end;
    q1->len = p->len;
}
