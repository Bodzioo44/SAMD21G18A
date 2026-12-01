
#include <stdint.h>
#include "samd21g18a.h"

int main(void)
{
    const uint32_t led_mask = (1u << 17);

    // Enable the PORT peripheral bus clock.
    PM_REGS->PM_APBBMASK |= PM_APBBMASK_PORT_Msk;

    // Configure PA17 as a GPIO output.
    PORT_REGS->GROUP[0].PORT_OUTCLR = led_mask;
    PORT_REGS->GROUP[0].PORT_PINCFG[17] = 0;
    PORT_REGS->GROUP[0].PORT_DIRSET = led_mask;

    while (1)
    {
        PORT_REGS->GROUP[0].PORT_OUTSET = led_mask;

        for (volatile uint32_t i = 0; i < 500000; i++)
        {
            __NOP();
        }

        PORT_REGS->GROUP[0].PORT_OUTCLR = led_mask;

        for (volatile uint32_t i = 0; i < 500000; i++)
        {
            __NOP();
        }
    }
}
