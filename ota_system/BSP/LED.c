#include "LED.h"

#include "gpio.h"

void LED1_On()
{
    HAL_GPIO_WritePin(LED1_PORT,LED1_PIN,GPIO_PIN_RESET);
}

void LED2_On()
{
    HAL_GPIO_WritePin(LED2_PORT,LED2_PIN,GPIO_PIN_RESET);
}

void LED1_Off()
{
    HAL_GPIO_WritePin(LED1_PORT,LED1_PIN,GPIO_PIN_SET);
}

void LED2_Off()
{
    HAL_GPIO_WritePin(LED2_PORT,LED2_PIN,GPIO_PIN_SET);
}

void LED1_Toggle()
{
    HAL_GPIO_TogglePin(LED1_PORT,LED1_PIN);
}

void LED2_Toggle()
{
    HAL_GPIO_TogglePin(LED2_PORT,LED2_PIN);
}