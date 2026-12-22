/*
 * new.cpp - operator new / delete for avr-gcc
 *
 * Author : Soner Ayar
 * License: MIT
 */

#include "new.h"
#include <stdlib.h>

// The compiler assumes that new never returns NULL. There are no exceptions
// on AVR, so if the heap is full the program stops here (abort) instead of
// continuing with a bad pointer.
static void* allocate(size_t size)
{
	void* ptr = malloc(size);
	if (ptr == NULL) abort();
	return ptr;
}

void* operator new(size_t size)   { return allocate(size); }
void* operator new[](size_t size) { return allocate(size); }

// free(NULL) does nothing, so no check is needed
void operator delete(void* ptr)   { free(ptr); }
void operator delete[](void* ptr) { free(ptr); }

#if __cplusplus >= 201402L
void operator delete(void* ptr, size_t)   { free(ptr); }
void operator delete[](void* ptr, size_t) { free(ptr); }
#endif
