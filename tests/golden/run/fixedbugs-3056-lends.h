/* Defect 3056: C handed a buffer the program lends it, which writes its first
 * byte, and calls a function of the program back twice, given one; and a record of
 * 16 MiB, past the 4,096 bytes that put a value of the program's own type in
 * the room large values take off the stack (`runtime/parts/frame.c`), so a
 * function holding one holds 16 MiB of that room from its prologue to its
 * exit. */
#include <stdint.h>

static inline int32_t lends_fill(unsigned char *md) {
    md[0] = 1;
    return 0;
}

typedef int64_t (*lends_back)(int64_t);

/* `back(2)` from below 70,000 bytes of C's own. The empty instructions, handed
 * its address, keep the array standing. */
static __attribute__((noinline)) int64_t lends_below(lends_back back) {
    char own[70000];
    __asm__ volatile("" : : "r"(own) : "memory");
    int64_t answer = back(2);
    __asm__ volatile("" : : "r"(own) : "memory");
    return answer;
}

/* `back(1)`, whose stack is the thread's own and in no count of the room, and
 * then `back(2)` from lower on C's stack: a runtime stack is kept for a room of
 * its own size, so this one is asked anew, of the room the lend holds. */
static inline int64_t lends_call(unsigned char *md, lends_back back) {
    md[0] = 1;
    return back(1) + lends_below(back);
}

typedef struct lends_big {
    int64_t first;
    int64_t rest[(1 << 21) - 1];
} lends_big;
