#ifndef DMA_H
#define DMA_H

#include "lang.h"
#include "dma_types.h"
#include "uart.h" // USART1_cr1 / USART1_cr3, used by the kernel dma isr

/*
 * RM0454 9 (DMA), 10 (DMAMUX). Used by the kernel to receive external tasks
 * from the host uart: DMA1 channel 1, DMAMUX channel 0 request USART1_RX (50).
 * The completion is handled by dma1_channel1_irq_handler (src/dma.c), the
 * kernel's F4 isr (os/src/irq/dma_isr.c, dma2 stream 5) is not used, it only
 * needs the constants below to compile.
 */
enum
{
  DmaHisrTeif5 = 9, // F4 layout, unused on g070
  DmaHisrTcif5 = 11, // F4 layout, unused on g070
};

enum { Dma1BaseAdress = 0x40020000, Dma2BaseAdress = 0x40020400, DmamuxBaseAdress = 0x40020800 };

// RM0454 9.6.7 DMA register map
enum
{
  DMA_ISR = Dma1BaseAdress + 0x00,
  DMA_IFCR = Dma1BaseAdress + 0x04,
};

typedef struct DmaChannelRegisterMap
{
  unsigned int ccr;   // 0x08 + 0x14 * (x - 1)
  unsigned int cndtr;
  unsigned int cpar;
  unsigned int cmar;
  unsigned int reserved;
} DmaChannelRegisterMap_t;

static inline __attribute__((always_inline)) DmaChannelRegisterMap_t* dma_get_channel(unsigned int channel)
{
  return (DmaChannelRegisterMap_t*) (Dma1BaseAdress + 0x08 + 0x14 * (channel - 1));
}

// DMA_CCRx
enum
{
  dmaCcrEn = 0,
  dmaCcrTcie = 1,
  dmaCcrTeie = 3,
  dmaCcrDir = 4,
  dmaCcrMinc = 7,
};

// DMA_ISR / DMA_IFCR, channel x: bit offset 4 * (x - 1)
enum { dmaGif = 0, dmaTcif = 1, dmaTeif = 3 };

enum { DmaUartChannel = 1, DmaUartIrqNumber = 9 };
enum { DmamuxReqUsart1Rx = 50 };

typedef enum DmaModes
{
  PeripherialToMemory = 0,
  MemoryToPeripherial,
  MemoryToMemory
} DmaModes_t;

// used for IR Handling later
typedef enum DmaJobType {
  DmaIsIdle = 0,
  DmaTransferedExternalTask,
  DmaHadTransferError,
  DmaWaitsForExternalTask,
  DmaWaitsForCurrentDateTime,
  DmaTransferedCurrentDateTime,
} DmaJobType_t;

typedef struct DmaTransferSpecifics
{
  unsigned int msize : 2, dir : 2, tcie : 1, htie : 1, minc : 1, pinc: 1, chsel : 3, ndtr : 16, stream_number : 4, : 1;
  unsigned int source_address;
  unsigned int destination_address;
  DmaJobType_t dma_job_type;
} DmaTransferSpecifics_t;

extern DmaTransferSpecifics_t dt;
extern DmaJobType_t dma_interrupt_action;

void dma_init(void);
void dma_transfer(DmaTransferSpecifics_t *dma_transfer_config, DmaModes_t dma_mode, SourcePeripherial_t source);

void DMA_setInitialConfig(DmaTransferSpecifics_t* config);
#endif
