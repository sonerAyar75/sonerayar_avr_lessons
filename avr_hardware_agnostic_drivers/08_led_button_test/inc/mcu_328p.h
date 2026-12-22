/*
 * mcu_328p.h
 *
 * Created: 8.10.2025 20:45:40
 *  Author: Soner
 */ 


#ifndef MCU_328P_H_
#define MCU_328P_H_

#define ADDR_GPIOA	UINT8_C(0x20)
#define ADDR_GPIOB	UINT8_C(0x23)
#define ADDR_GPIOC	UINT8_C(0x26)
#define ADDR_GPIOD	UINT8_C(0x29)

typedef enum{
	_reserved = 0,
	GPIOB,
	GPIOC,
	GPIOD,
	GPIO_MAX
}e_GPIO_TypeDef;

#endif /* MCU_328P_H_ */