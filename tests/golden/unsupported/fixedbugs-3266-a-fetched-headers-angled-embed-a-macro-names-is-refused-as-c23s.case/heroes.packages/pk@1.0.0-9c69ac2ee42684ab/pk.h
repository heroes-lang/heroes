/* The package `pk`'s own header, embedding its own data file by an
   angled name a macro spells (defect 3266). */
#include <stdint.h>

#define PK_DATA <data.bin>

static const unsigned char pk_blob[] = {
#embed PK_DATA
};

static inline int64_t pk_first(void) {
    return (int64_t)pk_blob[0];
}
