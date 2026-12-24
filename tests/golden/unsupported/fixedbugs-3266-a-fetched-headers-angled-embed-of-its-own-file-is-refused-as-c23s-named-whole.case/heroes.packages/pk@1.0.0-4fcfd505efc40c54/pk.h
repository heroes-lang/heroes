/* The package `pk`'s own header, embedding its own data file by its
   angle, which C searches for in the `--embed-dir` folders alone, never in
   the header's own folder or one an `-I` names (defect 3266). */
#include <stdint.h>

static const unsigned char pk_blob[] = {
#embed <data.bin>
};

static inline int64_t pk_first(void) {
    return (int64_t)pk_blob[0];
}
