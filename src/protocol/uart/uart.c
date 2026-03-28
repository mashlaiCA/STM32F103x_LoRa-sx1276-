#include "uart.h"
#include "drivers/uart_hw/uart_hw.h"

void uart_init(void){
    uart_hw_init(); 
}

void uart_send_string(const char *str){
    while(*str){
       uart_hw_send_byte((uint8_t)*str); 
       str++;
    }
}

void uart_send_line(const char *str){
    uart_send_string(str);
    uart_hw_send_byte('\r');
    uart_hw_send_byte('\n');
}

void uart_print_int(int value){
    char buf[16];
    int i = 0;

    if(value == 0){
        uart_hw_send_byte('0');
    }else{
        if(value < 0)
        {
            uart_hw_send_byte('-');
            value = -value;
        }
        while(value > 0 && i < sizeof(buf)-1){
            buf[i++] = (value % 10) + '0';
            value /= 10;
        }
    }
    while(i--){
        uart_hw_send_byte(buf[i]);
    }
    uart_hw_send_byte('\r');
    uart_hw_send_byte('\n');
}
