#ifndef SPI_H
#define SPI_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void spi_start();
uint8_t spi_send(uint8_t data);
uint8_t spi_check(void);

#ifdef __cplusplus
}
#endif

#endif // SPI_H