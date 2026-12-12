/* The package `pk`'s own header, including the header beside it, which
   embeds the package's own data file by its angle (defect 3266). */
#include <stdint.h>
#include "inner.h"

static inline int64_t pk_first(void) {
    return (int64_t)pk_blob[0];
}
