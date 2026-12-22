/*
 * led_abstraction.c
 *
 * Created: 2.10.2025 14:06:10
 * Author : Soner
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define LED01_DDR	DDRB
#define LED01_PORT	PORTB
#define LED02_PORT	PORTD
#define LED01	(1 << 5)

#define LED_ON(reg, bit)	do{ reg |= (1 << bit);}while(0)

int main(void){

	LED01_DDR |= LED01;
	DDRD |= (1 << 1);
	
    while (1){
		PORTB |= (1 << 5);
		LED_ON(LED02_PORT, 1);
		_delay_ms(500);
		
		PORTB &= ~(1 << 5);
		LED01_PORT &= ~LED01;
		_delay_ms(500);
		
    }
	
	return 0;
}

