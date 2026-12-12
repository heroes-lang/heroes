/* The package `pk`'s own header, asking after its own data file with
   `__has_embed` and embedding it, both quoted (defect 3261). */
#include <stdint.h>

static const unsigned char pk_blob[] = {
#if defined(__has_embed)
#if __has_embed("data.bin")
#embed "data.bin"
#endif
#endif
};

static inline int64_t pk_first(void) {
    return (int64_t)pk_blob[0];
}
