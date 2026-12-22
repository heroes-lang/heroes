/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/siglookup.c — `dlsym` and `dlvsym` answered with this runtime's own
 * definition for every C library name it defines, on Linux and every POSIX
 * system but Darwin (defect 2522's row 3, the author's ruling C of
 * 2026-11-20; panel 251's R1; defect d-p259-clerk-1; design.md §1.12, §4.19).
 *
 * WHAT IT IS FOR. `parts/siginstall.c`, `parts/sigjump_save.c` and
 * `parts/sigjump_make.c` define the C library's installers, its save points and
 * jumps, and `makecontext`, so every call of them by name reaches this runtime,
 * and the thunk can ask whether a handler of C's is running
 * (`parts/sigguard.c`'s fourth question) and which ranges `makecontext` was
 * given, which the jump records read (`parts/sigentries.c`). A library that
 * asks `dlsym` for one of those names, with the C library's own handle or with
 * `RTLD_NEXT`, was answered the C library's own and went around them: a handler
 * a `sigaction` so found installed called the program's function through 24
 * frames of its own, and the function ran inside the signal, 20 runs of 20 at
 * `-O0` and at `-O2` in Linux arm64 (lane-signals' `r2522dl`, 2026-11-20); and
 * a `makecontext` so found named no stack, so two coroutines on stacks carved
 * from the thread's own were read as the thread's and a correct program was
 * refused in the words of a signal handler it does not have, 3 runs of 3 in
 * Linux arm64 (`unseen_carved`, panel 259's clerk, 2026-11-25). So this runtime
 * defines `dlsym` and `dlvsym` too, and answers its own definition for those
 * names, which is what a call of them by name reaches.
 *
 * THE NAMES (`hero_dl_ours`) are every function this runtime defines that the
 * C library also exports, enumerated from the objects (`nm` of the runtime's
 * object against `nm -D` of the image's `libc.so.6`, glibc 2.41 in Linux
 * arm64, 2026-11-25; x86-64's `libc.so.6` read the same, its object unrun):
 * the ten installers, the eleven save points, jumps and
 * context functions, and `dlsym` and `dlvsym` themselves, so that neither
 * hands out the C library's own. Every other name the C library exports at
 * one of their addresses is among them (`signal`, `bsd_signal` and `ssignal`;
 * `longjmp`, `_longjmp` and `siglongjmp`; read from the same `nm -D`). The
 * case `run/fixedbugs-every-name-the-runtime-defines-in-place-of-the-c-librarys-is-answered-by-every-door`
 * reads the names from the executable's own dynamic symbols at run time, so a
 * definition added without its row here fails it, naming the name and the door.
 *
 * THE DOORS answered: `dlsym` and `dlvsym` with `RTLD_DEFAULT`, `RTLD_NEXT`,
 * the C library's handle, `dlopen(NULL)`'s and a `dlmopen` handle, either
 * found through the other, called from the executable or from a library: the
 * executable's dynamic symbols hold all 23, so a library's call of `dlsym` or
 * `dlvsym` reaches the ones below (a library's `RTLD_NEXT`, `RTLD_DEFAULT` and
 * `dlvsym` lookups of `makecontext` answered the runtime's in Linux arm64).
 *
 * WHO IS NOT ANSWERED, and why each:
 *
 * - A LIBRARY THAT DEFINES THE NAME ITSELF, asking for the definition after
 *   its own: an interposer (a preloaded tool, a sanitizer built as a shared
 *   runtime) finds the next `sigaction` that way and calls it from its own.
 *   Answered this runtime's, whose own `sigaction` reaches the interposer's
 *   (`RTLD_NEXT` from the executable), it would call itself until its stack
 *   ended, the loop panel 251 measured on Darwin when the rewrite took an
 *   interposer's slots. Such a lookup is handed to the C library's by a tail
 *   call, so it sees its caller's address, as `RTLD_NEXT` needs.
 * - A NAME NOT AMONG THEM, handed on the same way.
 * - A VERSION NAMING ANOTHER FUNCTION than the one its image gives the name
 *   by default, which `dlvsym` hands on: an older interface, whose arguments
 *   this runtime's definition would misread. glibc 2.41 exports none for
 *   these names on aarch64 or x86-64 (every version of each lies at one
 *   address, the same `nm -D`).
 * - UNDER AddressSanitizer, ANY LOOKUP BEFORE THE SANITIZER HAS STARTED: its
 *   runtime asks `dlsym(RTLD_NEXT, ...)` for every function it intercepts
 *   before it has mapped its shadow, so this file is not instrumented, the C
 *   library's own `dlvsym` is found with no call, and a `.preinit_array`
 *   entry, run before any library's constructor, starts the sanitizer first
 *   and then arms the answer. The sanitizer keeps the C library's own for
 *   what it calls itself.
 * - UNDER MemorySanitizer, THE SAME, by the same entry: its start,
 *   `__msan_init`, asks `dlsym` (`__sanitizer::InitTlsSize`) before it has
 *   mapped its shadow, and a function it instruments writes the shadow of
 *   its own frame first, so until task 3171 every program built under it
 *   ended SIGSEGV at that write in this `dlsym`'s prologue, saying nothing
 *   (Linux arm64, Debian clang 22.1.8, 2026-12-11, read by lldb). Its
 *   `no_sanitize("memory")` still instruments a function, to keep its
 *   writes' shadow clean, so the functions reached before the sanitizer has
 *   started carry `disable_sanitizer_instrumentation` there, which leaves
 *   them as `no_sanitize("address")` leaves them under AddressSanitizer
 *   (`HERO_DL_EARLY`). No build of `heroes` asks MemorySanitizer: the CI's
 *   instrument leg compiles a program's `--emit-c` and this runtime with it
 *   (`tests/harness/msan.hero`).
 *
 * FINDING THE C LIBRARY'S OWN, which these definitions displace in every
 * image. `dlvsym` is read from the dynamic symbol table of the first image
 * after the executable that defines it, in the dynamic linker's list (the
 * executable's `DT_DEBUG`), which is where `RTLD_NEXT` from the executable
 * finds it; no function is called for it, since one called before the
 * sanitizer has started may be an interceptor that cannot answer yet. `dlsym`
 * is asked of it by the version glibc gives it since 2.34, where `libdl`
 * merged into `libc.so.6`, then by the architecture's first. The runtime's own
 * lookups of what it wraps (`hero_dl_next`) go to the C library's `dlsym`
 * directly.
 *
 * WHERE THE C LIBRARY IS NOT glibc (task 3158: musl, Alpine Linux's), what
 * glibc's `<dlfcn.h>` alone declares is not there: no `dlvsym`, no symbol
 * versions, no `dladdr1` (musl 1.2.6's `nm -D` in Alpine 3.25 arm64, and its
 * `<dlfcn.h>`, read 2026-12-21). The arm is chosen by the macro glibc's
 * `<features.h>` defines, `__GLIBC__`, under which its `<dlfcn.h>` declares
 * the three. There `dlsym` itself is read from the first image after the
 * executable that defines it, as glibc's `dlvsym` is; this runtime defines
 * no `dlvsym`, which such a C library neither declares nor exports; and a
 * caller's image is named by `dladdr` and told from the executable's by the
 * image `_DYNAMIC` lies in, since musl's list names the executable by the
 * path it was run by (`./probe` for a program run so, 2026-12-21) where
 * glibc's leaves it empty. Under a sanitizer the answer is armed by the
 * executable's first constructor where no `.preinit_array` ran
 * (`hero_dl_arm_late`, below).
 *
 * WHAT IT DOES NOT REACH, said (defect 2522's rows): a name found by walking an
 * image's symbol table by hand; `__libc_dlsym` and `__libc_dlvsym`, which
 * glibc no longer exports (2.41's `nm -D` lists neither); glibc's internal
 * `__libc_sigaction`, which it exports for itself (`GLIBC_PRIVATE`), another
 * function than `sigaction`, which every door answers as the C library's own
 * (Linux arm64, 2026-11-25), so a handler it installs is past every installer
 * here as one a raw `rt_sigaction` system call installs is; glibc's own
 * internal installs and jumps. A program library defining
 * `dlsym` is told `ffi_defined_elsewhere` (panel 239's member, which reads the
 * link's own duplicate). */

#if !defined(_WIN32) && !defined(__APPLE__)

#include <link.h>

/* What a function reached before the sanitizer has started is built without
 * (above): AddressSanitizer's checks, and under MemorySanitizer every word of
 * its instrumentation. gcc has no MemorySanitizer and never reads the second. */
#if defined(__has_feature)
#if __has_feature(memory_sanitizer)
#define HERO_DL_MSAN 1
#endif
#endif
#if defined(HERO_DL_MSAN)
#define HERO_DL_EARLY __attribute__((no_sanitize("address"), disable_sanitizer_instrumentation))
#else
#define HERO_DL_EARLY __attribute__((no_sanitize("address")))
#endif

typedef void *(*hero_dl_sym_fn)(void *, const char *);

static _Atomic(hero_dl_sym_fn) hero_dl_real_sym = NULL;

#if defined(__GLIBC__)
typedef void *(*hero_dl_vsym_fn)(void *, const char *, const char *);

static _Atomic(hero_dl_vsym_fn) hero_dl_real_vsym = NULL;

/* The version glibc gave `dlsym` at its first release on this architecture,
 * tried after 2.34's. A machine not named here is refused by name (defect
 * 2849): until then every other one was given GLIBC_2.0, a version no port
 * younger than glibc 2.0 holds, and a port younger than 2.34 holds 2.34's
 * neither: loongarch64's `dlsym` is GLIBC_2.36, linked against its first
 * glibc and against 2.40 alike, where x86-64's is 2.2.5 and then 2.34 (`zig
 * cc` 0.15.2's glibc, read by `objdump -T` on 2026-12-03). Its first call of
 * `dlsym` would have ended the program with *the C library's own dlsym was
 * not found*. A machine is added here with the version read for it. 64-bit
 * POWER, named here until then, is refused first by `parts/sigjump_save.c`,
 * and 32-bit x86 by `heroes_runtime.h`'s refcount. */
#if defined(__x86_64__)
#define HERO_DL_FIRST_VERSION "GLIBC_2.2.5"
#elif defined(__aarch64__)
#define HERO_DL_FIRST_VERSION "GLIBC_2.17"
#elif defined(__riscv) && __riscv_xlen == 64
#define HERO_DL_FIRST_VERSION "GLIBC_2.27"
#elif defined(__arm__)
#define HERO_DL_FIRST_VERSION "GLIBC_2.4"
#elif defined(__s390x__)
#define HERO_DL_FIRST_VERSION "GLIBC_2.2"
#else
#error "the Heroes runtime names no first glibc version of dlsym for this machine (parts/siglookup.c, HERO_DL_FIRST_VERSION): add the version glibc's port gave it, as `objdump -T libc.so.6` names dlsym's oldest, once the machine runs the runtime's cases (defect 2849)"
#endif
#endif

/* Whether two names are the same bytes; compared here, since the sanitizer
 * may answer `strcmp` before it can. */
HERO_DL_EARLY static bool hero_dl_same(const char *a, const char *b) {
    while (*a != '\0' && *a == *b) {
        a += 1;
        b += 1;
    }
    return *a == *b;
}

/* -- the C library's own, found by reading, never by asking --------------- */

/* The executable's own dynamic section, which the link editor defines. */
extern ElfW(Dyn) _DYNAMIC[];

/* An address an image's dynamic entry holds, as the dynamic linker left it:
 * glibc adds the image's base in place where the section is writable, and
 * leaves the offset where it is not (the vDSO, RISC-V); an offset lies below
 * the base of an image loaded anywhere but address 0. */
HERO_DL_EARLY static uintptr_t hero_dl_at(const struct link_map *map, ElfW(Addr) ptr) {
    return ptr < map->l_addr ? map->l_addr + ptr : ptr;
}

/* Whether the symbol `sym` at index `i` is the default definition of the
 * function `name`: defined, a function, not a hidden version, the same name. */
HERO_DL_EARLY static bool hero_dl_is(const ElfW(Sym) *sym, uint32_t i, const ElfW(Half) *versym, const char *strs,
                                     const char *name) {
    return sym->st_shndx != SHN_UNDEF && ELF64_ST_TYPE(sym->st_info) == STT_FUNC &&
           (versym == NULL || (versym[i] & 0x8000) == 0) && hero_dl_same(strs + sym->st_name, name);
}

/* The default definition of the function `name` in the image `map`, read from
 * its dynamic symbol table: its entry, or NULL where the image defines none.
 * By its GNU hash where it has one, else by its System V hash (`DT_HASH`),
 * which an image linked with `--hash-style=sysv` carries alone (task 3158: a
 * library the musl arm of `sigjump.c` reads a size from may be one). */
HERO_DL_EARLY static const ElfW(Sym) *hero_dl_entry(const struct link_map *map, const char *name) {
    const ElfW(Sym) *syms = NULL;
    const char *strs = NULL;
    const uint32_t *gnu = NULL;
    const uint32_t *sysv = NULL;
    const ElfW(Half) *versym = NULL;
    for (const ElfW(Dyn) *d = map->l_ld; d != NULL && d->d_tag != DT_NULL; d += 1) {
        if (d->d_tag == DT_SYMTAB) syms = (const ElfW(Sym) *)hero_dl_at(map, d->d_un.d_ptr);
        if (d->d_tag == DT_STRTAB) strs = (const char *)hero_dl_at(map, d->d_un.d_ptr);
        if (d->d_tag == DT_GNU_HASH) gnu = (const uint32_t *)hero_dl_at(map, d->d_un.d_ptr);
        if (d->d_tag == DT_HASH) sysv = (const uint32_t *)hero_dl_at(map, d->d_un.d_ptr);
        if (d->d_tag == DT_VERSYM) versym = (const ElfW(Half) *)hero_dl_at(map, d->d_un.d_ptr);
    }
    if (syms == NULL || strs == NULL) return NULL;
    if (gnu != NULL) {
        if (gnu[0] == 0) return NULL;
        uint32_t hash = 5381;
        for (const unsigned char *c = (const unsigned char *)name; *c != '\0'; c += 1) hash = hash * 33 + *c;
        const uint32_t *buckets = (const uint32_t *)((const ElfW(Addr) *)(gnu + 4) + gnu[2]);
        const uint32_t *chain = buckets + gnu[0];
        for (uint32_t i = buckets[hash % gnu[0]]; i != 0 && i >= gnu[1]; i += 1) {
            uint32_t link = chain[i - gnu[1]];
            if ((link | 1) == (hash | 1) && hero_dl_is(&syms[i], i, versym, strs, name)) return &syms[i];
            if ((link & 1) != 0) break;
        }
        return NULL;
    }
    if (sysv == NULL || sysv[0] == 0) return NULL;
    uint32_t hash = 0;
    for (const unsigned char *c = (const unsigned char *)name; *c != '\0'; c += 1) {
        hash = (hash << 4) + *c;
        uint32_t high = hash & 0xf0000000u;
        if (high != 0) hash ^= high >> 24;
        hash &= ~high;
    }
    const uint32_t *chain = sysv + 2 + sysv[0];
    for (uint32_t i = sysv[2 + hash % sysv[0]], n = 0; i != 0 && i < sysv[1] && n < sysv[1]; i = chain[i], n += 1) {
        if (hero_dl_is(&syms[i], i, versym, strs, name)) return &syms[i];
    }
    return NULL;
}

/* The same definition's address, or NULL. */
HERO_DL_EARLY static void *hero_dl_defined(const struct link_map *map, const char *name) {
    const ElfW(Sym) *sym = hero_dl_entry(map, name);
    return sym == NULL ? NULL : (void *)(map->l_addr + sym->st_value);
}

/* The first image after the executable, in the dynamic linker's list (the
 * executable's `DT_DEBUG`), that defines the function `name`: its definition
 * there, or NULL. Where `RTLD_NEXT` from the executable finds it. */
HERO_DL_EARLY static void *hero_dl_after_executable(const char *name) {
    const struct r_debug *debug = NULL;
    for (const ElfW(Dyn) *d = _DYNAMIC; d->d_tag != DT_NULL; d += 1) {
        if (d->d_tag == DT_DEBUG) debug = (const struct r_debug *)d->d_un.d_ptr;
    }
    void *found = NULL;
    const struct link_map *map = debug != NULL && debug->r_map != NULL ? debug->r_map->l_next : NULL;
    for (; map != NULL && found == NULL; map = map->l_next) found = hero_dl_defined(map, name);
    return found;
}

#if defined(__GLIBC__)
/* The C library's own `dlvsym`: the first image after the executable, in the
 * dynamic linker's list, that defines it. */
HERO_DL_EARLY static hero_dl_vsym_fn hero_dl_real_v(void) {
    hero_dl_vsym_fn real = atomic_load_explicit(&hero_dl_real_vsym, memory_order_acquire);
    if (real != NULL) return real;
    real = (hero_dl_vsym_fn)hero_dl_after_executable("dlvsym");
    if (real == NULL) {
        hero_signal_say("panic: the C library's own dlvsym was not found\n");
        _exit(134);
    }
    atomic_store_explicit(&hero_dl_real_vsym, real, memory_order_release);
    return real;
}

#endif

/* The C library's own `dlsym`, found once: asked of glibc's own `dlvsym` by
 * its version, else read as `dlvsym` is, where no version exists. */
HERO_DL_EARLY static hero_dl_sym_fn hero_dl_real(void) {
    hero_dl_sym_fn real = atomic_load_explicit(&hero_dl_real_sym, memory_order_acquire);
    if (real != NULL) return real;
#if defined(__GLIBC__)
    real = (hero_dl_sym_fn)hero_dl_real_v()(RTLD_NEXT, "dlsym", "GLIBC_2.34");
    if (real == NULL) real = (hero_dl_sym_fn)hero_dl_real_v()(RTLD_NEXT, "dlsym", HERO_DL_FIRST_VERSION);
#else
    real = (hero_dl_sym_fn)hero_dl_after_executable("dlsym");
#endif
    if (real == NULL) {
        hero_signal_say("panic: the C library's own dlsym was not found\n");
        _exit(134);
    }
    atomic_store_explicit(&hero_dl_real_sym, real, memory_order_release);
    return real;
}

/* The definition of `name` after the executable's, the C library's own where
 * no library interposes it: what `parts/siginstall.c` and `parts/sigjump.c`
 * wrap, asked of the C library's `dlsym`, which `dlsym` below would answer
 * with this runtime's own. Its caller is this executable, which is what
 * `RTLD_NEXT` is measured from. */
static void *hero_dl_next(const char *name) { return hero_dl_real()(RTLD_NEXT, name); }

/* -- the answer ------------------------------------------------------------- */

/* This runtime's definition of `name`, or NULL: every function it defines that
 * the C library exports (above). `makecontext` is defined on glibc's two
 * architectures whose wrapper `parts/sigjump_make.c` writes. Three of them
 * glibc declares deprecated, so their addresses are taken with that warning
 * off: a warning in the runtime is one in every program's build. */
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
HERO_DL_EARLY static void *hero_dl_ours(const char *name) {
    static const struct {
        const char *name;
        void *ours;
    } table[] = {
        {"sigaction", (void *)sigaction},
        {"__sigaction", (void *)__sigaction},
        {"signal", (void *)signal},
        {"bsd_signal", (void *)bsd_signal},
        {"ssignal", (void *)ssignal},
        {"__sysv_signal", (void *)__sysv_signal},
        {"sysv_signal", (void *)sysv_signal},
        {"sigset", (void *)sigset},
        {"sigignore", (void *)sigignore},
        {"siginterrupt", (void *)siginterrupt},
        {"setjmp", (void *)(setjmp)},
        {"_setjmp", (void *)(_setjmp)},
        {"__sigsetjmp", (void *)(__sigsetjmp)},
#if !defined(__GLIBC__)
        {"sigsetjmp", (void *)(sigsetjmp)},
#endif
        {"getcontext", (void *)(getcontext)},
        {"longjmp", (void *)(longjmp)},
        {"_longjmp", (void *)(_longjmp)},
        {"siglongjmp", (void *)(siglongjmp)},
        {"__longjmp_chk", (void *)__longjmp_chk},
        {"setcontext", (void *)(setcontext)},
        {"swapcontext", (void *)(swapcontext)},
#if defined(__aarch64__) || defined(__x86_64__)
        {"makecontext", (void *)(makecontext)},
#endif
        {"dlsym", (void *)dlsym},
#if defined(__GLIBC__)
        {"dlvsym", (void *)dlvsym},
#endif
    };
    if (name == NULL) return NULL;
    for (size_t i = 0; i < sizeof table / sizeof table[0]; i += 1) {
        if (hero_dl_same(name, table[i].name)) return table[i].ours;
    }
    return NULL;
}
#pragma clang diagnostic pop

/* 0 until the answer may be given: at once, except under a sanitizer, where
 * the `.preinit_array` entry below sets it once the sanitizer has started. */
#if defined(HERO_JMP_ASAN)
static _Atomic int hero_dl_armed = 0;
void __asan_init(void);
static void hero_dl_arm(void) {
    __asan_init();
    atomic_store_explicit(&hero_dl_armed, 1, memory_order_release);
}
__attribute__((section(".preinit_array"), used)) static void (*hero_dl_arm_early)(void) = hero_dl_arm;
#define HERO_DL_ARMED() (atomic_load_explicit(&hero_dl_armed, memory_order_acquire) != 0)
#elif defined(HERO_DL_MSAN)
/* MemorySanitizer's the same way; the entry itself is reached before it has
 * started, so it is built as the lookups are. */
static _Atomic int hero_dl_armed = 0;
void __msan_init(void);
HERO_DL_EARLY static void hero_dl_arm(void) {
    __msan_init();
    atomic_store_explicit(&hero_dl_armed, 1, memory_order_release);
}
__attribute__((section(".preinit_array"), used)) static void (*hero_dl_arm_early)(void) = hero_dl_arm;
#define HERO_DL_ARMED() (atomic_load_explicit(&hero_dl_armed, memory_order_acquire) != 0)
#else
#define HERO_DL_ARMED() 1
#endif

#if defined(HERO_JMP_ASAN) || defined(HERO_DL_MSAN)
/* WHERE THE C LIBRARY RUNS NO `.preinit_array` (task 3158): musl runs the
 * executable's `.init_array` and never its `.preinit_array` (Alpine 3.25,
 * musl 1.2.6: a program with an entry in each ran the second alone,
 * 2026-12-21), so the entry above never ran and the answer was never armed:
 * under AddressSanitizer every door answered the C library's own, and a
 * handler a `sigaction` so found installed went around this runtime (three
 * cases of defect 2522 at `--sanitize` in Alpine arm64, the same day). The
 * executable's first constructor arms it there, the sanitizer started first
 * as the entry starts it, where it reads that the entry did not run; where
 * the entry ran it finds the answer armed and does nothing. Before it, the
 * constructors of the libraries the executable needs, which the dynamic
 * linker runs before the executable's own, are answered the C library's
 * own: the window a C library with no `.preinit_array` leaves, said. */
HERO_DL_EARLY __attribute__((constructor(101))) static void hero_dl_arm_late(void) {
    if (!HERO_DL_ARMED()) hero_dl_arm();
}
#endif

/* Whether `caller` lies in a library, not the executable, that defines `name`
 * itself: asked of that library's own handle, its answer's image compared with
 * the caller's. */
static bool hero_dl_caller_defines(const void *caller, const char *name, hero_dl_sym_fn real) {
    Dl_info info;
#if defined(__GLIBC__)
    struct link_map *map = NULL;
    if (dladdr1(caller, &info, (void **)&map, RTLD_DL_LINKMAP) == 0 || map == NULL) return false;
    if (map->l_name == NULL || map->l_name[0] == '\0') return false;
    const char *path = map->l_name;
#else
    Dl_info executable;
    if (dladdr(caller, &info) == 0 || info.dli_fname == NULL || info.dli_fname[0] == '\0') return false;
    if (dladdr(_DYNAMIC, &executable) == 0 || executable.dli_fbase == info.dli_fbase) return false;
    const char *path = info.dli_fname;
#endif
    void *self = dlopen(path, RTLD_NOLOAD | RTLD_LAZY);
    if (self == NULL) return false;
    void *own = real(self, name);
    Dl_info where;
    bool defines = own != NULL && dladdr(own, &where) != 0 && where.dli_fbase == info.dli_fbase;
    dlclose(self);
    return defines;
}

/* THE C LIBRARY'S `dlsym`, displaced: one of the names, asked by anyone but a
 * library that defines it, is answered this runtime's definition wherever the
 * C library would have answered one at all; everything else is the C
 * library's own answer, reached by a tail call. */
HERO_DL_EARLY void *dlsym(void *restrict handle, const char *restrict name) {
    hero_dl_sym_fn real = hero_dl_real();
    void *ours = HERO_DL_ARMED() ? hero_dl_ours(name) : NULL;
    if (ours == NULL || hero_dl_caller_defines(__builtin_return_address(0), name, real)) {
        __attribute__((musttail)) return real(handle, name);
    }
    return real(handle, name) != NULL ? ours : NULL;
}

#if defined(__GLIBC__)
/* Whether `found` is the definition its own image gives `name` by default,
 * read from that image's dynamic symbol table: a version `dlvsym` was asked
 * for that names the same function the name names. */
static bool hero_dl_by_default(void *found, const char *name) {
    Dl_info info;
    struct link_map *map = NULL;
    if (dladdr1(found, &info, (void **)&map, RTLD_DL_LINKMAP) == 0 || map == NULL) return false;
    return hero_dl_defined(map, name) == found;
}

/* THE C LIBRARY'S `dlvsym`, displaced the same way: one of the names, at a
 * version naming the function its image gives the name by default, is
 * answered this runtime's definition; a version naming another function, and
 * everything else, is the C library's own answer, reached by a tail call. */
HERO_DL_EARLY void *dlvsym(void *restrict handle, const char *restrict name, const char *restrict version) {
    hero_dl_vsym_fn real = hero_dl_real_v();
    void *ours = HERO_DL_ARMED() ? hero_dl_ours(name) : NULL;
    if (ours == NULL || hero_dl_caller_defines(__builtin_return_address(0), name, hero_dl_real())) {
        __attribute__((musttail)) return real(handle, name, version);
    }
    void *found = real(handle, name, version);
    if (found == NULL) return NULL;
    if (found != ours && !hero_dl_by_default(found, name)) {
        __attribute__((musttail)) return real(handle, name, version);
    }
    return ours;
}
#endif

#endif
