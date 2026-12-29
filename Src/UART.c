#include "UART.h"
#include "GPIO.h"
#include "NVIC.h"

#define SR_ORE     (1U << 3)
#define SR_RXNE    (1U << 5)
#define SR_TC      (1U << 6)
#define SR_TXE     (1U << 7)
#define CR1_RE     (1U << 2)
#define CR1_TE     (1U << 3)
#define CR1_RXNEIE (1U << 5)
#define CR1_UE     (1U << 13)

static volatile uint8_t  rb[UART_RB_SIZE];
static volatile uint16_t head = 0, tail = 0;


void UART1_Init(uint32_t baud)
{
    GPIO_Config(GPIOA, GPIO_PIN_9,  AF_MODE_OUTPUT_PP);
    GPIO_Config(GPIOA, GPIO_PIN_10, GPIO_MODE_INPUT_FLOATING);

    USART1_CR1 = 0;
    USART1_CR2 = 0;
    USART1_CR3 = 0;
    USART1_BRR = (UART_PCLK_HZ + baud / 2U) / baud;
    USART1_CR1 = CR1_TE | CR1_RE;
    USART1_CR1 |= CR1_UE;                 // bật UE sau cùng
}

void uart1_putc(char c)
{
    while (!(USART1_SR & SR_TXE)) {}
    USART1_DR = (uint8_t)c;
}

void uart1_flush(void)
{
    while (!(USART1_SR & SR_TC)) {}
}

void uart1_puts(const char *s)
{
    while (*s) uart1_putc(*s++);
    uart1_flush();
}

void uart1_write(const uint8_t *p, uint16_t n)
{
    while (n--) uart1_putc((char)*p++);
    uart1_flush();
}

void UART1_RX_IRQ_Enable(void)
{
    head = tail = 0;
    USART1_CR1 |= CR1_RXNEIE;          //công tắc 1: Bật ngắt từ ngoại vi
    NVIC_Enable(IRQ_USART1, 6);        // công tắc 2:Bật ngắt từ NVIC, ưu tiên 6
}

void USART1_IRQHandler(void)
{
    uint32_t sr = USART1_SR;
    if (sr & SR_ORE) { (void)USART1_DR; }
    if (sr & SR_RXNE) {
        uint8_t b = (uint8_t)(USART1_DR & 0xFF);
        uint16_t next = (head + 1U) & (UART_RB_SIZE - 1U);
        if (next != tail) { rb[head] = b; head = next; }
    }
}

int uart1_read(uint8_t *out)
{
    if (head == tail) return 0;
    *out = rb[tail];
    tail = (tail + 1U) & (UART_RB_SIZE - 1U);
    return 1;
}

uint16_t uart1_available(void)
{
    return (head - tail) & (UART_RB_SIZE - 1U);
}

void uart1_rx_flush(void)
{
    tail = head;
}
