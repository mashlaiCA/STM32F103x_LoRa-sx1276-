#include "time.h"
#include "drivers/timeout/timeout_hw.h"
#include "drivers/tim2/tim2_hw.h"



void timer_start(void)
{
   timer_init();
}

void delay_ms(uint32_t ms)
{
   delay_hw_ms(ms);
}

void timer_set(timeout_t *t, uint32_t ms)
{
   timeout_start(t, ms);
}

uint8_t timer_wait(timeout_t *t)
{
   return timeout_has_expired(t);
}

void delay_us(uint32_t us){
   delay_hw_us(us);
}

uint32_t millis_time(){
   return millis_hw();
}

uint32_t micros_time(){
   return micros_hw();
}

