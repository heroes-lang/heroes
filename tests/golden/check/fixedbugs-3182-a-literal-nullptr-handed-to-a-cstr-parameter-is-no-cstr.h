/* fixedbugs-3182-a-literal-nullptr-handed-to-a-cstr-parameter-is-no-cstr.h,
 * beside the case whose group names it. `len_of` is a C function whose contract
 * takes NULL, answering -1 for it, which is the shape defect 3182's run
 * panicked on all the same; `is_null` is the route, a `ptr`. */
#include <stdint.h>
#include <string.h>
static inline int64_t len_of(const char *s) { return s ? (int64_t)strlen(s) : -1; }
static inline int64_t len_or_none(const char *s) { return s ? (int64_t)strlen(s) : -1; }
static inline int64_t is_null(void *p) { return p == 0; }
