/* fixedbugs-3182-a-group-records-cstr-field-given-nullptr-is-refused.h, beside
 * the case whose group names it: a struct whose name field C reads NULL from,
 * answering -1 for it, and the same struct with the field a `void *`. */
#include <stdint.h>
#include <string.h>
typedef struct named { const char *name; int64_t n; } named;
typedef struct tagged { const void *name; int64_t n; } tagged;
static inline int64_t name_len(named v) { return v.name ? (int64_t)strlen(v.name) : -1; }
static inline int64_t tag_len(tagged v) { return v.name ? (int64_t)strlen((const char *)v.name) : -1; }
