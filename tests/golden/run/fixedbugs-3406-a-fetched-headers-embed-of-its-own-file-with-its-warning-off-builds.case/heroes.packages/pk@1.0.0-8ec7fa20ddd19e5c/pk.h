/* The package `pk`'s own header, embedding the package's data file with
   C23's warning off (defect 3406). A clang before 19 knows no `#embed`, and
   the byte stands here for it. */
#include <stdint.h>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc23-extensions"
static const unsigned char pk_blob[] = {
#if defined(__has_embed)
#embed "data.bin"
#else
    90
#endif
};
#pragma clang diagnostic pop

static inline int64_t pk_first(void) {
    return (int64_t)pk_blob[0];
}
