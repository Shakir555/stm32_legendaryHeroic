// Author: Shakir Salam
// Title: Optimized USART Communication (Bare-Metal)

// Libraries
#include <stdint.h>

// Base addresses
#define RCC_BASE    0x40021000
#define GPIOA_BASE  0x40010800
#define USART1_BASE 0x40013800

// Registers
#define RCC_APB2ENR   (*(volatile uint32_t *)(RCC_BASE + 0x18))
#define GPIOA_CRL     (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_CRH     (*(volatile uint32_t *)(GPIOA_BASE + 0x04))
#define USART1_SR     (*(volatile uint32_t *)(USART1_BASE + 0x00))
#define USART1_DR     (*(volatile uint32_t *)(USART1_BASE + 0x04))
#define USART1_BRR    (*(volatile uint32_t *)(USART1_BASE + 0x08))
#define USART1_CR1    (*(volatile uint32_t *)(USART1_BASE + 0x0C))

// Bit definitions
#define RCC_APB2ENR_IOPAEN (1 << 2)
#define RCC_APB2ENR_USART1EN (1 << 14)
#define USART_CR1_UE     (1 << 13)
#define USART_CR1_TE     (1 << 3)
#define USART_CR1_RE     (1 << 2)
#define USART_SR_TXE     (1 << 7)
#define USART_SR_RXNE    (1 << 5)

// Function to initialize USART1 at 9600 baud, 8N1
void USART1_Init(void)
{
    // 1. Enable clocks
    RCC_APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_USART1EN;

    // 2. Configure PA9 (TX) as Alternate Function Push-Pull, 50 MHz
    // Clear CNF9[1:0] + MODE9[1:0]
    GPIOA_CRH &= ~(0xF << 4);
    // MODE9=11 (output 50MHz), CNF9=10 (AF Push-Pull)
    GPIOA_CRH |=  (0xB << 4);

    // 3. Configure PA10 (RX) as input floating
    GPIOA_CRH &= ~(0xF << 8);
    // MODE10=00 (input), CNF10=01 (floating input)
    GPIOA_CRH |=  (0x4 << 8);

    // 4. Configure baud rate (assuming 8 MHz PCLK2)
    // BRR = PCLK2 / baud = 8,000,000 / 9600 ≈ 833 = 0x0341
    USART1_BRR = 0x341;

    // 5. Enable USART, TX and RX
    USART1_CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
}

// Send a character
void USART1_SendChar(char c)
{
    while (!(USART1_SR & USART_SR_TXE));
    USART1_DR = c;
}

// Receive a character
char USART1_ReceiveChar(void)
{
    while (!(USART1_SR & USART_SR_RXNE));
    return USART1_DR;
}

// Send a string
void USART1_SendString(const char *str)
{
    while (*str) {
        USART1_SendChar(*str++);
    }
}

int main(void)
{
    USART1_Init();
    USART1_SendString("Hello from STM32 bare-metal!\r\n");

    while (1) {
    	// echo back
        char c = USART1_ReceiveChar();
        USART1_SendChar(c);
    }
}
