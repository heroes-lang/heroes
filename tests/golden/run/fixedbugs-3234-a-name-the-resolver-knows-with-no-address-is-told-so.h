/* Defect 3234's fixture: the numbers the C library's own `netdb.h` gives
 * `getaddrinfo`'s two answers for a name it knows and finds no address of,
 * read with every name the library declares. glibc declares `EAI_NODATA`
 * and `EAI_ADDRFAMILY` only under `_GNU_SOURCE`, which it reads once, at the
 * first header that includes its `features.h`. This header is the program's
 * first group, and a unit reads no header of the C library before its groups
 * (`heroes_runtime.h`, panel 205's R3), so the switch below reaches glibc; a
 * unit where it came too late is refused here, never read as a library that
 * names neither number. Windows' resolver rows in `hero_net.c` name Winsock's
 * numbers with no switch at all, so its answers here are 0. */
#if defined(__linux__) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <stdint.h>
#if !defined(_WIN32)
#include <netdb.h>
#endif
#if defined(__GLIBC__) && !defined(__USE_GNU)
#error "defect 3234's fixture: glibc read its switches before this header, so its netdb.h names neither EAI_NODATA nor EAI_ADDRFAMILY here"
#endif

/* The library's number for a name with no address, 0 where it names none
 * of its own: none, or one that is its `EAI_NONAME`'s or its
 * `EAI_ADDRFAMILY`'s. */
static inline int64_t no_address(void) {
#if !defined(_WIN32) && defined(EAI_NODATA) && EAI_NODATA != EAI_NONAME && \
    (!defined(EAI_ADDRFAMILY) || EAI_NODATA != EAI_ADDRFAMILY)
    return EAI_NODATA;
#else
    return 0;
#endif
}

/* The library's number for a name with no address of the family asked, 0
 * where it names none of its own. */
static inline int64_t no_family(void) {
#if !defined(_WIN32) && defined(EAI_ADDRFAMILY) && EAI_ADDRFAMILY != EAI_NONAME
    return EAI_ADDRFAMILY;
#else
    return 0;
#endif
}
