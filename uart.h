#ifndef _UART_H
#define _UART_H

#include "mcu.h"
#include "string.h"

#define UART_1 1
#define UART_2 2
#define UART_3 3

#define UART1_GROUP 0
#define UART2_GROUP 0
#define UART3_GROUP 1

void uart_init(uint8_t uartNo, uint32_t baud_rate);

uint8_t uart_send1(uint8_t uartNo, uint8_t ch);

uint8_t uart_sendN(uint8_t uartNo ,uint16_t len ,uint8_t* buff);

uint8_t uart_send_string(uint8_t uartNo, uint8_t *buff);

uint8_t uart_re1(uint8_t uartNo,uint8_t *fp);

uint8_t uart_reN(uint8_t uartNo ,uint16_t len ,uint8_t *buff);

void uart_enable_re_int(uint8_t uartNo);

void uart_disable_re_int(uint8_t uartNo);

uint8_t uart_get_re_int(uint8_t uartNo);

void uart_deinit(uint8_t uartNo);

#endif
