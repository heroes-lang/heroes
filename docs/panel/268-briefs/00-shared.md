# Panel 268, shared brief: a program's own C shim is a header of its own

Soundness lane (`compiler-engineer`, `ffi-pragmatist`), **retro-record**: the
author has decided (answer *7d* of 2026-12-07 to decision 3169,
https://github.com/heroes-lang/heroes/issues/3169, task 3009; the answer is
recorded at `docs/roadmap/milestones/M-homed-issues.md:172-175`). Record real
objections; do not stage dissent. A seat that finds the route unsound says so,
with the program that shows it, and that is a veto on soundness, never a price.

Written 2026-12-07 at HEAD `6b1962506f2b63da42a59d1303e052550b22e2f4`
(`git rev-parse HEAD`); `git status --porcelain` lists only this sitting's
briefs folder; trunk compiler `heroes 0.7.0` / `sources 707cc79a163d36d5`
(`./heroes --version`). Repaired the same day after the completeness critic's
first pass, `docs/panel/268-reports/critic-briefs.md`, which every seat may read.

## The proposal, as a diff of design.md

design.md §4.19 (`sed -n 3156,3181p docs/design.md`) reads today:

> **For C++ and awkward struct-passing, write a thin C shim** (how it is
> compiled is **undecided** — panel 036 deferred both candidates, `heroes cc`
> and a `compile "shim.c"` clause, ...): a `.c` file that exposes plain
> functions taking scalars and opaque pointers.

followed by a `/* sqlite_shim.c */` example and a paragraph calling the shim
*the only realistic route to C++ libraries*. Its list of FFI points, point 2
(`sed -n 648,657p docs/design.md`), says *a `.c` file exposing plain functions,
compiled by a route §4.19 leaves undecided*.

The route adopted, (c) of decision 3169, replaces both. **The sentence below is
the coordinator's draft, and whether it is TRUE of the compiler is part of your
question**:

> **A shim is a header of the program's own**: `static inline` functions
> taking scalars, opaque pointers and the program's records by pointer,
> compiled with every unit that reads the header (the unit of the module whose
> `extern` group names it, and each unit that spells one of that group's
> records, design.md `sed -n 2833,2836p docs/design.md`), under that unit's
> flags and checks. No `.c` file, no `heroes cc`, no `compile` clause. A C++
> library is reachable through a C API it ships; one with none stays out of
> reach until a program the chain owes needs it, and a `compile "shim.c"`
> clause on a group's head line (panel 036's P2) is the candidate then.

The example becomes a header holding a door no ordinary group can replace. The
old example's `sqlite3_open` needs none: `examples/sqlite/main.hero:67` binds it
directly (`sed -n 65,68p examples/sqlite/main.hero`). `sqlite3_mprintf` is
variadic (`grep -n 'sqlite3_mprintf' "$(xcrun --show-sdk-path)/usr/include/sqlite3.h"`),
and design.md refuses every argument past a `...` (`sed -n 4126,4136p
docs/design.md`), so it binds only through a door. The draft, which the
ffi-pragmatist compiles and corrects:

```c
/* sql_quote.h, beside the module whose group names it */
#include <sqlite3.h>
/* sqlite3_mprintf's "%Q": the text quoted as an SQL literal, NULL as NULL;
 * the caller frees the result with sqlite3_free. */
static inline char *sql_quote(const char *text) {
    return sqlite3_mprintf("%Q", text);
}
```

**Other sentences the change makes false**, which the synthesis must amend in
the same commit (each read with `sed -n`): design.md 526-527 (*reachable only
through a C shim you write yourself*), 3153-3154 (*C++ libraries are still
reachable only through a shim*), 3172-3176 (the paragraph after the example),
3186 (*free it explicitly through a shim function*), and `README.md:179` (*an
FFI that binds raylib, SDL, SQLite and curl with no shim*, while
`examples/curl/curl_bound.h` is a door). Say whether you read any of them
differently.

The two alternatives the author did not take, for the record: **(a)** `heroes
cc`, a verb compiling a `.c` file (`./heroes cc` exits 2 with `error: unknown
command`, run while writing this); **(b)** a `compile "shim.c"` clause, a new
word of the surface (`grep -n '"compile"' compiler/keywords.hero
compiler/foreign_words.hero` prints nothing). Whether `extern "shim.c"` (a `.c`
file named as a group's header) builds today is **unrun**: a question below.

## What the tree already does, each measured while writing this

- **The route is practised.** `git ls-files examples rebel/examples
  tests/golden | grep -E '\.h$'` lists 1,106 headers: 2 under `examples/`, 0
  under `rebel/examples/`, 1,104 under `tests/golden/`. `xargs grep -l 'static
  inline'` finds 2 of the 2 under `examples/` and 728 of the 1,104. The same
  `git ls-files` with `grep -E '\.(c|cpp|cc|cxx)$'` counts 0 C or C++ sources.
- **The two program headers**: `examples/curl/curl_bound.h` (31 lines), a door
  `net_set_url` over the variadic `curl_easy_setopt` (defect 2421, panel 243's
  R1), named at `examples/curl/main.hero:47`; and `examples/gallery/13-lease.h`
  (7 lines), which holds **a `static` object**, `static const char
  *label_kept_by_c;`, and two `static inline` functions over it, named at
  `examples/gallery/13-lease.hero:15`.
- **Static objects in headers, two counts and neither a census**: 169 of the
  1,104 golden headers define one at the top level (`xargs grep -lE '^static
  [A-Za-z_][A-Za-z0-9_ ]*\**[A-Za-z_][A-Za-z0-9_]*( *=[^(]*)?;'`); 53 hold an
  indented `static` declaration of the same shape, a `static` object inside a
  function among them (the same regex with `^[[:space:]]+static`), 65 by the
  looser `grep -lE '^[[:space:]]+static '`; the critic read 64 by its own
  command. A check that reads only top-level declarations sees none of the
  second kind.
- **Packages and headers**: `git ls-files rebel/library | grep -cE '\.(h|c)$'`
  prints 0, so no package of Rebel's library holds a header; but `git ls-files
  tests/golden | grep -E 'heroes\.packages/.*\.h$'` lists 27 headers of fetched
  packages inside golden programs, 13 of them holding `static inline`, and the
  compiler has rules for a header a package ships: `compiler/cli/package_stand_in.hero`,
  `compiler/cli/package_units.hero`, `compiler/cli/shadowed_own.hero`.
- **A tension the sitting must read**: design.md line 594 says *no package
  ships C of its own* (`sed -n 590,598p docs/design.md`); panel 234's own
  sentence, `docs/panel/234-the-core-packages-*.md` line 421, says **no package
  ships platform C of its own**, and its R8, line 443, gives packages *a
  `static inline` rename in a header of the package's own*.
- **design.md already prescribes a header door**: `grep -n 'static inline'
  docs/design.md` prints six lines: 655 (a function-like macro, panel 185's
  R1), 2767 (the note of `error[ffi_macro_name]`), 2817 (a rename in a
  package's header, panel 234's R8), 3177 (the macro sentence of §4.19), 4131
  (an argument past `...`, panels 243 and 245), 4692 (`sqlite3_exec` once bound
  through 28 lines of `static inline`, with no build rule).
- **Panel 202 ruled this ground**:
  `docs/panel/202-every-verb-cuts-a-program-s-c-by-module-and-what-two-modules-headers-disagree-on-is-told-before-the-link.md`.
  Each module's unit reads its own groups' headers and the headers of the group
  records it spells (`sed -n 6,17p compiler/emit/unit_plan.hero`). Its C1 skips
  `static` definitions as each unit's own (`sed -n 12,14p
  compiler/cli/two_ways.hero`), a ruling about functions; its note for an
  object defined in two units says *declare it `extern` in the header and
  define it once, or bind the header from one module* (`sed -n 140,146p
  compiler/cli/defined_twice.hero`), and under route (c) there is no `.c`
  file to define it once in; its R3 asks the one-file emission only where a
  unit reads other headers than the one file, a program whose units read the
  one file's headers being *the units' program by construction* (`sed -n
  12,15p compiler/cli/one_file.hero`).
- **Where a header enters a unit**: `compiler/emit/unit_plan.hero` decides it;
  beside it `compiler/emit/unit.hero`, `compiler/emit/externs.hero`,
  `compiler/emit/macro_guard.hero`, `compiler/emit/guarded_names.hero`,
  `compiler/emit/header_region.hero`, `compiler/emit/header_state.hero` (240
  lines, `wc -l`, the pragma state a header leaves), `compiler/cli/units.hero`.
  `compiler/emit/header_reach.hero`, `ffi_build.hero` and `ffi_lookup.hero`
  are diagnostics (the critic's reading; verify it). Start there; this list is
  not a claim that nothing else matters.
- **The runtime's names**: `git ls-files runtime | grep '\.h$' | xargs grep
  -ohE '\bhero_[A-Za-z0-9_]+' | sort -u | wc -l` prints 1,596 distinct `hero_`
  identifiers; the critic counted 4,315 by panel 214's name forms. The example
  the proposal replaces names its functions `hero_sqlite_open` and
  `hero_sqlite_exec`.
- **The deferral**: panel 036, `sed -n 18,24p docs/panel/036-the-ffi-ladder.md`
  (P2) and `sed -n 272,282p` (both candidates *deferred for want of an
  acceptance test*).

## The questions, each answered by a program built and run

1. **Struct shapes.** A record by value in and out, a union, a nested record,
   a record holding an array, a callback receiving a record by value, a
   function returning a record by value: which bind directly through an
   ordinary group today, and which need a door? Build each.
2. **Static state across units.** A header with a `static` object (as
   `13-lease.h`) read by **two units of one program**, one writing it through a
   door and the other reading it: one copy or two? Attack the shapes beside
   it: the object at the top level and inside a function; the header named by
   both modules' groups, and named by one but reached by the other through a
   record it spells; the program under `build`, `run`, `test` and
   `--emit-c`. If two copies, what does the program print or do, plain and
   under `--sanitize`, and does the compiler say anything? Then the routes to
   one shared object without a `.c` file (an `extern` declaration, a weak or
   common definition, the header named by one module only), each built. And a
   census: how many tracked programs read a header holding a `static` object
   from two units? Robustness (design.md §1.12) outranks every other
   consideration here.
3. **Names.** A door **defined** with a runtime name (`hero_...`) or a name the
   emitter writes into the unit, and a door named as a function the unit only
   **declares**: refused by clang, or silently one of the two? On this Mac and,
   by `clang -fsyntax-only --target=x86_64-pc-windows-msvc` at least, for
   Windows (defect 642 records a Windows-only silence of this kind).
4. **`--emit-c`** of Q2's program: does the one file mean the program `build`
   builds (panel 202's R3), or does it hold one copy of the static object where
   `build` holds two?
5. **Packages.** Does the compiler treat a header a package's group names
   differently from a program's (the three `cli/` modules above)? Say what
   design.md line 594 should read, given panel 234's R6 and R8.
6. **C++.** A C++ library that ships a C API: does it bind through an
   ordinary group? A header that is C++ only: what does the build say? Write
   the search you made for such a library on this Mac (for example
   `pkg-config --list-all`, `ls /opt/homebrew/include`) and what it found.
   And does `extern "shim.c"` build, and what does it compile?
7. **Flags.** A door with a bug of its own (a write past a buffer): caught
   under the program's `--sanitize` like the program's own code? The same door
   at `-O0` and `-O2`. A leak in a door: on this Mac `--sanitize` has no leak
   detector; the instrument is `leaks --atExit -- <binary>` on the plain `-O0`
   binary (`sed -n 385,392p .claude/rules/c-boundary.md`).
8. **Warnings.** A plain `static` function a header defines and nobody calls;
   a door clang warns about: what does the build say, and is that the right
   answer?

## Rules every seat follows

- **Work only in your own copy**, `.claude/worktrees/panel-268-<seat>/`, a
  detached worktree of the HEAD above that the coordinator created for you.
  Build your own compiler inside it from the seed, `clang -I runtime
  seed/heroes.c runtime/runtime.c -o heroes`; never use the trunk's `./heroes`
  or the other seat's copy; never read, build or run inside the other seat's
  directory. If you must change `compiler/`, rebuild with `./heroes build
  compiler/main.hero -o heroes-next` inside your copy.
- **No file outside the repository's root.** Not `/tmp`, not a scratchpad. A
  plain `clang x.c -o x` writes a temporary object to the system's temporary
  folder, so **before your first command set `export TMPDIR=<your
  copy>/tmp` (and `mkdir -p` it)** in every shell you start.
- **Write your report as you go**, `docs/panel/268-reports/<seat>.md` in the
  main checkout (`/Users/joseph/Temp/heroes/heroes-lang/`), so a stopped seat
  leaves what it had. Every number in it names the command that produced it; a
  claim you could not run is written as *unrun*.
- **No paid run** (no `claude -p`, no API call, no cloud run). **Never print a
  credential**: `gh auth status` if you must know, never `gh auth token`.
- **A program that may not end** is built with `heroes build` and its binary
  run under `timeout 30`, output to `/dev/null` or through `head -c 65536`.
- **A refusal you propose is a new diagnostic**, which this lane cannot adopt
  (a diagnostic class is a full panel's): propose it with the program it
  refuses and its cost, and the synthesis files it as the defect or the sitting
  it owes.
- **Platforms**: this Mac is Darwin arm64 (`uname -m`). Docker images present:
  `docker images | grep heroes` lists `heroes-linux:latest` and
  `heroes-linux-gtk:arm64` (read 2026-12-07); use one only where an answer
  depends on the platform, and write *unrun on Linux* or *unrun on Windows*
  otherwise.
- Read `.claude/rules/c-boundary.md` before you judge.
- Report structure: verdict (adopt / adopt with conditions / veto), the
  answers to the questions assigned to you with the commands, the conditions,
  one falsifiable prediction with the milestone at which it is checkable, and
  what you would have asked that this brief did not.
