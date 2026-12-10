#ifndef SPI_H
#define SPI_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initialize the SPI interface on SERCOM1
 */
void spi_init(void);
/**
 * Write data to the SPI interface
 */
void spi_write(uint8_t data);

#ifdef __cplusplus
}
#endif

#endif /* SPI_H */
