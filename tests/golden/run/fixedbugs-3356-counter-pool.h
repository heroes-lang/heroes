/* Defect 3356's counter, for every `fixedbugs-3356-` case: one `int64_t` over a
 * pool of eight cells and a stack of the ones given back. An open takes the
 * cell given back last, so the address a close ended is handed out again by
 * the next open on every platform and under every sanitizer, where C's own
 * allocator may or may not do so, and the stale read the cases refuse would
 * read the new counter's value at exit 0. */
#include <stddef.h>
#include <stdint.h>

typedef struct counter counter;

struct counter {
    int64_t n;
};

static inline __attribute__((noinline)) counter *counter_pool(int64_t start, counter *back) {
    static counter cells[8];
    static counter *given_back[8];
    static int64_t made = 0;
    static int64_t stacked = 0;
    if (back != NULL) {
        given_back[stacked++] = back;
        return NULL;
    }
    counter *c = stacked > 0 ? given_back[--stacked] : &cells[made++];
    c->n = start;
    return c;
}

static inline __attribute__((noinline)) counter *counter_open(int64_t start) { return counter_pool(start, NULL); }

static inline __attribute__((noinline)) void counter_close(counter *c) { (void)counter_pool(0, c); }

static inline __attribute__((noinline)) int64_t counter_next(counter *c) { return c->n++; }
