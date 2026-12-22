//code01_minimal_c_code

//part 1 - Before main function:*******

// included libraries
// definitions
#define F_CPU 16000000UL
#include <util/delay.h>

// macros, etc
// global variables
int val;
int val2;   // must be declared BEFORE the first place it is used
// function prototypes or bodies
// writing protopypes is preferred

void fun01();

void fun02(){
	val2 = 50;  // OK: val2 is declared above.
				// If "int val2;" is moved below this function, the compiler says:
				// 'val2' undeclared (first use in this function)
}


//*************************************


//part 2 - main function:**************
int main()
{
	val = 10;
	
	fun01();
	
	_delay_ms(1000);
	
	fun02();

}

//*************************************


//part 3 - After main function:********

//functions bodies...
void fun01(){
	
}

//*************************************

