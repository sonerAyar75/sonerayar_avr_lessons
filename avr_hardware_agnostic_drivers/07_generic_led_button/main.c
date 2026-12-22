
#define F_CPU 16000000UL 
#include <util/delay.h>

#include "Led_Avr.h"

static Led led01;

void rtosTaskTest(void* args);

int main(void){
	
	initLed(&led01, PORT_B, 5);
	
	rtosTaskTest(&led01);
	
    while (1){
		LedOn(&led01);
		_delay_ms(500);
		LedOff(&led01);
		_delay_ms(500);
		for(uint8_t i=0; i<10; i++){
			LedToggle(&led01);
			_delay_ms(100); 		
		}
		
		break;	
    }
	LedOff(&led01);
	
}

void rtosTaskTest(void* args){
	Led* led = (Led*) args;
	for(uint8_t i=0; i<10; i++){
		led->vtable->Toggle(led);
		_delay_ms(100);
	}
	
}

