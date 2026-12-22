#include <avr/io.h>
typedef uint8_t RegType; 

typedef struct DioTypeDef DioTypeDef;

typedef struct{
	uint8_t gpio;
	uint8_t pin;
	uint8_t mode;
}GPIO_InitStruct;

typedef struct{
	void(*on)(DioTypeDef* dio);
	void(*off)(DioTypeDef* dio);
	void(*toggle)(DioTypeDef* dio);
}vTable_out;

typedef struct{
	void(*read)(DioTypeDef* dio);
}vTable_in;

struct DioTypeDef{
	
};

int main(void)
{
    /* Replace with your application code */
    while (1) 
    {
    }
}

