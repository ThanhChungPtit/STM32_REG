#ifndef __OLED_H
#define __OLED_H
#include <stdint.h>
#include "I2C.h"

#ifndef OLED_Add
#define OLED_Add 0x3C            /* địa chỉ 7 bit (module 0.96" thường 0x3C, có loại 0x3D) */
#endif

void OLED_Init(void);
void OLED_Update(void);
void OLED_ClearBuffer(void);
void OLED_Clear(void);           /* xóa buffer + cập nhật màn hình */

void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t color);
void OLED_DrawLine(int x0, int y0, int x1, int y1, uint8_t color);
void OLED_DrawRectangle(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t color);
void OLED_DrawCircle(int x0, int y0, int r, uint8_t color);

void OLED_SetCursor(uint8_t x, uint8_t y);   /* toạ độ pixel */
void OLED_PutChar(char c);
void OLED_PutString(const char *str);
void OLED_DrawSmiley(void);

#endif
