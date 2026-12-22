#include "Uart.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static Uart_RxBufferType rxBuffer = { .head = 0, .tail = 0 };
static Uart_TxBufferType txBuffer = { .head = 0, .tail = 0 };

void Uart_Init(void){

	UBRR0H = (uint8_t)(UBRR_VALUE >> 8);
	UBRR0L = (uint8_t)UBRR_VALUE;
	
	// Enable transmitter and receiver
	UCSR0B |= (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0) | (1 << UDRIE0);
	
	
	// Set frame format: 8 data bits, 1 stop bit, no parity
	UCSR0C |= (1 << UCSZ01) | (1 << UCSZ00);
}

void Uart_SendByte(uint8_t data){
	uint8_t nextHead = (txBuffer.head + 1) % UART_TX_BUFFER_SIZE;

	while(nextHead == txBuffer.tail);  // Wait if buffer is full

	txBuffer.buffer[txBuffer.head] = data;
	txBuffer.head = nextHead;

	UCSR0B |= (1 << UDRIE0);  // Enable TX interrupt
}

void Uart_SendString(const char *str){
	while(*str)
		Uart_SendByte(*str++);
}

bool Uart_ReceiveByte(uint8_t *data){
	if(rxBuffer.head == rxBuffer.tail)
		return false;  // No data

	*data = rxBuffer.buffer[rxBuffer.tail];
	rxBuffer.tail = (rxBuffer.tail + 1) % UART_RX_BUFFER_SIZE;
	return true;
}

bool Uart_ReadLine(char *buffer, uint8_t maxLen){
	uint8_t ch;
	uint8_t i = 0;

	while(i < (maxLen - 1)){  // Reserve space for '\0'
	
		if(Uart_ReceiveByte(&ch)){
			if(ch == '\n' || ch == '\r')
			break;

			buffer[i++] = ch;
		}
	}

	buffer[i] = '\0';  // Null-terminate
	return (i > 0);    // Return true if any char was read
}


// RX ISR
ISR(USART_RX_vect){
	uint8_t data = UDR0;
	uint8_t nextHead = (rxBuffer.head + 1) % UART_RX_BUFFER_SIZE;

	if(nextHead != rxBuffer.tail){  // Prevent overflow
	
		rxBuffer.buffer[rxBuffer.head] = data;
		rxBuffer.head = nextHead;
	}
}

// TX ISR
ISR(USART_UDRE_vect){
	if(txBuffer.head == txBuffer.tail){
		UCSR0B &= ~(1 << UDRIE0);  // Disable TX interrupt if buffer empty
		return;
	}

	UDR0 = txBuffer.buffer[txBuffer.tail];
	txBuffer.tail = (txBuffer.tail + 1) % UART_TX_BUFFER_SIZE;
}

