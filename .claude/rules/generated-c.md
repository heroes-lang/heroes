---
paths:
  - "compiler/emit/**"
  - "compiler/ir/**"
  - "runtime/**"
  - "seed/**"
  - "tests/emission/**"
---

# Generated C

Home of CLAUDE.md § 7 since 2026-09-07. What each rule cost to learn is in
`docs/records/contract/case-law.md`; the entries are cited as `CL-NNN`.

## The shape of the file

C11. `int64_t`, `double`, `_Bool`. `#include "heroes_runtime.h"`, so clang
type-checks every runtime call, and one `_Static_assert` on
`HERO_RUNTIME_ABI`.

**After its groups the unit writes no word a group's header may define with
another meaning**, but the names the program binds (defect
d-lane-macro-members2-1, 2026-11-25; until then `bool`, `NULL`, `INT64_C`
and a runtime struct's members by name): a runtime struct's member is read
at its offset, an enumeration constant of `heroes_runtime.h` computed before
every group's header, by a macro of the runtime's form (`HERO_DESC_EQ`,
`HERO_THREAD_BOX_ARG`, `HERO_PLACE_PATH`), a
failure's by `hero_code` and `hero_msg`; a macro of C's library is spelled in
a form C reserves, `_Bool`, `((void *)0)`, `(-__INT64_MAX__ - 1)`,
`__builtin_huge_val()`, and a float's `%` is the runtime's `hero_f64_rem`
(below); and the integer types keep their
names, which a debugger shows, a header defining one as a macro refused where
the program binds it (`emit/library_types.hero`). **And a name the program
binds means there what its header made it, whatever the C library read after
the groups defines** (defect d-lane-macro-members3-1, 2026-11-25; until then
only the guard's list was): every bound name is saved around
`heroes_standard.h` and given back after it, undefined there unless C
reserves it, which the library reads as clang predefined it
(`macro_guard.read_after`), and so is every name a bound macro reaches that
the guard's close leaves (`cli/bound_kept.hero`). **And a header correct for
its own users is never refused for a word of the library it defines, the
program binding it or not** (defect d-lane-macro-members4-1, 2026-11-25;
until then `#define y1 5` rewrote `<math.h>`'s declaration): every name a
group's header defines that the library, read as this build's clang reads
it, writes or reads in a file it enters is saved around it where the unit
defines it and given back after (`cli/library_saved.hero`), read from the
library itself and never from a list a new SDK leaves behind. **But only
where the library writes otherwise with it** (defect d-lane-ci14-triage-1,
2026-11-30): the library read again with the names left defined, what it
writes past the mark compared, its text, its files and its other macros. Until
then a name it only named, in a skipped branch or a file entered again for
its lines past its guard, was saved too, and a group binding a header of the
platform's own C library wrote that platform's names into a unit otherwise
one text, `RSIZE_MAX` and `SIZE_MAX` on Windows and the SDK's
`MAC_OS_VERSION_*` on Darwin.

**What that stamp catches is a header from another compiler, and not a decoy**
(CL-007). A decoy `runtime/` that copies the number passes; what protects a
build against one is the **cache key**, which covers the whole runtime's
contents. The stamp's job is version skew, and it is **not** extended to cover
behaviour.

`#line` when an instruction's line differs from the **current effective line**
(`#line N` anchors the *next* line), restored to the generated file around
synthetic code, and the restore carries the printer's own output line count.
Emitter debugging is the test helper's job: `--no-line` is refused by the
stopping rule in `.claude/rules/cli-surface.md` (panels 016, 020).
**A re-anchoring line joins its anchor, and a name is written where it changes**
(panel 219's R1, ratified 2026-10-17; design.md §3.1): a restore that would
re-anchor the very line the previous C line sits on is not written, its C line
joined onto that one (`emit/line_join.hero`), never onto a directive, a
preprocessor line, a blank line, a line holding a newline or a `//`; and a
`#line` names its file only where the file clang presumes changes, `#line N`
alone elsewhere (`emit/line_name.hero`). The line table is the same at every
address. What an author sees move: clang's C column and its quoted excerpt on
the exit-2 path, the whole Heroes line's C, and C-line coverage by hand.

One `goto` and label per basic block, explicit entry `goto bb0`, a label **only
where an edge targets it**, all locals hoisted to the prologue, and a
unit-typed temporary never declared at all (`void t0;` is a hard error). An `@`
parameter is a pointer parameter and the body reaches the caller's place through
it, `(*p_l)`, so §4.8's copy-out writes no C (design.md §3.1, panel 196's R1).
Every temporary and every slot the lowering invented is declared `HERO_NODEBUG`
(`nodebug`, defined in the unit's own preamble, so the runtime's ABI does not
move), and so is every C local the emitter declares inside a body: a stopped
frame lists the author's bindings alone, and a hidden slot has no debug entry
to show a wrong value with (panel 213's R1).
`hero_unreachable()` at every type-system-proven-unreachable point. The emitted
C never mentions the output path.

## Arithmetic and memory

Arithmetic aborts via `__builtin_*_overflow`, never C undefined behaviour, and
`%` is guarded like `/`, because `INT64_MIN % -1` does not trap on arm64.
**A unit calls no function of a library a program's link does not carry**
(defect d-lane-macro-members4-2, 2026-11-25): a float's `%` is the runtime's
`hero_f64_rem`, C's `fmod` computed exactly and its bit for bit, since clang
lowers `__builtin_fmod` to a call to `fmod` and glibc keeps that in libm,
which a program names with `link "m"`. Every other call the unit writes is
the runtime's, a function the program binds and links itself, or a builtin
clang compiles to instructions or to libc's `memcpy`, `memmove`, `memset` and
`strlen` (the emitter's literals, read that day); in the Linux arm64 image
each blessed emission's object, at -O0 and -O2, needed no other name than
those, the runtime's object, the layer's members and what libc, ld.so,
libc_nonshared, libgcc and libgcc_s define, but `fmod` until then.
Every `int` literal is cast to its width's type by clang's own name,
`((__INT64_TYPE__)n)`, `U` on an unsigned one past the signed top; it was
`INT64_C(n)` until 2026-11-25 (above).

**A refcounted slot is the one exception to the no-initialisation rule**:
zero-initialised so cleanup is unconditional, with `ptr == NULL` as the
non-value every runtime entry point rejects (panel 021).

A generated `eq` or `hash` walks **fields, never bytes**, because padding makes
two equal records hash differently and silently.

**And C never reads a group record's padding as it was left** (panel 215's
R1, ratified 2026-10-16): before each `extern` call, the bytes no C member
holds in every group record the call lends through `@`, or read-only through
`lent` since panel 217's R3 (2026-10-18, the emission of
`run/lent-a-record-is-read-by-c-through-const`), a whole cell, a field, an
element, an `@` or `lent` parameter handed on and the elements of an array's
buffer, are written zero in place, never a byte a member holds and never
inside a union (`emit/padding.hero`). Every span is clang's `offsetof` and
`sizeof` of a member, in a table each unit writes once, a member's own name
guarded from the header's macros; the gaps are found once, before `main`, and a
lend only writes them. Measured before it on Linux x86-64 at
`-O0`: two records `==` called equal reached C with seven bytes of a dirtied
stack each (`run/ffi-the-padding-c-reads-is-zero`). What it does not
promise: the bits a bit-field's byte holds beside it (defect 2099), and five
shapes read and not yet run (issue 2100). `hash` is never null.

**And the bits beside a named bit-field, since panel 223** (ratified 2026-10-17, defect 2099):
at both of R1's sites, before each lend and after each store of a whole group record (defect
2112), in each byte a named bit-field shares with bits no named bit-field holds, those bits are
cleared by `__atomic_fetch_and` through `volatile unsigned char *` (`hero_pad_clear`). **Which
bytes a named bit-field reaches, and which of their bits it holds, is C's answer, never a number of
the machine that wrote the C** (defect 2383, 2026-11-09): once before `main` the unit's constructor
writes each named bit-field of a zeroed record zero and then runs `--` on it, its name guarded
(`padding_tables.all_set`; zero first since defect 2385, so two arms of a union over the same bits
never read each other's), and `hero_pad_bits` reads that object in one pass into the gaps and the
masks. The table holds members alone, `offsetof` and `sizeof`, so the emitted C is one text on
every target and no byte order is assumed; until then a bit-field's byte was written from the
layout dump, `(0) + 1` under the Itanium layout where the MSVC one gives `(0) + 4`.
`hero_pad_masks`, the entry point before it, stays for the C an older compiler wrote. A record
holding a `const` bit-field gets no table, and no program holds one: C assigns no struct with a
`const` member (`ffi_const_field`). What stays, said: an atomic `and` beside C's own plain
write to the same byte is a data race by C11's letter, measured to lose nothing on three legs
where a plain read-modify-write lost thousands; R1's zeroing write already lands inside a bit-field's access unit on the MSVC target
and, for a byte only an unnamed bit-field holds, on all four legs, changing no member; and a
library version that adds a bit-field where the binding's header had padding has those bits
cleared. Copy on
write is **one unshare per step** of a mutated place: one at the primitive lets
a nested store alias, measured, with every instrument in this project reporting
success (panel 022).

## Names

Every name goes through the mangler, `h_<module>_<name>[_<typehash>]`, and that
includes fields, variant cases and labels. The module component is sanitised to
`[A-Za-z0-9]` so the first `_` ends it. `extern` FFI names pass through
unmangled by design.

**One exception, and it is the mirror of the rule** (panel 038, ratified
2026-08-12): an `extern constant`'s accessor **is** mangled, because unmangled
`int64_t SQLITE_OK(void) { return SQLITE_OK; }` has the macro eat its own
definition. A linker name must survive the mangler; a preprocessor name must
never appear outside the accessor's body.

## Flags, and the verdict on a clang failure

**The compile-flag list is `compiler/cli/flags.hero`, in `flags()`, and this
file states no count and no copy of it** (CL-030: that one sentence has been
wrong three times, twice by pointing at a tree nobody builds and once by
carrying a count in prose). `-std=gnu11` is named and not inherited (CL-013).

**The debug word is not in that list: it is the level's**, `flags.debug_words`,
`-g` at `-O0` and `-gline-tables-only` at `-O2`, and `flags.level_words` hands
the list, the level, its debug word and the sanitizers alike to a unit's
compile and its probes (`compiling.unit_words`), the runtime's object, the
identity probe and the link, so no word reaches one of them and not the others;
`toolchain.build_words` names the debug word in the runtime's key (panel 197,
ratified 2026-10-07).

A clang failure is exit 2 and says the **compiler** is wrong, with one named
class of exception that belongs to the author's own `extern`:
`.claude/rules/c-boundary.md` has it.

## The instrument

**The double-emit determinism test stays green at all times.** It is the
`determinism` suite of the net, and a byte of difference between two emissions
of the same input is a failure whatever else passes.

**The blessed emissions pin every byte but the unit's two lines about the
compiler** (lane emitstamp, 2026-11-29): the stamp's release and the sources
line's key are placeholders in `tests/emission/` and `tests/golden/emit/`,
rendered with the compiler's `--version` and the key its emission writes
before the whole file is compared, so a release or a change of `runtime/`
moves no blessed file; a stamp or sources line missing, moved or out of its
form is a failure of its own. Home: `tests/harness/emission_template.hero`.
