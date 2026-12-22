#ifndef CHANNEL_H_
#define CHANNEL_H_

#include "platform_types.h"

typedef enum{
	DIGITAL_IN = 0,
	DIGITAL_OUT
}e_dioType;

typedef union __attribute__((packed)){
	struct {
		uint8 bit : 4;
		uint8 reg : 4;
	};
	uint8 raw;
}Channel_t;

_Static_assert(sizeof(Channel_t) == 1, "Channel_t must be 1 byte");

#endif /* CHANNEL_H_ */