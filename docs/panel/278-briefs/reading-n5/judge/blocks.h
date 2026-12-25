#ifndef BLOCKS_H
#define BLOCKS_H
#include <stddef.h>
/* Calls f once for each block held, and stops when f returns something other than 0. Returns 0, or what f returned. */
int each_block(int (*f)(unsigned char *block, size_t size, void *ctx), void *ctx);
#endif
