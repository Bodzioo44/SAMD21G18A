#include "delay.h"
#include "samd21g18a.h"


void delay_ms(uint32_t ms)
{
    while (ms--)
    {
        for (volatile uint32_t i = 0; i < 12000u; i++)
        {
            __NOP();
        }
    }
}
