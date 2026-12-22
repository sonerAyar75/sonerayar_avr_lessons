

#ifndef AVRGPIO_H_
#define AVRGPIO_H_


#include <stdint.h>
#include "IGpio.h"

typedef struct{
	uint8_t pin0: 1;
	uint8_t pin1: 1;
	uint8_t pin2: 1;
	uint8_t pin3: 1;
	uint8_t pin4: 1;
	uint8_t pin5: 1;
	uint8_t pin6: 1;
	uint8_t pin7: 1;
}s_pins_t;

typedef struct{
	s_pins_t pins;
	volatile uint8_t value;
}u_port_t;

typedef struct{
	volatile u_port_t* pin;
	volatile u_port_t* ddr;
	volatile u_port_t* port;
}s_gpio_t;

extern s_gpio_t portD;

/*
s_gpio_t portD = { 
	.pin = volatile u_port_t* 0x29, 
	.ddr = volatile u_port_t* 0x2A,
	.port = volatile u_port_t* 0x2B
};

*/


template<s_gpio_t* Port, uint8_t Pin>
class AvrGpio : public GpioInterface<AvrGpio<Port, Pin>> {
public:
    AvrGpio() {
		portD.ddr->value |= (1 << Pin);
		portD.port->value &= ~(1 << Pin);
    }
	//set
    void setHigh() {
        Port->port->value |= (1 << Pin);
    }
    
	//reset
    void setLow() {
        Port->port->value &= ~(1 << Pin );
    }

	//toggle
    void toggle() {
        Port->port->value ^= (1 << Pin);
    }

	//read
    bool read() const {
        return (Port->pin->value & (1 << Pin));
    }
};



#endif /* AVRGPIO_H_ */