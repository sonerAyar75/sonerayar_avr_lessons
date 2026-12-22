#ifndef UART_H_
#define UART_H_

#include "Uart_Types.h"

#define UBRR_VALUE ((F_CPU / (16UL * UART_BAUD)) - 1)

void Uart_Init(void);
void Uart_SendByte(uint8_t byte);
bool Uart_ReceiveByte(uint8_t *byte);  // non-blocking
void Uart_SendString(const char *str);
bool Uart_ReadLine(char *buffer, uint8_t maxLen);


#endif // UART_H_
