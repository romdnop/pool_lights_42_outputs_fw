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


uint8_t data_buf[8] = {0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88};
uint8_t i = 0;
uint8_t blinkRx = 0;
uint8_t blinkTx = 0;

void main()
{
  SystemInit();
  
  
  
  USBD_Init(&USB_Device_dev,
          &USR_desc, 
          &USBD_CDC_cb, 
         &USR_cb);

  GPIO_Setup();
  CAN_DevInit();
  //CAN_DevStructDeInit(&msgTx);
  //CAN_DevStructInit(&msgTx,(uint8_t *)&data_buf,CAN_ID,8);
  TimerInit();
  TIMER_START();
  while(!TimerCheckOvf());
  __enable_irq();
  STATUS_LED_OFF();
  BROADCAST_LED_OFF();
  while(1)
  {
    if(canStateGlobal == CAN_STATE_OPEN)
    {
      /* RECEIVE SECTION START */
      if((CAN->RF0R & CAN_RF0R_FMP0))
      {
          CAN_DevReceiveMsg(&msgRx);
          CAN_DevStructToStr(&msgRx, (uint8_t *)&can_lawicel_buff);
          USB_Send((uint8_t *)&can_lawicel_buff, (uint32_t)str_len((uint8_t *)&can_lawicel_buff));
          if(!IS_TIMER_START)
          {
            blinkRx = 1;
          }
      }
      /* RECEIVE SECTION END */
      /* TRANSMIT SECTION START */
      if(queue.msgPointer > 0)
      {
        msgTx = queue_pop(&queue);
        if(canListenGlobal != CAN_LISTEN_LISTENONLY)
        {
          if(!CAN_DevTransmitMsg(&msgTx))
          {
            queue_push(&queue, (TypeDef_CAN_Msg *)&msgTx);
          }
          if(!IS_TIMER_START)
          {
            blinkTx = 1;
          }
        }
        else
        {
          queue_push(&queue, (TypeDef_CAN_Msg *)&msgTx);
        }
      }
      /* TRANSMIT SECTION END */
      /* BLINK Proceed section start */
      if(blinkRx || blinkTx)
      {
        if(blinkRx)
        {
          blinkRx = 0;
          STATUS_LED_OFF();
        }
        if(blinkTx)
        {
          blinkTx = 0;
          BROADCAST_LED_OFF();
        }
        TIMER_RESET_OVF();
        TIMER_RELOAD();
        TIMER_START();
      }
      if(IS_TIMER_OVF)
      {
        TIMER_STOP();
        TIMER_RESET_OVF();
        STATUS_LED_ON();
        if(canListenGlobal != CAN_LISTEN_LISTENONLY)
        {
          BROADCAST_LED_ON();
        }
      }
      /* BLINK Proceed section end */
    }
  }
}


void GPIO_Setup(void)
{
  RCC->AHBENR |= LED_RCC;
  
#ifdef USB_Z69_CASE 
  LED1_PORT->MODER &= ~(GPIO_MODER_MODER6|GPIO_MODER_MODER7);
  LED1_PORT->MODER |= (GPIO_MODER_MODER6_0|GPIO_MODER_MODER7_0);
  LED1_PORT->ODR &= ~(LED1_PIN|LED2_PIN);
#endif
  
#ifdef USB_TYPE_A 
  LED1_PORT->MODER &= ~(GPIO_MODER_MODER2|GPIO_MODER_MODER3);
  LED1_PORT->MODER |= (GPIO_MODER_MODER2_0|GPIO_MODER_MODER3_0);
  LED1_PORT->ODR &= ~(LED1_PIN|LED2_PIN);
#endif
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

