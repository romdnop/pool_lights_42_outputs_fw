#include "timer.h"


void TimerInit(void)
{
  //main clock is 48MHz
  RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
  //timer period 1s
  //prescaler 2^16
  //cnt == 732
  //1s - 187500 ticks
  TIM2->PSC = 256;
  TIM2->ARR = 18750; //50ms
  TIM2->CR1 = TIM_CR1_ARPE;
  TIMER_RESET_OVF();
  
  //set timer irq
  //TIM2->DIER |= TIM_DIER_UIE;
  //NVIC_EnableIRQ(TIM2_IRQn);
  //NVIC_SetPriority(TIM2_IRQn, 2);
}


void TimerReload(void)
{
  TIM2->CNT=0;
  TIMER_RESET_OVF();
}


uint8_t TimerCheckOvf(void)
{
  if(IS_TIMER_OVF)
  {
    TIMER_RESET_OVF();
    return 1;
  }
  return 0;
}



