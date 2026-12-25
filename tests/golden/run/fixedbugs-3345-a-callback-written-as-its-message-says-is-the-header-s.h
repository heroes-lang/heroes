/* Callbacks over every kind of pointer a header declares, each taken by a
 * function of its own (defect 3345). */
#ifndef FIXEDBUGS_3345_RUN_H
#define FIXEDBUGS_3345_RUN_H

#include <stdbool.h>
#include <stdint.h>

struct box { int32_t held; };
typedef struct box box_t;

/* A library's bytes, with the length and the caller's own context. */
static inline bool saved(bool (*update)(unsigned char *bytes, uint32_t size, void *context), void *context) {
    unsigned char bytes[3] = {7, 8, 9};
    return update(bytes, 3, context);
}

/* Two buffers of one C type. */
static inline void paired(void (*pair)(unsigned char *key, unsigned char *value)) {
    unsigned char k = 1, v = 2;
    pair(&k, &v);
}

/* The comparator of `stdlib.h`. */
static inline int32_t compared(int (*compare)(const void *left, const void *right)) {
    int32_t left = 3, right = 5;
    return compare(&left, &right);
}

/* A struct behind a typedef, and a pointer to pointers. */
static inline int32_t boxed(int32_t (*box)(box_t *it)) {
    box_t it = {41};
    return box(&it);
}

static inline int32_t rowed(int32_t (*row)(int32_t n, char **values)) {
    char *values[2] = {(char *)"a", (char *)"b"};
    return row(2, values);
}

/* Bytes given back, and numbers alone. */
static inline int32_t made(const unsigned char *(*make)(int32_t n)) { return make(1)[0]; }

static inline int32_t named(const char *(*name)(int32_t n)) { return name(1)[1]; }

static inline int32_t counted(int32_t (*count)(int16_t n, uint8_t of)) { return count(-2, 200); }

/* A struct by value, and one parameter more than the program's. */
static inline int32_t held(int32_t (*hold)(struct box it)) {
    struct box it = {1};
    return hold(it);
}

static inline void rung(void (*ring)(int32_t times, void *user)) { ring(2, (void *)0); }

#endif
