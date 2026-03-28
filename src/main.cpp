#include "stm32f1xx.h"

#include "devices/board/board.h"
#include "protocol/spi.h"
#include "application/time/time.h"
#include "devices/lora_sx1276/lora_sx1276.h"
#include "radiolib_stm32_hal/radiolib_stm32_hal.h"

#include "devices/lora_sx1276/lora_fsm.h"
#include "protocol/uart/uart.h"



extern STM32F103RadioLibHal hal;

Module module(&hal, 0, 1, 2, RADIOLIB_NC);
SX1276 radio(&module);

timeout_t timeout;


int main(void)
{
    board_init();
    timer_start();
   
    hal.spiBegin();
    lora_init();

    lora_fsm_init(&radio);
    uart_init();
   

    timer_set(&timeout, 5000);
    
    while(1)
    {
          lora_fsm_run();

            if(timer_wait(&timeout))
            {
              timer_set(&timeout, 5500);
              uart_print_int(g_begin_state);
              uart_print_int(hal.millis());
              uart_print_int(hal.micros());
              uart_print_int(spi_check());
            }      
    }
}