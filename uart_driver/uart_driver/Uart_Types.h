#ifndef UART_TYPES_H_
#define UART_TYPES_H_

#include <stdint.h>
#include "Uart_Cfg.h"

#define bool	_Bool
#define false	0
#define true	1

typedef struct{
	uint8_t buffer[UART_RX_BUFFER_SIZE];
	volatile uint8_t head;
	volatile uint8_t tail;
}Uart_RxBufferType;

typedef struct{
	uint8_t buffer[UART_TX_BUFFER_SIZE];
	volatile uint8_t head;
	volatile uint8_t tail;
}Uart_TxBufferType;

#endif // UART_TYPES_H_
