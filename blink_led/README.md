# STM32F401RE GPIO LED Blink

A small bare-metal firmware project for blinking the green LD2 LED on the
NUCLEO-F401RE board. It is currently focused on GPIO setup and direct register
access; we will expand this README as the project grows.

## What it does

The program enables the GPIOA peripheral clock, configures PA5 as a general-
purpose output, then repeatedly sets and resets PA5 to blink LD2. The LED delay
is a software loop, so its duration depends on the processor clock and compiler
settings.

The code accesses STM32 registers directly. It does not use HAL, CMSIS, or
vendor device headers.

## Build

Install the Arm GNU Toolchain and GNU Make, then run from this directory:

```sh
make
```

The build creates:

- `build/stm32f401re.elf` — linked firmware with symbols and debug information
- `build/stm32f401re.bin` — raw firmware image
- `build/stm32f401re.map` — linker memory and symbol report

To remove generated build files, run `make clean`.

## Source files

- `src/app/main.c` — enables GPIOA and blinks LD2 through PA5
- `src/startup/startup_stm32f401xe.s` — vector table and reset handler
- `linker/stm32f401re.ld` — Flash and SRAM memory layout
- `Makefile` — builds the ELF, binary, and map file

## References

- ST RM0368, *STM32F401xB/C and STM32F401xD/E reference manual* — RCC and GPIO registers
- ST UM1724, *STM32 Nucleo-64 boards user manual* — LD2 connection on the NUCLEO-F401RE
