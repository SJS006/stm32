#include <stdint.h>

/*
 * Direct memory-mapped register access; no CMSIS or vendor headers.
 * The register addresses and bit meanings below are for STM32F401xB/C/D/E.
 * Reference: ST RM0368, STM32F401 reference manual.
 */
#define REG32(address) (*(volatile uint32_t *)(uintptr_t)(address))

/*
 * RCC_AHB1ENR (RCC AHB1 peripheral clock enable register), address 0x40023830.
 * RM0368 §6.3.9: bit 0, GPIOAEN, enables the GPIOA peripheral clock.
 */
#define RCC_AHB1ENR REG32(0x40023830UL)

/*
 * GPIOA_MODER (GPIO port mode register), address 0x40020000.
 * RM0368 §8.4.1: each GPIO pin has a two-bit mode field; PA5 uses bits [11:10].
 * For PA5, 00=input, 01=general-purpose output, 10=alternate function,
 * and 11=analog mode. We select 01 below.
 */
#define GPIOA_MODER REG32(0x40020000UL)

/*
 * GPIOA_BSRR (GPIO port bit set/reset register), address 0x40020018.
 * RM0368 §8.4.7: writing 1 to bit N (bits [15:0]) sets pin N; writing 1 to
 * bit N+16 (bits [31:16]) resets pin N. Writes are atomic and avoid a
 * read-modify-write of the output data register.
 */
#define GPIOA_BSRR  REG32(0x40020018UL)

/* RM0368 §6.3.9: GPIOAEN is bit 0 in RCC_AHB1ENR. */
#define GPIOA_CLOCK_ENABLE (1UL << 0)

/* LD2 is connected to PA5 on NUCLEO-F401RE (ST UM1724 §7.6, LEDs). */
#define LD2_PIN            (1UL << 5)

/* PA5 is pin 5, so its two-bit mode field begins at bit 2*5 = bit 10. */
#define LD2_MODE_BITS      (3UL << (5U * 2U))
#define LD2_OUTPUT_MODE    (1UL << (5U * 2U))

/* A temporary software delay; its duration depends on clock and compiler settings. */
static void delay(volatile uint32_t iterations)
{
    while (iterations != 0U) {
        --iterations;
        __asm volatile ("nop");
    }
}

int main(void)
{
    /*
     * Enable GPIOA's AHB1 peripheral clock before accessing its registers.
     * RM0368 §6.3.9, RCC_AHB1ENR bit 0 (GPIOAEN).
     */
    RCC_AHB1ENR |= GPIOA_CLOCK_ENABLE;
    (void)RCC_AHB1ENR; /* Read back after enabling the clock before using GPIOA. */

    /*
     * Configure PA5 as a general-purpose output: MODER5[1:0] = 01.
     * RM0368 §8.4.1. Clear both mode bits first, preserving every other pin's
     * configuration, then set the low bit of PA5's mode field.
     */
    GPIOA_MODER = (GPIOA_MODER & ~LD2_MODE_BITS) | LD2_OUTPUT_MODE;

    for (;;) {
        /* RM0368 §8.4.7: BSRR bit 5 sets PA5 high; LD2 turns on (UM1724 §7.6). */
        GPIOA_BSRR = LD2_PIN;
        delay(1000000U);

        /* RM0368 §8.4.7: BSRR bit 21 (5+16) resets PA5 low; LD2 turns off. */
        GPIOA_BSRR = LD2_PIN << 16;
        delay(1000000U);
    }
}
