/*
 * led_abstraction.c
 *
 * Created: 2.10.2025 14:06:10
 * Author : Soner
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

typedef struct{
	void (*on)();
	void (*off)();
}iLed;

void led01_On(){
	PORTB |= (1 << 5);
}

void led01_Off(){
	PORTB &= ~(1 << 5);
}

void led02_On(){
	PORTD |= (1 << 1);
}

void led02_Off(){
	PORTD &= ~(1 << 1);
}


static iLed led01 = {.on = led01_On, .off = led01_Off};
static iLed led02 = {.on = led02_On, .off = led02_Off};

static inline void ledOn(iLed* iled){
	iled->on();
}

static inline void ledOff(iLed* iled){
	iled->off();
}

static inline void on(void* args){
	((iLed*)args)->on();
}

static inline void off(void* args){
	((iLed*)args)->off();
}

static inline void init_gpio(){
	DDRB |= (1 << 5);
	DDRD |= (1 << 1);
}

int main(void){
    init_gpio();
	
    while (1){
	ledOn(&led01);
	ledOn(&led02);
	_delay_ms(1000);
	
	ledOff(&led01);
	ledOff(&led02);
	_delay_ms(1000);
	
	on(&led01);
	on(&led02);
	_delay_ms(500);
	
	off(&led01);
	off(&led02);
	_delay_ms(500);
    }
	
	return 0;
}

