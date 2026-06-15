#include "wifi.h"

wifi_control_t wifi_control;

dma_translate_info_t dma_translate_info[10];

OTA_frame_info_t volatile OTA_frame;

OTA_State_t ota_state = OTA_IDLE;
OTA_Header_t ota_header;
uint32_t select_app = 0;

my_Queue_t queue;

uint16_t volatile dma_read_index = 0;
uint16_t volatile current_write_index = 0;
uint16_t volatile last_end_point = 0;

int find_start = -1;
int find_end   = -1;

int wifi_connect_flag = 0;

char usart1_rx_buffer[200];
int usart1_rx_flag = 0;
int usart1_rx_len = 0;

void WIFI_Init(void)
{
    wifi_control.rx_flag = 0;
    wifi_control.wifi_usart = &huart2;
    wifi_control.current_len = 0;

    OTA_frame.one_data_package_flag = 0;
    OTA_frame.end_point = 0;
    OTA_frame.head_point = 0;
    ota_header.current_cnt = 0;
    ota_header.total_pkgs = 0;
    void *p[10] = {NULL};
    for(int i = 0;i < 10;i++){
        p[i] = (void *)&dma_translate_info[i];
        printf("current queue address : %p\r\n",&dma_translate_info[i]);
    }
    Queue_Init(&queue,p,operation);
    
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE);
    HAL_UARTEx_ReceiveToIdle_DMA(&huart1, (uint8_t *)usart1_rx_buffer, RX_BUFFER_LEN);
    __HAL_UART_ENABLE_IT(&huart2, UART_IT_IDLE);
    HAL_UARTEx_ReceiveToIdle_DMA(&huart2, (uint8_t *)wifi_control.rx_buffer, RX_BUFFER_LEN);
}

void operation(void *pUser, void *pData)
{
    my_Queue_t *q = (my_Queue_t *)pUser;
    dma_translate_info_t *q1 = q->pData[q->rear];
    dma_translate_info_t *p = (dma_translate_info_t *)pData;
    q1->start = p->start;
    q1->end = p->end;
    q1->len = p->len;
}

void Flash_Erase(void)
{
    printf("Flash start\r\n");
    __disable_irq();   // 关闭全局中断
    printf("irq close\r\n");
    FLASH_EraseInitTypeDef EraseInit;
    uint32_t PageError = 0;
    uint32_t addr = APP1_START_ADDR;
    uint32_t pages = FLASH_SIZE / FLASH_PAGE_SIZE;  //128

    HAL_FLASH_Unlock();
    printf("Flash unlock\r\n");
    EraseInit.TypeErase = FLASH_TYPEERASE_PAGES;
    EraseInit.PageAddress = addr;
    EraseInit.NbPages = pages;

    //    EraseInit.NbPages = 1;
    if(HAL_FLASHEx_Erase(&EraseInit, &PageError) != HAL_OK) {
        printf("Erase error\r\n");
        Error_Handler();
    }

    printf("Erase finsh\r\n");
    HAL_FLASH_Lock();
    __enable_irq();    // 重新开启中断
}

void Flash_Erase_IAP_Flag(void)
{
    printf("Flash start\r\n");
    __disable_irq();   // 关闭全局中断
    printf("irq close\r\n");
    FLASH_EraseInitTypeDef EraseInit;
    uint32_t PageError = 0;
    uint32_t addr = OTA_FLASH_INFO_ADDR;
    uint32_t pages = FLASH_PAGE_SIZE / FLASH_PAGE_SIZE;  //128

    HAL_FLASH_Unlock();
    printf("Flash unlock\r\n");
    EraseInit.TypeErase = FLASH_TYPEERASE_PAGES;
    EraseInit.PageAddress = addr;
    EraseInit.NbPages = pages;

    //    EraseInit.NbPages = 1;
    if(HAL_FLASHEx_Erase(&EraseInit, &PageError) != HAL_OK) {
        printf("Erase error\r\n");
        Error_Handler();
    }

    printf("Erase finsh\r\n");
    HAL_FLASH_Lock();
    __enable_irq();    // 重新开启中断
}

void Flash_Erase_App(int app_number)
{
    uint32_t app_addr = 0;
    uint32_t app_szie = 0;
    if(app_number == 1){
        app_addr = APP1_START_ADDR;
        app_szie = APP1_SIZE;
    }else if(app_number == 2){
        app_addr = APP2_START_ADDR;
        app_szie = APP2_SIZE;
    }
    printf("app_addr :0x%08X \r\n app_szie : 0x%08X \r\n", app_addr, app_szie);
    printf("Flash start\r\n");
    __disable_irq();   // 关闭全局中断
    printf("irq close\r\n");
    FLASH_EraseInitTypeDef EraseInit;
    uint32_t PageError = 0;
    uint32_t addr = app_addr;
    uint32_t pages = app_szie / FLASH_PAGE_SIZE;  //128

    HAL_FLASH_Unlock();
    printf("Flash unlock\r\n");
    EraseInit.TypeErase = FLASH_TYPEERASE_PAGES;
    EraseInit.PageAddress = addr;
    EraseInit.NbPages = pages;

    //    EraseInit.NbPages = 1;
    if(HAL_FLASHEx_Erase(&EraseInit, &PageError) != HAL_OK) {
        printf("Erase error\r\n");
        Error_Handler();
    }

    printf("Erase finsh\r\n");
    HAL_FLASH_Lock();
    __enable_irq();    // 重新开启中断
}

int Flash_Write_byte(uint32_t addr, uint8_t data)
{
    __disable_irq();               // 关闭全局中断
    HAL_FLASH_Unlock();
    // 处理最后一个字节（若长度为奇数）
    uint16_t halfword = data;  // 高位补0xFF或0x00均可，但为了安全补0xFF
    if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr, halfword) != HAL_OK) {
        HAL_FLASH_Lock();
        __enable_irq();                // 恢复中断
        return -1;
    }
    HAL_FLASH_Lock();
    __enable_irq();                // 恢复中断
    return 0;
}


int Flash_Write(uint32_t addr, uint8_t *data, uint32_t len, uint16_t start)
{
    __disable_irq();               // 关闭全局中断
    HAL_FLASH_Unlock();
    uint32_t i = 0;
    uint16_t temp = 0, temp_1 = 0;

    for(i = 0; i + 1 < len; i += 2) {
        temp = i + start;
        temp_1 = i + 1 + start;

        if(temp >= RX_BUFFER_LEN) {
            temp -= RX_BUFFER_LEN;
        }

        if(temp_1 >= RX_BUFFER_LEN) {
            temp_1 -= RX_BUFFER_LEN;
        }

        uint16_t halfword = data[temp] | (data[temp_1] << 8);

        if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr + i, halfword) != HAL_OK) {
            HAL_FLASH_Lock();
            __enable_irq();                // 恢复中断
            return -1;
        }
    }

    // 处理最后一个字节（若长度为奇数）
    if(len % 2 != 0) {
        uint16_t halfword = data[i] | 0x00FF;  // 高位补0xFF或0x00均可，但为了安全补0xFF

        if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr + i, halfword) != HAL_OK) {
            HAL_FLASH_Lock();
            __enable_irq();                // 恢复中断
            return -1;
        }
    }

    HAL_FLASH_Lock();
    __enable_irq();                // 恢复中断
    return 0;
}

typedef void (*pFunction)(void);

void JumpToAppAddr(int aera_number)
{
    uint32_t check_stack = 0;
    uint32_t check_reset = 0;
    
    volatile uint32_t *select_stack;
    volatile uint32_t *select_reset;
    
    if(aera_number == 2){
        select_stack = (volatile uint32_t *)APP2_START_ADDR;
        select_reset = (volatile uint32_t *)(APP2_START_ADDR + 4);
    }else if(aera_number == 1){
        select_stack = (volatile uint32_t *)APP1_START_ADDR;
        select_reset = (volatile uint32_t *)(APP1_START_ADDR + 4);
    }else if(aera_number == 0){
        select_stack = (volatile uint32_t *)APP1_START_ADDR;
        select_reset = (volatile uint32_t *)(APP1_START_ADDR + 4);
    }
    
    check_stack = *select_stack;
    check_reset = *select_reset;
    
    printf("APP stack: 0x%08X, reset: 0x%08X\n", check_stack, check_reset);

    if((check_stack & 0xFFFF0000) != 0x20000000) {  // 简单验证栈指针应在 SRAM 范围
        printf("Invalid APP2 image!\n");
        while(1);
    }

    uint32_t app_stack = *(volatile uint32_t *)(select_stack);
    uint32_t app_reset = *(volatile uint32_t *)(select_reset);



    SysTick->CTRL = 0;                     // 禁止 SysTick
    SysTick->VAL  = 0;                     // 清空当前计数值
    SysTick->LOAD = 0;                     // 清空重装载值
    SCB->ICSR = SCB_ICSR_PENDSTCLR_Msk;    // 清除 SysTick 挂起位
    __disable_irq();
    for (int i = 0; i < 8; i++) {          // 根据具体 MCU 中断数调整
        NVIC->ICPR[i] = 0xFFFFFFFF;
    }
    HAL_DeInit();

    // 3. 设置主堆栈指针
    __set_MSP(app_stack);

    // 4. 跳转
    pFunction jump = (pFunction)app_reset;
    jump();
}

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
                
                uint32_t write_addr = 0;
                if(select_app == 0){
                    write_addr = APP1_START_ADDR + (ota_header.current_cnt - 1) * 256;  // 每个包数据长度 256 字节
                }else if(select_app == 1){
                    write_addr = APP2_START_ADDR + (ota_header.current_cnt - 1) * 256;  // 每个包数据长度 256 字节
                }else if(select_app == 2){
                    write_addr = APP1_START_ADDR + (ota_header.current_cnt - 1) * 256;  // 每个包数据长度 256 字节
                }

                if(Flash_Write(write_addr, rx_buf, 256,
                               protect_movement(OTA_frame.head_point, 6, '+')) == -1) {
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
                find_start = OTA_frame.end_point;
                if(Queue_IsEmpty(&queue) == 0){
                    find_start = -1;
                    dma_translate_info_t temp;
                    temp.start = OTA_frame.end_point + 2;
                    temp.end   = wifi_control.current_len + last_end_point;
                    temp.len = temp.end - temp.start;
                    if(temp.start >= RX_BUFFER_LEN){
                        temp.start -= RX_BUFFER_LEN;
                    }
                    if(temp.end >= RX_BUFFER_LEN){
                        temp.end -= RX_BUFFER_LEN;
                    }
                    if(temp.len < 0){
                        temp.len += RX_BUFFER_LEN;
                    }
                    printf("crc enqueue\r\n");
                    Queue_EnQueue(&queue,&temp);
                }
                OTA_frame.one_data_package_flag = 0x01;
                OTA_frame.end_point = 0;
                printf("OTA_frame.one_data_package_flag : %d\r\n", OTA_frame.one_data_package_flag);
                for(int i = 0; i < 16; i++) {
                    printf("%d raw : ", i);

                    for(int j = 0; j < 32; j++) {
                        printf("%02X ", rx_buf[i * 32 + j]);
                    }
                    
                    printf("\r\n");
                }
                return;
            }

            if(rx_buf[protect_movement(OTA_frame.head_point, 2, '+')] == ((uint8_t)(cnt_iden >> 8)) &&
                    rx_buf[protect_movement(OTA_frame.head_point, 3, '+')] == ((uint8_t)cnt_iden) &&
                    rx_buf[protect_movement(OTA_frame.head_point, 4, '+')] == 0x00 &&
                    rx_buf[protect_movement(OTA_frame.head_point, 5, '+')] == 0xFF
              ) {
                printf("Identification of data sequence identifiers \r\n");
                  
                uint8_t ack_str[] = {0xAA, 0x55,    //包头
                                     0x00, 0x00,    //包错误码
                                     (uint8_t)(cnt_iden >> 8), (uint8_t)cnt_iden,     //包序列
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
                if(ota_header.current_cnt == ota_header.total_pkgs) {
                    uint8_t temp = 0;
                    if(select_app == 0){
                        temp = 1;
                    }else if(select_app == 1){
                        temp = 2;
                    }else if(select_app == 2){
                        temp = 1;
                    }
                    Flash_Erase_IAP_Flag();
                    if(Flash_Write_byte(CURRENT_APP_INFO, temp) == -1) {
                        printf("ota app info flash write failed\r\n");
                        return;
                    }
                    printf("temp : 0x%02x\r\n",temp);
                    printf("wifi recevive packages complete\r\n");
                    NVIC_SystemReset();
//                    JumpToAppAddr(select_app);
                }
                else {
                    printf("ota_header.current_cnt:%d\r\nota_header.total_pkgs:%d\r\n", ota_header.current_cnt, ota_header.total_pkgs);
                }
                ota_header.current_cnt++;
            }
            else {
                printf("%02X compare %02X\r\n", rx_buf[protect_movement(OTA_frame.head_point, 2, '+')], (uint8_t)(cnt_iden >> 8));
                printf("%02X compare %02X\r\n", rx_buf[protect_movement(OTA_frame.head_point, 3, '+')], (uint8_t)cnt_iden);
                printf("%02X compare %02X\r\n", rx_buf[protect_movement(OTA_frame.head_point, 4, '+')], 0x00);
                printf("%02X compare %02X\r\n", rx_buf[protect_movement(OTA_frame.head_point, 5, '+')], 0xFF);
            }
        }
    }
}

// 处理OTA数据主逻辑
void OTA_Data_Process(uint8_t *rx_buf, uint16_t start, uint16_t end)
{
    uint16_t i = 0;
    printf("select_app : %d", select_app);
    if(ota_state == OTA_IDLE) {
        if(select_app == 0){
            Flash_Erase_App(1);
        }else if(select_app == 1){
            Flash_Erase_App(2);
        }else if(select_app == 2){
            Flash_Erase_App(1);
        }
        
        ota_state = OTA_RECV_HEADER;
    }
    printf("OTA_frame.one_data_package_flag : %d\r\n", OTA_frame.one_data_package_flag);
    if((OTA_frame.one_data_package_flag & 0x01) == 0) {
        OTA_frame.head_point = findStringOnStr(rx_buf, start, end, 0xAA55);

        if(OTA_frame.head_point < 0) {
            printf("not find AA55\r\n");
            return;
        }

        OTA_frame.one_data_package_flag |= 0x01;
        printf("OTA_frame.one_data_package_flag : %d\r\n", OTA_frame.one_data_package_flag);
        printf(" modrify before\r\n head_point:%d\r\n", OTA_frame.head_point);
    }

    if((OTA_frame.one_data_package_flag & 0x02) == 0) {
        OTA_frame.end_point = findStringOnStr(rx_buf, start, end, 0xBB55);

        if(OTA_frame.end_point < 0) {
            printf("not find BB55\r\n");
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

//clear_frame_info:
//    OTA_frame.head_point = 0;
//    OTA_frame.end_point  = 0;
//    OTA_frame.one_data_package_flag = 0x00;
}

// 原始的按字节 CRC16 Modbus 函数
uint16_t crc16_modbus(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFF, temp = 0;
    const uint16_t poly = 0x8005;

    for(size_t i = 0; i < len; i++) {
        crc ^= data[i];

        for(int bit = 0; bit < 8; bit++) {
            if(crc & 0x0001)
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
    printf(" head_point:%d\r\n end_point :%d\r\n", start, end);
    uint16_t crc = 0xFFFF, temp = 0, len = 0;

    if(end < start) {
        len = end + RX_BUFFER_LEN - start;
    }
    else {
        len = end - start;
    }

    printf("\r\n");
    const uint16_t poly = 0x8005;

    for(size_t i = start; i < len + start; i++) {
        temp = i;

        if(temp >= RX_BUFFER_LEN) {
            temp -= RX_BUFFER_LEN;
        }

        printf("0x%02X ", data[temp]);
        crc ^= data[temp];

        for(int bit = 0; bit < 8; bit++) {
            if(crc & 0x0001)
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
    uint8_t *bytes = (uint8_t*)malloc(sizeof(uint8_t) * word_count * 2);

    for(size_t i = 0; i < word_count; i++) {
        bytes[i * 2]   = (uint8_t)(words[i] & 0xFF);    // 低字节
        bytes[i * 2 + 1] = (uint8_t)((words[i] >> 8) & 0xFF); // 高字节
    }

    uint16_t crc = crc16_modbus(bytes, word_count * 2);
    free(bytes);
    return crc;
}

uint16_t protect_movement(uint16_t origin, uint16_t offset, char mode)
{
    uint16_t result = 0;

    if(mode == '+') {
        result = origin + offset;

        if(result >= RX_BUFFER_LEN) {
            result -= RX_BUFFER_LEN;
        }

        if(result >= RX_BUFFER_LEN) {
            result -= RX_BUFFER_LEN;
        }
    }
    else if(mode == '-') {
        if(origin < offset) {
            result = RX_BUFFER_LEN + origin - offset;
        }
        else {
            result = origin - offset;
        }

        if(result >= RX_BUFFER_LEN) {
            result -= RX_BUFFER_LEN;
        }
    }

    return result;
}
/* 寻找指定字符串内是否存在指定字符 */
uint16_t compare_str_on_circle(const uint8_t *data, uint16_t start, uint16_t end, const uint8_t *data1)
{
    int len = 0, len1 = 0, i = 0, j = 0, flag = 0;

    if(start > end) {
        len = end + RX_BUFFER_LEN - start;
    }
    else {
        len = end - start;
    }

    len1 = strlen((const char *)data1);

    if(len < len1) {
        return 1;
    }

    //    printf("compare start : %d\r\n",start);
    //    printf("compare end : %d\r\n",end);
    //    printf("length : %d\r\n",len);
    if(len1 > 30 || len > 30) {
        printf("The length of the array is too long\r\n");
        return 1;
    }

    uint8_t str_temp[len];

    if(start + len < RX_BUFFER_LEN) {
        memcpy(str_temp, data + start, len);
    }
    else {
        uint16_t first_part_len = 0;
        uint16_t second_part_len = 0;
        first_part_len = RX_BUFFER_LEN - start;
        second_part_len = len - first_part_len;
        memcpy(str_temp, data + start, first_part_len);
        memcpy(str_temp + first_part_len, data, second_part_len);
    }

    for(int i = 0; i < len - len1 + 1; i++) {
        flag = 0;

        for(j = i; j < len1 + i; j++) {
            if(str_temp[j] == data1[j]) {
                flag++;
            }
            else {
                flag = 0;
                break;
            }
        }

        if(flag == len1) {
            return 0;
        }
    }

    return 1;
}

void OTA_Recevive_Data_process(void)
{
    dma_translate_info_t *temp1 = (dma_translate_info_t *)Queue_DeQueue(&queue);

    if(find_start == -1) {
        find_start = temp1->start;
    }

    find_end = temp1->end;
    printf("current queue address : %p\r\n", temp1);

    if(temp1 == NULL) {
        printf("dequeue is error\r\n");

        while(1);
    }

    if((RX_BUFFER_LEN - temp1->start) > temp1->len) {
        printf("+++\r\n");
        printf("usart2 recv:%s\r\n", &wifi_control.rx_buffer[temp1->start]);
    }
    else {
        printf("---\r\n");
        printf("usart2 recv:%s", &wifi_control.rx_buffer[temp1->start]);
        printf("%s\r\n", wifi_control.rx_buffer);
    }

    printf("wifi_control.current_len : %d\r\n", temp1->len);
    printf("usart2 recv hex(len=%d):\r\n", temp1->len);
//    printf("start : %d:\r\nend : %d\r\n", temp1->start, temp1->end);

    for(uint16_t i = temp1->start; i < (temp1->len + temp1->start); i++) {
        uint16_t temp =  i;

        if(temp >= RX_BUFFER_LEN) {
            temp -= RX_BUFFER_LEN;
        }

        printf("%02X ", wifi_control.rx_buffer[temp]);
    }

    printf("\r\n");

    if(wifi_connect_flag == 0) {
        if(compare_str_on_circle(wifi_control.rx_buffer, temp1->start, temp1->end, "WIFI_CONNECT_OK") == 0) {
            wifi_connect_flag = 1;
            printf("wifi connect successful ,OTA waiting\r\n");
            ota_state = OTA_IDLE;  // 重置OTA状态
        }
    }
    else {
        OTA_Data_Process(wifi_control.rx_buffer, find_start, find_end);
    }

    if(OTA_frame.one_data_package_flag == 0x03) {
        OTA_frame.head_point = 0;
        OTA_frame.end_point  = 0;
        OTA_frame.one_data_package_flag = 0;
//        printf(" head_point:%d\r\n end_point :%d\r\n", OTA_frame.head_point, OTA_frame.end_point);
//        printf("check Package is Truth\r\n
    }

    printf(" start:%d\r\n end:%d\r\n len:%d\r\n", temp1->start, temp1->end, temp1->len);
}

void updataReceviveData(void)
{
    dma_read_index = current_write_index;
    // 计算本次接收到的新数据长度（从上次读指针到当前写指针之间的长度）
    current_write_index = RX_BUFFER_LEN - __HAL_DMA_GET_COUNTER(&hdma_usart2_rx);
    
    wifi_control.current_len = (current_write_index >= dma_read_index) ?
                   (current_write_index - dma_read_index) :
                   (RX_BUFFER_LEN - dma_read_index + current_write_index);
    
    if (wifi_control.current_len > 0) {
        last_end_point = dma_read_index;
        dma_translate_info_t temp;
        temp.start = last_end_point;
        temp.end   = wifi_control.current_len + last_end_point;
        temp.len = wifi_control.current_len;
        if(temp.end >= RX_BUFFER_LEN){
            temp.end -= RX_BUFFER_LEN;
        }
        Queue_EnQueue(&queue,&temp);
    }
}

int check_app_number(void)
{
    uint32_t ota_app_info = *(uint32_t volatile *)CURRENT_APP_INFO;
    printf("ota_app_info : 0x%08x\r\n",ota_app_info);
    if((ota_app_info & 0x3) == 0){
        printf("not app1 and app2\r\n");
        select_app = 0;
        return -1;
    }else if((ota_app_info & 0x1) == 1){
        select_app = 1;
        printf("app1\r\n");
        return 0;
    }else if((ota_app_info & 0x2) == 2){
        select_app = 2;
        printf("app2\r\n");
        return 0;
    }else if((ota_app_info & 0x3) == 3){
        printf("please check code\r\n");
        select_app = 0;
        return -1;
    }
}