#include "task_start.h"

//#include "FreeRTOS.h"
//#include "task.h"
//#include "fsmc.h"
//#include "LED.h"

//#include "usart.h"
//#include "wifi.h"

///**************** 任务句柄 ****************/
//TaskHandle_t xLedTaskHandle = NULL;
//TaskHandle_t xLcdTaskHandle = NULL;
//TaskHandle_t xOtaTaskHandle = NULL;

///**************** 任务栈大小、优先级宏定义 ****************/
//#define LED_TASK_STACK_SIZE    256
//#define LCD_TASK_STACK_SIZE    256
//#define OTA_TASK_STACK_SIZE    2048

//#define LED_TASK_PRIORITY      3   
//#define LCD_TASK_PRIORITY      2   
//#define OTA_TASK_PRIORITY      1   



///**
// * @brief LED闪烁任务
// * @param pvParameters 任务传入参数，这里未使用
// */
//void vLedToggleTask(void *pvParameters)
//{
//    for(;;)  // FreeRTOS 任务必须死循环，不能return
//    {
//        // 翻转LED电平
//        LED2_Toggle();
//        LED1_Toggle();
//        // 延时500ms，主动让出CPU
//        vTaskDelay(pdMS_TO_TICKS(1000));
//    }
//}

///**
// * @brief LCD刷新任务
// * @param pvParameters 任务传入参数，这里未使用
// */
//void vLcdRefreshTask(void *pvParameters)
//{
//    uint32_t count = 0;
//    for(;;)
//    {
//        // 清屏/固定位置刷新内容，根据你LCD接口修改
//        LCD_Fill(color_buf[count]);
//        count++;
//        if(count >= 8){
//            count = 0;
//        }
//        // 每300ms刷新一次界面
//        vTaskDelay(pdMS_TO_TICKS(500));
//    }
//}

///**
// * @brief OTA更新任务
// * @param pvParameters 任务传入参数，这里未使用
// */
//void vOtaRefreshTask(void *pvParameters)
//{
//    uint32_t count = 0;
//    for(;;)
//    {
//        if(usart1_rx_flag == 1) {
//            usart1_rx_flag = 0;
//            HAL_UART_Transmit_DMA(wifi_control.wifi_usart, (uint8_t *)usart1_rx_buffer, usart1_rx_len);
//            //printf("usart1 recevive: %s\r\n", usart1_rx_buffer);
//        }
//        else if(Queue_IsEmpty(&queue) != 0) {
//            OTA_Recevive_Data_process();
//        }
//        vTaskDelay(pdMS_TO_TICKS(100));
//    }
//}

//void taskInit(void)
//{
//    BaseType_t ret;
//    ret = xTaskCreate(vLedToggleTask, 
//                      "LedTask", 
//                      LED_TASK_STACK_SIZE, 
//                      NULL, 
//                      LED_TASK_PRIORITY, 
//                      &xLedTaskHandle);
//    if (ret != pdPASS) { 
//        printf("LedTask create failed\r\n"); while(1); 
//    }
//    
//    ret = xTaskCreate(vLcdRefreshTask, 
//                      "LcdTask", 
//                      LCD_TASK_STACK_SIZE, 
//                      NULL, 
//                      LCD_TASK_PRIORITY, 
//                      &xLcdTaskHandle);
//    if (ret != pdPASS) { 
//        printf("LcdTask create failed\r\n"); while(1); 
//    }
//    
//    ret = xTaskCreate(vOtaRefreshTask, 
//                      "OtaTask", 
//                      OTA_TASK_STACK_SIZE, 
//                      NULL, 
//                      OTA_TASK_PRIORITY, 
//                      &xOtaTaskHandle);
//    if (ret != pdPASS) { 
//        printf("OtaTask create failed\r\n"); while(1); 
//    }
//    
//    vTaskStartScheduler();

//}