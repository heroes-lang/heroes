/* Defect 3340, lane dt-musl, 2026-12-21: the shape Alpine's
   `fortify-headers` gives clang at -O2, written by the program. After the
   C library's declaration of `atoi`, a `static` overload of it that clang
   marks `overloadable` and takes its argument's size: clang mangles its
   symbol, so it takes no library's place, and two units each hold their
   own. Calls pick it, so the door answers the buffer's size, 12. */
#ifndef FIXEDBUGS_3340_SIZED_H
#define FIXEDBUGS_3340_SIZED_H
#include <stdint.h>
#include <stdlib.h>
static __inline__ __attribute__((__always_inline__, __overloadable__)) int atoi(const char *const __attribute__((__pass_object_size__(0))) text) {
    return (int)__builtin_object_size(text, 0);
}
static inline int32_t fixedbugs_3340_sized(void) {
    char digits[12] = "42";
    return (int32_t)atoi(digits);
}
#endif
