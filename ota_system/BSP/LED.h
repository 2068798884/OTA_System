#ifndef __LED_H
#define __LED_H

#define LED1_PORT   GPIOB
#define LED2_PORT   GPIOE
#define LED1_PIN    GPIO_PIN_5
#define LED2_PIN    GPIO_PIN_5



void LED1_On();
void LED2_On();
void LED1_Off();
void LED2_Off();
void LED1_Toggle();
void LED2_Toggle();

#endif