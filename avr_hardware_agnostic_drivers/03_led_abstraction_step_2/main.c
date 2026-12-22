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
	volatile uint8_t* ddr;
	volatile uint8_t* port;
	uint8_t channel;
}iLed_context;

typedef struct{
	void (*on)(iLed_context* ctx);
	void (*off)(iLed_context* ctx);	
}iLed_vTable;

typedef struct{
	iLed_vTable* vTable;
	iLed_context* context;
}iLed;

void led_on(iLed_context* ctx){
	*(ctx->port) |= (1 << ctx->channel);
}

void led_off(iLed_context* ctx){
	*(ctx->port) &= ~(1 << ctx->channel);
}

#define ADDR_DDRB	UINT8_C(0x24)
#define ADDR_PORTB	UINT8_C(0x25)
#define ADDR_DDRD	UINT8_C(0x2A)
#define ADDR_PORTD	UINT8_C(0x2B)

iLed_vTable led_vtable = { .on=led_on, .off=led_off };
static iLed_context led01_ctx = { (volatile uint8_t*)ADDR_DDRB , (volatile uint8_t*)ADDR_PORTB, 5};
static iLed_context led02_ctx = { (volatile uint8_t*)ADDR_DDRD , (volatile uint8_t*)ADDR_PORTD, 1};

iLed makeLed(void* ctx){
	iLed tmp = { &led_vtable, (iLed_context*)ctx};
	return tmp;
}


static inline void ledOn(iLed* led){
	led->vTable->on(led->context);
}
	
static inline void ledOff(iLed* led){
	led->vTable->off(led->context);
}

static inline void init_gpio(){
	DDRB |= (1 << 5);
	DDRD |= (1 << 1);
}

static inline void delay_ms(uint32_t ms){
	while(--ms) _delay_ms(1);
}

static iLed led01;
static iLed led02;

int main(void){
	
	led01 = makeLed(&led01_ctx);
	led02 = makeLed(&led02_ctx); 
	
	init_gpio();
	uint32_t delay_time = 1000;
	
    while (1){
		if(delay_time<=0) delay_time = 1000;
		
		ledOn(&led01);
		ledOn(&led02);
		delay_ms(delay_time);
		
		ledOff(&led01);
		ledOff(&led02);		
		delay_ms(delay_time);
		

		if(delay_time>100) {
			delay_time -=100;
		}else{
			delay_time -=10;
		}
		
    }
	
	return 0;
}

