
.syntax unified
.cpu cortex-m0plus
.thumb

.section .isr_vector, "a", %progbits
.align 7

.global g_pfnVectors
.type g_pfnVectors, %object

g_pfnVectors:

    // Initial stack pointer
    .word _estack

    // Reset handler
    .word Reset_Handler

    // Cortex-M0+ exception vectors
    .rept 14
        .word Default_Handler
    .endr

    // SAMD21 peripheral interrupt vectors
    .rept 32
        .word Default_Handler
    .endr

.size g_pfnVectors, . - g_pfnVectors


.section .text.Reset_Handler
.align 2
.thumb_func

.global Reset_Handler
.type Reset_Handler, %function

Reset_Handler:

    bl Reset_Handler_C

1:
    b 1b