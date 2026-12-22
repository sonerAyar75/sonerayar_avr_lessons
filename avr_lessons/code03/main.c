/*
 * Author : Soner Ayar
 */ 

// There isn't any external library. Even "libc"
// Because there is no need at this point

#define uint8  unsigned char
#define uint16 unsigned short
#define uint32 unsigned long

// For future usage... we can add one mode definition
#define Reg_Type uint8

// This is for abstraction -> more professional
#define ADDR_PINB	0x23
#define ADDR_DDRB	0x24
#define ADDR_PORTB	0x25

// We see "_IO" in the projects codes...
// This means that the physical memory address can be changed outside of program code.
#define _IO	volatile

#define PINB  (*(_IO Reg_Type*)ADDR_PINB)
#define DDRB  (*(_IO Reg_Type*)ADDR_DDRB)
#define PORTB (*(_IO Reg_Type*)ADDR_PORTB)

// For better testing the code working
// We add delay function
// One pass of the asm loop is 4 cycles (sbiw = 2, brne = 2).
// 4000 passes = 16000 cycles = 1 ms at 16 MHz.
// It is written in asm so the time doesn't change with the optimization level (-Og / -Os).
void delay_ms(uint32 ms)
{
	while(ms--)
	{
		uint16 n = 4000;
		__asm__ __volatile__(
			"1: sbiw %0,1 \n\t"
			"brne 1b"
			: "+w" (n)
		);
	}
}


int main(void)
{
	
	DDRB |= (1<<5);
	
	while(1)
	{
		PORTB ^= (1<<5);
		delay_ms(1000);
	}

}

