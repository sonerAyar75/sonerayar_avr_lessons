/*
 * new.h - operator new / delete for avr-gcc
 *
 * avr-gcc has no C++ standard library, so these operators
 * have to be supplied by the project.
 *
 * Author : Soner Ayar
 * License: MIT
 */

#ifndef NEW_H_
#define NEW_H_

#include <stddef.h>

void* operator new(size_t size);
void* operator new[](size_t size);

void operator delete(void* ptr);
void operator delete[](void* ptr);

#if __cplusplus >= 201402L
// C++14 also calls delete with the object size
void operator delete(void* ptr, size_t size);
void operator delete[](void* ptr, size_t size);
#endif

#endif /* NEW_H_ */
