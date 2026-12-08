# Panel 268, compiler-engineer

Seat: compiler-engineer, soundness lane, retro-record. Written 2026-12-07.
Copy: `.claude/worktrees/panel-268-compiler-engineer/`, a detached worktree at
`6b1962506f2b63da42a59d1303e052550b22e2f4`, `TMPDIR` set to its `tmp/`. The
compiler: clang on the seed (`heroes 0.7.0`, `sources 6a6f271f7d98b0d9`), then
stage 2, `./heroes build compiler/main.hero -o heroes-next`, which printed
`sources 707cc79a163d36d5`, the tree's key
(`provenance.tree_sources('.')` printed the same). **Every run below is
stage 2's.** I changed nothing under `compiler/` or `runtime/`. The probes are
under `probes/` in my copy, the census scripts and their outputs under `tmp/`
(`statics.py`, `census_all.sh`, `census_all.txt`, `wall_census.sh`,
`wall_census.tsv`, `lib_census.sh`, `lib_census.tsv`). Every run is on this
Mac, Darwin arm64 (`uname -sm`), unless it says a target.

## Verdict: adopt with conditions (object). No veto.

Route (c) adds no construct: no verb, no word of the surface, **zero lines of
`compiler/`**. It writes down what the tree already does, so it breaches no
ceiling (design.md §1.1, §1.7), and my veto does not apply.

But the coordinator's sentence is **not true of the compiler**, and it
prescribes as the route a shape that is silently another program. **A `static`
object in a door's header is one object per unit that reads it.** Write it
through one module's door, read it through another's, and the program prints
`0` for `42`. It builds at exit 0 under `build`, `run`, `-O2` and `--sanitize`,
and the compiler says nothing (Q2). And `--emit-c`'s one file of that program
holds **one** copy where `build` holds two (Q4). That falsifies panel 202's R3
premise, *the units' program by construction*, `compiler/cli/one_file.hero:12-15`.

The gallery's own door, `examples/gallery/13-lease.h`, is exactly the shape:
a `static` object and two `static inline` functions over it. It is safe today
only because its program has one module.

The hole is not route (c)'s creation. It stands for any header since
`static inline` was allowed in one. But route (c) makes doors the prescribed
place for a program's C, so the text must state the rule and the compiler must
refuse the class. Route (b), the `compile "shim.c"` clause, is **not** needed to
close the hole: the compiler already prescribes a one-definition route with no
`.c` file. That is why this is an objection with conditions and not a veto.

## The adopted sentence, against the compiler

The draft says the header is *compiled with every unit that reads the header
(the unit of the module whose `extern` group names it, and each unit that
spells one of that group's records), under that unit's flags and checks*.
Each part, measured:

1. **The record reach is the C unit's, not the source's.** In `probes/q2b`,
   `main.hero` never writes `Box`. It passes `wr.boxed(v: 7)` to
   `rd.unbox(b: ...)`, and **`main`'s unit includes `st.h`**. Measured with
   `grep -n '#include <st.h>' build/tu-*/unit-*.c`: three of the four units
   include it, `wr`'s, `rd`'s and `main`'s. The compiler says the same: the
   plan reads *every group record its unit reaches, whose C type the unit
   spells* (`compiler/emit/unit_plan.hero:7-10`, the reach built at `:72-120`
   and the record walk at `:127-134`), and `emit/externs.hero:129-161`
   (`headers_for`) orders them: own groups first, others after. So "spells"
   is true only if it means *the unit's C names*.
2. **A header another group's header includes is in that unit too.** That is
   C's `#include`, not the plan. In `probes/q2b`, `rd` names `rd.h`, which
   `#include "st.h"`, and `rd`'s unit holds its own `counter` (`nm` shows
   `_counter` in `rd`'s and `wr`'s objects).
3. **The probes compile it too, syntax-only or thrown away.** The probes are
   the per-plan header lists (`cli/probing.hero`), the layout, pointee,
   agreed, declared, defined, meaning, order and pragma probes (`ls build/` of
   any probe in my copy lists those folders), clang's dump for C2
   (`cli/defined_twice.hero:195-215`, `dump_of`), and the `-O0` recompile of a
   unit above `-O0` (`cli/region_level.hero:1-20`). None of them reaches a
   binary.
4. **`--emit-c` reads every module's headers once, in one file**
   (`cli/one_file.hero:1-10`).
5. **"Under that unit's flags"**: a fetched package's unit takes the
   program's level, sanitizers and runtime, but **its own search path**: no
   `--include`, its own root (`cli/compiling.hero:151-161`, `of_package`). The
   region's pragmas are in every unit's text, the package's included: 39 and
   57 `pragma clang diagnostic` lines in the package and program units of
   `run/fixedbugs-2357-a-program-holds-a-fetched-packages-record-by-value.case`,
   built in `probes/census-all/`.
6. **"The program's records by pointer"**: a header can name only a
   **group's** record. A Heroes record that is not a group's has a mangled C
   name (`.claude/rules/generated-c.md` § Names), which no header can spell.

**The sentence I would write** (for the synthesis to price; design.md §4.19's
replacement):

> **A shim is a header of the program's own**: `static inline` functions over
> scalars, opaque pointers and the program's group records. Its text is
> compiled into every unit whose C reads it: the unit of each module whose
> `extern` group names it, or names a header that includes it, and each unit
> whose C names one of its group's records, including a module that only
> passes such a record along. Each unit compiles it under its own words (a
> fetched package's unit under the package's) and under the region a header's
> own code is held to. **A door holds no state of its own**: a `static`
> object, at file scope or inside a function, is one object in each unit that
> uses it, so a value one module's door writes is not the value another's
> reads. State a door needs lives in the program, handed to it by pointer, or
> in one object the header declares `extern` and a second header defines,
> which one module's group alone names. No `.c` file, no `heroes cc`, no
> `compile` clause.

The last route is not invented here. `ffi_missing_link`'s note prescribes it
already: *or have one module's group, and no other's, name a header that
defines it*. Run in `probes/q2f`; the words are `cli/needs_told.hero`'s (`grep -rln "have one module's group, and no other's" compiler`).

## Q2, static state across units

**The program.** `probes/q2a`: `st.h` holds `static int64_t counter;` and
`st_bump` holds `static int64_t n;`. `wr.hero` and `rd.hero` each name `st.h`
in their own group. `main` calls `wr.put(v: 42)`, prints `rd.get()`, then
prints `wr.bump() + wr.bump() + rd.bump()`. One copy prints `42` and `6`; two
copies print `0` and `4`.

| verb | output | exit | the compiler says |
|---|---|---|---|
| `build`, then the binary | `0`, `4` | 0 | nothing |
| `run` | `0`, `4` | 0 | nothing |
| `build -O2` | `0`, `4` | 0 | nothing |
| `build -O0 --sanitize` | `0`, `4` | 0 | nothing; ASan and UBSan silent |
| `build -O2 --sanitize` | `0`, `4` | 0 | nothing |
| `test` (`assert rd.get() == 42`) | `left: 0`, `FAIL` | 1 | only the assert |
| `build --emit-c`, then `clang -std=gnu11 -I runtime -I . q2a.c runtime/runtime.c` | `42`, `6` | 0 | nothing |

**The shapes beside it**, each a program in `probes/`:

- **object inside a function** (`st_bump`'s `n`): two copies, the `4` above;
- **named by one module, reached by the other through a header that includes
  it, plus a record it spells** (`q2b`): `42`, `0`, `7` from `build` and
  `42`, `42`, `7` from the one file. Three units read `st.h`, and two hold a
  live `counter` (`nm build/tu-*/unit-*.o | grep -c _counter`, 1 in `wr`'s
  and in `rd`'s objects, 0 in `main`'s);
- **`static _Thread_local`** (`q2tls`): `0`, `4` at exit 0, two copies;
- **the same object not `static`**, `int64_t counter = 0;` (`q2c`, `q2d`):
  **refused**, `ffi_defined_twice`, in both the named and the reached shape.
  So C2 sees reached and included headers. The hole is the `static` alone.

**What the compiler does with a `static` object**: it passes it over by ruling.

- C1, `cli/two_ways.hero:12-14`: *A `static` definition is each unit's own, so
  two of them never meet*. That is a ruling about functions. For an object,
  "never meet" is the bug: two copies that should be one.
- C2, `cli/defined_twice.hero:17-23`: reads clang's dump *at its top level
  alone*, and *an object no declaration of which is `static`*. So a top-level
  `static` object is excluded by its storage class, and a block-scope one is
  never read (`cli/dump_tops.hero:28-50`, `tops_of`, which records only a
  top-level declaration's direct `CompoundStmt`).

**At `-O2` the second copy is folded away, and the wrong value stays.** I
compiled `rd`'s unit by hand with `clang -S -emit-llvm`. At `-O0` it holds
`@counter = internal global i64 0` and `@st_bump.n`. At `-O2` it holds only
`@st_bump.n`: `rd` never writes `counter`, so clang reads it as the constant
`0`. **An instrument that reads the objects therefore gives one verdict at
`-O0` and another at `-O2`.** That is why the refusal below reads `-O0` IR.

**The routes to one shared object without a `.c` file**, each built:

- **(i) `extern` in the doors' header, the definition in a second header that
  one module's group alone names** (`q2e`): `42 42 7` from `build` and from
  the one file. It holds even when nothing calls the second group's function.
  Every way it can go wrong is loud: a second module naming the defining
  header is `ffi_defined_twice` (`q2d`'s shape); naming none is
  `ffi_missing_link`, whose note names this route (`q2f`). **This is the
  route; no new form is needed.**
- **(ii) `__attribute__((weak))`** (`q2weak`): refused, `ffi_defined_twice`.
  ld64 would merge it; whether lld-link would is unrun on Windows. One verdict
  on every platform is the right answer, so I do not call this a false
  refusal.
- **(iii) a tentative `int64_t counter;`**: C2 refuses it by name
  (`cli/defined_twice.hero:11-14`).

**The census.** Everything git tracks under `examples`, `rebel/examples` and
`tests/golden` holds 1,106 headers (`git ls-files ... | grep -E '\.h$'`).
`tmp/statics.py` reads each one, comments, strings and preprocessor lines left
out, and classifies every object of static storage duration. **271 headers hold
one: 188 at file scope, 107 inside a function, 83 inside a function only.**
They hold 956 objects in all: 731 file-scope modifiable, 15 file-scope
thread-local, 18 file-scope `const`, 186 block-scope modifiable and 6
block-scope `const`. This is a regex classifier, not clang's AST. I spot-read
14 of its file-scope rows (one in every 60) and fixed one class of false
reading, a function whose parameter is a function pointer.

Then the programs that can have two units: the 38 `run/*.case` programs that
hold a header, and the 12 programs outside a `.case` whose root `use`s a
sibling module and whose folder holds a header (`tmp/census_roots.txt`). That
is 51 builds, since `releaser108` has two roots. Each was built by stage 2 at
its default level (`tmp/census_all.sh`). For every unit, I took the headers its
C reads (`clang -H`) and its object's local data symbols (`nm`, the compiler's
own forms left out).

- 41 builds exit 0 and 10 exit 1 (refused for causes of their own, surface
  fixtures among them).
- **A header's local data symbol in two or more objects of one program: 0
  programs.**
- **A header holding a static object read by two or more compiled units: 2
  programs**, each with **one** live copy:
  `surface-fixtures/releaser108/contract.hero` (`rel.h`'s file-scope `pool`,
  `next_one`; the second unit holds no copy, measured by `tmp/census_one.sh`),
  and `surface-fixtures/structtag/main.hero` (`probe.h`'s `pool` and `next`
  inside `probe_open`; one of the two units holds them).
- Not built: the 72 `unsupported/*.case` programs (refused by design) and the
  one `fetch/` case.
- The compiler's own headers hold none: `grep -nE '^\s*static\s'` over
  `runtime/hero_os.h` and `runtime/hero_compiler.h` prints no object, and
  `heroes_runtime.h`'s three hits are inside macros. **So the seed, built from
  `--emit-c`, is not exposed.**

**What closes it**: a refusal, a new diagnostic or a widening of
`ffi_defined_twice`. A diagnostic class is a full sitting's, so this is a
proposal for the synthesis to file. Measured as the `blocking` class: *a wrong
one accepted* (`.claude/rules/verification.md` § Bounded discovery).

- **What it refuses**: a modifiable object of static storage duration with
  internal or no linkage, declared by a header, at file scope, inside a
  function or `_Thread_local`, that **two or more units' `-O0` code holds**.
  One such unit is a correct program and stays one: `13-lease.h`,
  `releaser108`, `structtag`.
- **Why not "read by two units"**: that rule refuses the census's 2 correct
  programs. **The `-O0` rule refuses 0 tracked programs**, from the census
  above (0 live duplicates).
- **How it is found**: gate first. Among the header lists C2 already dumps
  (`two_ways.own_headers`, two or more units), take those whose dump holds a
  `VarDecl` that is `static` or `tls` and not `const`, at any depth. Read
  `cli/dump_tops.hero` past its top level for this. Only those units are
  compiled once more, `-O0 -S -emit-llvm` under their own words. That is the
  same move as `cli/region_level.hero`, whose `-O0` compile already exists
  for units above `-O0`. Each unit's `@<name> = internal [thread_local]
  [unnamed_addr] global` lines are read, the compiler's forms left out
  (`cli/own_names.hero`'s predicate). A name two units hold is refused, at
  the group, with the header's line from the dump. `-O0` IR is the instrument
  because the objects change with the level, measured above.
- **Its cost, an inference, unbuilt**: about 250 code lines.
  - A new module, `cli/static_twice.hero`, about 200 lines with its doc and
    tests.
  - A dump reader of `static` and `tls` `VarDecl`s at any depth, about 40
    lines. `dump_tops.hero` is already 307 lines (`wc -l`), so this probably
    belongs in the new module.
  - One call in `cli/before_units.hero:65-72`, beside C1 and C2.
  - The comment at `cli/one_file.hero:12-15` amended. `--emit-c` runs the
    build's rounds (`.claude/rules/verification.md`, defect 298's correction),
    so the refusal stops it too.
  - About six golden cases: top-level, block, included, thread-local, the
    dead copy that must build, and a `const` object that must build.

  At run time, one `-O0` IR compile per gated unit. That is 0.02 s real and
  0.01 user for `q2a`'s `rd` unit, best of the three runs after the first
  discarded, on a machine at load 2.1 beside the other seat, so indicative
  only. For the compiler's own build it costs **nothing**: the gate needs a
  static object in a header list, and `hero_compiler.h` holds none.
- **Residue, written down**: `static const` objects pass. Two copies are
  observable only by comparing their addresses, which I did not build.

## Q3, names

A door **defined** with a name the unit uses, against one the unit only
**declares**:

| shape | this Mac (Heroes build) | C reduction, `clang -fsyntax-only` on arm64-apple-macos / aarch64-linux-gnu / x86_64-pc-windows-msvc |
|---|---|---|
| door named as a runtime function, `static inline void hero_print_end(void)` (`probes/q3a`) | **refused**, `ffi_header_refused` at line 6: *static declaration of 'hero_print_end' follows non-static declaration*, with a note naming the runtime's own declaration and a `guess` fix | `rt.c`: exit 1 / exit 1 / **exit 0** |
| door named as the mangled name of a function **this unit defines**, `static inline int64_t h_main_g(...)` (`q3b`) | **refused**, `ffi_header_refused`: *its line 6 declares `h_main_g`, which the C this compiler writes for this program declares too ... redefinition*, the note naming the function `g` | `redef.c`: exit 1 on all three |
| door named as the mangled name of **another module's function, which this unit only declares**, `static inline int64_t h_other_f(int64_t a) { return 666; }` in `main`'s header (`q3c`) | **built, exit 0, prints `666` for `other.f(a: 7)`**; no word from the compiler | `capture.c`: **exit 0 on all three** |

- **Windows and the runtime name**: the reduction is silent on MSVC.
  `emit/header_region.hero:67-82` makes `-Wmicrosoft-redeclare-static` an
  error in the region (`EXTENDED`, defect 2053), so the Heroes build is
  refused there too. That is what the code says; it is unrun on the box. The
  whole unit could not be parsed for the other targets on this Mac (`math.h`
  not found), so the cross-target column is the reduction's.
- **The capture**: C11 6.2.2p5 gives a function declaration with no storage
  class `extern`'s linkage, and p4 lets an `extern` declaration after a
  visible `static` one inherit internal linkage. So the unit's own call goes
  to the header's body. `cli/own_names.hero` acts *only after clang refused*
  (c-boundary.md, panel 214's R3), and clang does not refuse. The same
  program's `--emit-c` writes a file clang refuses, *redefinition of
  'h_other_f'*, at exit 0: R3's "by construction" branch fails a second way.
- **Not route (c)'s, but within its reach.** It needs a door named
  `h_<module>_<name>`, the compiler's mangled form, of a module the unit
  calls. That is improbable by accident, and it is a wrong value at exit 0.
- **What closes it**: a probe per unit holding a group header. Write the
  header list, then a **definition** of every function and object the unit
  only declares. A header's internal definition of that name is then
  *redefinition*, refused, and `own_names` already tells it as the header's.
  About 60 to 100 lines beside `cli/probing.hero`; an inference, unbuilt.
  For the synthesis to file by its class.

## Q4, `--emit-c` against `build`

**Two copies under `build`, one in the one file**: Q2's table and `q2b`.
Panel 202's R3 asks its clang questions only *where a unit reads other headers
than the one file*. It calls a program whose units read the one file's
headers *the units' program by construction* (`cli/one_file.hero:12-15`,
checked at `:58-71`). `q2a` falls in that branch. **Measured false twice**:

- per-unit statics (`q2a`, `q2b`): the one file prints `42`, `6` and `build`'s
  binary prints `0`, `4`;
- the declared-only capture (`q3c`): the units build, and the one file is
  refused by clang.

The seed is that one file of the compiler, and the compiler's headers hold no
static object, so the seed means what the units build today. That is an
inference from the grep above, not a proof for every future header. The
sources key (`emit/provenance.hero:8-14`) has module, library and runtime rows
and **no row for a program's own header**: two builds whose doors differ carry
one key. The cache is not fooled: each unit's dependency listing holds the
header (`cli/units.hero`).

## Q5, packages

- **Where a package's header is searched**: a fetched package's unit searches
  the runtime's folder, its own `pkgconfig` folders, then its own root, and
  *nothing of the program's* (`cli/package_units.hero:6-16`;
  `cli/compiling.hero:151-161`, where `search_include` is empty and
  `source_dir` is the package root).
- **What it may read**: everything it reads must lie where a package may
  read, judged on clang's `-M` listing before anything compiles
  (`package_units.hero:18-28`, `compiling.within_root` at
  `compiling.hero:172-180`).
- **What else is refused**: a file in a package's folder that stands in for
  the C library's or the runtime's header, and a program's file that stands
  in for a header a package ships (`cli/package_stand_in.hero:6-24`). A
  program's own header shadowed by a `pkg-config` folder is
  `cli/shadowed_own.hero:24-33`.
- **What is the same**: the level, the sanitizers and the runtime are the
  program's (`of_package` copies `under.level` and `under.sanitize`), and the
  region's pragmas are in the package's unit text (measured above). **So a
  package's door is compiled like a program's, under its own search, with its
  reads judged.**
- **The static-object hole is the same there**: two modules of one package
  naming one door header are two units. A program unit that reaches a
  package's group record reads the package's header (three units read `pt.h`
  in the `2357` case above), but `extern_across_modules` keeps it from
  calling the package's doors. So that copy is dead unless a program header
  includes the package's.
- **design.md line 594** says *no package ships C of its own*. That is false
  of panel 234's R8 (*a `static inline` rename in a header of the package's
  own*, panel 234 lines 441-443) and of the 27 package headers the golden tree
  runs. It is also false of route (c) for a package. Proposed:

> And no package ships a C source file, nor platform C of its own: what a
> package needs of the platform is the runtime's `hero_os.h`, the platform
> layer archived beside the runtime (panel 234's R6, feature 2295), or a C
> library it binds by an `extern` group, as Rebel's `sql/sqlite` binds
> SQLite's. A header of the package's own may hold doors over that library,
> `static inline` functions as design.md §4.19 describes them (panel 234's
> R8), compiled into each unit that reads it under the package's search and
> read only from the package's own places (panel 235's R9).

  Whether a door that calls POSIX directly is "platform C of its own" in panel
  234's sense is for the ffi-pragmatist. I read R6 as a portability rule, not
  a soundness one.

## Q8, warnings

**Where the words are set**:

- the build's line, `cli/flags.hero:135-155`: `-Wall` and the `-Werror=`
  list;
- a header's region, `emit/header_region.hero:129-133` (`QUIETED`: `-Wall`,
  `-Wsign-conversion`), `:138-145` (`KEPT`), `:186-192` (`FORMAT_DEFINED`),
  `:197-200` (`LITERAL`), `EXTENDED` at `:206`, `ADVICE` at `:236`;
- `LINE_WORDS` at `:272-277`: `-Werror` on each unit's line, so every warning
  outside those lists is an error in a door (panel 245's R1);
- a unit above `-O0`, judged again at `-O0` (`cli/region_level.hero`).

**Built** (`probes/q8/<shape>`, one door each, then `heroes build`):

| door | result |
|---|---|
| unused plain `static int64_t helper(...)` | exit 0, silent |
| unused `static int64_t never_read;` | exit 0, silent |
| `if (r = n)` (`-Wparentheses`, in `-Wall`) | **exit 0, silent** |
| misleading indentation (`-Wmisleading-indentation`, in `-Wall`) | **exit 0, silent**, prints `11` |
| `n = n;` (`-Wself-assign`, in `-Wall`) | **exit 0, silent** |
| `n == 3;` (`-Wunused-comparison`, in `-Wall`'s `-Wunused-value`) | **exit 0, silent** |
| unused local variable | exit 0, silent |
| `memset(p, 0, sizeof(p))` | refused, `ffi_header_refused` |
| `int << 40` | refused (`-Wshift-count-overflow`) |
| `a[2]` of `a[2]` | refused (array bounds) |
| `n / 0` | refused (`-Wdivision-by-zero`) |
| `r` sometimes uninitialised | refused (`KEPT`) |

**Is that the right answer?**

- **The unused static function: yes.** It is correct C and a library's own
  style, and `-Wunused-function` judges nothing a program runs.
- **The four `-Wall` members in bold: no, not for a door.** The region
  quiets `-Wall` because *a library's own style trips* it
  (`header_region.hero:16-24`). Under route (c) a door is the program's own C,
  not a library's, and `==` written for `=`, or `=` for `==`, is the
  canonical slip the thesis exists to make an error.
- **Measured cost of keeping those four**: compiled alone after
  `heroes_runtime.h` with `-Wall -Wno-unused-function`, the 1,106 tracked
  headers draw none of the four in their own files (`tmp/wall_census.tsv`:
  1,027 compile, 103 draw some warning, and none of those is one of the four).
  The 207 headers two folders deep under `/opt/homebrew/include` draw none
  (`tmp/lib_census.tsv`: 150 compile alone, 0 warn). The Homebrew count is
  partial: `find` did not follow the links.
  **Corrected 2026-12-08** (lane b-tail, defect 3183's repair): that count
  was never a measurement. `tmp/lib_census.sh` puts `-w` before the four
  groups, and clang's `-w` turns every warning off whatever follows it, so
  every header read 0. Re-run in the region's shape over the 2,392 headers
  `find -L` lists two folders deep: 1,060 compile, and with every `-Wall` word
  made an error only `jq.h` and `jv.h` move, each by `-Wunused-function`;
  none trips one of the four. The sitting's file carries the same correction
  under its item 11.
- **Proposal, for a sitting**: `-Wparentheses`, `-Wmisleading-indentation`,
  `-Wself-assign` and `-Wunused-value` join `KEPT`. That is 4 lines plus
  `header_region`'s test, a widening of `ffi_header_refused`.

## Route (b), for the record: where a `compile "shim.c"` clause would land

Counted from the tree, not built; an inference. A group's head line holds a
`Library` variant (`compiler/ast.hero:444-462`) and, since panel 260, a
`layer` span (`ast.hero:501-505`). A third head-line word would take the
`layer` word's path.

- The files naming `layer`: `grep -rlE 'fd\.layer|\.value\.layer|layer: '`
  plus `"layer"` gives 27 files. They are `ast`, `keywords`, `parse/group`,
  `parse/tails`, `parse/records`, `resolve/*` (three), `print/fmt`,
  `print/dump`, `print/signature` (the re-printers CLAUDE.md §9 owes),
  `check/layer_header`, `emit/unwind_scope`, and `cli/` link, toolchain,
  produce, settled, round_link, search_room and sysroot_refused.
- The `.link`/`.pkgconfig` readers: 39 files.
- What (b) adds beyond those: compiling the `.c` to its own object in
  `cli/compile.hero` and the round, its key and dependency listing
  (`cli/units.hero`), linking it (`cli/link.hero`, `cli/round_link.hero`), its
  reads for a package (`cli/package_units.hero`, `reads_within`), a blame rule
  for a `.c` clang refuses (`emit/ffi_lookup.hero`, `ffi_build.hero`), C1 and
  C2 over its external definitions, and the link's who-supplied map
  (`cli/supplied.hero`).
- **Estimate: about 20 to 30 modules and 300 to 600 lines, plus a spec § 13
  sentence and the editors' grammar.** Q2 shows it is not needed for a single
  shared definition. A `.c` would give the C idiom, but route (i) already
  gives one definition, loud wherever it fails.

## Also found, for the synthesis to file by class

- **`ffi_defined_twice`'s note is false in the reached shape** (`probes/q2c`).
  It names *the units of `main` and `wr`*, where `main` has no group, and says
  *each module's unit includes its own groups' headers ... or bind the header
  from one module*. The header is already bound from one module, `wr`, and
  reaches `main` by a record and `rd` by an include. It also names one file
  twice, *`st.h` line 5* and *`./st.h` line 5*. The fix it offers leads
  nowhere (design.md §4.17). The note's text is
  `cli/defined_twice.hero:140-147`.

## Conditions

1. **The sentence is corrected before it enters design.md**: the reach (the
   unit's C, includes, every verb's units), "group records" for "records",
   and **the state rule with its route (i)**, as drafted above. Without the
   state rule, design.md prescribes `13-lease.h`'s shape as the route.
2. **The per-unit static class is filed `blocking`**, with `probes/q2a`,
   `q2b` and `q2tls` as its cases and the refusal above as its proposed
   repair. It then goes to the defect route or the sitting it owes. If the
   synthesis prefers a header rule to a refusal, that rule must be written as
   design.md text the refusal later executes; a sentence with no executor
   leaves `0` for `42` at exit 0.
3. **`cli/one_file.hero:12-15` and design.md's account of R3 stop saying "by
   construction"** until both falsifications (`q2a`, `q3c`) are closed. Each
   is a case of the same defect or of its own.
4. **The `h_<module>_<name>` capture (`q3c`) and C2's note (`q2c`) are filed**,
   each by its class.
5. **design.md line 594** is amended as Q5 proposes, in the same commit as
   §4.19.

What would change my verdict to plain adopt: a commit in which `q2a`, `q2b`
and `q2tls` exit 1 at the build with the header's line named, `releaser108`
and `structtag` still build, and the one-file comment no longer says "by
construction".

What would make it a veto: a resolution that adopts the draft sentence as
written and files nothing. That puts into design.md, as the prescribed route,
a shape measured to print a wrong value at exit 0 under every verb, and
robustness outranks the route (CLAUDE.md § Precedence, rank 3).

## Prediction

**The refusal of a modifiable static object that two units' `-O0` code holds
lands in at most 300 code lines of `compiler/`, in one new module plus at most
four touched, and refuses 0 of the 41 tracked multi-module programs with a
header that build at exit 0 today, while `probes/q2a`'s shape exits 1.**

Checkable at the commit that closes the class, inside M-homed-issues or the
first batch after it:

- `git diff --stat` on `compiler/`, counted as `layout` counts code lines;
- `tmp/census_all.sh` re-run against that compiler, reading the same 41 exit
  0 and 0 newly refused.

Falsified if it needs more than 300 lines, a fifth touched module, or refuses
a tracked program that builds today.

## What I would have asked that the brief did not

- Whether the sources key (`emit/provenance.hero`) should carry a row for each
  of the program's own headers. Under route (c) a program's logic can live
  there, and today two builds whose doors differ carry one key.
- Whether every verb's units are one cut. For `q2a` they are: `test` failed
  its assert with `left: 0`, the value `build` printed (panel 202's R3 and
  defect 560 give `test` a unit per module), and only `--emit-c` differs.
- The Linux and Windows runs of `q2a`. **Unrun on Linux and on Windows.** Two
  copies per translation unit is C11 6.2.2p3 and 6.2.4, so the output should
  not depend on the platform, but that is an inference.
