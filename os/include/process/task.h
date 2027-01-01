#ifndef TASK_H
#define TASK_H
#include "hw/cpu.h"

#define THUMB_STATE 1 << 24

// The stacked return address of an exception frame must not have the thumb bit
// set, an exception return to an odd pc is UNPREDICTABLE. ARMv6-M: mask it,
// ARMv7-M: unchanged behaviour (@todo: should be masked there as well).
#if defined(__ARM_ARCH_6M__)
#define STACKED_PC_MASK (~1u)
#else
#define STACKED_PC_MASK (~0u)
#endif

typedef struct
{
  unsigned int task_size;
  unsigned int* start_adress;
} TaskInformation_t;

extern TaskInformation_t tInfo;

extern unsigned int pid_of_transferhandler;
extern unsigned int pid_of_mstat;
extern unsigned int pid_of_foo;

int create_task(void (*)(), unsigned int);
void do_selfcheck_task(void);
CpuRegister_t* prepare_cpu_register(unsigned int, unsigned int, void (*)());

#endif