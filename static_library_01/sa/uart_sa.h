#ifndef UART_SA_H
#define UART_SA_H

#include <stdio.h>
#include <stdbool.h>
#define F_CPU	16000000UL
#include <util/delay.h>

#define USE_DOUBLE_SPEED 1

// BaudRate ***************************
#ifndef UART_BAUD_RATE
#define UART_BAUD_RATE UINT16_C(19200)
#endif

// Buffers ****************************
#ifndef UART_RX_BUFFER_SIZE
#define UART_RX_BUFFER_SIZE 128
#endif

#ifndef UART_TX_BUFFER_SIZE
#define UART_TX_BUFFER_SIZE 128
#endif

// Functions **************************
void uart_init(uint32_t baud);
bool uart_tx_busy(void);
bool uart_rx_available(void);
uint8_t uart_get_buffer_usage(bool tx);

// for printf connection **************
int uart_putchar(char c, FILE* stream);
int uart_getchar(FILE* stream);

// Overflow Flags *********************
extern volatile bool uart_rx_overflow;
extern volatile bool uart_tx_overflow;

// Enable/Disable Echo ****************
extern bool uart_echo_enabled;

#endif