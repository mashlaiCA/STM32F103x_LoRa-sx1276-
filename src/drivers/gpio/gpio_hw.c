#include "stm32f1xx.h"
#include "gpio_hw.h"
#include "../tim2/tim2_hw.h"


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


void rst_low(void){
    GPIOB->BRR = (1 << 1); // Set PB1 low 
    delay_hw_ms(10); 
}

void rst_high(void){
    GPIOB->BSRR = (1 << 1); // Set PB1 high
     delay_hw_ms(10); 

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