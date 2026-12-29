#ifndef __NVIC_H
#define __NVIC_H
#include <stdint.h>

/* ---------- Thanh ghi ISER: BẬT ngắt (ghi 1 để bật, ghi 0 không có tác dụng) ---------- */
#define NVIC_ISER0  (*((volatile uint32_t *)0xE000E100UL))   //IRQ  0..31
#define NVIC_ISER1  (*((volatile uint32_t *)0xE000E104UL))   //IRQ 32..63

/* ---------- Thanh ghi ICER: TẮT ngắt (ghi 1 để tắt) ---------- */
#define NVIC_ICER0  (*((volatile uint32_t *)0xE000E180UL))
#define NVIC_ICER1  (*((volatile uint32_t *)0xE000E184UL))

/* ---------- Thanh ghi ICPR: xóa trạng thái chờ (pending) ---------- */
#define NVIC_ICPR0  (*((volatile uint32_t *)0xE000E280UL))
#define NVIC_ICPR1  (*((volatile uint32_t *)0xE000E284UL))

/* ---------- Số IRQ của STM32F103 ---------- */
#define IRQ_EXTI0     6
#define IRQ_DMA1_CH1  11
#define IRQ_ADC1_2    18
#define IRQ_TIM2      28
#define IRQ_TIM3      29
#define IRQ_I2C1_EV   31
#define IRQ_USART1    37
#define IRQ_USART2    38

void NVIC_Enable(uint8_t irq, uint8_t priority);   /* priority 0..15, số nhỏ = ưu tiên cao */
void NVIC_Disable(uint8_t irq);

#endif
