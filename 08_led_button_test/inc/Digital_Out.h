#ifndef DIGITAL_OUT_H_
#define DIGITAL_OUT_H_

#include "channel.h"
#include "mcu_328p.h"

// Forward declaration
typedef struct Digital_Out Digital_Out;

typedef struct{
	void (*on)(Digital_Out* dout);
	void (*off)(Digital_Out* dout);
	void (*toggle)(Digital_Out* dout);
}DoutVTable;

struct Digital_Out{
	const DoutVTable* vtable;
	DioContext context;
};

typedef struct{
	void (*read)(Digital_Out* dout);
}DinVTable;

struct Digital_In{
	const DinVTable* vtable;
	DioContext context;
};

// Context
typedef struct{
	Channel_t channel;
}DioContext;

// Factory
//Led Led_Create(uint8 reg, uint8 bit);
void dio_init(Digital_Out* out, uint8 reg, uint8 bit, e_dioType type);

// Helper methods
static inline void LedOn(Digital_Out* self)    { self->vtable->on(self); }
static inline void LedOff(Digital_Out* self)   { self->vtable->off(self); }
static inline void LedToggle(Digital_Out* self){ self->vtable->toggle(self); }
	
#endif /* LED_H_ */