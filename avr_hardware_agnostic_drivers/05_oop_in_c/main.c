/*
 * 05_oop_in_c.c
 *
 * Created: 3.10.2025 00:08:05
 * Author : Soner
 */ 
#include <stdlib.h>
#include <avr/io.h>

// Source file
typedef struct{
	int x;
	int y;
}Point;

// Constructor (without allocation)
void Point__init(Point* self, int x, int y) {
	self->x = x;
	self->y = y;
}

// Allocation + initialization (equivalent to "new Point(x, y)")
Point* Point__create(int x, int y) {
	Point* result = (Point*) malloc(sizeof(Point));
	Point__init(result, x, y);
	return result;
}

// Destructor (without deallocation)
void Point__reset(Point* self) {
}

// Destructor + deallocation (equivalent to "delete point")
void Point__destroy(Point* point) {
	if (point) {
		Point__reset(point);
		free(point);
	}
}

// Equivalent to "Point::x()" in C++ version
int Point__x(Point* self) {
	return self->x;
}

// Equivalent to "Point::y()" in C++ version
int Point__y(Point* self) {
	return self->y;
}

Point* test;


int main(void)
{
    test = Point__create(12, 5);
	
	Point__init(test, 5, 10);
	int a = test->x;
	int b = test->y;
	
	Point__destroy(test);
	test = NULL;
	
    while (1) 
    {
    }
}

