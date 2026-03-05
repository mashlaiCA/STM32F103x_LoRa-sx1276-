#include "drivers/gpio/gpio_hw.h"
#include "drivers/spi/spi_LL.h"
#include "drivers/timeout/timeout_hw.h"
#include "drivers/lora_sx1276_hw/lora_sx1276_hw.h"
#include "drivers/tim2/tim2_hw.h"

volatile uint8_t value;

int main(void){

timer_init();
gpio_A_init();
gpio_B_init();
gpio_SPI_init();
lora_ctrl_gpio_init();

spi_init();

rst_low();
rst_high();



sx_write(0x01, 0x80);

    while(1){

value = sx_read(0x42);

    }
}