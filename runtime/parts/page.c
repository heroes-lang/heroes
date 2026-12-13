/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION), as
 * `heroes_runtime.h`.
 *
 * parts/page.c — the size of this process's memory pages, asked of the
 * system one way, checked, and kept (defect 3108, lane b41-errno-sys,
 * 2026-12-05). `platform/hero_layer_page.h` says what `hero_memory_page`
 * answers and why there is one way; this file is its definition and the
 * runtime's own reader, `hero_page_size`, which every stack, guard page and
 * mapping of the runtime is measured by: the signal stack (`stack.c`), a
 * thread's stack (`spawn.c`), the stacks callbacks run and are decided on
 * (`cbstack.c`) and a lend's pages (`lend.c`).
 *
 * THE SOURCE ON DARWIN IS THE KERNEL'S, never `sysconf`: `sysconf` and
 * `getpagesize` read the size by `sysctl`, which a sandbox may refuse, and
 * under `(deny sysctl-read)` both answered -1 with EPERM while `vm_page_size`
 * read 16384 (the coordinator's probe, `coord/probe-sandbox/page.c`, the
 * night of 2026-12-05). `vm_page_size` is a word of the C library the kernel
 * fills before the program's first line, so no rule stands between it and
 * this process.
 *
 * ASKED ONCE (panel 263's R13 item 7, `cbstack.c`'s reason until this file
 * held it): asked of `sysconf` at every callback's entry it cost 46 and 22
 * instructions of the 310 a callback took over the base. The process's for
 * its whole life, so one word every thread may race to fill with the same
 * answer; a refusal is kept as nothing, and asked again. */

#include <errno.h>
#if defined(__APPLE__)
#include <mach/vm_page_size.h>
#endif

static _Atomic int64_t hero_page_known = 0;

int64_t hero_memory_page(void) {
    int64_t page = atomic_load_explicit(&hero_page_known, memory_order_relaxed);
    int refused = 0;

    if (__builtin_expect(page > 0, 1)) {
        return page;
    }
#if defined(_WIN32)
    {
        SYSTEM_INFO info;

        GetSystemInfo(&info);
        page = (int64_t)info.dwPageSize;
    }
#elif defined(__APPLE__)
    page = (int64_t)vm_page_size;
#else
    errno = 0;
    page = (int64_t)sysconf(_SC_PAGESIZE);
    refused = errno;
#endif
    if (page <= 0 || (page & (page - 1)) != 0) {
        errno = refused;
        return -1;
    }
    atomic_store_explicit(&hero_page_known, page, memory_order_relaxed);
    return page;
}

/* A system that tells no page's size ends the program here, its words saying
 * so, since no stack, guard page or mapping this runtime makes is sound on a
 * page it does not know; never a size made up, never `SIZE_MAX` cast from
 * -1. `refused` is the `errno` the asking left. */
__attribute__((cold, noinline, noreturn)) static void hero_page_untold(int refused) {
    char msg[256];

    snprintf(msg, sizeof msg,
             "the system told this program no size for its memory's pages, which every stack and guard "
             "page this runtime makes is measured by (system error %d)",
             refused);
    hero_panic(msg);
}

/* The page's size for the runtime's own stacks and mappings: the kept word
 * read where it is filled, `hero_memory_page` asked only where it is not.
 * THE TELLING OF NONE IS A FUNCTION OF ITS OWN (task 3004): with its
 * 256-byte message in this frame, the Windows x86-64 build at `-O2` kept this
 * function a call of its own, 16 instructions a callback (lane w-box's
 * count, 2026-12-11); out of line, the read is a load and a test in every
 * caller. */
static inline size_t hero_page_size(void) {
    int64_t page = atomic_load_explicit(&hero_page_known, memory_order_relaxed);

    if (__builtin_expect(page > 0, 1)) {
        return (size_t)page;
    }
    page = hero_memory_page();
    if (__builtin_expect(page <= 0, 0)) {
        hero_page_untold(errno);
    }
    return (size_t)page;
}
