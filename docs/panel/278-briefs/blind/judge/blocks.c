#include "blocks.h"
int each_block(int (*f)(unsigned char *block, unsigned long size, void *ctx), void *ctx) {
    static unsigned char held[3][8] = {"one", "three", "five"};
    static const unsigned long sizes[3] = {3, 5, 4};
    for (int i = 0; i < 3; i++) {
        int said = f(held[i], sizes[i], ctx);
        if (said != 0) return said;
    }
    return 0;
}
