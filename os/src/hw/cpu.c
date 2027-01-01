#include "hw/cpu.h"
#include "lang.h"

// CpuSCB_t *CpuSystemControlBlock = (CpuSCB_t*) CPU_SCB_BASEADRESS;


void init_systick(unsigned int period)
{
  unsigned int cycles_until_zero = period * 8000;

  SystickRegisters_t* stk = (SystickRegisters_t*) STK;

  // Setze den Reload-Wert für die gewünschte Periode
  WRITE_REGISTER(&stk->load, cycles_until_zero & 0x00FFFFFF);

  // Setze den aktuellen Wert auf 0, um den Timer zu starten
  WRITE_REGISTER(&stk->val, 0);

  // Konfiguriere und aktiviere SysTick: Prozessortakt, Interrupt und Enable
  WRITE_REGISTER(&stk->ctrl, 0b111);
}

unsigned int calculate_nvic_target_register(unsigned int nvic_number, NvicType_t nvic_type)
{
  unsigned int nvic_register_block = nvic_number / 32;
  unsigned int nvic_register_base;
  switch (nvic_type)
  {
  case NVIC_ENABLE:
    nvic_register_base = CPU_NVIC_ISER_BASE;
    break;
  case NVIC_CLEAR:
    nvic_register_base = CPU_NVIC_ICER_BASE;
    break;
  case NVIC_SET_PENDING:
    nvic_register_base = CPU_NVIC_ISPR_BASE;
    break;
  case NVIC_CLEAR_PENDING:
    nvic_register_base = CPU_NVIC_ICPR_BASE;
    break;
  case NVIC_IS_ACTIVE:
    nvic_register_base = CPU_NVIC_IABR_BASE;
    break;
  default:
    nvic_register_base = CPU_NVIC_ISER_BASE;
    break;
  }
  return nvic_register_base + (0x04 * nvic_register_block);
}

void soft_reset(void)
{
#if defined(__ARM_ARCH_6M__)
  // ARMv6-M has no VECTRESET (AIRCR bit 0), request a system reset instead:
  // VECTKEY 0x05FA | SYSRESETREQ
  __asm volatile ("dsb" ::: "memory");
  WRITE_REGISTER(CPU_AIRCR_BASEADRESS, 0x05FA0000 | (1 << CPU_AIRCR_SYSRESETREQ));
  __asm volatile ("dsb" ::: "memory");
  while (1)
  {}
#else
  __asm("dsb");
  
  // Notify system to reset all peripherials
  WRITE_REGISTER(CPU_AIRCR_BASEADRESS, 0xFA05 | (1 << CPU_AIRCR_SYSRESETREQ));
  // Reboot. Note: Maybe undefined behaviour, better switch PC to entry function.
  WRITE_REGISTER(CPU_AIRCR_BASEADRESS, 0x05FA0001);
  __asm("dsb");

  // reboot went wrong
  __builtin_unreachable();
#endif
}


void NO_OPT enable_nvic_interrupt(unsigned nvic_number)
{
  unsigned int* nvic_enable = (unsigned int*) calculate_nvic_target_register(nvic_number, NVIC_ENABLE);
  WRITE_REGISTER(nvic_enable, READ_REGISTER(nvic_enable) | (1 << (nvic_number % 32)));
}

void clear_nvic_interrupt(unsigned nvic_number)
{
  unsigned int* nvic_clear = (unsigned int*) calculate_nvic_target_register(nvic_number, NVIC_CLEAR_PENDING);
  WRITE_REGISTER(nvic_clear, READ_REGISTER(nvic_clear) | (1 << (nvic_number % 32)));
}
