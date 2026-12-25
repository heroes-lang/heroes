/* Defect 3344's case: a library's own name for a number, whose width only its
   header says. The name is one width on every platform here, so the words
   the case prints are too. */
#include <stddef.h>
#include <stdint.h>
typedef uint32_t lib_count;
static inline void lib_ask(lib_count *n) { *n = 1; }
