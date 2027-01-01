#ifndef EXCEPTION_INLINES_H
#define EXCEPTION_INLINES_H

/*
 * Software part of the context frame: r4 - r11 are stored below the hardware
 * exception frame on the process stack, r4 at the lowest address (see
 * CpuRegister_t). The tcb's sp points to the saved r4.
 *
 * ARMv7-M (Cortex-M3/M4) can do this with single STMDB/LDMIA instructions.
 * ARMv6-M (Cortex-M0/M0+) has neither IT blocks nor multiple load/store of the
 * high registers r8 - r11, so they are moved through r4 - r7. Only r2 (and the
 * flags) are clobbered in both variants.
 */

#if defined(__ARM_ARCH_6M__)

/*
 * gcc emits inline assembly for Thumb-1 targets in divided syntax, the blocks
 * below are written in unified syntax and have to be enclosed in these.
 */
#define ARMV6M_ASM_BEGIN ".syntax unified\n"
#define ARMV6M_ASM_END   ".syntax divided\n"

/* r2 = psp - 32; store r4-r11 to [r2]; psp = r2. r4-r7 are preserved. */
#define ARMV6M_SAVE_R4_R11_TO_PSP \
  "mrs r2, psp\n" \
  "subs r2, #32\n" \
  "stmia r2!, {r4-r7}\n" \
  "mov r4, r8\n" \
  "mov r5, r9\n" \
  "mov r6, r10\n" \
  "mov r7, r11\n" \
  "stmia r2!, {r4-r7}\n" \
  "subs r2, #32\n" \
  "ldmia r2!, {r4-r7}\n" \
  "subs r2, #16\n" \
  "msr psp, r2\n"

/* load r4-r11 from [r2]; psp = r2 + 32 */
#define ARMV6M_RESTORE_R4_R11_FROM_R2 \
  "adds r2, #16\n" \
  "ldmia r2!, {r4-r7}\n" \
  "mov r8, r4\n" \
  "mov r9, r5\n" \
  "mov r10, r6\n" \
  "mov r11, r7\n" \
  "msr psp, r2\n" \
  "subs r2, #32\n" \
  "ldmia r2!, {r4-r7}\n"

/* branch to label unless the exception was entered from thread mode using psp
 * (EXC_RETURN bit 2, shifted into the N flag) */
#define ARMV6M_SKIP_IF_NOT_PSP(label) \
  "mov r2, lr\n" \
  "lsls r2, r2, #29\n" \
  "bpl " label "\n"

static inline __attribute__((always_inline)) void save_psp_if_threadmode(void)
{
  __asm volatile (
    ARMV6M_ASM_BEGIN
    ARMV6M_SKIP_IF_NOT_PSP("1f")
    ARMV6M_SAVE_R4_R11_TO_PSP
    "1:\n"
    ARMV6M_ASM_END
    ::: "r2", "cc", "memory"
  );
}

static inline __attribute__((always_inline)) void restore_psp()
{
  __asm volatile (
    ARMV6M_ASM_BEGIN
    "mrs r2, psp\n"
    ARMV6M_RESTORE_R4_R11_FROM_R2
    ARMV6M_ASM_END
    ::: "r2", "cc", "memory"
  );
}

static inline __attribute__((always_inline)) void restore_psp_if_threadmode()
{
  __asm__ volatile (
    ARMV6M_ASM_BEGIN
    ARMV6M_SKIP_IF_NOT_PSP("1f")
    "mrs r2, psp\n"
    ARMV6M_RESTORE_R4_R11_FROM_R2
    "1:\n"
    ARMV6M_ASM_END
    ::: "r2", "cc", "memory"
  );
}

#else /* ARMv7-M */

static inline __attribute__((always_inline)) void save_psp_if_threadmode(void)
{
  __asm volatile (
    "TST lr, #4\n"
    "ITTT NE\n"
    "MRSNE r2, PSP\n"
    "STMDBNE r2!, {r4-r11}\n"
    "MSRNE PSP, r2\n"
  );
}

static inline __attribute__((always_inline)) void restore_psp()
{
  __asm volatile (
    "mrs r2, psp\n"
    "ldmfd r2!, {r4-r11}\n"
    "msr psp, r2\n"
  );
}

/**
 *
 * @param: None
 * @return: None
 *
 * This function restores the not-automatically saved registers (i.e. r4 - r11) from the stack,
 * which adress is provided in register r2. First, the link register is checked if bit 2 LSB is set, that means:
 * // @todo : makes no sense right now
 * * ThreadMode and MSP: 0xFFFFFFF9 & 0x4 -> 0
 * * ThreadMode and PSP: 0xFFFFFFFD & 0x4 ->
 *
 */
static inline __attribute__((always_inline)) void restore_psp_if_threadmode()
{
  __asm__ volatile (
    "TST lr, #4\n"
    "ITTT NE\n"
    "MRSNE r2, psp\n"
    "LDMFDNE r2!, {r4-r11}\n"
    "MSRNE psp, r2\n"
  );
}

#endif

#endif
