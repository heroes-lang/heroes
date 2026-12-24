/* The package `pk`'s own header, embedding a file of the program's by a
   climb out of its root, then one that stands nowhere, C23's warning off
   (defect 3406). */
#include <stdint.h>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc23-extensions"
static const unsigned char pk_blob[] = {
#embed "../../outside.bin" suffix(,)
#embed "missing.bin"
};
#pragma clang diagnostic pop

static inline int64_t pk_first(void) {
    return (int64_t)pk_blob[0];
}
