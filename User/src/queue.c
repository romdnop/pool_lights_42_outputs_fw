#include "queue.h"

TypeDef_CAN_Msg can_messages[QUEUE_MAX_SIZE];
QUEUE_StructTypeDef queue;

void queue_init(QUEUE_StructTypeDef *queue, TypeDef_CAN_Msg *msg_array)
{
  uint8_t i=0;
  TypeDef_CAN_Msg msg;
  CAN_DevStructDeInit(&msg);
  queue->messagesQueue = msg_array;
  for(i=0;i<QUEUE_MAX_SIZE;i++)
  {
    queue->messagesQueue[i] = msg;
  }
  queue->msgPointer = 0;
}



void queue_push(QUEUE_StructTypeDef *queue, TypeDef_CAN_Msg *msg)
{
  queue->messagesQueue[queue->msgPointer] = *msg;
  queue->msgPointer++;
  if(queue->msgPointer == QUEUE_MAX_SIZE)
  {
    queue->msgPointer = 0;
  }
}




TypeDef_CAN_Msg queue_pop(QUEUE_StructTypeDef *queue)
{
  TypeDef_CAN_Msg msg;
  if(queue->msgPointer < QUEUE_MAX_SIZE)
  {
    msg = queue->messagesQueue[queue->msgPointer];
    queue->msgPointer--;
    if(queue->msgPointer > QUEUE_MAX_SIZE)
    {
      queue->msgPointer = (QUEUE_MAX_SIZE-1);
    }
    return queue->messagesQueue[queue->msgPointer];
  }
  queue->msgPointer = (QUEUE_MAX_SIZE-1);
  return msg;
}

