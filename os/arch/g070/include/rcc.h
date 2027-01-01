#ifndef RCC_H
#define RCC_H

// RM0454 5.4 RCC registers, base: Table 5
enum { RccBaseAdress = 0x40021000 };

enum
{
  RCC_IOPENR = RccBaseAdress + 0x34,  // 5.4.12
  RCC_APBENR1 = RccBaseAdress + 0x3C, // 5.4.14
  RCC_APBENR2 = RccBaseAdress + 0x40, // 5.4.15
  RCC_CCIPR = RccBaseAdress + 0x54,   // 5.4.20
};

// RCC_IOPENR
enum
{
  RCC_GPIOAEN = 0,
  RCC_GPIOBEN = 1,
  RCC_GPIOCEN = 2,
  RCC_GPIODEN = 3,
  RCC_GPIOFEN = 5,
};

// RCC_APBENR1
enum { RCC_USART2EN = 17 };

// RCC_APBENR2
enum { RCC_USART1EN = 14 };

#endif
