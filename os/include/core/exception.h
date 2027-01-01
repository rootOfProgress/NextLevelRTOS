#ifndef EXCEPTION_H
#define EXCEPTION_H

#include "lang.h"

#if defined(__ARM_ARCH_6M__)

#define SV_SET_EXT_IO_CALLBACK __asm volatile (".syntax unified\n" \
                                  "movs r6, #8\n" \
                                  "mov r9, r0\n"\
                                  "svc 0\n" \
                                  ".syntax divided\n")

#define SV_GET_IO_BUFFER __asm volatile (".syntax unified\n" \
                                  "movs r6, #9\n" \
                                  "mov r9, r0\n"\
                                  "svc 0\n" \
                                  ".syntax divided\n")

// SysTick CSR (0xE000E010), bit 0: ENABLE
#define ST_DISABLE WRITE_REGISTER(0xE000E010, READ_REGISTER(0xE000E010) & ~1u);
#define ST_ENABLE  WRITE_REGISTER(0xE000E010, READ_REGISTER(0xE000E010) | 1u);

#else

#define SV_SET_EXT_IO_CALLBACK __asm volatile ("mov r6, 8\n" \
                                  "mov r9, r0\n"\
                                  "svc 0\n")

#define SV_GET_IO_BUFFER __asm volatile ("mov r6, 9\n" \
                                  "mov r9, r0\n"\
                                  "svc 0\n")

#define ST_DISABLE   __asm volatile(\
      "mov.w	r2, #3758153728\n"\
      "ldr	r3, [r2, #16]\n"\
      "bic.w	r3, r3, #1\n"\
      "str	r3, [r2, #16]\n"\
  );

#define ST_ENABLE   __asm volatile(\
      "mov.w	r2, #3758153728\n"\
      "ldr	r3, [r2, #16]\n"\
      "orr.w	r3, r3, #1\n"\
      "str	r3, [r2, #16]\n"\
  );

#endif

__attribute__((used)) void uprint(volatile unsigned int*);
__attribute__((used)) void execute_priviledged(unsigned int);

typedef struct UsageFaultStatus
{
  unsigned int undefinstr : 1, invstate : 1, invpc : 1,  nocp : 1,  : 4, unaligned : 1, divbyzero : 1, : 6, : 16;
} UsageFaultStatus_t;

#endif