#ifndef __LORA_H
#define __LORA_H
#include <stdint.h>

int LoRa_Init(void);   //gọi TRƯỚC scheduler. 0 = module phản hồi OK
int LoRa_SendSensor(uint8_t light, uint8_t soil, int16_t temp_x10, uint16_t hum_x10, uint8_t dht_ok);
#endif
