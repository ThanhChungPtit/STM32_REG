#ifndef __TIM_H
#define __TIM_H
#include <stdint.h>

typedef struct {
    volatile uint32_t CR1, CR2, SMCR, DIER, SR, EGR;
    volatile uint32_t CCMR1, CCMR2, CCER;
    volatile uint32_t CNT, PSC, ARR, RCR;
    volatile uint32_t CCR1, CCR2, CCR3, CCR4;
    volatile uint32_t BDTR, DCR, DMAR;
} TIM_TypeDef;

#define TIM1  ((TIM_TypeDef *)0x40012C00UL)
#define TIM2  ((TIM_TypeDef *)0x40000000UL)
#define TIM3  ((TIM_TypeDef *)0x40000400UL)
#define TIM4  ((TIM_TypeDef *)0x40000800UL)

#define TIM_CLK_HZ   64000000UL     /* clock đầu vào timer */

#define CHANNEL_1 1
#define CHANNEL_2 2
#define CHANNEL_3 3
#define CHANNEL_4 4

void TIM_Init(volatile TIM_TypeDef *TIMx, uint32_t psc);
void TIM_InitTick(volatile TIM_TypeDef *TIMx, uint32_t tick_hz); /* tự tính PSC */

void Delay_ms(volatile TIM_TypeDef *TIMx, uint32_t ms);  /* TIMx tick 1 ms */
void Delay_us(volatile TIM_TypeDef *TIMx, uint32_t us);  /* TIMx tick 1 us */

void PWM_Init(volatile TIM_TypeDef *TIMx, uint32_t arr, uint16_t channel);
void Set_Duty(uint32_t ccr, volatile TIM_TypeDef *TIMx, uint16_t channel);

#endif
