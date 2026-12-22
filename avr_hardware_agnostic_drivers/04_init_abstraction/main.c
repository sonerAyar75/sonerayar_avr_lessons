#define atmega328p

#ifndef F_CPU
	#define F_CPU	16000000UL
#endif
#include <util/delay.h>

#include <stdlib.h>
#include <avr/io.h>

#define GPIO_NUM	4

#if defined(atmega328p)
	
typedef enum{
	e_reserved = 0,
	e_gpioB = 1,
	e_gpioC = 2,
	e_gpioD = 3
}e_GPIO;

#elif defined(atmega2560)

typedef enum{
	e_gpioA = 0,
	e_gpioB = 1,
	e_gpioC = 2,
	e_gpioD = 3,
	e_gpioE = 4,
	e_gpioF = 5,
	e_gpioG = 6,
	e_gpioH = 7,
	e_gpioI = 8,
}e_GPIO;

#else
	# error "!!! First the mcu have to be defined"
#endif

typedef enum{
	e_INPUT = 0,
	e_OUTPUT = 1
}e_pinDirection;

typedef enum{
	e_LOW = 0,
	e_HIGH = 1
}e_pinState;

#define IO_Reg	volatile uint8_t

static IO_Reg* pinArr[GPIO_NUM] = { NULL, (IO_Reg*)0x23, (IO_Reg*)0x26, (IO_Reg*)0x29};
static IO_Reg* ddrArr[GPIO_NUM] = { NULL, (IO_Reg*)0x24, (IO_Reg*)0x27, (IO_Reg*)0x2A};
static IO_Reg* portArr[GPIO_NUM] = { NULL, (IO_Reg*)0x25, (IO_Reg*)0x28, (IO_Reg*)0x2B};
static inline void gpio_pin_direction(e_GPIO gpio, uint8_t bit, e_pinDirection dir);
static inline void gpio_pin_state(e_GPIO gpio, uint8_t bit, e_pinState state);
static inline e_pinState gpio_pin_read(e_GPIO gpio, uint8_t bit);
static void err();

#define DELAY_MS	500

int main(void){
	
	gpio_pin_direction(e_gpioB, 5, e_OUTPUT);
	//gpio_pin_direction(e_reserved, 5, e_OUTPUT);

    while (1){
		gpio_pin_state(e_gpioB, 5, e_HIGH);
		//gpio_pin_state(e_reserved, 5, e_HIGH);
		_delay_ms(DELAY_MS);
		gpio_pin_state(e_gpioB, 5, e_LOW);
		//gpio_pin_state(e_reserved, 5, e_LOW);
		_delay_ms(DELAY_MS);
    }
}

static inline void gpio_pin_direction(e_GPIO gpio, uint8_t bit, e_pinDirection dir){
	if(ddrArr != NULL && ddrArr[gpio] != NULL){
		if(dir == e_OUTPUT)
			*ddrArr[gpio] |= (1 << bit);
		else
			*ddrArr[gpio] &= ~(1 << bit);
		}else{
			err();
	}
}

static inline void gpio_pin_state(e_GPIO gpio, uint8_t bit, e_pinState state){
	if(portArr != NULL && portArr[gpio] != NULL){
		if(state == e_HIGH)
			*portArr[gpio] |= (1 << bit);
		else
			*portArr[gpio] &= ~(1 << bit);
		}else{
			err();
	}
}

static inline e_pinState gpio_pin_read(e_GPIO gpio, uint8_t bit){
	return (*pinArr[gpio] & (1 << bit));
}

static void err(){
	*(IO_Reg*)0x23 = 0x00;
	*(IO_Reg*)0x24 = 0x00;
	*(IO_Reg*)0x25 = 0x00; 
	*(IO_Reg*)0x26 = 0x00;
	*(IO_Reg*)0x27 = 0x00;
	*(IO_Reg*)0x28 = 0x00;
	*(IO_Reg*)0x29 = 0x00;
	*(IO_Reg*)0x2A = 0x00;
	*(IO_Reg*)0x2B = 0x00;
	while (1);
}

