#ifndef __CAN_H
#define __CAN_H
#include "stm32f0xx.h"

#define CAN_DEBUG_MODE          0

#define CAN_ID                  0

#define CAN_PORT                GPIOB
#define CAN_TX_PIN              GPIO_ODR_9
#define CAN_RX_PIN              GPIO_ODR_8

#define CAN_S_PORT              GPIOC
#define CAN_S_PIN               GPIO_ODR_13


#define _CAN_ENABLE()           CAN_S_PORT->ODR|=CAN_S_PIN
#define _CAN_DISABLE()          CAN_S_PORT->ODR&=~CAN_S_PIN


#define CAN_LAWICEL_MSG_MAX_LEN     ((uint8_t)32)


extern uint8_t can_lawicel_buff[CAN_LAWICEL_MSG_MAX_LEN];


typedef enum
{
  CAN_STATE_CLOSE,
  CAN_STATE_OPEN
}CAN_STATE_TYPE;


typedef enum
{
  CAN_LISTEN_LISTENONLY,
  CAN_LISTEN_LISTENTRANSMIT
}CAN_LISTEN_TYPE;


extern uint8_t canStateGlobal;
extern uint8_t canListenGlobal;

typedef enum
{
  CAN_MSG_ID_STANDART = 1,
  CAN_MSG_ID_EXTENDED = 2,
}CAN_MSG_TYPE;


typedef struct
{
  uint32_t stdId;
  uint32_t extId;
  CAN_MSG_TYPE IDE; //type of idenfifier
  uint8_t DLC;
  uint8_t Data[8];
  uint8_t RTR;
}TypeDef_CAN_Msg;


extern TypeDef_CAN_Msg msgTx;
extern TypeDef_CAN_Msg msgRx;



void CAN_DevInit(void);
void CAN_DevEnterInitMode(void);
void CAN_DevLeaveInitMode(void);
uint8_t CAN_DevSetBaud(uint8_t baud);
uint8_t CAN_DevSetCustomBaud(uint8_t *baudBuf);
uint8_t CAN_DevTransmitMsg(TypeDef_CAN_Msg *msg);
uint8_t CAN_DevReceiveMsg(TypeDef_CAN_Msg *msg);
uint8_t CAN_DevStructDeInit(TypeDef_CAN_Msg *msg);
uint8_t CAN_DevStructInit(TypeDef_CAN_Msg *msg, uint8_t *buff, uint32_t id, uint8_t dlc);
uint8_t CAN_DevStructToStr(TypeDef_CAN_Msg *msg, uint8_t *str);
uint8_t CAN_DevStrToStruct(TypeDef_CAN_Msg *msg, uint8_t *str);

#endif