
//#include "Digital_Out.h"
#include <stdio.h>
#include <avr/io.h>
#define F_CPU 16000000UL 
#include <util/delay.h>

typedef uint8_t regType;
#define ADDR_GPIO_A	UINT8_C(0x20)
#define ADDR_GPIO_B	UINT8_C(0x23)
#define ADDR_GPIO_C	UINT8_C(0x26)
#define ADDR_GPIO_D	UINT8_C(0x29)

typedef enum{
	reserved = 0,
	PORT_B,
	PORT_C,
	PORT_D,
	PORT_MAX
}port_t;

static volatile regType* const port_table[PORT_MAX] = {
	(volatile regType*)ADDR_GPIO_A,
	(volatile regType*)ADDR_GPIO_B,
	(volatile regType*)ADDR_GPIO_C,
	(volatile regType*)ADDR_GPIO_D
};

void _on(){
	PORTB |= (1 << 5);
}

void _off(){
	PORTB &= ~(1 << 5);
}

void _toggle(){
	PORTB ^= (1 << 5);
}

void _read(){
	while(1){
		PORTB |= (1 << 5);
		_delay_ms(500);
		PORTB &= ~(1 << 5);
		_delay_ms(500);
	}
	
}

typedef struct{
	void(*on)();
	void(*off)();
	void(*toggle)();
		
}out;

typedef struct{
	void(*read)();
}in;

typedef union __attribute__((packed)){
	struct {
		uint8_t bit : 4;
		uint8_t reg : 4;
	};
	uint8_t raw;
}channel_t;

typedef struct{
	channel_t* context;
	uint8_t dir;
	void* vTable;
}Dio;

out o = {
	.on = _on,	
	.off = _off,
	.toggle = _toggle
};

in i = {
	.read = _read
};


void Dio_init(Dio* d){
	if(d->dir == 1){
		d->vTable = (out*)&o;
	}else{
		d->vTable = (in*)&i;
	}	
}

void Dio_On(Dio* d){
	if(d->dir == 1)
	((out*)(d->vTable))->on();
}

void Dio_Off(Dio* d){
	if(d->dir == 1)
	((out*)(d->vTable))->off();
}

void Dio_Read(Dio* d){
	if(d->dir == 0)
	((in*)(d->vTable))->read();
}

static Dio led = {.dir=1};

int main(){

	DDRB |= (1 << 5);
	
	Dio_init(&led);
	
	while(1){
		Dio_On(&led);
		_delay_ms(500);
		Dio_Off(&led);
		_delay_ms(500);
	}

}


