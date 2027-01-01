#ifndef TIM2_5_H
#define TIM2_5_H

#include "lang.h"

/*
 * General purpose timers. The g070 has no TIM2 (RM0454 Table 5), available are
 * TIM1, TIM3, TIM6, TIM7, TIM14, TIM15, TIM16, TIM17. TIM3 has the same
 * register layout as the F4 TIM2-5 (RM0454 16.4.26).
 *
 * Kernel timer numbers on the g070:
 *  - 3 (TimerForTaskSleep): TIM3, 16 bit, task_sleep() via compare channel 2,
 *    isr tim3_isr_handler.
 *  - 2 (TimerForGlobalCounting, 1 usec): there is no TIM2, mapped to TIM16
 *    (16 bit). The upper 16 bit are counted in software by the TIM16 update
 *    interrupt, timer_read_counter(2) returns the combined 32 bit value.
 * Calls for other timer numbers are ignored, their counter reads as 0.
 */
enum
{
  tim1Base = 0x40012C00,
  tim3Base = 0x40000400,
  tim6Base = 0x40001000,
  tim7Base = 0x40001400,
  tim14Base = 0x40002000,
  tim15Base = 0x40014000,
  tim16Base = 0x40014400,
  tim17Base = 0x40014800,
};

enum
{
  CC1IF = 1,
  CC2IF,
  CC3IF,
  CC4IF,
};

// HSI16 after reset
enum { ahbFrequency = 16000000 };

#define CEN 0
#define UDIS 1
#define DIR 4

typedef struct timer25RegisterMap
{
  unsigned int cr1; // 0x00
  unsigned int cr2; // 0x04
  unsigned int smcr; // 0x08
  unsigned int dier; // 0x0c
  unsigned int sr; // 0x10
  unsigned int egr; // 0x14
  unsigned int ccmr1; // 0x18
  unsigned int ccmr2; // 0x1c
  unsigned int ccer; // 0x20
  unsigned int cnt; // 0x24
  unsigned int psc; // 0x28
  unsigned int arr; // 0x2c
  unsigned int reserverd; // 0x30
  unsigned int ccr1; // 0x34
  unsigned int ccr2; // 0x38
  unsigned int ccr3; // 0x3c
  unsigned int ccr4; // 0x40
  unsigned int reserverd1; // 0x44
  unsigned int dcr; // 0x48
  unsigned int dmar; // 0x4c
} timer25RegisterMap_t;

typedef struct timerConfiguration
{
  unsigned int tim_nr;
  timer25RegisterMap_t *tim_registermap;
} timerConfiguration_t;

static inline __attribute__((always_inline)) unsigned int get_timx_base(unsigned int tim_nr)
{
  switch (tim_nr)
  {
  case 2:
    return tim16Base;
  case 3:
    return tim3Base;
  default:
    return 0;
  }
}

// 32 bit value of the software extended TIM16 (kernel timer 2), see tim.c
unsigned int timer_read_global_counter(void);
void timer_flush_global_counter(void);

static inline unsigned int timer_read_counter(unsigned int tim_nr)
{
  if (tim_nr == 2)
  {
    return timer_read_global_counter();
  }

  unsigned int tim_base = get_timx_base(tim_nr);
  if (!tim_base)
  {
    return 0;
  }
  return READ_REGISTER(&((timer25RegisterMap_t*) tim_base)->cnt);
}

void timer_start(unsigned int);
void timer_stop(unsigned int);

/*
 *
 * @param tim_nr number of timer
 * @param cycle_length duration of 1 cnt value, given in microseconds
 * @param ccr*
 */
void timer_init(unsigned int tim_nr, unsigned int *ccr, unsigned int cycle_length);

/*
 *
 * @tim_nr number of timer
 * @param cycle_length of 1 cnt value, given in microseconds
 *
 */
unsigned int timer_get_prescaler(unsigned int tim_nr, unsigned int cycle_length);

static inline __attribute__((always_inline)) void timer_flush_counter(unsigned int tim_nr)
{
  if (tim_nr == 2)
  {
    timer_flush_global_counter();
    return;
  }

  unsigned int tim_base = get_timx_base(tim_nr);
  if (tim_base)
  {
    WRITE_REGISTER(&((timer25RegisterMap_t*) tim_base)->cnt, 0);
  }
}

void set_ccr(unsigned int, unsigned int, unsigned int);
void set_prescaler(unsigned int, unsigned int);
void set_udis(unsigned int);
void enable_ccx_ir(unsigned int, unsigned int);
unsigned int timer_get_sr(unsigned int);
void timer_set_sr(unsigned int, unsigned int);
void timer_pwm_init(unsigned int tim_nr);
void timer_set_arr(unsigned int tim_nr, unsigned int arr);
#endif
