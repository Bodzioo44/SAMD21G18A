#include "nokia5110.hpp"
#include "samd21g18a.h"
#include "spi.h"
#include "gpio.h"



int main()
{

    gpio_init();
    spi_init();

    Nokia5110 display;
    display.drawText(30u, 1u, "TESTU");
    display.drawText(12u, 2u, "SUCCESFULLY");
    display.update();

    while (true) {
        __NOP();
    }
}
