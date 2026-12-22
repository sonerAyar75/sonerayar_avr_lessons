#ifndef LED_H_
#define LED_H_

#include <stdint.h>

//********************************************LED.H
typedef union __attribute__((packed)){
	struct {
		uint8_t bit : 4;
		uint8_t reg : 4;
	};
	uint8_t raw;
}channel_t;

_Static_assert(sizeof(channel_t) == 1, "channel_t must be 1 byte");

typedef struct{
	void (*On)(void* ctx);
	void (*Off)(void* ctx);
	void (*Toggle)(void* ctx);
}LedFunctions;

typedef struct{
	const LedFunctions* vtable;
	channel_t channel;
}Led;

static inline void LedOn(Led* led)     { led->vtable->On(led); }
static inline void LedOff(Led* led)    { led->vtable->Off(led); }
static inline void LedToggle(Led* led) { led->vtable->Toggle(led); }


#endif /* LED_H_ */