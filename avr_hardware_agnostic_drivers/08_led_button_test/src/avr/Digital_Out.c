#include "Digital_Out.h"

static volatile RegType* const gpio[GPIO_MAX] = {
	(volatile RegType*)ADDR_GPIOA,
	(volatile RegType*)ADDR_GPIOB,
	(volatile RegType*)ADDR_GPIOC,
	(volatile RegType*)ADDR_GPIOD
};

static void avr_led_on(Digital_Out* self){
	
}

static void avr_led_off(Digital_Out* self){

}

static void avr_led_toggle(Digital_Out* self){

}

static const DoutVTable doutVTableAvr = {
	.on     = avr_led_on,
	.off    = avr_led_off,
	.toggle = avr_led_toggle
};

void dio_init(Digital_Out* dout, e_GPIO_TypeDef reg, uint8 bit, e_dioType type){
	volatile RegType* ddr = gpio[reg] + 1;
	
	if(type==DIGITAL_OUT){
		 *ddr |= (1 << bit);
		 dout->vtable = &doutVTableAvr;
	}else{
		 *ddr &= ~(1 << bit);
	}
		
	dout->vtable = &doutVTableAvr;
	//dout->context.channel.reg = reg;
	dout->context.channel.bit = bit;
}

