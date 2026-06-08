#ifndef __WIFI_H__
#define __WIFI_H__

#include "usart.h"

#include "queue.h"
#include <stdlib.h>
#include <string.h>

#define TX_BUFFER_LEN   400
#define RX_BUFFER_LEN   512

#define FLASH_PAGE_SIZE         2048         // 取决于具体芯片，STM32F1 为 2KB

//OTA扇区地址设置
#define FLASH_SIZE              448 * 1024

#define APP1_START_ADDR         0x08010000   // APP2 起始地址
#define APP2_SIZE               192 * 1024   // 192KB

//OTA扇区地址设置
#define APP2_START_ADDR         0x08040000   // APP2 起始地址
#define APP1_SIZE               192 * 1024   // 192KB


#define OTA_FLASH_INFO_ADDR     0x08070000
#define CURRENT_APP_INFO        0x08070000

typedef struct{
    uint8_t tx_buffer[TX_BUFFER_LEN];
    uint8_t rx_buffer[RX_BUFFER_LEN];
    int rx_flag;
    int current_len;
    UART_HandleTypeDef *wifi_usart;
} wifi_control_t;

typedef struct{
    int start;
    int end;
    int len;
}dma_translate_info_t;

typedef enum {
    OTA_IDLE,
    OTA_WAIT_START,    // 等待主机发送启动信息（总大小、总包数等）
    OTA_RECV_HEADER,     // 接收数据包
    OTA_RECV_DATA,
    OTA_COMPLETE,      // 全部完成
    OTA_ERROR
} OTA_State_t;

typedef struct {
    uint16_t total_pkgs;   // 总包数.
    uint16_t current_cnt;
} OTA_Header_t;

typedef struct {
    uint8_t one_data_package_flag;
    int head_point;
    int end_point;
} OTA_frame_info_t;

extern wifi_control_t wifi_control;
extern dma_translate_info_t dma_translate_info[10];
extern OTA_frame_info_t volatile OTA_frame;
extern OTA_State_t ota_state;
extern OTA_Header_t ota_header;
extern uint32_t select_app;
extern int find_start;
extern int find_end;
extern int wifi_connect_flag;

extern uint16_t volatile dma_read_index;
extern uint16_t volatile current_write_index;
extern uint16_t volatile last_end_point;

extern char usart1_rx_buffer[200];
extern int usart1_rx_flag;
extern int usart1_rx_len;


extern Queue_t queue;

void WIFI_Init(void);
void operation(void *pUser, void *pData);
void Flash_Erase(void);
void Flash_Erase_App(int app_number);
void Flash_Erase_IAP_Flag(void);
int Flash_Write(uint32_t addr, uint8_t *data, uint32_t len, uint16_t start);
int Flash_Write_byte(uint32_t addr, uint8_t data);
void JumpToAppAddr(int aera_number);

void OTA_Data_Process(uint8_t *rx_buf, uint16_t start, uint16_t end);
void package_data_processing(uint8_t *rx_buf);
void head_data_processing(uint8_t *rx_buf);
int findStringOnStr(uint8_t *rx_buf, uint16_t start, uint16_t end, uint16_t str);

uint16_t compare_str_on_circle(const uint8_t *data, uint16_t start, uint16_t end, const uint8_t *data1);
uint16_t protect_movement(uint16_t origin, uint16_t offset,char mode);
uint16_t crc16_modbus_words(const uint16_t *words, size_t word_count);
uint16_t crc16_modbus_circle(const uint8_t *data, uint16_t start, uint16_t end);
uint16_t crc16_modbus(const uint8_t *data, size_t len);

void OTA_Recevive_Data_process(void);
void updataReceviveData(void);
int check_app_number(void);

#endif