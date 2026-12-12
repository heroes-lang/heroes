/* The program's own header, embedding its own data file by its angle,
   which C searches for in the `--embed-dir` folders alone (defect 3266). */
#include <stdint.h>

static const unsigned char own_blob[] = {
#embed <data.bin>
};

static inline int64_t own_first(void) {
    return (int64_t)own_blob[0];
}
