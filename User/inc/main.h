#ifndef _MAIN_H
#define _MAIN_H
#include "stm32f0xx.h"

#define USB_TYPE_A  


#ifdef USB_Z69_CASE

#define LED_RCC                 RCC_AHBENR_GPIOAEN

#define LED1_PORT               GPIOA
#define LED1_PIN                GPIO_ODR_6
#define LED2_PORT               GPIOA
#define LED2_PIN                GPIO_ODR_7


#define STATUS_LED_ON()           (LED1_PORT->BSRR |= GPIO_BSRR_BR_6)
#define STATUS_LED_OFF()          (LED1_PORT->BSRR |= GPIO_BSRR_BS_6)


#define BROADCAST_LED_ON()        (LED2_PORT->BSRR |= GPIO_BSRR_BR_7)
#define BROADCAST_LED_OFF()       (LED2_PORT->BSRR |= GPIO_BSRR_BS_7)

#endif



#ifdef USB_TYPE_A 

#define LED_RCC                 RCC_AHBENR_GPIOAEN

#define LED1_PORT               GPIOA
#define LED1_PIN                GPIO_ODR_2
#define LED2_PORT               GPIOA
#define LED2_PIN                GPIO_ODR_3


#define STATUS_LED_ON()           (LED1_PORT->BSRR |= GPIO_BSRR_BR_2)
#define STATUS_LED_OFF()          (LED1_PORT->BSRR |= GPIO_BSRR_BS_2)


#define BROADCAST_LED_ON()        (LED2_PORT->BSRR |= GPIO_BSRR_BR_3)
#define BROADCAST_LED_OFF()       (LED2_PORT->BSRR |= GPIO_BSRR_BS_3)

#endif

void GPIO_Setup(void);


#endif