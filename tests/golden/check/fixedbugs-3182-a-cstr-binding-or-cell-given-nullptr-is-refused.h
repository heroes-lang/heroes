/* fixedbugs-3182-a-cstr-binding-or-cell-given-nullptr-is-refused.h, beside
 * the case whose groups name it: `tail_after` writes a pointer one past the
 * string's first byte through its `const char **`, or NULL for NULL; the two
 * `_any` doors are the same functions under the names the `ptr` route binds. */
#include <stdint.h>
#include <string.h>
static inline int64_t len_of(const char *s) { return s ? (int64_t)strlen(s) : -1; }
static inline void tail_after(const char *s, const char **tail) { *tail = s ? s + 1 : 0; }
static inline int64_t len_of_any(const char *s) { return len_of(s); }
static inline void tail_after_any(const char *s, const char **tail) { tail_after(s, tail); }
