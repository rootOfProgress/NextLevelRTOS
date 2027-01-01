#ifndef UART_H
#define UART_H
#include "gpio/gpio.h"

/*
 * Host communication: USART1 on the arduino header of the NUCLEO-G070RB,
 * D0 = PC5 (USART1_RX), D1 = PC4 (USART1_TX), AF1. 9600 8N1, like the F4
 * targets (rtosHealthStandalone).
 * RM0454 Table 5: USART1 0x4001 3800
 *
 * (The ST-LINK virtual com port would be USART2 on PA2/PA3.)
 */
enum { Usart1Baseadress = 0x40013800 };
enum { UsartHostIrqNumber = 27 }; // RM0454 Table 45: USART1

#define TC 6
#define TXE 7
#define USART1_sr  (Usart1Baseadress + 0x1C) // USART_ISR
#define USART1_cr1 (Usart1Baseadress + 0x00)
#define USART1_cr3 (Usart1Baseadress + 0x08)
#define USART1_icr (Usart1Baseadress + 0x20)
#define USART1_rdr (Usart1Baseadress + 0x24)
#define USART1_tdr (Usart1Baseadress + 0x28)

// RM0454 26.8.10 USART_ISR (FIFO disabled)
enum UartStatusBits
{
  UART_ORE = 3,  //<! Overrun Error
  UART_RXNE = 5, //<! Receive Register Not Empty
};

// RM0454 26.8.1 USART_CR1 (FIFO disabled)
enum UartControlBits
{
  UART_UE = 0,
  UART_RE = 2,
  UART_TE = 3,
  UART_RXNEIE = 5,
};

// RM0454 26.8.11 USART_ICR
enum { UART_ORECF = 3 };

// RM0454 26.8.15 USART register map
typedef struct UartRegisterMap
{
  unsigned int cr1;   // 0x00
  unsigned int cr2;   // 0x04
  unsigned int cr3;   // 0x08
  unsigned int brr;   // 0x0c
  unsigned int gtpr;  // 0x10
  unsigned int rtor;  // 0x14
  unsigned int rqr;   // 0x18
  unsigned int isr;   // 0x1c
  unsigned int icr;   // 0x20
  unsigned int rdr;   // 0x24
  unsigned int tdr;   // 0x28
  unsigned int presc; // 0x2c
} UartRegisterMap_t;

void init_uart(GpioObject_t*);
extern unsigned int* internal_rx_state;

/*
 * Reading RDR clears RXNE. Unlike the F4, the g0 does not clear an overrun
 * (ORE) by reading the data register: it is cleared explicitly here, otherwise
 * the rx interrupt would fire forever (kernel isr: os/src/irq/uart_isr.c).
 */
static inline __attribute__((always_inline)) unsigned int read_data_register(void)
{
  unsigned int data = READ_REGISTER(USART1_rdr) & 0xFF;
  WRITE_REGISTER(USART1_icr, 1 << UART_ORECF);
  return data;
}

// blocking, polled transmit
static inline __attribute__((always_inline)) void print(char* src, unsigned int length)
{
  for (unsigned int i = 0; i < length; i++)
  {
    while (!(READ_REGISTER(USART1_sr) & (1 << TXE)));
    WRITE_REGISTER(USART1_tdr, (unsigned char) *src);
    src++;
  }
  while (!(READ_REGISTER(USART1_sr) & (1 << TC)));
}

#endif
