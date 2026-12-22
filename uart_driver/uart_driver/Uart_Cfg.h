#ifndef UART_CFG_H_
#define UART_CFG_H_

#pragma once

#define F_CPU       16000000UL
#define UART_BAUD   9600

#if (UART_BAUD>9600)
 #error "baud rate!!!"
#endif

#define UART_RX_BUFFER_SIZE 64
#define UART_TX_BUFFER_SIZE 64

#endif // UART_CFG_H_
