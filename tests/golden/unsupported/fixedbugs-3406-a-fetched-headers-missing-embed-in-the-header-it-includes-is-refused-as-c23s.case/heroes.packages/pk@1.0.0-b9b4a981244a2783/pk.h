/* The package `pk`'s own header, including the header beside it, which
   embeds a file the package does not ship (defect 3406). */
#include <stdint.h>
#include "inner.h"

static inline int64_t pk_first(void) {
    return (int64_t)pk_blob[0];
}
