#ifndef _SPI_H
#define _SPI_H
#include "string.h"
#include "gec.h"
#include "uart.h"

#define SPI_1  0
#define SPI_2  1
#define SPI_3  2

#define SPI_MASTER  1
#define SPI_SLAVE  0

void spi_init(uint8_t No,uint8_t MSTR,uint16_t BaudRate,uint8_t CPOL,uint8_t CPHA);

uint8_t spi_send1(uint8_t No,uint8_t data);

uint8_t spi_sendN(uint8_t No,uint8_t n,uint8_t data[]);

uint8_t spi_receive1(uint8_t No);

uint8_t spi_receiveN(uint8_t No,uint8_t n,uint8_t data[]);

void spi_enable_re_int(uint8_t No);

void spi_disable_re_int(uint8_t No);

#endif