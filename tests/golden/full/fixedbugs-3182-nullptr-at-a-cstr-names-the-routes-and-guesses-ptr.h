/* fixedbugs-3182-nullptr-at-a-cstr-names-the-routes-and-guesses-ptr.h, beside
 * the case whose group names it: a struct with a C string field. */
#include <stdint.h>
typedef struct named { const char *name; int64_t n; } named;
