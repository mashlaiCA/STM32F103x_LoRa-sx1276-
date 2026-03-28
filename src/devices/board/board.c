#include "drivers/gpio/gpio_hw.h"
#include "board.h"

void board_init(void) {
    gpio_A_init();
    gpio_B_init();
    gpio_SPI_init();
    lora_ctrl_gpio_init();
}
