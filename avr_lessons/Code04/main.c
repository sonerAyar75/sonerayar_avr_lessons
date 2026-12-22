/*
 * Code04.c
 *
 * Created: 13.10.2025 13:55:03
 * Author : Soner
 */ 

#include <stdio.h>
#include <avr/io.h>
#include "lcd.h"

static int put_char(char c, FILE *stream);
static FILE mystdout = FDEV_SETUP_STREAM(put_char, NULL, _FDEV_SETUP_WRITE);
/*
#define UART_BAUD 9600
void init_uart(void)
{
	UCSRB = (1<<TXEN);
	#if F_CPU < 2000000UL && defined(U2X)
	UCSRA = _BV(U2X);             //improve baud rate error by using 2x clk 
	UBRRL = (F_CPU / (8UL * UART_BAUD)) - 1;
	#else
	UBRRL = (F_CPU / (16UL * UART_BAUD)) - 1;
	#endif
}
*/

/*
void init_uart(void)
{
	UCSRB = (1<<RXEN) | (1<<TXEN);
	UCSRC = (1<<URSEL) | (3<<UCSZ0); // 8 bit, 1 stop bit, no parity
	UBRRH = 0;
	UBRRL = 51; //9600 baud at 8 MHz
}

*/

/*
static int put_char(char c, FILE *stream)
{
	loop_until_bit_is_set(UCSRA, UDRE); // wait for UDR to be clear
	UDR = c;    //send the character
	return 0;
}
*/
static int put_char(char c, FILE *stream)
{
	//loop_until_bit_is_set(UCSRA, UDRE); // wait for UDR to be clear
	//UDR = c;    //send the character
	lcd_putc(c);
	return 0;
}

int main(void)
{
	//init_uart();    // Initialize the uart
	lcd_init();    // Initialize the lcd (pins are defined in lcd.h)
	stdout = &mystdout;    //set the output stream -> printf writes to the lcd
	printf("Hello, world!\n");
	
	while(1)
	{
	}
}

