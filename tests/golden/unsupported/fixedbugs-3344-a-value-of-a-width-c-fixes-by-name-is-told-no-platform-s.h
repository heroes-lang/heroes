/* Defect 3344's case: C's own names of a fixed width, each `long` on 64-bit
   Linux and `long long` on macOS and Windows, as a value. */
#include <stdint.h>
typedef struct lib_span { int64_t start; uint64_t end; } lib_span;
static inline int lib_after(int64_t at) { return at > 1; }
static inline uint64_t lib_id(void) { return 1; }
