/* The package `pb`'s own header: its name for the library's bytes. */
#ifndef PB_H
#define PB_H
#include "wide.h"
typedef unsigned char byte_b;
static byte_b b_room[2] = {5, 6};
static inline byte_b *b_of(void) { return b_room; }
static inline int b_at(byte_b *b, int i) { return b[i]; }
#endif
