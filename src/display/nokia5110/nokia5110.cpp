#include "nokia5110.hpp"

#include "Font5x7.h"
#include "delay.h"
#include "spi.h"
#include "gpio.h"


namespace {
    inline constexpr McuPin DcPin{1u, 2u};    // PB02
    inline constexpr McuPin CePin{1u, 9u};    // PB09
    inline constexpr McuPin ResetPin{0u, 6u}; // PA06

    inline constexpr uint8_t Width = 84u;
    inline constexpr uint8_t Banks = 6u;
    inline constexpr uint16_t BufferSize = Width * Banks;
}


Nokia5110::Nokia5110() : framebuffer{}
{
    gpio_set_mode(DcPin, GpioMode::OUTPUT);
    gpio_set_mode(CePin, GpioMode::OUTPUT);
    gpio_set_mode(ResetPin, GpioMode::OUTPUT);

    init();
}


void Nokia5110::init()
{
    // Disable the display for clean reset
    gpio_write(CePin, GpioLevel::HIGH);

    // Pulse reset pin 
    gpio_write(ResetPin, GpioLevel::HIGH);
    delay_ms(5u);
    gpio_write(ResetPin, GpioLevel::LOW);
    delay_ms(5u);
    gpio_write(ResetPin, GpioLevel::HIGH);
    delay_ms(10u);

    // Extended instruction set, which is needed to distinguish between 
    // commands that require full byte for data, f.e. contrast setting and X addressing
    command(0x21u);
    command(0x04u); // Temperature coefficient = 0
    command(0x14u); // Bias system = 1:48
    command(0xB7u); // Sets the contrast (Vop)          (0xB7 is noice)
    command(0x20u); // Return to basic instruction set
    command(0x0Cu); // Normal (non-inverted) display mode

    clear();
    delay_ms(10u);
}


void Nokia5110::clear()
{
    for (uint16_t i = 0; i < BufferSize; ++i) framebuffer[i] = 0u;
}


void Nokia5110::drawText(uint8_t x, uint8_t bank, const char* text)
{
    if (text == nullptr || bank >= Banks) return;

    while (*text != '\0') {
        // end of line check
        if (x + 6u > Width) break;

        const uint8_t* glyph = get_glyph(*text);
        const uint16_t offset = bank * Width + x;
        for (uint8_t col = 0; col < 5u; ++col) framebuffer[offset + col] = glyph[col];

        // overwrite last column to create space between characters
        framebuffer[offset + 5u] = 0u;
        
        x += 6u;
        ++text;
    }
}


void Nokia5110::update()
{
    command(0x40u); // Set Y address to 0
    command(0x80u); // Set X address to 0

    // Enable display/data mode
    gpio_write(DcPin, GpioLevel::HIGH);
    gpio_write(CePin, GpioLevel::LOW);

    for (uint16_t i = 0; i < BufferSize; ++i) spi_write(framebuffer[i]);
    gpio_write(CePin, GpioLevel::HIGH);
}


void Nokia5110::command(uint8_t value)
{
    // Disable the display for clean command transmission
    gpio_write(CePin, GpioLevel::HIGH);
    // Enable command mode
    gpio_write(DcPin, GpioLevel::LOW);

    gpio_write(CePin, GpioLevel::LOW);
    spi_write(value);

    gpio_write(CePin, GpioLevel::HIGH);
}
