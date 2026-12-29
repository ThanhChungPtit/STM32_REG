#include "LoRa.h"
#include "UART.h"
#include "GPIO.h"
#include "TIM.h"
#include "FreeRTOS.h"
#include "task.h"

#define LORA_PORT  GPIOB
#define M0_PIN     GPIO_PIN_12
#define M1_PIN     GPIO_PIN_13
#define AUX_PIN    GPIO_PIN_14

#define SET_MODE(m0, m1) do { GPIO_WritePin(LORA_PORT, M0_PIN, (m0)); \
                              GPIO_WritePin(LORA_PORT, M1_PIN, (m1)); } while (0)
#define AUX_READY()  (GPIO_ReadPin(LORA_PORT, AUX_PIN) != 0)

/* Cấu hình E32: ADDH ADDL SPED CHAN OPTION
   SPED 0x1A = UART 9600 8N1, 2.4 kbps | CHAN 0x17 | OPTION 0x44 = 20 dBm, transparent
   ESP32 phải dùng đúng cùng các giá trị này */
static const uint8_t LORA_CFG[6] = { 0xC0, 0x00, 0x00, 0x1A, 0x17, 0x44 };

/* Chờ AUX = 1. in_task = 1: nhường CPU bằng vTaskDelay; 0: dùng Delay_ms (trước scheduler) */
static int wait_aux(uint32_t timeout_ms, int in_task)
{
    while (timeout_ms--) {
        if (AUX_READY()) return 0;
        if (in_task) vTaskDelay(pdMS_TO_TICKS(1));
        else         Delay_ms(TIM2, 1);
    }
    return -1;
}

int LoRa_Init(void)
{
    GPIO_Config(LORA_PORT, M0_PIN,  GPIO_MODE_OUTPUT_PP);
    GPIO_Config(LORA_PORT, M1_PIN,  GPIO_MODE_OUTPUT_PP);
    GPIO_Config(LORA_PORT, AUX_PIN, GPIO_MODE_INPUT_FLOATING);

    UART1_Init(9600);                 // E32 cấu hình luôn ở 9600 8N1
    UART1_RX_IRQ_Enable();

    /* 1. vào chế độ cấu hình (M0 = M1 = 1) */
    SET_MODE(1, 1);
    Delay_ms(TIM2, 50);
    wait_aux(1000, 0);

    /* 2. ghi cấu hình, đọc lại 6 byte phản hồi */
    uart1_rx_flush();
    uart1_write(LORA_CFG, sizeof(LORA_CFG));

    int got = 0;
    for (int t = 0; t < 1000 && got < 6; t++) {
        uint8_t b;
        if (uart1_read(&b)) got++;
        else Delay_ms(TIM2, 1);
    }
    wait_aux(2000, 0);

    /* 3. về chế độ Normal (M0 = M1 = 0) */
    SET_MODE(0, 0);
    Delay_ms(TIM2, 50);
    wait_aux(1000, 0);
    uart1_rx_flush();

    return (got == 6) ? 0 : -1;
}

/* Khung: AA 55 | LEN=7 | light soil tL tH hL hH flag | CHK (XOR từ LEN đến flag) */
int LoRa_SendSensor(uint8_t light, uint8_t soil,
                    int16_t temp_x10, uint16_t hum_x10, uint8_t dht_ok)
{
    uint8_t f[11];
    f[0] = 0xAA; f[1] = 0x55; f[2] = 7;
    f[3] = light;
    f[4] = soil;
    f[5] = (uint8_t)(temp_x10 & 0xFF);
    f[6] = (uint8_t)((temp_x10 >> 8) & 0xFF);
    f[7] = (uint8_t)(hum_x10 & 0xFF);
    f[8] = (uint8_t)(hum_x10 >> 8);
    f[9] = dht_ok;

    uint8_t chk = 0;
    for (int i = 2; i <= 9; i++) chk ^= f[i];
    f[10] = chk;

    if (wait_aux(1000, 1)) return -1;     /* module đang bận */
    uart1_write(f, sizeof(f));
    return 0;
}
