/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "dma.h"
#include "sdio.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
// 数据包结构
typedef struct {
    uint16_t pkg_index;   // 包序号 (0 ~ N-1)
    uint16_t data_len;    // 数据长度 (实际为 0~256)
    uint8_t  data[256];   // 数据内容
    uint32_t crc32;       // 整个包的CRC32（包括包头+数据，不包括crc自身）
} __attribute__((packed)) OTA_Package_t;

#define APP2_START_ADDR   0x08010000   // APP2 起始地址
#define APP2_SIZE         256 * 1024   // 256KB
#define FLASH_PAGE_SIZE   2048         // 取决于具体芯片，STM32F1 为 2KB

#define FRAME_FULL_LEN  500
uint8_t ota_frame_buf[FRAME_FULL_LEN];  // 整帧缓冲区
uint16_t ota_frame_idx = 0;             // 当前缓存偏移

void Flash_EraseAPP2(void)
{
    printf("Flash start\r\n");
    __disable_irq();   // 关闭全局中断
    printf("irq close\r\n");
    FLASH_EraseInitTypeDef EraseInit;
    uint32_t PageError = 0;
    uint32_t addr = APP2_START_ADDR;
    uint32_t pages = APP2_SIZE / FLASH_PAGE_SIZE;  //128

    HAL_FLASH_Unlock();
    printf("Flash unlock\r\n");
    EraseInit.TypeErase = FLASH_TYPEERASE_PAGES;
    EraseInit.PageAddress = addr;
    EraseInit.NbPages = pages;
//    EraseInit.NbPages = 1;
    if (HAL_FLASHEx_Erase(&EraseInit, &PageError) != HAL_OK)
    {
        printf("Erase error\r\n");
        Error_Handler();
    }
    printf("Erase finsh\r\n");
    HAL_FLASH_Lock();
    __enable_irq();    // 重新开启中断
}

int Flash_Write(uint32_t addr, uint8_t *data, uint32_t len, uint16_t start)
{
    __disable_irq();               // 关闭全局中断
    HAL_FLASH_Unlock();
    uint32_t i;
    uint16_t temp = 0, temp_1 = 0;
    for (i = 0; i + 1 < len; i += 2)
    {
        temp = i + start;
        temp_1 = i + 1 + start;
        if(temp >= RX_BUFFER_LEN){
            temp -= RX_BUFFER_LEN;
        }
        if(temp_1 >= RX_BUFFER_LEN){
            temp_1 -= RX_BUFFER_LEN;
        }
        uint16_t halfword = data[temp] | (data[temp_1] << 8);
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr + i, halfword) != HAL_OK)
        {
            HAL_FLASH_Lock();
            __enable_irq();                // 恢复中断
            return -1;
        }
    }

    // 处理最后一个字节（若长度为奇数）
    if (len % 2 != 0)
    {
        uint16_t halfword = data[i] | 0x00FF;  // 高位补0xFF或0x00均可，但为了安全补0xFF
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr + i, halfword) != HAL_OK)
        {
            HAL_FLASH_Lock();
            __enable_irq();                // 恢复中断
            return -1;
        }
    }

    HAL_FLASH_Lock();
    __enable_irq();                // 恢复中断
    return 0;
}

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

OTA_frame_info_t volatile OTA_frame;


void OTA_Data_Process(uint8_t *rx_buf, uint16_t start, uint16_t end);

typedef void (*pFunction)(void);

void JumpToApp2(void)
{
    uint32_t check_stack = *(volatile uint32_t *)APP2_START_ADDR;
    uint32_t check_reset = *(volatile uint32_t *)(APP2_START_ADDR + 4);
    printf("APP2 stack: 0x%08X, reset: 0x%08X\n", check_stack, check_reset);
    if ((check_stack & 0xFFFF0000) != 0x20000000) { // 简单验证栈指针应在 SRAM 范围
        printf("Invalid APP2 image!\n");
        while(1);
    }
    
    // 1. 获取新固件的复位向量和栈顶指针
    uint32_t app_stack = *(volatile uint32_t *)(APP2_START_ADDR);
    uint32_t app_reset = *(volatile uint32_t *)(APP2_START_ADDR + 4);

    // 2. 关闭所有中断（重要！）
    __disable_irq();
    // 可选：复位所有外设（HAL_DeInit 会关闭中断、复位外设）
    HAL_DeInit();

    // 3. 设置主堆栈指针
    __set_MSP(app_stack);

    // 4. 跳转
    pFunction jump = (pFunction)app_reset;
    jump();
}

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define RX2_BUFFER_LEN     512    // USART2 接收缓冲区
#define BLOCK_SIZE         256    // 单包有效数据长度
#define FRAME_FULL_LEN     260    // 单包整帧长度：2CRC+256DATA+2RES

// OTA 应答码
#define OTA_ACK            0x00U
#define OTA_NACK           0x01U

/* USER CODE END PD */

/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* USER CODE BEGIN PV */

// OTA 状态与参数
OTA_State_t ota_state = OTA_IDLE;
OTA_Header_t ota_header;
uint16_t curr_pkg = 0;
uint32_t flash_write_addr = APP2_START_ADDR;

// CRC16 算法(与Python上位机完全一致：0xFFFF初值, 0xA001多项式)
uint16_t CRC16_Calc(uint8_t *data, uint16_t len)
{
    uint16_t crc = 0xFFFF;
    uint16_t poly = 0xA001;

    for(uint16_t i = 0; i < len; i++) {
        crc ^= data[i];

        for(uint8_t j = 0; j < 8; j++) {
            if(crc & 0x0001)
                crc = (crc >> 1) ^ poly;
            else
                crc >>= 1;
        }
    }

    return crc;
}
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */


int find_start = -1;
int find_end   = -1;

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

    /* USER CODE BEGIN 1 */
    
    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */

    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_DMA_Init();
    //  MX_SDIO_SD_Init();
    MX_USART1_UART_Init();
    MX_USART2_UART_Init();
    /* USER CODE BEGIN 2 */
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE);
    HAL_UARTEx_ReceiveToIdle_DMA(&huart1, (uint8_t *)usart1_rx_buffer, RX_BUFFER_LEN);
    WIFI_Init();
    /* USER CODE END 2 */
    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    int cnt = 0;
    int wifi_connect_flag = 0;

    OTA_frame.one_data_package_flag = 0;
    OTA_frame.end_point = 0;
    OTA_frame.head_point = 0;
    ota_header.current_cnt = 0;
    ota_header.total_pkgs = 0;

    uint8_t test_str[4] = {0x00, 0x00, 0x00, 0x022};
    uint16_t crc16_test = crc16_modbus_circle(test_str, 0, 4);
    printf("\r\n test_str:0X%x\r\n", crc16_test);

    void *p[10] = {NULL};
    for(int i = 0;i < 10;i++){
        p[i] = (void *)&dma_translate_info[i];
        printf("current queue address : %p\r\n",&dma_translate_info[i]);
    }
    
    Queue_Init(&queue,p,operation);
    
    while(1) {
        /* USER CODE END WHILE */
        if(usart1_rx_flag == 1) {
            usart1_rx_flag = 0;
            HAL_UART_Transmit_DMA(wifi_control.wifi_usart, (uint8_t *)usart1_rx_buffer, usart1_rx_len);
            //            printf("usart1 recevive: %s\r\n", usart1_rx_buffer);
        }
        else if(Queue_IsEmpty(&queue) != 0) {
            dma_translate_info_t *temp1 = (dma_translate_info_t *)Queue_DeQueue(&queue);
            if(find_start == -1){
                find_start = temp1->start;
            }
            find_end = temp1->end;
            printf("current queue address : %p\r\n",temp1);
            if(temp1 == NULL){
                printf("dequeue is error\r\n");
                while(1);
            }
            if((RX_BUFFER_LEN - temp1->start) > temp1->len) {
                printf("+++\r\n");
                printf("usart2 recv:%s\r\n", &data_process.rx_buffer[temp1->start]);
            }
            else {
                printf("---\r\n");
                printf("usart2 recv:%s", &data_process.rx_buffer[temp1->start]);
                printf("%s\r\n", data_process.rx_buffer);
            }
            printf("wifi_control.current_len : %d\r\n",temp1->len);
            printf("usart2 recv hex(len=%d):\r\n", temp1->len);
            printf("start : %d:\r\nend : %d\r\n", temp1->start,temp1->end);

            for(uint16_t i = temp1->start; i < (temp1->len + temp1->start); i++) {
                uint16_t temp =  i;

                if(temp >= RX_BUFFER_LEN) {
                    temp -= RX_BUFFER_LEN;
                }

                printf("%02X ", data_process.rx_buffer[temp]);
            }

            printf("\r\n");

            if(wifi_connect_flag == 0) {
                if(compare_str_on_circle(data_process.rx_buffer, temp1->start, temp1->end, "WIFI_CONNECT_OK") == 0) {
                    wifi_connect_flag = 1;
                    printf("wifi connect successful ,OTA waiting\r\n");
                    ota_state = OTA_IDLE;  // 重置OTA状态
                }
            }
            else {
                OTA_Data_Process(data_process.rx_buffer, find_start, find_end);
            }

            if(temp1->len > (RX_BUFFER_LEN - temp1->start)) {
//                memset(data_process.rx_buffer + temp1->start, 0, RX_BUFFER_LEN - temp1->start);
//                memset(data_process.rx_buffer, 0, (temp1->len - (RX_BUFFER_LEN - temp1->start)));
            }
            else {
//                memset(data_process.rx_buffer + temp1->start, 0, temp1->len);
            }
            if(OTA_frame.one_data_package_flag == 0x03){
                OTA_frame.head_point = 0;
                OTA_frame.end_point  = 0;
                OTA_frame.one_data_package_flag = 0;
                printf(" head_point:%d\r\n end_point :%d\r\n", OTA_frame.head_point, OTA_frame.end_point);
            }
            printf(" start:%d\r\n end:%d\r\n len:%d\r\n", temp1->start, temp1->end, temp1->len);
        }

        /* USER CODE BEGIN 3 */
    }

    /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Initializes the RCC Oscillators according to the specified parameters
    * in the RCC_OscInitTypeDef structure.
    */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;

    if(HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
    */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                  | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if(HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK) {
        Error_Handler();
    }
}

/* USER CODE BEGIN 4 */

int findStringOnStr(uint8_t *rx_buf, uint16_t start, uint16_t end, uint16_t str)
{
    uint16_t i = 0, temp = 0, temp_1 = 0;
    uint8_t high_byte = (uint8_t)(str >> 8);
    uint8_t low_byte = (uint8_t)(str);

    if(end < start) {
        end += RX_BUFFER_LEN;
    }

    for(i = start; i < end; i++) {
        temp = i;
        temp_1 = i + 1;

        if(temp >= RX_BUFFER_LEN) {
            temp -= RX_BUFFER_LEN;
        }

        if(temp_1 >= RX_BUFFER_LEN) {
            temp_1 -= RX_BUFFER_LEN;
        }

        if(rx_buf[temp] == high_byte && rx_buf[temp_1] == low_byte) {
            return i;
        }
    }
    return -1;
}

void head_data_processing(uint8_t *rx_buf)
{
    if((OTA_frame.one_data_package_flag & 0x03) == 3) {
        printf("OTA_frame.one_data_package_flag : %d\r\n", OTA_frame.one_data_package_flag);
        find_start = -1;
        if(OTA_frame.end_point > OTA_frame.head_point && (OTA_frame.end_point - OTA_frame.head_point) >= 300) {
            OTA_frame.one_data_package_flag = 0x00;
            OTA_frame.end_point = 0;
            OTA_frame.head_point = 0;
        }
        else if(OTA_frame.end_point < OTA_frame.head_point && (OTA_frame.end_point + RX_BUFFER_LEN - OTA_frame.head_point) >= 300) {
            OTA_frame.one_data_package_flag = 0x00;
            OTA_frame.end_point = 0;
            OTA_frame.head_point = 0;
        }
        else {
            if(OTA_frame.end_point < OTA_frame.head_point) {
                OTA_frame.end_point += RX_BUFFER_LEN;
            }

            printf(" head_point:%d\r\n end_point :%d\r\n", OTA_frame.head_point, OTA_frame.end_point);
            uint16_t crc16 = crc16_modbus_circle(rx_buf,
                                                 protect_movement(OTA_frame.head_point, 2, '+'),
                                                 protect_movement(OTA_frame.end_point, 2, '-'));
            uint16_t crc16_w = ((uint16_t)rx_buf[protect_movement(OTA_frame.end_point, 2, '-')] << 8) |
                               ((uint16_t)rx_buf[protect_movement(OTA_frame.end_point, 1, '-')]);

            if(crc16 == crc16_w) {
                printf("crc16 successed\r\n");

            }
            else {
                printf("crc16  :0X%x\r\n  \
                            crc16_w:0X%x\r\n", crc16, crc16_w);

                for(int i = 0; i < 16; i++) {
                    printf("%d raw : ", i);

                    for(int j = 0; j < 32; j++) {
                        printf("%2x ", rx_buf[i * 10 + j]);
                    }

                    printf("\r\n");
                }
            }

            if(rx_buf[protect_movement(OTA_frame.head_point, 2, '+')] == 0x00 &&
                    rx_buf[protect_movement(OTA_frame.head_point, 3, '+')] == 0x00) {
                printf("identify data header\r\n");
                ota_header.total_pkgs =
                    (((uint16_t)rx_buf[protect_movement(OTA_frame.head_point, 4, '+')] << 8) |
                    (uint16_t)rx_buf[protect_movement(OTA_frame.head_point, 5, '+')]);
                ota_header.current_cnt = 0;
                ota_header.current_cnt++;
                printf("package size : %d\r\n", ota_header.total_pkgs);
                uint8_t ack_str[] = {0xAA, 0x55,    //包头
                                     0x00, 0x00,    //包错误码
                                     0x00, 0x00,    //包序列
                                     0x00, 0x00,    //CRC16校验码
                                     0xBB, 0x55
                                    };    //包尾
                uint16_t crc16_ack = crc16_modbus_circle(ack_str, 2, 6);
                ack_str[6] = (uint8_t)(crc16_ack >> 8);
                ack_str[7] = (uint8_t)(crc16_ack);
                HAL_UART_Transmit_DMA(wifi_control.wifi_usart, ack_str, 10);
                ota_state = OTA_RECV_DATA;
                printf("\r\n");
                for(int i = 0; i < 10; i++) {
                    printf("  %2x", ack_str[i]);
                }
                printf("\r\n");
            }

        }
    }
}

void package_data_processing(uint8_t *rx_buf)
{
    uint16_t cnt_iden = ota_header.current_cnt;
    if((OTA_frame.one_data_package_flag & 0x03) == 3) {
        printf("OTA_frame.one_data_package_flag : %d\r\n", OTA_frame.one_data_package_flag);
        find_start = -1;
        if(OTA_frame.end_point > OTA_frame.head_point && (OTA_frame.end_point - OTA_frame.head_point) >= 300) {
            OTA_frame.one_data_package_flag = 0x00;
            OTA_frame.end_point = 0;
            OTA_frame.head_point = 0;
        }
        else if(OTA_frame.end_point < OTA_frame.head_point && (OTA_frame.end_point + RX_BUFFER_LEN - OTA_frame.head_point) >= 300) {
            OTA_frame.one_data_package_flag = 0x00;
            OTA_frame.end_point = 0;
            OTA_frame.head_point = 0;
        }
        else {
            if(OTA_frame.end_point < OTA_frame.head_point) {
                OTA_frame.end_point += RX_BUFFER_LEN;
            }

            printf(" head_point:%d\r\n end_point :%d\r\n", OTA_frame.head_point, OTA_frame.end_point);
            uint16_t crc16 = crc16_modbus_circle(rx_buf,
                                                 protect_movement(OTA_frame.head_point, 2, '+'),
                                                 protect_movement(OTA_frame.end_point, 2, '-'));
            uint16_t crc16_w = ((uint16_t)rx_buf[protect_movement(OTA_frame.end_point, 2, '-')] << 8) |
                               ((uint16_t)rx_buf[protect_movement(OTA_frame.end_point, 1, '-')]);

            if(crc16 == crc16_w) {
                printf("crc16 successed\r\n");
                uint32_t write_addr = APP2_START_ADDR + (ota_header.current_cnt - 1) * 256;  // 每个包数据长度 256 字节
                if(Flash_Write(write_addr, rx_buf, 256, 
                               protect_movement(OTA_frame.head_point, 6, '+')) == -1){
                    printf("flash write failed\r\n");
                }
                printf("\r\n");
                printf("0x%02X", rx_buf[protect_movement(OTA_frame.head_point, 9, '+')]);
                printf("%02X", rx_buf[protect_movement(OTA_frame.head_point, 8, '+')]);
                printf("%02X", rx_buf[protect_movement(OTA_frame.head_point, 7, '+')]);
                printf("%02X\r\n", rx_buf[protect_movement(OTA_frame.head_point, 6, '+')]);
                printf("0x%02X", rx_buf[protect_movement(OTA_frame.head_point, 13, '+')]);
                printf("%02X", rx_buf[protect_movement(OTA_frame.head_point, 12, '+')]);
                printf("%02X", rx_buf[protect_movement(OTA_frame.head_point, 11, '+')]);
                printf("%02X", rx_buf[protect_movement(OTA_frame.head_point, 10, '+')]);
                printf("\r\n");
            }
            else {
                printf("crc16  :0X%x\r\n  \
                            crc16_w:0X%x\r\n", crc16, crc16_w);

                for(int i = 0; i < 16; i++) {
                    printf("%d raw : ", i);
                    for(int j = 0; j < 32; j++) {
                        printf("%02X ", rx_buf[i * 32 + j]);
                    }

                    printf("\r\n");
                }
            }

            if(rx_buf[protect_movement(OTA_frame.head_point, 2, '+')] == ((uint8_t )(cnt_iden >> 8)) &&
               rx_buf[protect_movement(OTA_frame.head_point, 3, '+')] == ((uint8_t)cnt_iden) && 
               rx_buf[protect_movement(OTA_frame.head_point, 4, '+')] == 0x00 && 
               rx_buf[protect_movement(OTA_frame.head_point, 5, '+')] == 0xFF  
              ) {
                printf("Identification of data sequence identifiers \r\n");
                if(ota_header.current_cnt == ota_header.total_pkgs){
                    printf("wifi recevive packages complete\r\n");
                    JumpToApp2();
                }else{
                    printf("ota_header.current_cnt:%d\r\nota_header.total_pkgs:%d\r\n", ota_header.current_cnt, ota_header.total_pkgs);
                }
                ota_header.current_cnt++;
                uint8_t ack_str[] = {0xAA, 0x55,    //包头
                                     0x00, 0x00,    //包错误码
                                     (uint8_t )(cnt_iden >> 8), (uint8_t)cnt_iden,    //包序列
                                     0x00, 0x00,    //CRC16校验码
                                     0xBB, 0x55
                                    };    //包尾
                uint16_t crc16_ack = crc16_modbus_circle(ack_str, 2, 6);
                ack_str[6] = (uint8_t)(crc16_ack >> 8);
                ack_str[7] = (uint8_t)(crc16_ack);
                HAL_UART_Transmit_DMA(wifi_control.wifi_usart, ack_str, 10);
                ota_state = OTA_RECV_DATA;
                printf("\r\n");
                for(int i = 0; i < 10; i++) {
                    printf("  0x%02X", ack_str[i]);
                }
                printf("\r\n");
                
            }else{
                printf("%02X compare %02X\r\n",rx_buf[protect_movement(OTA_frame.head_point, 2, '+')], (uint8_t )(cnt_iden >> 8));
                printf("%02X compare %02X\r\n",rx_buf[protect_movement(OTA_frame.head_point, 3, '+')], (uint8_t)cnt_iden);
                printf("%02X compare %02X\r\n",rx_buf[protect_movement(OTA_frame.head_point, 4, '+')], 0x00);
                printf("%02X compare %02X\r\n",rx_buf[protect_movement(OTA_frame.head_point, 5, '+')], 0xFF);
            }
        }
    }
}

// 处理OTA数据主逻辑
void OTA_Data_Process(uint8_t *rx_buf, uint16_t start, uint16_t end)
{
    uint16_t i = 0;

    // ========== 修复点1：直接进入数据接收状态，取消头部解析 ==========
    // 初始化参数（只在OTA启动时执行一次）
    if(ota_state == OTA_IDLE) {
        Flash_EraseAPP2();
        flash_write_addr = APP2_START_ADDR;
        curr_pkg = 0;
        ota_state = OTA_RECV_HEADER;
    }

    if((OTA_frame.one_data_package_flag & 0x01) == 0) {
        OTA_frame.head_point = findStringOnStr(rx_buf, start, end, 0xAA55);
        if(OTA_frame.head_point < 0){
            return;
        }
        OTA_frame.one_data_package_flag |= 0x01;
        printf("OTA_frame.one_data_package_flag : %d\r\n", OTA_frame.one_data_package_flag);
        printf(" modrify before\r\n head_point:%d\r\n", OTA_frame.head_point);
    }

    if((OTA_frame.one_data_package_flag & 0x02) == 0) {
        OTA_frame.end_point = findStringOnStr(rx_buf, start, end, 0xBB55);
        if(OTA_frame.end_point < 0){
            return;
        }
        OTA_frame.one_data_package_flag |= 0x02;
        printf("OTA_frame.one_data_package_flag : %d\r\n", OTA_frame.one_data_package_flag);
        printf(" modrify before\r\n end_point :%d\r\n",  OTA_frame.end_point);
    }

    if(ota_state == OTA_RECV_HEADER) {
        head_data_processing(rx_buf);
    }
    else if(ota_state == OTA_RECV_DATA) {
        package_data_processing(rx_buf);
    }

clear_frame_info:
    OTA_frame.head_point = 0;
    OTA_frame.end_point  = 0;
    OTA_frame.one_data_package_flag = 0x00;

}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while(1) {
    }

    /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
