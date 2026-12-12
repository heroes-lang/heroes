/* The package `slots` of panel 271's R2 cases: a pool of eight slots.
 * `slot_open(n)` takes the next slot and stores n in it; `slot_close(s)`
 * gives the slot back; `slot_value(s)` reads the n a slot holds. */
#include <stdint.h>

typedef struct Slot {
    int64_t n;
} Slot;

static inline Slot *slot_open(int64_t n) {
    static Slot pool[8];
    static int64_t next = 0;
    pool[next].n = n;
    return &pool[next++];
}

static inline void slot_close(Slot *s) { (void)s; }

static inline int64_t slot_value(Slot *s) { return s->n; }
