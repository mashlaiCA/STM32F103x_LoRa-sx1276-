#ifndef UART_H
#define UART_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void uart_init(void);
void uart_send_string(const char *str);
void uart_send_line(const char *str);
void uart_print_int(int value);

#ifdef __cplusplus
}
#endif

#endif // UART_H