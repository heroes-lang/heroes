/* Functions that only read an array: bytes, wider numbers, and structs. */
#ifndef FIXEDBUGS_3455_H
#define FIXEDBUGS_3455_H

#include <stddef.h>
#include <stdint.h>

struct point { int32_t x, y; };

static inline int64_t summed(const unsigned char *source, size_t n) {
    int64_t sum = 0;
    for (size_t i = 0; i < n; i++) sum += source[i];
    return sum;
}

static inline int64_t widest(const int32_t *source, size_t n) {
    int64_t most = 0;
    for (size_t i = 0; i < n; i++) if (source[i] > most) most = source[i];
    return most;
}

static inline int32_t reach(const struct point points[2]) { return points[1].x - points[0].x; }

#endif
