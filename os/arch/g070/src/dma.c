/*
 * STM32G070 dma: receive external tasks from the host uart (USART1) into ram.
 * RM0454 9 (DMA), 10 (DMAMUX)
 */
#include "dma.h"
#include "rcc.h"
#include "uart.h"
#include "lang.h"

DmaJobType_t dma_interrupt_action;

enum { RCC_DMA1EN = 0 };     // RCC_AHBENR (0x38), RM0454 5.4.13
enum { UART_DMAR = 6 };      // USART_CR3

void dma_init(void)
{
  dma_interrupt_action = DmaIsIdle;

  WRITE_REGISTER(RccBaseAdress + 0x38, READ_REGISTER(RccBaseAdress + 0x38) | (1 << RCC_DMA1EN));
  (void) READ_REGISTER(RccBaseAdress + 0x38);

  // DMAMUX channel 0 drives DMA1 channel 1: USART1_RX
  WRITE_REGISTER(DmamuxBaseAdress + 0x04 * (DmaUartChannel - 1), DmamuxReqUsart1Rx);

  WRITE_REGISTER(0xE000E100, 1 << DmaUartIrqNumber); // NVIC ISER0
}

void DMA_setInitialConfig(DmaTransferSpecifics_t* config)
{
  config->minc = 1;
  config->tcie = 1;
  config->stream_number = DmaUartChannel;
}

void dma_transfer(DmaTransferSpecifics_t *dma_transfer_config, DmaModes_t dma_mode, SourcePeripherial_t source)
{
  // only peripheral (uart) to memory is used by the kernel
  if (dma_mode != PeripherialToMemory || source != UART)
  {
    return;
  }

  DmaChannelRegisterMap_t* channel = dma_get_channel(DmaUartChannel);

  WRITE_REGISTER(&channel->ccr, 0);
  WRITE_REGISTER(DMA_IFCR, 0xF << (4 * (DmaUartChannel - 1)));

  dma_transfer_config->source_address = USART1_rdr;
  WRITE_REGISTER(&channel->cpar, dma_transfer_config->source_address);
  WRITE_REGISTER(&channel->cmar, dma_transfer_config->destination_address);
  WRITE_REGISTER(&channel->cndtr, dma_transfer_config->ndtr);

  // uart rx goes to the dma now instead of the rx interrupt
  WRITE_REGISTER(USART1_cr1, READ_REGISTER(USART1_cr1) & ~(1 << UART_RXNEIE));
  WRITE_REGISTER(USART1_icr, 1 << UART_ORECF);
  WRITE_REGISTER(USART1_cr3, READ_REGISTER(USART1_cr3) | (1 << UART_DMAR));

  // 8 bit peripheral / memory size (reset value), peripheral to memory
  WRITE_REGISTER(&channel->ccr,
                 (dma_transfer_config->minc << dmaCcrMinc) |
                 (dma_transfer_config->tcie << dmaCcrTcie) |
                 (1 << dmaCcrTeie));
  WRITE_REGISTER(&channel->ccr, READ_REGISTER(&channel->ccr) | (1 << dmaCcrEn));
}

/*
 * DMA1 channel 1 isr, vector 9 (overrides the weak default in vectors.c).
 * Same state transitions as the kernel's F4 isr (os/src/irq/dma_isr.c).
 */
void dma1_channel1_irq_handler(void)
{
  unsigned int shift = 4 * (DmaUartChannel - 1);
  unsigned int isr = READ_REGISTER(DMA_ISR) >> shift;

  if (isr & (1 << dmaTeif))
  {
    dma_interrupt_action = DmaHadTransferError;
  }
  else if (isr & (1 << dmaTcif))
  {
    switch (dma_interrupt_action)
    {
    case DmaWaitsForExternalTask:
      dma_interrupt_action = DmaTransferedExternalTask;
      break;
    case DmaWaitsForCurrentDateTime:
      dma_interrupt_action = DmaTransferedCurrentDateTime;
      break;
    default:
      break;
    }
  }

  WRITE_REGISTER(DMA_IFCR, 0xF << shift);
  WRITE_REGISTER(&dma_get_channel(DmaUartChannel)->ccr, 0);

  // back to interrupt driven reception
  WRITE_REGISTER(USART1_cr3, READ_REGISTER(USART1_cr3) & ~(1 << UART_DMAR));
  WRITE_REGISTER(USART1_icr, 1 << UART_ORECF);
  WRITE_REGISTER(USART1_cr1, READ_REGISTER(USART1_cr1) | (1 << UART_RXNEIE));
}
