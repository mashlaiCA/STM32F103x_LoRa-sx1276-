#include "spi.h"
#include "drivers/spi/spi_LL.h"


void spi_start() {
    spi_init();
}

uint8_t spi_check(void){
    return spi_check_hw();
}

uint8_t spi_send(uint8_t data) {
    return spi_transfer(data);
}