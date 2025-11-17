#ifndef _UTILS_H
#define _UTILS_H
#include "stm32f0xx.h"

uint8_t hexascii_to_halfbyte(uint8_t);
uint8_t halfbyte_to_hexascii(uint8_t);
void str_empty(uint8_t *, uint8_t);
uint8_t str_len(uint8_t *buf);
uint8_t str_add(uint8_t *dest, uint8_t *source, uint8_t num);

#endif