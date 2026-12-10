#include <stdint.h>
#include "samd21g18a.h"

extern uint32_t _sidata; 
extern uint32_t _sdata;
extern uint32_t _edata;

extern uint32_t _sbss;
extern uint32_t _ebss;

extern uint32_t g_pfnVectors;

extern void __libc_init_array(void);


extern int main(void);

void _init(void)
{
}

void Default_Handler(void)
{
    while (1)
    {
        __NOP();
    }
}

void Reset_Handler_C(void)
{
    // Copy initialized variables from Flash to RAM.
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata)
    {
        *dst++ = *src++;
    }

    // Clear uninitialized global variables.
    dst = &_sbss;

    while (dst < &_ebss)
    {
        *dst++ = 0;
    }

    // Set the application's vector table.
    SCB->VTOR = (uint32_t)(uintptr_t)&g_pfnVectors;

    __DSB();
    __ISB();

    // Run C++ global and static object constructors.
    __libc_init_array();

    // Enter the application.
    main();

    // main() should never return.
    while (1)
    {
        __NOP();
    }
}
