/*
 * test_sa.h
 *
 * Created: 9.11.2025 11:21:07
 *  Author: Soner
 */ 


#ifndef TEST_SA_H_
#define TEST_SA_H_
#include <avr/io.h>

typedef union __attribute__((packed)){
	uint16_t data;
	struct{
		uint8_t low;
		uint8_t high;
	};
	struct{
		uint8_t lowByte_lowNibble : 4;
		uint8_t lowByte_highNibble : 4;
		uint8_t highByte_lowNibble : 4;
		uint8_t highByte_highNibble : 4;
	};
}u16Data_t;


#endif /* TEST_SA_H_ */