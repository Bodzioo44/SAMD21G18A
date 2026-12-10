#ifndef NOKIA5110_HPP
#define NOKIA5110_HPP

#include <stdint.h>



class Nokia5110 {
public:
    Nokia5110();
    void clear();
    /*
     * Draws text on the display at the specified position,
     * where x is the horizontal pixel position (0-83) and
     * bank is the vertical bank (0-5). Each bank represents 8 vertical pixels
     */
    void drawText(uint8_t x, uint8_t bank, const char* text);
    void update();

private:
    void init();
    void command(uint8_t value);
    uint8_t framebuffer[84u * 6u];
};

#endif // NOKIA5110_HPP
