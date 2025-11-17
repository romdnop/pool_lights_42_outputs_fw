#include "main.h"
#include "can.h"
#include "timer.h"
#include "utils.h"
#include "queue.h"

/* Includes ------------------------------------------------------------------*/ 
#include "usbd_cdc_core.h"
#include  "usbd_usr.h"
#include "usbd_cdc_vcp.h"


/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
USB_CORE_HANDLE  USB_Device_dev;

uint8_t RData = 0;
volatile uint16_t OverflowCount = 0;
void LED_Init(void);
void Watchdog_init(void);
void Watchdog_reset(void);

void main()
{
  //SystemInit();
  
  //USBD_Init(&USB_Device_dev,      &USR_desc, &USBD_CDC_cb, &USR_cb);

  uint8_t Relay = 0, RelayState = 0;
  //SystemInit();
  UART_init();
  Relays_init();
  Relays_AllOff();
  Timer_init();
  __enable_irq();
  //Watchdog_init();
  UART_SendByte(220);
  GPIO_Setup();
  /*
  
  CAN_DevInit();
  //CAN_DevStructDeInit(&msgTx);
  //CAN_DevStructInit(&msgTx,(uint8_t *)&data_buf,CAN_ID,8);
  TimerInit();
  TIMER_START();
  while(!TimerCheckOvf());
  __enable_irq();
  STATUS_LED_OFF();
  BROADCAST_LED_OFF();
  */
  while(1)
  {
    //Watchdog_reset();
    if(USART1->ISR & USART_ISR_RXNE)
    {
      USART1->ISR &=~ USART_ISR_RXNE;
      RData = USART1->RDR;
      Relay = Relay_CmdByteToRelayNum((uint8_t)RData);
      RelayState = Relay_CmdByteToRelayState((uint8_t)RData);
      if(RData == 220)
      {
        //Reset timer count
        OverflowCount=0;
      }
      else if((RData >= 100) && (Relay > RELAYS_MAX_AVAILABLE))
      {
        UART_SendByte((uint8_t)255);
      }
      else if(RData == 10)
      {
        #ifndef RELAY_INVERSE
          Relays_AllOff();
        #endif
        Relays_AllOn();
      }
      else if(RData == 11)
      {
        #ifndef RELAY_INVERSE
          Relays_AllOn();
        #endif
        Relays_AllOff();
      }
      else
      {
        //Example RData [112] - RL7
        //112 - 100 = 12
        //12/2 = 6
        //6+1 = 7
        //Relay = ((RData - 100)>>1) + 1;
        Relay = Relay_CmdByteToRelayNum((uint8_t)RData);
        // Example Rdata [112] - enable RL7
        //112-100 = 12
        //7-1 = 6
        //6 << 1 = 12
        //12 - 12 = 0
        //RelayState = (((RData - 100) - ((Relay-1) << 1)));
        RelayState = Relay_CmdByteToRelayState((uint8_t)RData);
        #ifndef RELAY_INVERSE
          RelayState ^= 1;
        #endif
        Relays_SetRelayState(Relay, RelayState);
      }
      UART_SendByte(RData);
    }
    if(OverflowCount > 180) //~3min (old=2) 1count = 1s
    {
      Relays_AllOff();
      OverflowCount = 0;
    }
  }
}


void GPIO_Setup(void)
{
  RCC->AHBENR |= LED_RCC;
  
  //LED1_PORT->MODER &= ~(GPIO_MODER_MODER13);
  //LED1_PORT->MODER |= (GPIO_MODER_MODER13_0);
  //LED1_PORT->ODR &= ~(LED1_PIN);
  
  
  //PA13 LED and SWC
  GPIOA->AFR[1] &= ~(0x00 << ((13-8)*4));       //PA13 disable SWD
  
  RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
  
  GPIOA->MODER &= ~(GPIO_MODER_MODER13);
  GPIOA->MODER |= (GPIO_MODER_MODER13_0);

  GPIOA->OTYPER &=~ (GPIO_OTYPER_OT_13);
  
  GPIOA->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEEDR13);
  GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPDR13);
  GPIOA->PUPDR |= ( GPIO_PUPDR_PUPDR13_1);

  GPIOA->ODR &= ~GPIO_ODR_13;
}


//clock config
void HSE_start(void)
{
  RCC->CR |= (RCC_CR_CSSON|RCC_CR_HSEBYP|RCC_CR_HSEON);
  while(~(RCC->CIR & RCC_CIR_HSERDYF)); //wait for HSE
  
  RCC->CIR |= RCC_CIR_HSERDYC;       //clear HSE ready flag
  RCC->CFGR &= ~RCC_CFGR_SW;
  RCC->CFGR |= RCC_CFGR_SW_0;
}

void Watchdog_init(void)
{
  IWDG->KR = (uint16_t)0xCCCC;
  //(uint16_t)0x5555
  IWDG->KR = IWDG_KR_KEY;
  IWDG->PR = IWDG_PR_PR;//set prescaler = 7
  IWDG->RLR = (uint32_t)0x00000FFF;
  while(IWDG->SR);
  
  IWDG->KR = (uint32_t)0x0000AAAA;
}

void Watchdog_reset(void)
{
  IWDG->KR = (uint32_t)0x0000AAAA;
}

void LED_Init(void)
{
  GPIOB->MODER &= ~(GPIO_MODER_MODER3);
  GPIOB->MODER |= (GPIO_MODER_MODER3_0);
  GPIOB->OTYPER &= ~(GPIO_OTYPER_OT_3);
  GPIOB->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEEDR3);
  GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPDR3);
  GPIOB->PUPDR |= (GPIO_PUPDR_PUPDR3_1);
  GPIOB->ODR |= GPIO_ODR_3;
}


//each 10 sec, see Timer_init() in "timer.c"
void TIM16_IRQHandler(void)
{
  if(TIM16->SR & TIM_SR_UIF)
  {
    TIM16->SR &= ~TIM_SR_UIF;
    //STATUS_LED_TOGGLE();
    GPIOA->ODR ^= GPIO_ODR_13; //status led
    OverflowCount++;
  }
}


void USART1_IRQHandler(void)
{
  if(USART1->ISR & USART_ISR_RXNE)
  {
    USART1->ISR &=~ USART_ISR_RXNE;
  }
}


#ifdef USE_FULL_ASSERT
/**
  * @brief  assert_failed
  *         Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  File: pointer to the source file name
  * @param  Line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{
  /* User can add his own implementation to report the file name and line number,
  ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  
  /* Infinite loop */
  while (1)
  {}
}
#endif

