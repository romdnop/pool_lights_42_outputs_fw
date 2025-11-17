#ifndef _RELAYS_H
#define _RELAYS_H

#include "stm32f0xx.h"


#define RELAYS_MAX_AVAILABLE    42
//#define RELAY_INVERSE

/*
#define PRELAY1 GPIOA
#define RELAY1  GPIO_ODR_0
#define PRELAY2 GPIOA
#define RELAY2  GPIO_ODR_7
#define PRELAY3 GPIOA
#define RELAY3  GPIO_ODR_1
#define PRELAY4 GPIOB
#define RELAY4  GPIO_ODR_0
#define PRELAY5 GPIOA
#define RELAY5  GPIO_ODR_2
#define PRELAY6 GPIOB
#define RELAY6  GPIO_ODR_1
#define PRELAY7 GPIOA
#define RELAY7  GPIO_ODR_3
#define PRELAY8 GPIOB
#define RELAY8  GPIO_ODR_6
*/

/* Pins list
PA15
PC10
PC11
PC12
PD2
PB3
PB4
PB5
PB6
PC13
PC14
PC15
PA8
PC9
PB7
PB8
PB9
PC8
PC7
PB15
PB14
PC0
PC1
PC2
PC3
PA0
PA1
PA2
PB13
PB12
PA3
PA4
PA5
PA6
PA7
PC4
PC5
PB0
PB1
PB2
PB10
PB11
*/



//from 1 to 42 relay ports
extern GPIO_TypeDef * relays_ports[42];

//from 1 to 42 relay pins
extern uint16_t relays_pins[42];

//Not use
/*
#define PRELAY9 GPIOB
#define RELAY9  GPIO_ODR_1
#define PRELAY10 GPIOA
#define RELAY10  GPIO_ODR_2
#define PRELAY11 GPIOB
#define RELAY11  GPIO_ODR_0
#define PRELAY12 GPIOA
#define RELAY12  GPIO_ODR_1
#define PRELAY13 GPIOA
#define RELAY13  GPIO_ODR_7
#define PRELAY14 GPIOA
#define RELAY14  GPIO_ODR_0
*/
#define SET_BIT(PORT,PIN)   PORT->ODR|=PIN
#define RESET_BIT(PORT,PIN) PORT->ODR&=~PIN


void Relays_init(void);
void Relays_On(uint16_t relay_mask);
void Relays_Off(uint16_t relay_mask);
void Relays_SetRelayState(uint8_t, uint8_t);
void Relays_AllOn(void);
void Relays_AllOff(void);
uint8_t Relay_CmdByteToRelayNum(uint8_t data);
uint8_t Relay_CmdByteToRelayState(uint8_t data);

#endif