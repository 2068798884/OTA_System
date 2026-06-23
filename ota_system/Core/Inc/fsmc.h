/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : FSMC.h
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __FSMC_H
#define __FSMC_H
#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern SRAM_HandleTypeDef hsram4;

/* USER CODE BEGIN Private defines */
extern uint16_t color_buf[];
extern uint8_t idx;
#define LCD_BASE        ((uint32_t)0x6C000000)
#define LCD_DATA_ADDR    (*(__IO uint16_t *)(LCD_BASE | 0x00000800))
#define LCD_CMD_ADDR   (*(__IO uint16_t *)(LCD_BASE))
     
/* USER CODE END Private defines */

extern uint32_t POINT_COLOR;		//»­±ÊÑÕÉ«
extern uint32_t BACK_COLOR;  	    //±³¾°É« 
     
void MX_FSMC_Init(void);
void HAL_SRAM_MspInit(SRAM_HandleTypeDef* hsram);
void HAL_SRAM_MspDeInit(SRAM_HandleTypeDef* hsram);

/* USER CODE BEGIN Prototypes */
void LCD_Init(void);
void LCD_Fill(uint16_t color);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__FSMC_H */

/**
  * @}
  */

/**
  * @}
  */
