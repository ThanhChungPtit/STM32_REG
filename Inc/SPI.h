#ifndef __SPI_H
#define __SPI_H

#include <stdint.h>

#define SPI01_ADDBASE     0x40013000UL

#define SPI01_CR1         *((volatile uint32_t*)(SPI01_ADD_BASE+0x00))
#define SPI01_CR2         *((volatile uint32_t*)(SPI01_ADD_BASE+0x04))
#define SPI01_SR          *((volatile uint32_t*)(SPI01_ADD_BASE+0x08))
#define SPI01_DR          *((volatile uint32_t*)(SPI01_ADD_BASE+0x0C))
#define SPI01_CRCPR       *((volatile uint32_t*)(SPI01_ADD_BASE+0x10))
#define SPI01_RXCRCR      *((volatile uint32_t*)(SPI01_ADD_BASE+0x14))
#define SPI01_TXCRCR      *((volatile uint32_t*)(SPI01_ADD_BASE+0x18))
#define SPI01_I2SCFGR     *((volatile uint32_t*)(SPI01_ADD_BASE+0x1C))
#define SPI01_CI2SPR      *((volatile uint32_t*)(SPI01_ADD_BASE+0x20))

#endif
