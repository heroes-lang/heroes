/* Task 3015, item 4's control: `jf.h` with no Heroes code and no runtime, so
 * the jump is the C library's `longjmp`, over a C callback. Built by clang
 * alone at the program's build: `clang -O2 jf_main.c -o jf_c`. */
#include <stdio.h>
#include "jf.h"

static int64_t low(int64_t n) {
    jf_jump();
    return n;
}

int main(void) {
    int64_t landed = jf_run(low);
    printf("landed: %lld, depth below the jump: %lld bytes, written: %lld bytes\n", (long long)landed,
           (long long)jf_depth(), (long long)jf_written());
    return 0;
}
