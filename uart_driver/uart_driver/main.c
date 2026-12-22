#include "Uart.h"
#include <avr/interrupt.h>
#include <stdlib.h>

char uartLine[64];

#define TEST	1

int main(void){
	Uart_Init();
	sei();
	
#if defined(TEST)
//#error "TEST"
	
	itoa(56, uartLine, 10);
	
	Uart_SendString(uartLine);


#else
	Uart_SendString("Uart Ready!\n\rEnter text:\r\n");

	while(1){
		if(Uart_ReadLine(uartLine, sizeof(uartLine))){
			Uart_SendString("You said: ");
			Uart_SendString(uartLine);
			Uart_SendString("\r\n");
		}
	}
#endif
}



