/* Files timer.h and timer.c have only debug purpose 
    and must be deleted with project release */

#ifndef _TIMER_H
#define _TIMER_H
#include "stm32f0xx.h"
      
      
#define IS_TIMER_OVF               (TIM2->SR & TIM_SR_UIF)
#define TIMER_RESET_OVF()          TIM2->SR &= ~TIM_SR_UIF
#define TIMER_START()                   TIM2->CR1|=TIM_CR1_CEN
#define TIMER_STOP()                    TIM2->CR1&=~TIM_CR1_CEN
#define IS_TIMER_START                  (TIM2->CR1 & TIM_CR1_CEN)
#define TIMER_RELOAD()                   TIM2->CNT=0
      
void TimerInit(void);
void TimerReload(void);

uint8_t TimerCheckOvf(void);

#endif
