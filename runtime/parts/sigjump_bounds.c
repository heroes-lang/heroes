/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/sigjump_bounds.c — the bounds of the C library's own load of a
 * context, where a switch's last steps take the target's registers (defect
 * 2916, `sigguard.c`'s `hero_signal_loading`; defect 3352; design.md §1.12).
 * Found before `main` by `sigjump.c`'s `hero_jmp_find`, for its `setcontext`
 * (`k` 0) and its `swapcontext` (1): each function's bounds from its symbol's
 * size, else decoded from its own instructions; and, where the function
 * leaves itself by a direct branch to another (a tail call), that function's
 * bounds too, up to `HERO_SIGNAL_LOADS` in all, since the load is then there.
 * Darwin's `_setcontext` is read by `rebind_decode.c`. Needs `sigjump.c`
 * before it and `siglookup.c` after. */

#if !defined(_WIN32) && !defined(__APPLE__)

#if !defined(__GLIBC__)
/* `parts/siglookup.c`, below: the entry of `name` in an image's dynamic
 * symbol table, and the executable's dynamic section. */
static const ElfW(Sym) *hero_dl_entry(const struct link_map *map, const char *name);
extern ElfW(Dyn) _DYNAMIC[];
#endif

/* WHERE THE SYMBOL HAS NO SIZE (defect 3352), the bounds are decoded from the
 * function's own instructions: from its first byte to the end of its first
 * instruction that leaves it unconditionally, a branch, an indirect branch or
 * a return (a call comes back, and is passed), every instruction between
 * reached from the entry by falling through, read inside the executable
 * segment the function lies in and within HERO_JMP_LOAD_REACH bytes of it. An
 * instruction the decode does not know ends it with no bounds, as before
 * this defect: the load is then not stopped, never given a length guessed.
 * Alpine's `libucontext` 1.5.2, written in assembly, gives its `setcontext`,
 * `swapcontext` and `getcontext` no size on either architecture (`nm -D -S`),
 * and no unwind entry covers them (`readelf --debug-dump=frames`: its FDEs
 * cover its C alone, `makecontext` and a local trampoline); decoded, arm64's
 * `setcontext` ends at +0x50 (`br x16`) and its `swapcontext` at +0x78 (its
 * `ret`, past its `bl` of `setcontext`), x86-64's at +0x68 and +0xe0, each a
 * `ret`: the end of each function, as objdump reads it. The next symbol's
 * address is no bound: that trampoline, in no dynamic table, lies between
 * `makecontext`'s end (+0x198) and `getcontext`, the next symbol. Darwin's
 * `_setcontext` is read the same way, to its first return
 * (`rebind_decode.c`). */
#define HERO_JMP_LOAD_REACH ((uintptr_t)1024)

/* The end of the executable segment holding `at`, read from the program
 * headers the dynamic linker hands `dl_iterate_phdr`; 0 where none does. */
typedef struct {
    uintptr_t at;
    uintptr_t end;
} HeroJmpSegment;

static int hero_jmp_segment_of(struct dl_phdr_info *info, size_t size, void *data) {
    (void)size;
    HeroJmpSegment *seg = (HeroJmpSegment *)data;
    for (int i = 0; i < (int)info->dlpi_phnum; i += 1) {
        const ElfW(Phdr) *ph = &info->dlpi_phdr[i];
        if (ph->p_type != PT_LOAD || (ph->p_flags & PF_X) == 0) continue;
        uintptr_t lo = (uintptr_t)info->dlpi_addr + (uintptr_t)ph->p_vaddr;
        uintptr_t hi = lo + (uintptr_t)(ph->p_filesz < ph->p_memsz ? ph->p_filesz : ph->p_memsz);
        if (seg->at >= lo && seg->at < hi) {
            seg->end = hi;
            return 1;
        }
    }
    return 0;
}

#if defined(__aarch64__)
/* AArch64: every instruction four bytes. Leaving: `b`, `br`, `ret`, `retaa`
 * and `retab`, and the authenticated `braa`, `brab`, `braaz` and `brabz`. */
static uintptr_t hero_jmp_decode_end(uintptr_t fn, uintptr_t end) {
    for (uintptr_t at = fn; at + 4 <= end; at += 4) {
        uint32_t w = 0;
        memcpy(&w, (const void *)at, sizeof w);
        if ((w & 0xfc000000u) == 0x14000000u || (w & 0xfffffc1fu) == 0xd61f0000u ||
            (w & 0xfffffc1fu) == 0xd65f0000u || w == 0xd65f0bffu || w == 0xd65f0fffu ||
            (w & 0xfefff800u) == 0xd61f0800u) {
            return at + 4;
        }
    }
    return 0;
}
#elif defined(__x86_64__)
/* x86-64: the length of the instruction at `p`, of which `n` bytes may be
 * read, and whether it leaves (`ret`, `jmp` in each form, `ud2`); 0 where this
 * decode does not know it. Known: the legacy prefixes a C library's code
 * carries (`66`, `f2`, `f3`, `2e`, `3e`), one REX byte, and the one-byte and
 * `0f` opcodes of moves, loads, stores, arithmetic, the x87 and SSE state's
 * loads and saves, pushes, pops, calls, `syscall` and the hint `nop`s
 * (`endbr64` among them), each with its ModRM, SIB, displacement and
 * immediate as the architecture defines them (Intel's SDM, volume 2,
 * chapter 2 and appendix A). */
static size_t hero_jmp_x64_length(const uint8_t *p, size_t n, bool *leaves) {
    size_t i = 0;
    bool opsize = false, rexw = false;
    *leaves = false;
    while (i < n && i < 4 && (p[i] == 0x66 || p[i] == 0xf2 || p[i] == 0xf3 || p[i] == 0x2e || p[i] == 0x3e)) {
        if (p[i] == 0x66) opsize = true;
        i += 1;
    }
    if (i < n && (p[i] & 0xf0) == 0x40) {
        rexw = (p[i] & 0x08) != 0;
        i += 1;
    }
    if (i >= n) return 0;
    uint8_t op = p[i++];
    bool modrm = false;
    size_t imm = 0;
    size_t full = rexw || !opsize ? 4 : 2; /* an immediate of the operand's size, at most 32 bits */
    int group = -1;                        /* the ModRM `reg` field decides, for 0xf6, 0xf7 and 0xff */
    if (op == 0x0f) {
        if (i >= n) return 0;
        uint8_t two = p[i++];
        if (two == 0x05) return i;
        if (two == 0x0b) {
            *leaves = true;
            return i;
        }
        if (two == 0x1e || two == 0x1f || two == 0xae || two == 0x10 || two == 0x11 || two == 0x28 || two == 0x29 ||
            two == 0x6f || two == 0x7f || two == 0xd6 || (two >= 0x40 && two <= 0x4f) || two == 0xb6 ||
            two == 0xb7 || two == 0xbe || two == 0xbf || two == 0xaf) {
            modrm = true;
        } else if (two >= 0x80 && two <= 0x8f) {
            imm = 4;
        } else {
            return 0;
        }
    } else if (op < 0x40) {
        if ((op & 7) < 4) {
            modrm = true;
        } else if ((op & 7) == 4) {
            imm = 1;
        } else if ((op & 7) == 5) {
            imm = full;
        } else {
            return 0;
        }
    } else if ((op >= 0x50 && op <= 0x5f) || op == 0x90 || op == 0xc9 || op == 0xfc || op == 0x98 || op == 0x99) {
        return i;
    } else if (op == 0xc3) {
        *leaves = true;
        return i;
    } else if (op == 0xc2) {
        *leaves = true;
        return i + 2 <= n ? i + 2 : 0;
    } else if (op == 0xe9 || op == 0xeb) {
        *leaves = true;
        size_t rel = op == 0xe9 ? 4 : 1;
        return i + rel <= n ? i + rel : 0;
    } else if (op == 0xe8) {
        imm = 4;
    } else if (op >= 0x70 && op <= 0x7f) {
        imm = 1;
    } else if (op >= 0xb8 && op <= 0xbf) {
        imm = rexw ? 8 : opsize ? 2 : 4;
    } else if (op >= 0xb0 && op <= 0xb7) {
        imm = 1;
    } else if (op == 0x68) {
        imm = full;
    } else if (op == 0x6a || op == 0xa8) {
        imm = 1;
    } else if (op == 0xa9) {
        imm = full;
    } else if (op == 0x63 || (op >= 0x84 && op <= 0x8b) || op == 0x8d || op == 0x8f || (op >= 0xd0 && op <= 0xd3) ||
               (op >= 0xd8 && op <= 0xdf) || op == 0xfe) {
        modrm = true;
    } else if (op == 0x80 || op == 0x83 || op == 0xc0 || op == 0xc1 || op == 0xc6 || op == 0x6b) {
        modrm = true;
        imm = 1;
    } else if (op == 0x81 || op == 0xc7 || op == 0x69) {
        modrm = true;
        imm = full;
    } else if (op == 0xf6 || op == 0xf7 || op == 0xff) {
        modrm = true;
        group = op;
    } else {
        return 0;
    }
    if (modrm) {
        if (i >= n) return 0;
        uint8_t m = p[i++];
        unsigned mod = m >> 6, reg = (m >> 3) & 7, rm = m & 7;
        if (mod != 3 && rm == 4) {
            if (i >= n) return 0;
            uint8_t sib = p[i++];
            if (mod == 0 && (sib & 7) == 5) i += 4;
        }
        if (mod == 0 && rm == 5) i += 4;
        if (mod == 1) i += 1;
        if (mod == 2) i += 4;
        if (group == 0xf6 && reg <= 1) imm = 1;
        if (group == 0xf7 && reg <= 1) imm = full;
        if (group == 0xff && (reg == 4 || reg == 5)) *leaves = true;
        if (group == 0xff && reg == 7) return 0;
    }
    return i + imm <= n ? i + imm : 0;
}

static uintptr_t hero_jmp_decode_end(uintptr_t fn, uintptr_t end) {
    uintptr_t at = fn;
    while (at < end) {
        bool leaves = false;
        size_t len = hero_jmp_x64_length((const uint8_t *)at, (size_t)(end - at), &leaves);
        if (len == 0) return 0;
        at += len;
        if (leaves) return at;
    }
    return 0;
}
#else
static uintptr_t hero_jmp_decode_end(uintptr_t fn, uintptr_t end) {
    (void)fn;
    (void)end;
    return 0;
}
#endif

/* The end of the function at `fn` where its symbol gives no size: decoded,
 * 0 where it cannot be. Before `main`, never inside a signal. */
static uintptr_t hero_jmp_load_end(uintptr_t fn) {
    HeroJmpSegment seg = {fn, 0};
    dl_iterate_phdr(hero_jmp_segment_of, &seg);
    if (seg.end <= fn) return 0;
    uintptr_t end = seg.end - fn > HERO_JMP_LOAD_REACH ? fn + HERO_JMP_LOAD_REACH : seg.end;
    return hero_jmp_decode_end(fn, end);
}

/* WHERE THE LOAD IS REACHED BY A TAIL BRANCH (defect 3352), a function's
 * bounds hold no load at all: `libucontext_posix` 1.5.2, the wrappers Alpine
 * ships beside `libucontext`, sizes its `setcontext` (0x44 bytes) and its
 * `swapcontext` (0x4c) on arm64, and each sets the signal mask, then branches
 * to `libucontext_setcontext` or `libucontext_swapcontext` through its own
 * PLT (`b` at +0x30 and +0x38; each stub `adrp x16`, `ldr x17, [x16, #n]`,
 * `add x16`, `br x17`); on x86-64 (0x2d and 0x3f bytes) by a `jmp` through
 * the slot itself, `ff 25`, at +0x20 and +0x30 (objdump, 2026-12-21). So
 * every direct unconditional branch whose target lies outside the function
 * is followed, through a stub of the shape above (arm64, with or without a
 * leading `bti c`) or a `jmp` through its slot (x86-64, with or without
 * `endbr64`), to the address the slot holds; a `jmp` through a slot inside
 * the function is followed the same way. A target is taken only where the
 * dynamic linker names it the start of a function it exports
 * (`hero_jmp_region`): a slot a lazy binding has not filled yet points into
 * the stubs, which no dynamic symbol starts at, and is passed; so is a
 * branch to code of the C library's own that it does not export. A
 * conditional branch out, a call, a branch through a register are not
 * followed; the load past one is not stopped, as before this defect. glibc
 * 2.41's `swapcontext` on arm64 ends in a `b` to its `setcontext`, whose
 * bounds it then holds twice (measured the same day). */
typedef struct {
    uintptr_t at;
    uintptr_t n;
    bool mapped;
} HeroJmpSpan;

static int hero_jmp_span_of(struct dl_phdr_info *info, size_t size, void *data) {
    (void)size;
    HeroJmpSpan *span = (HeroJmpSpan *)data;
    for (int i = 0; i < (int)info->dlpi_phnum; i += 1) {
        const ElfW(Phdr) *ph = &info->dlpi_phdr[i];
        if (ph->p_type != PT_LOAD) continue;
        uintptr_t lo = (uintptr_t)info->dlpi_addr + (uintptr_t)ph->p_vaddr;
        uintptr_t hi = lo + (uintptr_t)ph->p_memsz;
        if (span->at >= lo && span->at <= hi && hi - span->at >= span->n) {
            span->mapped = true;
            return 1;
        }
    }
    return 0;
}

/* The word at `slot`, 0 where no image the dynamic linker loaded maps it. */
static uintptr_t hero_jmp_slot(uintptr_t slot) {
    HeroJmpSpan span = {slot, sizeof(uintptr_t), false};
    dl_iterate_phdr(hero_jmp_span_of, &span);
    if (!span.mapped) return 0;
    uintptr_t to = 0;
    memcpy(&to, (const void *)slot, sizeof to);
    return to;
}

#if defined(__aarch64__)
/* The slot a stub at `to` branches through, 0 where `to` holds no stub. */
static uintptr_t hero_jmp_stub_slot(uintptr_t to) {
    HeroJmpSegment seg = {to, 0};
    dl_iterate_phdr(hero_jmp_segment_of, &seg);
    if (seg.end <= to || seg.end - to < 20) return 0;
    uint32_t w[5];
    memcpy(w, (const void *)to, sizeof w);
    int i = w[0] == 0xd503245fu ? 1 : 0;
    if ((w[i] & 0x9f00001fu) != 0x90000010u || (w[i + 1] & 0xffc003ffu) != 0xf9400211u ||
        (w[i + 2] & 0xffc003ffu) != 0x91000210u || w[i + 3] != 0xd61f0220u) {
        return 0;
    }
    uint32_t page = ((w[i] >> 29) & 3u) | (((w[i] >> 5) & 0x7ffffu) << 2);
    int64_t pages = (int64_t)(page ^ 0x100000u) - 0x100000;
    uintptr_t base = ((to + (uintptr_t)i * 4) & ~(uintptr_t)0xfff) + (uintptr_t)(pages * 4096);
    return base + (uintptr_t)((w[i + 1] >> 10) & 0xfffu) * 8;
}

/* The targets of the direct unconditional branches in [fn, end) that leave
 * it, at most `room`. */
static int hero_jmp_tails(uintptr_t fn, uintptr_t end, uintptr_t *out, int room) {
    int n = 0;
    for (uintptr_t at = fn; at + 4 <= end && n < room; at += 4) {
        uint32_t w = 0;
        memcpy(&w, (const void *)at, sizeof w);
        if ((w & 0xfc000000u) != 0x14000000u) continue;
        int64_t words = (int64_t)((w & 0x03ffffffu) ^ 0x02000000u) - 0x02000000;
        uintptr_t to = at + (uintptr_t)(words * 4);
        if (to < fn || to >= end) out[n++] = to;
    }
    return n;
}
#elif defined(__x86_64__)
/* The slot a `jmp` through memory at `to` reads, `ff 25` and its offset from
 * the next instruction, after an `endbr64` and a `bnd` or `notrack` prefix
 * where they stand; 0 where `to` holds no such `jmp`. */
static uintptr_t hero_jmp_stub_slot(uintptr_t to) {
    HeroJmpSegment seg = {to, 0};
    dl_iterate_phdr(hero_jmp_segment_of, &seg);
    if (seg.end <= to || seg.end - to < 11) return 0;
    uint8_t b[11];
    memcpy(b, (const void *)to, sizeof b);
    size_t i = b[0] == 0xf3 && b[1] == 0x0f && b[2] == 0x1e && b[3] == 0xfa ? 4 : 0;
    if (b[i] == 0xf2 || b[i] == 0x3e) i += 1;
    if (b[i] != 0xff || b[i + 1] != 0x25) return 0;
    int32_t off = 0;
    memcpy(&off, &b[i + 2], sizeof off);
    return to + i + 6 + (uintptr_t)(intptr_t)off;
}

/* The targets of the direct unconditional `jmp`s in [fn, end) that leave it,
 * and the address of each `jmp` through a slot, at most `room`, read by the
 * decode above from the entry on; it stops at the first instruction the
 * decode does not know. */
static int hero_jmp_tails(uintptr_t fn, uintptr_t end, uintptr_t *out, int room) {
    int n = 0;
    uintptr_t at = fn;
    while (at < end && n < room) {
        bool leaves = false;
        const uint8_t *p = (const uint8_t *)at;
        size_t len = hero_jmp_x64_length(p, (size_t)(end - at), &leaves);
        if (len == 0) break;
        if (leaves) {
            size_t i = 0;
            while (i < len && (p[i] == 0x66 || p[i] == 0xf2 || p[i] == 0xf3 || p[i] == 0x2e || p[i] == 0x3e)) i += 1;
            if (i < len && (p[i] & 0xf0) == 0x40) i += 1;
            intptr_t rel = 0;
            bool direct = false;
            if (p[i] == 0xe9 && i + 5 == len) {
                int32_t r32 = 0;
                memcpy(&r32, &p[i + 1], sizeof r32);
                rel = r32;
                direct = true;
            } else if (p[i] == 0xeb && i + 2 == len) {
                rel = (int8_t)p[i + 1];
                direct = true;
            } else if (p[i] == 0xff && i + 1 < len && p[i + 1] == 0x25) {
                out[n++] = at;
            }
            uintptr_t to = at + len + (uintptr_t)rel;
            if (direct && (to < fn || to >= end)) out[n++] = to;
        }
        at += len;
    }
    return n;
}
#else
static uintptr_t hero_jmp_stub_slot(uintptr_t to) {
    (void)to;
    return 0;
}

static int hero_jmp_tails(uintptr_t fn, uintptr_t end, uintptr_t *out, int room) {
    (void)fn;
    (void)end;
    (void)out;
    (void)room;
    return 0;
}
#endif

/* The function a branch to `to` reaches: the address the slot of a stub at
 * `to` holds, else `to` itself. */
static uintptr_t hero_jmp_through(uintptr_t to) {
    uintptr_t slot = hero_jmp_stub_slot(to);
    return slot != 0 ? hero_jmp_slot(slot) : to;
}

/* The bounds of the function at `fn`, given as the C library's load `k`'s
 * `hop`th region: from its symbol's size, else decoded (above); none where
 * the dynamic linker does not name `fn` the start of a function it exports,
 * or where neither answers. Returns the end, 0 for none. glibc's `dladdr1`
 * gives the symbol's entry; where the C library is not glibc and has none
 * (task 3158), the entry is read from the dynamic symbol table of the image
 * in the dynamic linker's list whose definition of the name `dladdr` gives
 * lies at `fn`. */
static uintptr_t hero_jmp_region(int k, int hop, uintptr_t fn) {
    Dl_info info;
    const ElfW(Sym) *sym = NULL;
#if defined(__GLIBC__)
    if (fn == 0 || dladdr1((void *)fn, &info, (void **)&sym, RTLD_DL_SYMENT) == 0) return 0;
#else
    if (fn == 0 || dladdr((void *)fn, &info) == 0 || info.dli_sname == NULL) return 0;
    const struct r_debug *debug = NULL;
    for (const ElfW(Dyn) *d = _DYNAMIC; d->d_tag != DT_NULL; d += 1) {
        if (d->d_tag == DT_DEBUG) debug = (const struct r_debug *)d->d_un.d_ptr;
    }
    for (const struct link_map *map = debug != NULL ? debug->r_map : NULL; map != NULL && sym == NULL;
         map = map->l_next) {
        const ElfW(Sym) *entry = hero_dl_entry(map, info.dli_sname);
        if (entry != NULL && map->l_addr + entry->st_value == fn) sym = entry;
    }
#endif
    if ((uintptr_t)info.dli_saddr != fn) return 0;
    uintptr_t end = sym != NULL && sym->st_size != 0 ? fn + (uintptr_t)sym->st_size : hero_jmp_load_end(fn);
    if (end <= fn) return 0;
    hero_signal_load_is(k, hop, fn, end);
    return end;
}

/* The C library's own `setcontext` (`k` 0) or `swapcontext` (1) at `fn`, and
 * the functions its tail branches reach, breadth first, each once, at most
 * `HERO_SIGNAL_LOADS` in all. Before `main`, never inside a signal. */
static void hero_jmp_load_bounds(int k, void *fn) {
    uintptr_t at[HERO_SIGNAL_LOADS] = {(uintptr_t)fn};
    int n = fn != NULL ? 1 : 0;
    for (int i = 0; i < n; i += 1) {
        uintptr_t end = hero_jmp_region(k, i, at[i]);
        uintptr_t to[HERO_SIGNAL_LOADS];
        int tails = end != 0 ? hero_jmp_tails(at[i], end, to, HERO_SIGNAL_LOADS) : 0;
        for (int t = 0; t < tails && n < HERO_SIGNAL_LOADS; t += 1) {
            uintptr_t r = hero_jmp_through(to[t]);
            bool seen = r == 0;
            for (int j = 0; j < n && !seen; j += 1) seen = at[j] == r;
            if (!seen) at[n++] = r;
        }
    }
}

#endif
