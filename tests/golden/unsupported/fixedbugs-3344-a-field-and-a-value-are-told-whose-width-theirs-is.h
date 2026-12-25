/* Defect 3344's case: a library's own name for a number, whose width only its
   header says. The name is one width on every platform here, so the words
   the case prints are too. */
#include <stddef.h>
#include <stdint.h>
typedef uint32_t lib_count;
typedef struct lib_row { lib_count used; lib_count cells[2]; size_t room; } lib_row;
static inline int lib_keep(lib_count n) { return n > 1; }
static inline int lib_room(size_t n) { return n > 1; }
