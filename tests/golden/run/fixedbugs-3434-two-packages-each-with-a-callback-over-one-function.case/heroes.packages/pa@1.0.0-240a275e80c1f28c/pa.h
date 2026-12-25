/* The package `pa`'s own header: its name for the library's bytes. */
#ifndef PA_H
#define PA_H
#include "wide.h"
typedef unsigned char byte_a;
static byte_a a_room[2] = {3, 4};
static inline byte_a *a_of(void) { return a_room; }
static inline int a_at(byte_a *b, int i) { return b[i]; }
#endif
