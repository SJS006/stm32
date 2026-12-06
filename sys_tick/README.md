# STM32F401RE SysTick GPIO Blink

This is a bare-metal firmware project for the NUCLEO-F401RE board. It starts
from the GPIO-only example in `blink_led` and adds a Cortex-M4 SysTick time base.

## Current behavior

The firmware configures PA5, which drives the board's green LD2 LED, as a GPIO
output. SysTick generates an interrupt approximately every millisecond and its
handler increments a tick counter. The main loop checks the counter and toggles
LD2 every 500 ticks (approximately 500 ms).

The main loop no longer waits in a software delay. It polls the tick count; in a
later scheduler step we can use ticks to mark tasks ready and run them.

The program uses direct memory-mapped registers and does not use HAL, CMSIS, or
vendor device headers. It assumes the STM32F401 reset clock configuration:
16 MHz HSI as SYSCLK with AHB prescaler /1. Recalculate the SysTick reload if
that clock configuration changes.

## Build

Install the Arm GNU Toolchain and GNU Make, then run from this directory:

```sh
make
```

The build creates:

- `build/stm32f401re.elf` — linked firmware with symbols and debug information
- `build/stm32f401re.bin` — raw firmware image
- `build/stm32f401re.map` — linker memory and symbol report

Run `make clean` to remove generated build files.

## Source files

- `src/app/main.c` — configures GPIOA and SysTick, then blinks LD2
- `src/startup/startup_stm32f401xe.s` — vector table and reset handler
- `linker/stm32f401re.ld` — Flash and SRAM memory layout
- `Makefile` — builds the ELF, binary, and map file

## References

- ST RM0368, *STM32F401xB/C and STM32F401xD/E reference manual* — reset clock and GPIO/RCC registers
- Arm DUI 0553, *Cortex-M4 Devices Generic User Guide*, §4.4 — SysTick timer
- ST UM1724, *STM32 Nucleo-64 boards user manual* — LD2 connection on the NUCLEO-F401RE
