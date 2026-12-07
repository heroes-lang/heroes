# Panel 268, completeness critic, first pass: the briefs before any seat

Read on 2026-12-07 at HEAD `6b1962506f2b63da42a59d1303e052550b22e2f4`
(`git rev-parse HEAD`), the trunk compiler `heroes 0.7.0` / `sources
707cc79a163d36d5` (`./heroes --version`), which is the tree's
(`python3 -I -c "import sys; sys.path.insert(0,'.claude/hooks'); import
provenance; print(provenance.tree_sources('.'))"` printed `707cc79a163d36d5`).
Read: `docs/panel/268-briefs/00-shared.md`, `compiler-engineer.md`,
`ffi-pragmatist.md`, and `.claude/skills/panel/SKILL.md` § Procedure. No
verdict on the proposal. The scripts behind the counts below are in
`.claude/worktrees/panel-268/critic/` (`counts.sh`, `case_namers.sh` and
its output `case_namers.txt`, `redecl.c`, `capture.c`). Nothing was built.
Every clang run below was `-fsyntax-only` with `TMPDIR` set to that folder.

Line numbers are the brief files' own, as `Read` prints them.

## A. Every command the briefs name, run again

1. **00-shared:9-11, HEAD, status, version.** `git rev-parse HEAD` →
   `6b1962506f...`, reproduces. `./heroes --version` → `heroes 0.7.0`,
   `sources 707cc79a163d36d5`, reproduces. `git status --porcelain` →
   `?? docs/panel/268-briefs/` (and, since this report, `268-reports/`):
   **not empty**. The only untracked path is the briefs folder, so this is
   harmless. *Repair*: write "empty but for `docs/panel/268-briefs/`
   itself".
2. **00-shared:15-20, `sed -n 3156,3175p docs/design.md`.** Reproduces: the
   quoted paragraph and the `/* sqlite_shim.c */` example stand at
   3156-3171.
3. **00-shared:22-24, `sed -n 648,657p docs/design.md`.** Reproduces: point
   2 says *a `.c` file exposing plain functions, compiled by a route §4.19
   leaves undecided*.
4. **00-shared:51-52, `./heroes cc`.** It prints ``error: unknown command `cc`
   — the commands are lex, parse, check, doc, build, run, test, fmt, add,
   fetch, new, doctor, mutate, probe, measure, grammar, this``, `exit 2`.
   Reproduces.
5. **00-shared:53-54, `grep -n '"compile"' compiler/keywords.hero
   compiler/foreign_words.hero`.** It prints nothing (exit 1), which
   reproduces. The wider `grep -rn '"compile"' compiler` prints nothing too.
   `"link"` stands at `compiler/keywords.hero:81`, so these two files are
   the right place to look.
6. **00-shared:58-63, the header and source counts** (`counts.sh`):
   1,106 headers, of which `examples` 2, `rebel/examples` 0 and
   `tests/golden` 1,104. Holding `static inline`: 2 of 2 and 728 of 1,104.
   C or C++ sources in the three trees: 0. **All reproduce.**
7. **00-shared:64-70, the two program headers.** `wc -l` → 31 and 7.
   `grep -n extern` → `examples/curl/main.hero:47` and
   `examples/gallery/13-lease.hero:15`. The static object and the two
   `static inline` functions are as stated. **Reproduce.**
8. **00-shared:71-74, the 169 golden headers with a static object.** The
   brief's regex → 169. **Reproduces.** But see finding 20: the regex is
   anchored at column 0, so it misses every function-local static.
9. **00-shared:75-81, `grep -n 'static inline' docs/design.md`.** It prints
   **six** lines: 655, 2767, 2817, **3177**, 4131 and 4692. The brief names
   four "places" plus 4692 and leaves out 3177. Line 3177 sits inside the
   very §4.19 paragraph the diff replaces, and it already prescribes the
   route for a macro (*compiles with the program's own unit (panel 185
   R1)*). The counts reproduce; "four places" is the brief's own selection
   presented as the grep's output. See finding 13.
10. **00-shared:82-88, the tension.** `sed -n 590,598p docs/design.md`: line
    594 holds *no package ships C of its own*. Panel 234's file: line 421
    holds *package ships platform C of its own* (the sentence begins on
    420), and R8 opens at 441, with the `c_raise` sentence at 442-443 (443
    holds *a header of the package's own (`c_raise`)*, as the brief says).
    `git ls-files rebel/library | grep -cE '\.(h|c)$'` → `0`. **The
    commands reproduce; the sentence drawn from them does not** (finding
    16).
11. **00-shared:89-92, `sed -n 2826,2832p docs/design.md`.** It reproduces
    (*A module's unit opens with the compiler's own headers*). But lines
    2833-2836, just below the cited range, say more (finding 17).
12. **00-shared:93-96, the `hero_` identifiers.** The pipeline → 1,596.
    **Reproduces.** `hero_sqlite_open` and `hero_sqlite_exec` stand at
    design.md:3163 and :3168.
13. **00-shared:97-99, panel 036.** `sed -n 18,24p` holds P2, *`heroes cc`
    never enters the CLI surface*, and `sed -n 272,282p` holds *deferred
    for want of an acceptance test*. **Reproduce.**
14. **00-shared:100-104, `wc -l`.** `header_reach.hero` 259, `ffi_build.hero`
    541 and `ffi_lookup.hero` 421 reproduce. **`header_state.hero` is given
    no count** although the line says "`wc -l` each": it is 240.
15. **compiler-engineer:29.** "`compiler/cli/header_types.hero` is named by
    `ffi_unit.hero`'s comment": the brief names no command for it.
    `grep -n header_types compiler/emit/ffi_unit.hero` → lines 8 and 37.
    **Reproduces.**
16. **compiler-engineer:40, ffi-pragmatist:46.** `compiler/module/` and
    `compiler/fetch/` exist. `./heroes build --help` lists `-O0`, `-O2` and
    `--sanitize` (*-fsanitize=address,undefined -fno-sanitize=function*).
    **Reproduce.**

## B. Numbers, paths and facts that carry no command

17. **00-shared:4, "answer *7d*".** Decision 3169 offers only **(a), (b) and
    (c)** (read from the coordinator's copy,
    `.claude/worktrees/panel-268/3169.json`), and the brief maps 7d to (c)
    without saying where. The record is
    `docs/roadmap/milestones/M-homed-issues.md:172-175`: *7d (decision
    3169): design.md §4.19's undecided gives way to route (c) ... through a
    sitting of the soundness lane*. The same answer appears in commit
    `7725d0abe`'s body (*7d a sitting*). *Repair*: cite that line. A later
    reader who meets "d" against an issue that lists a, b and c will
    otherwise stop. **May stand.**
18. **ffi-pragmatist:48, "this Mac is Darwin arm64".** `uname -sm` →
    `Darwin arm64`, so it reproduces, but the brief names no command. **May
    stand.**
19. **ffi-pragmatist:48-49, "A Linux arm64 image exists".** This is a claim
    about Docker, not about the document. `docker image ls | grep heroes` →
    `heroes-linux:latest` and `heroes-linux-gtk:arm64`. *Repair*: name the
    tag the seat should run. **May stand.**
20. **ffi-pragmatist:23-24, "`xcrun --show-sdk-path` holds one".** The SDK's
    `usr/include/sqlite3.h` exists, and so does
    **`/opt/homebrew/opt/sqlite/include/sqlite3.h`** (`ls`). There are two
    releases. The choice matters, because c-boundary.md's
    `ffi_unpaired_release` member (panel 245's R3) judges a header and its
    library as a pair. *Repair*: say both exist. **May stand.**

## C. Negative and option-set sentences

21. **00-shared:87-88, "no package of the tree holds a header today"**,
    whose command covers `rebel/library` alone. `git ls-files tests/golden
    | grep -E 'heroes\.packages/.*\.h$' | wc -l` → **27** headers of
    fetched packages inside golden `.case/` programs, **13** of them
    holding `static inline`, for example
    `run/fixedbugs-2351-a-fetched-header-is-found-from-its-own-root-and-runs-nothing-at-build.case/heroes.packages/pk@.../pk.h`.
    The compiler also carries rulings for a header a package ships:
    `compiler/cli/package_stand_in.hero:1-25` (panel 235's R9 C2, panel
    237's R2 and R3, defects 2357 and 2636), `cli/package_units.hero`,
    `cli/shadowed_own.hero` (defect 2638). *Repair*: "no package of Rebel's
    library holds one; the golden tree runs 27 headers of fetched packages,
    and the compiler has rules for them (the modules named)". Give the CE
    those modules for Q5 in place of, or beside, `compiler/module/` and
    `compiler/fetch/`. **Must repair**, because it frames Q5.
22. **00-shared:30-31, the proposal's "No `.c` file".** As written this is a
    rule. Does the compiler hold it? `compiler/lex/head_names.hero:80` calls
    `head_windows.unwritable(value: value, suffixed: what != "header")`, and
    I found no check of a header's suffix in that file. **Whether `extern
    "shim.c"` builds, `#include`d into the unit like any header, is unrun**
    (the trunk compiler is not to be used for a build). If it builds, that
    is a route nobody listed, a `.c` file compiled with the unit and no new
    surface, and the text's "No `.c` file" is a convention the compiler
    does not hold. *Repair*: add it to the CE's questions. **May stand, but
    worth one line.**
23. **00-shared:32-33, "one with none stays out of reach until a program the
    chain owes needs it".** This is an option-set claim, and the brief runs
    nothing for it. `grep -n -i 'c++' ROADMAP.md` prints nothing.
    `grep -rln -i 'c++' docs/roadmap` → three files, which name lldb's C++
    expression parser and a RAII remark, not a library the chain owes.
    Decision 3169's body says a search of issue titles for `C++` finds only
    task 3009. *Repair*: add the command. **May stand.**
24. **00-shared:58, "The route is already practised."** The counts are
    true. But the 728 golden headers are mostly the FFI checker's own test
    inputs, not programs that chose a shim route. Only 2 headers in the tree
    belong to a program written to be a program (`examples/`). This is the
    tilt the panel skill names (*four of the six ran in the direction the
    coordinator was already leaning*). *Repair*: replace the heading with
    the neutral count. **May stand.**
25. **compiler-engineer:47, "For the record, not for adoption"** about route
    (b). This pre-frames the option set. CLAUDE.md § Precedence (amended
    2026-11-22) puts the most robust solution first, a new form included.
    If Q2 shows a hole that (c) cannot close and (b) can (a `.c` file
    compiled once gives one definition of a shared object, the C idiom),
    that comparison is the content of a veto, not a footnote. *Repair*:
    "for the record, and as the comparison a veto on Q2 would rest on".
    **May stand.**

## D. Framing facts checked against the files

26. **00-shared:100-104 and compiler-engineer:24-27: three of the four
    "modules where the compiler puts a group's header into a unit" are not
    that.** I opened each one:
    - `emit/header_reach.hero:1-4` is the diagnostic for *a header this
      machine lacks, which no group names but a group's header reaches*
      (defect 158);
    - `emit/ffi_build.hero:1-2` covers *the classes where THE MACHINE DOES
      NOT HAVE what the group named*;
    - `emit/ffi_lookup.hero:1` decides *whose mistake a clang line is
      allowed to become*;
    - only `emit/header_state.hero` is what the brief says (pragma state
      saved and restored, defect 582).

    The module that decides which headers enter a unit is
    **`emit/unit_plan.hero`**: lines 6-17 say *a module's unit reads its
    own groups' headers and ... every group record its unit reaches*.
    `emit/unit.hero` writes the unit, `emit/externs.hero` holds the header
    walks and SEEDS, and `emit/macro_guard.hero` with
    `emit/guarded_names.hero` keeps the macros around the headers. Following
    `use` lines from `header_reach` leads to `clang_place`, `checker` and
    `parse`, never to `unit_plan`. *Repair*: name `emit/unit_plan.hero`,
    `emit/unit.hero`, `emit/externs.hero`, `emit/macro_guard.hero`,
    `emit/guarded_names.hero`, `emit/header_region.hero` and `cli/units.hero`
    as the start, and describe the four current names truly. **Must
    repair.**
27. **Panel 202 is not cited anywhere, and it is the sitting that ruled
    Q2's and Q4's ground.** It is
    `docs/panel/202-every-verb-cuts-a-program-s-c-by-module-and-what-two-modules-headers-disagree-on-is-told-before-the-link.md`,
    resolutions at lines 126-200:
    - **R1**: build, run and test compile one unit per module. **R3**
      (defect 560): `test` per module too. **R3**: `--emit-c` stays ONE
      file.
    - **C1** skips a `static` definition: `cli/two_ways.hero:12-14`, *A
      `static` definition is each unit's own, so two of them never meet:
      `fp`'s two `static inline twice` stay a correct program*. That ruling
      was about functions. Whether it considered a `static` OBJECT
      (mutable state) is the question Q2 asks, and the seat should read the
      ruling first.
    - **C2**'s note, `cli/defined_twice.hero:140-146`, drafts *declare
      `<name>` `extern` in the header and define it once, or bind the
      header from one module*. Under (c), with no `.c` file, "define it
      once" has no obvious home. A fix that leads nowhere breaks design.md
      §4.17's promise.
    - **R3**'s one-file check, `cli/one_file.hero:12-15`: *Asked only where
      a unit reads other headers than the one file: a program whose
      modules' units read the one file's headers ... is the units' program
      by construction*. Q2's program (both modules naming one header) looks
      like it falls in that "by construction" branch. If so, `--emit-c`'s
      file holds one copy of the static object where `build` holds two.
      That is the claim to test; it is **unrun**.

    *Repair*: cite panel 202 and these four lines in the shared brief.
    **Must repair.**
28. **00-shared:28-30, the proposal's sentence "compiled with the unit of the
    module whose `extern` group names the header", is narrower than the
    compiler.** design.md:2834-2835: *after them, the headers of each record
    of another module's group the unit spells, read as that module reads
    them*. `emit/unit_plan.hero:6-17` says the same (*every group record its
    unit reaches*). So a header enters every unit that spells one of its
    group's records, and also `--emit-c`'s file and the probe units
    (`cli/header_types.hero`'s dump and verdict units, the order trials,
    and `cli/region_level.hero`'s second compile at `-O0`). The brief hands
    the sentence to the seats as the text to judge and does not ask whether
    it is true. *Repair*: add to the questions "is the adopted sentence true
    of the compiler; if not, what should it say". **Must repair.**
29. **The example door rebinds a function the tree binds with no door.**
    `examples/sqlite/main.hero:67`: `function sqlite3_open(filename: cstr
    lent, @out: Db acquires sqlite3_close) -> i64`. Rebel's
    `rebel/library/0.1.0/files/sql/sqlite/hero_sqlite3.hero:85` binds
    `sqlite3_open_v2` the same way, and spec § 13's own first example
    (spec lines 425-429) is that binding. design.md:653 and :3176 say shims
    are *for the hard cases only*. The proposal would put into design.md a
    door for a case that needs none. A real SQLite hard case exists:
    c-boundary.md (panel 245's R2) names **`sqlite3_mprintf`** among the
    variadics that bind only through a door. *Repair*: tell the
    ffi-pragmatist about the direct bindings and ask it to judge whether
    `db_open` is the right example, `sqlite3_mprintf` being one candidate.
    **Must repair**: the brief says *your corrected text is what the
    synthesis will put in design.md*.
30. **ffi-pragmatist:25, "If the draft is wrong (a leak ...)", with
    `--sanitize` the only instrument named.** On this Mac `--sanitize`
    cannot see a leak. c-boundary.md § The instruments says *ASan's leak
    detector does not exist on Darwin arm64*. Its panel 231 correction
    says `leaks --atExit -- <binary>` on the plain `-O0` binary does see a
    leak, *a `static inline` header's `malloc`* among them, and that `-O2`
    deletes such an allocation. *Repair*: name `leaks --atExit` at `-O0`
    for the leak half of the sqlite program and of Q7. **Must repair**:
    otherwise the instrument named cannot answer the question asked.
31. **00-shared:145-146, "No file outside the repository's root".** A plain
    `clang x.c -o x`, which the ffi-pragmatist will run to "write and
    compile the binding C", writes its temporary object into `$TMPDIR`,
    outside the root. *Repair*: "set `TMPDIR` to a folder inside your copy
    before any clang or heroes run" (the panel skill's blind-seat amendment
    of 2026-11-19 does the same). **Must repair**: it is a hard stop.
32. **00-shared:93-96, the runtime's names counted as `hero_` alone.** Panel
    214's R3 (c-boundary.md, `cli/own_names.hero`) treats `h_`, `hero_`,
    `Hero`, `HERO_`, `HEROES_`, `main`, `f_<field>` and `t<N>` as the
    compiler's forms. The same pipeline over the first five prefixes →
    **4,315** distinct identifiers in runtime headers. **May stand**, with
    the forms listed for Q3.

## E. What is missing

33. **Q2, the shapes beside a top-level static object** (CLAUDE.md's
    one / none / padded / nested / tagged / generic / empty):
    - **nested: a static object inside a door.** `git ls-files tests/golden
      examples | grep -E '\.h$' | xargs grep -lE '^[[:space:]]+static [^i(]'
      | wc -l` → **64** headers hold an indented `static` declaration (for
      example `static struct Slot pool[8];`). It is per unit exactly as a
      top-level one is. The brief's regex cannot see it, and neither can a
      check that reads clang's dump "at its top level alone", which is how
      `cli/defined_twice.hero:17-18` reads. If the sitting closes Q2 with a
      refusal of top-level statics, this is the shape that slips past.
    - **reached, not named.** One module's group names the header and a
      second module spells one of that group's records, so the second unit
      reads the header (finding 28). The static object is then in two units
      although only one module names it. Ask too whether module B can call
      a function module A's group binds, and in which unit that C call is
      emitted. I did not settle this.
    - **identity**: a `static const` object whose address the two modules
      compare.
    - **per thread**: `static _Thread_local`.
    - **nested include**: a door header `#include`d by another header a
      group names.
    - **every verb**: the program under `build`, `run`, `test` and
      `--emit-c`. Panel 202 measured `test` and `--emit-c` computing other
      programs (`macro3`: build 8, test 400).

    **Must repair** (the nested and reached shapes and the four verbs at
    least).
34. **Q2, the census nobody is asked for.** Panel 202's C1 was measured on
    *the 25 tracked programs whose modules bind headers of their own in two
    modules*. My approximation, `case_namers.sh` over every header inside a
    multi-module `.case/` program and under `examples/`, counts the `.hero`
    files of the same program with an `extern "<file>"` line naming it.
    Result: 183 headers; 7 named by two files of one program, **none
    holding a top-level static object**; 4 holding one, each named by one
    module (two of the four are the same file name in two cases). It reads
    `extern` lines only, so it does not count the record reach and does not
    count function-local statics. *Repair*: ask the CE for the real census,
    the program roots whose header with any static object is read by two or
    more units, so a proposed refusal comes with what it would refuse.
    **Must repair** (one line).
35. **Q2, routes to ONE shared object without a `.c` file**, none listed.
    This is the ffi brief's second half (*can a program give that object a
    definition at all*), and the seat should attack these three:
    - (i) a definition header named by one module's group and a declaration
      header named by the others. This breaks as soon as another module
      spells a record of the first group (finding 28): then C2 refuses or
      the definition doubles;
    - (ii) `__attribute__((weak))`, which ld64 and ELF linkers merge to one
      copy. Would C2's check refuse it as "an object no declaration of
      which is `static`" (`defined_twice.hero:22`), a false refusal of a
      correct program? Unrun;
    - (iii) `-fcommon` tentative definitions, which panel 202 measured as
      platform-dependent.

    **May stand**, but it would sharpen Q2.
36. **Q3: the split that decides it is "defined in the unit" against
    "declared only in the unit", and the answer depends on the platform.**
    Two probes I ran, each a few lines of C with `clang -fsyntax-only` and
    no Heroes build:
    - `capture.c`: a header's `static inline long h_other_f(long a) {
      return 666; }`, then the unit's prototype `long h_other_f(long);`
      (the shape of another module's mangled function that a unit declares
      and does not define), then a call. **exit 0 under `-Weverything` on
      `arm64-apple-macos`, `aarch64-linux-gnu` and `x86_64-pc-windows-msvc`**.
      C11 6.2.2p4-5 gives the later declaration the earlier internal
      linkage, so the call goes to the header's body in silence. Whether a
      Heroes unit reaches the same silence is **unrun**: `cli/own_names.hero`
      acts *only after clang refused*, and clang does not refuse here.
    - `redecl.c`: an external declaration (as `heroes_runtime.h`'s, read
      before the groups) and then a `static inline` of the same name.
      `error: static declaration of 'hero_x' follows non-static
      declaration` on the Darwin and Linux targets, but **exit 0, even
      under `-Werror`, on `x86_64-pc-windows-msvc`**. The tree records the
      same: `cli/two_ways_ask.hero:42-51`, defect 642, measured on the box.

    So "refused by clang, or silently one of the two?" has a third answer,
    "refused here, silent on Windows", and the CE brief has no platform
    clause at all. Add as shapes: a door named as a C library function the
    unit's own C calls (`memcpy`, `memmove`, `memset`, `strlen`, per
    generated-c.md § Arithmetic and memory), and a door macro named as a
    runtime name (the guard is `heroes_guard_open.h` with
    `emit/macro_guard.hero`; `heroes_reserved_open.h`, defect 2333).
    *Repair*: give the CE the split, the Windows target (a
    `--target=x86_64-pc-windows-msvc -fsyntax-only -I runtime` probe runs
    on this Mac, since `hero_os.h` includes only `heroes_runtime.h`; else
    the box through `python3 -I docs/platforms/windows/power-on.py`; else
    write *unrun on Windows*), and the modules `cli/own_names.hero`,
    `emit/shadowed.hero` and `emit/bound_type.hero`. **Must repair.**
37. **Q4 asks the weak question.** "Whether two emissions are the same
    bytes" is the determinism suite's question, and the header's text is
    not in the emission. The strong question is panel 202's R3: does
    `--emit-c`'s one file mean the program `build` builds, for Q2's own
    program (finding 27)? A smaller point: the program's sources key
    (`emit/provenance.hero:8-14`: module, library and runtime rows only)
    does not cover the program's own headers, so under (c) an edit to the
    door changes no program's key. *Repair*: Q4 becomes "the one file
    against the units, on Q2's program", with the key as a sub-question.
    **Must repair** (the first half).
38. **Q1, the shapes beside** the five listed. The five cover nested and
    tagged. Add:
    - one field;
    - empty, and a handle (`tag` with no fields);
    - padded (panel 215 zeroes padding before a lend, but what of a record
      passed by value?);
    - an all-float record of up to four members (the arm64 homogeneous
      aggregate);
    - a record over 16 bytes (passed indirectly);
    - a bit-field, a flexible array member, a `#pragma pack` record;
    - a `_Generic` macro API.

    And **a Heroes record that is not a group's**. The proposal says
    *the program's records by pointer*, but spec § 13 says *a group's
    `record` is the header's struct*, and a header cannot name the
    mangled type of any other record. The text probably means "the group's
    records"; the seat should say so. **May stand** (the last point is a
    one-word repair to the proposal).
39. **Q6, beside it**: a C++ library's static archive behind a C API needs
    libc++ on the link (`link "c++"`, or `pkg-config`'s `Libs.private`); a
    C API header guarded by `#ifdef __cplusplus extern "C"`; and an
    exception thrown through a C API (spec § 13 already speaks of C leaving
    a callback's frames by an exception). **May stand.**
40. **The diff leaves design.md contradicting itself.** `grep -c -i shim
    docs/design.md` → 13 lines, in 8 passages (527; 648-653; 3154;
    3156-3162; 3176; 3186; 3226, *SQLite needs no shim*; 3693, panel 033's
    private-field row). Besides the two passages the diff replaces:
    - 526-527: *Modern C++ libraries are reachable only through a C shim
      you write yourself*, the accepted cost of level 1;
    - 3153-3154: *C++ libraries are still reachable only through a shim*;
    - 3172-3176: *This solves struct-passing-by-value, out-parameters, and
      callbacks in one place, and it is the only realistic route to C++
      libraries, since `extern "C"` wrappers are the same pattern*;
    - 3186: *free it explicitly through a shim function*.

    Outside design.md, `README.md:179` says the FFI *binds raylib, SDL,
    SQLite and curl with no shim*, while `examples/curl` uses
    `curl_bound.h`, which the adopted text calls a shim. That is an
    outward-facing text. *Repair*: list the passages in the shared brief so
    the seats judge the whole change and the synthesis drafts each one.
    **Must repair** (a list, not a rewrite).
41. **Lane.** The panel skill keeps the soundness lane for a change with *no
    surface, no diagnostic and no spec token*. Q2 asks the CE to propose *a
    refusal by the compiler*, which is a diagnostic class. The tree's
    practice since panel 215 (`cli/shadowed_own.hero:19-22`, defect 2638,
    the coordinator's ruling) closes a measured class with a refusal at
    once, as a `blocking` defect. *Repair*: one line saying a hole found is
    filed `blocking` and closed by the defect route, or that it widens the
    sitting, so the seats know what proposing a refusal leads to. **May
    stand.**
42. **The split between the seats.**
    - The CE has no platform clause, and Q3 needs Windows (finding 36).
    - No seat is asked the census (34), whether the adopted sentence is
      true (28), the strong Q4 (37), or the other passages (40).
    - Q2 goes to both seats from two sides, which is good. The ffi seat's
      Q2 program is the natural witness for the CE's Q4, but the rules
      forbid reading the other seat's copy, so the CE must build its own;
      say so to avoid a stalled seat.
    - Q3's names are something the ffi seat will meet while writing doors,
      yet the question is assigned to the CE alone. That is acceptable if
      the Windows half is added.
43. **Lowest priority.** A door header edited between two warm builds is
    already caught by each unit's dependency listing
    (`cli/units.hero:22-31`, defect 134), so it is probably not a hole. A
    seat can confirm it in one rebuild. **May stand.**

## Must repair before launch

- **26**: the starting modules. Three of the four are diagnostics, not
  header placement; name `emit/unit_plan.hero` and its neighbours.
- **27**: cite panel 202 (C1's skip of `static`, C2's *define it once*
  note, R3's one-file *by construction* branch).
- **28**: the adopted sentence is narrower than the compiler (the record
  reach, design.md:2834-2835); ask whether it is true.
- **33, 34**: Q2's nested shape (64 headers with a function-local static),
  the reached shape, the four verbs, and the census.
- **36**: Q3's defined-against-declared split and the Windows target (both
  probed above with plain clang); a platform clause for the CE.
- **37**: Q4 becomes panel 202 R3's question on Q2's program.
- **21**: "no package of the tree holds a header" is true of Rebel's
  library only; 27 golden package headers exist; give the CE Q5's real
  modules.
- **29**: the example door rebinds `sqlite3_open`, which the tree binds
  directly; tell the ffi seat.
- **30**: on Darwin a leak is `leaks --atExit` at `-O0`, not `--sanitize`.
- **31**: `TMPDIR` inside the copy (the hard stop on files outside the
  root).
- **40**: list design.md 526-527, 3153-3154, 3172-3176 and 3186, and
  README.md:179, as passages the change makes false.

## May stand

- 1 (status not empty because of the briefs themselves); 9 (six grep
  lines, not four; add 3177); 14 (`header_state.hero` is 240 lines); 17
  (cite the milestone page for 7d); 18 and 19 (`uname`, the Docker tag); 20
  (two SQLite headers); 22 (`extern "shim.c"`, unrun); 23 (the C++ search
  command); 24 and 25 (wording that leans); 32 (panel 214's forms, 4,315
  names); 35 (one-copy routes); 38 and 39 (more struct and C++ shapes); 41
  (the lane note); 43 (the cache).
- Every number, path and count the briefs carry reproduces when run again
  (section A). What fails is framing, not arithmetic.
