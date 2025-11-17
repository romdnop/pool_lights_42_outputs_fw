#include "utils.h"


uint8_t halfbyte_to_hexascii(uint8_t _halfbyte)
{
 _halfbyte &= 0x0F ;
 if(_halfbyte >= 10) return('A' + _halfbyte - 10) ; 
	else               return('0' + _halfbyte) ; 
}

uint8_t hexascii_to_halfbyte(uint8_t _ascii)
{
 if((_ascii >= '0') && (_ascii <= '9')) return(_ascii - 48) ; 
 if((_ascii >= 'a') && (_ascii <= 'f')) return(_ascii - 87) ; 
 if((_ascii >= 'A') && (_ascii <= 'F')) return(_ascii - 55) ; 
 return(0xFF)	;
}



void str_empty(uint8_t *buf, uint8_t len)
{
  uint8_t i;
  for(i=0;i<len;i++)
  {
    buf[i] = 0;
  }
}


uint8_t str_len(uint8_t *buf)
{
  uint8_t i=0;
  while((*buf))
  {
    buf++;
    i++;
  }
  return i;
}



uint8_t str_add(uint8_t *dest, uint8_t *source, uint8_t num)
{
  uint8_t i=0;
  for(i=0;i<num;i++)
  {
    dest[i] = source[i];
  }
  return 1;
}

