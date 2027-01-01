#ifndef GPIO_H
#define GPIO_H

#include "../lang.h"
#include "gpio_types.h"

// RM0454 Table 5, IOPORT bus
enum
{
  GpioABase = 0x50000000,
  GpioBBase = 0x50000400,
  GpioCBase = 0x50000800,
  GpioDBase = 0x50000C00,
  GpioFBase = 0x50001400,
};

#define INPUT 0b00
#define GENERALPURPOSEOUTPUT 0b01
#define ALTERNATE 0b10
#define ANALOG 0b11

/*
 * Usage: set port ('A' - 'F') and pin, call init_gpio() (enables the port
 * clock and sets up gpio_regs), then configure. Note: after reset all g0 pins
 * are in analog mode.
 */
void init_gpio(GpioObject_t*);
void gpio_set_registermap(GpioObject_t* t);
void set_otyper(GpioObject_t*, OutputTypes_t);
void set_moder(GpioObject_t*, ModerTypes_t);
void into_af(GpioObject_t*, unsigned int);
void toggle_output_pin(GpioObject_t*);
void set_pupdr(GpioObject_t*, PullTypes_t);
void set_speed(GpioObject_t*, SpeedModes_t);

static inline __attribute__((always_inline)) void set_pin_on(GpioObject_t* gpio)
{
  WRITE_REGISTER(&gpio->gpio_regs->bsrr, 1 << gpio->pin);
}

static inline __attribute__((always_inline)) void set_pin_off(GpioObject_t* gpio)
{
  WRITE_REGISTER(&gpio->gpio_regs->brr, 1 << gpio->pin);
}

static inline __attribute__((always_inline)) void set_pin_bulk(GpioObject_t* gpio, unsigned int mask)
{
  WRITE_REGISTER(&gpio->gpio_regs->odr, mask);
}

static inline __attribute__((always_inline)) unsigned int read_pin(GpioObject_t* gpio)
{
  return READ_REGISTER(&gpio->gpio_regs->idr) & (1 << gpio->pin);
}

#endif
