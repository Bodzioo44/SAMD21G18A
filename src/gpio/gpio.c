#include "gpio.h"
#include "samd21g18a.h"

#define PORTA                  PORT_REGS->GROUP[0]
#define PORTB                  PORT_REGS->GROUP[1]

#define MOSI_MASK          (1u << 16)  /* PA16 */
#define SCK_MASK           (1u << 17)  /* PA17 */


void gpio_init(void)
{
    PM_REGS->PM_APBBMASK |= PM_APBBMASK_PORT_Msk;
}


void gpio_spi_init(void)
{

    PORTA.PORT_DIRSET = MOSI_MASK | SCK_MASK;

    // configure multiplexing for PA16 and PA17
    PORTA.PORT_PMUX[8] = PORT_PMUX_PMUXE_C | PORT_PMUX_PMUXO_C;

    PORTA.PORT_PINCFG[16] = PORT_PINCFG_PMUXEN_Msk;
    PORTA.PORT_PINCFG[17] = PORT_PINCFG_PMUXEN_Msk;

}


void gpio_set_mode(McuPin pin, GpioMode mode)
{
    if (pin.pin >= 32u) return;
    if (pin.port == 0u)
    {
        if (mode == OUTPUT)
        {
            PORTA.PORT_DIRSET = (1u << pin.pin);
        }
        else
        {
            PORTA.PORT_DIRCLR = (1u << pin.pin);
        }
    }
    else if (pin.port == 1u)
    {
        if (mode == OUTPUT)
        {
            PORTB.PORT_DIRSET = (1u << pin.pin);
        }
        else
        {
            PORTB.PORT_DIRCLR = (1u << pin.pin);
        }
    }
}


void gpio_write(McuPin pin, GpioLevel high)
{
    if (pin.pin >= 32u) return;
    if (pin.port == 0u)
    {
        if (high)
        {
            PORTA.PORT_OUTSET = (1u << pin.pin);
        }
        else
        {
        PORTA.PORT_OUTCLR = (1u << pin.pin);
        }
    }
    else if (pin.port == 1u)
    {
        if (high)
        {
            PORTB.PORT_OUTSET = (1u << pin.pin);
        }
        else
        {
            PORTB.PORT_OUTCLR = (1u << pin.pin);
        }
    }
}
