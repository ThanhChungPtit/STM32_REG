#ifndef __I2C_H
#define __I2C_H

#include <stdint.h>

typedef struct {
	volatile uint32_t CR1 ;
	volatile uint32_t CR2 ;
	volatile uint32_t OAR1 ;
	volatile uint32_t OAR2 ;
	volatile uint32_t DR ;
	volatile uint32_t SR1 ;
	volatile uint32_t SR2 ;
	volatile uint32_t CCR ;
	volatile uint32_t TRISE ;

} I2C_TypeDef ;

#define I2C_BASE ((volatile I2C_TypeDef *) 0x40005400)

void    I2C_Init(void);
void    I2C_Start(void);
void    I2C_Stop(void);
int     I2C_SendAddress(uint8_t addr, uint8_t read);  /* 0 = OK, -1 = không có thiết bị */
void    I2C_ClearADDR(void);
void    I2C_WriteByte(uint8_t data);
uint8_t I2C_ReadByte(void);          /* đọc byte CUỐI (có NACK + STOP) */

/* Hàm tiện dụng */
int     I2C_WriteReg(uint8_t addr, uint8_t reg, uint8_t value);
int     I2C_ReadReg (uint8_t addr, uint8_t reg, uint8_t *value);

#endif
