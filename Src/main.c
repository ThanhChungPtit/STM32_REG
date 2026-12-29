#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "RCC.h"
#include "GPIO.h"
#include "TIM.h"
#include "ADC.h"
#include "DMA.h"
#include "I2C.h"
#include "OLED.h"
#include "DHT.h"
#include "LoRa.h"

uint32_t SystemCoreClock = 64000000;

#define NUM_ADC 4

typedef struct {
    uint8_t  light_percent;     /* trung bình 2 cảm biến ánh sáng */
    uint8_t  soil_percent;      /* trung bình 2 cảm biến độ ẩm đất */
    int16_t  temp_x10;
    uint16_t hum_x10;
    uint8_t  dht_ok;
} SensorData_t;

static QueueHandle_t xDisplayQueue = NULL;
static QueueHandle_t xLoRaQueue    = NULL;

volatile uint16_t adc_buffer[NUM_ADC];
uint8_t adc_channels[NUM_ADC] = {ADC_CHANNEL_0, ADC_CHANNEL_1, ADC_CHANNEL_2, ADC_CHANNEL_3};

static void vTaskReadSensor(void *p);
static void vTaskDisplay(void *p);
static void vTaskLoRa(void *p);

int main(void)
{
    RCC_Config();                         // 64 MHz
    RCC_Enable_PortA();
    RCC_Enable_PortB();
    RCC_Enable_TIM2();
    RCC_Enable_TIM3();
    RCC_Enable_ADC01();
    RCC_Enable_I2C01();
    RCC_Enable_UART1();

    GPIO_Config(GPIOA, GPIO_PIN_0, GPIO_MODE_INPUT_ANALOG);   // ánh sáng 1
    GPIO_Config(GPIOA, GPIO_PIN_1, GPIO_MODE_INPUT_ANALOG);   // ánh sáng 2
    GPIO_Config(GPIOA, GPIO_PIN_2, GPIO_MODE_INPUT_ANALOG);   // độ ẩm đất 1
    GPIO_Config(GPIOA, GPIO_PIN_3, GPIO_MODE_INPUT_ANALOG);   // độ ẩm đất 2
    GPIO_Config(GPIOB, GPIO_PIN_6, AF_MODE_OUTPUT_OD);
    GPIO_Config(GPIOB, GPIO_PIN_7, AF_MODE_OUTPUT_OD);

    TIM_Init(TIM2, 64000);                // tick 1 ms (Delay_ms)
    TIM_Init(TIM3, 64);                   // tick 1 us (Delay_us, DHT)

    DMA1_Ch1_ADC1_Init((uint32_t)adc_buffer, NUM_ADC);   // DMA trước
    ADC01_Init_MultiChannel(adc_channels, NUM_ADC);      // ADC sau

    I2C_Init();
    OLED_Init();
    DHT_Init();
    LoRa_Init();                          // cấu hình E32, trả 0 nếu module phản hồi

    xDisplayQueue = xQueueCreate(1, sizeof(SensorData_t));
    xLoRaQueue    = xQueueCreate(1, sizeof(SensorData_t));

    if (xDisplayQueue && xLoRaQueue) {
        xTaskCreate(vTaskReadSensor, "Sensor",  300, NULL, 2, NULL);
        xTaskCreate(vTaskDisplay,    "Display", 712, NULL, 1, NULL);
        xTaskCreate(vTaskLoRa,       "LoRa",    300, NULL, 1, NULL);
        vTaskStartScheduler();
    }
    while (1) {}
}

/* ---- Đọc cảm biến mỗi 2 s ---- */
static void vTaskReadSensor(void *p)
{
    SensorData_t d;
    while (1) {
        uint32_t light_raw = ((uint32_t)adc_buffer[0] + adc_buffer[1]) / 2;
        uint32_t soil_raw  = ((uint32_t)adc_buffer[2] + adc_buffer[3]) / 2;

        d.light_percent = 100 - (light_raw * 100) / 4095;
        d.soil_percent  = 100 - (soil_raw  * 100) / 4095;

        d.dht_ok = (DHT_Read(&d.temp_x10, &d.hum_x10) == 0);
        if (!d.dht_ok) { d.temp_x10 = 0; d.hum_x10 = 0; }

        xQueueOverwrite(xDisplayQueue, &d);
        xQueueOverwrite(xLoRaQueue, &d);

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

static void format_x10(char *out, size_t n, const char *label, int v_x10, const char *unit)
{
    snprintf(out, n, "%s%s%d.%d%s", label, (v_x10 < 0) ? "-" : "",
             abs(v_x10) / 10, abs(v_x10) % 10, unit);
}

static void vTaskDisplay(void *p)
{
    SensorData_t d;
    char line[24];

    while (1) {
        if (xQueueReceive(xDisplayQueue, &d, portMAX_DELAY) == pdPASS) {
            OLED_ClearBuffer();

            OLED_SetCursor(0, 0);
            OLED_PutString("-- CAM BIEN --");

            snprintf(line, sizeof(line), "ANH SANG : %3d%%", d.light_percent);
            OLED_SetCursor(0, 12); OLED_PutString(line);

            snprintf(line, sizeof(line), "AM DAT   : %3d%%", d.soil_percent);
            OLED_SetCursor(0, 24); OLED_PutString(line);

            if (d.dht_ok) {
                format_x10(line, sizeof(line), "NHIET DO : ", d.temp_x10, "C");
                OLED_SetCursor(0, 36); OLED_PutString(line);
                format_x10(line, sizeof(line), "AM KK    : ", (int)d.hum_x10, "%");
                OLED_SetCursor(0, 48); OLED_PutString(line);
            } else {
                OLED_SetCursor(0, 36); OLED_PutString("DHT: LOI DOC");
            }
            OLED_Update();
        }
    }
}

/* ---- Gửi LoRa ---- */
static void vTaskLoRa(void *p)
{
    SensorData_t d;
    while (1) {
        if (xQueueReceive(xLoRaQueue, &d, portMAX_DELAY) == pdPASS) {
            LoRa_SendSensor(d.light_percent, d.soil_percent,
                            d.temp_x10, d.hum_x10, d.dht_ok);
        }
    }
}
