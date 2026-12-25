/* A header that marks its pointers, as macOS's own do: clang prints the
 * callback of `marked` as `long long (* _Nonnull)(void * _Nullable, long long)`. */
#ifndef FIXEDBUGS_NNN14_H
#define FIXEDBUGS_NNN14_H

#include <stddef.h>

#pragma clang assume_nonnull begin

static inline long long marked(long long (*f)(void * _Nullable user, long long n), long long n) {
    return f(NULL, n);
}

static inline size_t maybe(size_t (* _Nullable f)(size_t), size_t n) { return f ? f(n) : 0; }

#pragma clang assume_nonnull end

#endif
