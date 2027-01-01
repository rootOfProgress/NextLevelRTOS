# STM32G070 (RM0454): Cortex-M0+ core, ARMv6-M, no FPU
CPU := cortex-m0plus
NO_HWFP := 1

# selects the ARMv6-M variant of src/mutex.s
ASFLAGS += --defsym ARMV6M=1

# the interrupt layout differs completely from the F4 parts, see src/vectors.c
ARCH_CFLAGS += -DARCH_PROVIDES_VECTOR_TABLE=1

# The default modules (mod.json) and the prebuilt package archives in
# packages/lib/archives are Cortex-M4 code, they cannot run on a M0+.
MODULE_CONFIG := ../modules/mod.g070.json
LINK_ARCHIVES :=

# os/lib/math is a Cortex-M4 build: use the toolchain's armv6-m libm instead
MATH_LIB_DIR :=
