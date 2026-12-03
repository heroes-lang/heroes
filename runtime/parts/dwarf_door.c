/* SPDX-FileCopyrightText: 2026 Giuseppe Arici
 * SPDX-License-Identifier: Apache-2.0
 *
 * With the Heroes runtime exception (LICENSE-RUNTIME-EXCEPTION): a program
 * compiled with Heroes carries part of this runtime inside it and owes nothing
 * for doing so. The exception is stated here in prose rather than after a
 * `WITH` in the tag above, because that operator takes an exception from
 * SPDX's own registry and this one is not in it. */

/* parts/dwarf_door.c — the compiler's door to an ELF build's lines (defect
 * 2857; panel 253's R5; `hero_compiler.h`, bound by
 * `compiler/cli/abort_symbolized.hero`).
 *
 * `heroes run` and `heroes test` turn the addresses an aborted program told
 * (`parts/calls.c`) into the calls the build's line tables hold there, every
 * inlined call with its own line. On an ELF platform those tables are the
 * binary's own DWARF, and this door reads them with `parts/dwarf.c`, so no
 * tool beside clang is needed for them: until defect 2857 the compiler asked
 * `llvm-symbolizer` alone there, which a machine may lack. It answers in
 * `llvm-symbolizer --inlines --relativenames --functions=linkage`'s words,
 * which the compiler already reads: per address, per level from the
 * innermost, the function's name on a line and `<file>:<line>:<column>` on
 * the next, `??` and `??:0:0` where nothing is known, and a blank line after
 * each address.
 *
 * It is asked on every platform and answers only for an executable or shared
 * ELF image whose tables it reads: any other file is HERO_OS_FAILED, and the
 * compiler asks the next reader. A level it cannot place says `??`, and the
 * compiler asks the next reader for the whole answer then too. Nothing here
 * runs in a program that aborts: this is the parent's. */

/* A text growing in the runtime's memory. */
typedef struct {
    char *bytes;
    size_t used, room;
} HeroDwarfText;

static void hero_dwarf_put(HeroDwarfText *t, const char *s, size_t n) {
    if (n > t->room - t->used) {
        size_t room = t->room > 0 ? t->room : 4096;
        while (room - t->used < n) room *= 2;
        char *grown = hero_alloc(room);
        if (t->used > 0) memcpy(grown, t->bytes, t->used);
        if (t->bytes != NULL) hero_release(t->bytes);
        t->bytes = grown;
        t->room = room;
    }
    memcpy(t->bytes + t->used, s, n);
    t->used += n;
}

static void hero_dwarf_say(HeroDwarfText *t, const char *s) { hero_dwarf_put(t, s, strlen(s)); }

static void hero_dwarf_decimal(HeroDwarfText *t, uint64_t v) {
    char digits[24];
    size_t n = sizeof digits;
    do {
        digits[--n] = (char)('0' + v % 10);
        v /= 10;
    } while (v > 0);
    hero_dwarf_put(t, digits + n, sizeof digits - n);
}

/* A hexadecimal address from `*at`, `0x` before it or not, past the spaces
 * before it: 1, or 0 where none is left or it is not one. */
static int hero_dwarf_hex(const char **at, uint64_t *out) {
    const char *p = *at;
    while (*p == ' ' || *p == '\n' || *p == '\t') p++;
    if (*p == '\0') return 0;
    if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) p += 2;
    uint64_t v = 0;
    int digits = 0;
    for (;; p++) {
        int d = *p >= '0' && *p <= '9' ? *p - '0' : *p >= 'a' && *p <= 'f' ? *p - 'a' + 10 : *p >= 'A' && *p <= 'F' ? *p - 'A' + 10 : -1;
        if (d < 0) break;
        if (++digits > 16) return 0;
        v = v * 16 + (uint64_t)d;
    }
    if (digits == 0 || (*p != '\0' && *p != ' ' && *p != '\n' && *p != '\t')) return 0;
    *at = p;
    *out = v;
    return 1;
}

/* Whether a unit's own ranges hold `pc`: 1, 0, or -1 where its entry gives
 * none or they cannot be read, and its entries are asked instead. */
static int hero_dwarf_unit_holds(const HeroDwarf *d, const HeroDwarfUnit *u, uint64_t pc) {
    if (!(u->own.low.present && u->own.high.present) && !u->own.ranges.present) return -1;
    return hero_dwarf_holds(d, u, &u->own, pc);
}

/* The line table a unit names, read: 1, or 0 where it names none. */
static int hero_dwarf_unit_lines(const HeroDwarf *d, const HeroDwarfUnit *u, HeroDwarfLines *l) {
    const HeroDwarfValue *v = &u->own.stmt_list;
    if (!v->present || (v->form != HERO_DWARF_FORM_SEC_OFFSET && v->form != HERO_DWARF_FORM_DATA4 && v->form != HERO_DWARF_FORM_DATA8)) {
        return 0;
    }
    return hero_dwarf_lines(d, u, v->value, l);
}

/* `<file>:<line>:<column>` and its newline, `??` for a file not known. */
static void hero_dwarf_place(HeroDwarfText *t, const char *file, uint64_t line, uint64_t column) {
    hero_dwarf_say(t, file != NULL ? file : "??");
    hero_dwarf_say(t, ":");
    hero_dwarf_decimal(t, line);
    hero_dwarf_say(t, ":");
    hero_dwarf_decimal(t, column);
    hero_dwarf_say(t, "\n");
}

/* The level that stands outermost is named by the symbol whose bytes hold
 * `pc` where one does, and where its file is not known, a local symbol's
 * file is said, as `llvm-symbolizer` names them. */
static void hero_dwarf_outermost(const HeroDwarfImage *img, const HeroDwarfSymbol *sym, const char **name, const char **file) {
    if (sym == NULL) return;
    *name = sym->name;
    if (*file == NULL) *file = hero_dwarf_symbol_file(img, sym);
}

/* Each unit's line table, read once where an address needs it. */
typedef struct {
    HeroDwarfLines lines;
    int state; /* 0 unread, 1 read, -1 none */
} HeroDwarfUnitLines;

static const HeroDwarfLines *hero_dwarf_lines_of(const HeroDwarf *d, HeroDwarfUnitLines *all, size_t unit) {
    if (all[unit].state == 0) all[unit].state = hero_dwarf_unit_lines(d, &d->units[unit], &all[unit].lines) ? 1 : -1;
    return all[unit].state == 1 ? &all[unit].lines : NULL;
}

/* The levels of one address, in the words above. Where no entry holds it,
 * one level: its row of the line table of the first unit whose own ranges
 * hold it, named by the symbol table alone. */
static void hero_dwarf_tell(HeroDwarfText *t, const HeroDwarf *d, const HeroDwarfSymbols *symbols, HeroDwarfUnitLines *all,
                            const HeroDwarfAsked *a) {
    const HeroDwarfSymbol *sym = hero_dwarf_symbol(symbols, a->pc);
    int row = a->have_best && a->best_holds;
    char file[4096];
    if (a->levels == 0) {
        const char *name = NULL, *named = NULL;
        uint64_t line = 0, column = 0;
        const HeroDwarfLines *l = a->holder == SIZE_MAX ? NULL : hero_dwarf_lines_of(d, all, a->holder);
        if (l != NULL && row && hero_dwarf_file(d, &d->units[a->holder], l, a->best.file, file, sizeof file)) {
            named = file;
            line = (uint32_t)a->best.line;
            column = (uint16_t)a->best.column;
        }
        hero_dwarf_outermost(&d->image, sym, &name, &named);
        hero_dwarf_say(t, name != NULL ? name : "??");
        hero_dwarf_say(t, "\n");
        hero_dwarf_place(t, named, line, column);
        hero_dwarf_say(t, "\n");
        return;
    }
    const HeroDwarfUnit *in = &d->units[a->unit];
    const HeroDwarfLines *l = hero_dwarf_lines_of(d, all, a->unit);
    for (int i = 0; i < a->levels; i++) {
        const char *name = hero_dwarf_function(d, a->chain[i]), *named = NULL;
        uint64_t line = 0, column = 0;
        if (i == 0) {
            /* The innermost level stands where the line table's row says. */
            if (l != NULL && row && hero_dwarf_file(d, in, l, a->best.file, file, sizeof file)) {
                named = file;
                line = (uint32_t)a->best.line;
                column = (uint16_t)a->best.column;
            }
        } else {
            /* Every other level stands where the level inside it was
             * called. */
            const HeroDwarfUnit *u = NULL;
            HeroDwarfEntry inner;
            uint64_t at = 0;
            if (hero_dwarf_entry_at(d, a->chain[i - 1], &u, &inner)) {
                (void)hero_dwarf_constant(&inner.call_file, &at);
                (void)hero_dwarf_constant(&inner.call_line, &line);
                (void)hero_dwarf_constant(&inner.call_column, &column);
                line = (uint32_t)line;
                column = (uint32_t)column;
                if (l != NULL && hero_dwarf_file(d, in, l, at, file, sizeof file)) named = file;
            }
        }
        if (i == a->levels - 1) hero_dwarf_outermost(&d->image, sym, &name, &named);
        hero_dwarf_say(t, name != NULL ? name : "??");
        hero_dwarf_say(t, "\n");
        hero_dwarf_place(t, named, line, column);
    }
    hero_dwarf_say(t, "\n");
}

static int hero_dwarf_asked_order(const void *a, const void *b) {
    const HeroDwarfAsked *x = *(HeroDwarfAsked *const *)a, *y = *(HeroDwarfAsked *const *)b;
    return x->pc < y->pc ? -1 : x->pc > y->pc ? 1 : x < y ? -1 : x > y ? 1 : 0;
}

/* Every address's entries and row, each unit's entries walked once and each
 * unit's line table run once for all the addresses it answers. An address
 * is the first unit's whose entries hold it, in the units' order; a unit
 * whose walk cannot be read answers none. */
static void hero_dwarf_find(const HeroDwarf *d, HeroDwarfAsked **sorted, size_t count, HeroDwarfUnitLines *all) {
    HeroDwarfAsked **pending = hero_alloc(count * sizeof *pending);
    for (size_t ui = 0; ui < d->count; ui++) {
        const HeroDwarfUnit *u = &d->units[ui];
        if (!u->usable) continue;
        size_t k = 0;
        for (size_t i = 0; i < count; i++) {
            HeroDwarfAsked *a = sorted[i];
            if (a->levels > 0) continue;
            int holds = hero_dwarf_unit_holds(d, u, a->pc);
            if (holds == 1 && a->holder == SIZE_MAX) a->holder = ui;
            if (holds != 0) pending[k++] = a;
        }
        if (k == 0) continue;
        int walked = hero_dwarf_walk(d, u, pending, k);
        for (size_t i = 0; i < k; i++) {
            if (pending[i]->levels == 0) continue;
            if (walked == 1) {
                pending[i]->unit = ui;
                continue;
            }
            hero_release(pending[i]->chain);
            pending[i]->chain = NULL;
            pending[i]->levels = 0;
        }
    }
    /* Each unit's table run once, for the addresses it answers. */
    for (size_t ui = 0; ui < d->count; ui++) {
        size_t k = 0;
        for (size_t i = 0; i < count; i++) {
            HeroDwarfAsked *a = sorted[i];
            if ((a->levels > 0 ? a->unit : a->holder) == ui) pending[k++] = a;
        }
        if (k == 0) continue;
        const HeroDwarfLines *l = hero_dwarf_lines_of(d, all, ui);
        if (l == NULL || hero_dwarf_rows(d, l, pending, k) != 1) {
            for (size_t i = 0; i < k; i++) pending[i]->have_best = 0;
        }
    }
    hero_release(pending);
}

HeroStr hero_dwarf_symbolized(const char *binary, const char *addresses, int64_t *status) {
    *status = HERO_OS_FAILED;
    /* The addresses first, all of them or none. */
    size_t count = 0, room = 0;
    HeroDwarfAsked *asks = NULL;
    const char *at = addresses;
    uint64_t pc = 0;
    while (hero_dwarf_hex(&at, &pc)) {
        if (count == room) {
            room = room == 0 ? 64 : room * 2;
            HeroDwarfAsked *grown = hero_alloc(room * sizeof *grown);
            if (count > 0) memcpy(grown, asks, count * sizeof *grown);
            if (asks != NULL) hero_release(asks);
            asks = grown;
        }
        HeroDwarfAsked *a = &asks[count++];
        memset(a, 0, sizeof *a);
        a->pc = pc;
        a->unit = SIZE_MAX;
        a->holder = SIZE_MAX;
    }
    while (*at == ' ' || *at == '\n' || *at == '\t') at++;
    if (count == 0 || *at != '\0') {
        if (asks != NULL) hero_release(asks);
        return hero_str_from_bytes("", 0);
    }
    int64_t got = 0, why = 0;
    char *bytes = hero_file_bytes(binary, &got, &why);
    HeroDwarf d;
    memset(&d, 0, sizeof d);
    HeroDwarfSymbols symbols = {NULL, 0};
    HeroDwarfText t = {NULL, 0, 0};
    if (bytes != NULL && got > 0 && hero_dwarf_open(&d.image, (const unsigned char *)bytes, (size_t)got) && hero_dwarf_units(&d)) {
        hero_dwarf_symbols(&d.image, &symbols);
        HeroDwarfAsked **sorted = hero_alloc(count * sizeof *sorted);
        for (size_t i = 0; i < count; i++) sorted[i] = &asks[i];
        qsort(sorted, count, sizeof *sorted, hero_dwarf_asked_order);
        HeroDwarfUnitLines *all = hero_alloc((d.count > 0 ? d.count : 1) * sizeof *all);
        memset(all, 0, (d.count > 0 ? d.count : 1) * sizeof *all);
        hero_dwarf_find(&d, sorted, count, all);
        for (size_t i = 0; i < count; i++) hero_dwarf_tell(&t, &d, &symbols, all, &asks[i]);
        if (hero_utf8_valid(t.bytes, (int64_t)t.used)) *status = HERO_OS_OK;
        hero_release(all);
        hero_release(sorted);
    }
    for (size_t i = 0; i < count; i++) {
        if (asks[i].chain != NULL) hero_release(asks[i].chain);
    }
    hero_release(asks);
    hero_dwarf_symbols_close(&symbols);
    hero_dwarf_close(&d);
    if (bytes != NULL) hero_release(bytes);
    HeroStr out = *status == HERO_OS_OK ? hero_str_from_bytes(t.bytes, (int64_t)t.used) : hero_str_from_bytes("", 0);
    if (t.bytes != NULL) hero_release(t.bytes);
    return out;
}
