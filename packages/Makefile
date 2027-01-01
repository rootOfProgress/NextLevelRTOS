CC := arm-none-eabi-gcc
CXX := arm-none-eabi-g++
AS := arm-none-eabi-as
OBJCP := arm-none-eabi-objcopy
NM := arm-none-eabi-nm

# Target architecture of the kernel the package is loaded into, e.g.
#   make TARGET=empty               (f401, default)
#   make TARGET=empty ARCH=g070
ARCH ?= f401

# CPU (and other arch specifics) from the os arch config, default Cortex-M4
-include ../os/arch/$(ARCH)/arch.mk
CPU ?= cortex-m4

# Addresses of the public kernel functions (os_api.h). For f401 the checked in
# include/addresses.h is used, for all other architectures it is generated from
# the current kernel build (../os/build/os.$(ARCH)) into include/arch/$(ARCH).
ifeq ($(ARCH),f401)
ARCH_INC :=
GEN_ADDRESSES :=
PACKAGE_ARCHIVES := ../lib/archives/*.a
PACKAGE_LDFLAGS :=
else
ARCH_INC := -I./include/arch/$(ARCH)
GEN_ADDRESSES := generate_addresses
# the prebuilt driver archives in lib/archives are Cortex-M4 code
PACKAGE_ARCHIVES :=
# libgcc for the right cpu, drop the unused parts of the linked in hal
PACKAGE_LDFLAGS := -mcpu=$(CPU) -mthumb -Wl,--gc-sections
# instead of the archives the driver libraries are compiled from source into
# every package, unused functions / data are dropped by --gc-sections
LIB_SRC := $(wildcard ./lib/nrf2401/src/*.c) $(wildcard ./lib/ds18b20/src/*.c) ./lib/commonsrc/globals.c ./lib/softcrc/src/soft_crc.c
LIB_CFLAGS := -fdata-sections
endif
export CPU PACKAGE_ARCHIVES PACKAGE_LDFLAGS ARCH

INC = -I./$(TARGET)/include $(ARCH_INC) -I./include -I../os/arch/$(ARCH)/include/ -I./lib/include -I../os/include/shared
OUTDIR := ./$(TARGET)/build

CFLAGS = -O0  \
	 -g -mcpu=$(CPU) -mthumb -masm-syntax-unified \
	 -nostartfiles -ffunction-sections -fno-exceptions -Wall -Wextra -mfloat-abi=soft -static -nostdlib $(LIB_CFLAGS) \

SRC:=$(wildcard ./$(TARGET)/src/**/*.c) $(wildcard ./$(TARGET)/src/*.c) $(LIB_SRC)
SRC_CPP := $(wildcard ./$(TARGET)/src/**/*.cpp) $(wildcard ./$(TARGET)/src/*.cpp)
OBJ:=$(wildcard ./$(TARGET)/build/*.o)

PUBLIC_FUNCTIONS := allocate deallocate create_task timer_init task_sleep join_task \
	memset_byte memcpy_byte link_exti_src execute_priviledged link_adc_src \
	lock_mutex release_mutex read_global_timer

all: $(TARGET)

$(TARGET): clean $(GEN_ADDRESSES) compile_c compile_cpp build_platform link convert_elf


generate_addresses:
	@test -f ../os/build/os.$(ARCH) || { echo "../os/build/os.$(ARCH) missing, build the kernel first"; exit 1; }
	mkdir -p ./include/arch/$(ARCH)
	{ echo "// generated from ../os/build/os.$(ARCH), do not edit"; \
	  echo "#ifndef OS_HEADER_H"; echo "#define OS_HEADER_H"; \
	  for f in $(PUBLIC_FUNCTIONS); do \
	    a=$$($(NM) ../os/build/os.$(ARCH) | awk -v f=$$f '$$3 == f && ($$2 == "T" || $$2 == "t") { print $$1 }'); \
	    test -n "$$a" || { echo "kernel function $$f not found" >&2; exit 1; }; \
	    printf '#define %s_addr 0x%x\n' $$f $$(( 0x$$a | 1 )); \
	  done; \
	  echo "#endif"; } > ./include/arch/$(ARCH)/addresses.h

compile_c: $(SRC)
ifeq ($(strip $(SRC)),)
	@echo "No C files to compile."
else
	echo "Executing compile_c..."
	mkdir -p ./$(TARGET)/build
	$(CC) $(CFLAGS) $(INC) -c $^
	mv *.o $(OUTDIR)
endif

compile_cpp: $(SRC_CPP)
ifeq ($(strip $(SRC_CPP)),)
	@echo "No C++ files to compile."
else
	@echo "Compiling C++ files..."
	mkdir -p ./$(TARGET)/build
	$(CXX) $(CFLAGS) $(INC) -c $^
	mv *.o $(OUTDIR)
endif

build_platform:
	echo "Executing build_platform ($(ARCH))..."
	make -C ../os/arch/$(ARCH) clean
	make -C ../os/arch/$(ARCH) ARCH=$(ARCH) HWFP=0
	mv ../os/arch/$(ARCH)/build/*.o ./$(TARGET)/build
	# the vector table belongs to the kernel image
	rm -f ./$(TARGET)/build/vectors.o

link:
	echo "Executing link..."
	make -C ./linkscripts TARGET=$(TARGET)

convert_elf:
	echo "Executing convert_elf..."
	$(OBJCP) $(OUTDIR)/$(TARGET) $(OUTDIR)/$(TARGET)_binary -O binary

clean:
	rm -f $(OUTDIR)/*.o
