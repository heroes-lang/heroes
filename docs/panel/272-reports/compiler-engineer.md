# Panel 272, compiler-engineer

Begun 2026-12-11 at 01:23:28 CET (`date`), load 7.28 (`uptime`). My copy:
`.claude/worktrees/272-compiler-engineer`, detached at `792b884f2` (`git log -1`), `git status --short`
empty; its `./heroes --version` reads `heroes 0.7.0` / `sources 0d8e35f037428249`, the tree's key.
Scratch under that copy's `build/p272-ce/` and `.tmp/` (TMPDIR). Written as I go.

## 0. Status

The first instance was stopped by an API limit after 02:00 (the newest file it left, `heroes-g`, reads 02:00 by `ls -la`); resumed 02:02:46, **finished
03:13** (`date`, 03:13:51). Verdict: **veto** (§ 16). No process of this seat is left running (`ps`), its Linux container
`p272-ce-linux` was removed between the clock readings 02:35:58 and 02:39:26 (`docker rm -f`), and my copy's tracked files are as § 15 lists, `runtime/`
unchanged (`git diff --stat -- runtime` empty).

## 1. Read (01:24 to 01:30)

Read at `792b884f2` in my copy: `compiler/cli/layer.hero` (767 by `wc -l`, 300 by the layout rule's
count, `build/p272-prep/code_lines.awk`), `layer_reach.hero` (291), `layer_refused.hero` (102),
`layer_link.hero` (205), `whose.hero` (300), `reached_each.hero`, `stood.hero`, `supplied.hero`,
`supplied_judged.hero`, `supplied_names.hero`, `supplied_kept.hero`, `link.hero`, `round_link.hero`
(55), `produce.hero` (292), `layer_swift.hero` (282), `value_run.hero:195-235`, `frozen.hero`; panel
266's compiler-engineer report whole (§§ 4, 5, 9, 10 and the verdict), its file's § What a veto compels
and § Author's verdict, its critic's § 1 table. The counts in parentheses are the awk's, run about 01:29.

Four facts the route turns on, each read in the code (not yet run):

- **The layout rule counts a module's test helpers**: everything outside a `test "` block, so
  `linked_program`, `defined_by`, `member_of`, `name_at`, `taken` and `fresh_toolchain` (after
  `layer.hero`'s `## Tests` heading) are inside its 300. `layer.hero` has no line to give.
- **`stood.held` (`layer.hero:185`) is asked of the reach as well as the rows**, and the reach is the
  one `-M` over every member, the refused member's rows included; a file changed after the `-M` keyed
  it has moved facts (its change time), so `held` is false whether the change lands before or after
  `since` (`stood.hero:141-150`). By the code, hole 1 is closed for any archive published under
  `held`. To be run (item 2).
- **`supplied_judged.judged` refuses a bound name supplied by a library the program names that is not
  its group's own**, with ONE definition: a layer group names no `link`, so its `own` is empty and any
  named library supplying its bound name is a marker (`supplied_judged.hero:71-87`,
  `supplied_names.naming`, by the file's name, wherever its folder). Panel 266's § 5 inferred the swap
  shape would print 42 because *one definition stands*; this reader does not ask for two. To be run
  in Linux arm64 (item 6).
- **The value probe asks the archive a second time** (`value_run.hero:210-211`, `layer.archive` at
  the build's level, unsanitised), so any route that does not serve an archive warm pays its compile
  twice in a build that probes a value.

## 2. The route built: (b′) whose omission is never published, stage 1 of two

**What it does** (written 01:31 to 01:36, `./heroes check compiler/main.hero` exit 0 at about 01:36):

- A member whose `-c` clang refuses (code `clang`, carried by `layer_refused.of` as code `member`) is
  **left out of this build's archive**, the refusal (the member, clang's words) kept beside that
  archive, one file each (`<archive>.left-<n>.txt`). `crashed`, any failure that is not clang's
  refusal, and a layer whose every member is refused stop the archive whole, as today. A Swift member
  `swiftc` refuses, or whose C header disagrees with it, is left out the same way (panel 266's
  condition 5).
- **An archive that left a member out is never published under a key**: `held` is false, so it takes
  `stood`'s private name (the path `held == false` already takes when a file moved), for this build
  alone. Nothing a refusal made outlives the build that made it, so holes 1 and 2 are closed by
  construction rather than by a test of the cause: every later build asks clang again.
- **No `-fsyntax-only` re-ask.** Panel 266 asked it so that a transient cause would not be *cached* as
  an omission; with nothing cached it buys nothing for soundness, and it would stop the archive whole
  for question 16's member (`-c` refuses, `-fsyntax-only` accepts), the very program (b′) exists to
  let through. One rule for every clang refusal instead.
- **Told at the link that needs it, from this build's own words, never asked again**: `round_link`
  passes the link's result through `layer_left.told_at_link`; a refused link (`link.REFUSED`) whose
  missing names include one a header of the layer declares (`layer_bound.declared_names` of the frozen
  copy) and a left-out member's text names (`c_words.used`, the frozen bytes the build compiled) is
  told `layer_refused.needed`, the name, the member, where clang stopped and its words, as the
  machine's, exit 2. Only left-out members are candidates, so a member that compiled is never blamed;
  a name a Swift member's text names is left to panel 260's R4 reader. Every other refused link goes on
  to every other reader as it came.
- `layer_refused.told` (every member refused) loses *nothing the program calls ... can change this*,
  which is false under the route, and says *no member of the layer compiles here*.
- **The project's own bug stays red on every target**: `layer.hero`'s `linked_program`, which every
  test of the archive calls on every target (MSVC's included, outside `:371`'s gate), now asserts that
  the archive it links left no member out (panel 266's condition 3, a test line, no code line).

**Where it lands**: a new `compiler/cli/layer_compiled.hero` (`compiled`, `Archived`, `base_of`, moved
out of `layer.hero`, which had no line to give), a new `compiler/cli/layer_left.hero` (keeping and
telling), `layer_refused.hero` (the sentence), `layer_swift.hero` (Swift), `round_link.hero` (one
call), `layer.hero` (the call, the tests). Lexer, parser, checker, IR, emitter, runtime: nothing.
Counts in § 7.

**Stage 2 is (g)**: per-member objects keyed on each member's own rule of the one `-M`, so a refusing
machine pays one member's compile a build and not the archive's (§ 7's timings say why it is owed).

## 3. Item 1 under the base (01:43 to 01:44, load 13.9 to 21.5)

`build/p272-ce/item1.sh <compiler> <label>` in my copy: one folder per shape (its own `build/`), a copy of
`runtime/` beside the three programs, `HEROES_RUNTIME=runtime`; `clock` is the golden clock, `print` the
golden printing program, `printers` the blind seat's. Outputs and `exits.txt` under `build/p272-ce/i1/base/`.

| shape | clock | print | printers |
|---|---|---|---|
| the tree's runtime | build 0, run 0 | build 0, run 0 (*printing: 0*) | build 0, run 0 (*265 bytes*) |
| `#error` appended to `hero_printing.c` | build 2 | build 2 | build 2 |
| `hero_printing.c` cut at 65,536 bytes | build 2 | build 2 | build 2 |
| `termios.h` holding `#error` on `CPATH` | build 2 (`hero_serial`) | build 2 | build 2 |

Each refused stderr: one `^error` line, 0 *internal error*, 0 *no platform layer* (`grep -c`). The cut
`printers.build.err` is `cmp`-equal to `272-blind/inputs/build-output-A.txt`: variant A reproduces.
The base's archive for the tree's runtime is 2,158,440 bytes and its record (`layer-<key>.deps.txt`)
1,159,833 (`ls -la i1/base/tree/build/`), the sizes a build that does not publish pays again.

## 4. Item 1 under the route, stage 1 (`heroes-r1`, `sources 16df4eca07d73d8b`; 01:49 to 01:53)

Stage 2 (`heroes-r1-s2`, by the tree's `./heroes`, 01:36:43 to 01:42:01, real 317.64, user 214.00, load
15.46 at its start) and stage 3 (`heroes-r1`, by stage 2, 01:43:02 to 01:49:14, real 370.59, user
219.94, load 13.86 at its start and 26.17 at 01:48): counts, not timings. Stage 2 was built from the
sources before one fix (§ 2's Swift attribution, in `layer_left.hero`), so its key `0bd4c306763b4f39`
differs from stage 3's; stage 3 is the route every run below names. Same script, `build/p272-ce/i1/r1/`:

| shape | clock | print | printers |
|---|---|---|---|
| the tree's runtime | build 0, run 0 | build 0, run 0 | build 0, run 0 |
| `#error` appended to `hero_printing.c` | **build 0, run 0** | build 2 | build 2 |
| `hero_printing.c` cut at 65,536 bytes | **build 0, run 0** | build 2 | build 2 |
| `termios.h` holding `#error` on `CPATH` | **build 0, run 0** | **build 0, run 0** | **build 0, run 0** |

Each refused stderr holds one `^error` line and 0 *internal error*; each names the name the link
needed, the member, where clang stopped and clang's words: `print` *its link needs
`hero_printing_last_error`*, `printers` *its link needs `hero_printing_printers`*, the `#error` one
*clang stopped at `runtime/platform/hero_printing.c:3076`: "planted by panel 272's compiler-engineer"*,
the cut one *`:454`: unterminated conditional directive*. The cut `printers` stderr names no `/Users/`,
`/home/`, `.claude`, `worktree` or `panel` (`grep -c -E`: 0). With the foreign `termios.h` all three
programs build and run, `hero_serial` left out and needed by none.

## 5. Items 2 and 3, holes 1 and 2, under the base and the route, stage 1 (01:50:11 to 01:53:09)

`build/p272-ce/holes.sh <compiler> <label> <hole>`; the fakes are `build/p272-ce/fake/hole1/clang` and
`fake/hole2/clang`, first on `PATH`, the real `/usr/bin/clang` otherwise. **How the window of hole 1 is
made**: a `dlfcn.h` on `CPATH` (`#include_next <dlfcn.h>`, which `hero_printing.c:2108` reads) is
replaced by one holding `#error` exactly for the length of `hero_printing.c`'s `-c` (and of an
`-fsyntax-only`, should a route ask one) and restored to the keyed bytes the moment clang returns; the
build's one `-M` reads the good one before. `swaps.log` records each swap (01:50:19 and 01:50:32,
clang exit 1 each). **Hole 2's** fake fails `hero_printing.c`'s `-c` and its `-fsyntax-only` with
*No space left on device* while its marker stands (`refusals.log`). Steps: 1 and 2, marker on, `clock`;
then marker removed, 3 and 4 `print`, 5 `clock`.

| run | step 1 clock | step 2 clock | step 3 print | step 4 print | step 5 clock |
|---|---|---|---|---|---|
| hole 1, base | build 2 | build 2 | build 0, run 0 | 0, 0 | 0, 0 |
| hole 1, route | **build 0, run 0** | 0, 0 | **build 0, run 0** | 0, 0 | 0, 0 |
| hole 2, base | build 2 | build 2 | build 0, run 0 | 0, 0 | 0, 0 |
| hole 2, route | **build 0, run 0** | 0, 0 | **build 0, run 0** | 0, 0 | 0, 0 |

Under the route each marker-on build left `hero_printing` out of an archive with a private name
(`layer-<key>.<pid>-<n>.tmp.a`, a new one each build, its `.left-0.txt` beside it), and the first build
after the marker went compiled the member and published a whole archive under a key, served at steps 4
and 5. **Neither the transient cause nor the changed header was ever served**: no omission stands
under a key. The base's hole 1 refusal names a header that is good again when it is read
(*clang stopped at `.../fake/hole1/foreign/dlfcn.h:1`*), a fact of that moment; it caches nothing.

**What it costs, seen here**: every marker-on build compiled every member again (never warm) and
left a private archive of about 2 MB in `build/` that nothing removes (two per run above; § 7).

## 6. Resumed (02:02, `date`): two more compilers, and the route that is adopted

The first instance was stopped by an API limit at about 02:00; this one resumed at 02:02:46, load 8.37
(`uptime`), and read what stood before rebuilding anything. It had built, beside `heroes-r1` (§§ 2 to
5), two more compilers in my copy, by the tree's `./heroes`, each one build, no process still running
(`ps`): their keys are their sources' keys by the hook's mirror (`provenance.sources_key`, run 02:04):

- **`heroes-v`**, `sources 557727cf1a074bb3`, built from `build/p272-ce/vtree/compiler/` (01:50):
  **(b′) without (g)**, panel 266's stage C on today's tree, kept as a variant that is never to land
  (its comment says so): a member `-c` refuses is asked again with `-fsyntax-only` and left out only
  where that refuses too, and the archive that left it out is **published under its key wherever
  today's `stood.held` holds**. It is the shared brief's second route, built so items 2 and 3 can be
  run *under today's `stood.held`*, as the brief asks.
- **`heroes-g`**, `sources 423ba5005dfb1973` (= `provenance.tree_sources` of my copy's working tree):
  **(b′) with (g), the route adopted**. § 2's stage 1 unchanged, plus `compiler/cli/layer_member.hero`:
  each C member's object served from **its own key** (the fingerprint, clang's answer, the level's
  words, the runtime's key, the member's name and **its own rule of the build's one `-M`**), published
  where its compile read nothing its rule did not name and every file stood still (`opening.covers`,
  `stood.held`, as the archive was); a refused member has no object under any key. `reached_each`
  now returns each member's rule even where another member did not preprocess (clang writes one rule
  per input and exits 1, measured by the first instance with Apple clang 21: three inputs, the second
  an `#error`, three rules), so a member that preprocessed is served warm whatever another did. The
  archive is still keyed whole on top, so an untouched machine pays nothing new (§ 7).
- Both are one build from the tree's stage 3, which carries the tree's library, so each `--version`
  names its own sources' key: the first stage whose key is its tree's, `.claude/rules/verification.md`
  § The compiler that judges (corrected 2026-12-10). Neither was rebuilt by itself to a stage 3: no
  emitter, IR or library line moved (`git diff --stat`, § 12), so that build would test the tree's
  code generation, not the route. The Linux build (§ 11) is from the seed.

**Corrected the same session, 02:31** (`build/p272-ce/build-g3.txt`): `heroes-g` was then built by
itself to its stage 3, `heroes-g3` (02:20:59 to 02:30:56), `sources 423ba5005dfb1973`, the same key;
the two binaries differ in 33,322 bytes (`cmp -l | wc -l`), which this seat did not trace. Variant B's
stderr under `heroes-g3` is `cmp`-equal to `heroes-g`'s (02:33, `build/p272-ce/blindB3/`); §§ 14 and
15 run `heroes-g3`. The sentence *neither was rebuilt* above was true when written.

## 7. Holes 1 and 2 under (b′) without (g) and under (g) (02:06:26 to 02:09:14)

Same `holes.sh` and fakes as § 5, `heroes-v` and `heroes-g`; outputs `build/p272-ce/hole1/{v,g}/` and
`hole2/{v,g}/`, `steps.txt` each.

| run | step 1 clock | step 2 clock | step 3 print | step 4 print | step 5 clock | what `build/` holds |
|---|---|---|---|---|---|---|
| hole 2, **v** | 0, 0 | 0, 0 | **build 2** | **build 2** | 0, 0 | `layer-6f6080982707077f-5c071521274444e7.a` **under its key from step 1**, `.left-0.txt` beside it |
| hole 1, **v** | 0, 0 | 0, 0 | 0, 0 | 0, 0 | 0, 0 | two private `.tmp.a` (steps 1, 2), the whole archive keyed at step 3 |
| hole 2, **g** | 0, 0 | 0, 0 | 0, 0 | 0, 0 | 0, 0 | two private `.tmp.a`, the whole archive keyed at step 3 |
| hole 1, **g** | 0, 0 | 0, 0 | 0, 0 | 0, 0 | 0, 0 | the same shape |

**Hole 2 is open under (b′) without (g) with today's `stood.held`, run.** The fake failed
`hero_printing.c`'s `-c` and its `-fsyntax-only` once each, both at step 1 (`refusals.log`: two lines,
02:06:33); no file of the key moved, so `held` held and the omission was **published under the key**
and served at steps 2 to 5. With the marker gone, `print` builds 2 at steps 3 and 4 and is told *its
link needs `hero_printing_last_error` ... that member does not compile here: clang named no place where
it stopped ... `clang` said: ... 'No space left on device'*: a cause that no longer holds, served from
the cache, and a member that compiles now. That is the veto of panel 266's § 9 standing on today's tree,
the false cause and the transient cached both. **Hole 1 is closed by today's `stood.held`** under v:
the header the fake swapped and restored has a change time after `since`, so neither marker-on archive
was keyed (two private names); the first instance's reading of the code (§ 1) holds, now run.

Under **(g)** neither opens: each marker-on build asked `hero_printing` **once** (`-c`, no re-ask;
two lines in `refusals.log`, 02:08:11 and 02:08:23; two swaps in hole 1's `swaps.log`), left it out of
a private archive, compiled it again at the next build, and published a whole archive under a key the
first build after the marker went. Nothing of a refusal is kept beyond its build, so no cause outside
the key is ever served (the historian's N1, `historian.md` § argument, and its condition 1).

## 8. Item 5, counted, not timed (02:09:37 to 02:15:11)

The Mac read load 24 to 38 through this (`uptime` 02:05, 02:20), so no clock: `build/p272-ce/count.sh`
puts `fake/count/clang` first on `PATH`, which logs every clang a build starts (its mode and the
platform members it names) and runs `/usr/bin/clang`. Per shape a fresh folder and `build/`: the clock
program cold, the clock twice warm, then the printing program. *Compile* is a `typedef` redefined at
the end of `hero_printing.c` (its `-M` clean, `-c` and `-fsyntax-only` refuse); *preprocess* is the cut
at 65,536 bytes (its `-M` refuses). Outputs `build/p272-ce/count/{base,v,g}/counts.txt`.

| members compiled (`-c`) per build | cold clock | warm clock | warm clock | print |
|---|---|---|---|---|
| tree runtime, base / v / g | 44 / 44 / 44 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 |
| refused at compile, base | 14, exit 2 | 14, exit 2 | 14, exit 2 | 14, exit 2 |
| refused at compile, v | 44 (+1 `-fsyntax-only`), 0 | **0** (the omission served) | 0 | 0, exit 2 |
| refused at compile, **g** | 44, 0 | **1** | **1** | 1, exit 2 |
| refused at preprocessing, base | 14, exit 2 | 14, exit 2 | 14, exit 2 | 14, exit 2 |
| refused at preprocessing, v | 44 (+1), 0 | **44** (+1) | **44** (+1) | 44, exit 2 |
| refused at preprocessing, **g** | 44, 0 | **1** | **1** | 1, exit 2 |

So, counted: an untouched machine pays nothing new under (g) (44 cold, 0 warm, the base's numbers); a
refusing machine pays **one member's compile a build**, the refused one, where (b′) without (g) pays
either nothing (because it served a refusal, § 7's hole) or **44 a build, never warm**, the cost panel
266's critic named (§ 1, *never admitted*). The base pays 14 a build because it stops at the 14th
member in the members' order. (g) ends the *never warm* cost; what it costs a warm untouched build in
time (one `deps.vouched` per member under the archive's key, only when the archive's key misses) is not
measured here: the Mac was not still.

## 9. Item 1 and item 8 under (g) (02:15 to 02:17:32)

`item1.sh` with `heroes-g` (`build/p272-ce/i1/g/exits.txt`): **the same twelve exits as stage 1**
(§ 4): the tree's runtime 0/0 everywhere; `#error` and the cut, the clock builds and runs, `print` and
`printers` build 2; the foreign `termios.h`, all three build and run. Each refused stderr holds one
`^error` line and 0 *internal error*, 0 *no platform layer* (`grep -c`); the cut `printers` stderr is
`cmp`-equal to stage 1's.

**Item 8, variant B** (02:17, `heroes-g`): a fresh folder `build/p272-ce/blindB/` holding a copy of
`runtime/` whose `platform/hero_printing.c` is `head -c 65536` of the tree's, and the blind area's
`printers.hero` (sha256 `f30a9c1f08a379c0...`), `HEROES_RUNTIME=runtime heroes-g build printers.hero -o
printers`: **exit 2**, no `printers` written (`ls`). Kept verbatim in my copy:
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/272-compiler-engineer/build/p272-ce/blind-B-printers.err`
and `.../blind-B-printers.status` (`2`). It names none of `/Users/`, `/home/`, `.claude`, `worktree`,
`panel` (`grep -c -E`: 0). Its first line:

> error: cannot build `printers.hero` on this machine: its link needs `hero_printing_printers`, which the
> platform layer's member `hero_printing`, `runtime/platform/hero_printing.c`, defines, and that member
> does not compile here: clang stopped at `runtime/platform/hero_printing.c:454`: unterminated
> conditional directive. A build leaves out a member that does not compile here and stops only where
> the program's link needs it, so a program that needs nothing of `hero_printing` builds: what clang
> refused is this machine's, ...

**The fill, run as the launching agent asked** (02:17:32, from `272-blind/runner/`): `bash tools/fill.sh
check-B <the .err above> 2`: *check-B ... status 2: build-output-B.txt 9551c00b..., task1-B.md
c7b119e1... into r01 r04 r05 r09*, `check_area: 17 folders, 0 faults, 0 pending`, exit 0. No session
of 1-B had run (`out/<label>/run.json` absent then, the script's own refusal). By 02:28 all sixteen
sessions had run (`ls out/*/run.json`), so **the blind reading measured this wording**, `defines`
included; § 13 asks that one word change, and the reading carries to the changed sentence only as an
inference.

## 10. Item 4: the project's own bug, and the gap between Rule 7's words and the build's (02:18:06 to 02:20)

`build/p272-ce/item4b.sh` (the first instance's `item4.sh` plus a third shape), each shape a runtime
copy, the clock, print and printers programs, Rule 7's own words by hand on the planted member
(`clang -std=gnu11 -D_USE_MATH_DEFINES -D_CRT_SECURE_NO_WARNINGS -fsyntax-only -I runtime`,
`layer_compiles.hero:45-51`). *projbug* is `layer.hero:643`'s plant (`hero_time.c` conflicting with its
header); *gap* appends `int heroes_272_gap(long long wide) { return wide; }` to `hero_printing.c`
(refused only by the build's `-Werror,-Wshorten-64-to-32`); *asm* is the spec-warden's one-letter slip,
`hero_audio_coreaudio.c:62` reading `.linker_optoin` (`-c` refuses, `-fsyntax-only` accepts: question 16).

| shape | Rule 7 | base: clock, print, printers | **(g)**: clock, print, printers |
|---|---|---|---|
| projbug (`hero_time`) | **1** | 2, 2, 2 | 2, **0 (runs 0)**, 2 |
| gap (`hero_printing`) | **0** | 2, 2, 2 | **0 (runs 0)**, 2, 2 |
| asm (`hero_audio_coreaudio`) | **0** | 2, 2, 2 | **0, 0, 0 (each runs 0)** |

(`i4/{base,g}/exits.txt`; r1 read the same as (g) for projbug and gap at 01:55-01:56.)

- **Question 16 is not (b′)'s class under this route.** The proposal leaves a member out *only where
  `-fsyntax-only` refuses it too*; this route asks no `-fsyntax-only`, so the asm slip, which the
  proposal would still stop every layer build for, is left out like any clang refusal and nothing that
  does not need `hero_audio_coreaudio` stops. **The spec-warden's prediction (b)** (*exits 2 with no
  binary; falsified if it exits 0*) **is falsified for this route, run**: `asm clock build=0 run=0`. Its
  first ground against the candidate sentence falls for C members; Swift (§ 12) is left out the same
  way. What it does not answer is question 17, a member refused at one level alone (unrun here).
- **The project's own bug inside the gap is silent for every program that does not need the member**,
  on every leg: *gap* and *asm* pass Rule 7 (exit 0), so the `runtime` suite stays green, and a user's
  clock program builds. **Who is red, then, is the compiler's own tests**: `layer.hero`'s
  `linked_program`, which every test of the archive calls on every target, MSVC's included (outside
  `:371`'s gate), now asserts the archive it links left no member out (§ 2); and `layer_reach.hero`'s
  whole link (*the runtime and every member ... linked whole*) still links every member. Run under the
  route's stage 3 with the *gap* runtime: § 14. A project bug **told** (projbug's `clock`, gap's
  `print`) reads *what clang refused is this machine's, ... the runtime's files as they stand here*, R2's
  wording, ratified by panel 266; the runtime's files are in its list, so it is not false, and the
  project is warned only by its own tests.
- **What that leaves of question 15**: Rule 7 judges the dialect alone; the build adds `-c`, the
  `-Werror=` set and the level. Under this route a slip in that gap ships silent to every program that
  does not need its member, so **Rule 7 must compile with the build's own words** (`-c`,
  `toolchain.compile_words` and `flags.level_words` at `-O0` and `-O2`) to keep the project's bug red on
  every leg in the `runtime` suite as well as in the compiler's tests: a condition (§ 16). The *asm*
  shape is in the tree's text today in 16 directives of 7 members (the spec-warden's count).

## 11. Item 6, the swap shape, in Linux arm64 (02:29:28 to 02:30:46): the route links the wrong definition

**The compilers** (`build/p272-ce/linux/build.sh` in my container `p272-ce-linux`,
`heroes-linux-arm64:latest`, my copy mounted at `/src`, its log `linux/out/build.txt`; the container's
clock is UTC): clang on the tree's seed, the tree's stage 2 and stage 3 from `git archive 792b884f2`
(`sources 0d8e35f037428249`, the tree's key), then **the route compiled by that stage 3** from my copy's
`compiler/` (`sources 423ba5005dfb1973`, the route's key, as on the Mac); Debian clang 22.1.8, GNU ld
2.44. **The shape** (`linux/swap.sh`, results `linux/out/swap/results.txt`): panel 266's `swap.hero`
(copied from the ffi-pragmatist's copy), `extern "hero_printing.h" layer` binding
`hero_printing_last_error` and `extern "swap.h" link "swap"` binding `swap_answer`; `libswap.a` defines
`hero_printing_last_error` (42) and `swap_answer` (7), written in the container's `/usr/local/lib`
(GNU ld's own search) and then in `/usr/lib/aarch64-linux-gnu` (the folder clang's driver hands the
link), its header beside each in the matching include folder; runtime the tree's, or a copy whose
`hero_printing.c` is cut at 65,536 bytes.

| library in | compiler | runtime | build | run |
|---|---|---|---|---|
| `/usr/local/lib` | tree | tree | 1, `error[ffi_defined_elsewhere]` | |
| `/usr/local/lib` | tree | cut | 2 (R2) | |
| `/usr/local/lib` | route | tree | 1, `error[ffi_defined_elsewhere]` | |
| `/usr/local/lib` | **route** | **cut** | **0** | **0, `printing: 42 swap: 7`** |
| multiarch | tree | tree | 1, `ffi_defined_elsewhere` | |
| multiarch | tree | cut | 2 | |
| multiarch | route | tree | 1, `ffi_defined_elsewhere` | |
| multiarch | **route** | **cut** | **0** | **0, `printing: 42 swap: 7`** |

**The route as built links a program against something other than the member it binds, prints the
library's value and exits 0.** That is the first ground of this seat's veto in the brief (*a route
that can link a program against something other than the member it binds ... is refused*), and panel
266's condition 4, now run: the compiler's trace of who supplied a bound name (`cli/supplied.hero`)
refuses the program while the member's object stands beside the library's (`ffi_defined_elsewhere`,
both definitions named), and **once the member is left out the trace sees one definition and nothing
refuses**. § 1's third fact, the first instance's reading that `supplied_judged.judged` would refuse it
with one definition, is **false, run**: corrected here. On this Mac the ffi-pragmatist read
`ffi_unpaired_release` at exit 1 for a member emptied (its § 2), true words and not the cause; the
folder there was one the build names, here it is one the platform searches by itself.

The repair is the historian's N3 (`historian.md` § argument): **the names a left-out member names,
checked before the link**. A bound name of a group saying `layer` that a left-out member's text names
stops the build at exit 2, told the member and clang's words, whatever else would define it: the link
is never asked to choose. It is the same reader as § 2's `told_at_link`, asked of the program's bound
names before the link rather than of the linker's refusal after it, so it adds no instrument. Its price:
a program binding a name a left-out member merely *calls* stops too, which § 13 says how to tell
truthfully. **What N3 does not reach, unrun**: a compiled member's own need (question 7's direction)
supplied by a library of the program's (`hero_tls.o` needing `hero_net_remote`, `hero_net` left out,
a library defining it); whether the members' needs records (defect 2489) are judged as the runtime's
are for a library's definition is a question this seat did not run.

## 12. Item 7, a Swift member `swiftc` refuses (02:21:30 to 02:22:47)

`build/p272-ce/item7.sh`: a runtime copy whose `hero_crypto_cryptokit.swift` ends in `let
plantedByPanel272: Int = "not a number"`; the golden crypto program (`extern "hero_crypto.h" layer`,
calling `hero_crypto_last_error`; `hero_crypto.c`'s Apple arm calls the Swift member's
`hero_crypto_cryptokit_seal` and `_open`, `@c(...)` at `.swift:106`, `:159`) built twice, the clock
program once between (`i7/{base,g}/exits.txt`).

- **Base**: crypto **2**, twice: R2's *the platform layer's member `hero_crypto_cryptokit` ... does not
  compile here, and swiftc stopped at `...swift:212`: cannot convert value of type 'String' to specified
  type 'Int'. A program whose groups say `layer` is built with the layer's members whatever it calls*.
  Clock 0, run 0: it reaches no Swift member, so none is compiled.
- **(g)**: crypto **2**, twice: the Swift member is left out of a private archive and the link, which
  needs `hero_crypto_cryptokit_open` from `hero_crypto.o`, is told *its link needs
  `hero_crypto_cryptokit_open`, which the platform layer's member `hero_crypto_cryptokit`,
  `runtime/platform/hero_crypto_cryptokit.swift`, defines, and that member does not compile here:
  swiftc stopped at `...swift:212` ...*, swiftc's words beneath. Clock 0, run 0.
- **What `why_unbuilt`'s Swift branch would tell** had § 2's reader not caught it first (read in the
  code, `layer_link.hero:173-185`, not run): on an Apple target, *the member that defines it ... is
  written in Swift, which a build compiles only where a group's header reaches that member's own
  header, and none of this program's does*, **false** for this program, whose `hero_crypto.h` reaches
  it. That is why `told_at_link` takes a Swift member's names before any other reader.
- Each stderr's two `^error` lines are the build's one and swiftc's own quoted beneath it
  (*error: emit-module command failed*).

## 13. The route's telling names a false cause where the name is another target's (02:23 to 02:27)

`told_at_link` attributes a missed name to a left-out member whose **text names** it (`c_words.used`, the
whole file, every target's arms) and says that member **defines** it. Run on this Mac
(`build/p272-ce/xtarget/run/`, `offered.hero`, canonical by `heroes fmt | cmp`): `extern
"hero_ui_parts_win32.h" layer` binding `hero_ui_parts_win32_offered`, a name only the Windows member
defines (`runtime/hero_ui_parts_win32.h:39`; this Mac's archive defines no `hero_ui_parts_win32_*`).

| compiler | runtime | build | told |
|---|---|---|---|
| base | tree | 1 | `error[ffi_layer_unbuilt]` at `offered.hero:1:8`, *... the object this target builds of it, `arm64-apple-darwin27.2.0`, defines it nowhere* (R4) |
| base | `#error` appended to `hero_ui_parts_win32.c` | 2 | R2, the member does not compile here |
| (g) | tree | 1 | the same R4 diagnostic |
| **(g)** | **the same plant** | **2** | ***its link needs `hero_ui_parts_win32_offered`, which the platform layer's member `hero_ui_parts_win32` ... defines, and that member does not compile here ... what clang refused is this machine's*** |

**False, run**: on `arm64-apple-darwin` that member defines nothing when it compiles, so the program's
own mistake (a Windows name bound on a Mac, exit 1 at its binding) is told as the machine's at exit 2,
and the user who repairs the machine meets the real error a build later. It is this seat's veto ground
*tells a false cause*, in the route this seat built. How wide (a grep, so an approximation, not the
compiler's reader; `build/p272-ce/xtarget/`): 309 function names declared by the layer's headers that
this Mac's archive does not define, 102 of them named by the text of a C member this Mac compiles once
the runtime's own helpers and the names the Swift members name are set aside (mostly the GTK and Win32
UI members, 28 by `hero_ui.c`); the grep counts some helpers no link misses, so it is an upper bound.

**The repair, one word and a clause, and it serves § 11 too**: the build cannot know whether a member
it could not compile defines a name on this target, so it must not say it does. Told: *its link needs
`X`, which no member this build compiled defines; the platform layer's member `M`, which names it,
does not compile here: ... Until `M` compiles, this build cannot tell whether `X` is `M`'s on this
target or no member's here (another target's)*: exit 2, the machine's, true in both worlds, and never
R4's *defines it nowhere* while a member is left out. Certainty per name and target is question 13's
route (a release's table, built where every member compiles); this seat does not ask it for (b′).

## 14. The compiler's own tests that guard the layer, under the route's stage 3 (02:31:36 to 02:49)

`build/p272-ce/tests/run.sh`, `heroes-g3 test compiler/main.hero --only "a link carrying the layer takes
only the members"` (`layer.hero:266`, whose `linked_program` carries § 2's assert): **1 test, all
passed, exit 0**, 02:49 (`tests/gap-a-link-carry.out`). The run set `HEROES_RUNTIME` to a copy holding
item 4's *gap*, and **the tests do not read it**: `layer.hero:267` asks `toolchain.locate_toolchain(hint:
"", ...)`, and `runtime_places.located("")` takes `./runtime` first (`runtime_places.hero:189-206`,
read after the run). So this run is the route's guard test **green on the untouched tree**, MSVC's leg
not run; the red half, the copy's own `runtime/` planted for one run and restored after it, follows
below. The other three runs the script named were stopped by their PIDs at 02:50, each a repeat of this
one on the same runtime.

**The red half, run** (`build/p272-ce/tests/red2.sh`, 03:02:28 to 03:13:28): planting the copy's own
`runtime/` would have rebuilt every unit of the compiler's test build cold (a first try, `red.sh`,
compiled 154 units in its first ten minutes at load 23 to 28 and was stopped at 03:02 by its PID, its
`EXIT` trap restoring `hero_printing.c`: `cmp` with the saved bytes equal, `git diff --stat -- runtime`
empty). So the test binary was built against the tree's runtime (`HEROES_RUNTIME`, its units warm, 0 new
`tu-` folders in its first five minutes) from a working folder, `build/p272-ce/redcwd/`, whose
`./runtime` is a copy holding item 4's *gap* and whose `build` links to my copy's: the tests find that
`./runtime`. **Exit 1**: *assert failed: layer_left.read(words[0]).len() == 0 at cli/layer.hero:155:12,
in layer.linked_program, left: 1, right: 0, called from cli/layer.hero:271 ... 1 test, 1 failed*
(`tests/red2-a-link-carry.out`). So under the route the project's own slip inside question 15's gap,
which Rule 7 passes (§ 10) and which leaves every program that does not need its member building, **is
red in the compiler's own tests on this Mac**; that it is red on MSVC's leg rests on the assert standing
outside `:371`'s gate, read, and is the CI's to run.

## 15. Item 5, the cost in lines, and where they land (02:33, `git diff`, the awk)

Every line is in `compiler/cli/`: `git diff --stat 792b884f2 -- compiler/lex* compiler/parse compiler/check
compiler/ir compiler/emit runtime seed` prints nothing. Lexer, parser, checker, descriptors, IR,
ownership, emitter, runtime: **zero**. It is no core construct (design.md §1.7): no form, no type,
no diagnostic code; one message (`layer_refused.needed`) beside R2's.

| module (`compiler/cli/`) | code lines, layout rule, before → after | `wc -l` before → after |
|---|---|---|
| `layer.hero` | **300 → 238** | 767 → 693 |
| `layer_compiled.hero` (new; `compiled`, `Archived`, `base_of` moved out of `layer.hero`) | 0 → 116 | 0 → 136 |
| `layer_member.hero` (new; (g)) | 0 → 104 | 0 → 116 |
| `layer_left.hero` (new; kept and told) | 0 → 106 | 0 → 127 |
| `layer_refused.hero` | 102 → 124 | 181 → 232 |
| `layer_swift.hero` | 282 → **299** | 356 → 376 |
| `reached_each.hero` | 155 → 173 | 268 → 290 |
| `round_link.hero` | 55 → 59 | 58 → 63 |
| **sum** | **894 → 1,219, +325** | **+528, −125** (`git diff --numstat` +149 −125 on five files, 379 new) |

The compiler is 1,042 modules and 180,927 code lines by the same rule (the awk over `git ls-files
'compiler/*.hero'`, 02:33), so the route is 0.18 % of it, about 8 % of a Pascal-P4; it fits one person.
What the ceiling says per file: `layer.hero` and `whose.hero` gave nothing and `whose.hero` is untouched;
**`layer_swift.hero` stands at 299 of 300**, so the next line it needs is a split. The repairs §§ 11
and 13 owe are priced, unbuilt: N3 before the link about 25 to 30 code lines (the program's bound names
of its `layer` groups, `runtime_bound.bound` and `layer_header.head_of` as `layer_link.binding_of`
reads them, against each left-out member's `c_words.used`), the wording about 3, removing the build's
private archive after its link about 10, Rule 7 at the build's words about 10 in
`tests/harness/layer_compiles.hero`; so **about +375 code lines in all**, an estimate.

**The ceiling, judged by the suite** (`build/p272-ce/layout/`, 02:33 to 02:52:23): `heroes-g3 run
tests/harness/main.hero -- ./heroes-g3 layout compiler/cli/<module>.hero` for each of the eight, each
*layout (only ...): 4 passed, 0 failed*, exit 0.

**What the cache costs** (`du -sh`, `ls`): (g) keeps each member's object beside the archive, so a
fresh `build/` after the clock program holds 16 MB under (g) against 13 MB under the base
(`i1/{g,base}/tree/build`); and **a refusing machine leaves its private archive behind at every
build**, 2,068,960 bytes plus its records (`hole2/g/build`: two after two marker-on builds;
`count/g/compile/build`: four after four builds), which nothing removes: on a machine that refuses a
member for good, a hundred builds leave about 200 MB. The base leaves one only where a file moved under
it (defect 3129's path). A condition (§ 16).

**Every verb that links** (question 20): `heroes build`, `run` and `test` reach the link through one
place, `assemble.hero:275`'s `round_link.linked` (`grep -rn`, read), which the route wraps. Run for two:
`heroes-g3 run clock.hero` against the cut runtime exits 0 and prints its readings (*readings that
went back: 0*), `run print.hero` exits 2 with § 9's telling (02:34). `heroes test`: read, not run.

## 16. Verdict

- `verdict`: **veto**, on soundness, the ground the brief gives this seat; no core construct and no
  ceiling breach is involved. Three objects, each run:
  - **(b′) without (g)**, panel 266's stage C on today's one archive under today's `stood.held`
    (`heroes-v`): **veto**. A cause outside the key (a `clang` failing `-c` and `-fsyntax-only` while a
    marker stands) is published under the archive's key and served after the cause is gone, and the
    program that needs the member is told *No space left on device* at exit 2 (§ 7). Hole 1 it closes.
  - **The proposal as worded** (*left out only where `-fsyntax-only` refuses it too*, *the refusal
    kept beside the member's key*): **object**. A refusal kept beside a key is § 7's hole by another
    door (the historian's H1 to H4, its N1); the re-ask leaves question 16's class stopping every layer
    build, a class the tree holds in 16 directives (§ 10), and buys nothing once nothing is kept.
  - **(b′) with (g) as this seat built it** (`heroes-g`, `heroes-g3`): **veto until two repairs are
    built and run**. It links the wrong definition at exit 0 (§ 11: Linux arm64, `printing: 42`,
    both folders) and tells a false cause (§ 13: a Windows name bound on a Mac told as a Mac member's
    refusal, exit 2). Everything else it was built to answer, it answers, run: holes 1 and 2 closed by
    construction (§§ 5, 7), the *never warm* cost ended (one member's compile a build, § 8), Swift left
    out the same way (§ 12), the project's own bug red in the compiler's tests (§ 14: run on this Mac, exit 1; MSVC's leg by reading),
    `-c`-only refusals left out (§ 10).
- `section`: design.md §1.12 (*a guarantee that ends quietly is not one*: a bound C name answered by a
  definition the program did not bind, at exit 0), §4.17 (a message must be true: *defines*, § 13),
  §1.7 and Part 5 for the cost (no core construct: every line in `compiler/cli/`), §1.1 for the ceiling
  (per file: `layer_swift.hero` at 299). CLAUDE.md § 12 (*a refusal is held to the same standard as a
  feature*) is why a route this seat built is vetoed by this seat.
- `implementation_cost`: **+325 code lines** by the layout rule (+528 −125 by `wc`), eight modules of
  `compiler/cli/`, three new (`layer_compiled` 116, `layer_member` 104, `layer_left` 106), `layer.hero`
  300 → 238, `layer_swift.hero` 282 → 299; lexer, parser, checker, IR, emitter, runtime, seed: 0
  (§ 15). The repairs owed: about +50 more, estimated, so about +375; 0.2 % of the compiler's 180,927.
- `needed_for_self_hosting`: **no**. The compiler builds and tests itself with every member compiling;
  nothing of it needs a member left out (Principle 0: this enters, if it does, as robustness, CLAUDE.md
  § Precedence rank 3, not as compiler need).
- `argument`: (b′) is buildable inside the ceiling, all in `compiler/cli/`, and (g) without a kept
  refusal closes both holes by construction: nothing a refusal made outlives its build, at the price of
  one member's compile per build on a refusing machine. Without (g), today's `stood.held` publishes a
  transient omission and the next build tells a cause that is gone, run. But leaving a member out
  removes the one definition that made the compiler's trace refuse a foreign library's same name, so a
  program links a library's `hero_printing_last_error` and prints 42 at exit 0 on Linux; and *defines*
  is a claim a build that could not compile the member cannot make. Both are repairable before the
  link; neither is repaired yet.
- `prediction`: at the step of M-homed-issues that lands (b′), the diff adds **at most 450 code lines
  by `suite_layout`'s `code_lines`, every one under `compiler/cli/`**, and moves no line under
  `compiler/lex*`, `parse/`, `check/`, `ir/`, `emit/` or `runtime/` (this route +325, its repairs
  estimated at +50). Falsified by `git diff --stat` and the awk over that commit: a line outside
  `compiler/cli/`, or more than 450, means the route needed what this seat says it does not.
- `condition` (each a run on the route's own stage 3; all five lift the veto to **approve**):
  1. **The swap shape stops**: § 11's Linux arm64 run with `hero_printing` cut, the library in
     `/usr/local/lib` and in the multiarch folder, **exits 2 told the member** (N3, the left-out names
     checked before the link), never 0 and never 42; and the same with a library supplying a name a
     compiled member needs of a left-out one (question 7's direction, unrun here).
  2. **No word claims what the build could not compile**: § 13's `offered.hero` with the planted Win32
     member reads *names it ... cannot tell whether* at exit 2, or R4 at exit 1, never *defines*;
     the blind seat's reading of *defines* re-scored or re-run on the amended sentence if it moved.
  3. **(g) with no refusal kept across builds and no `-fsyntax-only` re-ask** (§ 7's (g) rows), and the
     proposal's two clauses that say otherwise struck; (b′) never lands on the one archive alone.
  4. **The project's bug red on every leg twice**: `linked_program`'s assert (§ 14), and Rule 7 compiled
     at the build's own words, `-c`, `compile_words` and `level_words` at `-O0` and `-O2`, so § 10's
     *gap* and *asm* turn the `runtime` suite red on the four CI legs, MSVC's among them.
  5. **A refusing build leaves no archive behind** (§ 15: about 2 MB a build today), and
     `layer_swift.hero` split before it takes the line it is one short of.

**Panel 266's vetoes, one by one** (its file, § What a veto compels; its compiler-engineer's §§ 2, 4,
5, 9), against the route built here:

- **(b) as proposed, a transient failure cached as an omission, then a false cause** (266 § 9):
  **answered by (g) with nothing kept**, run (§ 7, hole 2 under `heroes-g`, every step 0/0); and
  **shown still standing against (b′) without (g)** on today's tree (§ 7, `heroes-v`, steps 3 and 4
  build 2 told a full disk that is gone).
- **(b) without a new message, *defines it nowhere*** (266 § 4): answered in part, run: a link needing a
  left-out member is told `layer_refused.needed`, never `why_unbuilt` (§§ 4, 9, 12, Swift included);
  **not answered whole**: its *defines* is false where the name is another target's (§ 13), the very
  class of claim 266 § 4 vetoed, by the opposite word. Condition 2.
- **(h), the cause read by where clang stopped** (266 § 2): not used. The route reads no cause from
  the place; it quotes where clang stopped and clang's words, R2's ratified sentence.
- **266's condition 4, the swap shape** (266 § 5, unrun there): **run here, and it fails** (§ 11).
  Condition 1.
- **266's condition 3, the project's bug red on every target, MSVC's included**: the assert in
  `linked_program` stands outside `:371`'s gate (§ 2); green on the untouched tree here (§ 14), red with
  the *gap* runtime (§ 14, exit 1, `left: 1`); the MSVC leg is the CI's, unrun. Rule 7 at the build's words is condition 4.
- **266's condition 5, Swift left out the same way**: run (§ 12).
