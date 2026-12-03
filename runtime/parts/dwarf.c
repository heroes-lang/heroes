/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/dwarf.c — an ELF build's own DWARF: which functions, each inlined
 * into the next, hold an address, and the line each of them stands at
 * (defect 2857; panel 253's R5).
 *
 * WHY THE COMPILER READS IT ITSELF. `heroes run` turns the addresses an
 * aborted program told into the calls the build's line tables hold there
 * (`compiler/cli/abort_symbolized.hero`). On Linux it asked `llvm-symbolizer`
 * alone, which Debian's `clang` recommends and does not depend on, so a
 * machine with clang and no symbolizer told a call inlined into a frame by
 * nothing (the defect: `middle` missing beneath `pick` at `-O2`); binutils'
 * `addr2line`, which every such machine has, reads DWARF 5's range lists
 * wrongly and is never asked (defect 2843). The tables are the build's own
 * and their format is a published standard, DWARF 2 to 5, so the parent
 * reads them as the Windows leg reads its PDB (`parts/pdb.c`).
 *
 * WHAT IT READS. An ELF file's bytes, handed over whole (`parts/dwarf_door.c`
 * reads them): its section headers, then `.debug_info` and `.debug_abbrev`,
 * `.debug_line`, the strings of `.debug_str`, `.debug_line_str` and
 * `.debug_str_offsets`, the addresses of `.debug_addr`, and the ranges of
 * `.debug_rnglists` (DWARF 5) and `.debug_ranges` (2 to 4). It allocates
 * through `hero_alloc` alone and asks no system, so it compiles on every
 * platform; only an ELF image ever reaches it.
 *
 * WHERE IT DOES NOT ANSWER. A file that is not an executable or a shared ELF
 * image (an object file's tables wait for relocations nobody applied), a
 * debug section compressed or written apart, a unit of a kind it does not
 * read (a type unit, a split one), a form it does not know, a line program
 * for a machine whose instructions hold several operations: no answer, `??`,
 * and the compiler asks the next reader. Every offset and every count read
 * from the file is checked against the section it points into before
 * anything is read there, so a file that is not what it claims gives no
 * answer rather than a wild read.
 *
 * WHAT IT ANSWERS for an address: the deepest subprogram or inlined
 * subroutine whose ranges hold it, then each inlined subroutine around that
 * one, up to and with the subprogram, innermost first; a lexical block
 * between them is no level. The innermost level's line is the line table's
 * row the address falls in: of the sequences that end above it, the one that
 * ends lowest, where that one starts at or below it, and in it the last row
 * at or below it; each outer level's is the call site the level inside it
 * records
 * (`DW_AT_call_file`, `_line`, `_column`). A level is named by its linkage
 * name where it has one, else by its name, either followed through its
 * abstract origin and its specification. A file is named as
 * `llvm-symbolizer --relativenames` names it: as the table writes it where
 * that is absolute, else after the folder its entry names, a DWARF 5 entry's
 * folder 0 being the compile's own and written as nothing. Where no entry
 * holds an address, one level: the row of the unit whose own ranges hold it.
 * And the outermost level is named by the symbol table's symbol whose bytes
 * hold the address, where one does, as `llvm-symbolizer` names it.
 *
 * READ ONCE FOR EVERY ADDRESS. Each unit's entries are walked once, and its
 * line program run once, for all the addresses asked together
 * (`parts/dwarf_door.c`), so a unit as large as a whole program's, the one
 * `heroes test` compiles, is read once for an abort and not once a call.
 *
 * HELD TO `llvm-symbolizer`, measured 2026-12-03 (defect 2857): its answer
 * and this file's at each instruction's address and the byte before it, about
 * 20,000 a build, the same at every one in a Linux arm64 image (clang and
 * LLVM 19.1.7) over eight builds: `-O0`, `-O2`, a thread, a callback from C,
 * a recursion, a module of a folder, a C program at `-g`, and the compiler's
 * own stage 2, 952 units. On Linux x86-64 (clang and LLVM 22.1.8), with an
 * address read at a time before the reading was made one pass, the same at
 * three builds, `--sanitize` among them, and at four more wherever an entry
 * holds the address, read before the symbol table joined. */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* The numbers of the standard this file reads (DWARF 5, section 7). */
enum {
    HERO_DWARF_TAG_LEXICAL_BLOCK = 0x0b,
    HERO_DWARF_TAG_COMPILE_UNIT = 0x11,
    HERO_DWARF_TAG_INLINED_SUBROUTINE = 0x1d,
    HERO_DWARF_TAG_SUBPROGRAM = 0x2e,
    HERO_DWARF_TAG_PARTIAL_UNIT = 0x3c,

    HERO_DWARF_AT_NAME = 0x03,
    HERO_DWARF_AT_STMT_LIST = 0x10,
    HERO_DWARF_AT_LOW_PC = 0x11,
    HERO_DWARF_AT_HIGH_PC = 0x12,
    HERO_DWARF_AT_ABSTRACT_ORIGIN = 0x31,
    HERO_DWARF_AT_SPECIFICATION = 0x47,
    HERO_DWARF_AT_RANGES = 0x55,
    HERO_DWARF_AT_CALL_COLUMN = 0x57,
    HERO_DWARF_AT_CALL_FILE = 0x58,
    HERO_DWARF_AT_CALL_LINE = 0x59,
    HERO_DWARF_AT_LINKAGE_NAME = 0x6e,
    HERO_DWARF_AT_STR_OFFSETS_BASE = 0x72,
    HERO_DWARF_AT_ADDR_BASE = 0x73,
    HERO_DWARF_AT_RNGLISTS_BASE = 0x74,
    HERO_DWARF_AT_MIPS_LINKAGE_NAME = 0x2007,

    HERO_DWARF_FORM_ADDR = 0x01,
    HERO_DWARF_FORM_BLOCK2 = 0x03,
    HERO_DWARF_FORM_BLOCK4 = 0x04,
    HERO_DWARF_FORM_DATA2 = 0x05,
    HERO_DWARF_FORM_DATA4 = 0x06,
    HERO_DWARF_FORM_DATA8 = 0x07,
    HERO_DWARF_FORM_STRING = 0x08,
    HERO_DWARF_FORM_BLOCK = 0x09,
    HERO_DWARF_FORM_BLOCK1 = 0x0a,
    HERO_DWARF_FORM_DATA1 = 0x0b,
    HERO_DWARF_FORM_FLAG = 0x0c,
    HERO_DWARF_FORM_SDATA = 0x0d,
    HERO_DWARF_FORM_STRP = 0x0e,
    HERO_DWARF_FORM_UDATA = 0x0f,
    HERO_DWARF_FORM_REF_ADDR = 0x10,
    HERO_DWARF_FORM_REF1 = 0x11,
    HERO_DWARF_FORM_REF2 = 0x12,
    HERO_DWARF_FORM_REF4 = 0x13,
    HERO_DWARF_FORM_REF8 = 0x14,
    HERO_DWARF_FORM_REF_UDATA = 0x15,
    HERO_DWARF_FORM_INDIRECT = 0x16,
    HERO_DWARF_FORM_SEC_OFFSET = 0x17,
    HERO_DWARF_FORM_EXPRLOC = 0x18,
    HERO_DWARF_FORM_FLAG_PRESENT = 0x19,
    HERO_DWARF_FORM_STRX = 0x1a,
    HERO_DWARF_FORM_ADDRX = 0x1b,
    HERO_DWARF_FORM_REF_SUP4 = 0x1c,
    HERO_DWARF_FORM_STRP_SUP = 0x1d,
    HERO_DWARF_FORM_DATA16 = 0x1e,
    HERO_DWARF_FORM_LINE_STRP = 0x1f,
    HERO_DWARF_FORM_REF_SIG8 = 0x20,
    HERO_DWARF_FORM_IMPLICIT_CONST = 0x21,
    HERO_DWARF_FORM_LOCLISTX = 0x22,
    HERO_DWARF_FORM_RNGLISTX = 0x23,
    HERO_DWARF_FORM_REF_SUP8 = 0x24,
    HERO_DWARF_FORM_STRX1 = 0x25,
    HERO_DWARF_FORM_STRX2 = 0x26,
    HERO_DWARF_FORM_STRX3 = 0x27,
    HERO_DWARF_FORM_STRX4 = 0x28,
    HERO_DWARF_FORM_ADDRX1 = 0x29,
    HERO_DWARF_FORM_ADDRX2 = 0x2a,
    HERO_DWARF_FORM_ADDRX3 = 0x2b,
    HERO_DWARF_FORM_ADDRX4 = 0x2c,
    HERO_DWARF_FORM_GNU_ADDR_INDEX = 0x1f01,
    HERO_DWARF_FORM_GNU_STR_INDEX = 0x1f02,
    HERO_DWARF_FORM_GNU_REF_ALT = 0x1f20,
    HERO_DWARF_FORM_GNU_STRP_ALT = 0x1f21,

    HERO_DWARF_LNCT_PATH = 1,
    HERO_DWARF_LNCT_DIRECTORY_INDEX = 2,
};

/* How deep entries nest, and so how many levels one address may have. */
#define HERO_DWARF_DEPTH 256

/* A section's bytes inside the file, or none. */
typedef struct {
    const unsigned char *bytes;
    size_t size;
} HeroDwarfSection;

/* The sections an image's tables live in, its byte order, and where its
 * section headers stand, which a symbol's section is asked of. */
typedef struct {
    int big, wide;
    HeroDwarfSection info, abbrev, line, str, line_str, str_offsets, addr, rnglists, ranges;
    HeroDwarfSection file, symbols, symbol_names;
    uint64_t shoff, shentsize, shnum;
} HeroDwarfImage;

/* A reading position between `at` and `end`: a read past `end` sets `bad`,
 * reads 0 and moves nothing, so a caller checks `bad` once after a run of
 * reads. */
typedef struct {
    const unsigned char *at, *end;
    int big, bad;
} HeroDwarfCursor;

/* What a unit's numbers are written in. */
typedef struct {
    unsigned version, offset_size, address_size;
} HeroDwarfSizes;

static HeroDwarfCursor hero_dwarf_cursor(int big, const HeroDwarfSection *s, uint64_t from, uint64_t to) {
    HeroDwarfCursor c;
    c.big = big;
    c.bad = 1;
    c.at = c.end = s->bytes;
    if (s->bytes == NULL || from > to || to > s->size) return c;
    c.at = s->bytes + (size_t)from;
    c.end = s->bytes + (size_t)to;
    c.bad = 0;
    return c;
}

static size_t hero_dwarf_left(const HeroDwarfCursor *c) { return c->bad ? 0 : (size_t)(c->end - c->at); }

/* An unsigned number of `n` bytes, at most eight, in the image's order. */
static uint64_t hero_dwarf_fixed(HeroDwarfCursor *c, size_t n) {
    if (c->bad || n > 8 || hero_dwarf_left(c) < n) {
        c->bad = 1;
        return 0;
    }
    uint64_t v = 0;
    for (size_t i = 0; i < n; i++) v = v << 8 | c->at[c->big ? i : n - 1 - i];
    c->at += n;
    return v;
}

static void hero_dwarf_skip(HeroDwarfCursor *c, uint64_t n) {
    if (c->bad || hero_dwarf_left(c) < n) {
        c->bad = 1;
        return;
    }
    c->at += (size_t)n;
}

/* An unsigned LEB128 number; one past 64 bits, or longer than sixteen bytes
 * of padding allow, is bad. */
static uint64_t hero_dwarf_uleb(HeroDwarfCursor *c) {
    uint64_t v = 0;
    for (unsigned shift = 0; shift < 7 * 16; shift += 7) {
        if (c->bad || c->at >= c->end) break;
        unsigned b = *c->at++;
        uint64_t part = b & 0x7f;
        if (shift >= 64 ? part != 0 : shift > 57 && part >> (64 - shift) != 0) break;
        if (shift < 64) v |= part << shift;
        if ((b & 0x80) == 0) return v;
    }
    c->bad = 1;
    return 0;
}

/* A signed LEB128 number. */
static int64_t hero_dwarf_sleb(HeroDwarfCursor *c) {
    uint64_t v = 0;
    for (unsigned shift = 0; shift < 7 * 16; shift += 7) {
        if (c->bad || c->at >= c->end) break;
        unsigned b = *c->at++;
        if (shift < 64) v |= (uint64_t)(b & 0x7f) << shift;
        if ((b & 0x80) == 0) {
            if (shift + 7 < 64 && (b & 0x40) != 0) v |= ~(uint64_t)0 << (shift + 7);
            return (int64_t)v;
        }
    }
    c->bad = 1;
    return 0;
}

/* A string ended by a NUL inside the cursor's bytes. */
static const char *hero_dwarf_cstr(HeroDwarfCursor *c) {
    if (c->bad) return NULL;
    const unsigned char *nul = memchr(c->at, 0, hero_dwarf_left(c));
    if (nul == NULL) {
        c->bad = 1;
        return NULL;
    }
    const char *s = (const char *)c->at;
    c->at = nul + 1;
    return s;
}

/* The string at `offset` of a section, ended by a NUL inside it, or NULL. */
static const char *hero_dwarf_string_at(const HeroDwarfSection *s, uint64_t offset) {
    if (s->bytes == NULL || offset >= s->size) return NULL;
    const unsigned char *at = s->bytes + (size_t)offset;
    return memchr(at, 0, s->size - (size_t)offset) == NULL ? NULL : (const char *)at;
}

/* ---- The ELF file: which of its sections are the tables ---------------- */

typedef struct {
    uint64_t name, type, flags, offset, size, link;
} HeroDwarfHeader;

static int hero_dwarf_header(int big, const HeroDwarfSection *file, uint64_t at, int wide, HeroDwarfHeader *h) {
    size_t word = wide ? 8 : 4;
    HeroDwarfCursor c = hero_dwarf_cursor(big, file, at, file->size);
    h->name = hero_dwarf_fixed(&c, 4);
    h->type = hero_dwarf_fixed(&c, 4);
    h->flags = hero_dwarf_fixed(&c, word);
    hero_dwarf_skip(&c, word); /* the section's address */
    h->offset = hero_dwarf_fixed(&c, word);
    h->size = hero_dwarf_fixed(&c, word);
    h->link = hero_dwarf_fixed(&c, 4);
    return !c.bad;
}

/* The slot a debug section's name fills, or NULL for one not read here. */
static HeroDwarfSection *hero_dwarf_slot_named(HeroDwarfImage *img, const char *name) {
    static const char *const names[] = {".debug_info", ".debug_abbrev", ".debug_line", ".debug_str", ".debug_line_str",
                                        ".debug_str_offsets", ".debug_addr", ".debug_rnglists", ".debug_ranges"};
    HeroDwarfSection *slots[] = {&img->info, &img->abbrev, &img->line, &img->str, &img->line_str, &img->str_offsets,
                                 &img->addr, &img->rnglists, &img->ranges};
    for (size_t i = 0; i < sizeof names / sizeof names[0]; i++) {
        if (strcmp(name, names[i]) == 0) return slots[i];
    }
    return NULL;
}

/* An executable or shared ELF image whose tables this file reads: 1, its
 * sections in `img`; 0 for any other file. */
static int hero_dwarf_open(HeroDwarfImage *img, const unsigned char *b, size_t n) {
    memset(img, 0, sizeof *img);
    if (n < 16 || memcmp(b, "\177ELF", 4) != 0 || (b[4] != 1 && b[4] != 2) || (b[5] != 1 && b[5] != 2) || b[6] != 1) return 0;
    int wide = b[4] == 2;
    img->big = b[5] == 2;
    HeroDwarfSection file = {b, n};
    HeroDwarfCursor h = hero_dwarf_cursor(img->big, &file, 16, n);
    size_t word = wide ? 8 : 4;
    uint64_t type = hero_dwarf_fixed(&h, 2);
    hero_dwarf_skip(&h, 2 + 4 + 2 * word); /* the machine, the version, the entry, the program headers */
    uint64_t shoff = hero_dwarf_fixed(&h, word);
    hero_dwarf_skip(&h, 4 + 2 + 2 + 2); /* the flags, the sizes of this header and of a program header, their count */
    uint64_t shentsize = hero_dwarf_fixed(&h, 2);
    uint64_t shnum = hero_dwarf_fixed(&h, 2);
    uint64_t shstrndx = hero_dwarf_fixed(&h, 2);
    if (h.bad || (type != 2 && type != 3) || shoff == 0 || shoff >= n || shentsize < (wide ? 64u : 40u)) return 0;
    /* Section 0 holds the count and the names' index where their fields
     * cannot (ELF's `SHN_XINDEX`). */
    HeroDwarfHeader zero;
    if (!hero_dwarf_header(img->big, &file, shoff, wide, &zero)) return 0;
    if (shnum == 0) shnum = zero.size;
    if (shstrndx == 0xffff) shstrndx = zero.link;
    if (shnum == 0 || shnum > (n - shoff) / shentsize || shstrndx >= shnum) return 0;
    HeroDwarfHeader names;
    if (!hero_dwarf_header(img->big, &file, shoff + shstrndx * shentsize, wide, &names) || names.type == 8 ||
        names.offset > n || names.size > n - names.offset)
        return 0;
    HeroDwarfSection strings = {b + (size_t)names.offset, (size_t)names.size};
    img->wide = wide;
    img->file = file;
    img->shoff = shoff;
    img->shentsize = shentsize;
    img->shnum = shnum;
    /* The symbol table, `.dynsym` where no `.symtab` stands: its section's
     * index, and the index of its names' section. */
    uint64_t symtab = 0, dynsym = 0;
    for (uint64_t i = 1; i < shnum; i++) {
        HeroDwarfHeader s;
        if (!hero_dwarf_header(img->big, &file, shoff + i * shentsize, wide, &s)) return 0;
        if (s.type == 2 && symtab == 0) symtab = i;
        if (s.type == 11 && dynsym == 0) dynsym = i;
        const char *name = hero_dwarf_string_at(&strings, s.name);
        if (name == NULL) continue;
        /* GNU's older compression renames the section; none of it is read. */
        if (strncmp(name, ".zdebug_", 8) == 0) return 0;
        HeroDwarfSection *slot = hero_dwarf_slot_named(img, name);
        if (slot == NULL) continue;
        /* `SHT_NOBITS` (the tables moved to another file), `SHF_COMPRESSED`. */
        if (s.type == 8 || (s.flags & 0x800) != 0 || s.offset > n || s.size > n - s.offset) return 0;
        slot->bytes = b + (size_t)s.offset;
        slot->size = (size_t)s.size;
    }
    /* A symbol table that cannot be read is no reason to refuse the image:
     * its levels are then named from the tables alone. */
    HeroDwarfHeader table, table_names;
    uint64_t chosen = symtab != 0 ? symtab : dynsym;
    if (chosen != 0 && hero_dwarf_header(img->big, &file, shoff + chosen * shentsize, wide, &table) && table.link > 0 &&
        table.link < shnum && hero_dwarf_header(img->big, &file, shoff + table.link * shentsize, wide, &table_names) &&
        table.offset <= n && table.size <= n - table.offset && table_names.type != 8 && table_names.offset <= n &&
        table_names.size <= n - table_names.offset) {
        img->symbols.bytes = b + (size_t)table.offset;
        img->symbols.size = (size_t)table.size;
        img->symbol_names.bytes = b + (size_t)table_names.offset;
        img->symbol_names.size = (size_t)table_names.size;
    }
    return img->info.bytes != NULL && img->abbrev.bytes != NULL && img->line.bytes != NULL;
}

/* ---- The symbol table --------------------------------------------------- */

/* A symbol an address may be named by: where it starts, how many bytes it
 * covers (0 for a size it does not give), its name, its place in the table
 * and whether it is local to its file. */
typedef struct {
    uint64_t value, size;
    const char *name;
    size_t index;
    int local;
} HeroDwarfSymbol;

typedef struct {
    HeroDwarfSymbol *list;
    size_t count;
} HeroDwarfSymbols;

/* The symbol at `index` of the table: its name's offset, kind, binding,
 * section, value and size. */
static int hero_dwarf_symbol_read(const HeroDwarfImage *img, size_t index, uint64_t *name, unsigned *type, unsigned *bind,
                                  uint64_t *section, uint64_t *value, uint64_t *size) {
    size_t entsize = img->wide ? 24 : 16;
    HeroDwarfCursor c = hero_dwarf_cursor(img->big, &img->symbols, (uint64_t)index * entsize, img->symbols.size);
    uint64_t info = 0;
    *name = hero_dwarf_fixed(&c, 4);
    if (img->wide) {
        info = hero_dwarf_fixed(&c, 1);
        hero_dwarf_skip(&c, 1);
        *section = hero_dwarf_fixed(&c, 2);
        *value = hero_dwarf_fixed(&c, 8);
        *size = hero_dwarf_fixed(&c, 8);
    } else {
        *value = hero_dwarf_fixed(&c, 4);
        *size = hero_dwarf_fixed(&c, 4);
        info = hero_dwarf_fixed(&c, 1);
        hero_dwarf_skip(&c, 1);
        *section = hero_dwarf_fixed(&c, 2);
    }
    *type = (unsigned)(info & 0xf);
    *bind = (unsigned)(info >> 4);
    return !c.bad;
}

/* An ARM, AArch64 or RISC-V mapping symbol, `$a`, `$d`, `$t` or `$x` with
 * nothing or a `.` after it: a mark of what bytes follow, never a name. */
static int hero_dwarf_mapping(const char *name) {
    return name[0] == '$' && (name[1] == 'a' || name[1] == 'd' || name[1] == 't' || name[1] == 'x') &&
           (name[2] == '\0' || name[2] == '.');
}

static int hero_dwarf_symbol_order(const void *a, const void *b) {
    const HeroDwarfSymbol *x = a, *y = b;
    if (x->value != y->value) return x->value < y->value ? -1 : 1;
    if (x->size != y->size) return x->size < y->size ? -1 : 1;
    return x->index < y->index ? -1 : x->index > y->index ? 1 : 0;
}

/* The symbols an address may be named by, sorted by where they start, one
 * per start, the one covering most bytes. A symbol of no section, of a
 * section the program does not load, or of a kind that is no code or data,
 * a section's or a file's, is left out. */
static void hero_dwarf_symbols(const HeroDwarfImage *img, HeroDwarfSymbols *s) {
    s->list = NULL;
    s->count = 0;
    size_t entsize = img->wide ? 24 : 16;
    size_t total = img->symbols.size / entsize;
    if (img->symbols.bytes == NULL || total == 0) return;
    s->list = hero_alloc(total * sizeof *s->list);
    for (size_t i = 0; i < total; i++) {
        uint64_t name = 0, section = 0, value = 0, size = 0;
        unsigned type = 0, bind = 0;
        if (!hero_dwarf_symbol_read(img, i, &name, &type, &bind, &section, &value, &size)) break;
        /* Undefined, absolute, common, or an index kept elsewhere. */
        if (section == 0 || section >= 0xff00 || section >= img->shnum) continue;
        /* STT_NOTYPE, STT_OBJECT, STT_FUNC, STT_GNU_IFUNC. */
        if (type != 0 && type != 1 && type != 2 && type != 10) continue;
        HeroDwarfHeader h;
        /* Of a section the program loads, `SHF_ALLOC`. */
        uint64_t at = img->shoff + section * img->shentsize;
        if (!hero_dwarf_header(img->big, &img->file, at, img->wide, &h) || (h.flags & 0x2) == 0) continue;
        const char *text = hero_dwarf_string_at(&img->symbol_names, name);
        if (text == NULL) continue;
        if (type == 0 && (text[0] == '\0' || strncmp(text, ".L", 2) == 0 || hero_dwarf_mapping(text))) continue;
        HeroDwarfSymbol *sym = &s->list[s->count++];
        sym->value = value;
        sym->size = size;
        sym->name = text;
        sym->index = i;
        sym->local = bind == 0;
    }
    if (s->count == 0) return;
    qsort(s->list, s->count, sizeof *s->list, hero_dwarf_symbol_order);
    size_t kept = 0;
    for (size_t i = 0; i < s->count; i++) {
        if (i + 1 < s->count && s->list[i + 1].value == s->list[i].value) continue;
        s->list[kept++] = s->list[i];
    }
    s->count = kept;
}

static void hero_dwarf_symbols_close(HeroDwarfSymbols *s) {
    if (s->list != NULL) hero_release(s->list);
    s->list = NULL;
    s->count = 0;
}

/* The symbol whose bytes hold `pc`: the last to start at or below it, unless
 * it gives a size that ends before `pc`. NULL where there is none. */
static const HeroDwarfSymbol *hero_dwarf_symbol(const HeroDwarfSymbols *s, uint64_t pc) {
    size_t lo = 0, hi = s->count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (s->list[mid].value <= pc) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo == 0) return NULL;
    const HeroDwarfSymbol *sym = &s->list[lo - 1];
    return sym->size != 0 && pc - sym->value >= sym->size ? NULL : sym;
}

/* The file a local symbol was written in, the last `STT_FILE` symbol before
 * it in the table, or NULL. */
static const char *hero_dwarf_symbol_file(const HeroDwarfImage *img, const HeroDwarfSymbol *sym) {
    if (sym == NULL || !sym->local) return NULL;
    for (size_t i = sym->index; i > 0; i--) {
        uint64_t name = 0, section = 0, value = 0, size = 0;
        unsigned type = 0, bind = 0;
        if (!hero_dwarf_symbol_read(img, i - 1, &name, &type, &bind, &section, &value, &size)) return NULL;
        if (type == 4) {
            const char *text = hero_dwarf_string_at(&img->symbol_names, name);
            return text != NULL && text[0] != '\0' ? text : NULL;
        }
    }
    return NULL;
}

/* ---- Units, their abbreviations and their entries ------------------------ */

/* One abbreviation: its code, tag, whether entries of it have children, and
 * where its attribute specifications start in `.debug_abbrev`. */
typedef struct {
    uint64_t code, tag;
    size_t specs;
    int children;
} HeroDwarfAbbrev;

/* An attribute's value as its form wrote it, resolved only when asked. */
typedef struct {
    uint64_t form, value;
    const unsigned char *data;
    int present;
} HeroDwarfValue;

/* The attributes of an entry this file asks; any other is passed over. */
typedef struct {
    size_t offset;
    uint64_t tag;
    int children;
    HeroDwarfValue name, linkage, low, high, ranges, origin, specification, call_file, call_line, call_column;
    HeroDwarfValue stmt_list, str_offsets_base, addr_base, rnglists_base;
} HeroDwarfEntry;

typedef struct {
    size_t start, dies, end;
    HeroDwarfSizes sizes;
    int usable;
    HeroDwarfAbbrev *abbrevs;
    size_t abbrev_count;
    int dense;
    uint64_t base, str_offsets_base, addr_base, rnglists_base;
    int has_str_offsets_base, has_addr_base, has_rnglists_base;
    HeroDwarfEntry own;
} HeroDwarfUnit;

typedef struct {
    HeroDwarfImage image;
    HeroDwarfUnit *units;
    size_t count;
} HeroDwarf;

static int hero_dwarf_abbrev_order(const void *a, const void *b) {
    uint64_t x = ((const HeroDwarfAbbrev *)a)->code, y = ((const HeroDwarfAbbrev *)b)->code;
    return x < y ? -1 : x > y ? 1 : 0;
}

static const HeroDwarfAbbrev *hero_dwarf_abbrev(const HeroDwarfUnit *u, uint64_t code) {
    if (u->dense) return code >= 1 && code <= u->abbrev_count ? &u->abbrevs[code - 1] : NULL;
    size_t lo = 0, hi = u->abbrev_count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (u->abbrevs[mid].code < code) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo < u->abbrev_count && u->abbrevs[lo].code == code ? &u->abbrevs[lo] : NULL;
}

/* Past one abbreviation's attribute specifications, up to their `0, 0`. */
static int hero_dwarf_specs_skip(HeroDwarfCursor *c) {
    for (;;) {
        uint64_t name = hero_dwarf_uleb(c), form = hero_dwarf_uleb(c);
        if (c->bad) return 0;
        if (name == 0 && form == 0) return 1;
        if (form == HERO_DWARF_FORM_IMPLICIT_CONST) (void)hero_dwarf_sleb(c);
    }
}

/* The unit's abbreviation table, read once. */
static int hero_dwarf_abbrevs(const HeroDwarfImage *img, HeroDwarfUnit *u, uint64_t at) {
    HeroDwarfCursor c = hero_dwarf_cursor(img->big, &img->abbrev, at, img->abbrev.size);
    HeroDwarfCursor first = c;
    size_t count = 0;
    for (;;) {
        uint64_t code = hero_dwarf_uleb(&c);
        if (c.bad) return 0;
        if (code == 0) break;
        (void)hero_dwarf_uleb(&c);
        (void)hero_dwarf_fixed(&c, 1);
        if (!hero_dwarf_specs_skip(&c)) return 0;
        count++;
    }
    u->dense = 1;
    if (count == 0) return 1;
    u->abbrevs = hero_alloc(count * sizeof *u->abbrevs);
    u->abbrev_count = count;
    c = first;
    for (size_t i = 0; i < count; i++) {
        HeroDwarfAbbrev *a = &u->abbrevs[i];
        a->code = hero_dwarf_uleb(&c);
        a->tag = hero_dwarf_uleb(&c);
        a->children = hero_dwarf_fixed(&c, 1) != 0;
        a->specs = (size_t)(c.at - img->abbrev.bytes);
        (void)hero_dwarf_specs_skip(&c);
        if (a->code != i + 1) u->dense = 0;
    }
    if (!u->dense) qsort(u->abbrevs, count, sizeof *u->abbrevs, hero_dwarf_abbrev_order);
    return !c.bad;
}

/* One attribute's value in `form`; 0 for a form this file does not know. */
static int hero_dwarf_value(const HeroDwarfSizes *z, HeroDwarfCursor *c, uint64_t form, int64_t implicit, HeroDwarfValue *v) {
    for (int hops = 0; form == HERO_DWARF_FORM_INDIRECT; hops++) {
        if (hops == 4) return 0;
        form = hero_dwarf_uleb(c);
    }
    v->form = form;
    v->value = 0;
    v->data = NULL;
    v->present = 1;
    uint64_t n = 0;
    switch (form) {
    case HERO_DWARF_FORM_ADDR: v->value = hero_dwarf_fixed(c, z->address_size); break;
    case HERO_DWARF_FORM_DATA1:
    case HERO_DWARF_FORM_REF1:
    case HERO_DWARF_FORM_FLAG:
    case HERO_DWARF_FORM_STRX1:
    case HERO_DWARF_FORM_ADDRX1: v->value = hero_dwarf_fixed(c, 1); break;
    case HERO_DWARF_FORM_DATA2:
    case HERO_DWARF_FORM_REF2:
    case HERO_DWARF_FORM_STRX2:
    case HERO_DWARF_FORM_ADDRX2: v->value = hero_dwarf_fixed(c, 2); break;
    case HERO_DWARF_FORM_STRX3:
    case HERO_DWARF_FORM_ADDRX3: v->value = hero_dwarf_fixed(c, 3); break;
    case HERO_DWARF_FORM_DATA4:
    case HERO_DWARF_FORM_REF4:
    case HERO_DWARF_FORM_REF_SUP4:
    case HERO_DWARF_FORM_STRX4:
    case HERO_DWARF_FORM_ADDRX4: v->value = hero_dwarf_fixed(c, 4); break;
    case HERO_DWARF_FORM_DATA8:
    case HERO_DWARF_FORM_REF8:
    case HERO_DWARF_FORM_REF_SIG8:
    case HERO_DWARF_FORM_REF_SUP8: v->value = hero_dwarf_fixed(c, 8); break;
    case HERO_DWARF_FORM_DATA16: hero_dwarf_skip(c, 16); break;
    case HERO_DWARF_FORM_STRING: v->data = (const unsigned char *)hero_dwarf_cstr(c); break;
    case HERO_DWARF_FORM_BLOCK1:
        n = hero_dwarf_fixed(c, 1);
        hero_dwarf_skip(c, n);
        break;
    case HERO_DWARF_FORM_BLOCK2:
        n = hero_dwarf_fixed(c, 2);
        hero_dwarf_skip(c, n);
        break;
    case HERO_DWARF_FORM_BLOCK4:
        n = hero_dwarf_fixed(c, 4);
        hero_dwarf_skip(c, n);
        break;
    case HERO_DWARF_FORM_BLOCK:
    case HERO_DWARF_FORM_EXPRLOC:
        n = hero_dwarf_uleb(c);
        hero_dwarf_skip(c, n);
        break;
    case HERO_DWARF_FORM_SDATA: v->value = (uint64_t)hero_dwarf_sleb(c); break;
    case HERO_DWARF_FORM_UDATA:
    case HERO_DWARF_FORM_REF_UDATA:
    case HERO_DWARF_FORM_STRX:
    case HERO_DWARF_FORM_ADDRX:
    case HERO_DWARF_FORM_LOCLISTX:
    case HERO_DWARF_FORM_RNGLISTX:
    case HERO_DWARF_FORM_GNU_ADDR_INDEX:
    case HERO_DWARF_FORM_GNU_STR_INDEX: v->value = hero_dwarf_uleb(c); break;
    case HERO_DWARF_FORM_STRP:
    case HERO_DWARF_FORM_LINE_STRP:
    case HERO_DWARF_FORM_SEC_OFFSET:
    case HERO_DWARF_FORM_STRP_SUP:
    case HERO_DWARF_FORM_GNU_REF_ALT:
    case HERO_DWARF_FORM_GNU_STRP_ALT: v->value = hero_dwarf_fixed(c, z->offset_size); break;
    case HERO_DWARF_FORM_REF_ADDR: v->value = hero_dwarf_fixed(c, z->version <= 2 ? z->address_size : z->offset_size); break;
    case HERO_DWARF_FORM_FLAG_PRESENT: v->value = 1; break;
    case HERO_DWARF_FORM_IMPLICIT_CONST: v->value = (uint64_t)implicit; break;
    default: return 0;
    }
    return !c->bad;
}

static HeroDwarfValue *hero_dwarf_slot(HeroDwarfEntry *e, uint64_t attribute) {
    switch (attribute) {
    case HERO_DWARF_AT_NAME: return &e->name;
    case HERO_DWARF_AT_LINKAGE_NAME:
    case HERO_DWARF_AT_MIPS_LINKAGE_NAME: return &e->linkage;
    case HERO_DWARF_AT_LOW_PC: return &e->low;
    case HERO_DWARF_AT_HIGH_PC: return &e->high;
    case HERO_DWARF_AT_RANGES: return &e->ranges;
    case HERO_DWARF_AT_ABSTRACT_ORIGIN: return &e->origin;
    case HERO_DWARF_AT_SPECIFICATION: return &e->specification;
    case HERO_DWARF_AT_CALL_FILE: return &e->call_file;
    case HERO_DWARF_AT_CALL_LINE: return &e->call_line;
    case HERO_DWARF_AT_CALL_COLUMN: return &e->call_column;
    case HERO_DWARF_AT_STMT_LIST: return &e->stmt_list;
    case HERO_DWARF_AT_STR_OFFSETS_BASE: return &e->str_offsets_base;
    case HERO_DWARF_AT_ADDR_BASE: return &e->addr_base;
    case HERO_DWARF_AT_RNGLISTS_BASE: return &e->rnglists_base;
    default: return NULL;
    }
}

/* The entry at the cursor: 1 read, 0 the null entry that ends a list of
 * siblings, -1 bad. */
static int hero_dwarf_entry(const HeroDwarfImage *img, const HeroDwarfUnit *u, HeroDwarfCursor *c, HeroDwarfEntry *e) {
    if (c->bad) return -1;
    size_t offset = (size_t)(c->at - img->info.bytes);
    uint64_t code = hero_dwarf_uleb(c);
    if (c->bad) return -1;
    if (code == 0) return 0;
    const HeroDwarfAbbrev *a = hero_dwarf_abbrev(u, code);
    if (a == NULL) return -1;
    memset(e, 0, sizeof *e);
    e->offset = offset;
    e->tag = a->tag;
    e->children = a->children;
    HeroDwarfCursor specs = hero_dwarf_cursor(img->big, &img->abbrev, a->specs, img->abbrev.size);
    for (;;) {
        uint64_t name = hero_dwarf_uleb(&specs), form = hero_dwarf_uleb(&specs);
        if (specs.bad) return -1;
        if (name == 0 && form == 0) return 1;
        int64_t implicit = form == HERO_DWARF_FORM_IMPLICIT_CONST ? hero_dwarf_sleb(&specs) : 0;
        HeroDwarfValue v;
        if (specs.bad || !hero_dwarf_value(&u->sizes, c, form, implicit, &v)) return -1;
        HeroDwarfValue *slot = hero_dwarf_slot(e, name);
        if (slot != NULL) *slot = v;
    }
}

/* A string attribute's text, or NULL. */
static const char *hero_dwarf_text(const HeroDwarf *d, const HeroDwarfUnit *u, const HeroDwarfValue *v) {
    const HeroDwarfImage *img = &d->image;
    if (!v->present) return NULL;
    switch (v->form) {
    case HERO_DWARF_FORM_STRING: return (const char *)v->data;
    case HERO_DWARF_FORM_STRP: return hero_dwarf_string_at(&img->str, v->value);
    case HERO_DWARF_FORM_LINE_STRP: return hero_dwarf_string_at(&img->line_str, v->value);
    case HERO_DWARF_FORM_STRX:
    case HERO_DWARF_FORM_STRX1:
    case HERO_DWARF_FORM_STRX2:
    case HERO_DWARF_FORM_STRX3:
    case HERO_DWARF_FORM_STRX4: {
        uint64_t size = u->sizes.offset_size;
        if (!u->has_str_offsets_base || v->value > img->str_offsets.size / size) return NULL;
        uint64_t at = u->str_offsets_base + v->value * size;
        if (at < u->str_offsets_base) return NULL;
        HeroDwarfCursor c = hero_dwarf_cursor(img->big, &img->str_offsets, at, img->str_offsets.size);
        uint64_t offset = hero_dwarf_fixed(&c, size);
        return c.bad ? NULL : hero_dwarf_string_at(&img->str, offset);
    }
    default: return NULL;
    }
}

/* The address `.debug_addr` holds at `index` of the unit's table. */
static int hero_dwarf_indexed(const HeroDwarf *d, const HeroDwarfUnit *u, uint64_t index, uint64_t *out) {
    const HeroDwarfImage *img = &d->image;
    uint64_t size = u->sizes.address_size;
    if (!u->has_addr_base || index > img->addr.size / size) return 0;
    uint64_t at = u->addr_base + index * size;
    if (at < u->addr_base) return 0;
    HeroDwarfCursor c = hero_dwarf_cursor(img->big, &img->addr, at, img->addr.size);
    *out = hero_dwarf_fixed(&c, size);
    return !c.bad;
}

static int hero_dwarf_address(const HeroDwarf *d, const HeroDwarfUnit *u, const HeroDwarfValue *v, uint64_t *out) {
    switch (v->form) {
    case HERO_DWARF_FORM_ADDR: *out = v->value; return 1;
    case HERO_DWARF_FORM_ADDRX:
    case HERO_DWARF_FORM_ADDRX1:
    case HERO_DWARF_FORM_ADDRX2:
    case HERO_DWARF_FORM_ADDRX3:
    case HERO_DWARF_FORM_ADDRX4:
    case HERO_DWARF_FORM_GNU_ADDR_INDEX: return hero_dwarf_indexed(d, u, v->value, out);
    default: return 0;
    }
}

/* A constant attribute's value, the class `DW_AT_high_pc` takes as a length
 * and `DW_AT_call_line` as a number. */
static int hero_dwarf_constant(const HeroDwarfValue *v, uint64_t *out) {
    switch (v->form) {
    case HERO_DWARF_FORM_DATA1:
    case HERO_DWARF_FORM_DATA2:
    case HERO_DWARF_FORM_DATA4:
    case HERO_DWARF_FORM_DATA8:
    case HERO_DWARF_FORM_UDATA:
    case HERO_DWARF_FORM_SDATA:
    case HERO_DWARF_FORM_IMPLICIT_CONST: *out = v->value; return v->present;
    default: return 0;
    }
}

/* Where in `.debug_info` a reference points, or 0 where it points outside
 * the unit (or the section) its form names. */
static int hero_dwarf_reference(const HeroDwarf *d, const HeroDwarfUnit *u, const HeroDwarfValue *v, size_t *out) {
    switch (v->form) {
    case HERO_DWARF_FORM_REF1:
    case HERO_DWARF_FORM_REF2:
    case HERO_DWARF_FORM_REF4:
    case HERO_DWARF_FORM_REF8:
    case HERO_DWARF_FORM_REF_UDATA:
        if (v->value >= u->end - u->start) return 0;
        *out = u->start + (size_t)v->value;
        return 1;
    case HERO_DWARF_FORM_REF_ADDR:
        if (v->value >= d->image.info.size) return 0;
        *out = (size_t)v->value;
        return 1;
    default: return 0;
    }
}

/* ---- Ranges ------------------------------------------------------------- */

/* What is asked of each range an entry holds, `[lo, hi)`: nonzero stops the
 * walk over them. */
typedef int (*HeroDwarfVisit)(void *ctx, uint64_t lo, uint64_t hi);

/* Each range of a DWARF 5 range list: 1 walked or stopped, -1 bad. */
static int hero_dwarf_rnglist_each(const HeroDwarf *d, const HeroDwarfUnit *u, const HeroDwarfValue *v, HeroDwarfVisit visit, void *ctx) {
    const HeroDwarfImage *img = &d->image;
    uint64_t at = 0;
    if (v->form == HERO_DWARF_FORM_RNGLISTX) {
        uint64_t size = u->sizes.offset_size;
        if (!u->has_rnglists_base || v->value > img->rnglists.size / size) return -1;
        HeroDwarfCursor table = hero_dwarf_cursor(img->big, &img->rnglists, u->rnglists_base + v->value * size, img->rnglists.size);
        at = u->rnglists_base + hero_dwarf_fixed(&table, size);
        if (table.bad || at < u->rnglists_base) return -1;
    } else if (v->form == HERO_DWARF_FORM_SEC_OFFSET) {
        at = v->value;
    } else {
        return -1;
    }
    HeroDwarfCursor c = hero_dwarf_cursor(img->big, &img->rnglists, at, img->rnglists.size);
    unsigned as = u->sizes.address_size;
    uint64_t base = u->base;
    for (;;) {
        uint64_t kind = hero_dwarf_fixed(&c, 1), lo = 0, hi = 0, a = 0, b = 0;
        if (c.bad) return -1;
        switch (kind) {
        case 0: return 1; /* DW_RLE_end_of_list */
        case 1:           /* DW_RLE_base_addressx */
            if (!hero_dwarf_indexed(d, u, hero_dwarf_uleb(&c), &base) || c.bad) return -1;
            continue;
        case 2: /* DW_RLE_startx_endx */
            a = hero_dwarf_uleb(&c);
            b = hero_dwarf_uleb(&c);
            if (c.bad || !hero_dwarf_indexed(d, u, a, &lo) || !hero_dwarf_indexed(d, u, b, &hi)) return -1;
            break;
        case 3: /* DW_RLE_startx_length */
            a = hero_dwarf_uleb(&c);
            b = hero_dwarf_uleb(&c);
            if (c.bad || !hero_dwarf_indexed(d, u, a, &lo)) return -1;
            hi = lo + b;
            break;
        case 4: /* DW_RLE_offset_pair */
            lo = base + hero_dwarf_uleb(&c);
            hi = base + hero_dwarf_uleb(&c);
            break;
        case 5: /* DW_RLE_base_address */ base = hero_dwarf_fixed(&c, as); continue;
        case 6: /* DW_RLE_start_end */
            lo = hero_dwarf_fixed(&c, as);
            hi = hero_dwarf_fixed(&c, as);
            break;
        case 7: /* DW_RLE_start_length */
            lo = hero_dwarf_fixed(&c, as);
            hi = lo + hero_dwarf_uleb(&c);
            break;
        default: return -1;
        }
        if (c.bad) return -1;
        if (lo < hi && visit(ctx, lo, hi)) return 1;
    }
}

/* Each range of a DWARF 2 to 4 range list: 1 walked or stopped, -1 bad. */
static int hero_dwarf_ranges_each(const HeroDwarf *d, const HeroDwarfUnit *u, const HeroDwarfValue *v, HeroDwarfVisit visit, void *ctx) {
    const HeroDwarfImage *img = &d->image;
    if (v->form != HERO_DWARF_FORM_SEC_OFFSET && v->form != HERO_DWARF_FORM_DATA4 && v->form != HERO_DWARF_FORM_DATA8) return -1;
    HeroDwarfCursor c = hero_dwarf_cursor(img->big, &img->ranges, v->value, img->ranges.size);
    unsigned as = u->sizes.address_size;
    uint64_t most = as >= 8 ? ~(uint64_t)0 : ((uint64_t)1 << (8 * as)) - 1;
    uint64_t base = u->base;
    for (;;) {
        uint64_t lo = hero_dwarf_fixed(&c, as), hi = hero_dwarf_fixed(&c, as);
        if (c.bad) return -1;
        if (lo == 0 && hi == 0) return 1;
        if (lo == most) {
            base = hi;
            continue;
        }
        if (base + lo < base + hi && visit(ctx, base + lo, base + hi)) return 1;
    }
}

/* Each range of an entry, its low and high addresses' or its list's: 1
 * walked or stopped, 0 where it names none, -1 where they cannot be read. */
static int hero_dwarf_each_range(const HeroDwarf *d, const HeroDwarfUnit *u, const HeroDwarfEntry *e, HeroDwarfVisit visit, void *ctx) {
    if (e->low.present && e->high.present) {
        uint64_t low = 0, high = 0, length = 0;
        if (!hero_dwarf_address(d, u, &e->low, &low)) return -1;
        if (hero_dwarf_constant(&e->high, &length)) {
            high = low + length;
        } else if (!hero_dwarf_address(d, u, &e->high, &high)) {
            return -1;
        }
        if (low < high) (void)visit(ctx, low, high);
        return 1;
    }
    if (e->ranges.present) {
        if (u->sizes.version >= 5) return hero_dwarf_rnglist_each(d, u, &e->ranges, visit, ctx);
        return hero_dwarf_ranges_each(d, u, &e->ranges, visit, ctx);
    }
    return 0;
}

typedef struct {
    uint64_t pc;
    int hit;
} HeroDwarfHit;

static int hero_dwarf_hit(void *ctx, uint64_t lo, uint64_t hi) {
    HeroDwarfHit *h = ctx;
    if (lo <= h->pc && h->pc < hi) h->hit = 1;
    return h->hit;
}

/* 1 where the entry's ranges hold `pc`, 0 where they do not or it has none,
 * -1 where they cannot be read. */
static int hero_dwarf_holds(const HeroDwarf *d, const HeroDwarfUnit *u, const HeroDwarfEntry *e, uint64_t pc) {
    HeroDwarfHit h = {pc, 0};
    return hero_dwarf_each_range(d, u, e, hero_dwarf_hit, &h) < 0 ? -1 : h.hit;
}

/* ---- The units of `.debug_info` ----------------------------------------- */

/* A compile or partial unit's abbreviations and own entry, and the bases its
 * other entries' values are read from: 1, or 0 where it cannot be read. */
static int hero_dwarf_unit_open(HeroDwarf *d, HeroDwarfUnit *u, uint64_t abbrev) {
    const HeroDwarfImage *img = &d->image;
    if (!hero_dwarf_abbrevs(img, u, abbrev)) return 0;
    HeroDwarfCursor c = hero_dwarf_cursor(img->big, &img->info, u->dies, u->end);
    if (hero_dwarf_entry(img, u, &c, &u->own) != 1) return 0;
    if (u->own.tag != HERO_DWARF_TAG_COMPILE_UNIT && u->own.tag != HERO_DWARF_TAG_PARTIAL_UNIT) return 0;
    /* The bases first, since the unit's own addresses and strings may be
     * read through them. */
    if (u->own.str_offsets_base.present) {
        u->str_offsets_base = u->own.str_offsets_base.value;
        u->has_str_offsets_base = 1;
    }
    if (u->own.addr_base.present) {
        u->addr_base = u->own.addr_base.value;
        u->has_addr_base = 1;
    }
    if (u->own.rnglists_base.present) {
        u->rnglists_base = u->own.rnglists_base.value;
        u->has_rnglists_base = 1;
    }
    u->base = 0;
    if (u->own.low.present && !hero_dwarf_address(d, u, &u->own.low, &u->base)) return 0;
    return 1;
}

static void hero_dwarf_close(HeroDwarf *d) {
    for (size_t i = 0; i < d->count; i++) {
        if (d->units[i].abbrevs != NULL) hero_release(d->units[i].abbrevs);
    }
    if (d->units != NULL) hero_release(d->units);
    d->units = NULL;
    d->count = 0;
}

/* Every unit of `.debug_info`, each marked usable or not: 1, or 0 where the
 * section's units cannot be told apart. */
static int hero_dwarf_units(HeroDwarf *d) {
    const HeroDwarfImage *img = &d->image;
    size_t room = 0;
    size_t at = 0;
    d->units = NULL;
    d->count = 0;
    while (at < img->info.size) {
        HeroDwarfCursor c = hero_dwarf_cursor(img->big, &img->info, at, img->info.size);
        unsigned offset_size = 4;
        uint64_t length = hero_dwarf_fixed(&c, 4);
        if (length == 0xffffffff) {
            length = hero_dwarf_fixed(&c, 8);
            offset_size = 8;
        } else if (length >= 0xfffffff0) {
            return 0;
        }
        if (c.bad || length > hero_dwarf_left(&c)) return 0;
        size_t header = (size_t)(c.at - img->info.bytes);
        HeroDwarfUnit u;
        memset(&u, 0, sizeof u);
        u.start = at;
        u.end = header + (size_t)length;
        u.sizes.offset_size = offset_size;
        c = hero_dwarf_cursor(img->big, &img->info, header, u.end);
        u.sizes.version = (unsigned)hero_dwarf_fixed(&c, 2);
        uint64_t abbrev = 0;
        int kind = 0;
        if (u.sizes.version == 5) {
            uint64_t type = hero_dwarf_fixed(&c, 1);
            u.sizes.address_size = (unsigned)hero_dwarf_fixed(&c, 1);
            abbrev = hero_dwarf_fixed(&c, offset_size);
            kind = type == 1 || type == 3; /* DW_UT_compile, DW_UT_partial */
        } else if (u.sizes.version >= 2 && u.sizes.version <= 4) {
            abbrev = hero_dwarf_fixed(&c, offset_size);
            u.sizes.address_size = (unsigned)hero_dwarf_fixed(&c, 1);
            kind = 1;
        }
        if (!c.bad && kind && u.sizes.address_size >= 1 && u.sizes.address_size <= 8) {
            u.dies = (size_t)(c.at - img->info.bytes);
            u.usable = hero_dwarf_unit_open(d, &u, abbrev);
        }
        if (d->count == room) {
            room = room == 0 ? 16 : room * 2;
            HeroDwarfUnit *grown = hero_alloc(room * sizeof *grown);
            if (d->count > 0) memcpy(grown, d->units, d->count * sizeof *grown);
            if (d->units != NULL) hero_release(d->units);
            d->units = grown;
        }
        d->units[d->count++] = u;
        at = u.end;
    }
    return 1;
}

/* The usable unit whose bytes hold `offset` of `.debug_info`, or NULL. */
static const HeroDwarfUnit *hero_dwarf_unit_at(const HeroDwarf *d, size_t offset) {
    size_t lo = 0, hi = d->count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (d->units[mid].end <= offset) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo == d->count) return NULL;
    const HeroDwarfUnit *u = &d->units[lo];
    return u->usable && offset >= u->dies && offset < u->end ? u : NULL;
}

/* The entry at `offset`, and the unit it is read in. */
static int hero_dwarf_entry_at(const HeroDwarf *d, size_t offset, const HeroDwarfUnit **u, HeroDwarfEntry *e) {
    *u = hero_dwarf_unit_at(d, offset);
    if (*u == NULL) return 0;
    HeroDwarfCursor c = hero_dwarf_cursor(d->image.big, &d->image.info, offset, (*u)->end);
    return hero_dwarf_entry(&d->image, *u, &c, e) == 1;
}

/* The linkage name (`linkage`) or the name of the entry at `offset`, read
 * where it stands or through its abstract origin and its specification, at
 * most sixteen entries asked. */
static const char *hero_dwarf_named(const HeroDwarf *d, size_t offset, int linkage) {
    size_t todo[16];
    size_t count = 0, asked = 0;
    todo[count++] = offset;
    while (count > 0 && asked < 16) {
        size_t at = todo[--count];
        asked++;
        const HeroDwarfUnit *u = NULL;
        HeroDwarfEntry e;
        if (!hero_dwarf_entry_at(d, at, &u, &e)) continue;
        const char *s = hero_dwarf_text(d, u, linkage ? &e.linkage : &e.name);
        if (s != NULL) return s;
        size_t next = 0;
        if (count < 16 && e.origin.present && hero_dwarf_reference(d, u, &e.origin, &next)) todo[count++] = next;
        if (count < 16 && e.specification.present && hero_dwarf_reference(d, u, &e.specification, &next)) todo[count++] = next;
    }
    return NULL;
}

static const char *hero_dwarf_function(const HeroDwarf *d, size_t offset) {
    const char *linkage = hero_dwarf_named(d, offset, 1);
    return linkage != NULL ? linkage : hero_dwarf_named(d, offset, 0);
}

/* One row of the line table: the address it starts at, and its place. */
typedef struct {
    uint64_t address, file, line, column;
} HeroDwarfRow;

/* One address asked, and what is found for it: the entries holding it,
 * innermost first, and the unit they stand in; the first unit whose own
 * ranges hold it; and its row of that unit's line table, with what the walk
 * of the table keeps for it on the way. */
typedef struct {
    uint64_t pc;
    size_t *chain;
    int levels;
    size_t unit, holder;
    HeroDwarfRow best, candidate;
    uint64_t best_high;
    size_t candidate_sequence;
    int have_best, best_holds;
} HeroDwarfAsked;

/* The first of `count` asked addresses, sorted, at or above `pc`. */
static size_t hero_dwarf_first_at(HeroDwarfAsked *const *asks, size_t count, uint64_t pc) {
    size_t lo = 0, hi = count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (asks[mid]->pc < pc) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

/* What a walk of a unit's entries hands the visitor of one entry's ranges:
 * the addresses still asked of the unit, sorted, and the entry with the
 * entries above it. */
typedef struct {
    HeroDwarfAsked **asks;
    size_t count;
    const size_t *path;
    const uint64_t *tags;
    int depth;
    size_t offset;
    uint64_t tag;
} HeroDwarfWalk;

/* Every asked address inside `[lo, hi)` is held by the entry: its chain is
 * that entry, then each inlined subroutine above it up to and with the first
 * subprogram, a lexical block between them no level. */
static int hero_dwarf_mark(void *ctx, uint64_t lo, uint64_t hi) {
    HeroDwarfWalk *w = ctx;
    int n = 1;
    if (w->tag != HERO_DWARF_TAG_SUBPROGRAM) {
        for (int i = w->depth - 1; i > 0; i--) {
            if (w->tags[i] == HERO_DWARF_TAG_INLINED_SUBROUTINE || w->tags[i] == HERO_DWARF_TAG_SUBPROGRAM) n++;
            if (w->tags[i] == HERO_DWARF_TAG_SUBPROGRAM) break;
        }
    }
    for (size_t at = hero_dwarf_first_at(w->asks, w->count, lo); at < w->count && w->asks[at]->pc < hi; at++) {
        HeroDwarfAsked *a = w->asks[at];
        if (a->chain != NULL) hero_release(a->chain);
        a->chain = hero_alloc((size_t)n * sizeof *a->chain);
        a->levels = n;
        int k = 0;
        a->chain[k++] = w->offset;
        if (w->tag != HERO_DWARF_TAG_SUBPROGRAM) {
            for (int i = w->depth - 1; i > 0 && k < n; i--) {
                if (w->tags[i] == HERO_DWARF_TAG_INLINED_SUBROUTINE || w->tags[i] == HERO_DWARF_TAG_SUBPROGRAM) a->chain[k++] = w->path[i];
            }
        }
    }
    return 0;
}

/* The entries of unit `u` holding each of `asks` (sorted by address), read
 * in one walk of them: 1 read, -1 bad. Of the subprograms and inlined
 * subroutines holding an address the last in the entries' order is the
 * innermost, as a child follows its parent, so each one met overwrites what
 * an earlier one wrote. */
static int hero_dwarf_walk(const HeroDwarf *d, const HeroDwarfUnit *u, HeroDwarfAsked **asks, size_t count) {
    const HeroDwarfImage *img = &d->image;
    size_t path[HERO_DWARF_DEPTH];
    uint64_t tags[HERO_DWARF_DEPTH];
    int depth = 0;
    HeroDwarfCursor c = hero_dwarf_cursor(img->big, &img->info, u->dies, u->end);
    HeroDwarfEntry e;
    if (hero_dwarf_entry(img, u, &c, &e) != 1) return -1;
    if (!e.children) return 1;
    path[depth] = e.offset;
    tags[depth] = e.tag;
    depth++;
    while (depth > 0) {
        int r = hero_dwarf_entry(img, u, &c, &e);
        if (r < 0) return -1;
        if (r == 0) {
            depth--;
            continue;
        }
        if (e.tag == HERO_DWARF_TAG_SUBPROGRAM || e.tag == HERO_DWARF_TAG_INLINED_SUBROUTINE) {
            HeroDwarfWalk w = {asks, count, path, tags, depth, e.offset, e.tag};
            if (hero_dwarf_each_range(d, u, &e, hero_dwarf_mark, &w) < 0) return -1;
        }
        if (e.children) {
            if (depth == HERO_DWARF_DEPTH) return -1;
            path[depth] = e.offset;
            tags[depth] = e.tag;
            depth++;
        }
    }
    return 1;
}

/* ---- The line table ----------------------------------------------------- */

typedef struct {
    HeroDwarfSizes sizes;
    size_t program, end, lengths;
    unsigned min_inst, line_range, opcode_base;
    int line_base, version;
    /* DWARF 5: each list's format and its entries; 2 to 4: the lists. */
    size_t dir_formats, dirs, file_formats, files;
    uint64_t dir_format_count, dir_count, file_format_count, file_count;
} HeroDwarfLines;

/* One DWARF 5 entry of a folder's or a file's list: its path and its
 * folder's index. */
static int hero_dwarf_line_entry(const HeroDwarf *d, const HeroDwarfUnit *u, const HeroDwarfLines *l, HeroDwarfCursor *c,
                                 size_t formats, uint64_t format_count, const char **path, uint64_t *folder) {
    HeroDwarfCursor f = hero_dwarf_cursor(d->image.big, &d->image.line, formats, l->end);
    *path = NULL;
    *folder = 0;
    for (uint64_t i = 0; i < format_count; i++) {
        uint64_t content = hero_dwarf_uleb(&f), form = hero_dwarf_uleb(&f);
        HeroDwarfValue v;
        if (f.bad || !hero_dwarf_value(&l->sizes, c, form, 0, &v)) return 0;
        if (content == HERO_DWARF_LNCT_PATH) *path = hero_dwarf_text(d, u, &v);
        if (content == HERO_DWARF_LNCT_DIRECTORY_INDEX && !hero_dwarf_constant(&v, folder)) return 0;
    }
    return 1;
}

static int hero_dwarf_lines(const HeroDwarf *d, const HeroDwarfUnit *u, uint64_t offset, HeroDwarfLines *l) {
    const HeroDwarfImage *img = &d->image;
    memset(l, 0, sizeof *l);
    HeroDwarfCursor c = hero_dwarf_cursor(img->big, &img->line, offset, img->line.size);
    unsigned offset_size = 4;
    uint64_t length = hero_dwarf_fixed(&c, 4);
    if (length == 0xffffffff) {
        length = hero_dwarf_fixed(&c, 8);
        offset_size = 8;
    } else if (length >= 0xfffffff0) {
        return 0;
    }
    if (c.bad || length > hero_dwarf_left(&c)) return 0;
    l->end = (size_t)(c.at - img->line.bytes) + (size_t)length;
    c.end = img->line.bytes + l->end;
    l->sizes.offset_size = offset_size;
    l->version = (int)hero_dwarf_fixed(&c, 2);
    l->sizes.version = (unsigned)l->version;
    l->sizes.address_size = u->sizes.address_size;
    if (l->version < 2 || l->version > 5) return 0;
    if (l->version == 5) {
        l->sizes.address_size = (unsigned)hero_dwarf_fixed(&c, 1);
        if (hero_dwarf_fixed(&c, 1) != 0) return 0; /* a segment selector */
    }
    uint64_t header_length = hero_dwarf_fixed(&c, offset_size);
    if (c.bad || header_length > hero_dwarf_left(&c)) return 0;
    l->program = (size_t)(c.at - img->line.bytes) + (size_t)header_length;
    c.end = img->line.bytes + l->program;
    l->min_inst = (unsigned)hero_dwarf_fixed(&c, 1);
    unsigned max_ops = l->version >= 4 ? (unsigned)hero_dwarf_fixed(&c, 1) : 1;
    (void)hero_dwarf_fixed(&c, 1); /* default_is_stmt */
    l->line_base = (int)(int8_t)(uint8_t)hero_dwarf_fixed(&c, 1);
    l->line_range = (unsigned)hero_dwarf_fixed(&c, 1);
    l->opcode_base = (unsigned)hero_dwarf_fixed(&c, 1);
    if (c.bad || max_ops != 1 || l->line_range == 0 || l->opcode_base == 0) return 0;
    l->lengths = (size_t)(c.at - img->line.bytes);
    hero_dwarf_skip(&c, l->opcode_base - 1);
    if (l->version == 5) {
        const char *path = NULL;
        uint64_t folder = 0;
        l->dir_format_count = hero_dwarf_fixed(&c, 1);
        l->dir_formats = (size_t)(c.at - img->line.bytes);
        for (uint64_t i = 0; i < l->dir_format_count && !c.bad; i++) {
            (void)hero_dwarf_uleb(&c);
            (void)hero_dwarf_uleb(&c);
        }
        l->dir_count = hero_dwarf_uleb(&c);
        l->dirs = (size_t)(c.at - img->line.bytes);
        for (uint64_t i = 0; i < l->dir_count && !c.bad; i++) {
            if (!hero_dwarf_line_entry(d, u, l, &c, l->dir_formats, l->dir_format_count, &path, &folder)) return 0;
        }
        l->file_format_count = hero_dwarf_fixed(&c, 1);
        l->file_formats = (size_t)(c.at - img->line.bytes);
        for (uint64_t i = 0; i < l->file_format_count && !c.bad; i++) {
            (void)hero_dwarf_uleb(&c);
            (void)hero_dwarf_uleb(&c);
        }
        l->file_count = hero_dwarf_uleb(&c);
        l->files = (size_t)(c.at - img->line.bytes);
        for (uint64_t i = 0; i < l->file_count && !c.bad; i++) {
            if (!hero_dwarf_line_entry(d, u, l, &c, l->file_formats, l->file_format_count, &path, &folder)) return 0;
        }
    } else {
        l->dirs = (size_t)(c.at - img->line.bytes);
        for (;;) {
            const char *dir = hero_dwarf_cstr(&c);
            if (dir == NULL || dir[0] == '\0') break;
        }
        l->files = (size_t)(c.at - img->line.bytes);
    }
    return !c.bad;
}

/* The folder at `index` of a DWARF 2 to 4 list counted from 0, or NULL. */
static const char *hero_dwarf_old_dir(const HeroDwarf *d, const HeroDwarfLines *l, uint64_t index) {
    HeroDwarfCursor c = hero_dwarf_cursor(d->image.big, &d->image.line, l->dirs, l->program);
    for (uint64_t i = 0;; i++) {
        const char *dir = hero_dwarf_cstr(&c);
        if (dir == NULL || dir[0] == '\0') return NULL;
        if (i == index) return dir;
    }
}

/* Whether a path names its place from a root, POSIX's or Windows'. */
static int hero_dwarf_absolute(const char *p) {
    if (p[0] == '/' || (p[0] == '\\' && p[1] == '\\')) return 1;
    int letter = (p[0] >= 'a' && p[0] <= 'z') || (p[0] >= 'A' && p[0] <= 'Z');
    return letter && p[1] == ':' && (p[2] == '/' || p[2] == '\\');
}

/* The name of file `index` of the table, as `llvm-symbolizer
 * --relativenames` writes it, into `out`: 1, or 0 where the table holds no
 * such file or the name does not fit. */
static int hero_dwarf_file(const HeroDwarf *d, const HeroDwarfUnit *u, const HeroDwarfLines *l, uint64_t index, char *out, size_t room) {
    const char *name = NULL, *dir = NULL;
    uint64_t folder = 0;
    if (l->version == 5) {
        if (index >= l->file_count) return 0;
        HeroDwarfCursor c = hero_dwarf_cursor(d->image.big, &d->image.line, l->files, l->program);
        for (uint64_t i = 0; i <= index; i++) {
            if (!hero_dwarf_line_entry(d, u, l, &c, l->file_formats, l->file_format_count, &name, &folder)) return 0;
        }
        /* Folder 0 is the compile's own, which a relative name leaves out. */
        if (folder != 0 && folder < l->dir_count) {
            HeroDwarfCursor dc = hero_dwarf_cursor(d->image.big, &d->image.line, l->dirs, l->program);
            uint64_t unused = 0;
            for (uint64_t i = 0; i <= folder; i++) {
                if (!hero_dwarf_line_entry(d, u, l, &dc, l->dir_formats, l->dir_format_count, &dir, &unused)) return 0;
            }
        }
    } else {
        if (index == 0) return 0;
        HeroDwarfCursor c = hero_dwarf_cursor(d->image.big, &d->image.line, l->files, l->program);
        for (uint64_t i = 1;; i++) {
            name = hero_dwarf_cstr(&c);
            if (name == NULL || name[0] == '\0') return 0;
            folder = hero_dwarf_uleb(&c);
            (void)hero_dwarf_uleb(&c); /* its time */
            (void)hero_dwarf_uleb(&c); /* its length */
            if (c.bad) return 0;
            if (i == index) break;
        }
        if (folder > 0) dir = hero_dwarf_old_dir(d, l, folder - 1);
    }
    if (name == NULL) return 0;
    size_t used = 0;
    if (!hero_dwarf_absolute(name) && dir != NULL && dir[0] != '\0') {
        size_t n = strlen(dir);
        if (n + 1 >= room) return 0;
        memcpy(out, dir, n);
        used = n;
        if (out[used - 1] != '/' && name[0] != '/') out[used++] = '/';
    }
    size_t n = strlen(name);
    if (used + n + 1 > room) return 0;
    memcpy(out + used, name, n + 1);
    return 1;
}

/* The row each of `asks` (sorted by address) falls in, all read in one run
 * of the table's program: of the sequences that end above an address, the
 * one that ends lowest, and in it the last row at or below the address. An
 * address with no such row, where that sequence starts above it or there is
 * none, has none. A sequence whose rows go back down is no sequence the
 * rule can read, and is passed over. 1 read, -1 bad. */
static int hero_dwarf_rows(const HeroDwarf *d, const HeroDwarfLines *l, HeroDwarfAsked **asks, size_t count) {
    const HeroDwarfImage *img = &d->image;
    HeroDwarfCursor c = hero_dwarf_cursor(img->big, &img->line, l->program, l->end);
    HeroDwarfCursor lengths = hero_dwarf_cursor(img->big, &img->line, l->lengths, l->lengths + l->opcode_base - 1);
    HeroDwarfRow fresh = {0, 1, 1, 0}, row = fresh, prev = fresh;
    uint64_t low = 0;
    size_t sequence = 1;
    int started = 0, have_prev = 0, rising = 1;
    for (size_t i = 0; i < count; i++) {
        asks[i]->have_best = 0;
        asks[i]->best_holds = 0;
        asks[i]->candidate_sequence = 0;
    }
    while (!c.bad && c.at < c.end) {
        unsigned op = (unsigned)hero_dwarf_fixed(&c, 1);
        int emit = 0, ended = 0;
        if (op >= l->opcode_base) {
            unsigned adjusted = op - l->opcode_base;
            row.address += (uint64_t)l->min_inst * (adjusted / l->line_range);
            row.line = (uint64_t)((int64_t)row.line + l->line_base + (int64_t)(adjusted % l->line_range));
            emit = 1;
        } else if (op == 0) {
            uint64_t length = hero_dwarf_uleb(&c);
            if (c.bad || length == 0 || length > hero_dwarf_left(&c)) return -1;
            HeroDwarfCursor ext = c;
            ext.end = c.at + (size_t)length;
            c.at = ext.end;
            unsigned sub = (unsigned)hero_dwarf_fixed(&ext, 1);
            if (sub == 1) { /* DW_LNE_end_sequence */
                emit = 1;
                ended = 1;
            } else if (sub == 2) { /* DW_LNE_set_address */
                row.address = hero_dwarf_fixed(&ext, (size_t)(length - 1));
            }
            if (ext.bad) return -1;
        } else {
            switch (op) {
            case 1: emit = 1; break;
            case 2: row.address += (uint64_t)l->min_inst * hero_dwarf_uleb(&c); break;
            case 3: row.line = (uint64_t)((int64_t)row.line + hero_dwarf_sleb(&c)); break;
            case 4: row.file = hero_dwarf_uleb(&c); break;
            case 5: row.column = hero_dwarf_uleb(&c); break;
            case 8: row.address += (uint64_t)l->min_inst * ((255 - l->opcode_base) / l->line_range); break;
            case 9: row.address += hero_dwarf_fixed(&c, 2); break;
            case 12: (void)hero_dwarf_uleb(&c); break;
            case 6:
            case 7:
            case 10:
            case 11: break;
            default: {
                /* An opcode this file does not know, passed over by its
                 * count of LEB128 operands. */
                HeroDwarfCursor at = lengths;
                hero_dwarf_skip(&at, op - 1);
                uint64_t operands = hero_dwarf_fixed(&at, 1);
                if (at.bad) return -1;
                for (uint64_t i = 0; i < operands; i++) (void)hero_dwarf_uleb(&c);
            }
            }
        }
        if (c.bad) return -1;
        if (!emit) continue;
        /* The row before this one holds every address from its own up to
         * this one's, the last of several at one address holding them. */
        if (have_prev && row.address < prev.address) rising = 0;
        if (have_prev && rising && row.address > prev.address) {
            for (size_t i = hero_dwarf_first_at(asks, count, prev.address); i < count && asks[i]->pc < row.address; i++) {
                asks[i]->candidate = prev;
                asks[i]->candidate_sequence = sequence;
            }
        }
        if (!ended) {
            if (!started) {
                started = 1;
                low = row.address;
            }
            prev = row;
            have_prev = 1;
            continue;
        }
        uint64_t high = row.address;
        if (started && rising && low < high) {
            for (size_t i = 0; i < count && asks[i]->pc < high; i++) {
                HeroDwarfAsked *x = asks[i];
                if (!x->have_best || high < x->best_high) {
                    x->have_best = 1;
                    x->best_high = high;
                    x->best_holds = low <= x->pc && x->candidate_sequence == sequence;
                    x->best = x->candidate;
                }
            }
        }
        row = fresh;
        started = 0;
        have_prev = 0;
        rising = 1;
        sequence++;
    }
    return c.bad ? -1 : 1;
}
