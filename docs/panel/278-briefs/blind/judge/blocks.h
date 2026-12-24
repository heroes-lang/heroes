#ifndef BLOCKS_H
#define BLOCKS_H
/* Calls f once for each block held, and stops when f returns something other than 0. Returns 0, or what f returned. */
int each_block(int (*f)(unsigned char *block, unsigned long size, void *ctx), void *ctx);
#endif
