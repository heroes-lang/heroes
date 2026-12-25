/* Defect 3451's fixture: a header whose C library makes its searches macros,
 * on every machine. C23 gives `strchr`, `memchr` and nine more the constness of
 * what they are handed, and glibc 2.43 spells each so where a program asks for
 * C23 or `_GNU_SOURCE`: a macro of its own name that calls the function it
 * names, its answer a pointer to const where the text was one. These are that
 * library's lines, but for its helper's name; what they call and what they
 * answer is what the function alone does. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#define OWN_AS_HANDED(PTR, CTYPE, CALL) \
    _Generic(0 ? (PTR) : (void *)1, const void *: (CTYPE)(CALL), default: CALL)

#undef bsearch
#define bsearch(KEY, BASE, NMEMB, SIZE, COMPAR) \
    OWN_AS_HANDED(BASE, const void *, bsearch(KEY, BASE, NMEMB, SIZE, COMPAR))
#undef memchr
#define memchr(S, C, N) OWN_AS_HANDED(S, const void *, memchr(S, C, N))
#undef strchr
#define strchr(S, C) OWN_AS_HANDED(S, const char *, strchr(S, C))
#undef strrchr
#define strrchr(S, C) OWN_AS_HANDED(S, const char *, strrchr(S, C))
#undef strpbrk
#define strpbrk(S, ACCEPT) OWN_AS_HANDED(S, const char *, strpbrk(S, ACCEPT))
#undef strstr
#define strstr(HAYSTACK, NEEDLE) OWN_AS_HANDED(HAYSTACK, const char *, strstr(HAYSTACK, NEEDLE))
#undef wcschr
#define wcschr(WCS, WC) OWN_AS_HANDED(WCS, const wchar_t *, wcschr(WCS, WC))
#undef wcsrchr
#define wcsrchr(WCS, WC) OWN_AS_HANDED(WCS, const wchar_t *, wcsrchr(WCS, WC))
#undef wcspbrk
#define wcspbrk(WCS, ACCEPT) OWN_AS_HANDED(WCS, const wchar_t *, wcspbrk(WCS, ACCEPT))
#undef wcsstr
#define wcsstr(HAYSTACK, NEEDLE) OWN_AS_HANDED(HAYSTACK, const wchar_t *, wcsstr(HAYSTACK, NEEDLE))
#undef wmemchr
#define wmemchr(S, C, N) OWN_AS_HANDED(S, const wchar_t *, wmemchr(S, C, N))

/* Where `what` begins in `text`, -1 where it is not there. */
static inline int64_t own_place(const char *text, const char *what) {
    const char *at = strstr(text, what);

    return at == NULL ? -1 : (int64_t)(at - text);
}
