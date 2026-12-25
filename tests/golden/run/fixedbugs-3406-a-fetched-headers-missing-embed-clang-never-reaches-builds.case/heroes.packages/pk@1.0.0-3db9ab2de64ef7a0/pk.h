/* The package `pk`'s own header, whose `#embed`s of files the package does
   not ship stand where clang never reads them (defect 3406). */
#include <stdint.h>

static const unsigned char pk_blob[] = {
#if 0
#embed "missing.bin"
#endif
#if defined(__has_embed)
#if __has_embed(<absent.bin>)
#embed <absent.bin>
#endif
#endif
    90
};

static inline int64_t pk_first(void) {
    return (int64_t)pk_blob[0];
}
