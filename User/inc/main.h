#ifndef _MAIN_H
#define _MAIN_H
#include "stm32f0xx.h"


#include "uart.h"
#include "relays.h"
#include "timer.h"
  


#define LED_RCC                 RCC_AHBENR_GPIOAEN

#define LED1_PORT               GPIOA
#define LED1_PIN                GPIO_ODR_13


#define STATUS_LED_ON()           (LED1_PORT->BSRR |= GPIO_BSRR_BR_13)
#define STATUS_LED_OFF()          (LED1_PORT->BSRR |= GPIO_BSRR_BS_13)
#define STATUS_LED_TOGGLE()       (LED1_PORT->ODR ^= LED1_PIN)


void HSE_start(void);
void GPIO_Setup(void);


#endif