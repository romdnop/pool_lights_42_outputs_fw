#ifndef _QUEUE_H
#define _QUEUE_H
#include "stm32f0xx.h"
#include "can.h"


#define QUEUE_MAX_SIZE          8




typedef struct
{
  TypeDef_CAN_Msg *messagesQueue;
  uint8_t msgPointer;
}QUEUE_StructTypeDef;

extern TypeDef_CAN_Msg can_messages[QUEUE_MAX_SIZE];
extern QUEUE_StructTypeDef queue;

void queue_init(QUEUE_StructTypeDef *queue, TypeDef_CAN_Msg *msg_array);
void queue_push(QUEUE_StructTypeDef *queue, TypeDef_CAN_Msg *msg);
TypeDef_CAN_Msg queue_pop(QUEUE_StructTypeDef *queue);

#endif