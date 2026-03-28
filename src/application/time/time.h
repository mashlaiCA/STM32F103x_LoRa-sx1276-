#ifndef TIME_H
#define TIME_H

#include <stdint.h>
#include "drivers/timeout/timeout_hw.h"

#ifdef __cplusplus
extern "C" {
#endif

void timer_start(void);
void delay_ms(uint32_t ms);
void timer_set(timeout_t *t, uint32_t ms);
uint8_t timer_wait(timeout_t *t);
void delay_us(uint32_t us);
uint32_t millis_time();
uint32_t micros_time();


uint64_t micros_time64(void);
#ifdef __cplusplus
}
#endif

#endif // TIME_H







