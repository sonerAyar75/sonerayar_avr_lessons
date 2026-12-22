#ifndef MCU_ATMEGA328P_H_
#define MCU_ATMEGA328P_H_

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


#endif /* MCU_ATMEGA328P_H_ */