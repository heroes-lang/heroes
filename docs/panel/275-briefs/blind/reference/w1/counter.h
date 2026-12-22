/* A counter C allocates. counter_open hands a new one out; counter_close frees
 * it; counter_next hands back the current value and then adds one to it. */
#include <stdint.h>
#include <stdlib.h>

typedef struct counter counter;

struct counter {
    int64_t at;
};

static inline __attribute__((noinline)) counter *counter_open(int64_t start) {
    counter *c = (counter *)malloc(sizeof(counter));
    if (c == NULL) {
        abort();
    }
    c->at = start;
    return c;
}

static inline __attribute__((noinline)) void counter_close(counter *c) { free(c); }

static inline __attribute__((noinline)) int64_t counter_next(counter *c) { return c->at++; }
