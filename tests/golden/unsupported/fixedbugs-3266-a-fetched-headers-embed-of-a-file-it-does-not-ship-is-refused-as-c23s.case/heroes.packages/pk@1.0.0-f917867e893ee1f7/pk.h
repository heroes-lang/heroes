/* The package `pk`'s own header, embedding by a quoted name a file the
   package does not ship (defect 3266). */
#include <stdint.h>

static const unsigned char pk_blob[] = {
#embed "missing.bin"
};

static inline int64_t pk_first(void) {
    return (int64_t)pk_blob[0];
}
