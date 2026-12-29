#include "DHT.h"
#include "GPIO.h"
#include "TIM.h"
#include "FreeRTOS.h"
#include "task.h"

#define DHT_PORT   GPIOB
#define DHT_PIN    GPIO_PIN_0

#define DHT_LOW()   GPIO_WritePin(DHT_PORT, DHT_PIN, 0)
#define DHT_HIGH()  GPIO_WritePin(DHT_PORT, DHT_PIN, 1)
#define DHT_READ()  GPIO_ReadPin(DHT_PORT, DHT_PIN)

void DHT_Init(void)
{
    GPIO_Config(DHT_PORT, DHT_PIN, GPIO_MODE_OUTPUT_OD);
    DHT_HIGH();
}

static int wait_level(int level, uint32_t timeout_us)
{
    while (DHT_READ() != level) {
        if (timeout_us-- == 0) return -1;
        Delay_us(TIM3, 1);
    }
    return 0;
}

int DHT_Read(int16_t *temp_x10, uint16_t *hum_x10)
{
    uint8_t d[5] = {0};

    DHT_LOW();
    vTaskDelay(pdMS_TO_TICKS(20));          //start kéo thấp >= 18 m

    taskENTER_CRITICAL();

    DHT_HIGH();
    Delay_us(TIM3, 30);

    int err = 0;
    if (wait_level(0, 100) || wait_level(1, 100) || wait_level(0, 100)) {
        err = 1;
    } else {
        for (int i = 0; i < 40 && !err; i++) {
            if (wait_level(1, 100)) { err = 1; break; }
            Delay_us(TIM3, 40);
            d[i / 8] <<= 1;
            if (DHT_READ()) d[i / 8] |= 1;
            if (wait_level(0, 100)) { err = 1; break; }
        }
    }

    taskEXIT_CRITICAL();
    DHT_HIGH();

    if (err) return -1;
    if (((d[0] + d[1] + d[2] + d[3]) & 0xFF) != d[4]) return -2;

#if DHT_TYPE == DHT_TYPE_DHT22
    *hum_x10 = (uint16_t)((d[0] << 8) | d[1]);
    int16_t t = (int16_t)(((d[2] & 0x7F) << 8) | d[3]);
    *temp_x10 = (d[2] & 0x80) ? -t : t;
#else
    *hum_x10  = (uint16_t)d[0] * 10;
    *temp_x10 = (int16_t)d[2] * 10;
#endif
    return 0;
}
