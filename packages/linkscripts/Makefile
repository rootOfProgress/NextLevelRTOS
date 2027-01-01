CC := arm-none-eabi-gcc
LINK = ../$(TARGET)/link_external.ld

CPU ?= cortex-m4
PACKAGE_ARCHIVES ?= ../lib/archives/*.a
PACKAGE_LDFLAGS ?=

CFLAGS = -O0  \
         -mcpu=$(CPU) -mthumb \
         -g -nostartfiles -ffunction-sections  -Wall -Wextra -static -nostdlib  \

OBJ:=$(wildcard ../$(TARGET)/build/*.o)

#-L/home/benni/development/NextLevelRTOS/packages/lib/archives \

all: link

link: $(OBJ)
	$(CC) \
	-L/usr/share/arm-gnu-toolchain-12.2.mpacbti-bet1-x86_64-arm-none-eabi/arm-none-eabi/lib/thumb/v7e-m/nofp \
	-L/usr/share/arm-gnu-toolchain-12.2.mpacbti-bet1-x86_64-arm-none-eabi/lib/gcc/arm-none-eabi/12.2.0/thumb/v7e-m/nofp/ \
	-L../lib/archives \
	$(PACKAGE_LDFLAGS) \
	-T $(LINK) \
    $^ -o ../$(TARGET)/build/$(TARGET) -nostdlib -nostartfiles -lm -lgcc $(PACKAGE_ARCHIVES)
