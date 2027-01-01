#ifndef SPI_H
#define SPI_H

/*
 * STM32G070 SPI1 (RM0454 27), master, mode 0, 8 bit frames.
 *
 * Board wiring (Nucleo-G070RB arduino header) for the nrf24l01:
 *   SCK  D13 PA5 (AF0)     MISO D12 PA6 (AF0)     MOSI D11 PA7 (AF0)
 *   CSN  D10 PB0 (gpio, driven by spi_read / spi_write)
 *   IRQ  D9  PC7 (input, not used by the driver yet)
 *   CE       PC9 (gpio)
 */
enum { Spi1BaseAdress = 0x40013000 };

// nrf24l01 chip enable, used by packages/lib/nrf2401 (default there: PA5, f401)
#define NRF_CE_PORT 'C'
#define NRF_CE_PIN 9

// SPIx_CR1
#define CPHA 0
#define CPOL_NONHAL 1
#define MSTR 2
#define BR 3
#define SPE 6
#define LSBFIRST 7
#define SSI 8
#define SSM 9
// SPIx_CR2
#define SSOE 2
#define DS 8
#define FRXTH 12
// SPIx_SR
#define RXNE 0
#define SPI_TXE 1
#define BSY 7

typedef struct
{
  unsigned int cr1;     // 0x00
  unsigned int cr2;     // 0x04
  unsigned int sr;      // 0x08
  unsigned int dr;      // 0x0C, accessed 8 bit wide (data packing!)
  unsigned int crcpr;
  unsigned int rxcrcr;
  unsigned int txcrcr;
  unsigned int i2scfgr;
  unsigned int i2spr;
} SpiRegisterMap_t;

void init_spi(void);
void spi_write_single(char);
void spi_read(char *data, unsigned int length, char *receive_buffer);
void spi_write(char *data, unsigned int length);

#endif
