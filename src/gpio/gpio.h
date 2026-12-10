#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

typedef enum {
    OUTPUT = 0,
    INPUT = 1
} GpioMode;

typedef enum {
    LOW = 0,
    HIGH = 1
} GpioLevel;

typedef struct {
    uint8_t port;  // 0 = PORTA, 1 = PORTB
    uint8_t pin;   // 0-31
} McuPin;


#ifdef __cplusplus
extern "C" {
#endif

// Initialize the GPIO subsystem by enabling the clock for the PORT module
void gpio_init(void);

// Initializes the SPI GPIO pins and configures multiplexing for it
void gpio_spi_init(void);

// Sets the mode of a GPIO pin to either input or output
void gpio_set_mode(McuPin pin, GpioMode output);

// Writes a logic level to a GPIO pin
void gpio_write(McuPin pin, GpioLevel high);

#ifdef __cplusplus
}
#endif

#endif // GPIO_H
