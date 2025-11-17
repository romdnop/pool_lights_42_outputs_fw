#include "can.h"
#include "utils.h"
#include <string.h>

uint8_t canStateGlobal = CAN_STATE_CLOSE;
uint8_t canListenGlobal = CAN_LISTEN_LISTENTRANSMIT;

extern uint8_t can_lawicel_buff[CAN_LAWICEL_MSG_MAX_LEN] = {0};
TypeDef_CAN_Msg msgTx;
TypeDef_CAN_Msg msgRx;

void CAN_DevInit(void)
{
  RCC->APB1ENR |= RCC_APB1ENR_CANEN;    //enable CAN clock
  RCC->AHBENR |= RCC_AHBENR_GPIOBEN;    //clock tx and rx pins
  RCC->AHBENR |= RCC_AHBENR_GPIOCEN;    //clock S pin
  
  //PIN8 and 9 alternative function PP
  CAN_PORT->MODER &= ~(GPIO_MODER_MODER8|GPIO_MODER_MODER9);
  CAN_PORT->MODER |= (GPIO_MODER_MODER8_1|GPIO_MODER_MODER9_1);
  CAN_PORT->OSPEEDR |= (GPIO_OSPEEDER_OSPEEDR8|GPIO_OSPEEDER_OSPEEDR9);
  CAN_PORT->PUPDR &= ~(GPIO_PUPDR_PUPDR8|GPIO_PUPDR_PUPDR9);
  CAN_PORT->AFR[1] |= (GPIO_AFRH_AFR8 & 4);
  CAN_PORT->AFR[1] |= (GPIO_AFRH_AFR9 & (4<<4));
  
  CAN_S_PORT->MODER &= ~(GPIO_MODER_MODER13);
  CAN_S_PORT->MODER |= (GPIO_MODER_MODER13_0);
  CAN_S_PORT->ODR &= ~GPIO_ODR_13; //transciever NORMAL mode
  
  CAN->MCR |= CAN_MCR_RESET;
  while((CAN->MCR & CAN_MCR_RESET) != 0); // reset bit is set to zero after reset
  CAN->MCR |= CAN_MCR_INRQ; //Initialization mode
  while(!(CAN->MSR & CAN_MSR_INAK));
  CAN->MCR &= ~CAN_MCR_SLEEP; //exit sleep mode
  
  if(CAN_DEBUG_MODE == 1)
  {
    //LOOP-BACK MODE
    CAN->BTR |= (CAN_BTR_SILM | CAN_BTR_LBKM | 2<<20 | 3<<16 | 5 << 0);
  }
  else
  {
    CAN->BTR = 0x001c0005;
  }

  CAN->MCR &= ~CAN_MCR_INRQ;
  while((CAN->MSR & CAN_MSR_INAK));
  


  CAN->FMR |= CAN_FMR_FINIT;
  CAN->FA1R |= CAN_FA1R_FACT0;
  CAN->FM1R &= ~CAN_FM1R_FBM0;          //MASK mode
  CAN->sFilterRegister[0].FR1 = 0;      //all messages are receive
  CAN->FMR &= ~CAN_FMR_FINIT;
}

void CAN_DevEnterInitMode(void)
{
  CAN->MCR |= CAN_MCR_INRQ; //Initialization mode
  while(!(CAN->MSR & CAN_MSR_INAK));
  CAN->MCR &= ~CAN_MCR_SLEEP; //exit sleep mode
}


void CAN_DevLeaveInitMode(void)
{
  CAN->MCR &= ~CAN_MCR_INRQ;
  while((CAN->MSR & CAN_MSR_INAK));
}


//magic numbers
uint8_t CAN_DevSetBaud(uint8_t baud)
{
  CAN_DevEnterInitMode();
  switch(baud)
  {
    case '0':       //10kbs
      CAN->BTR = 0x001c012b;
      break;
    case '1':       //20kbs
      CAN->BTR = 0x001c0095;
      break;
    case '2':       //50kbs
      CAN->BTR = 0x001c003b;
      break;
    case '3':       //100kbs
      CAN->BTR = 0x001c001d;
      break;
    case '4':       //125kbs
      CAN->BTR = 0x001c0017;
      break;
    case '5':       //250kbs
      CAN->BTR = 0x001c000b;
      break;
    case '6':       //500kbs
      CAN->BTR = 0x001c0005;
      break;
    case '7':       //800kbs
      CAN->BTR = 0x001b0003;
      break;
    case '8':       //1Mbs
      CAN->BTR = 0x001c0002;
      break;
    case '9':       //User defined
      //CAN->BTR//CAN_DevSetBaud(9);
      CAN->BTR = 0x001c0005;
      break;
    default:
      CAN->BTR = 0x001c0005;    //500kbs
      break;
  }
  CAN_DevLeaveInitMode();
  return 1;
}



uint8_t CAN_DevSetCustomBaud(uint8_t *baudBuf)
{
  uint8_t btr0 = 0, btr1 = 0; //see sja1000 datasheet for CAN bitrate setup, page 50
  if(baudBuf[0] != 's')
  {
    return 0;
  }
  CAN_DevEnterInitMode();
  btr0 = hexascii_to_halfbyte(baudBuf[2]);
  btr0 |= (hexascii_to_halfbyte(baudBuf[1])<<4)&0xF0;
  btr1 = hexascii_to_halfbyte(baudBuf[4]);
  btr1 |= (hexascii_to_halfbyte(baudBuf[3])<<4)&0xF0;
  CAN->BTR =  0;
  //set SJA bits
  CAN->BTR |= (uint32_t)(CAN_BTR_SJW & (uint32_t)((btr0 & 0xC0)<<18));
  //BRP setup
  CAN->BTR |= (uint32_t)(CAN_BTR_BRP & ((uint32_t)btr0&0x3F));
  //TSR setup
  CAN->BTR |= (uint32_t)(CAN_BTR_TS2 & (uint32_t)((btr1 &0x70)<<16));
  CAN->BTR |= (uint32_t)(CAN_BTR_TS1 & (uint32_t)((btr1 & 0xF)<<16));

  CAN_DevLeaveInitMode();
  return 1;
}



uint8_t CAN_DevTransmitMsg(TypeDef_CAN_Msg *msg)
{
  //set identifier type
  uint8_t i = 0;
  if(CAN->TSR & CAN_TSR_TME0)   //if mailbox is empty
  {
    i = 0;
  }
  else if(CAN->TSR & CAN_TSR_TME1)   //if mailbox is empty
  {
    i = 1;
  }
  else if(CAN->TSR & CAN_TSR_TME2)   //if mailbox is empty
  {
    i = 2;
  }
  if(i<3)
  {
    CAN->sTxMailBox[i].TIR = 0;
    if(msg->IDE == CAN_MSG_ID_EXTENDED)
    {
      CAN->sTxMailBox[i].TIR |= CAN_TI0R_IDE;
      CAN->sTxMailBox[i].TIR |= (uint32_t)((msg->extId << 16) & 0x1F0000);
      CAN->sTxMailBox[i].TIR |= (uint32_t)((msg->extId << 3) & 0xFFF8);
    }
    else
    {
      CAN->sTxMailBox[i].TIR &= ~CAN_TI0R_IDE;
      CAN->sTxMailBox[i].TIR |= (uint32_t)(msg->stdId << 21);
    }
    if(msg->RTR)
    {
      CAN->sTxMailBox[i].TIR |= CAN_TI0R_RTR;
      CAN->sTxMailBox[i].TDTR = 0;
      CAN->sTxMailBox[i].TDTR |= (uint32_t)(msg->DLC & 0xF);
      CAN->sTxMailBox[i].TIR |= CAN_TI0R_TXRQ;
      return 1;
    }
    CAN->sTxMailBox[i].TDLR = 0x00;
    CAN->sTxMailBox[i].TDHR = 0x00;
    CAN->sTxMailBox[i].TDHR |= (uint32_t)((msg->Data[7]<<24) & CAN_TDH0R_DATA7);
    CAN->sTxMailBox[i].TDHR |= (uint32_t)((msg->Data[6]<<16) & CAN_TDH0R_DATA6);
    CAN->sTxMailBox[i].TDHR |= (uint32_t)((msg->Data[5]<<8) & CAN_TDH0R_DATA5);
    CAN->sTxMailBox[i].TDHR |= (uint32_t)((msg->Data[4]<<0) & CAN_TDH0R_DATA4);
    CAN->sTxMailBox[i].TDLR |= (uint32_t)((msg->Data[3]<<24) & CAN_TDL0R_DATA3);
    CAN->sTxMailBox[i].TDLR |= (uint32_t)((msg->Data[2]<<16) & CAN_TDL0R_DATA2);
    CAN->sTxMailBox[i].TDLR |= (uint32_t)((msg->Data[1]<<8) & CAN_TDL0R_DATA1);
    CAN->sTxMailBox[i].TDLR |= (uint32_t)((msg->Data[0]<<0) & CAN_TDL0R_DATA0);
    CAN->sTxMailBox[i].TDTR = 0;
    CAN->sTxMailBox[i].TDTR |= (uint32_t)(msg->DLC & 0xF);
    CAN->sTxMailBox[i].TIR |= CAN_TI0R_TXRQ;
    return 1;
  }
  return 0;
}




uint8_t CAN_DevReceiveMsg(TypeDef_CAN_Msg *msg)
{
  uint8_t i;
  CAN_DevStructDeInit(msg);
  //get
  if(CAN->sFIFOMailBox[0].RIR & CAN_RI0R_IDE)  //get ID, check if extended
  {
    //extended
    msg->extId = (CAN->sFIFOMailBox[0].RIR >> 3);
    msg->IDE = CAN_MSG_ID_EXTENDED;
  }
  else
  {
    msg->stdId = (CAN->sFIFOMailBox[0].RIR >> 21);
  }
  if(CAN->sFIFOMailBox[0].RIR & CAN_RI0R_RTR)  //check for RTR flag
  {
    msg->RTR = 1;       //data request
  }
  msg->DLC = (CAN->sFIFOMailBox[0].RDTR & 0xF); //get data length
  //copy data
  for(i=0;i<msg->DLC;i++)
  {
    if(i<4)
    {
      msg->Data[i] = (CAN->sFIFOMailBox[0].RDLR >> (i*8)) & 0xFF;
    }
    else
    {
      msg->Data[i] = (CAN->sFIFOMailBox[0].RDHR >> (i*8-32)) & 0xFF;
    }
  }
  CAN->RF0R |= CAN_RF0R_RFOM0;  //release FIFO

  return 1;
}



uint8_t CAN_DevStructDeInit(TypeDef_CAN_Msg *msg)
{
  uint8_t i;
  msg->DLC = 0;
  msg->extId = 0;
  msg->stdId = 0;
  msg->IDE = CAN_MSG_ID_STANDART;
  msg->RTR = 0;
  for(i=0;i<8;i++)
  {
    msg->Data[i] = 0;
  }
  return 1;
}




uint8_t CAN_DevStructInit(TypeDef_CAN_Msg *msg, uint8_t *buff, uint32_t id, uint8_t dlc)
{
  uint8_t i; //WRONG!!!111
  CAN_DevStructDeInit(msg);
  if(id & 0x400)        //if extended
  {
    msg->IDE = CAN_MSG_ID_EXTENDED;
    msg->extId = id;
  }
  //copy buffer to transmitter
  for(i=0;i<8;i++)
  {
    msg->Data[i] = buff[i];
  }
  msg->DLC = dlc; //WRONG!!!1111
  msg->stdId = id;
  return 1;
}



//from CAN to LAWICEL
uint8_t CAN_DevStructToStr(TypeDef_CAN_Msg *msg, uint8_t *str)
{
  uint8_t str_pointer = 1,i=0;
  str_empty(str, CAN_LAWICEL_MSG_MAX_LEN);
  if(msg->IDE == CAN_MSG_ID_EXTENDED)
  {
    if(msg->RTR == 1)
    {
      str_pointer = str_add(str,(uint8_t *)"R", (uint8_t)(str_len((uint8_t *)"R")));
    }
    else
    {
      str_pointer = str_add(str,(uint8_t *)"T", (uint8_t)(str_len((uint8_t *)"T")));
    }
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->extId >> 28)&0xF));
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->extId >> 24)&0xF));
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->extId >> 20)&0xF));
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->extId >> 16)&0xF));
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->extId >> 12)&0xF));
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->extId >> 8)&0xF));
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->extId >> 4)&0xF));
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)msg->extId&0xF);
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)(msg->DLC));
    if(!msg->RTR)
    {
      for(i=0;i<msg->DLC;i++)
      {
        str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->Data[i]>>4)&0xF));
        str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->Data[i])&0xF));
      }
    }
    str[str_pointer++] = '\r';
    return str_pointer;
  }
  else
  {
    if(msg->RTR == 1)
    {
      str_pointer = str_add(str,(uint8_t *)"r", (uint8_t)(str_len((uint8_t *)"r")));
    }
    else
    {
      str_add(str,(uint8_t *)"t", (uint8_t)(str_len((uint8_t *)"t")));
    }
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->stdId >> 8)&0x7));
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->stdId >> 4)&0xF));
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)(msg->stdId&0xF));
    str[str_pointer++] = halfbyte_to_hexascii((uint8_t)(msg->DLC));
    if(!msg->RTR)
    {
      for(i=0;i<msg->DLC;i++)
      {
        str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->Data[i]>>4)&0xF));
        str[str_pointer++] = halfbyte_to_hexascii((uint8_t)((msg->Data[i])&0xF));
      }
    }
    str[str_pointer++] = '\r';
    return str_pointer;
  }
  return 0;
}


uint8_t CAN_DevStrToStruct(TypeDef_CAN_Msg *msg, uint8_t *str)
{
  uint8_t i=0;
  CAN_DevStructDeInit(msg);
  switch(str[0])
  {
    case 't':
        msg->IDE = CAN_MSG_ID_STANDART;
        msg->stdId |= hexascii_to_halfbyte(str[3]);
        msg->stdId |= (hexascii_to_halfbyte(str[2])<<4)&0xF0;
        msg->stdId |= (hexascii_to_halfbyte(str[1])<<8)&0x700;
        msg->DLC = hexascii_to_halfbyte(str[4]);
        if(msg->DLC == 0)
        {
          if(str[5] == 'R')
          {
            msg->RTR = 1;
            return 1;
          }
        }
        for(i=0;i<msg->DLC;i++)
        {
          msg->Data[i] = (hexascii_to_halfbyte(str[i*2+5])<<4)&0xF0;
          msg->Data[i] |= (hexascii_to_halfbyte(str[i*2+6]));
        }
        return 1;
    case 'T':
        msg->IDE = CAN_MSG_ID_EXTENDED;
        msg->extId |= (hexascii_to_halfbyte(str[8]))&0xF;
        msg->extId |= (hexascii_to_halfbyte(str[7])<<4)&0xF0;
        msg->extId |= (hexascii_to_halfbyte(str[6])<<8)&0xF00;
        msg->extId |= (hexascii_to_halfbyte(str[5])<<12)&0xF000;
        msg->extId |= (hexascii_to_halfbyte(str[4])<<16)&0xF0000;
        msg->extId |= (hexascii_to_halfbyte(str[3])<<20)&0xF00000;
        msg->extId |= (hexascii_to_halfbyte(str[2])<<24)&0xF000000;
        msg->extId |= (hexascii_to_halfbyte(str[1])<<28)&0x10000000;
        msg->DLC = hexascii_to_halfbyte(str[9]);
        if(msg->DLC == 0)
        {
          if(str[10] == 'R')
          {
            msg->RTR = 1;
            return 1;
          }
        }
        for(i=0;i<msg->DLC;i++)
        {
          msg->Data[i] = (hexascii_to_halfbyte(str[i*2+10])<<4)&0xF0;
          msg->Data[i] |= (hexascii_to_halfbyte(str[i*2+11]));
        }
        return 1;
    /* FOR OLD VERSION OF LAWICEL */
    case 'r':
        msg->IDE = CAN_MSG_ID_STANDART;
        msg->RTR = 1;
        msg->stdId |= hexascii_to_halfbyte(str[3]);
        msg->stdId |= (hexascii_to_halfbyte(str[2])<<4)&0xF0;
        msg->stdId |= (hexascii_to_halfbyte(str[1])<<8)&0x700;
        msg->DLC = hexascii_to_halfbyte(str[4]);
        return 1;
    case 'R':
        msg->IDE = CAN_MSG_ID_EXTENDED;
        msg->RTR = 1;
        msg->extId |= (hexascii_to_halfbyte(str[8]))&0xF;
        msg->extId |= (hexascii_to_halfbyte(str[7])<<4)&0xF0;
        msg->extId |= (hexascii_to_halfbyte(str[6])<<8)&0xF00;
        msg->extId |= (hexascii_to_halfbyte(str[5])<<12)&0xF000;
        msg->extId |= (hexascii_to_halfbyte(str[4])<<16)&0xF0000;
        msg->extId |= (hexascii_to_halfbyte(str[3])<<20)&0xF00000;
        msg->extId |= (hexascii_to_halfbyte(str[2])<<24)&0xF000000;
        msg->extId |= (hexascii_to_halfbyte(str[1])<<28)&0x10000000;
        msg->DLC = hexascii_to_halfbyte(str[9]);
        return 1;
    default:
        break;
  }
  return 0;
}




