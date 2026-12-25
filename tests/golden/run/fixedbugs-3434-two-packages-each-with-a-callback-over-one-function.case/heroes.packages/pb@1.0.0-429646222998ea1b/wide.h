/* The library both packages bind: a callback whose 64-bit words are the ones
   this compiler does not write for `i64` on this platform. */
#ifndef WIDE_H
#define WIDE_H
#include <stdint.h>
#if defined(__APPLE__)
typedef long other64;
#else
typedef long long other64;
#endif
static inline int64_t wide_each(other64 (*f)(unsigned char *, other64), unsigned char *b) { return (int64_t)f(b, 7); }
#endif
