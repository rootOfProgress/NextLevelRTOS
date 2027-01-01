/*
 * STM32G070 crc unit (RM0454 13)
 */
#include "crc.h"
#include "rcc.h"
#include "lang.h"

enum { RCC_AHBENR = RccBaseAdress + 0x38, RCC_CRCEN = 12 }; // RM0454 5.4.13

void crc_activate(void)
{
  WRITE_REGISTER(RCC_AHBENR, READ_REGISTER(RCC_AHBENR) | (1 << RCC_CRCEN));
  (void) READ_REGISTER(RCC_AHBENR);
}

void crc_reset(void)
{
  crc_activate();
  WRITE_REGISTER(&((CrcRegisterMap_t*) CrcBaseAdress)->cr, 1);
}

unsigned int crc_read(void)
{
  return READ_REGISTER(&((CrcRegisterMap_t*) CrcBaseAdress)->dr);
}

void crc_feed(unsigned int data)
{
  WRITE_REGISTER(&((CrcRegisterMap_t*) CrcBaseAdress)->dr, data);
}

void crc_store_temp(char data)
{
  WRITE_REGISTER(&((CrcRegisterMap_t*) CrcBaseAdress)->idr, data);
}
