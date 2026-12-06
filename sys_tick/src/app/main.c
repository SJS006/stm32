#include <stdint.h>

/* Direct memory-mapped register access; no CMSIS or vendor headers. */
#define REG32(address) (*(volatile uint32_t *)(uintptr_t)(address))

/* RCC_AHB1ENR, address 0x40023830; ST RM0368 §6.3.9. */
#define RCC_AHB1ENR REG32(0x40023830UL)
/* GPIOA_MODER, address 0x40020000; ST RM0368 §8.4.1. */
#define GPIOA_MODER REG32(0x40020000UL)
/* GPIOA_BSRR, address 0x40020018; ST RM0368 §8.4.7. */
#define GPIOA_BSRR  REG32(0x40020018UL)

/*
 * SysTick is a Cortex-M4 core timer (Arm DUI 0553, §4.4). Its registers are at
 * SCS base 0xE000E000: CTRL at +0x10, LOAD at +0x14, and VAL at +0x18.
 */
#define SYST_CSR REG32(0xE000E010UL) /* Control and status register. */
#define SYST_RVR REG32(0xE000E014UL) /* 24-bit reload value. */
#define SYST_CVR REG32(0xE000E018UL) /* Current value; writing clears it. */

#define GPIOA_CLOCK_ENABLE (1UL << 0) /* RCC_AHB1ENR.GPIOAEN. */
#define LD2_PIN            (1UL << 5) /* NUCLEO-F401RE LD2 is connected to PA5 (UM1724 §7.6). */
#define LD2_MODE_BITS      (3UL << (5U * 2U))
#define LD2_OUTPUT_MODE    (1UL << (5U * 2U)) /* MODER5 = 01: output. */

/*
 * After reset the STM32F401 uses 16 MHz HSI as SYSCLK and AHB /1 (RM0368
 * §6.2.2 and clock tree). SysTick uses HCLK here. Reload is count - 1.
 * Recalculate this value if system clock setup is changed later.
 */
#define SYSTEM_CLOCK_HZ 16000000UL
#define TICK_HZ         1000UL
#define SYSTICK_RELOAD  ((SYSTEM_CLOCK_HZ / TICK_HZ) - 1UL)

#define SYST_CSR_ENABLE    (1UL << 0) /* Start counting. */
#define SYST_CSR_TICKINT   (1UL << 1) /* Raise SysTick exception on zero. */
#define SYST_CSR_CLKSOURCE (1UL << 2) /* Use processor clock (HCLK). */

/* SysTick updates this counter in interrupt context; main reads it. */
static volatile uint32_t system_ticks;
static uint32_t led_is_on;

/*
 * The vector table's SysTick entry already names this function. This strong
 * definition replaces the weak Default_Handler alias in the startup assembly.
 * Keep this interrupt short: it records time; main handles application work.
 */
void SysTick_Handler(void)
{
    ++system_ticks;
}

static void systick_init(void)
{
    SYST_CSR = 0U; /* Stop the timer while configuring it. */
    SYST_RVR = SYSTICK_RELOAD;
    SYST_CVR = 0U; /* Clear the current count and pending COUNTFLAG. */
    SYST_CSR = SYST_CSR_CLKSOURCE | SYST_CSR_TICKINT | SYST_CSR_ENABLE;
}

int main(void)
{
    /* Enable GPIOA's AHB1 clock before accessing GPIO registers. */
    RCC_AHB1ENR |= GPIOA_CLOCK_ENABLE;
    (void)RCC_AHB1ENR; /* Read back the enable before using GPIOA. */

    /* Configure PA5 as a general-purpose output, preserving other pin modes. */
    GPIOA_MODER = (GPIOA_MODER & ~LD2_MODE_BITS) | LD2_OUTPUT_MODE;

    systick_init();

    uint32_t last_toggle = 0U;
    for (;;) {
        /* Unsigned subtraction also works when the 32-bit tick count wraps. */
        uint32_t now = system_ticks;
        if ((uint32_t)(now - last_toggle) >= 2000U) {
            last_toggle = now;
            led_is_on ^= 1U;

            if (led_is_on != 0U) {
                GPIOA_BSRR = LD2_PIN;        /* Set PA5: turn LD2 on. */
            } else {
                GPIOA_BSRR = LD2_PIN << 16;  /* Reset PA5: turn LD2 off. */
            }
        }
    }
}
