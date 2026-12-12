/* The program's own header, embedding its own data file, quoted, which C
   searches for from this header's own folder (defect 3261). */
#include <stdint.h>

static const unsigned char own_blob[] = {
#embed "data.bin"
};

static inline int64_t own_first(void) {
    return (int64_t)own_blob[0];
}
