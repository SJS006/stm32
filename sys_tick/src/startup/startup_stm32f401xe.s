/*
 * Minimal reset/startup code for STM32F401xE, written for GNU as.
 * No CMSIS, HAL, vendor startup, or C runtime startup is used.
 *
 * The vector table has 16 Cortex-M system slots followed by 85 STM32F401
 * external interrupt slots (IRQ 0 through IRQ 84). External IRQs currently
 * enter Default_Handler; named peripheral handlers will be installed as
 * we add peripherals.
 */

.syntax unified
.cpu cortex-m4
.thumb

.section .isr_vector, "a", %progbits
.align  2
.global __Vectors
.type   __Vectors, %object
__Vectors:
    .word   _estack                 /* Initial Main Stack Pointer */
    .word   Reset_Handler           /* Reset */
    .word   NMI_Handler
    .word   HardFault_Handler
    .word   MemManage_Handler
    .word   BusFault_Handler
    .word   UsageFault_Handler
    .word   0                       /* Reserved */
    .word   0                       /* Reserved */
    .word   0                       /* Reserved */
    .word   0                       /* Reserved */
    .word   SVC_Handler
    .word   DebugMon_Handler
    .word   0                       /* Reserved */
    .word   PendSV_Handler
    .word   SysTick_Handler           /* SysTick; application overrides the weak default */
    /* STM32F401 external IRQ slots, IRQn 0..84. */
    .rept   85
    .word   Default_Handler
    .endr
.size __Vectors, . - __Vectors

.section .text.Reset_Handler, "ax", %progbits
.align  2
.global Reset_Handler
.type   Reset_Handler, %function
.thumb_func
Reset_Handler:
    /* Copy initialized data from its Flash load address into SRAM. */
    ldr     r0, =_sidata
    ldr     r1, =_sdata
    ldr     r2, =_edata
1:
    cmp     r1, r2
    bcs     2f
    ldr     r3, [r0], #4
    str     r3, [r1], #4
    b       1b

    /* Clear zero-initialized data in SRAM. */
2:
    ldr     r1, =_sbss
    ldr     r2, =_ebss
    movs    r3, #0
3:
    cmp     r1, r2
    bcs     4f
    str     r3, [r1], #4
    b       3b

    /* No SystemInit or C library initialization is called. */
4:
    bl      main
5:
    b       5b                      /* main must not return */
.size Reset_Handler, . - Reset_Handler

.section .text.Default_Handler, "ax", %progbits
.align  2
.global Default_Handler
.type   Default_Handler, %function
.thumb_func
Default_Handler:
    ldr     r0, =_ebss
    ldr     r1, =0x4c4c4548
    str     r1, [r0]
    b       Default_Handler         /* Stop here for unhandled exceptions */
.size Default_Handler, . - Default_Handler

/* Weak aliases let the application replace core exception defaults. */
.macro WEAK_DEFAULT handler
    .weak   \handler
    .thumb_set \handler, Default_Handler
.endm

WEAK_DEFAULT NMI_Handler
WEAK_DEFAULT HardFault_Handler
WEAK_DEFAULT MemManage_Handler
WEAK_DEFAULT BusFault_Handler
WEAK_DEFAULT UsageFault_Handler
WEAK_DEFAULT SVC_Handler
WEAK_DEFAULT DebugMon_Handler
WEAK_DEFAULT PendSV_Handler
WEAK_DEFAULT SysTick_Handler

.section .note.GNU-stack, "", %progbits




