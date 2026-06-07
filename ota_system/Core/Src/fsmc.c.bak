/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : FSMC.c
  * Description        : This file provides code for the configuration
  *                      of the FSMC peripheral.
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
#include "fsmc.h"

/* USER CODE BEGIN 0 */

uint16_t color_buf[] = {
    0x0000, // ��
    0xFFFF, // ��
    0xF800, // ��
    0x07E0, // ��
    0x001F, // ��
    0xFFE0, // ��
    0xF81F, // ��
    0x07FF  // ��
};
uint8_t idx = 0;

/**
 * @brief  LCD д����
 * @param  cmd : Ҫд�������
 */
void LCD_Write_Cmd(__IO uint16_t cmd)
{
    cmd = cmd;
    LCD_CMD_ADDR = cmd;
}

/**
 * @brief  LCD д����
 * @param  data : Ҫд�������
 */
void LCD_Write_Data(__IO uint16_t data)
{
    data = data;
    LCD_DATA_ADDR = data;
}

uint16_t LCD_RD_DATA(void)
{
	__IO uint16_t ram;			//防止被优化
	ram=LCD_DATA_ADDR;	
	return ram;	 
}	

/**
 * @brief  ����ʱ�����/FreeRTOS�����ã�
 */
static void LCD_Delay(uint32_t t)
{
    while(t--);
}

static void delay_ms(uint32_t ms)
{
    uint32_t i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 8000; j++)  // 粗略延时，需根据主频调整
            __NOP();
}

/**
 * @brief  2.4�� ILI9341 LCD ��ʼ��
 */
void LCD_Init(void)
{
    int id = 0;
    LCD_Write_Cmd(0XD3);				   
	id=LCD_RD_DATA();	//dummy read 	
	id=LCD_RD_DATA();	//读到0X00
	id=LCD_RD_DATA();   	//读取93								   
	id<<=8;
	id|=LCD_RD_DATA();  	//读取41 	
    printf("id : 0x%x\r\n",id);
#if 1
    // 2. ILI9341 ��׼��ʼ��ָ������
    LCD_Write_Cmd(0xCF);
    LCD_Write_Data(0x00);
    LCD_Write_Data(0xC1);
    LCD_Write_Data(0x30);

    LCD_Write_Cmd(0xED);
    LCD_Write_Data(0x64);
    LCD_Write_Data(0x03);
    LCD_Write_Data(0x12);
    LCD_Write_Data(0x81);

    LCD_Write_Cmd(0xE8);
    LCD_Write_Data(0x85);
    LCD_Write_Data(0x10);
    LCD_Write_Data(0x78);

    LCD_Write_Cmd(0xCB);
    LCD_Write_Data(0x39);
    LCD_Write_Data(0x2C);
    LCD_Write_Data(0x00);
    LCD_Write_Data(0x34);
    LCD_Write_Data(0x02);

    LCD_Write_Cmd(0xF7);
    LCD_Write_Data(0x20);

    LCD_Write_Cmd(0xEA);
    LCD_Write_Data(0x00);
    LCD_Write_Data(0x00);

    LCD_Write_Cmd(0xC0);    // ��Դ����1
    LCD_Write_Data(0x23);

    LCD_Write_Cmd(0xC1);    // ��Դ����2
    LCD_Write_Data(0x10);

    LCD_Write_Cmd(0xC5);    // VCOM����1
    LCD_Write_Data(0x3E);
    LCD_Write_Data(0x28);

    LCD_Write_Cmd(0xC7);    // VCOM����2
    LCD_Write_Data(0x86);

    LCD_Write_Cmd(0x36);    // �ڴ���ʿ���(��Ļ����)
    LCD_Write_Data(0x48);   // ����ԭ��Ĭ����Ļ����

    LCD_Write_Cmd(0x3A);    // ���ظ�ʽ 16λRGB
    LCD_Write_Data(0x55);

    LCD_Write_Cmd(0xB1);    // ֡���ʿ���
    LCD_Write_Data(0x00);
    LCD_Write_Data(0x18);

    LCD_Write_Cmd(0xB6);    // ��ʾ���ܿ���
    LCD_Write_Data(0x08);
    LCD_Write_Data(0x82);
    LCD_Write_Data(0x27);

    LCD_Write_Cmd(0xF2);    // ٤��ر�
    LCD_Write_Data(0x00);

    LCD_Write_Cmd(0x26);    // ٤������ѡ��
    LCD_Write_Data(0x01);

    LCD_Write_Cmd(0xE0);    // ����٤��
    LCD_Write_Data(0x0F);LCD_Write_Data(0x31);
    LCD_Write_Data(0x2B);LCD_Write_Data(0x0C);
    LCD_Write_Data(0x0E);LCD_Write_Data(0x08);
    LCD_Write_Data(0x4E);LCD_Write_Data(0xF1);
    LCD_Write_Data(0x37);LCD_Write_Data(0x07);
    LCD_Write_Data(0x10);LCD_Write_Data(0x03);
    LCD_Write_Data(0x0E);LCD_Write_Data(0x09);
    LCD_Write_Data(0x00);

    LCD_Write_Cmd(0xE1);    // ����٤��
    LCD_Write_Data(0x00);LCD_Write_Data(0x0E);
    LCD_Write_Data(0x14);LCD_Write_Data(0x03);
    LCD_Write_Data(0x11);LCD_Write_Data(0x07);
    LCD_Write_Data(0x31);LCD_Write_Data(0xC1);
    LCD_Write_Data(0x48);LCD_Write_Data(0x08);
    LCD_Write_Data(0x0F);LCD_Write_Data(0x0C);
    LCD_Write_Data(0x31);LCD_Write_Data(0x36);
    LCD_Write_Data(0x0F);

    LCD_Write_Cmd(0x11);    // �˳�˯��ģʽ
    HAL_Delay(120);

    LCD_Write_Cmd(0x29);    // ������ʾ
    HAL_Delay(20);

#else
    // ��ֻ��һ���������������ɫģʽ��������������ʼ������
    LCD_Write_Cmd(0x3A);
    LCD_Write_Data(0x55);  // 16bit RGB565
#endif

    // �������� PB0
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
}

/**
 * @brief  ����LCD��ʾ����
 * @param  x1,y1: �������
 * @param  x2,y2: �յ�����
 */
void LCD_Set_Window(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    LCD_Write_Cmd(0x2A);    // �е�ַ
    LCD_Write_Data(x1 >> 8);
    LCD_Write_Data(x1 & 0xFF);
    LCD_Write_Data(x2 >> 8);
    LCD_Write_Data(x2 & 0xFF);

    LCD_Write_Cmd(0x2B);    // �е�ַ
    LCD_Write_Data(y1 >> 8);
    LCD_Write_Data(y1 & 0xFF);
    LCD_Write_Data(y2 >> 8);
    LCD_Write_Data(y2 & 0xFF);

    LCD_Write_Cmd(0x2C);    // д��GRAMָ��
}

/**
 * @brief  �������ָ����ɫ
 * @param  color : RGB565 ��ɫֵ
 */
void LCD_Fill(uint16_t color)
{
    uint32_t i;
    // ����ȫ������ 0,0 ~ 239,319
    LCD_Set_Window(0, 0, 239, 319);

    // ѭ��д����ɫ 240*320 = 76800 ����
    for(i = 0; i < 76800; i++)
    {
        LCD_Write_Data(color);
    }
}

/**
 * @brief  ����ˢ��ɫ
 */
void LCD_Clear_White(void)
{
    LCD_Fill(0xFFFF);  // 0xFFFF = ��ɫ(RGB565)
}

/* USER CODE END 0 */

SRAM_HandleTypeDef hsram4;

/* FSMC initialization function */
void MX_FSMC_Init(void)
{
  /* USER CODE BEGIN FSMC_Init 0 */

  /* USER CODE END FSMC_Init 0 */

  FSMC_NORSRAM_TimingTypeDef Timing = {0};
  FSMC_NORSRAM_TimingTypeDef ExtTiming = {0};

  /* USER CODE BEGIN FSMC_Init 1 */

  /* USER CODE END FSMC_Init 1 */

  /** Perform the SRAM4 memory initialization sequence
  */
  hsram4.Instance = FSMC_NORSRAM_DEVICE;
  hsram4.Extended = FSMC_NORSRAM_EXTENDED_DEVICE;
  /* hsram4.Init */
  hsram4.Init.NSBank = FSMC_NORSRAM_BANK4;
  hsram4.Init.DataAddressMux = FSMC_DATA_ADDRESS_MUX_DISABLE;
  hsram4.Init.MemoryType = FSMC_MEMORY_TYPE_SRAM;
  hsram4.Init.MemoryDataWidth = FSMC_NORSRAM_MEM_BUS_WIDTH_16;
  hsram4.Init.BurstAccessMode = FSMC_BURST_ACCESS_MODE_DISABLE;
  hsram4.Init.WaitSignalPolarity = FSMC_WAIT_SIGNAL_POLARITY_LOW;
  hsram4.Init.WrapMode = FSMC_WRAP_MODE_DISABLE;
  hsram4.Init.WaitSignalActive = FSMC_WAIT_TIMING_BEFORE_WS;
  hsram4.Init.WriteOperation = FSMC_WRITE_OPERATION_ENABLE;
  hsram4.Init.WaitSignal = FSMC_WAIT_SIGNAL_DISABLE;
  hsram4.Init.ExtendedMode = FSMC_EXTENDED_MODE_ENABLE;
  hsram4.Init.AsynchronousWait = FSMC_ASYNCHRONOUS_WAIT_DISABLE;
  hsram4.Init.WriteBurst = FSMC_WRITE_BURST_DISABLE;
  /* Timing */
  Timing.AddressSetupTime = 6;
  Timing.AddressHoldTime = 15;
  Timing.DataSetupTime = 26;
  Timing.BusTurnAroundDuration = 0;
  Timing.CLKDivision = 16;
  Timing.DataLatency = 17;
  Timing.AccessMode = FSMC_ACCESS_MODE_A;
  /* ExtTiming */
  ExtTiming.AddressSetupTime = 3;
  ExtTiming.AddressHoldTime = 15;
  ExtTiming.DataSetupTime = 6;
  ExtTiming.BusTurnAroundDuration = 0;
  ExtTiming.CLKDivision = 16;
  ExtTiming.DataLatency = 17;
  ExtTiming.AccessMode = FSMC_ACCESS_MODE_A;

  if (HAL_SRAM_Init(&hsram4, &Timing, &ExtTiming) != HAL_OK)
  {
    Error_Handler( );
  }

  /** Disconnect NADV
  */

  __HAL_AFIO_FSMCNADV_DISCONNECTED();

  /* USER CODE BEGIN FSMC_Init 2 */

  /* USER CODE END FSMC_Init 2 */
}

static uint32_t FSMC_Initialized = 0;

static void HAL_FSMC_MspInit(void){
  /* USER CODE BEGIN FSMC_MspInit 0 */

  /* USER CODE END FSMC_MspInit 0 */
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if (FSMC_Initialized) {
    return;
  }
  FSMC_Initialized = 1;

  /* Peripheral clock enable */
  __HAL_RCC_FSMC_CLK_ENABLE();

  /** FSMC GPIO Configuration
  PG0   ------> FSMC_A10
  PE7   ------> FSMC_D4
  PE8   ------> FSMC_D5
  PE9   ------> FSMC_D6
  PE10   ------> FSMC_D7
  PE11   ------> FSMC_D8
  PE12   ------> FSMC_D9
  PE13   ------> FSMC_D10
  PE14   ------> FSMC_D11
  PE15   ------> FSMC_D12
  PD8   ------> FSMC_D13
  PD9   ------> FSMC_D14
  PD10   ------> FSMC_D15
  PD14   ------> FSMC_D0
  PD15   ------> FSMC_D1
  PD0   ------> FSMC_D2
  PD1   ------> FSMC_D3
  PD4   ------> FSMC_NOE
  PD5   ------> FSMC_NWE
  PG12   ------> FSMC_NE4
  */
  /* GPIO_InitStruct */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_12;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

  HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

  /* GPIO_InitStruct */
  GPIO_InitStruct.Pin = GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10
                          |GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14
                          |GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /* GPIO_InitStruct */
  GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_14
                          |GPIO_PIN_15|GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_4
                          |GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* USER CODE BEGIN FSMC_MspInit 1 */

  /* USER CODE END FSMC_MspInit 1 */
}

void HAL_SRAM_MspInit(SRAM_HandleTypeDef* sramHandle){
  /* USER CODE BEGIN SRAM_MspInit 0 */

  /* USER CODE END SRAM_MspInit 0 */
  HAL_FSMC_MspInit();
  /* USER CODE BEGIN SRAM_MspInit 1 */

  /* USER CODE END SRAM_MspInit 1 */
}

static uint32_t FSMC_DeInitialized = 0;

static void HAL_FSMC_MspDeInit(void){
  /* USER CODE BEGIN FSMC_MspDeInit 0 */

  /* USER CODE END FSMC_MspDeInit 0 */
  if (FSMC_DeInitialized) {
    return;
  }
  FSMC_DeInitialized = 1;
  /* Peripheral clock enable */
  __HAL_RCC_FSMC_CLK_DISABLE();

  /** FSMC GPIO Configuration
  PG0   ------> FSMC_A10
  PE7   ------> FSMC_D4
  PE8   ------> FSMC_D5
  PE9   ------> FSMC_D6
  PE10   ------> FSMC_D7
  PE11   ------> FSMC_D8
  PE12   ------> FSMC_D9
  PE13   ------> FSMC_D10
  PE14   ------> FSMC_D11
  PE15   ------> FSMC_D12
  PD8   ------> FSMC_D13
  PD9   ------> FSMC_D14
  PD10   ------> FSMC_D15
  PD14   ------> FSMC_D0
  PD15   ------> FSMC_D1
  PD0   ------> FSMC_D2
  PD1   ------> FSMC_D3
  PD4   ------> FSMC_NOE
  PD5   ------> FSMC_NWE
  PG12   ------> FSMC_NE4
  */

  HAL_GPIO_DeInit(GPIOG, GPIO_PIN_0|GPIO_PIN_12);

  HAL_GPIO_DeInit(GPIOE, GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10
                          |GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14
                          |GPIO_PIN_15);

  HAL_GPIO_DeInit(GPIOD, GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_14
                          |GPIO_PIN_15|GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_4
                          |GPIO_PIN_5);

  /* USER CODE BEGIN FSMC_MspDeInit 1 */

  /* USER CODE END FSMC_MspDeInit 1 */
}

void HAL_SRAM_MspDeInit(SRAM_HandleTypeDef* sramHandle){
  /* USER CODE BEGIN SRAM_MspDeInit 0 */

  /* USER CODE END SRAM_MspDeInit 0 */
  HAL_FSMC_MspDeInit();
  /* USER CODE BEGIN SRAM_MspDeInit 1 */

  /* USER CODE END SRAM_MspDeInit 1 */
}
/**
  * @}
  */

/**
  * @}
  */
