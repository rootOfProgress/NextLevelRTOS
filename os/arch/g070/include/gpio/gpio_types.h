#ifndef GPIO_TYPES_H
#define GPIO_TYPES_H

// RM0454 6.4.12 GPIO register map
typedef struct Gpio
{
  unsigned int moder;   //0x00
  unsigned int otyper;  //0x04
  unsigned int ospeedr; //0x08
  unsigned int pupdr;   //0x0c
  unsigned int idr;     //0x10
  unsigned int odr;     //0x14
  unsigned int bsrr;    //0x18
  unsigned int lckr;    //0x1c
  unsigned int afrl;    //0x20
  unsigned int afrh;    //0x24
  unsigned int brr;     //0x28
} GpioRegisters_t;

typedef enum SpeedModes
{
  Low,
  Medium,
  Fast,
  High,
} SpeedModes_t;

typedef enum PullTypes
{
  Nothing = 0,
  PullUp = 1,
  PullDown = 2,
} PullTypes_t;

typedef enum OutputTypes
{
  PushPull,
  OpenDrain,
} OutputTypes_t;

typedef enum ModerTypes
{
  InputMode,
  GeneralPurposeOutputMode,
  AlternateFunctionMode,
  AnalogMode,
} ModerTypes_t;

typedef struct GpioObject
{
  char port;
  unsigned int pin;
  unsigned int *base_adress;
  GpioRegisters_t *gpio_regs;
} GpioObject_t;

typedef struct GpioActions
{
  GpioObject_t *gpio_object;
} GpioActions_t;

#endif
