#ifndef DMA_H_
#define DMA_H_

#include <stdint.h>

#define DMA1_BASE       0x40020000UL

#define DMA1_ISR        (*((volatile uint32_t*)(DMA1_BASE + 0x00)))
#define DMA1_IFCR       (*((volatile uint32_t*)(DMA1_BASE + 0x04)))

/* Kênh 1 (ADC1) */
#define DMA1_CCR1       (*((volatile uint32_t*)(DMA1_BASE + 0x08)))
#define DMA1_CNDTR1     (*((volatile uint32_t*)(DMA1_BASE + 0x0C)))
#define DMA1_CPAR1      (*((volatile uint32_t*)(DMA1_BASE + 0x10)))
#define DMA1_CMAR1      (*((volatile uint32_t*)(DMA1_BASE + 0x14)))

/* Kênh 5 (USART1_RX): offset = 0x08 + 0x14*(5-1) = 0x58 */
#define DMA1_CCR5       (*((volatile uint32_t*)(DMA1_BASE + 0x58)))
#define DMA1_CNDTR5     (*((volatile uint32_t*)(DMA1_BASE + 0x5C)))
#define DMA1_CPAR5      (*((volatile uint32_t*)(DMA1_BASE + 0x60)))
#define DMA1_CMAR5      (*((volatile uint32_t*)(DMA1_BASE + 0x64)))

#define RCC_AHBENR      (*((volatile uint32_t*)(0x40021000UL + 0x14)))

void DMA1_Ch1_ADC1_Init(uint32_t memory_addr, uint16_t size);
void DMA1_Ch5_USART1_RX_Init(uint32_t memory_addr, uint16_t size);

#endif
