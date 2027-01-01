CC := arm-none-eabi-gcc
INC = -Iinclude -Iinclude/hal
CPU ?= cortex-m0plus

CFLAGS = -O0  \
	 -mcpu=$(CPU) -mthumb -mfloat-abi=soft \
	 -g -nostartfiles -ffunction-sections  -Wall -Wextra -static -nostdlib  \

SRC:=$(wildcard ./src/**/*.c) $(wildcard ./src/*.c)
OBJ:=$(wildcard ./build/*.o)

all: $(ARCH)

$(ARCH): clean compile_platform move_objects

ifeq (1,$(HWFP))
$(error STM32G070 (Cortex-M0+) has no FPU, build with HWFP=0)
endif

move_objects:
	if ! [ -d "./build" ]; then \
        mkdir build; \
    fi
	cp ./*.o ../../build
	mv ./*.o ./build

compile_platform: $(SRC)
	$(CC) $(CFLAGS) $(INC) $^ -c 

clean:
	rm -f ./build/*
