/* The package `slots` of panel 271's R2 case of a C jump: a pool of eight
 * slots, and a save point. `slot_protect(f, x)` calls f with x under a save
 * point and answers -1 where `slot_jump()` jumped back to it. Both read one
 * buffer, which a function holds, so only the unit that calls them has it. */
#include <setjmp.h>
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

static inline jmp_buf *slot_point(void) {
    static jmp_buf point;
    return &point;
}

static inline int64_t slot_protect(int64_t (*f)(int64_t), int64_t x) {
    if (setjmp(*slot_point()) == 0) return f(x);
    return -1;
}

static inline void slot_jump(void) { longjmp(*slot_point(), 1); }
