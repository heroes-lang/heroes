/* Panel 264's ffi-pragmatist's door to Boost.Context 1.92.0's fcontext
 * (`bkdoor.h` of `docs/panel/264-reports/evidence.tar.xz`), the C a Heroes
 * program binds Boost's own context switch through, for defect 2919's cases
 * over a real library.
 *
 * WHY A DOOR. Boost.Context publishes no C header: `jump_fcontext`,
 * `make_fcontext` and `ontop_fcontext` are declared in the C++ header
 * `boost/context/detail/fcontext.hpp`, inside `namespace
 * boost::context::detail`, and exported C++-mangled (`nm -gU
 * libboost_context.dylib`, read 2026-11-28). A Heroes `extern` group names a
 * C header that clang compiles as C, so the binding needs these few lines of
 * C naming the three functions by their linker names. Their agreement with
 * the real C++ header is NOT checked by the Heroes build (it never reads a C++
 * header): the sitting's `bkdoor_check.cpp`, in the same archive, checked it
 * with clang++ against `fcontext.hpp` itself, the type of each function and
 * the layout of `transfer_t`, and the object it compiles names the same
 * symbols this file does (its `nm -u`). A machine with no Boost.Context
 * lacks the library the group links, and the case is skipped there.
 *
 * WHAT A SANITIZED BUILD NEEDS. AddressSanitizer must be told of every switch
 * between stacks, as Boost's own `continuation` does under `BOOST_USE_ASAN`:
 * `bk_switch` brackets the raw jump with `__sanitizer_start_switch_fiber` and
 * `__sanitizer_finish_switch_fiber`, and a context's function opens with
 * `bk_entered`. */
#ifndef FIXEDBUGS_2919_BKDOOR_H
#define FIXEDBUGS_2919_BKDOOR_H

#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>
#include <unistd.h>

typedef void *bk_fctx;
typedef struct bk_transfer {
    bk_fctx fctx;
    void *data;
} bk_transfer;

#if defined(__APPLE__)
#define BK_SYM(s) "_" s
#else
#define BK_SYM(s) s
#endif

bk_transfer bk_jump_fcontext(bk_fctx to, void *vp) __asm__(BK_SYM("_ZN5boost7context6detail13jump_fcontextEPvS2_"));
bk_fctx bk_make_fcontext(void *sp, size_t size, void (*fn)(bk_transfer))
    __asm__(BK_SYM("_ZN5boost7context6detail13make_fcontextEPvmPFvNS1_10transfer_tEE"));
bk_transfer bk_ontop_fcontext(bk_fctx to, void *vp, bk_transfer (*fn)(bk_transfer))
    __asm__(BK_SYM("_ZN5boost7context6detail14ontop_fcontextEPvS2_PFNS1_10transfer_tES3_E"));

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define BK_ASAN 1
#endif
#endif
#if !defined(BK_ASAN) && defined(__SANITIZE_ADDRESS__)
#define BK_ASAN 1
#endif
#if defined(BK_ASAN)
#include <sanitizer/common_interface_defs.h>
#endif

/* A stack's lowest byte and size, as the sanitizer's fiber calls take it. */
typedef struct bk_stack {
    const void *lo;
    size_t size;
} bk_stack;

/* Switch to `to`, on stack `to_st`; back here, `*from` holds the stack of
 * the context that switched back (when sanitized; zeros otherwise). */
static inline bk_transfer bk_switch(bk_fctx to, void *data, bk_stack to_st, bk_stack *from) {
#if defined(BK_ASAN)
    void *fake = NULL;
    __sanitizer_start_switch_fiber(&fake, to_st.lo, to_st.size);
    bk_transfer t = bk_jump_fcontext(to, data);
    const void *lo = NULL;
    size_t size = 0;
    __sanitizer_finish_switch_fiber(fake, &lo, &size);
    if (from != NULL) {
        from->lo = lo;
        from->size = size;
    }
    return t;
#else
    (void)to_st;
    if (from != NULL) {
        from->lo = NULL;
        from->size = 0;
    }
    return bk_jump_fcontext(to, data);
#endif
}

/* The first line of a context's function: the sanitizer learns it arrived,
 * and `*from` the stack it came from. */
static inline void bk_entered(bk_stack *from) {
#if defined(BK_ASAN)
    const void *lo = NULL;
    size_t size = 0;
    __sanitizer_finish_switch_fiber(NULL, &lo, &size);
    if (from != NULL) {
        from->lo = lo;
        from->size = size;
    }
#else
    if (from != NULL) {
        from->lo = NULL;
        from->size = 0;
    }
#endif
}

/* A stack as Boost's `protected_fixedsize_stack` makes one: mapped, its
 * lowest page a guard. */
static inline int bk_stack_new(bk_stack *st, size_t size) {
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
    size = (size + page - 1) / page * page + page;
    void *p = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (p == MAP_FAILED) return -1;
    if (mprotect(p, page, PROT_NONE) != 0) return -1;
    st->lo = (char *)p + page;
    st->size = size - page;
    return 0;
}

/* A context on `st` running `fn`, made as Boost makes one: from the top. */
static inline bk_fctx bk_make(bk_stack st, void (*fn)(bk_transfer)) {
    return bk_make_fcontext((char *)st.lo + st.size, st.size, fn);
}

#endif
