/*
 * STM32G070 host uart: USART1, PC4 (TX, D1) / PC5 (RX, D0), 9600 8N1.
 * RM0454 26 (USART), 5.4 (RCC), 6.4 (GPIO)
 * Transmit is polled (print() in uart.h), receive is interrupt driven
 * (kernel isr uart_isr_handler, vector 27).
 */
#include "uart.h"
#include "rcc.h"
#include "lang.h"
#include "gpio/gpio.h"
#include "dma.h"

// USART1 kernel clock is PCLK after reset (RCC_CCIPR.USART1SEL = 00),
// which is HSI16 / 1 = 16 MHz
enum { UartKernelClock = 16000000, UartBaudrate = 9600 };

unsigned int* internal_rx_state;

/*
 * Fetch the kernel's rx state buffer (svc getIoBuffer = 9, parameter in r9).
 * Called once from bootstrap (privileged, msp) via setup_devices().
 */
static void get_io_buffer(unsigned int** buffer)
{
  __asm volatile (
    ".syntax unified\n"
    "movs r6, #9\n"
    "mov r9, %[buffer]\n"
    "svc 0\n"
    ".syntax divided\n"
    :: [buffer] "r" (buffer) : "r6", "r9", "memory"
  );
}

void init_uart(GpioObject_t* obj)
{
  get_io_buffer(&internal_rx_state);
  dma_init();

  // tx: PC4, AF1
  obj->port = 'C';
  obj->pin = 4;
  init_gpio(obj);
  into_af(obj, 1);
  set_otyper(obj, PushPull);
  set_moder(obj, AlternateFunctionMode);

  // rx: PC5, AF1, pull-up keeps the line idle if nothing is connected
  obj->pin = 5;
  into_af(obj, 1);
  set_pupdr(obj, PullUp);
  set_moder(obj, AlternateFunctionMode);

  WRITE_REGISTER(RCC_APBENR2, READ_REGISTER(RCC_APBENR2) | (1 << RCC_USART1EN));
  (void) READ_REGISTER(RCC_APBENR2);

  UartRegisterMap_t* uart = (UartRegisterMap_t*) Usart1Baseadress;

  // 8N1, oversampling 16, fifo disabled (reset values): BRR = f_ck / baud (RM0454 26.5.7)
  WRITE_REGISTER(&uart->cr1, 0);
  WRITE_REGISTER(&uart->brr, (UartKernelClock + UartBaudrate / 2) / UartBaudrate);
  WRITE_REGISTER(&uart->cr1, (1 << UART_TE) | (1 << UART_RE) | (1 << UART_RXNEIE));
  WRITE_REGISTER(&uart->cr1, READ_REGISTER(&uart->cr1) | (1 << UART_UE));

  // enable the usart1 interrupt in the nvic (ISER0)
  WRITE_REGISTER(0xE000E100, 1 << UsartHostIrqNumber);
}
