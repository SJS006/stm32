# Tools from the Arm GNU Toolchain
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy

# Name of the firmware files created by this Makefile
TARGET = build/stm32f401re

# Settings for the STM32F401RE's Cortex-M4 processor
CPU = -mcpu=cortex-m4 -mthumb

# C compiler options
CFLAGS = $(CPU) -std=c11 -O0 -g3 -Wall -Wextra \
	-ffreestanding -fno-builtin \
	-fno-unwind-tables -fno-asynchronous-unwind-tables

# Linker options: use our memory layout and do not add a C library
LDFLAGS = $(CPU) -nostdlib -T linker/stm32f401re.ld \
	-Wl,--gc-sections -Wl,-Map=$(TARGET).map

# Input source files
SOURCES = src/startup/startup_stm32f401xe.s src/app/main.c

.PHONY: all clean

# Default target: make the ELF and a raw binary
all: $(TARGET).elf $(TARGET).bin

# Compile the C file and startup assembly, then link them into an ELF
$(TARGET).elf: $(SOURCES) linker/stm32f401re.ld
	mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@

# Convert the ELF into a raw binary for flashing tools
$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

# Remove generated build files
clean:
	rm -rf build
