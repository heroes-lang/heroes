/* fixedbugs-coroutines-made-through-a-door.h: the coroutines of `fixedbugs-coroutines-switched-by-hand.h`, whose
 * `makecontext` and `swapcontext` are the ones a door by name hands out (`door_open`), so that no call of either by
 * its name is made: the shape of defect d-p259-clerk-1 (panel 259's clerk, `unseen_carved`). The doors: 1 `dlsym`
 * with `RTLD_DEFAULT`, 2 with `RTLD_NEXT`, 3 with the C library's own handle, 4 with the program's own (`dlopen` of
 * no file), 5 the `dlsym` that `dlsym` hands out, asked with `RTLD_NEXT`, 6 the system's other lookup by name:
 * glibc's `dlvsym` at the version glibc gives the names on this machine, Darwin's `NSLookupAndBindSymbol` and
 * `NSAddressOfSymbol`; a C library that keeps no symbol versions and declares no `dlvsym` has no other, so there
 * door 6 asks `dlsym` with `RTLD_NEXT` again, door 2's question, chosen by `__GLIBC__`, the macro glibc's
 * `features.h` defines (musl 1.2.6 in Alpine 3.25 arm64, whose clang refused the `dlvsym`: defect 3354). The C
 * library's handle is `libc.so.6` on Linux, which musl, with no file of that name, answers with its own (the handle
 * `libc.musl-aarch64.so.1` names, its `printf` musl's, measured there on 2026-12-21). Each is asked before the hand
 * header is read, its two names defined to the pointers here.
 * `dlfcn.h`'s `RTLD_NEXT` and glibc's `dlvsym` are glibc's only under `_GNU_SOURCE`, which glibc reads at its first
 * header, so it is defined here first, as the hand header defines it. */
#if defined(__APPLE__)
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE 1
#elif !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1
#endif
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <ucontext.h>
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#define DOOR_C_LIBRARY "/usr/lib/libSystem.B.dylib"
#else
#define DOOR_C_LIBRARY "libc.so.6"
#if defined(__GLIBC__) && defined(__aarch64__)
#define DOOR_VERSION "GLIBC_2.17"
#elif defined(__GLIBC__)
#define DOOR_VERSION "GLIBC_2.2.5"
#endif
#endif

#if !defined(__APPLE__) && !defined(__GLIBC__)
#include <link.h>
#include <string.h>

/* Where the C library is not glibc and defines no context function (musl, which keeps `libc.so.6` for its own
 * handle), door 3 asks the handle of the library that defines `name` in its place: the first image but the
 * executable (the one holding this code), in the dynamic linker's order, whose dynamic symbol table defines it,
 * its symbols read up to the string table that follows them (`.dynsym` then `.dynstr`), and its file opened again
 * by name: Alpine's `libucontext`, where musl's own handle answered `makecontext` with nothing and the case printed
 * `door -1` (defect 3354). The C library's own name where no image defines it. */
typedef struct {
    const char *name;
    const char *file;
} door_seek;

static int door_image(struct dl_phdr_info *info, size_t size, void *data) {
    (void)size;
    door_seek *seek = (door_seek *)data;
    if (info->dlpi_name == NULL || info->dlpi_name[0] == '\0') return 0;
    uintptr_t base = (uintptr_t)info->dlpi_addr, here = (uintptr_t)&door_image;
    const ElfW(Dyn) *dyn = NULL;
    for (int i = 0; i < info->dlpi_phnum; i += 1) {
        const ElfW(Phdr) *ph = &info->dlpi_phdr[i];
        if (ph->p_type == PT_DYNAMIC) dyn = (const ElfW(Dyn) *)(base + ph->p_vaddr);
        if (ph->p_type == PT_LOAD && here >= base + ph->p_vaddr && here < base + ph->p_vaddr + ph->p_memsz) return 0;
    }
    if (dyn == NULL) return 0;
    uintptr_t symtab = 0, strtab = 0;
    for (; dyn->d_tag != DT_NULL; dyn += 1) {
        if (dyn->d_tag == DT_SYMTAB) symtab = dyn->d_un.d_ptr;
        if (dyn->d_tag == DT_STRTAB) strtab = dyn->d_un.d_ptr;
    }
    if (symtab < base) symtab += base;
    if (strtab < base) strtab += base;
    if (symtab == 0 || strtab <= symtab) return 0;
    const ElfW(Sym) *sym = (const ElfW(Sym) *)symtab;
    size_t n = (strtab - symtab) / sizeof *sym;
    for (size_t k = 0; k < n; k += 1) {
        if (sym[k].st_value != 0 && sym[k].st_shndx != SHN_UNDEF &&
            strcmp((const char *)strtab + sym[k].st_name, seek->name) == 0) {
            seek->file = info->dlpi_name;
            return 1;
        }
    }
    return 0;
}

static const char *door_library(const char *name) {
    door_seek seek = {name, DOOR_C_LIBRARY};
    void *own = dlopen(DOOR_C_LIBRARY, RTLD_NOW | RTLD_NOLOAD);
    if (own != NULL && dlsym(own, name) != NULL) return DOOR_C_LIBRARY;
    dl_iterate_phdr(door_image, &seek);
    return seek.file;
}
#else
static const char *door_library(const char *name) {
    (void)name;
    return DOOR_C_LIBRARY;
}
#endif

typedef void *(*door_sym_fn)(void *, const char *);
typedef void (*door_make_fn)(ucontext_t *, void (*)(void), int, ...);
typedef int (*door_swap_fn)(ucontext_t *, const ucontext_t *);
static door_make_fn door_make = NULL;
static door_swap_fn door_swap = NULL;

/* `name` asked of door `how`, or NULL. The legacy lookups Darwin keeps are marked deprecated; that warning is held
 * off here alone. */
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
static void *door_ask(int32_t how, const char *name) {
    if (how == 1) return dlsym(RTLD_DEFAULT, name);
    if (how == 2) return dlsym(RTLD_NEXT, name);
    if (how == 3 || how == 4) {
        void *handle = dlopen(how == 3 ? door_library(name) : NULL, RTLD_NOW);
        return handle != NULL ? dlsym(handle, name) : NULL;
    }
    if (how == 5) {
        door_sym_fn ask = (door_sym_fn)dlsym(RTLD_NEXT, "dlsym");
        return ask != NULL ? ask(RTLD_NEXT, name) : NULL;
    }
    if (how == 6) {
#if defined(__APPLE__)
        char named[64];
        snprintf(named, sizeof named, "_%s", name);
        NSSymbol symbol = NSIsSymbolNameDefined(named) ? NSLookupAndBindSymbol(named) : NULL;
        return symbol != NULL ? NSAddressOfSymbol(symbol) : NULL;
#elif defined(__GLIBC__)
        return dlvsym(RTLD_NEXT, name, DOOR_VERSION);
#else
        return dlsym(RTLD_NEXT, name);
#endif
    }
    return NULL;
}
#pragma clang diagnostic pop

/* The coroutines' `makecontext` and `swapcontext` taken from door `how`: 0, or -1 where it found either not. */
static inline int32_t door_open(int32_t how) {
    door_make = (door_make_fn)door_ask(how, "makecontext");
    door_swap = (door_swap_fn)door_ask(how, "swapcontext");
    return door_make != NULL && door_swap != NULL ? 0 : -1;
}

#define makecontext(...) door_make(__VA_ARGS__)
#define swapcontext(...) door_swap(__VA_ARGS__)
#include "fixedbugs-coroutines-switched-by-hand.h"
#undef makecontext
#undef swapcontext
