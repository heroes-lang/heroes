# Panel 266, compiler-engineer (written as it goes; started 21:22, 2026-12-03)

Copy: `.claude/worktrees/p266-compiler-engineer/` at `a35d46626`. Seed compiler built
there 21:20-21:21 (`clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`, real
24.57 s at load about 11; `sources 6b0849574984312f`).

## 1. Read (brief item 1)

Line counts, `wc -l` at `a35d46626`: `compiler/cli/layer.hero` 590,
`layer_reach.hero` 509, `layer_link.hero` 247, `whose.hero` 355,
`runtime_refused.hero` 62, `produce.hero` 504.

- `layer.compiled` (`layer.hero:127`) stops at the first member clang refuses:
  `toolchain.run_clang(...)?` at :143, so the archive is all members or none.
- `layer_reach.for_build` (:62) turns a `clang` error into *internal error: the
  platform layer did not compile* (:73-75) and fails the build.
- `layer_link.why_unbuilt` (:160) finds the member by `c_words.used` over its
  text and says *"the object this target builds of it ... defines it nowhere"*
  (:175), compiling nothing.
- `hero_printing.c:1865-1877`: `#if __has_include(<cups/cups.h>)`, then seven
  `_Static_assert`s **in the member's own text**. Weak symbols in `runtime/`:
  `parts/calls.c:148` and `parts/sigfiber.c:99,101`, none in `platform/`
  (`grep -rn '__attribute__((weak' runtime/`).

(continued below)

**Resumed 00:11 on 2026-12-04** after the usage limit stopped this seat at about
21:23; the first stage 2 build waited 6 min on the lock and then compiled a
half-written edit (exit 1), so the base was rebuilt clean from 00:12.

## 2. Two planted shapes, run (this Mac, Apple clang, the SDK's `cups/cups.h` present)

- **`#error` appended** to a copy's `platform/hero_printing.c` (the shared
  brief's reproduction, `build/p266-ce/rt-error`): `clang -M -MT dep` over it
  **exits 1** and writes no rule; so `reached_each` (one `-M` over all 43
  members, `reached_each.hero:46-48`) fails, `layer.reaches` is absent and
  **nothing is ever served warm** (`layer.hero:94`).
- **A `cups/cups.h` that disagrees** (`build/p266-ce/rt-cups/cups/cups.h`:
  `#include_next <cups/cups.h>`, then `cups_option_t` defined to a struct of
  four pointers): `clang -fsyntax-only` gives exactly one error, **located at
  `runtime/platform/hero_printing.c:1869:16`**, *static assertion failed ...
  cups_option_t's layout*, `16 == 32`; `clang -M` over it **exits 0** and lists
  the planted header among 12 `cups` rows.
- **So route (h), the cause read by where clang stopped, tells a false cause
  on the issue's own shape**: the stop is in the runtime's own text (the
  member's `_Static_assert`), the cause is the machine's header. (h) would print
  *internal error* for a machine's header, or, read the other way, would have
  to call the runtime's own `#error` the machine's. Measured, not inferred.

## 3. The base, run (`heroes-base`, stage 2 of `a35d46626`, `sources 0b0f88160f2fa982`, the shared brief's)

Stage 2 built 00:12-00:19 (real 408.17, user 147.27: it waited on the lock).
Outputs in my copy, `build/p266-ce/out/base-*.txt`, 00:19:29-00:19:55, load about 6.
`clock` is `tests/golden/run/the-platform-layer-clock-never-goes-back.hero`
(`hero_time` alone); `print` is
`tests/golden/run/a-program-taking-the-printing-member-links-at-every-level.hero`
(`extern "hero_printing.h" layer`, calls `hero_printing_last_error`).

| runtime | clock | print |
|---|---|---|
| the tree's | build 0, runs, *the clock reads: true*, run 0 | build 0, *printing: 0*, run 0 |
| `#error` planted in `hero_printing.c` | **build 2**, *internal error: the platform layer did not compile* | build 2, the same |
| `cups/cups.h` that disagrees | **build 2**, the same, clang at `hero_printing.c:1869:16` | build 2, the same |

## 4. Route (b) built in two stages, run

**Stage A, the archive of the members that compile** (`build/p266-ce/stageA.diff`
in my copy; `heroes-a`, `sources 77df5c894600e6b4`, built 00:20-00:30, real
595.27 on the lock): `layer.compiled` leaves out a member whose compile returns
code `clang` and goes on (a `crashed` clang, or any other failure, still stops
the archive); where every member is refused the archive is refused as before,
clang's first words; a new `refusal_of` reads the code. +27 / -1 lines in
`layer.hero`, nothing else. Runs 00:30:13-00:30:39 (`build/p266-ce/out/a-*.txt`):

| runtime | clock | print |
|---|---|---|
| the tree's | build 0, run 0 | build 0, *printing: 0* |
| `#error` planted | **build 0, run 0, *the clock reads: true*** | **build 1, `ffi_layer_unbuilt`** |
| `cups.h` that disagrees | **build 0, run 0** | **build 1, `ffi_layer_unbuilt`** |

**Question 6, answered by the run: yes, `why_unbuilt` tells a false cause.**
Both refusals of `print` read, word for word:
*"`hero_printing_last_error` is the platform layer's, declared by its
`hero_printing.h`, and of the layer's members `platform/hero_printing.c` names
it, and the object this target builds of it, `arm64-apple-darwin27.2.0`,
defines it nowhere"*, note *"... a name only a member of another target
defines leaves its link short on this one"*. No object was built; the member
was refused by clang on this machine, and clang's words are nowhere in the
output. Exit 1 at the group's header string. So (b) without a change to
`layer_link` is refused on soundness (a false message, `blocking` by
`.claude/rules/verification.md` § Bounded discovery).

**Question 2, answered by the run: the key already exists, nothing to add.**
Sequence run between 00:30:39 and 00:31 with `heroes-a`, `build/p266-ce/out/q2-*.txt`, archives
counted by `ls build/layer-*.a`:

1. `cups.h` planted, clock warm: exit 0, **no archive written** (served warm,
   the archive without `hero_printing`);
2. `cups.h` removed, print: **exit 0**, a new archive (the member asked again,
   compiled, linked);
3. `cups.h` put back, print: **exit 1**, no archive written (the step-1
   archive served under the key that holds the planted header's bytes);
4. clock: exit 0, no archive written;
5. `#error` removed from the member, print: **exit 0**;
6. `#error` put back, print: **exit 1**; 7. clock: exit 0.

Why, read in the code: the archive's key holds `reaches`, the ONE `clang -M`
over all 43 members asked at every build (`layer.hero:85-87`,
`reached_each.hero:38-50`), whose rows name every file each member's
preprocessor opens, the refused member's included, with their bytes' digest;
and `opening.covers` (`opening.hero:252-269`) asks only that the COMPILED
members' rows stand inside that reach, so the record is written and the
archive without the refused member is served warm. A refusal at compile time
(the `cups.h` shape: `-M` exits 0) is asked again exactly when a file its
preprocessor opens changes, appears ahead of it in the search, or goes. A
refusal at preprocessing (an `#error`, a missing header, the issue's own
`#error` inside `cups.h`: `-M` exits 1) leaves `reaches` absent, so nothing is
served warm and every build compiles the archive again: the loud side, priced
below.

**Timing, warm `clock`, `heroes-a`, 00:32:08-00:32:58** (`build/p266-ce/out/timing.txt`;
four runs each, the first discarded; load read before each run):

| shape | runs 2-4 `real` | `user`+`sys` | load | counts under the brief's bar (load < 10)? |
|---|---|---|---|---|
| none refused | 2.76, 2.68, **2.53** | 2.26-2.28 | 7.75-9.21 | yes: best **2.53 s** |
| `cups.h` refused (served warm) | **2.84**, 2.60, 2.73 | 2.32-2.37 | 9.19, 10.14, 10.14 | run 2 only: **2.84 s** |
| `#error` refused (never warm) | 6.86, 7.26, **6.79** | 6.30-6.48 | 10.94-12.31 | **no**: over 10, so no timing is claimed; re-run below if the load allows |

So, as far as the bar admits: a refusal at compile time costs a warm build
nothing measurable (the archive is served warm); a refusal at preprocessing
costs the whole archive's compile on every warm layer build of that machine,
about +4 s of CPU here by `user`+`sys` at a load the brief does not admit as a
timing.

**Stage B, the cause told** (`heroes-b`, `sources 15fc26203775c335`, built
00:30-00:39, real 559.00 on the lock; the whole route
`build/p266-ce/route-b.diff`, sha256 `cf2fbd6a813efc50...`):
`layer_link.unbuilt` asks first `refused_naming`: each C member whose text
names the missing name (`c_words.used`, as `why_unbuilt` finds it) is compiled
alone under the build's words (`flags.level_words` at the build's level and
sanitizers, `-c ... -I <runtime>`, a private object removed after), **on a
refused link's path alone**, so a build that links pays nothing, and asked
of the world rather than of a record, so what is told is the machine as it is
at the telling. `told` takes `level` and `sanitize` from `whose.hero`
(`under.level`, `under.sanitize`). Runs 00:39:30-00:40:10, `build/p266-ce/out/b-*.txt`:

| runtime | clock | print |
|---|---|---|
| the tree's | build 0, run 0 | build 0, *printing: 0* |
| `#error` planted | **build 0, run 0** | **build 1**, `ffi_layer_unbuilt`: *"... of the layer's members that name it, `platform/hero_printing.c` did not compile on this machine, so this build's archive holds none of it: clang's words, asked again of each as the archive compiles it, are below"*, note: clang's `#error` line; note: *"... a member clang refuses here is left out of it, and only a program whose link needs a name of that member is stopped"* |
| `cups.h` that disagrees | **build 0, run 0** | **build 1**, the same sentence, note: clang's `_Static_assert ... cups_option_t's layout ... '16 == 32'` |

No word of either is false that I can find. **What is still wrong with it, my
strongest objection to my own build**: exit 1, an `error[ffi_layer_unbuilt]`
at the program's group, says *the input has diagnostics*
(`.claude/rules/cli-surface.md`'s contract) for a correct program that nothing
in it can fix; a member the machine refuses is the machine's, as
`runtime_refused.hero` tells the runtime's (exit 2, no *internal error*). R4's
Swift-on-Linux case is the program's (it binds an Apple-only member); this one
is not. Unbuilt: told as the machine's at exit 2, a few lines in `whose.hero`.

## 5. The hole (b) could open, probed: a name the refused member defines, supplied by another file

Under the base a refused member stops the build before any link; under (b) the
link goes on, so a name only the left-out member defined may meet another
definition on the link line. Probe `build/p266-ce/swap/` (00:44:07-00:44:16,
`build/p266-ce/out/swap-*.txt`): `extern "hero_printing.h" layer` binding
`hero_printing_last_error`, and `extern "swap.h" link "swap"` whose
`libswap.a` (`--library build/p266-ce/swap/lib`) defines
`hero_printing_last_error` returning 42.

| compiler / runtime | answer |
|---|---|
| base / the tree's | exit 1, `ffi_defined_elsewhere`, both definitions named (the archive's `hero_printing.o`, `libswap.a(swap.o)`): true |
| base / `#error` | exit 2, *internal error: the platform layer did not compile* |
| route (b) / the tree's | exit 1, `ffi_defined_elsewhere`, the same: true |
| route (b) / `#error` | **exit 1, `ffi_unpaired_release`**: *"... declared by a header no folder this build names holds, and defined by a library of `build/p266-ce/swap/lib`, a folder this build names: they may be two releases of library `swap`"*: refused, never 42; but the cause is less exact than it could be (the layer's member was refused here, and `swap` defines the layer's name) |

**Unrun, an inference from the code and named as one**: with `libswap.a` in a
folder clang's link job searches by itself (`/usr/lib`, `/usr/local/lib`), the
header and the library both come from folders the build does not name, so
`supplied_paired` would not refuse; one definition stands, so
`ffi_defined_elsewhere` would not either; and the link would take `swap`'s
definition and print **42 at exit 0**, a wrong value, on exactly the machines
where the member is refused. It needs a write outside this repository on this
Mac; the Linux arm64 image could run it. Under the base that program stops
(exit 2). This is the one place I found where (b) could link a program against
something other than the member it binds; it is a condition below, not a veto,
because it is unrun.

## 6. Questions 3, 4 and 5 from this seat

**Q4, the project's own bug under (b)** (`layer.hero:530-533` said *"never an
archive with a member left out"*; my build rewrites that test, now
*"a member clang refuses is left out of the archive"*). What still makes the
tree's own member refused on a CI leg red, read in the tests:
`layer.hero:406`, `assert sort(names) == sort(layered)` over the tree's
runtime's archive, unchanged by (b), **but inside `if !link_flags.msvc(t.target)`
(`layer.hero:364`)**, so on the MSVC leg no compiler test sees a member left
out; `layer_reach.hero:332`'s whole link would link *without* the member and
stay green (the member is absent, not unresolved); and the `run` goldens of
each family catch only the families they take. Defect 2788, the same class,
was a Windows one. So under (b) the project's bug is silent on Windows unless
a leg-independent assertion is added: the archive's left-out members, counted
by `compiled` itself, are none for the tree's runtime on every leg. Unbuilt;
about 10 lines (a `refused: [str]` on `Archived` and one assert).

**Q5, a Swift member `swiftc` refuses**: the same class by mechanism, refused
today by the same path (`layer_swift.hero:254`, code `clang`, so
`layer_reach.hero:73-75`'s *internal error*), and **my build does not cover it**
(`layer.hero`'s `layer_swift.compiled(...)?` still stops the archive). It is
narrower: a Swift member is compiled only where the program's headers reach
it, though the reach errs toward more (`hero_ui.h` reaches all five AppKit
members). And `why_unbuilt`'s Swift branch would tell a false cause for it on
an Apple target (*"a build compiles only where a group's header reaches that
member's own header, and none of this program's does"*), so leaving a Swift
member out needs the same `refused_naming` question asked of `swiftc`.

**Q3, the fallback**: (b) compiles exactly what panel 260's R5 already
compiles for a declared build, retries no link, and the link judges once; the
fallback panel 260 recorded as refused is *"its lane's half that retries the
link with the whole archive"* (shared brief, panel 260 lines 287-288), and the
author's sentence is about *"a library that uses the layer and does not declare
it"*. On those words (b) is not that fallback, and it is the route that stops
the clock program paying, by refusal, for printing it does not use (*"paying
when you do not use it is not"*). That reading is mine; the author's word
settles it. **(d), (a) with the link as judge**, I refuse: without the retry it
refuses correct programs (panel 260 measured the reach short by 9 calls here
and 107 on Linux), and with it it is the refused fallback.

## 7. Cost, by file and pass (route (b), both stages, as built)

`git diff --stat` against `a35d46626`: **3 files, +181 / -21**, all in
`compiler/cli/` (the build driver). Lexer, parser, checker, IR, ownership,
descriptors, emitter: **0**. Runtime: 0. Spec: **0 words** (§ 13, line 411, says
nothing of a member that does not compile, and needs nothing: the linker still
takes a member only where a reached module binds it). No new diagnostic code
(`ffi_layer_unbuilt`, R4's, carries the new sentence). Seed: owes nothing (the
compiler's own groups name only `hero_os.h` and `hero_compiler.h`).

By the `layout` instrument's own rule (non-blank lines outside `test` blocks,
`suite_layout.hero:1208-1223`, reproduced by `awk` and matching the suite's
two numbers), and the suite itself, `./heroes-b run tests/harness/main.hero --
./heroes-b layout <path>`, 00:45-00:47 (`build/p266-ce/out/layout-*.txt`):

| file | base | route | suite |
|---|---|---|---|
| `compiler/cli/layer.hero` | 294 | **317** | **FAIL**, *317 lines of code, past §11's 300* |
| `compiler/cli/layer_link.hero` | 190 | 264 | 4 passed |
| `compiler/cli/whose.hero` | 295 | **304** | **FAIL**, *304 lines of code* |

**Both breaches are the build's, not the route's**: `whose.hero`'s +9 is the
formatter splitting one call over eleven lines once it took two more words
(passing `under` whole instead of `linked:` and the two new ones keeps it one
line); `layer.hero`'s +23 is 14 of code and 9 of comment, and `compiled`
(with `refusal_of`) is a seam of its own, the compile of the members, apart
from the key and the serving. The landing owes one of the two, and never a
`DECIDED` row for it. Code proper, comments out: about +14, +62, +2.

**Tests that change** (R6 is panel 234's): `layer.hero:530-565` rewritten
(*"a member clang refuses is its refusal ... never an archive with a member
left out"* becomes *"left out of the archive"*, the left-out member absent from
`nm`'s listing and every other one present, on non-MSVC legs); one new test in
`layer_link.hero` (`refused_naming` over the tree's runtime names none; over a
copy whose `hero_time.c` disagrees it names `platform/hero_time.c` with
*conflicting types*, and `unbuilt`'s sentence says *did not compile on this
machine*, never *defines it nowhere*). Unchanged and still meaning what they
meant: `layer.hero:333/:406` (every member in the tree's archive: now the one
guard of the project's own bug, non-MSVC only, § 6), `:468-528` (byte-identical
archives; its `stdint.h` case is *every* member refused, which my build still
refuses whole), `layer_reach.hero:332`.

**Does it fit one person**: yes. About 80 lines of code in the one pass that
already owns the archive, no construct, no concept a reader of `layer.hero`
does not already hold (a member, clang's refusal, the linker's choice).

**The `#error` timing, re-tried 00:49:02-00:49:45** (`build/p266-ce/out/timing2.txt`):
the load read 9.35 before the first (discarded) run and 10.67-11.31 before every
counted one, so **still no admissible timing**. For the record only: `#error`
runs 2-4 real 7.39-8.06, user+sys 6.56-6.81; `none` runs 2-4 real 2.64-2.73,
user+sys 2.32-2.39, the same minute.

## 8. Route (e), probed in a runtime copy, under the BASE compiler (0 compiler lines)

`build/p266-ce/rt-e`: the seven `_Static_assert`s replaced by one constant,
`HERO_CUPS_AGREES`, 1 where no `cups.h` stands, else their conjunction, and
`hero_printing_ready` answering `HERO_PRINTING_UNSUPPORTED` (*"this machine's
CUPS header lays out CUPS's records otherwise than this layer reads them"*)
where it is 0. `clang -fsyntax-only -Wall`: exit 0 with the SDK's header and
with the disagreeing one. `heroes-base`, 00:50:29-00:50:47
(`build/p266-ce/out/e-*.txt`):

| `cups.h` in the copy | clock | print |
|---|---|---|
| disagrees (`cups_option_t` 32 bytes) | **build 0, run 0** | **build 0**, *printing: 0* |
| `#error` inside it (**the issue's own reproduction**) | **build 2**, *internal error*, clang at `cups/cups.h:1:2` | build 2 |

So (e) repairs the disagreement at no compiler cost and **does not repair the
issue's reproduction**: a header that is present and broken still refuses the
member, and with it every program saying `layer`. Only (b) answers that shape
(§ 4: clock builds). (e)'s other variant, the member reading no `cups.h` at all
and the layouts held to it only by a test, would answer it too, at the price of
the check on the users' machines; unrun here. The run-time `UNSUPPORTED` path
under a disagreeing header is unrun (the `print` program reads
`hero_printing_last_error` alone).

## 9. The strongest reason (b) as proposed is wrong, run: a transient failure is cached as a refusal

Found reading my own stage A: `layer.compiled` leaves out a member whose
compile returns code `clang`, and `clang_asked.hero:149` returns that code for
ANY non-zero exit, a full disk or a folder gone as much as an `#error`. The
lane's proposal (b) (`2865-notes.md`, *"a member clang refuses (code `clang`)
is left out"*) has the same rule. Probe: `build/p266-ce/transient/bin/clang`,
first on `PATH`, fails `-c` of `platform/hero_printing.c` with *"error: unable
to open output file 'hero_printing.o': 'No space left on device'"*, exit 1,
while a marker file stands, and is `/usr/bin/clang` otherwise; each compiler
in a fresh folder (a cold `build/`), the tree's runtime, 00:52:16-00:52:49
(`build/p266-ce/out/transient-{base,b}.txt`):

| step | base | route (b), stages A+B |
|---|---|---|
| 1, the disk fails, clock | exit 2, *internal error*, the disk's words; **nothing published** | **exit 0**: the archive without `hero_printing` published, and its record |
| 2, the disk fine again, print | **exit 0**, *printing: 0* (cold, every member compiled) | **exit 1, `ffi_layer_unbuilt`: *"... the object this target builds of it, `arm64-apple-darwin27.2.0`, defines it nowhere"*** |
| 3, print again | exit 0 | **exit 1, the same** |

**A correct program refused with a false message, on every build after one
transient failure, until something in the key moves**: the archive's key holds
no trace of the disk, so the archive the failure produced is served warm for
ever; my stage B asks the member again, finds it compiles, and falls back to
`why_unbuilt`'s old false sentence. Both halves are `blocking` by
`.claude/rules/verification.md` § Bounded discovery, and the base does not have
them (it publishes nothing on a failure and asks again). **This is my veto of
(b) as proposed**: a route that turns a transient failure into a cached
omission and a false cause.

**What answers it, and is cheap**: a member is left out only where its refusal
is its TEXT's, a function of what the key holds (its bytes, the files its
preprocessor opens, clang and its words): the member asked once more with
`-fsyntax-only`, which writes nothing; refused there too, it is left out;
compiled there, the failure is not the text's and the archive stops as before
panel 266, publishing nothing. One more clang run per refused member, on the
cold path alone. Built next (stage C), § 10.

**The compiler's own tests touched by (b)**, `./heroes-b test compiler/main.hero
--only "feature 2295"` under the lock, on stage B's sources (it started about
00:51, before stage C's edit at 00:54:04): **9 tests, all passed**, real
1070.49 (most of it the lock), among them *"a link carrying the layer takes
only the members a program calls"* (`:333/:406`), *"an archive is one archive
byte for byte"* (its `stdint.h` case: every member refused, the archive still
refused whole) and the rewritten *"a member clang refuses is left out of the
archive (feature 2295, panel 266)"* (`build/p266-ce/out/tests.txt`). The new
`layer_link` test and the rest of `--only "panel 266"` run on stage C's
sources, queued.

## 10. Stage C, the route I would adopt, built and run

`heroes-c`, `sources 5bdb95d55137cff6`, built 00:54-01:08 (real 847.40 on the
lock); the whole route `build/p266-ce/route-c.diff` in my copy (sha256
`cfbe256942e2752bc310fb67ea44128b1a46fcf0f9315070e3c44851d432c46a`, +204 / -21
in three files). Stage B plus: a member whose `-c` clang refuses is asked once
more with `-fsyntax-only` (`toolchain.asked_of_clang`, nothing printed, nothing
written) and left out only where that refuses too (`text_refused`, code
`clang`); otherwise the archive stops with the first words, as before.

- **The transient** (`build/p266-ce/out/transient-c.txt`, 01:08:26-01:08:39,
  fresh folder): step 1 **exit 2**, *internal error ... 'No space left on
  device'*, nothing published; step 2 **exit 0**, *printing: 0*; step 3 exit 0.
  The base's behaviour exactly.
- **The planted shapes** (`build/p266-ce/out/c-*.txt`, 01:08-01:09): control
  clock 0/0 and print 0/0; `#error`: **clock build 0 run 0**, print **build 1,
  *did not compile on this machine***; `cups.h`: the same.
- **Question 2 again** (`build/p266-ce/out/q2-c.txt`, 01:09:34-01:09:48):
  planted clock exit 0 then warm with no archive written; header removed,
  print **exit 0** and a new archive; header back, print **exit 1, *did not
  compile on this machine***, no archive written (served warm); clock exit 0.
- **The compiler's tests on stage C's sources**, `--only "panel 266"` (it took
  the lock at about 01:02, after stage C's edit at 00:54:04): **2 tests, all
  passed** (`build/p266-ce/out/tests-266.txt`), the rewritten archive test and
  the new `layer_link` one. The other nine of `feature 2295` passed on stage
  B's sources (§ 7); stage C changes only the path a refused member takes, which
  the rewritten test drives (*conflicting types*, a text refusal).

**Cost of stage C, by the `layout` rule** (comments in, tests out):
`layer.hero` 294 → **337**, `layer_link.hero` 190 → 264, `whose.hero` 295 →
**304**: **+126**, about +99 of code with comments out (+28, +62, +9, the
last eight of them the formatter's). All `compiler/cli/`; 0 in lexer, parser,
checker, IR, ownership, descriptors, emitter; 0 runtime, 0 spec.

## Verdict

**Adopt with conditions: (b′), the route of § 10 (stage C), with (e) beside it.**
**Veto: (b) as proposed** (`2865-notes.md`, *"a member clang refuses (code
`clang`) is left out"*): run, it caches a full disk as an omission and then
refuses a correct program with a false cause on every build (§ 9). **Veto:
(b) without a change to `layer_link`** (§ 4, question 6, run: *"defines it
nowhere"*). **Veto: (h)** (§ 2, run: the issue's own shape stops inside the
runtime's text, `hero_printing.c:1869`, for a cause that is the header's).
**Refuse (d)** (panel 260's measurement: short without the retry, the refused
fallback with it). **Object to (c) alone**: it words the class and keeps it, the
clock program still refused for printing. **(e)** costs no compiler line and
answers the disagreement (§ 8), not the issue's reproduction (a broken
`cups.h`), so it is beside (b′), never instead.

Section: design.md §1.1 (simplicity sets the ceiling), §1.7 and its per-file
ceiling (the only live one, lines 421-425), Part 5 (neither core nor sugar: a
build-driver rule like `link`), §1.12 (robustness), §1.11 lines 503-510 (the
linker takes a member only where a reached module binds it, which (b′) keeps).
design.md says nothing of a member that does not compile (grep for *does not
compile*, *did not compile*, *left out*); nor does spec § 13.

Needed for self-hosting: **no** (the compiler's groups name `hero_os.h` and
`hero_compiler.h` alone; no `layer`).

**Conditions**:

1. A member is left out only where `-fsyntax-only` refuses it too; any other
   failure stops the archive and publishes nothing (§ 9, § 10). The transient
   probe, a `clang` first on `PATH` that fails one `-c`, lands as a test.
2. The cause is told at the refused link: the refused member and clang's words,
   asked again (stage B); never *"defines it nowhere"*. **And told as the
   machine's, exit 2, never `error[ffi_layer_unbuilt]` at exit 1 on the
   program's group**: the program is correct and cannot fix it (unbuilt).
3. A leg-independent assertion that the tree's runtime's archive leaves out no
   member, the MSVC leg included (`layer.hero:364` skips `:406` there), so the
   project's own bug stays red on every CI leg (§ 6, unbuilt, about 10 lines).
4. The swap shape with `libswap.a` in a folder the platform searches by
   itself, run in Linux arm64 before landing (§ 5): if it prints 42, a name a
   refused member defines is refused before the link.
5. Swift members: the same rule asked of `swiftc`, or the sitting records the
   Swift half as still refusing the archive whole (§ 6, Q5).
6. No module past §11's 300 by the instrument: `compiled` and its two helpers
   their own module (`layer.hero` 337), `whose.hero`'s call passing `under`
   (304). No `DECIDED` row for either.
7. (e)'s layouts stay red on every leg where `cups.h` stands (a test reads the
   constant), so the project's copies of CUPS's records are still checked.

**Prediction**: at the gate of the batch that lands defect 2865's repair, the
landing adds **at most 180 lines under `compiler/` by `suite_layout`'s count**
(non-blank, comments in, `test` blocks out), every one of them under
`compiler/cli/`, and **0** under `compiler/lex/`, `compiler/parse/`,
`compiler/check/`, `compiler/ir/` and `compiler/emit/`; built here: +126, with
conditions 2, 3, 5 and 6 still to pay. Falsified by a larger count or by any
line in those five directories.

**What would change it**: to a veto of (b′): condition 4's shape printing 42
under it, or any word it prints that names a cause other than the refused
member and clang's words (a shape I did not run: a member refused only at
`-c` for a backend reason stops the archive whole, the base's behaviour, by
design). To adopt without conditions: conditions 2 to 6 built and run.

**Unrun here, said so**: question 1 (a real `libcups2-dev`/`libcups3-dev`);
anything on Linux or Windows, among them the two members that call
`hero_printing_*` (`hero_ui_print_gtk.c`, `hero_ui_print_win32.c`), through
which a GUI program would need the left-out member; the value probe's own link
(`value_run.hero:202`) over an archive with a member left out; the run-time
`UNSUPPORTED` path of (e); and a timing of the preprocessing-refused shape under
load 10 (§ 4).

**A rule this seat broke, and repaired** (01:10): four drafting files (the two
patch scripts, a copy of the half-written `layer.hero`, its diff) were written
from 00:11 to 00:17 into the session's scratchpad under `/private/tmp`, outside
the repository's root, against the shared brief and CLAUDE.md § Hard stops.
Moved at 01:10 to `build/p266-ce/drafts/` in my copy and deleted there; the other
files in that scratchpad are not this seat's and were not touched.
