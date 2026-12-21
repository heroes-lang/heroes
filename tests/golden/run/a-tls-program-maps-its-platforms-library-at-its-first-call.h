/* Task 3230's fixture: whether the platform's TLS libraries are mapped
 * into this process now, read from the loader's own list, which nothing
 * here changes for good.
 *
 * `mapped` answers 1 where every one is, 0 where none is, and -1 where some
 * are and some are not:
 *   - macOS: Network, Security and CoreFoundation, the images the loader
 *     lists (`_dyld_image_count`, `_dyld_get_image_name`), each by the
 *     framework's own folder in its path;
 *   - Linux: OpenSSL, `libssl.so.3` with `libcrypto.so.3` or the pair of
 *     version 4, each asked of the loader with `RTLD_NOLOAD`, which opens
 *     nothing that is not already open, its count given back at once;
 *   - Windows: `secur32.dll` and `crypt32.dll` (`GetModuleHandleW`, which
 *     takes no count).
 * `at_launch` answers 1 where the member links its libraries, so the
 * loader maps them before `main`: Windows, by `#pragma comment(lib)` in
 * `runtime/platform/hero_tls.c`; 0 on macOS and Linux, where the member
 * opens them at its first call. */
#ifndef A_TLS_PROGRAM_MAPS_ITS_PLATFORMS_LIBRARY_AT_ITS_FIRST_CALL_H
#define A_TLS_PROGRAM_MAPS_ITS_PLATFORMS_LIBRARY_AT_ITS_FIRST_CALL_H

#include <stdint.h>

#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#include <string.h>
#else
#include <dlfcn.h>
#endif

/* Every one of `count` answered mapped: 1; none: 0; some: -1. */
static inline int64_t tls_mapped_answer(int count, int of) {
    return count == of ? 1 : count == 0 ? 0 : -1;
}

#if defined(__APPLE__)
/* Whether an image the loader lists has `folder` in its path. */
static inline int tls_image_listed(const char *folder) {
    uint32_t count = _dyld_image_count();

    for (uint32_t i = 0; i < count; i += 1) {
        const char *name = _dyld_get_image_name(i);

        if (name != NULL && strstr(name, folder) != NULL) {
            return 1;
        }
    }
    return 0;
}
#elif !defined(_WIN32)
/* Whether `name` is open in this process, asked so that it opens nothing. */
static inline int tls_library_open(const char *name) {
    void *already = dlopen(name, RTLD_LAZY | RTLD_LOCAL | RTLD_NOLOAD);

    if (already == NULL) {
        return 0;
    }
    (void)dlclose(already);
    return 1;
}
#endif

static inline int64_t mapped(void) {
#if defined(_WIN32)
    return tls_mapped_answer((GetModuleHandleW(L"secur32.dll") != NULL) + (GetModuleHandleW(L"crypt32.dll") != NULL), 2);
#elif defined(__APPLE__)
    return tls_mapped_answer(tls_image_listed("/Network.framework/") + tls_image_listed("/Security.framework/") + tls_image_listed("/CoreFoundation.framework/"), 3);
#else
    int three = tls_library_open("libssl.so.3") + tls_library_open("libcrypto.so.3");
    int four = tls_library_open("libssl.so.4") + tls_library_open("libcrypto.so.4");

    if (three == 2 || four == 2) {
        return 1;
    }
    return three + four == 0 ? 0 : -1;
#endif
}

static inline int64_t at_launch(void) {
#if defined(_WIN32)
    return 1;
#else
    return 0;
#endif
}

#endif
