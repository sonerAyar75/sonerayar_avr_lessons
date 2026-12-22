#define F_CPU 16000000UL
#include <util/delay.h>
#include <stdlib.h>

typedef unsigned char uint8;

#define IO_Reg	volatile uint8
#define ADDR_PINB	UINT8_C(0x23)
#define ADDR_DDRB	UINT8_C(0x24)
#define ADDR_PORTB	UINT8_C(0x25)

#define ADDR_PINC	UINT8_C(0x26)
#define ADDR_DDRC	UINT8_C(0x27)
#define ADDR_PORTC	UINT8_C(0x28)

#define ADDR_PIND	UINT8_C(0x29)
#define ADDR_DDRD	UINT8_C(0x2A)
#define ADDR_PORTD	UINT8_C(0x2B)


//TODO: mcal_DIO_ON, mcal_DIO_OFF, mcal_DIO_TOGGLE, mcal_DIO_READ, mcal_DIO_INIT


typedef enum{
	e_reserved = 0,
	e_gpioB = 1,
	e_gpioC = 2,
	e_gpioD = 3
}e_GPIO;

#define GPIO_NUM	4

static IO_Reg* pinArr[GPIO_NUM] = { NULL, (IO_Reg*)ADDR_PINB, (IO_Reg*)ADDR_PINC, (IO_Reg*)ADDR_PIND};
static IO_Reg* ddrArr[GPIO_NUM] = { NULL, (IO_Reg*)ADDR_DDRB, (IO_Reg*)ADDR_DDRC, (IO_Reg*)ADDR_DDRD};
static IO_Reg* portArr[GPIO_NUM] = { NULL, (IO_Reg*)ADDR_PORTB, (IO_Reg*)ADDR_PORTC, (IO_Reg*)ADDR_PORTD};

typedef struct{
	volatile uint8* reg;
	uint8 channel;
}iDigital;

void dio_on(iDigital* out){
	*out->reg |= (1 << out->channel);
}

void dio_off(iDigital* out){
	*out->reg &= ~(1 << out->channel);
}

void dio_toggle(iDigital* out){
	*out->reg ^= (1 << out->channel);
}

uint8 dio_read(iDigital* in){
	return (*in->reg & (1 << in->channel));
}

static inline iDigital createOutput(e_GPIO gpio, uint8 bit){
	*ddrArr[gpio] |= (1 << bit);
	iDigital ret = {
		.reg = portArr[gpio],
		.channel = bit,
	};
	
	return ret;
}

static inline iDigital createInput(e_GPIO gpio, uint8 bit){
	*ddrArr[gpio] &= ~(1 << bit);
	iDigital ret = {
		.reg = pinArr[gpio],
		.channel = bit,
	};
	
	return ret;
}

// TODO: Store gpio data in a single byte
typedef union __attribute__((packed, aligned(1))) {
	uint8 raw;
	struct {
		uint8 pin  : 4;
		uint8 port : 4;
	};
}ChannelUnion;

ChannelUnion b5 = {
	.pin = 5,
	.port = 1
};

static iDigital led1;
static iDigital button;
static uint8 state;
static uint8 test2;

int main(void){
	
	test2 = b5.raw;
	
    led1  = createOutput(e_gpioB, 5);
	button = createInput(e_gpioD, 7);
	state = 0;
	
    while (1){
	
// Test 1	
		dio_on(&led1);
		_delay_ms(1000);
		dio_off(&led1);
		_delay_ms(1000);

/*
// Test 2
		if(dio_read(&button))
			dio_on(&led1);
		else
			dio_off(&led1);
*/

/*
// Test 3
		
		if(dio_read(&button))
			state = 1;
		else
			state = 0;
			
		if(state == 1) 
			dio_on(&led1);
		else 
			dio_off(&led1);
*/

	}
	
}


