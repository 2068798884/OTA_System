#ifndef __WIFI_H__
#define __WIFI_H__

#include "usart.h"


#define TX_BUFFER_LEN   400
#define RX_BUFFER_LEN   512

typedef struct{
    char tx_buffer[TX_BUFFER_LEN];
    char rx_buffer[RX_BUFFER_LEN];
    int rx_flag;
    int current_len;
    UART_HandleTypeDef *wifi_usart;
} wifi_control_t;

typedef struct{
    char rx_buffer[RX_BUFFER_LEN];
    int start_point;
    int end_point;
    int current_len;
} data_process_t;

typedef struct{
    int start;
    int end;
    int len;
}dma_translate_info_t;

extern wifi_control_t wifi_control;
extern data_process_t data_process;
extern dma_translate_info_t dma_translate_info[10];

void WIFI_Init(void);
void operation(void *pUser, void *pData);

#endif