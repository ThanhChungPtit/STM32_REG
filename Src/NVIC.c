#include "NVIC.h"

/* Ưu tiên: mỗi IRQ có 1 byte riêng, bắt đầu từ 0xE000E400.
   F103 chỉ dùng 4 bit CAO của byte nên phải dịch trái 4. */
static void set_priority(uint8_t irq, uint8_t priority)
{
    volatile uint8_t *ipr = (volatile uint8_t *)(0xE000E400UL + irq);
    *ipr = (uint8_t)(priority << 4);
}

void NVIC_Enable(uint8_t irq, uint8_t priority)
{
    set_priority(irq, priority);

    if (irq < 32) {
        NVIC_ISER0 = (1UL << irq);            // IRQ 0..31: bit = irq
    } else {
        NVIC_ISER1 = (1UL << (irq - 32));     // IRQ 32..63: bit = irq - 32
    }
}

void NVIC_Disable(uint8_t irq)
{
    if (irq < 32) {
        NVIC_ICER0 = (1UL << irq);
    } else {
        NVIC_ICER1 = (1UL << (irq - 32));
    }
}
