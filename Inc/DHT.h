/* DHT.h */
#ifndef __DHT_H
#define __DHT_H
#include <stdint.h>

#define DHT_TYPE_DHT11  11
#define DHT_TYPE_DHT22  22
#define DHT_TYPE        DHT_TYPE_DHT11

void DHT_Init(void);
// trả 0 = OK; temp_x10: 285 = 28.5 °C; hum_x10: 652 = 65.2 %
int  DHT_Read(int16_t *temp_x10, uint16_t *hum_x10);
#endif
