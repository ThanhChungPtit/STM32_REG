#include "TIM.h"

#define CR1_CEN   (1U << 0)
#define CR1_ARPE  (1U << 7)
#define SR_UIF    (1U << 0)
#define EGR_UG    (1U << 0)
#define BDTR_MOE  (1U << 15)

/* ---------- Khởi tạo: tick = TIM_CLK / psc ---------- */
void TIM_Init(volatile TIM_TypeDef *TIMx, uint32_t psc)
{
    TIMx->CR1 &= ~CR1_CEN;
    TIMx->CNT  = 0;
    TIMx->PSC  = psc - 1;
    TIMx->ARR  = 0xFFFF;
    TIMx->EGR  = EGR_UG;      /* nạp PSC vào shadow */
    TIMx->SR   = 0;           /* xóa UIF do UG gây ra */
}

/* Tiện: đặt thẳng tần số tick (1000 = 1 ms, 1000000 = 1 us) */
void TIM_InitTick(volatile TIM_TypeDef *TIMx, uint32_t tick_hz)
{
    TIM_Init(TIMx, TIM_CLK_HZ / tick_hz);
}

/* ---------- Delay dùng chung một hàm ---------- */
static void delay_ticks(volatile TIM_TypeDef *TIMx, uint32_t ticks)
{
    while (ticks > 0) {
        uint32_t n = (ticks > 65536U) ? 65536U : ticks;   /* ARR 16 bit */
        ticks -= n;

        TIMx->ARR = n - 1;
        TIMx->CNT = 0;
        TIMx->SR  = 0;
        TIMx->CR1 |= CR1_CEN;
        while (!(TIMx->SR & SR_UIF)) {}
        TIMx->CR1 &= ~CR1_CEN;
        TIMx->SR  = 0;
    }
}

void Delay_ms(volatile TIM_TypeDef *TIMx, uint32_t ms) { delay_ticks(TIMx, ms); }
void Delay_us(volatile TIM_TypeDef *TIMx, uint32_t us) { delay_ticks(TIMx, us); }

/* ---------- PWM ---------- */
void PWM_Init(volatile TIM_TypeDef *TIMx, uint32_t arr, uint16_t channel)
{
    /* Mỗi kênh: OCxM = 110 (PWM mode 1), OCxPE = 1, CCxE = 1 */
    switch (channel) {
    case CHANNEL_1:
        TIMx->CCMR1 = (TIMx->CCMR1 & ~0x00FFU) | (6U << 4)  | (1U << 3);
        TIMx->CCER |= (1U << 0);  break;
    case CHANNEL_2:
        TIMx->CCMR1 = (TIMx->CCMR1 & ~0xFF00U) | (6U << 12) | (1U << 11);
        TIMx->CCER |= (1U << 4);  break;
    case CHANNEL_3:
        TIMx->CCMR2 = (TIMx->CCMR2 & ~0x00FFU) | (6U << 4)  | (1U << 3);
        TIMx->CCER |= (1U << 8);  break;
    case CHANNEL_4:
        TIMx->CCMR2 = (TIMx->CCMR2 & ~0xFF00U) | (6U << 12) | (1U << 11);
        TIMx->CCER |= (1U << 12); break;
    default: return;
    }

    TIMx->ARR  = arr - 1;
    TIMx->CR1 |= CR1_ARPE;                       /* preload ARR */
    if (TIMx == TIM1) TIMx->BDTR |= BDTR_MOE;    /* TIM1 bắt buộc có MOE */
    TIMx->EGR  = EGR_UG;                         /* nạp shadow */
    TIMx->SR   = 0;
    TIMx->CR1 |= CR1_CEN;
}

void Set_Duty(uint32_t ccr, volatile TIM_TypeDef *TIMx, uint16_t channel)
{
    if (ccr > TIMx->ARR + 1U) ccr = TIMx->ARR + 1U;   /* giới hạn 100% */
    switch (channel) {
    case CHANNEL_1: TIMx->CCR1 = ccr; break;
    case CHANNEL_2: TIMx->CCR2 = ccr; break;
    case CHANNEL_3: TIMx->CCR3 = ccr; break;
    case CHANNEL_4: TIMx->CCR4 = ccr; break;
    }
}
