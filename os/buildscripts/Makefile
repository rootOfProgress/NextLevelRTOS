CC := arm-none-eabi-gcc
PYTHON ?= $(shell command -v python3 || command -v python)
LINK = ../arch/$(ARCH)/link.ld
CPU ?= cortex-m4
LINK_ARCHIVES ?= ../../packages/lib/archives/*.a
MATH_LIB_DIR ?= ../lib/math/nofp

LFLAGS = -nostdlib -nostartfiles
OBJ:=$(wildcard ../build/*.o)

TARGET = $(ARCH)

ifeq (1,$(HWFP))
all: link_hard
else
# all: link_soft create_api
all: link_soft 
endif

link_hard: $(OBJ)
	@echo "Link hard fp ..."
	$(CC) -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -T $(LINK) \
	-L../lib/math/hardfp \
	-ffunction-sections $^  -o ../build/firmware $(LFLAGS) -lm 

create_api:
	$(PYTHON) collect_external_headers.py $(ARCH)

link_soft: $(OBJ)
	@echo "Link soft fp ..."
	$(CC) -mcpu=$(CPU) -mthumb -mfloat-abi=soft -T $(LINK) \
	$(if $(MATH_LIB_DIR),-L$(MATH_LIB_DIR)) \
	-ffunction-sections $^  -o ../build/os.$(ARCH) $(LFLAGS) -Xlinker -Map=../build/memmap.$(ARCH) \
	-lm -lgcc \
	$(LINK_ARCHIVES)
