# Panel 268: a program's own C shim is a header of its own, compiled in every unit that reads it, and a door holds no state of its own

**Resolution adopted: `retro-record` in its first half, provisional in its second.** Soundness lane: the
compiler-engineer and the ffi-pragmatist, and the completeness critic twice (on the briefs, `critic-briefs.md`,
then on the reports, `critic-reports.md`). **`retro-record`**: on 2026-12-07 the author answered *7d* to decision
3169, route (c), a shim being a header of the program's own whose `static inline` functions the program's unit
compiles, a C++ library staying out of reach until a program the chain owes needs one, with a `compile` clause the
candidate then (`docs/roadmap/milestones/M-homed-issues.md:172-175`); that is not put to the author again.
**Provisional in its second half**: the author ruled the route, not the words design.md gives it nor what the
sitting found the route needs (R2 to R6), which the coordinator adopted on the seats' conditions, each of them the
author's to turn. Convened by the coordinator of the session applying the author's answers of 2026-12-07, on
M-homed-issues. Briefs: `docs/panel/268-briefs/` (written that afternoon, repaired on the critic's first reading,
whose eleven *must repair* findings were all taken, last written at 16:54 by `stat`, the seats launched minutes after); reports:
`docs/panel/268-reports/`; evidence: `268-reports/evidence.tar.xz` and `evidence.md`. Synthesis written by the
coordinator from 17:46 (`date`).

**The lane, and what it gave up.** No route on the table writes a token of `spec/heroes-spec.md`, and the adopted
one writes none, so the soundness lane sat. Given up: the spec-warden's count (nothing to count), the historian's
precedent (none was sought, so this sitting's decision carries no `## Prior art`), and the llm-ergonomist's blind
reading, which this sitting has a question for and did not ask: whether a model writing a program with a stateful
door names its header from each module that calls it. The ffi-pragmatist's reading is that it does (*neither route
is reachable by the program a model writes first*); that question goes to the full sitting defect 3175's refusal
owes (R6).

**The ground** is the tree at `6b1962506f2b63da42a59d1303e052550b22e2f4`, each seat in a detached worktree of its own
under `.claude/worktrees/`, each building stage 2 from the seed (`sources 707cc79a163d36d5` in all three folders).
**No duration below is a measurement.**

## The proposal, as put to the seats

> **A shim is a header of the program's own**: `static inline` functions taking scalars, opaque pointers and the
> program's records by pointer, compiled with every unit that reads the header (the unit of the module whose
> `extern` group names it, and each unit that spells one of that group's records), under that unit's flags and
> checks. No `.c` file, no `heroes cc`, no `compile` clause. A C++ library is reachable through a C API it ships;
> one with none stays out of reach until a program the chain owes needs it, and a `compile "shim.c"` clause on a
> group's head line (panel 036's P2) is the candidate then.

with a draft door over `sqlite3_mprintf` as design.md's example, and the brief's note that whether the sentence was
true of the compiler was part of each seat's question.

## What the sitting found

1. **The route is the tree's practice, and nearly every shape needs no door.** 2 of the 2 headers under
   `examples/` and 728 of the 1,104 under `tests/golden/` hold a `static inline` door; no `.c`, `.cpp`, `.cc` or
   `.cxx` file is tracked under the three program trees (the briefs' commands). The ffi-pragmatist bound **24 struct
   shapes through an ordinary group with no door**: raylib 6.2's records in and out by value (304 bytes of nested
   arrays among them), libc's `div`, `inet_ntoa`, `uname` and `stat`, padded, union, nested, array, one-field,
   packed, bit-field and flexible-array records, and callbacks receiving a record or a union by value. Only an
   argument past a `...` (`ffi_call_shape`) and a `_Generic` or function-like macro (`ffi_macro_name`) needed one
   (its Q1). The paragraph design.md gives the old `.c` shim, *this solves struct-passing-by-value, out-parameters,
   and callbacks in one place*, is therefore false of today's compiler.
2. **An object of static storage a header defines is one object per unit that reads it**, found by both seats
   independently and re-run by the critic with its own compiler: two modules reaching `st.h`, one writing `42`
   through its door and the other reading through its own, print `0` and `4` for `42` and `6` under `build`, `run`,
   `-O2` and `--sanitize`, exit 0, no word; `test` fails its own assert; the same inside a function, with
   `_Thread_local`, and with the header reached by a record or by another header's `#include`;
   `examples/gallery/13-lease.h`'s shape dies on a null read, exit 134; two units' `static const` objects compare
   unequal by address (`k-ident`). `examples/gallery/13-lease.hero` is safe today only because it has one module.
   **`--emit-c`'s one file holds one copy** and prints `42` and `6`: it is another program, passed both where
   `cli/one_file.hero` asks nothing (*the units' program by construction*, `:12-15`) and where it asks (the critic,
   finding 12: that branch compares bound names, never the object a body reaches). Panel 202's checks pass it by
   ruling (`cli/two_ways.hero:12-14`, C1) and by reach (`cli/defined_twice.hero:17-23`, C2, which leaves `static`
   objects out and reads only the top level). Defect 3175.
3. **The census: 0 tracked programs hold two live copies today**, over 108 root builds, the critic's union of the
   two seats' root lists (finding 4); `releaser108` and `structtag` read such a header from two units with one live
   copy each, and are correct. The ffi-pragmatist's *6* counted pairs of modules naming a header in source, five of
   whose programs are refused today for other reasons, its script not on disk (findings 4, 6, 14).
4. **One shared object needs no `.c` file**, two routes built: the stateful header named by one module, the others
   calling its doors through that module's functions (the ffi-pragmatist's `q2c`, prints `3 3`); or the object
   declared `extern` in one header and defined in a second **read by one unit alone** (the compiler-engineer's `q2e`,
   `42 42 7`; the ffi-pragmatist's split, `3`), the critic's wording, since a third module spelling a record of the
   defining header's group puts the definition in a second unit, which `ffi_defined_twice` then refuses, loudly
   (finding 7). The second route is the one `ffi_missing_link`'s note already drafts. Route (b) is not needed for
   state.
5. **A door's name can take another's calls** (the compiler-engineer's Q3, widened by the critic, finding 10): a door
   `static inline` named `h_other_f`, the emitter's C name of module `other`'s function `f`, takes `main`'s call of
   `other.f()` (prints `666`, exit 0); a door's `static inline double sqrt` takes a later group's binding of `sqrt`
   (`666.0`), its C reduction silent under `-Weverything -Werror` on the three targets; the groups the other way round
   are refused, and the refusal's note asks for the order that prints `666.0`. One mechanism, C11 6.2.2p4, the
   linkage twin of defect 2056. Defect 3177. Runtime names and names a unit defines are already refused (both
   seats).
6. **Three more shapes the route reaches**, from the critic's own probes (findings 8, 9, 11): `ffi_defined_twice`'s
   note drafts the silent program for a function holding a static object and tells a reached header to be bound from
   one module when it already is (defect 3176, three cases across both reports); an external `putchar` a door's
   header defines replaces the C library's for the whole program, the output losing its newlines (defect 3178); a
   header's `constructor` runs once per reading unit, three times in `k-ctor` (defect 3179).
7. **A door is the unit's own C, for better and for worse** (the ffi-pragmatist's Q7): `--sanitize` judges a door's
   overflow at `-O0` as the program's own, `leaks --atExit` finds its leak at `-O0`, and at `-O2` ASan misses both
   overflows, UBSan reports and goes on to exit 0, and the leak is optimised away. Two silences: C's stack protector
   (exit 134, nothing printed) and a write into read-only memory (`k-constcast`, exit 138, nothing printed), where the
   runtime names a null read and a SIGTRAP. Defect 3180.
8. **C++**: snappy round-trips through its own C API, `snappy-c.h`, with an ordinary group; a C++-only header of the
   program's own is refused honestly (`ffi_header_refused`, *unknown type name 'namespace'*); snappy's C++ header is
   told `ffi_missing_header` for `<string>` with a note to install the development files, which cannot work (defect
   3181).
9. **`extern "shim.c"` builds** (the ffi-pragmatist's Q6, re-run by the critic): a `.c` file named as a group's header
   is included into the naming module's unit and compiled there. *No `.c` file* is a convention the compiler does not
   hold; what it does is compile nothing apart from a unit, whatever the file's suffix.
10. **Packages** (the compiler-engineer's Q5, the critic's finding 20): a fetched package's unit keeps the program's
   level, sanitizers and runtime and takes its own search path and root (`cli/compiling.hero:151-161`, `of_package`);
   27 headers of fetched packages run inside golden programs, 13 holding `static inline` (`git ls-files tests/golden |
   grep -E 'heroes\.packages/.*\.h$'`). design.md line 594's *no package ships C of its own* is narrower than the
   sitting it cites, panel 234, whose own sentence is *no package ships **platform** C of its own* and whose R8 gives a
   package a `static inline` rename in a header of its own.
11. **Warnings** (the compiler-engineer's Q8): an unused plain `static` function stays silent, which is right; four of
   `-Wall`'s members pass silently inside a door, `if (r = n)`, a misleading indentation, `n = n;` and `n == 3;`, which
   no tracked header and no Homebrew header that compiles alone draws (defect 3183).
   **Corrected 2026-12-08** (lane b-tail, defect 3183's repair): the Homebrew half was never measured. The seat's
   `lib_census.sh` compiled each header under `-w` before the four groups, and clang's `-w` turns every warning off
   whatever follows it, so its *150 compile alone, 0 warn* read 0 by construction (a file holding all three shapes
   reads no warning under `-w -Wparentheses -Wself-assign -Wunused-value` and three without the `-w`). Re-run in the
   region's shape on this Mac, the 2,392 headers `find -L /opt/homebrew/include -maxdepth 2 -name '*.h'` lists: 1,060
   compile today, and with every `-Wall` word made an error only two of them move, `jq.h` and `jv.h`, each by
   `-Wunused-function`; none trips one of the four. The tracked half (`wall_census.tsv`, `-Wall` with no `-w`) stands.
12. **The example**: the draft door over `sqlite3_mprintf` builds and prints `'it''s'`; its comment's *NULL as NULL*
   describes an arm no Heroes value reaches (a literal `nullptr` panics at the call, defect 3182), and its result is
   held by `owned sqlite3_free`, which needs `sqlite3_free` bound. The ffi-pragmatist's corrected text is R4's.

## Verdicts

| seat | verdict on the adopted route | section | cost · delta | prediction | condition |
|---|---|---|---|---|---|
| compiler-engineer | **adopt with conditions (an objection), no veto**; a veto if the draft landed as written and nothing were filed | §4.19, §1.12; §1.1, §1.7 not reached | R1 adds **zero lines** of `compiler/`; the refusal of the per-unit class about 250 lines, one new module and a few touched (unbuilt, an inference) | P1 | the sentence corrected (reach, *group records*, a door holds no state, the shared-object route); the per-unit class filed `blocking`; *by construction* out of `cli/one_file.hero` and design.md; the capture and C2's note filed; line 594 amended |
| ffi-pragmatist | **adopt with conditions**; **a veto on §1.12** if the text landed without the two-copy class filed `blocking` | §4.19 (3156-3186), §1.12, §1.11 | the example's header 8 lines and its binding 3 (`wc -l` of `p268/final/`) | P2, P3 | the class filed `blocking` and `ffi_one_file` repaired; C2's note repaired; design.md says static storage is per unit and *No `.c` file* a convention; its corrected example; 3172-3176 struck and 526-527, 3153-3154, 3186 and `README.md:179` amended; two `adjacent` filings |
| completeness critic | no verdict; 11 *must repair* findings on the briefs, 22 findings on the reports | | | | the refusal keyed by declaration over static and thread storage, asking liveness at `-O0`; route (i) worded *read by one unit alone*; the capture, load-time code and the two runtime silences filed |

Both conditional vetoes are met: defect 3175 is filed `blocking` before the text lands (R6), and the sentence is
corrected (R1, R2).

## The resolution adopted

### R1 (`retro-record`, the author's *7d*). design.md §4.19's *undecided* gives way to route (c)

§4.19's paragraph *For C++ and awkward struct-passing, write a thin C shim*, its `sqlite_shim.c` example and the
paragraph after it are replaced by the text below, assembled from the compiler-engineer's reach clause and the
ffi-pragmatist's suffix clause with the critic's corrections (findings 20 to 22), and FFI point 2 says the same in
brief:

> **A shim is a header of the program's own**: its `static inline` functions, its *doors*, take and answer scalars,
> pointers and the header's own structs, by value or by pointer, for what no group binds: an argument past a `...`,
> a function-like or `_Generic` macro, a name Heroes reserves. A record by value in or out, a union, a nested,
> packed or bit-field record and a callback receiving a record bind through an ordinary group and need none. The
> header's text is compiled into every unit whose C reads it: the unit of each module whose `extern` group names it
> or names a header that includes it, and each unit whose C names one of its groups' records, a module that only
> passes such a record along among them; each under its unit's words and the region a header's code is held to (a
> fetched package's unit with the package's own search path), so `--sanitize` and `leaks --atExit` judge a door as
> the program's own C, at `-O0`. Nothing is compiled apart from a unit, whatever the file's suffix: no `heroes cc`,
> no `compile` clause.

A C++ library is reachable through a C API it ships, bound like any C library; one with none stays out of reach until
a program the chain owes needs it, and a `compile` clause on a group's head line naming a C++ file (panel 036's P2) is
the candidate then. `a va_list`, in the ffi-pragmatist's list of what a door is for, is left out: unrun (finding 21).

### R2. A door holds no state of its own

> Every object of static or thread storage a header defines, at file scope or inside a function, `const` or not, is
> one object in each unit that reads the header, and so is every function it runs at load: a value one module's door
> writes is not the value another module's door reads, and the compiler does not yet refuse it (defect 3175). State
> a door needs lives in the program and is handed to it by pointer, or in a header one module's group alone names,
> the other modules calling its doors through that module's functions, or in one object a header declares `extern`
> and a second header defines, which one unit alone reads.

### R3. A door's names are its own

> A door defines no name the unit declares or binds elsewhere, no other module's function and no function a later
> group binds, and no external name the C library or the runtime defines: a `static` definition takes the calls of a
> later declaration of its name (defect 3177), and an external one replaces the library's for the whole program
> (defect 3178).

### R4. The example is the ffi-pragmatist's, built and run as written

`p268/final/` in the evidence: build 0, prints `SELECT * FROM t WHERE name = 'it''s'`, exit 0, at `-O0`, `-O2` and
under `--sanitize`; `leaks --atExit` on the `-O0` binary, 0 leaks; the `.hero` canonical.

```c
/* sql_quote.h, beside the module whose group names it. sqlite3_mprintf is
 * variadic, so no group binds it: this door fixes its prototype and writes
 * its format as a literal. "%Q" is the text as an SQL literal, each ' doubled;
 * the result is SQLite's to free, NULL when it cannot allocate. */
#include <sqlite3.h>
static inline char *sql_quote(const char *text) {
    return sqlite3_mprintf("%Q", text);
}
```

```
extern "sql_quote.h" link "sqlite3"
    function sql_quote(text: cstr lent) -> cstr owned sqlite3_free
    function sqlite3_free(p: ptr)
```

Neither `sqlite3_open`, which `examples/sqlite/main.hero:67` binds directly, nor the runtime's `hero_` prefix.

### R5. The sentences the change makes false are amended in the same commit

design.md 526-527 (*reachable only through a C shim you write yourself*), 3153-3154 (*C++ libraries are still
reachable only through a shim*), the paragraph after the example (struck, R1 saying what a door is for), 3186 (*free
it explicitly through a shim function*), 2990-2991 (*a build whose units spell no other module's group record asks
clang nothing more*, which stands as what the compiler does, followed by why it is not therefore one program with its
one file), line 594 (*no package ships C of its own* becomes *platform C*, panel 234's own word, with a package's
door compiled as a program's), and `README.md:179` (*an FFI that binds raylib, SDL, SQLite and curl with no shim*,
while `examples/curl/curl_bound.h` is a door). Each amendment says what it read until 2026-12-07. design.md 3222-3230,
which the ffi-pragmatist asked about, is not amended: its *SQLite needs no shim* stays true, and the paragraph below it
already corrects that passage's expired sentences.

### R6. The filings, by class

| defect | class | what |
|---|---|---|
| 3175 | blocking | an object of static storage is one per reading unit; `--emit-c`'s one file holds one |
| 3176 | blocking | `ffi_defined_twice`'s note drafts the silent program and misnames a reached header |
| 3177 | blocking | a door's `static` definition takes a later declaration's calls (`h_other_f`, `sqrt`) |
| 3178 | blocking | a door's external `putchar` replaces the C library's for the whole program |
| 3179 | blocking | a header's `constructor` runs once per reading unit |
| 3180 | blocking | C's stack protector and a SIGBUS end a run with no word |
| 3181 | blocking | a C++ header's `<string>` told *install the development files* |
| 3182 | adjacent | a literal `nullptr` at a `cstr` parameter panics at run time, `check` silent |
| 3183 | improvement | four `-Wall` members silent inside a door |

**Defect 3175's refusal** is keyed by **declaration**, never by name (the critic's `k-samename`), over **static and
thread** storage, asking what two units' `-O0` code holds (the compiler-engineer's instrument: the build's `-O0`
words already carry `-g`, so the IR names each object's file and line), which refuses none of the 108 root builds and
follows function pointers held in `const` tables for free. It is a new diagnostic, so it is a full sitting's (CLAUDE.md
§ 4), which that defect's lane convenes, with the blind question of § The lane above. Defect 3181's class is the
coordinator's: the ffi-pragmatist proposed `adjacent`, and the class list reads a false message as `blocking`.
Task 2264 (the `h_` prefix refused in a program's own C, M-promised-surface) closes 3177's first case alone, and
3177 names it.

## Not adopted

- **The ffi-pragmatist's predicate for the refusal**, reach of the object by the bound bodies of two modules: it
  refuses `releaser108`, which builds and is correct, and the critic's `k-uncalled`, a correct program, which that
  seat's own condition reads as `blocking`; and as worded it misses `_Thread_local` (finding 5).
- **The compiler-engineer's *a fetched package's unit under the package's***: half true, the unit keeps the program's
  words and takes only its own search path (finding 20); R1 says so.
- **`a va_list`** among a door's uses: unrun (finding 21).
- **Route (b) for state**: not needed, two routes built (finding 4 above).
- **The four `-Wall` members held errors in a door**: a change to what the compiler refuses, a full sitting's; filed
  as defect 3183, `improvement`.

## Disagreements, stated plainly

- **The census**, 6 against 0: settled by the critic's builds. 0 programs hold two live copies; the 6 were pairs of
  modules naming a header in source.
- **The refusal's predicate**: settled against the ffi-pragmatist's, on two correct programs it refuses.
- **The C++ note's class**: `adjacent` by its finder, `blocking` by the coordinator, on the class list's words.
- **Whether the reached shape is harmless**: the ffi-pragmatist said a record-reached unit's copy is dead (true of an
  object, by `nm`); the critic's `k-ctor` runs a constructor there too, so it is not harmless for load-time code.

## What a veto would compel

Landing R1's text without defect 3175 filed `blocking` (the ffi-pragmatist, §1.12), or the draft sentence as written
with nothing filed (the compiler-engineer). Neither is what lands.

## The conservative resolution

Decision 3169's first application: leave design.md's *undecided* with the falsifier written, change no file and close
the task. The author chose to write the route; and the sitting's findings make the written route the safer of the two,
since design.md already prescribes a header door in four places (lines 655, 2767, 2817, 4131) without the state rule or
the name rule, and the conservative route would leave them so.

## Found beside, for the coordinator

- Whether `--sanitize` should carry `-fno-sanitize-recover=undefined`: at `-O2` UBSan reports and the run exits 0, for
  the program's own C as for a door's (the ffi-pragmatist's Q7). A question, not filed: `.claude/rules/c-boundary.md`
  judges a door's bugs at `-O0`.
- Numbers corrected by the critic: the ffi-pragmatist's *about 330 packages* is 507 by `pkg-config --list-all | wc -l`;
  the compiler-engineer's route (b) counts, *27 files* is 28 by its own grep and *39 files* has no command, 36 by the
  critic's (finding 16).

## What is open and unrun

- Every Linux and Windows run of `q2a`, `q3c`, `k-sqrt`, `k-putchar` and `k-ctor`, and the weak merge on ELF and
  `lld-link` (only C reductions exist for `k-sqrt`); each is a case of its defect, which the CI's legs run.
- Whether `--emit-c`'s asked branch ran for `q2b`: read from the code, not observed (finding 12).
- A `va_list` door, and whether it can hold its Heroes callback outside the per-unit class.
- The per-unit class in a package's two modules: asserted by the compiler-engineer, not built.
- The cost of 3175's refusal (about 250 lines) and of 3177's probe (60 to 100): estimates, nothing built.
- Whether `static char *const` and `__attribute__((used))` objects belong inside 3175's refusal.

## Predictions to score

- **P1** (compiler-engineer): the refusal that closes defect 3175 lands in at most 300 code lines of `compiler/`, in
  one new module plus at most four touched, and refuses 0 of the 41 tracked multi-module programs that build today,
  while `q2a` exits 1. Scored at the commit that closes 3175, by re-running the seat's `tmp/census_all.sh` (in the
  evidence).
- **P2** (ffi-pragmatist): when `rebel/library` first ships a `.h` (it ships none today), every `static inline`
  function in it is for a variadic, a macro, a `va_list` or a reserved word, and none for a struct shape of its Q1.
  Scored at the first Rebel push that adds one, at the latest at M-rebel-packages-manager's close.
- **P3** (ffi-pragmatist): the refusal of the per-unit class refuses at most 6 tracked programs, none under
  `examples/` or `tests/golden/run/`. Scored at the batch that repairs 3175. Registered as written; the critic's census
  reads 0 programs with two live copies, so a refusal keyed by liveness scores it trivially.

## The blind reading

Not convened (§ The lane, above). Nothing is offered.

## Author's verdict

**The route is the author's**, answer *7d* of 2026-12-07, and is not put again. R2 to R6 are the coordinator's
adoption of the seats' conditions, each the author's to turn. The decision issue `Panel 268:` is filed closed with the
commit that lands R1 to R5 in design.md, a `retro-record`; decision 3169 and task 3009 close on the same commit.

**Filed 2026-12-07 at 18:06** (GitHub's `createdAt`, 17:06:28Z): the decision is https://github.com/heroes-lang/heroes/issues/3184, opened and
closed on c33c6ea70d39f64c228e4dc3473747d9b3e6aa9f, which landed R1 to R5; decision 3169 and task 3009 closed on the
same commit.

**Ratified by the author's reading, 2026-12-08 at about 11:47**, the sitting's second half, answered *1a 2a 3a 4a 5a
6a* to the six items the coordinator put that morning, R2 to R6 having been adopted provisionally and closed with
decision 3184 unasked: R2 (a door holds no state of its own, and the compiler refuses the per-unit object, defect
3175), R3 (a door's names are its own, refused in general and not only in the shapes found, defects 3177 and 3178),
R4 (the `sql_quote` example), R5 (the sentences already amended in c33c6ea70, `README.md:179` among them) and R6's
class of defect 3181, `blocking`, each as written above. And the sixth, decided that morning on the author's
instruction *no useless sittings, go faster*: **the full sitting R6 said defect 3175's refusal owes is not convened**,
its refusals landing as widenings of `ffi_defined_twice` and of defect 2056's check, with no new diagnostic code; a
lane that finds an existing code's words false for a shape stops and reports rather than coining one. Given up, said
once: the blind reading of § The lane, whether a model writing a program with a stateful door names its header from
each module that calls it. Nothing above this line changes.

## Scored at M-homed-issues' close, measured 2026-12-14

- **P1, the compiler-engineer: falsified.** Defect 3175's repair is `a176864ac`. By
  `suite_layout.hero`'s `code_lines` (replicated in Python over `git show` of each file, the suite not
  run): `compiler/cli/held_ir.hero` +206, `held_text.hero` +126, `held_twice.hero` +233, three new
  modules, and `assemble.hero` +7, `one_file.hero` +7: **+579 code lines in three new modules and two
  touched**, against at most 300 in one new module and four touched. The refusal half is read from the
  record and not run: the commit's body counts the sitting's 108 roots, 63 at exit 0, 45 at exit 1
  and none at 2, before and after, no root moved, a different set from the seat's 41; whether `q2a`
  exits 1 is not said there. The count half falsifies the prediction alone.
- **P3, the ffi-pragmatist: held**, from the record. Round 268, closed by `ad2e6d570`, attributes no
  red of its gate to 3175; `a176864ac` adds four cases under `tests/golden/unsupported/`, the
  programs it refuses, and its `run` cases build. Unrun: a census of every tracked program for 3175
  alone.
