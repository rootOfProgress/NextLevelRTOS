/*
 * STM32G070 timers (see tim2_5.h for the mapping of the kernel timer numbers)
 *  - TIM3 (RM0454 16): task_sleep()
 *  - TIM16 (RM0454 19): global 1 usec counter, extended to 32 bit in software
 */
#include "tim2_5.h"
#include "rcc.h"
#include "lang.h"

enum { RCC_TIM3EN = 1 };      // RCC_APBENR1, RM0454 5.4.14
enum { RCC_TIM16EN = 17 };    // RCC_APBENR2, RM0454 5.4.15
enum { Tim3IrqNumber = 16, Tim16IrqNumber = 21 };  // RM0454 Table 45
enum { UIF = 0, UIE = 0 };    // TIMx_SR / TIMx_DIER

// upper 16 bit of the global counter (TIM16 overflows)
static volatile unsigned int global_counter_overflows;

static timer25RegisterMap_t* get_timer(unsigned int tim_nr)
{
  return (timer25RegisterMap_t*) get_timx_base(tim_nr);
}

void timer_start(unsigned int tim_nr)
{
  timer25RegisterMap_t* tim = get_timer(tim_nr);
  if (tim)
  {
    WRITE_REGISTER(&tim->cr1, READ_REGISTER(&tim->cr1) | (1 << CEN));
  }
}

void timer_stop(unsigned int tim_nr)
{
  timer25RegisterMap_t* tim = get_timer(tim_nr);
  if (tim)
  {
    WRITE_REGISTER(&tim->cr1, READ_REGISTER(&tim->cr1) & ~(1 << CEN));
  }
}

unsigned int timer_get_prescaler(UNUSED unsigned int tim_nr, unsigned int cycle_length)
{
  // cycle_length: duration of one count in usec
  return (ahbFrequency / 1000000) * cycle_length - 1;
}

void set_prescaler(unsigned int tim_nr, unsigned int psc_value)
{
  timer25RegisterMap_t* tim = get_timer(tim_nr);
  if (tim)
  {
    WRITE_REGISTER(&tim->psc, psc_value & 0xFFFF);
  }
}

void set_ccr(unsigned int tim_nr, unsigned int ccr_value, unsigned int ccr_nr)
{
  timer25RegisterMap_t* tim = get_timer(tim_nr);
  if (!tim)
  {
    return;
  }

  // 16 bit timer: compare values wrap around like the counter
  ccr_value &= 0xFFFF;
  switch (ccr_nr)
  {
  case 1:
    WRITE_REGISTER(&tim->ccr1, ccr_value);
    break;
  case 2:
    WRITE_REGISTER(&tim->ccr2, ccr_value);
    break;
  case 3:
    WRITE_REGISTER(&tim->ccr3, ccr_value);
    break;
  case 4:
    WRITE_REGISTER(&tim->ccr4, ccr_value);
    break;
  default:
    break;
  }
}

/*
 * @param ccr compare values for channel 1 - 4 (ccr[0] - ccr[3])
 */
void timer_init(unsigned int tim_nr, unsigned int *ccr, unsigned int cycle_length)
{
  timer25RegisterMap_t* tim = get_timer(tim_nr);
  if (!tim)
  {
    return;
  }

  if (tim_nr == 2)
  {
    WRITE_REGISTER(RCC_APBENR2, READ_REGISTER(RCC_APBENR2) | (1 << RCC_TIM16EN));
    (void) READ_REGISTER(RCC_APBENR2);
  }
  else
  {
    WRITE_REGISTER(RCC_APBENR1, READ_REGISTER(RCC_APBENR1) | (1 << RCC_TIM3EN));
    (void) READ_REGISTER(RCC_APBENR1);
  }

  WRITE_REGISTER(&tim->cr1, 0);
  WRITE_REGISTER(&tim->arr, 0xFFFF);
  set_prescaler(tim_nr, timer_get_prescaler(tim_nr, cycle_length));
  for (unsigned int i = 0; i < 4; i++)
  {
    set_ccr(tim_nr, ccr[i], i + 1);
  }

  // load the prescaler (update event), without raising an update interrupt
  WRITE_REGISTER(&tim->egr, 1);
  WRITE_REGISTER(&tim->sr, 0);

  if (tim_nr == 2)
  {
    // TIM16 has no compare channels used by the kernel, only the overflow
    global_counter_overflows = 0;
    WRITE_REGISTER(&tim->dier, 1 << UIE);
    WRITE_REGISTER(0xE000E100, 1 << Tim16IrqNumber); // NVIC ISER0
  }
  else
  {
    WRITE_REGISTER(0xE000E100, 1 << Tim3IrqNumber); // NVIC ISER0
  }
}

// TIM16 update (overflow) interrupt, vector 21 (overrides the weak default)
void tim16_irq_handler(void)
{
  timer25RegisterMap_t* tim = get_timer(2);
  if (READ_REGISTER(&tim->sr) & (1 << UIF))
  {
    WRITE_REGISTER(&tim->sr, ~(1u << UIF));
    global_counter_overflows++;
  }
}

unsigned int timer_read_global_counter(void)
{
  timer25RegisterMap_t* tim = get_timer(2);
  unsigned int high;
  unsigned int low;
  unsigned int high_again;

  do
  {
    high = global_counter_overflows;
    low = READ_REGISTER(&tim->cnt) & 0xFFFF;
    high_again = global_counter_overflows;
  }
  while (high != high_again);

  // overflow happened, but its interrupt is not handled yet (interrupts
  // masked or called from an isr): the low part already wrapped around
  if ((READ_REGISTER(&tim->sr) & (1 << UIF)) && low < 0x8000)
  {
    high++;
  }

  return (high << 16) | low;
}

void timer_flush_global_counter(void)
{
  timer25RegisterMap_t* tim = get_timer(2);
  WRITE_REGISTER(&tim->cnt, 0);
  global_counter_overflows = 0;
}

void set_udis(unsigned int tim_nr)
{
  timer25RegisterMap_t* tim = get_timer(tim_nr);
  if (tim)
  {
    WRITE_REGISTER(&tim->cr1, READ_REGISTER(&tim->cr1) | (1 << UDIS));
  }
}

void enable_ccx_ir(unsigned int tim_nr, unsigned int ccx)
{
  timer25RegisterMap_t* tim = get_timer(tim_nr);
  if (tim && tim_nr == 3 && ccx >= 1 && ccx <= 4)
  {
    WRITE_REGISTER(&tim->dier, READ_REGISTER(&tim->dier) | (1 << ccx)); // CCxIE
  }
}

unsigned int timer_get_sr(unsigned int tim_nr)
{
  timer25RegisterMap_t* tim = get_timer(tim_nr);
  return tim ? READ_REGISTER(&tim->sr) : 0;
}

// status flags are rc_w0: writing 0 clears, writing 1 keeps
void timer_set_sr(unsigned int tim_nr, unsigned int updated_value)
{
  timer25RegisterMap_t* tim = get_timer(tim_nr);
  if (tim)
  {
    WRITE_REGISTER(&tim->sr, updated_value);
  }
}

void timer_set_arr(unsigned int tim_nr, unsigned int arr)
{
  timer25RegisterMap_t* tim = get_timer(tim_nr);
  if (tim)
  {
    WRITE_REGISTER(&tim->arr, arr & 0xFFFF);
  }
}

// @todo g070: pwm not implemented
void timer_pwm_init(UNUSED unsigned int tim_nr) {}
