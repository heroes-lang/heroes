/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/cfi.c — how to step out of one frame of the executable, or of a shared
 * object the loader had mapped when the program began, from the call frame
 * information its link wrote, on Linux (design.md §1.12, §4.17; defect 3321,
 * 2026-12-16; defect 3323, 2026-12-17).
 *
 * WHAT IT SERVES. A report of a fault names the function a program's author
 * goes to, so a name that is a function of C where the program's own ran out
 * sends the reader, a model above all, to the wrong place: design.md §4.17
 * asks an error to carry what fixing it needs. And it is read inside a
 * handler of a process that is already failing, where a read that faults or
 * strays is the corruption design.md §1.12 forbids: so every read below is
 * bounded, and a table that is not what it claims gives no answer.
 *
 * WHY THE WALK NEEDS IT. A fault's report names the Heroes function nearest
 * the fault (`parts/stack.c`'s `hero_stack_blame_in`) by climbing frame
 * records from the frame register: every Heroes function keeps one
 * (`-fno-omit-frame-pointer`, `compiler/cli/flags.hero`), and so does the
 * runtime, compiled with the program's words. A function of C linked into the
 * same executable need not, and may hold anything in that register. Under
 * MemorySanitizer at `-O0` each frame's locals are marked unwritten by a call
 * of `memset`, which the sanitizer's runtime answers with
 * `__interceptor_memset`, compiled without frame records: at its own call of
 * the C library's `memset` it holds a byte of its state in `rbp` (`movzbl
 * (%rax), %ebp`, Debian clang 22.1.8's runtime, Linux x86-64). A stack that
 * ran out on that call's return address handed the walk a frame register of
 * 0, the walk climbed nothing, and the report named the interceptor, `panic:
 * stack exhausted in _interceptor_memset`, where the program's
 * `slot.go_deep` had run out: the CI's MemorySanitizer leg at `dc5d1f4b1`
 * (run 49866874995), and 8 runs of 100 in the Linux x86-64 container.
 *
 * WHAT IT READS. `.eh_frame`, the table the compiler writes for every
 * function whatever its flags and the static linker gathers for the whole
 * image, found through the sorted index of `.eh_frame_hdr`
 * (`PT_GNU_EH_FRAME`), in the file `parts/symbols.c` maps from
 * `/proc/self/exe`. Nothing here calls the system, takes a lock or allocates,
 * so a signal handler may ask; every offset and length read from the file is
 * checked against the segment it lies in, so a table that is not what it
 * claims gives no answer rather than a wild read. The format is the Linux
 * Standard Base's (Core, § 10.6, "Exception Frames"), DWARF's call frame
 * instructions (DWARF 5, § 6.4) with the pointer encodings `DW_EH_PE_*`.
 *
 * WHAT IT ANSWERS for an address of the executable: the row of its function's
 * table at that address, which says how the canonical frame address is found
 * (the stack pointer the caller had at the call: a register, the stack
 * pointer or the frame register, plus an offset), and where the return
 * address and the caller's frame register were saved. Reading the stack those
 * rules point into is the walk's (`parts/stack.c`'s `hero_stack_c_step`),
 * which bounds every read by the stack that ran out.
 *
 * THE SHARED OBJECTS (defect 3323, 2026-12-17). A stack that ran out inside a
 * function of a shared library keeping no frame record, glibc's `fnmatch` on
 * Debian's x86-64, was told with no function at all: the table that steps out
 * of it is the library's, and only the loader knows where each object lies,
 * which a handler may not ask (defect 2622: `dladdr` waits on the loader's
 * lock, which a thread inside `dlopen` holds). So the objects are found
 * before any fault, as the program begins (`hero_cfi_objects_take`, from the
 * guard's installation, before the program's first line): each object the
 * loader names and whose headers hold an index, `PT_GNU_EH_FRAME`, its base and
 * its program headers as the loader keeps them, and each kept mapped by one
 * reference of `dlopen`'s that is never given back, so no `dlclose` of the
 * program's can unmap what a handler reads. The handler reads such an object's
 * index and entries where they lie in memory, each read inside the part of a
 * loadable, readable segment its file fills, as it reads the executable's file.
 *
 * AN OBJECT LOADED LATER, by a `dlopen` of the program's, is the loader's to
 * locate. A fault's report does not ask it. A jump's hook does (defect 3453,
 * `hero_cfi_row_now`), as it asks which door C jumps from under: a plugin's
 * own copy of a library is such an object.
 *
 * WHERE IT DOES NOT ANSWER: an address outside the executable and the objects
 * found as the program began, asked by a fault's report; an object
 * the loader does not name (the vDSO) or whose `dlopen` does not answer the
 * object found; a function no frame description covers, as a
 * routine of assembly written without `.cfi_*` directives may be, whose
 * report names no function (`stack.c`'s `hero_stack_blame_in`; defects 3324
 * and 3452), save the one AArch64's link register returns to. Reading such a
 * routine's own first instructions for its caller was built and refused on
 * 2026-12-25 (panel 273's route (e), defect 3330): entered past its saves, it
 * named functions that had returned
 * (`tests/golden/run/c-entered-past-its-saves-*`); an image with no
 * `.eh_frame_hdr`, or whose index is not in the encoding both GNU ld and lld
 * write (`DW_EH_PE_datarel | DW_EH_PE_sdata4`); a row whose canonical frame
 * address is a DWARF expression or a register other than those two; an
 * augmentation it does not know; and a big-endian machine, which no platform
 * of this project is. The walk then ends at that frame, and reads a frame
 * record only of a function of the program's or this runtime's (defect 3452:
 * until 2026-12-25 it read on by the records, which such C need not keep). */

#if defined(__linux__) && (defined(__x86_64__) || defined(__aarch64__)) && defined(__BYTE_ORDER__) && \
    __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__

#define HERO_CFI 1

#include <dlfcn.h>

/* The DWARF numbers of the registers a step reads (the psABIs' DWARF register
 * tables: x86-64's `rbp` 6 and `rsp` 7, AArch64's `x29` and `sp` 31). The
 * return address's column is the table's own, read from each entry. */
#if defined(__x86_64__)
#define HERO_CFI_FP 6u
#define HERO_CFI_SP 7u
#else
#define HERO_CFI_FP 29u
#define HERO_CFI_SP 31u
#endif

/* How a register of the caller is found. `SAME`, it holds what it held in
 * this frame (a register no rule names is that, by the format's convention);
 * `AT`, saved at the canonical frame address plus `off`; `IS`, it is that
 * address plus `off`; `NONE`, it has no value, which the outermost frame's
 * return address is; `OTHER`, in another register or by an expression, which
 * a step does not follow. */
enum { HERO_CFI_SAME, HERO_CFI_AT, HERO_CFI_IS, HERO_CFI_NONE, HERO_CFI_OTHER };

typedef struct {
    int how;
    int64_t off;
} HeroCfiRule;

/* One row: the canonical frame address is register `cfa_reg` plus `cfa_off`;
 * the caller's frame register and the return address by their rules; and on
 * AArch64 whether the return address was signed (`DW_CFA_AARCH64_negate_ra_state`),
 * so the step strips its signature before naming it. */
typedef struct {
    unsigned cfa_reg;
    int64_t cfa_off;
    int cfa_known;
    HeroCfiRule fp, ra;
    int ra_signed;
} HeroCfiRow;

/* A run of the file's bytes, `[at, end)`, inside the segment that begins at
 * offset `start`, and what the file's program headers add to an offset there
 * to give its address, `vdelta`. */
typedef struct {
    const unsigned char *file;
    size_t start, at, end;
    uint64_t vdelta;
    int bad;
} HeroCfiCursor;

/* AN IMAGE WHOSE TABLE IS READ: the executable, through the copy of its file
 * `parts/symbols.c` maps, each segment's bytes found at its offset in the file;
 * or a shared object found as the program began, read where it lies in memory
 * (`in_memory`), `file` then its base, so that `file[v]` is the byte its
 * headers place at `v`. Either way a read stays inside the part of one
 * loadable segment its file fills. */
typedef struct {
    const unsigned char *file;
    size_t file_size;
    const ElfW(Phdr) *segments;
    size_t segment_count;
    uintptr_t bias;
    int in_memory;
} HeroCfiImage;

/* The bytes of the segment holding the address `v` the image's headers give,
 * from it to the segment's end in the file, or a bad cursor. */
static HeroCfiCursor hero_cfi_at(const HeroCfiImage *t, uint64_t v) {
    HeroCfiCursor c = {t->file, 0, 0, 0, 0, 1};
    for (size_t i = 0; i < t->segment_count; i++) {
        const ElfW(Phdr) *p = &t->segments[i];
        if (p->p_type != PT_LOAD || v < p->p_vaddr || v - p->p_vaddr >= p->p_filesz) continue;
        if (t->in_memory) {
            /* Mapped readable, and the file's part of it no longer than the
             * whole: else the headers are not what the loader mapped. */
            if ((p->p_flags & PF_R) == 0 || p->p_filesz > p->p_memsz || p->p_vaddr > SIZE_MAX - p->p_filesz) return c;
            c.start = (size_t)p->p_vaddr;
            c.at = (size_t)v;
            c.end = (size_t)(p->p_vaddr + p->p_filesz);
            c.vdelta = 0;
            c.bad = 0;
            return c;
        }
        if (p->p_offset > t->file_size || p->p_filesz > t->file_size - p->p_offset) return c;
        c.start = (size_t)p->p_offset;
        c.at = (size_t)(p->p_offset + (v - p->p_vaddr));
        c.end = (size_t)(p->p_offset + p->p_filesz);
        c.vdelta = p->p_vaddr - p->p_offset;
        c.bad = 0;
        return c;
    }
    return c;
}

/* `n` bytes, at most eight, little-endian. */
static uint64_t hero_cfi_fixed(HeroCfiCursor *c, size_t n) {
    if (c->bad || c->end - c->at < n) {
        c->bad = 1;
        return 0;
    }
    uint64_t v = 0;
    for (size_t i = 0; i < n; i++) v |= (uint64_t)c->file[c->at + i] << (8 * i);
    c->at += n;
    return v;
}

static void hero_cfi_skip(HeroCfiCursor *c, uint64_t n) {
    if (c->bad || c->end - c->at < n) {
        c->bad = 1;
        return;
    }
    c->at += (size_t)n;
}

/* An unsigned LEB128 number; one past 64 bits is bad. */
static uint64_t hero_cfi_uleb(HeroCfiCursor *c) {
    uint64_t v = 0;
    for (unsigned shift = 0; shift < 7 * 16 && !c->bad && c->at < c->end; shift += 7) {
        unsigned b = c->file[c->at++];
        uint64_t part = b & 0x7f;
        if (shift >= 64 ? part != 0 : shift > 57 && part >> (64 - shift) != 0) break;
        if (shift < 64) v |= part << shift;
        if ((b & 0x80) == 0) return v;
    }
    c->bad = 1;
    return 0;
}

/* An unsigned LEB128 number a rule takes as an offset, which it scales,
 * adds or negates as a signed one: bad above `INT64_MAX`, the widest offset
 * a signed number holds, so no offset read here is the most negative
 * number, whose negation C leaves undefined. Until the review of defect
 * 3321's repair (2026-12-17) each was read by `hero_cfi_uleb` and
 * cast, and `DW_CFA_GNU_negative_offset_extended` handed 2^63 negated
 * INT64_MIN: UBSan's `negation of -9223372036854775808 cannot be
 * represented`, in the review's harness over a table that holds it, and in a
 * `--sanitize` program whose trap the crash handler's walk read it for
 * (`run/fixedbugs-3321-an-offset-too-wide-to-negate-in-the-call-frame-information-stops-the-climb`).
 * Such a table answers nothing for its function, and the walk reads the
 * frame records alone, as for every other malformed instruction. */
static int64_t hero_cfi_uoff(HeroCfiCursor *c) {
    uint64_t v = hero_cfi_uleb(c);
    if (v > (uint64_t)INT64_MAX) {
        c->bad = 1;
        return 0;
    }
    return (int64_t)v;
}

/* A signed LEB128 number. */
static int64_t hero_cfi_sleb(HeroCfiCursor *c) {
    uint64_t v = 0;
    for (unsigned shift = 0; shift < 7 * 16 && !c->bad && c->at < c->end; shift += 7) {
        unsigned b = c->file[c->at++];
        if (shift < 64) v |= (uint64_t)(b & 0x7f) << shift;
        if ((b & 0x80) == 0) {
            if (shift + 7 < 64 && (b & 0x40) != 0) v |= ~(uint64_t)0 << (shift + 7);
            return (int64_t)v;
        }
    }
    c->bad = 1;
    return 0;
}

/* The bytes of a pointer in encoding `enc` passed over, read for its size
 * alone: a personality routine's, which no step follows. */
static void hero_cfi_pointer_skip(HeroCfiCursor *c, unsigned enc) {
    switch (enc & 0x0f) {
    case 0x00: hero_cfi_skip(c, sizeof(void *)); break;
    case 0x01: (void)hero_cfi_uleb(c); break;
    case 0x09: (void)hero_cfi_sleb(c); break;
    case 0x02: case 0x0a: hero_cfi_skip(c, 2); break;
    case 0x03: case 0x0b: hero_cfi_skip(c, 4); break;
    case 0x04: case 0x0c: hero_cfi_skip(c, 8); break;
    default: c->bad = 1;
    }
}

/* A pointer in encoding `enc` (`DW_EH_PE_*`): its format in the low four
 * bits, then relative to nothing, to its own place (`pcrel`) or to `datarel`
 * (the index's own address, the one place that encoding is written). An
 * indirect pointer, or one relative to text or to its function, is bad: no
 * linker writes one where this file reads. `DW_EH_PE_omit` is the caller's. */
static uint64_t hero_cfi_pointer(HeroCfiCursor *c, unsigned enc, uint64_t datarel) {
    uint64_t place = c->at + c->vdelta;
    uint64_t v = 0;
    switch (enc & 0x0f) {
    case 0x00: v = hero_cfi_fixed(c, sizeof(void *)); break;
    case 0x01: v = hero_cfi_uleb(c); break;
    case 0x02: v = hero_cfi_fixed(c, 2); break;
    case 0x03: v = hero_cfi_fixed(c, 4); break;
    case 0x04: v = hero_cfi_fixed(c, 8); break;
    case 0x09: v = (uint64_t)hero_cfi_sleb(c); break;
    case 0x0a: v = (uint64_t)(int64_t)(int16_t)hero_cfi_fixed(c, 2); break;
    case 0x0b: v = (uint64_t)(int64_t)(int32_t)hero_cfi_fixed(c, 4); break;
    case 0x0c: v = hero_cfi_fixed(c, 8); break;
    default: c->bad = 1; return 0;
    }
    switch (enc & 0xf0) {
    case 0x00: break;
    case 0x10: v += place; break;
    case 0x30:
        if (datarel == 0) c->bad = 1;
        v += datarel;
        break;
    default: c->bad = 1;
    }
    return c->bad ? 0 : v;
}

/* A common information entry, what every frame description naming it shares. */
typedef struct {
    uint64_t code_align;
    int64_t data_align;
    uint64_t ra_reg;
    unsigned fde_enc;
    int has_z;
    size_t insns, insns_end;
} HeroCfiCie;

/* The entry at the cursor, its length read: version 1, 3 or 4, and an
 * augmentation of `z` followed by `R`, `P`, `L`, `S`, `B` or `G`, the letters
 * GCC and clang write; any other is no answer, since what it adds to the
 * entry is not known. */
static int hero_cfi_cie(HeroCfiCursor c, HeroCfiCie *out) {
    uint64_t length = hero_cfi_fixed(&c, 4);
    int wide = length == 0xffffffffu;
    if (wide) length = hero_cfi_fixed(&c, 8);
    if (c.bad || length == 0 || length > c.end - c.at) return 0;
    c.end = c.at + (size_t)length;
    if (hero_cfi_fixed(&c, wide ? 8 : 4) != 0) return 0;
    unsigned version = (unsigned)hero_cfi_fixed(&c, 1);
    if (version != 1 && version != 3 && version != 4) return 0;
    size_t aug = c.at;
    while (!c.bad && c.at < c.end && c.file[c.at] != 0) c.at++;
    if (c.at >= c.end) return 0;
    size_t aug_end = c.at++;
    if (version == 4 && (hero_cfi_fixed(&c, 1) != sizeof(void *) || hero_cfi_fixed(&c, 1) != 0)) return 0;
    out->code_align = hero_cfi_uleb(&c);
    out->data_align = hero_cfi_sleb(&c);
    out->ra_reg = version == 1 ? hero_cfi_fixed(&c, 1) : hero_cfi_uleb(&c);
    out->fde_enc = 0;
    out->has_z = 0;
    if (aug < aug_end) {
        if (c.file[aug] != 'z') return 0;
        out->has_z = 1;
        uint64_t aug_len = hero_cfi_uleb(&c);
        if (c.bad || aug_len > c.end - c.at) return 0;
        size_t data_end = c.at + (size_t)aug_len;
        for (size_t k = aug + 1; k < aug_end && !c.bad; k++) {
            switch (c.file[k]) {
            case 'R': out->fde_enc = (unsigned)hero_cfi_fixed(&c, 1); break;
            case 'L': (void)hero_cfi_fixed(&c, 1); break;
            case 'P': hero_cfi_pointer_skip(&c, (unsigned)hero_cfi_fixed(&c, 1)); break;
            case 'S': case 'B': case 'G': break;
            default: return 0;
            }
        }
        if (c.bad || c.at > data_end) return 0;
        c.at = data_end;
    }
    if (c.bad || out->code_align == 0) return 0;
    out->insns = c.at;
    out->insns_end = c.end;
    return 1;
}

/* The deepest `DW_CFA_remember_state` kept; deeper is no answer. */
#define HERO_CFI_STATES 8

/* A rule for register `reg`, kept where it is the frame register or the
 * return address; every other register is no step's business. */
static void hero_cfi_rule(HeroCfiRow *row, const HeroCfiCie *cie, uint64_t reg, int how, int64_t off) {
    HeroCfiRule r = {how, off};
    if (reg == HERO_CFI_FP) row->fp = r;
    if (reg == cie->ra_reg) row->ra = r;
}

/* `n` times the factor, or bad where it does not fit. */
static int64_t hero_cfi_scaled(HeroCfiCursor *c, int64_t n, int64_t factor) {
    int64_t v = 0;
    if (__builtin_mul_overflow(n, factor, &v)) c->bad = 1;
    return v;
}

/* A location's advance, `n` code units, or bad where it does not fit. */
static uint64_t hero_cfi_units(HeroCfiCursor *c, uint64_t n, uint64_t unit) {
    uint64_t v = 0;
    if (__builtin_mul_overflow(n, unit, &v)) c->bad = 1;
    return v;
}

/* Runs the instructions `[c.at, c.end)` from location `loc` over `row`, up to
 * the last row whose location is at or below `target`; `initial` is the row the
 * entry's own instructions made, which `DW_CFA_restore` goes back to. 0 where
 * an instruction is unknown or malformed. */
static int hero_cfi_run(HeroCfiCursor c, const HeroCfiCie *cie, unsigned fde_enc, uint64_t loc, uint64_t target,
                        HeroCfiRow *row, const HeroCfiRow *initial) {
    HeroCfiRow kept[HERO_CFI_STATES];
    int depth = 0;
    while (!c.bad && c.at < c.end) {
        unsigned op = (unsigned)hero_cfi_fixed(&c, 1);
        uint64_t delta = 0, reg = 0;
        int advance = 0;
        switch (op >> 6) {
        case 1: delta = hero_cfi_units(&c, op & 0x3f, cie->code_align); advance = 1; break;
        case 2:
            hero_cfi_rule(row, cie, op & 0x3f, HERO_CFI_AT, hero_cfi_scaled(&c, hero_cfi_uoff(&c), cie->data_align));
            break;
        case 3:
            reg = op & 0x3f;
            if (reg == HERO_CFI_FP) row->fp = initial->fp;
            if (reg == cie->ra_reg) row->ra = initial->ra;
            break;
        default:
            switch (op) {
            case 0x00: break;
            case 0x01: {
                uint64_t to = hero_cfi_pointer(&c, fde_enc, 0);
                if (c.bad || to < loc) return 0;
                if (to > target) return 1;
                loc = to;
                break;
            }
            case 0x02: delta = hero_cfi_units(&c, hero_cfi_fixed(&c, 1), cie->code_align); advance = 1; break;
            case 0x03: delta = hero_cfi_units(&c, hero_cfi_fixed(&c, 2), cie->code_align); advance = 1; break;
            case 0x04: delta = hero_cfi_units(&c, hero_cfi_fixed(&c, 4), cie->code_align); advance = 1; break;
            case 0x05:
                reg = hero_cfi_uleb(&c);
                hero_cfi_rule(row, cie, reg, HERO_CFI_AT, hero_cfi_scaled(&c, hero_cfi_uoff(&c), cie->data_align));
                break;
            case 0x06:
                reg = hero_cfi_uleb(&c);
                if (reg == HERO_CFI_FP) row->fp = initial->fp;
                if (reg == cie->ra_reg) row->ra = initial->ra;
                break;
            case 0x07: hero_cfi_rule(row, cie, hero_cfi_uleb(&c), HERO_CFI_NONE, 0); break;
            case 0x08: hero_cfi_rule(row, cie, hero_cfi_uleb(&c), HERO_CFI_SAME, 0); break;
            case 0x09: {
                reg = hero_cfi_uleb(&c);
                uint64_t other = hero_cfi_uleb(&c);
                hero_cfi_rule(row, cie, reg, other == reg ? HERO_CFI_SAME : HERO_CFI_OTHER, 0);
                break;
            }
            case 0x0a:
                if (depth == HERO_CFI_STATES) return 0;
                kept[depth++] = *row;
                break;
            case 0x0b:
                if (depth == 0) return 0;
                *row = kept[--depth];
                break;
            case 0x0c:
                row->cfa_reg = (unsigned)hero_cfi_uleb(&c);
                row->cfa_off = hero_cfi_uoff(&c);
                row->cfa_known = 1;
                break;
            case 0x0d: row->cfa_reg = (unsigned)hero_cfi_uleb(&c); break;
            case 0x0e: row->cfa_off = hero_cfi_uoff(&c); break;
            case 0x0f:
                hero_cfi_skip(&c, hero_cfi_uleb(&c));
                row->cfa_known = 0;
                break;
            case 0x10:
            case 0x16:
                reg = hero_cfi_uleb(&c);
                hero_cfi_skip(&c, hero_cfi_uleb(&c));
                hero_cfi_rule(row, cie, reg, HERO_CFI_OTHER, 0);
                break;
            case 0x11:
                reg = hero_cfi_uleb(&c);
                hero_cfi_rule(row, cie, reg, HERO_CFI_AT, hero_cfi_scaled(&c, hero_cfi_sleb(&c), cie->data_align));
                break;
            case 0x12:
                row->cfa_reg = (unsigned)hero_cfi_uleb(&c);
                row->cfa_off = hero_cfi_scaled(&c, hero_cfi_sleb(&c), cie->data_align);
                row->cfa_known = 1;
                break;
            case 0x13: row->cfa_off = hero_cfi_scaled(&c, hero_cfi_sleb(&c), cie->data_align); break;
            case 0x14:
                reg = hero_cfi_uleb(&c);
                hero_cfi_rule(row, cie, reg, HERO_CFI_IS, hero_cfi_scaled(&c, hero_cfi_uoff(&c), cie->data_align));
                break;
            case 0x15:
                reg = hero_cfi_uleb(&c);
                hero_cfi_rule(row, cie, reg, HERO_CFI_IS, hero_cfi_scaled(&c, hero_cfi_sleb(&c), cie->data_align));
                break;
#if defined(__aarch64__)
            case 0x2d: row->ra_signed = !row->ra_signed; break;
#endif
            case 0x2e: (void)hero_cfi_uleb(&c); break;
            case 0x2f:
                reg = hero_cfi_uleb(&c);
                hero_cfi_rule(row, cie, reg, HERO_CFI_AT, hero_cfi_scaled(&c, -hero_cfi_uoff(&c), cie->data_align));
                break;
            default: return 0;
            }
        }
        if (advance) {
            if (c.bad) return 0;
            if (delta > target - loc) return 1;
            loc += delta;
        }
    }
    return !c.bad;
}

/* THE SHARED OBJECTS FOUND AS THE PROGRAM BEGAN (defect 3323): at most
 * `HERO_CFI_OBJECTS`, a process's usual few dozen with room; one past them is
 * left unread, as an object loaded later is. Written once, before the program's
 * first line, and published by the count's release store, which a handler's
 * acquire load reads before any entry. */
#define HERO_CFI_OBJECTS 64

typedef struct {
    const char *name;
    uintptr_t bias;
    const ElfW(Phdr) *segments;
    size_t segment_count;
} HeroCfiObject;

static HeroCfiObject hero_cfi_objects[HERO_CFI_OBJECTS];
static _Atomic size_t hero_cfi_object_count = 0;

/* `dl_iterate_phdr`'s visit of one object: kept where the loader names it, its
 * base is not zero (a base of zero would make `file` a null pointer), and its
 * headers hold an index; the executable, which the loader names with the empty
 * string, is read from its file. Nothing is asked of the loader here, whose
 * lock the iteration holds. */
static int hero_cfi_object_seen(struct dl_phdr_info *info, size_t size, void *data) {
    (void)size;
    size_t *n = (size_t *)data;
    if (*n >= HERO_CFI_OBJECTS) return 1;
    if (info->dlpi_name == NULL || info->dlpi_name[0] == '\0' || info->dlpi_addr == 0) return 0;
    for (ElfW(Half) i = 0; i < info->dlpi_phnum; i++) {
        if (info->dlpi_phdr[i].p_type != PT_GNU_EH_FRAME) continue;
        hero_cfi_objects[*n] =
            (HeroCfiObject){info->dlpi_name, (uintptr_t)info->dlpi_addr, info->dlpi_phdr, (size_t)info->dlpi_phnum};
        (*n)++;
        return 0;
    }
    return 0;
}

/* ONCE, AS THE PROGRAM BEGINS, never in a handler: the objects the loader has
 * mapped, each kept mapped by a reference `dlopen` hands back for the object
 * already loaded (`RTLD_NOLOAD`) and that this runtime never gives back, so no
 * `dlclose` of the program's unmaps a table a handler may read; an object whose
 * reference names another base than the one found is given back and left
 * unread. The references are taken after the iteration, whose lock `dlopen`
 * must not be asked under; between the two, at the program's start, only a
 * thread a C constructor began could unload an object, whose name would then be
 * read by `dlopen` after it was freed, a shape no program of this project has
 * and that this runtime does not guard. */
__attribute__((unused)) static void hero_cfi_objects_take(void) {
    size_t found = 0;
    dl_iterate_phdr(hero_cfi_object_seen, &found);
    size_t kept = 0;
    for (size_t k = 0; k < found; k++) {
        void *held = dlopen(hero_cfi_objects[k].name, RTLD_NOLOAD | RTLD_LAZY);
        if (held == NULL) continue;
        struct link_map *map = NULL;
        if (dlinfo(held, RTLD_DI_LINKMAP, &map) != 0 || map == NULL || (uintptr_t)map->l_addr != hero_cfi_objects[k].bias) {
            dlclose(held);
            continue;
        }
        hero_cfi_objects[kept++] = hero_cfi_objects[k];
    }
    atomic_store_explicit(&hero_cfi_object_count, kept, memory_order_release);
}

/* Whether `at`, an address the image's headers give, lies in one of its
 * loadable segments that hold code. */
static int hero_cfi_holds(const ElfW(Phdr) *segments, size_t count, uint64_t at) {
    for (size_t i = 0; i < count; i++) {
        const ElfW(Phdr) *p = &segments[i];
        if (p->p_type == PT_LOAD && (p->p_flags & PF_X) != 0 && at >= p->p_vaddr && at - p->p_vaddr < p->p_memsz) return 1;
    }
    return 0;
}

static int hero_cfi_row_in(const HeroCfiImage *t, uint64_t target, HeroCfiRow *row);

/* THE ROW AT `pc`, an address of this process, into `*row`: 1 where the table
 * of the image holding it, the executable or a shared object found as the
 * program began, holds one. `caller` says `pc` is a return address, whose call
 * is the instruction before it and may be its function's last, so the row is
 * the one at `pc - 1`; else `pc` is where a fault stopped the frame. */
static int hero_own_cfi_row(uintptr_t pc, int caller, HeroCfiRow *row) {
    if (pc < (caller ? 1u : 0u)) return 0;
    uintptr_t at = pc - (caller ? 1u : 0u);
    const HeroOwnSymbols *own = hero_own_table();
    if (own != NULL && own->file != NULL && at >= own->bias &&
        hero_cfi_holds(own->segments, own->segment_count, at - own->bias)) {
        HeroCfiImage exe = {own->file, own->file_size, own->segments, own->segment_count, own->bias, 0};
        return hero_cfi_row_in(&exe, (uint64_t)(at - own->bias), row);
    }
    size_t count = atomic_load_explicit(&hero_cfi_object_count, memory_order_acquire);
    for (size_t k = 0; k < count; k++) {
        const HeroCfiObject *o = &hero_cfi_objects[k];
        if (at < o->bias || !hero_cfi_holds(o->segments, o->segment_count, at - o->bias)) continue;
        HeroCfiImage object = {(const unsigned char *)o->bias, 0, o->segments, o->segment_count, o->bias, 1};
        return hero_cfi_row_in(&object, (uint64_t)(at - o->bias), row);
    }
    return 0;
}

/* THE ROW AT `pc` ASKED BY A JUMP'S HOOK (defect 3453): as above, and of an
 * object loaded since the program began too, whose table is read only while
 * C's frames of that object stand on the stack the hook climbs, so it is
 * mapped. glibc from 2.35 answers which object holds an address with no lock
 * and inside a handler as well (`_dl_find_object`, which GCC's unwinder asks).
 * Every other C library is asked by `dl_iterate_phdr`, which waits on the
 * loader's lock, so only where no handler this runtime knows of stands
 * (`in_handler`): a handler may have interrupted the thread that holds it. */
#if defined(__GLIBC__) && defined(__GLIBC_PREREQ)
#if __GLIBC_PREREQ(2, 35)
#define HERO_CFI_FINDS 1
#endif
#endif
#if !defined(HERO_CFI_FINDS)
typedef struct {
    uintptr_t at;
    HeroCfiObject found;
} HeroCfiAsked;

static int hero_cfi_object_holding(struct dl_phdr_info *info, size_t size, void *data) {
    (void)size;
    HeroCfiAsked *asked = (HeroCfiAsked *)data;
    uintptr_t bias = (uintptr_t)info->dlpi_addr;
    if (bias == 0 || asked->at < bias || !hero_cfi_holds(info->dlpi_phdr, info->dlpi_phnum, asked->at - bias)) return 0;
    asked->found = (HeroCfiObject){info->dlpi_name, bias, info->dlpi_phdr, (size_t)info->dlpi_phnum};
    return 1;
}
#endif

__attribute__((unused)) static int hero_cfi_row_now(uintptr_t pc, int caller, bool in_handler, HeroCfiRow *row) {
    if (hero_own_cfi_row(pc, caller, row)) return 1;
    uintptr_t at = pc - (caller ? 1u : 0u);
    HeroCfiObject o = {NULL, 0, NULL, 0};
#if defined(HERO_CFI_FINDS)
    (void)in_handler;
    struct dl_find_object found = {0}; /* zeroed for MemorySanitizer, which does not see the library write it */
    if (_dl_find_object((void *)at, &found) != 0 || found.dlfo_link_map == NULL) return 0;
    /* Its program headers, where its file's header, mapped first, says. */
    uintptr_t from = (uintptr_t)found.dlfo_map_start, to = (uintptr_t)found.dlfo_map_end;
    if (to <= from || to - from < sizeof(ElfW(Ehdr))) return 0;
    const ElfW(Ehdr) *head = (const ElfW(Ehdr) *)from;
    if (memcmp(head->e_ident, ELFMAG, SELFMAG) != 0 || head->e_phentsize != sizeof(ElfW(Phdr)) ||
        head->e_phoff > to - from || (to - from - head->e_phoff) / sizeof(ElfW(Phdr)) < head->e_phnum) {
        return 0;
    }
    o.bias = (uintptr_t)found.dlfo_link_map->l_addr;
    o.segments = (const ElfW(Phdr) *)(from + head->e_phoff);
    o.segment_count = head->e_phnum;
#else
    if (in_handler) return 0;
    HeroCfiAsked asked = {at, {NULL, 0, NULL, 0}};
    if (dl_iterate_phdr(hero_cfi_object_holding, &asked) == 0) return 0;
    o = asked.found;
#endif
    if (o.bias == 0 || at < o.bias || !hero_cfi_holds(o.segments, o.segment_count, at - o.bias)) return 0;
    HeroCfiImage object = {(const unsigned char *)o.bias, 0, o.segments, o.segment_count, o.bias, 1};
    return hero_cfi_row_in(&object, (uint64_t)(at - o.bias), row);
}

/* The row at `target`, an address the image's headers give, from its table. */
static int hero_cfi_row_in(const HeroCfiImage *t, uint64_t target, HeroCfiRow *row) {
    /* The index: version 1, its table sorted by the first address of each
     * function it covers, each entry two 4-byte offsets from the index. */
    const ElfW(Phdr) *hdr = NULL;
    for (size_t i = 0; i < t->segment_count && hdr == NULL; i++) {
        if (t->segments[i].p_type == PT_GNU_EH_FRAME) hdr = &t->segments[i];
    }
    if (hdr == NULL) return 0;
    uint64_t hdr_at = hdr->p_vaddr;
    HeroCfiCursor c = hero_cfi_at(t, hdr_at);
    if (c.bad || hdr->p_filesz > c.end - c.at) return 0;
    c.end = c.at + (size_t)hdr->p_filesz;
    if (hero_cfi_fixed(&c, 1) != 1) return 0;
    unsigned frame_enc = (unsigned)hero_cfi_fixed(&c, 1);
    unsigned count_enc = (unsigned)hero_cfi_fixed(&c, 1);
    unsigned table_enc = (unsigned)hero_cfi_fixed(&c, 1);
    if (c.bad || frame_enc == 0xff || count_enc == 0xff || table_enc != 0x3b) return 0;
    (void)hero_cfi_pointer(&c, frame_enc, hdr_at);
    uint64_t count = hero_cfi_pointer(&c, count_enc, hdr_at);
    if (c.bad || count == 0 || count > (c.end - c.at) / 8) return 0;
    size_t table = c.at;
    uint64_t lo = 0, hi = count;
    while (hi - lo > 1) {
        uint64_t mid = lo + (hi - lo) / 2;
        c.at = table + (size_t)mid * 8;
        uint64_t start = hdr_at + (uint64_t)(int64_t)(int32_t)hero_cfi_fixed(&c, 4);
        if (start <= target) lo = mid; else hi = mid;
    }
    c.at = table + (size_t)lo * 8;
    uint64_t first = hdr_at + (uint64_t)(int64_t)(int32_t)hero_cfi_fixed(&c, 4);
    uint64_t fde_at = hdr_at + (uint64_t)(int64_t)(int32_t)hero_cfi_fixed(&c, 4);
    if (c.bad || first > target) return 0;

    /* The frame description: its entry's place, then the function it covers,
     * which must hold `target`. */
    HeroCfiCursor f = hero_cfi_at(t, fde_at);
    uint64_t length = hero_cfi_fixed(&f, 4);
    int wide = length == 0xffffffffu;
    if (wide) length = hero_cfi_fixed(&f, 8);
    if (f.bad || length == 0 || length > f.end - f.at) return 0;
    f.end = f.at + (size_t)length;
    size_t id_at = f.at;
    uint64_t back = hero_cfi_fixed(&f, wide ? 8 : 4);
    if (f.bad || back == 0 || back > id_at - f.start) return 0;
    HeroCfiCursor e = hero_cfi_at(t, fde_at);
    e.at = id_at - (size_t)back;
    HeroCfiCie cie;
    if (!hero_cfi_cie(e, &cie)) return 0;
    uint64_t begin = hero_cfi_pointer(&f, cie.fde_enc, 0);
    uint64_t range = hero_cfi_pointer(&f, cie.fde_enc & 0x0f, 0);
    if (f.bad || target < begin || target - begin >= range) return 0;
    if (cie.has_z) hero_cfi_skip(&f, hero_cfi_uleb(&f));
    if (f.bad) return 0;

    /* The entry's instructions make the first row, kept for `DW_CFA_restore`;
     * the description's then run up to `target`. */
    HeroCfiRow start = {0, 0, 0, {HERO_CFI_SAME, 0}, {HERO_CFI_SAME, 0}, 0};
    HeroCfiCursor ci = e;
    ci.at = cie.insns;
    ci.end = cie.insns_end;
    if (!hero_cfi_run(ci, &cie, cie.fde_enc, begin, UINT64_MAX, &start, &start)) return 0;
    *row = start;
    if (!hero_cfi_run(f, &cie, cie.fde_enc, begin, target, row, &start)) return 0;
    return row->cfa_known && (row->cfa_reg == HERO_CFI_SP || row->cfa_reg == HERO_CFI_FP);
}

#endif
