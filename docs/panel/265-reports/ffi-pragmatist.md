# Panel 265, ffi-pragmatist's report

Written as it went, 2026-12-03, from the tree at `9f181da26002bf6eeb660c31c7fb24fd9bd9228c`.
Builds ran in my own copy, `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/p265-ffi-pragmatist/`
(`git archive` of that commit), each build under `lockf -k .../locks/stage2-b`. Every scratch C file
named below is under that copy's `probe/` folder. Machine: this Mac, `Apple clang version 21.0.0
(clang-2100.4.1.1)`, `arm64-apple-darwin27.2.0` (`clang --version`). No duration is measured here.

**A breach of the brief's rule, said first.** My first six `zig cc` runs (point 5) ran before I set
zig's cache folders, and zig wrote **1,507 files, 24 MB**, into `~/.cache/zig`, outside the
repository's root (`find ~/.cache/zig -newer probe/nbody.c -type f | wc -l`, and `du -ch` over that
list; `probe/nbody.c` was written at 20:40:57 and the runs followed within a minute). Every later zig
run set `ZIG_GLOBAL_CACHE_DIR` and `ZIG_LOCAL_CACHE_DIR` to `probe/zigcache` and wrote 0 files there
(`find ~/.cache/zig -newer probe/zig-stamp -type f | wc -l`, 0, read after each later run). I did
not delete the 1,507 files: removing them is a destructive operation and the hard stops ask for it.
The command above lists them for whoever decides.

## Which binding, and why

The program directories of `examples/` whose `extern` lines carry a `link`, by the commands file's
walk with `grep -E '\blink\b'` added: `examples/curl` (`curl_bound.h`, `curl`), `examples/ledger`
(`sqlite3.h`, `sqlite3`), `examples/nbody` and `examples/spectral` (`math.h`, `m`),
`examples/sqlite` (`sqlite3.h`, `sqlite3`). The critic's 5 stands. **One framing note**: on this
Mac `libm.tbd -> libSystem.tbd` (`ls -la $(xcrun --show-sdk-path)/usr/lib/libm.tbd`), so two of the
five link the platform's C library itself, and three link a library outside it.

Taken: **`examples/sqlite`**, as point 1's binding: it is design.md §4.19's architecture test and
spec § 13's example, it binds the SDK's real header with no shim of this project's, and it carries
two `#define` constants, two handle records, three `@` out-parameters and an `i32` parameter
against C's `int`. Beside it, for points 2, 4 and 5 only: `examples/curl` (its door is a `static
inline` body, the one part of a binding whose machine code clang must write), `examples/nbody`
(libm, for the cross-target runs), and raylib 6.2 from Homebrew (`/opt/homebrew/include/raylib.h`),
which no example binds, for by-value records.

## 1. Where the header check lives, on `examples/sqlite`

**Built.** `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes` (exit 0), then
`./heroes build compiler/main.hero -o heroes-next` (exit 0); both print `heroes 0.7.0`,
`sources 6b0849574984312f`, so the seed was the tree's fixpoint. `heroes-next build
examples/sqlite/main.hero --emit-c` and the seed compiler's emission are byte-identical (`cmp`).
Built and run cold: `rows: 3`, `longest: 6`, exit 0.

**In the emitted C** (559 lines, `probe/sqlite-stage2.c`), the check is three kinds of line, all
compiled by the same clang run that writes the program's machine code:

- the result check, one per function, an unevaluated operand (`:179-185`):
  `_Static_assert(HERO_RET_INT(sqlite3_prepare_v2((sqlite3 *){0}, 0, (int32_t)0, (sqlite3_stmt * *)0, 0)), "heroes-ffi-return sqlite3_prepare_v2 i64");`
- the parameter check, one probe per function under 73 `#pragma clang diagnostic error` lines that
  make clang's conversion warnings errors (`:256-263`):
  `static void hero_ffi_probe_h_main_sqlite3_prepare_v2(sqlite3 * hero_a0, const char * hero_a1, int32_t hero_a2, sqlite3_stmt * * hero_a3, const char * * hero_a4) { (void)(sqlite3_prepare_v2)(hero_a0, hero_a1, hero_a2, hero_a3, hero_a4); }`
- the constant, read where it runs: the accessor `h_main_SQLITE_OK` holds
  `_Static_assert(HERO_RET_INT(SQLITE_OK), ...)`, `_Static_assert(__builtin_constant_p(SQLITE_OK), ...)`
  and, inside the region that makes C's undefined values errors, `return SQLITE_OK;` at
  `#line 32 "examples/sqlite/main.hero"`. **The value is never transcribed: clang expands the macro
  in the code that runs.**

**And the call that runs is checked too.** Four wrong bindings, each a one-line `sed` of the
example, each `heroes-next build <file> --emit-c` (`probe/wrong/`):

| change | exit | the compiler's word | clang's errors in the emitted unit, compiled by hand |
|---|---|---|---|
| `length: i64` against `int` | 1 | `ffi_parameter_type` | `main.hero:80` (the probe) **and `main.hero:95`, the call in `first_int`**, `-Wshorten-64-to-32` |
| `column: u32` against `int` | 1 | `ffi_parameter_type` | `main.hero:82` (the probe) **and `main.hero:108`, the call**, `-Wsign-conversion` |
| `sqlite3_finalize -> f64` | 1 | `ffi_return_type` | `static assertion failed: heroes-ffi-return sqlite3_finalize f64` |
| `constant SQLITE_ROWS: i64` | 1 | `ffi_unknown_name` | `use of undeclared identifier 'SQLITE_ROWS'` in the accessor |

(A fifth, `sqlite3_step -> cstr`, was refused by the checker first, `type_mismatch`, because the
program compares its result.)

**In the questions the compiler puts to clang before it emits**, from a run: a `clang` first on
`PATH` that logs its arguments and exit status and runs `/usr/bin/clang` (`probe/bin/clang`), and a
cold build of the example in a fresh folder. `heroes-next build main.hero --emit-c` in
`probe/cold-ok/` made **26 clang calls**; `heroes-next build main.hero -o sqlite-bin` in
`probe/cold/` made **30**. Flags read from each call's response file:

- **`-ast-dump`: 2 calls in the emission, 3 in the binary build.** `cli/pointee.hero`
  (`-ast-dump=json -ast-dump-filter=hero_ty_` over `extern __typeof__(*sqlite3_prepare_v2)
  hero_ty_sqlite3_prepare_v2;`, one line per bound function) and `cli/value_c2.hero`
  (`-ast-dump=json` of `init-<key>/base.i`); the binary build adds `cli/defined_twice.hero`
  (`-ast-dump` of `defined/`).
- **`-fsyntax-only`: 5 calls in the emission.** The two dumps above, `cli/pointee.hero`'s check unit
  (its `_Static_assert`s include `heroes-ffi-pointee-depth sqlite3_prepare_v2 statement handle
  sqlite3_stmt *` and `heroes-ffi-writable ... const char *`), `cli/declared_ask.hero`'s question
  (exit 1 by design: its answer is clang's list of names a unit without the group's header does not
  declare), and `cli/front_check.hero`'s `-fno-wrapv` pass over the unit, owed because
  `SQLITE_OK`'s accessor holds the value region.
- **`-fdump-record-layouts`: 0 calls.** Both of sqlite's records are handles with no fields, so the
  layout screen has nothing to vouch for (`cli/layout.hero`). This binding never passes through it.
- **Not in the brief's three, and load-bearing**: 15 preprocessor-only calls in the emission (`-E`,
  `-M`, `-dM`, `-dD`: `cli/bound_ask.hero`'s macro meanings, `cli/pragma_ask.hero`, the `shadowed`
  and `reads` folders, the runtime's dependencies), and **panel 216's value probe, which preprocesses
  the unit, compiles the accessors under
  `-fsanitize=signed-integer-overflow,float-cast-overflow,shift,integer-divide-by-zero` with traps,
  links a driver and RUNS it** (`cli/value_ask.hero`; `probe/cold/build/value-*/verdict.txt` reads
  `trap 0`). That check is clang's code generation, executed on the host. The binary build adds the
  link with Apple's map, which `cli/supplied.hero` reads to ask who supplied each name.
- **Which call refuses a wrong binding**: for all four wrong bindings, the unit's own compile (`-c`
  of `tu-<key>/unit-<key>.c`) is the first refusal; `cli/header_ask.hero` and
  `cli/switch_ask.hero` follow to decide who is blamed. So for this binding **the verdict is the
  emitted C**, and the `cli/` questions are its supporting readers.

## 2. The route: clang kept as the reader, the machine code made by something else

Asked of clang's front end alone, with no code generated (`-fsyntax-only` and its dumps), and then
of its code generator for comparison. Each line is a run.

| what clang derives today for a binding | the reader-only route | the run |
|---|---|---|
| each function's signature | **kept**: `int (sqlite3 *, const char *, int, sqlite3_stmt **, const char **)` from `-ast-dump=json` | `probe/route/sqlite_reader.c` |
| an integer constant's value | **kept**: `SQLITE_OK` 0, `SQLITE_ROW` 100, an enumerator's `ConstantExpr` | same file; the compiler already does this for a fetched package (`cli/constant_dump.hero`) |
| a record's layout | **kept**: `Rectangle` 16 bytes, align 4, four floats, identical for `arm64-apple-macos14` and `x86_64-pc-windows-msvc` | `-Xclang -fdump-record-layouts-complete` on `raylib_calls.c` |
| a float constant | **lost**: `HUGE_VAL` and `NAN` dump as a `CallExpr` of `__builtin_huge_val` and `__builtin_nanf`, no value, also as a C23 `constexpr` | `constants_reader.c`, `c23_reader.c` |
| a record constant, a pointer constant | **an expression tree to evaluate**: raylib's `RED` a compound literal, `SQLITE_TRANSIENT` a cast of `-1` | `constants_reader.c` |
| the call's lowering of a by-value record | **lost, per target**: `DrawCircleV(Vector2, float, Color)` is `([2 x float], float, i64)` on Apple arm64, `(<2 x float>, float, i32)` on Linux x86-64, `(i64, float, i32)` on Windows x64; `GetCollisionRec` returns through `sret` with both records by pointer on Windows alone | `clang -target <t> -S -emit-llvm raylib_calls.c`, four targets |
| who extends a narrow integer | **lost, per target**: `short f(short, unsigned char, _Bool)` is `signext`/`zeroext` everywhere on Apple arm64 and Linux x86-64, nowhere on Linux arm64, `_Bool` alone on Windows x64; and raylib's `bool IsKeyDown` returns `zeroext i1` on Apple arm64 and plain `i1` on Linux arm64 | `narrow.c`, `raylib_calls.c` |
| a door's body (`static inline`) | **lost**: `net_set_url` is `t _net_set_url` in the program's own object, holding `mov w1, #0x2712` (`CURLOPT_URL`, 10002) and the URL stored at `[sp]` (Apple's variadic); libcurl's stub has no such name | `clang -c curl_door_use.c; nm; objdump -d` |
| the check of the call that runs | **lost**: the check unit would check a probe; the code that runs is the other generator's | point 1's table, `:95` and `:108` |
| panel 216's value probe | **needs clang's code generator anyway**, compiled and run | point 1's log |

**What the route keeps**: the declaration check, whole for sqlite (handles, `int`, pointers and
integer constants have nothing else to lose). **What it loses**: the identity of the checked C and
the code that crosses. Everything in the *lost* rows is a fact clang's code generator derives and
the second generator would transcribe: the binding's record or signature, re-spelled in another IL
from clang's dump, then lowered by an ABI implementation that is not the one the library was
compiled with and that no check of this project compares with clang's. That is design.md
§3.2's *every FFI signature transcribed by hand with nothing verifying it*, moved from the author's
hand to the compiler's. **The tree already measured the same limit once**: spec § 13 lets a
fetched package's constant be read only from the front end, and so *never a float, a record or one
read through an enumerator or object*.

**So a reason worded *a second backend loses the header check* is refuted by the run above**:
`sqlite_reader.c` keeps the check of sqlite's declarations with no C compiled. The reason the
boundary supports is narrower and true: *a second code generator transcribes what clang's code
generator derives, so the C clang checked is no longer the code that crosses the boundary.*

## 3. Q-A from the boundary's side: is there a fact that makes the refusal wrong?

**Searched**: `.claude/rules/platforms.md`; `.github/workflows/ci.yml`'s matrix (line 412: Linux
x86-64 `ubuntu-26.04`, Linux arm64 `ubuntu-26.04-arm`, Darwin arm64 `macos-26`, Windows x86-64
`windows-latest`; every leg builds `clang -I runtime seed/heroes.c ...`, line 650); and `git grep
-i -E '\b(android|ios|freebsd|openbsd|riscv|risc-v|wasi|emscripten|plan ?9|haiku|illumos|solaris)\b'`
over `docs/roadmap`, `ROADMAP.md`, `docs/design.md` and `.claude/rules`: 0 files (the one hit in
design.md, `:4393`, is the word *ratios*). A further target the roadmap names, wasm
(M-online-compiler), this Mac's Apple clang reaches: `wasm32` and `wasm64` are in
`clang -print-targets`, and `clang -target wasm32-unknown-unknown -c tiny.c` exits 0.

**And what that vocabulary missed, found afterwards** (CLAUDE.md § RUN IT: a negative claim rests on
the searcher's words). `git grep -c -i 'cross-compil'` led to
`docs/roadmap/milestones/M-microcontroller-verdict.md`, row 92, scheduled: the ESP32. Its page
(read, not run here) says Xtensa *lives only in Espressif's fork* of clang (`:52-53`), that
*Espressif ships a clang of its own* beside GCC (`:37`), and that Espressif's clang 21.1.3 compiled
the emitted C with 0 errors (`:77-79`, which does not name that compile's target). So the one named family upstream clang lacks still has a
clang that reads headers, and the RISC-V chips the author chose first are upstream clang's.

**Today, on the three platforms, no such fact stands in my search**: every platform the project
names has a C compiler that reads headers. And no class of binding was found that clang cannot check
and a non-C generator could: such a generator reads no header at all (issue 938: the IL *has no way
to include a C header*), so it can check only what some C front end reads for it. The classes
clang's check stops short of today, a variadic past `...` and a function-like macro, are reached
through doors (panel 243's R1, panel 245's R2, design.md §1.11 point 2), which are C bodies, which a
non-C generator cannot compile (point 2's row on `net_set_url`).

**The falsifier I would write in the row**: the refusal is wrong the day a platform this project
ships to has no C compiler that reads headers (no clang, no `zig cc`) and some other code generator
does run there; or the day a C library a Heroes program needs has a header clang cannot parse and a
route outside C could bind it with its ABI verified against the library's own. Both are readable by
the CI matrix and `heroes doctor`.

## 4. The wasm sentences, and Q-C

**Is the emitted C compiled to wasm by a C compiler a second backend?** From the boundary, no: it
is the first backend aimed elsewhere, and the check survives it. Run: `zig cc -target wasm32-wasi
-std=gnu11 -c` (its clang is `20.1.2`) compiled `examples/nbody`'s and `examples/sqlite`'s emitted
C with every assertion and probe in it at exit 0, reading wasi-libc's `math.h` and, for sqlite, the
SDK's `sqlite3.h` copied into `probe/sqinc`; a hand-made wrong libm binding (the result assertion
changed to `HERO_RET_INT`, the probe's parameter to `float`) and a wrong-sign sqlite probe were
refused there with the same errors as on this Mac. What is not there: `sqlite3.h` in wasi-libc
(`fatal error: 'sqlite3.h' file not found`), and the runtime linked for wasm (unrun).

**What a refusal of a second backend changes in the wasm sentences**:

- `:623` and `:888`, *wasm cannot call native C libraries*: unchanged and true; a wasm module calls
  a library built for wasm or a host import, never a native one.
- `:700-701`, *Frontend needs a wasm backend*, and `:4804-4805`, *Frontend requires a wasm
  backend*: **false as written, measured above**. The web needs a wasm *target*, which the C
  emitter and clang reach today. Under any refusal of a second code generator these two sentences
  must say *target*, or they contradict the refusal while stating a fact the run refutes.
- `:884-888`, *wasm interesting as a future backend*: a wasm code generator from the IR is what a
  wide refusal refuses; a wasm target of the C is not.

**Q-C's option 3, a refusal by property, *a code generator whose path leaves out clang's reading of
the headers*: too narrow.** Point 2's route keeps clang's reading and still transcribes the
lowering, the door bodies and the non-integer constants, so the property lets through the one
route whose loss is real. The property the boundary needs has two halves, each shown by a run here:

1. **no transcription**: the compiler that lowers a call reads the callee's prototype from the
   header itself (sqlite's two wrong widths refused at the call, `:95` and `:108`);
2. **one text**: the C clang checked is the C that is compiled (the probes, the accessors, the
   calls and the doors).

Worded for the row: *refused: any path in which code that crosses the C boundary is generated from
something other than the C that clang checked against the header.* It rests on spec § 13 and on
design.md §1.11 point 3, it refuses QBE, a wasm or `.ll` generator from the IR and the reader-only
route, and it leaves open the first backend aimed at another target and another C compiler reading
the same C (point 5 says what each of those owes).

**My verdict on Q-C**: adopt option 3 **reworded as above**, placed in Part 6 with point 3's
falsifier, with option 6's housekeeping (`.ll` and wasm-from-the-IR already stand in §3.2) and
`:700-701`, `:4804-4805` corrected to *target*. **Refuse option 2**, QBE by name: a C compiler
built on QBE (cproc, row 91's candidate) reads headers itself, so a refusal by name refuses a
compiler the boundary has no objection to, and admits a generator of another name that the boundary
does object to.

## 5. Q-D, the neighbours: does point 1's check survive each unchanged?

- **`zig cc`: the emitted check, yes, run.** Both examples' emitted C compiled at exit 0 for
  `aarch64-macos`, `x86_64-linux-gnu`, `aarch64-linux-gnu` (nbody), `x86_64-windows-gnu` and
  `wasm32-wasi`, and the hand-made wrong bindings were refused on `x86_64-windows-gnu` and
  `wasm32-wasi` with clang's own words (`static assertion failed ... heroes-ffi-return sqrt i64`,
  `-Wdouble-promotion`, `-Wsign-conversion`). **One part does not survive cross-compilation
  unchanged**: panel 216's value probe RUNS the accessors it compiles, and a probe built for another
  target cannot run on this Mac. A cross build owes that check a runner (the target or an emulator)
  or a stated narrowing; that is the one thing *`zig cc` remains interesting for future
  cross-compilation* (`:894`) would have to price.
- **A C compiler inside `heroes` (row 91)**: clang and lld inside, the Zig shape, keeps every check
  as it is (the run above is that shape). TinyCC or cproc as the compiler: neither is on this Mac
  (`which tcc cproc qbe`, none), so unrun. What the C shows: sqlite's emitted unit holds 73
  `#pragma clang diagnostic error` lines, 8 `_Generic`, 29 `_Static_assert`, 7
  `__builtin_constant_p`, 2 `__builtin_*_overflow`, 1 `__builtin_classify_type` (grep counts on
  `probe/sqlite-stage2.c`); the parameter check is clang's conversion warnings made errors by those
  pragmas, so under a compiler that does not read them the probes compile silently. I could not run
  that (`/usr/bin/gcc` here is Apple clang by its `--version`); row 92's page measured its half:
  *GCC 15.2 compiles the emitted C with 0 errors and 6 `-Wunknown-pragmas` for the emitter's
  clang-only diagnostic block* (`M-microcontroller-verdict.md:77-78`, read, not run here). So the check survives only
  where clang still reads the same C. **cproc on QBE** reads the header itself, which satisfies the
  first half of the reworded property; it is Linux and FreeBSD only by its README as row 91's page
  reads it (read there, not run).
- **tcc for development builds**: by `M-standalone-compiler.md:46-53` (read, not run) it lacks the
  overflow builtins, `__builtin_strlen`, `__builtin_classify_type` and `__atomic_always_lock_free`,
  so it needs a second emission from the IR. **From the boundary that is acceptable only where the
  boundary's lines are byte-identical in both emissions and clang still compiles the clang one**, an
  instrument nobody has written; without it, it is point 2's two texts again, and the value probe's
  constants would be computed by one compiler and run under another.

## Verdicts

- **The first half (never)**: no objection from the boundary. Nothing a QBE backend would add reaches
  a library C emission cannot, and every row of point 2 is a loss.
- **Q-A**: the falsifier of point 3, two clauses, both readable by the CI matrix and `heroes doctor`.
  Refuse a falsifier stated as *a second backend loses the header check*: refuted by
  `probe/route/sqlite_reader.c`.
- **Q-C**: adopt option 3 reworded (*code that crosses the C boundary generated from something other
  than the C that clang checked*), in Part 6; refuse option 2 (QBE by name).
- **Q-D**: `zig cc` and an embedded clang keep the check, the run-based value probe excepted under
  cross-compilation; tcc and cproc keep it only beside clang reading the same C.
- **The wasm sentences**: `:623` and `:888` stand; `:700-701` and `:4804-4805` say *backend* where
  the run shows *target*, and are corrected with the refusal.
- **Q-B, Q-E**: not asked of this seat. One boundary fact for Q-B: the boundary is the C emitter's
  by design (§1.11 point 3), so no sentence about the IR's agnosticism should claim the FFI as
  backend-neutral.

**My veto**: none on the decision. I would veto a Part 6 reason that says a second backend *loses the
header check*: it claims the boundary's protection is the declaration check alone, which the
compiler does not show (point 1: the call that runs is refused too) and which point 2's run refutes.

## Prediction

**Any route that generates `examples/curl`'s machine code without a C compiler cannot link
`net_set_url`**: the door exists only as clang-compiled code inside the program's own object (`nm
curl_door_use.o` prints `t _net_set_url`), and libcurl's stub exports no such name (`grep -o
_net_set_url $(xcrun --show-sdk-path)/usr/lib/libcurl.4.tbd`, empty). Scored by `nm` on the first
object such a route writes, or at once by anyone who finds a non-C generator that compiles a
`static inline` body from a header.

## Framing facts found false or incomplete

- The shared brief's *5 link an outside library*: on this Mac two of the five link `libm`, which is
  `libSystem` (`libm.tbd -> libSystem.tbd`); three link a library outside the C library.
- The ffi brief's point 2 frames the reader route as *keeps the check whole or not*: it keeps the
  declaration check whole for sqlite and loses the identity of checked and running code; the answer
  is in neither branch.
- The ffi brief's point 1 lists three of clang's question kinds: the binding also passes through 15
  preprocessor-only calls and a probe that clang compiles and the compiler RUNS, which the three
  counts do not show.
- design.md §1.11 point 2, *`inline` functions and `#define` constants are now reachable directly*:
  reachable by clang's code generator, which is what makes them reachable; under any other generator
  they are not (point 2).
