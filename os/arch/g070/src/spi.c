/*
 * STM32G070 SPI1 master (RM0454 27), same interface as the f401 driver:
 * spi_read / spi_write transfer length + 1 bytes (command byte + payload),
 * spi_read stores the bytes received after the command byte.
 */
#include "spi.h"
#include "gpio/gpio.h"
#include "rcc.h"
#include "lang.h"

enum { RCC_SPI1EN = 12 }; // RCC_APBENR2, RM0454 5.4.15

static GpioObject_t spi_csn;

static void init_spi_gpio(void)
{
  GpioObject_t obj;

  obj.port = 'A';
  init_gpio(&obj);

  // sck PA5, miso PA6, mosi PA7: AF0
  for (unsigned int pin = 5; pin <= 7; pin++)
  {
    obj.pin = pin;
    set_otyper(&obj, PushPull);
    set_pupdr(&obj, pin == 6 ? PullUp : Nothing);
    set_speed(&obj, High);
    into_af(&obj, 0);
    set_moder(&obj, AlternateFunctionMode);
  }

  // csn PB0, idle high
  spi_csn.port = 'B';
  spi_csn.pin = 0;
  init_gpio(&spi_csn);
  set_pin_on(&spi_csn);
  set_otyper(&spi_csn, PushPull);
  set_speed(&spi_csn, High);
  set_moder(&spi_csn, GeneralPurposeOutputMode);

  // ce, idle low
  obj.port = NRF_CE_PORT;
  obj.pin = NRF_CE_PIN;
  init_gpio(&obj);
  set_pin_off(&obj);
  set_pupdr(&obj, PullDown);
  set_moder(&obj, GeneralPurposeOutputMode);

  // irq PC7, active low input
  obj.port = 'C';
  obj.pin = 7;
  init_gpio(&obj);
  set_pupdr(&obj, PullUp);
  set_moder(&obj, InputMode);
}

void init_spi(void)
{
  SpiRegisterMap_t* spi = (SpiRegisterMap_t*) Spi1BaseAdress;

  init_spi_gpio();

  WRITE_REGISTER(RCC_APBENR2, READ_REGISTER(RCC_APBENR2) | (1 << RCC_SPI1EN));
  (void) READ_REGISTER(RCC_APBENR2);

  // master, fpclk / 32 = 500 kHz at 16 MHz, mode 0, msb first, software nss
  WRITE_REGISTER(&spi->cr1, 0);
  WRITE_REGISTER(&spi->cr1, (4 << BR) | (1 << MSTR) | (1 << SSM) | (1 << SSI));
  // 8 bit frames, rxne at 8 bit fifo level
  WRITE_REGISTER(&spi->cr2, (7 << DS) | (1 << FRXTH));
  WRITE_REGISTER(&spi->cr1, READ_REGISTER(&spi->cr1) | (1 << SPE));
}

static char spi_transfer_byte(SpiRegisterMap_t* spi, char out)
{
  while (!(READ_REGISTER(&spi->sr) & (1 << SPI_TXE))) {}
  *((volatile unsigned char*) &spi->dr) = (unsigned char) out;
  while (!(READ_REGISTER(&spi->sr) & (1 << RXNE))) {}
  return (char) *((volatile unsigned char*) &spi->dr);
}

static void spi_transfer(char *data, unsigned int length, char *receive_buffer)
{
  SpiRegisterMap_t* spi = (SpiRegisterMap_t*) Spi1BaseAdress;

  set_pin_off(&spi_csn);

  for (unsigned int t = 0; t <= length; t++)
  {
    char in = spi_transfer_byte(spi, data[t]);
    if (receive_buffer && t != 0)
    {
      receive_buffer[t - 1] = in;
    }
  }

  while (READ_REGISTER(&spi->sr) & (1 << BSY)) {}
  set_pin_on(&spi_csn);
}

void spi_read(char *data, unsigned int length, char *receive_buffer)
{
  spi_transfer(data, length, receive_buffer);
}

void spi_write(char *data, unsigned int length)
{
  spi_transfer(data, length, (char*) 0);
}

void spi_write_single(char data)
{
  spi_transfer(&data, 0, (char*) 0);
}
