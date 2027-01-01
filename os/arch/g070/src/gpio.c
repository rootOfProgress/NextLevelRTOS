/*
 * STM32G070 gpio, RM0454 6.4
 */
#include "gpio/gpio.h"
#include "rcc.h"

void gpio_set_registermap(GpioObject_t* t)
{
  unsigned int base;
  switch (t->port)
  {
  case 'A':
    base = GpioABase;
    break;
  case 'B':
    base = GpioBBase;
    break;
  case 'C':
    base = GpioCBase;
    break;
  case 'D':
    base = GpioDBase;
    break;
  case 'F':
    base = GpioFBase;
    break;
  default:
    base = GpioABase;
    break;
  }
  t->base_adress = (unsigned int*) base;
  t->gpio_regs = (GpioRegisters_t*) base;
}

void init_gpio(GpioObject_t* t)
{
  gpio_set_registermap(t);

  unsigned int port_index = (t->port == 'F') ? RCC_GPIOFEN : (unsigned int) (t->port - 'A');
  WRITE_REGISTER(RCC_IOPENR, READ_REGISTER(RCC_IOPENR) | (1 << port_index));
  // RM0454 5.2.17: dummy read after enabling a peripheral clock
  (void) READ_REGISTER(RCC_IOPENR);
}

void set_moder(GpioObject_t* t, ModerTypes_t moder)
{
  unsigned int v = READ_REGISTER(&t->gpio_regs->moder);
  v &= ~(0x3u << (t->pin * 2));
  v |= ((unsigned int) moder & 0x3) << (t->pin * 2);
  WRITE_REGISTER(&t->gpio_regs->moder, v);
}

void into_af(GpioObject_t* t, unsigned int af_number)
{
  volatile unsigned int* afr = (t->pin < 8) ? &t->gpio_regs->afrl : &t->gpio_regs->afrh;
  unsigned int shift = (t->pin % 8) * 4;
  unsigned int v = READ_REGISTER(afr);
  v &= ~(0xFu << shift);
  v |= (af_number & 0xF) << shift;
  WRITE_REGISTER(afr, v);
}

void set_otyper(GpioObject_t* t, OutputTypes_t otype)
{
  unsigned int v = READ_REGISTER(&t->gpio_regs->otyper);
  v &= ~(1u << t->pin);
  v |= ((unsigned int) otype & 0x1) << t->pin;
  WRITE_REGISTER(&t->gpio_regs->otyper, v);
}

void set_pupdr(GpioObject_t* t, PullTypes_t pull)
{
  unsigned int v = READ_REGISTER(&t->gpio_regs->pupdr);
  v &= ~(0x3u << (t->pin * 2));
  v |= ((unsigned int) pull & 0x3) << (t->pin * 2);
  WRITE_REGISTER(&t->gpio_regs->pupdr, v);
}

void set_speed(GpioObject_t* t, SpeedModes_t speed)
{
  unsigned int v = READ_REGISTER(&t->gpio_regs->ospeedr);
  v &= ~(0x3u << (t->pin * 2));
  v |= ((unsigned int) speed & 0x3) << (t->pin * 2);
  WRITE_REGISTER(&t->gpio_regs->ospeedr, v);
}

void toggle_output_pin(GpioObject_t* t)
{
  WRITE_REGISTER(&t->gpio_regs->odr, READ_REGISTER(&t->gpio_regs->odr) ^ (1u << t->pin));
}
