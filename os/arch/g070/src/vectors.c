/*
 * STM32G070 vector table, RM0454 11.3 Table 45.
 *
 * Cortex-M0+: 16 system exception entries + 32 device interrupts. There are no
 * MemManage / BusFault / UsageFault exceptions, all faults escalate to the
 * HardFault.
 *
 * Device interrupts without a kernel handler go to g070_default_handler. They
 * are weak aliases, so a hal implementation can provide them by just defining
 * a function with the same name.
 */
#include "lang.h"

extern void bootstrap(void);
extern void nmi_handler(void);
extern void hardfault_handler(void);
extern void svcall_isr(void);
extern void pendsv_isr(void);
extern void systick_isr(void);
extern void tim3_isr_handler(void);
extern void adc_isr_handler(void);
extern void uart_isr_handler(void);
extern unsigned int stack_top;

void g070_default_handler(void)
{
  while (1)
  {}
}

#define G070_WEAK_IRQ(name) void name(void) __attribute__((weak, alias("g070_default_handler")))

G070_WEAK_IRQ(wwdg_irq_handler);
G070_WEAK_IRQ(rtc_tamp_irq_handler);
G070_WEAK_IRQ(flash_irq_handler);
G070_WEAK_IRQ(rcc_irq_handler);
G070_WEAK_IRQ(exti0_1_irq_handler);
G070_WEAK_IRQ(exti2_3_irq_handler);
G070_WEAK_IRQ(exti4_15_irq_handler);
G070_WEAK_IRQ(dma1_channel1_irq_handler);
G070_WEAK_IRQ(dma1_channel2_3_irq_handler);
G070_WEAK_IRQ(dma1_channel4_7_dmamux_irq_handler);
G070_WEAK_IRQ(tim1_brk_up_trg_com_irq_handler);
G070_WEAK_IRQ(tim1_cc_irq_handler);
G070_WEAK_IRQ(tim6_irq_handler);
G070_WEAK_IRQ(tim7_irq_handler);
G070_WEAK_IRQ(tim14_irq_handler);
G070_WEAK_IRQ(tim15_irq_handler);
G070_WEAK_IRQ(tim16_irq_handler);
G070_WEAK_IRQ(tim17_irq_handler);
G070_WEAK_IRQ(i2c1_irq_handler);
G070_WEAK_IRQ(i2c2_irq_handler);
G070_WEAK_IRQ(spi1_irq_handler);
G070_WEAK_IRQ(spi2_irq_handler);
G070_WEAK_IRQ(usart2_irq_handler);
G070_WEAK_IRQ(usart3_4_irq_handler);

__attribute__((section(".isr_vector"), used))
void (* const isr_vectors[16 + 32])(void) =
{
  (void (*)(void)) &stack_top,       // 0x00 initial msp
  bootstrap,                         // 0x04 reset
  nmi_handler,                       // 0x08 NMI
  hardfault_handler,                 // 0x0C HardFault
  NULL,                              // 0x10 reserved
  NULL,                              // 0x14 reserved
  NULL,                              // 0x18 reserved
  NULL,                              // 0x1C reserved
  NULL,                              // 0x20 reserved
  NULL,                              // 0x24 reserved
  NULL,                              // 0x28 reserved
  svcall_isr,                        // 0x2C SVCall
  NULL,                              // 0x30 reserved
  NULL,                              // 0x34 reserved
  pendsv_isr,                        // 0x38 PendSV
  systick_isr,                       // 0x3C SysTick

  wwdg_irq_handler,                  //  0 WWDG
  NULL,                              //  1 reserved
  rtc_tamp_irq_handler,              //  2 RTC / TAMP
  flash_irq_handler,                 //  3 FLASH
  rcc_irq_handler,                   //  4 RCC
  exti0_1_irq_handler,               //  5 EXTI0_1
  exti2_3_irq_handler,               //  6 EXTI2_3
  exti4_15_irq_handler,              //  7 EXTI4_15
  NULL,                              //  8 reserved
  dma1_channel1_irq_handler,         //  9 DMA1_Channel1
  dma1_channel2_3_irq_handler,       // 10 DMA1_Channel2_3
  dma1_channel4_7_dmamux_irq_handler,// 11 DMA1_Channel4_5_6_7 / DMAMUX
  adc_isr_handler,                   // 12 ADC
  tim1_brk_up_trg_com_irq_handler,   // 13 TIM1_BRK_UP_TRG_COM
  tim1_cc_irq_handler,               // 14 TIM1_CC
  NULL,                              // 15 reserved
  tim3_isr_handler,                  // 16 TIM3 (kernel: TimerForTaskSleep)
  tim6_irq_handler,                  // 17 TIM6
  tim7_irq_handler,                  // 18 TIM7
  tim14_irq_handler,                 // 19 TIM14
  tim15_irq_handler,                 // 20 TIM15
  tim16_irq_handler,                 // 21 TIM16
  tim17_irq_handler,                 // 22 TIM17
  i2c1_irq_handler,                  // 23 I2C1
  i2c2_irq_handler,                  // 24 I2C2
  spi1_irq_handler,                  // 25 SPI1
  spi2_irq_handler,                  // 26 SPI2
  uart_isr_handler,                  // 27 USART1 (host uart, kernel isr)
  usart2_irq_handler,                // 28 USART2 (st-link vcp on NUCLEO-G070RB)
  usart3_4_irq_handler,              // 29 USART3 / USART4
  NULL,                              // 30 reserved
  NULL,                              // 31 reserved
};
