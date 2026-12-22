/*
 * Author : Soner Ayar
 */ 

/*
	Before Main
	Main
	After Main
*/

/* 
	Tools -> External Tools... 
	Title		: Arduino
	Command		: C:\Program Files (x86)\AVRDUDESS\avrdude.exe
	Arguments	: -p atmega328p -c arduino -P COM3 -b 115200 -D -U flash:w:$(TargetDir)$(TargetName).hex:i
	
	x Use output window
*/

//Minimal AVR project with library
#include <avr/io.h>

// Look at the changing in the dependencies
#define F_CPU	16000000UL // delay macros need this
#include <util/delay.h>



int main(void)
{
	DDRB |= (1<<5);
	PORTB |= (1<<5);
	//PORTB &= ~(1<<5);
	
}

// If we don't use <avr/io.h> library we take errors...
// 'DDRB' undeclared (first use in this function)
// 'PORTB' undeclared (first use in this function)

// Look at the "Dependencies"

