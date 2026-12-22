#ifndef LED_AVR_H_
#define LED_AVR_H_
#include "mcu_atmega328p.h"
#include "Led.h"

static void avr_led_on(void* ctx) {
	volatile uint8_t* port = port_table[((Led*)ctx)->channel.reg] + 2;
	*port |= (1 << ((Led*)ctx)->channel.bit);
}

static void avr_led_off(void* ctx) {
	volatile uint8_t* port = port_table[((Led*)ctx)->channel.reg] + 2;
	*port &= ~(1 << ((Led*)ctx)->channel.bit);
}

static void avr_led_toggle(void* ctx) {
	volatile uint8_t* pin = port_table[((Led*)ctx)->channel.reg];
	*pin = (1 << ((Led*)ctx)->channel.bit);
}

static const LedFunctions avr_led_functions = {
	.On = avr_led_on,
	.Off = avr_led_off,
	.Toggle = avr_led_toggle
};

static inline void initAvrLed(Led* led, port_t port, uint8_t pin){
	led->channel.reg = port;
	led->channel.bit = pin;
	led->vtable = &avr_led_functions;
	
	volatile regType* ddr = port_table[port] + 1;
	*ddr |= (1 << pin);
}

static inline void initLed(Led* led, port_t port, uint8_t pin){
	initAvrLed(led, port, pin);
}

#endif /* LED_AVR_H_ */