/* The library the answers are judged against, three times: some block starts with `t`; none does, and a block of size 0
 * is one whose byte is a `t`, not to be read; no block at all. */
#include "blocks.h"
int each_block(int (*f)(unsigned char *block, size_t size, void *ctx), void *ctx) {
#if HELD == 1
    static unsigned char held[3][8] = {"one", "three", "five"}; static const size_t sizes[3] = {3, 5, 4}; int n = 3;
#elif HELD == 2
    static unsigned char held[3][8] = {"one", "t", "five"}; static const size_t sizes[3] = {3, 0, 4}; int n = 3;
#else
    static unsigned char held[1][8] = {"t"}; static const size_t sizes[1] = {0}; int n = 0;
#endif
    for (int i = 0; i < n; i++) { int said = f(held[i], sizes[i], ctx); if (said != 0) return said; }
    return 0;
}
