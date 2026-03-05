#include "stm32f103xb.h"
#include "gpio_hw.h"
#include "../timeout/timeout_hw.h"

timeout_t timeout; 
uint8_t timeout_ms = 10;

// Initialize GPIOA clock
void gpio_A_init(void){ 
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN; // Enable GPIOA clock RCC->APB2ENR |= (1<<2);
}

// Initialize GPIOB clock
void gpio_B_init(void){
RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;// Enable GPIOB and AFIO clock
}

void gpio_SPI_init()
{
    GPIOA->CRL &= ~(0xF << (5 * 4)); // Clear mode bits for PA5 (SCK)
    GPIOA->CRL |= (0xB << (5 * 4)); // Set PA5 to Alternate Function Push-Pull output

    GPIOA->CRL &= ~(0xF << (0 * 4)); // Clear mode bits for PA0 (NSS)
    GPIOA->CRL |= (0x3 << (0 * 4)); // Set PA0 to General Purpose Output Push-Pull

    GPIOA->CRL &= ~(0xF << (6 * 4)); // Clear mode bits for PA6 (MISO)
    GPIOA->CRL |= (0x8 << (6 * 4)); // Set PA6 to Input Floating

    GPIOA->CRL &= ~ (0xF << (7 * 4)); // Clear mode bits for PA7 (MOSI)
    GPIOA->CRL |= (0xB << (7 * 4)); // Set PA7 to Alternate Function Push-Pull output
}

void lora_ctrl_gpio_init()
{
    GPIOB->CRL &= ~ (0xF << (1 * 4)); // Clear mode bits for PB1 (RST)
    GPIOB->CRL |= (0x3 << (1 * 4)); // Set PB1 to General Purpose Output Push-Pull

    GPIOA->CRL &= ~ (0xF << (1 * 4)); // Clear mode bits for PA1 (DIO0)
    GPIOA->CRL |= (0x4 << (1 * 4)); // Set PA1 to Input Floating
}

/*
void interupt_pin_init(void){
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN; // Enable AFIO clock
}
*/

void rst_low(void){
    GPIOB->BRR = (1 << 1); // Set PB1 low 
    timeout_start(&timeout, timeout_ms); // Start timeout for 10 ms
    while(!timeout_has_expired(&timeout)); // Wait until timeout has expired
}

void rst_high(void){
    GPIOB->BSRR = (1 << 1); // Set PB1 high
    timeout_start(&timeout, timeout_ms); // Start timeout for 10 ms
    while (!timeout_has_expired(&timeout)); // Wait until timeout has expired
}

void nss_low(void){
    GPIOA->BRR = (1 << 0); // Set PA0 low
}

void nss_high(void){
    GPIOA->BSRR = (1 << 0); // Set PA0 high
}

uint8_t dio0_read(void){
 return (GPIOA->IDR & (1 << 1)) ? 1 : 0; // Read PA1 state and return 1 if high, 0 if low
}