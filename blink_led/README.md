# STM32F401RE bare-metal scheduler project

This learning project uses direct register programming with the GNU Arm
toolchain, Make, OpenOCD, and GDB. The firmware does not use HAL, CMSIS, vendor
device headers, generated startup code, or C runtime startup.

## Initial layout

- `src/startup/startup_stm32f401xe.s` — vector table and reset sequence
- `src/app/main.c` — enables GPIOA and blinks the NUCLEO-F401RE's LD2 on PA5
- `include/` — handwritten register definitions will go here
- `linker/stm32f401re.ld` — Flash/SRAM layout and C data-section symbols
- `Makefile` — builds the ELF and raw binary, and provides OpenOCD flash/debug targets

The reset handler copies `.data` from Flash to SRAM, clears `.bss`, and calls
`main`. The vector table reserves all 85 external IRQ slots; until an IRQ gets
a real handler, it stops in `Default_Handler`.

Run `make` with the GNU Arm Toolchain and GNU Make available to build
`build/stm32f401re.elf` and `build/stm32f401re.bin`. The LED delay is a temporary
software loop, so its timing depends on the clock and compiler settings. We
will replace it with a hardware timer when we add SysTick.
