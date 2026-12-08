/* fixedbugs-3182-the-shapes-beside-a-nullptr-handed-as-a-cstr.h, beside the
 * case whose group names it: a C function that answers NULL for 0, and one
 * that reads a C string, NULL included. */
#include <stdint.h>
#include <string.h>
static inline const char *name_or_null(int64_t k) { return k ? "named" : 0; }
static inline int64_t len_of(const char *s) { return s ? (int64_t)strlen(s) : -1; }
