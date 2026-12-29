#include "OLED.h"
#include "TIM.h"
#include "FONT.h"
#include <stdlib.h>

static uint8_t OLED_Buffer[1024];     /* 128 cột x 8 page */
static uint8_t cur_x = 0, cur_y = 0;  /* con trỏ chữ (pixel) */

/* ================= TẦNG I2C ================= */

/* Một giao dịch: control byte + len byte dữ liệu
   control = 0x00: các byte sau là LỆNH
   control = 0x40: các byte sau là DỮ LIỆU hiển thị */
static int OLED_Write(uint8_t control, const uint8_t *data, uint16_t len)
{
    I2C_Start();
    if (I2C_SendAddress(OLED_Add, 0) != 0) return -1;   /* không thấy OLED */
    I2C_ClearADDR();

    I2C_WriteByte(control);
    for (uint16_t i = 0; i < len; i++) {
        I2C_WriteByte(data[i]);
    }
    I2C_Stop();
    return 0;
}

static void OLED_WriteCommand(uint8_t cmd)
{
    OLED_Write(0x00, &cmd, 1);
}

/* ================= KHỞI TẠO ================= */

void OLED_Init(void)
{
    Delay_ms(TIM2, 100);              /* chờ nguồn OLED ổn định */

    static const uint8_t init_cmds[] = {
        0xAE,             /* Display OFF */
        0x20, 0x00,       /* Horizontal addressing mode (tự tăng cột, hết hàng sang page mới) */
        0xB0,             /* page start = 0 */
        0xC8,             /* COM scan từ trên xuống (lật dọc) */
        0x00, 0x10,       /* cột thấp/cao = 0 */
        0x40,             /* start line = 0 */
        0x81, 0xFF,       /* độ tương phản tối đa */
        0xA1,             /* segment remap (lật ngang) */
        0xA6,             /* hiển thị bình thường */
        0xA8, 0x3F,       /* multiplex 64 hàng */
        0xA4,             /* hiển thị theo RAM */
        0xD3, 0x00,       /* display offset = 0 */
        0xD5, 0xF0,       /* clock divide */
        0xD9, 0x22,       /* pre-charge */
        0xDA, 0x12,       /* COM pins */
        0xDB, 0x20,       /* VCOMH */
        0x8D, 0x14,       /* bật charge pump (bắt buộc với module 0.96") */
        0xAF              /* Display ON */
    };
    OLED_Write(0x00, init_cmds, sizeof(init_cmds));   /* gửi cả chuỗi lệnh 1 lần */

    OLED_Clear();
}

/* ================= ĐẨY BUFFER LÊN MÀN HÌNH ================= */

void OLED_Update(void)
{
    /* Đặt vùng ghi: cột 0..127, page 0..7 */
    static const uint8_t area[] = { 0x21, 0, 127, 0x22, 0, 7 };
    OLED_Write(0x00, area, sizeof(area));

    /* Gửi toàn bộ 1024 byte trong một giao dịch */
    OLED_Write(0x40, OLED_Buffer, 1024);
}

void OLED_ClearBuffer(void)
{
    for (uint16_t i = 0; i < 1024; i++) OLED_Buffer[i] = 0x00;
}

void OLED_Clear(void)
{
    OLED_ClearBuffer();
    OLED_Update();
}

/* ================= VẼ VÀO BUFFER ================= */

void OLED_DrawPixel(uint8_t x, uint8_t y, uint8_t color)
{
    if (x >= 128 || y >= 64) return;

    if (color) OLED_Buffer[x + (y / 8) * 128] |=  (1U << (y % 8));
    else       OLED_Buffer[x + (y / 8) * 128] &= ~(1U << (y % 8));
}

void OLED_DrawLine(int x0, int y0, int x1, int y1, uint8_t color)
{
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy, e2;

    while (1) {
        OLED_DrawPixel(x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void OLED_DrawRectangle(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t color)
{
    OLED_DrawLine(x,     y,     x + w, y,     color);
    OLED_DrawLine(x,     y + h, x + w, y + h, color);
    OLED_DrawLine(x,     y,     x,     y + h, color);
    OLED_DrawLine(x + w, y,     x + w, y + h, color);
}

void OLED_DrawCircle(int x0, int y0, int r, uint8_t color)
{
    int x = r, y = 0, err = 0;

    while (x >= y) {
        OLED_DrawPixel(x0 + x, y0 + y, color);
        OLED_DrawPixel(x0 + y, y0 + x, color);
        OLED_DrawPixel(x0 - y, y0 + x, color);
        OLED_DrawPixel(x0 - x, y0 + y, color);
        OLED_DrawPixel(x0 - x, y0 - y, color);
        OLED_DrawPixel(x0 - y, y0 - x, color);
        OLED_DrawPixel(x0 + y, y0 - x, color);
        OLED_DrawPixel(x0 + x, y0 - y, color);

        if (err <= 0) { y += 1; err += 2 * y + 1; }
        if (err > 0)  { x -= 1; err -= 2 * x + 1; }
    }
}

/* ================= CHỮ (vẽ vào buffer) ================= */

void OLED_SetCursor(uint8_t x, uint8_t y)
{
    cur_x = x;
    cur_y = y;
}

void OLED_PutChar(char c)
{
    if (c == '\n') { cur_x = 0; cur_y += 8; return; }
    if (c < 32 || c > 126) c = ' ';

    if (cur_x + 6 > 128) { cur_x = 0; cur_y += 8; }   /* tự xuống dòng */
    if (cur_y + 8 > 64) return;                       /* hết màn hình */

    const uint8_t *glyph = &Font5x7[(c - 32) * 5];

    for (uint8_t col = 0; col < 5; col++) {
        for (uint8_t row = 0; row < 7; row++) {
            OLED_DrawPixel(cur_x + col, cur_y + row, (glyph[col] >> row) & 1);
        }
    }
    cur_x += 6;      /* 5 cột chữ + 1 cột trống */
}

void OLED_PutString(const char *str)
{
    while (*str) OLED_PutChar(*str++);
}

/* ================= HÌNH MẶT CƯỜI ================= */

void OLED_DrawSmiley(void)
{
    OLED_ClearBuffer();

    OLED_DrawCircle(64, 32, 30, 1);                 /* khuôn mặt */

    OLED_DrawPixel(54, 25, 1); OLED_DrawPixel(55, 25, 1);   /* mắt trái */
    OLED_DrawPixel(73, 25, 1); OLED_DrawPixel(74, 25, 1);   /* mắt phải */

    OLED_DrawLine(54, 45, 60, 50, 1);               /* miệng */
    OLED_DrawLine(60, 50, 68, 50, 1);
    OLED_DrawLine(68, 50, 74, 45, 1);

    OLED_Update();
}
