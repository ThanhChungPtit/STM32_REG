#include "I2C.h"


/* Tên bit cho dễ đọc */
#define START_BIT   (1U << 8)
#define STOP_BIT    (1U << 9)
#define ACK_BIT     (1U << 10)

#define FLAG_SB     (1U << 0)   /* đã phát START          */
#define FLAG_ADDR   (1U << 1)   /* địa chỉ được chấp nhận */
#define FLAG_BTF    (1U << 2)   /* gửi xong 1 byte        */
#define FLAG_RXNE   (1U << 6)   /* có dữ liệu nhận        */
#define FLAG_TXE    (1U << 7)   /* sẵn sàng gửi byte mới  */
#define FLAG_AF     (1U << 10)  /* bị từ chối (NACK)      */

void I2C_Init(void) {
	I2C_BASE->CR1 &=~ (1<<0) ;
	I2C_BASE->CR2 = 32 ;
	I2C_BASE->TRISE = 33 ;
	I2C_BASE->CCR=160 ;
	I2C_BASE->CR1 |=(1<<0) ;
}
void I2C_Start(void) {
	I2C_BASE->CR1 |=START_BIT ;
	while(!(I2C_BASE->SR1 & FLAG_SB)){}
}
void I2C_Stop(void) {
	I2C_BASE->CR1 |= STOP_BIT ;
}
int I2C_SendAddress(uint8_t addr, uint8_t read)
{
    I2C_BASE->DR = (addr << 1) | read;

    /* Chờ thiết bị trả lời: ADDR (có) hoặc AF (không có) */
    while (!(I2C_BASE->SR1 & (FLAG_ADDR | FLAG_AF))) {}

    if (I2C_BASE->SR1 & FLAG_AF) {           /* không có ai trả lời */
        I2C_BASE->SR1 &= ~FLAG_AF;
        I2C_Stop();
        return -1;
    }
    return 0;    /* cờ ADDR vẫn còn, sẽ xóa ở hàm sau */
}
void I2C_ClearADDR(void)
{
    (void)I2C_BASE->SR1;
    (void)I2C_BASE->SR2;
}
void I2C_WriteByte(uint8_t data) {
	while(!(I2C_BASE->SR1 & FLAG_TXE)) {} //Data register not empty
	I2C_BASE->DR = (data) ;
	while(!(I2C_BASE->SR1 & (1<<2))) {}//: Data byte transfer not done(BTF)
}
uint8_t I2C_ReadByte(void)
{
    I2C_BASE->CR1 &= ~ACK_BIT;               /* byte cuối: không ACK */
    I2C_ClearADDR();
    I2C_Stop();                              /* hẹn STOP sau byte này */
    while (!(I2C_BASE->SR1 & FLAG_RXNE)) {}  /* chờ có dữ liệu */
    return (uint8_t)I2C_BASE->DR;
}

/* =================== HÀM TIỆN DỤNG =================== */

/* Ghi 1 giá trị vào thanh ghi `reg` của thiết bị `addr` */
int I2C_WriteReg(uint8_t addr, uint8_t reg, uint8_t value)
{
    I2C_Start();
    if (I2C_SendAddress(addr, 0) != 0) return -1;
    I2C_ClearADDR();
    I2C_WriteByte(reg);        /* nói: tôi muốn ghi vào thanh ghi nào */
    I2C_WriteByte(value);      /* giá trị cần ghi */
    I2C_Stop();
    return 0;
}

/* Đọc 1 byte từ thanh ghi `reg` của thiết bị `addr` */
int I2C_ReadReg(uint8_t addr, uint8_t reg, uint8_t *value)
{
    /* Pha 1: nói cho thiết bị biết muốn đọc thanh ghi nào */
    I2C_Start();
    if (I2C_SendAddress(addr, 0) != 0) return -1;
    I2C_ClearADDR();
    I2C_WriteByte(reg);

    /* Pha 2: START lặp, chuyển sang chế độ ĐỌC */
    I2C_BASE->CR1 |= ACK_BIT;
    I2C_Start();
    if (I2C_SendAddress(addr, 1) != 0) return -1;
    *value = I2C_ReadByte();
    return 0;
}
