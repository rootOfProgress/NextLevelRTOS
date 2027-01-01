#include "core/exception.h"
#include "core/exception_inlines.h"
#include "core/exception_svc.h"
#include "lang.h"
#include "hw/cpu.h"
#include "process/task.h"
#include "memory.h"
#include "test.h"
#include "uart_common.h"
#include "uart.h"
#include "process/scheduler.h"
#include "runtime.h"

volatile unsigned int svc_number = 0;

#if defined(__ARM_ARCH_6M__)
/*
 * Naked: no compiler generated prologue may touch r4-r11 (e.g. the -O0 frame
 * pointer r7) before they are saved for the preempted task.
 */
void __attribute__((naked)) systick_isr()
{
  __asm__ volatile (
    ARMV6M_ASM_BEGIN
    ARMV6M_SKIP_IF_NOT_PSP("1f")
    ARMV6M_SAVE_R4_R11_TO_PSP
    "1:\n"
    // set_pendsv(): ICSR (0xE000ED04) PENDSVSET, bit 28
    "ldr r2, =0xE000ED04\n"
    "movs r3, #1\n"
    "lsls r3, r3, #28\n"
    "str r3, [r2]\n"
    "bx lr\n"
    ".ltorg\n"
    ARMV6M_ASM_END
  );
}
#else
void ISR_INTERNAL NO_OPT systick_isr()
{
  __asm__ volatile (
    "TST lr, #4\n"
    "ITTT NE\n"
    "MRSNE r2, PSP\n"
    "STMDBNE r2!, {r4-r11}\n"
    "MSRNE PSP, r2\n"
  );

  set_pendsv();
}
#endif

USED void uprint(UNUSED volatile unsigned int* transfer_info )
{
  svcall_param(printMsg, (unsigned int) transfer_info);
}

USED void execute_priviledged(UNUSED unsigned int function_address)
{
  svcall_param(execPriv, function_address);
}

void NO_OPT kprint(void)
{
  volatile unsigned int general_service_register;
  __asm__("mov %0, r9" : "=r"(general_service_register));

  volatile TransferInfo_t* t = (TransferInfo_t*) general_service_register;
  print((char*) t->start_adress, t->length);
}

void svcall_isr()
{  
#if defined(__ARM_ARCH_6M__)
  // save r4-r11 and fetch the svc number (r6) in one block, so that the
  // compiler cannot reuse r6 in between
  {
    unsigned int svc_number_of_caller;
    __asm__ volatile (
      ARMV6M_ASM_BEGIN
      ARMV6M_SKIP_IF_NOT_PSP("1f")
      ARMV6M_SAVE_R4_R11_TO_PSP
      "1:\n"
      "mov %0, r6\n"
      ARMV6M_ASM_END
      : "=r"(svc_number_of_caller) :: "r2", "cc", "memory"
    );
    svc_number = svc_number_of_caller;
  }
#else
  __asm__ volatile (
    "TST lr, #4\n"
    "ITTT NE\n"
    "MRSNE r2, PSP\n"
    "STMDBNE r2!, {r4-r11}\n"
    "MSRNE PSP, r2\n"
  );
  
  __asm__ volatile("mov %0, r6" : "=r"(svc_number));
#endif

  switch (svc_number)
  {
  case execPspTask:
    if (SYSTICK)
    {
      init_systick(1000);
     }

    Tcb_t* tcb_of_pid0 = ((Tcb_t*)currently_running->data);

#if defined(__ARM_ARCH_6M__)
    // load r4-r11 of the first task, switch to psp / thread mode
    __asm__ volatile (
      ARMV6M_ASM_BEGIN
      "mov r2, %[sp]\n"
      ARMV6M_RESTORE_R4_R11_FROM_R2
      "movs r0, #2\n"
      "mvns r0, r0\n" // r0 = 0xfffffffd: return to thread mode, use psp
      "bx r0\n"
      ARMV6M_ASM_END
      :: [sp] "r" (tcb_of_pid0->sp) : "r0", "r2", "memory"
    );
#else
    __asm__ volatile ("mov r0, %[sp]" :: [sp] "r" (tcb_of_pid0->sp));
    __asm__ volatile ("ldmia.w  r0!, {r4-r11}");
    __asm__ volatile ("msr psp, r0");
    __asm__ volatile ("mov r1, 0xfffffffd");
    __asm__ volatile ("mov lr, 0xfffffffd");
    __asm__ volatile ("bx lr");
#endif

    return;
  case printMsg:
    kprint();
  case yieldTask:
    if (DEBUG && currently_running)
    {
      Tcb_t* tcb_of_current_task = ((Tcb_t*)currently_running->data);
      tcb_of_current_task->lifetime_info[0].lifetime.voluntary_interrupts++;
    }
    set_pendsv();
    break;
  case std:
    if (SYSTICK)
    {
      ST_DISABLE;
    }
    restore_psp();
    return;
  case ste:
    if (SYSTICK)
    {
      ST_ENABLE;
    }
    restore_psp();
    return;
  case execPriv:
    unsigned int function_adress;
    __asm__ volatile ("mov %0, r9" : "=r"(function_adress));
    void (*priv_fn)() = (void (*)()) (function_adress | 1);
    priv_fn();
    restore_psp();
    return;
  case setExtIoCallback:
    unsigned int io_callback_adress;
    __asm__ volatile ("mov %0, r9" : "=r"(io_callback_adress));
    io_handler = (void (*) (unsigned int)) io_callback_adress;
    restore_psp();
    return;
  case wakeupPid:
    unsigned int pid_id;
    __asm__ volatile ("mov %0, r9" : "=r"(pid_id));
    wakeup_pid(pid_id);
    restore_psp();
    return;
  case getIoBuffer:
    unsigned int** addr;
    __asm__ volatile ("mov %0, r9" : "=r"(addr));
    *addr = (unsigned int*) &rx_state;   
    return;
  case wakeupIoHandler:
    wakeup_pid(kernel_pids.external_io_runner);
    // this sv call can be possibly invoked during an interrupt (e.g.
    // nrf2401 exti isr), so it needs to checked if there are psp registered
    // to restored or not
    restore_psp_if_threadmode();
    return;
  case disableIrReception:
    disable_irq();
    restore_psp();
    return;
  case enableIrReception:
    enable_irq();
    restore_psp();
    return;
  case getLifetime:
    OsLifetime_t *lifetime;
    __asm__ volatile ("mov %0, r9" : "=r"(lifetime));
    
    lifetime->version.version_number = VersionOfLifetimeInfo;
    lifetime->version.size_of_struct = sizeof(OsLifetime_t) - sizeof(VersionOfStructure_t);
    update_memory_statistic(&lifetime->memoryStat);
    update_process_statistic(&lifetime->processStat);
    restore_psp();
    return;
  default:
    __builtin_unreachable();
    break;
  }
}