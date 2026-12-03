/* Defect 3056: C handed a buffer the program lends it, which writes its first
 * byte, and calls a function of the program back, given one; and a record of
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

static inline int64_t lends_call(unsigned char *md, lends_back back) {
    md[0] = 1;
    return back(5);
}

typedef struct lends_big {
    int64_t first;
    int64_t rest[(1 << 21) - 1];
} lends_big;
