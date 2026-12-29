#ifndef __UART_H
#define __UART_H
#include <stdint.h>

#define UART_ADD_BASE   0x40013800UL   /* USART1 */
#define UART_PCLK_HZ    64000000UL     /* PCLK2: đổi nếu APB2 bị chia */
#define UART_RB_SIZE    128U           /* phải là lũy thừa 2 */

#define USART1_SR   (*((volatile uint32_t *)(UART_ADD_BASE + 0x00)))
#define USART1_DR   (*((volatile uint32_t *)(UART_ADD_BASE + 0x04)))
#define USART1_BRR  (*((volatile uint32_t *)(UART_ADD_BASE + 0x08)))
#define USART1_CR1  (*((volatile uint32_t *)(UART_ADD_BASE + 0x0C)))
#define USART1_CR2  (*((volatile uint32_t *)(UART_ADD_BASE + 0x10)))
#define USART1_CR3  (*((volatile uint32_t *)(UART_ADD_BASE + 0x14)))

void     UART1_Init(uint32_t baud);        /* chưa bao gồm bật clock USART1/GPIOA */
void     uart1_putc(char c);
void     uart1_puts(const char *s);
void     uart1_write(const uint8_t *p, uint16_t n);   /* gửi mảng, chờ TC */
void     uart1_flush(void);                           /* chờ byte cuối ra hết */

void     UART1_RX_IRQ_Enable(void);
int      uart1_read(uint8_t *out);                    /* 1 nếu có byte */
uint16_t uart1_available(void);
void     uart1_rx_flush(void);                        /* xóa ring buffer */

#endif
