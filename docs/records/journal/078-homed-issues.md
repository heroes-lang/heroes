# 078 · M-homed-issues: every issue open on 2026-12-03 run again and homed, every defect repaired, and a close that leaves none of its own issues open

## Goal

On 2026-12-03 the author asked for a step that triages every open issue, meant as: *something is
missing that triages all the open issues; and remember I want to reduce the open issues, to reach
zero at the end*. Row 79 entered and opened that day (`9f181da26`, step 1), when GitHub held 103
open issues, 52 defects, 38 tasks and 13 features, 78 of them on M-rebel-packages-manager. The row
asked every issue open at its start run again against the tree and left closed with the commit
that settled it, closed with its reason, repaired here, or re-homed on the row that owes it; every
open defect repaired, the `improvement`s too; and a rule of the close, that a milestone leaves none
of its own issues open (`/step` § 5). Zero open issues is M-publication-gate's condition. The
reasoning, and the author's answers, are `docs/roadmap/milestones/M-homed-issues.md`.

The work ran in rounds: batches 40 and 41 (step 5, `604f28486`, where `m-compiler-layout` stands,
journal 077's account); step 6's re-check against `7706806e5` on 2026-12-07; and rounds 268 to 274,
2026-12-08 to 2026-12-14, each gated once on this Mac, its durations a row of
`docs/measurements/063-the-gate-ledger.md` (`62256c590`). During round 274's first gate the author
moved the full net to the CI's legs. From `m-compiler-layout` to round 274's head `20455a3e0`,
`git log` counts 211 first-parent commits and 292 that are not merges.

## What surprised

**A bisect's first culprit was a stage, not a commit.** The close's latency record, on round 274's
stage 2 at `20455a3e0` (`sources 097c3f490681c7ae`), read `check` best 12.90 s and the warm build
69.00 s, both past decision 3042's level (12.3 and 66.0 s). Against m-compiler-layout's compiler
(`604f28486`), `check` was slower in 6 of 6 pairs, the median by 3.0 %, and task 3007's corpus
clock (55 programs of `examples/`, 21,086 lines) by 3.8 %. A bisect on that clock over the 100
first-parent commits touching `compiler/` or `runtime/` since `604f28486` first named a culprit
that was a stage effect: a commit's stage 2 carries the seed's flags and its stage 3 its own, and
the two emit the same C byte for byte. Read again with that held, it named
`-fstack-protector-strong`, which `a340a9139` added to the compiler's flags for defect 3188.

**On Windows, how `raise(SIGABRT)` ends a program depends on what started it.** The CI's
Windows x86-64 leg read three `run` cases red at `-O0` at round 274's second and third pushes
(runs 49111162945 and 49191363094), each saying the runtime's panic and then ending 3 (defect
3309). The status is older than the check: before `f24756287` (defect 3255) the run form passed a
stop whose words were said, whatever its status. All three end through `parts/sigguard.c`'s
`hero_signal_stop`, which called `raise(SIGABRT)` under the default disposition, and the lane
first wrote that the UCRT ends that with `_exit(3)`. The box said otherwise: the three `-O0`
binaries started from cmd, from PowerShell (a file, and .NET's pipes) and from MSYS bash ended
0xC0000409, and only the harness's own start read 3; why is not established. Ended by `abort()`,
as `parts/panic.c`'s `hero_abort_said` ends every other stop, they ended 0xC0000409 from every
starter tried and the run form passed all three (`1d3afd630`); POSIX keeps `raise`.

**Where a vectored handler is registered decides whether ASan's report finishes.** On Windows the
three null-read cases of defect 2558 built `--sanitize` printed ASan's first three lines and died
0xC0000005, where the run form wants ASan's exit 1 (defect 3308). The case's header stands for Go's
c-archive and was taken to behave as that library does. On the box, C programs with no Heroes
runtime, 10 runs each at `-O0` and `-O2`: a handler declining every fault ends ASan's report at 1
in 20 of 20 registered last, 0 of 20 registered first, and 20 of 20 registered first and marked
`no_sanitize("address")`. Compiled into the program, the header's handler carried the sanitizer's
checks, which a library linked built does not; with `lib_veh` so marked (`20455a3e0`), 60 of 60
runs end at 1 with ASan's `SUMMARY`, where 53 of 54 died after its third line before.

**A word in front of a program on a Windows command line rewrites its status.** The sanitised legs
handed ASan's fill through an `env` word, on the box Git's MSYS2 `env.exe` (defect 3257). Measured
there, a program ending by TerminateProcess at each status: 0xC0000409, 0xC0000374, 0xC0000096,
0xC00000FD and 0xC0000094 read 127 through it, 0xC0000005 2816, 0xC000001D 1024, 0x80000003 3.
`freed_bytes`' comment had called `env` the one way to give a child a variable; the fill is now
given at the spawn (`f2d6623e5`). Darwin's `/usr/bin/env` replaces itself, so the box is the
test's only witness.

**The growth of `check` is the compiler's own.** Task 3007 asked what part of `check`'s 37.8 %
growth since m-package-manager is the compiler's and what part its larger input, which decision
3042 could not split. On 54 programs of `examples/` (19,942 lines) that m-package-manager's
compiler accepts, today's is slower in 6 of 6 pairs by 36.8 % (bests 0.94 to 1.29 s). Much of it is
paid before a program is read: 100 checks of a two-line program take 0.70 s with
m-package-manager's compiler, 1.20 s with m-compiler-layout's and 1.24 to 1.30 s with today's, four
rounds each, about 5 ms more per invocation, a cost older than this row.

## What broke and why

- **Round 268's push read red on every leg of the CI** (run 48180538197), and round 269's on the
  same fronts, after a gate on this Mac that had answered its own reds (`ad2e6d570`). Seven
  defects came from the legs and the box, 3209 to 3215, round 270's: among them the net's own tests
  reading an unset `HEROES_COMPILER` where the CI's stage 2 carries the seed's library (3209), and
  a coroutine's first frame record stopping a correct program under ASan on Linux arm64 (3211).
- **Two builds of one project raced on one object** (defect 3216): two `run` shards of round 270's
  gate exited 2 at the harness's own build over a cold cache. The probe's C and object sat at a
  path every build computed alike: 102 of 300 builds failed on this Mac and 28 of 300 in Linux
  arm64 before, 0 of 300 once each build wrote and removed its own (`0a46eaa80`).
- **A judge weaker than its claim passed a stop that faulted.** A `!panic:` case asked its words
  and any status but 0, so defect 3252's case passed on the box against a runtime whose guard
  said `panic: stack exhausted` and then died 0xC0000005 (defect 3255), and `heroes test`'s FAIL
  line said nothing of how a process ended (defect 3256). `tests/harness/stop_status.hero` holds a
  status to its report's kind (`f24756287`), the FAIL line names the death (`79357b3ae`), and the
  stricter form read defect 3309 at the next push.
- **The callback's decision stack rested on a premise a signal breaks** (defect 3307):
  `hero_cb_jumped` took a jump made while the slot reads 0 to abandon the decision, and a handler
  whose signal came while the stub held the slot, its jump staying inside it, falsifies that.
  Three narrower criteria were each measured short of the defect. The new case failed 3 runs of 3
  at `-O0` and printed *stack smashing detected* 3 of 3 at `-O2` in Linux x86-64 (emulated on this
  Mac) before, and 80 runs of 80 ended at 0 there and on this Mac after (`333533bfd`).
- **`check` and the build crossed the latency level** (the bisect above). Today's compiler against
  itself built without `-fstack-protector-strong` is slower in 6 of 6 pairs on the corpus, 3.0 %,
  its `__text` 22.82 MB against 21.74; the rest is the input, 259,865 lines in 1,011 modules at
  `604f28486` and 272,812 in 1,064 now (+5.0 %). `a340a9139` had reported its own cost, a warm
  build of 64.41 s real before and 68.40 s after. The protector stays: it closes a corruption
  class, and robustness outranks the compiler's speed (CLAUDE.md § Precedence). By decision 2282's
  rule the level rises, `check` 14.2 s and the build 75.9 s; the seed's clock stays at 12.3 s.
- **The first call to a C function wrote three kilobytes below a jump** (defect 3311). Task 3015's
  owed run, the first to measure C's jump footprint, read on native Linux x86-64 a program jumping
  out of a callback write 3,480 to 3,576 bytes below the jump at `-O2` and `-O0`, and the C
  library's `longjmp` alone 3,304 to 3,336, where the burnt-low case leaves a fibre 512. The cause
  was lazy binding: the first call through the procedure linkage table runs glibc's resolver on
  the caller's stack, which saves the extended registers there. In the amd64 container the C
  alone read 1,640 to 1,672 bytes bound lazily and 72 bound at load. Every program linked for
  Linux is now bound at load, `-Wl,-z,now` (`1e0d99f33`); the program then reads 248 and 456
  bytes there, the runtime's own frames, 56 under the room at `-O2`, and native x86-64 is owed
  the run again.
- **A guard against a runaway nest made the nest run away** (defect 3312). Task 3171's leg read
  1,348 cases right and one wrong: a watchdog whose 100 µs alarm, installed `SA_NODEFER`, comes
  while two threads hold it, panicked at `-O0` under MemorySanitizer, 2,887 handlers nested. It had
  passed on the leg's first run. Defect 3293's guard, asked by every handler entered while another
  stands, scanned the 8,192 slots of the callback registry before asking the decision stack, whose
  answer costs one comparison; in the amd64 container a nested wrapper held its signals 390 to 443
  µs, the scan 373 to 405 of them, so each alarm arrived inside the last and paid the same. The
  guard asking the decision stack first, or returning at once, or an alarm of 1,000 µs, each read
  3 runs of 3 right. The repair, 717e582e1, asks the innermost range first, then the decision
  stack, then a record each thread keeps of the stacks it mapped for callbacks, sorted and read by
  halves, at most 32 reads a pass and never the registry; in the container, MemorySanitizer at
  `-O0` and `-O2`, the witness and both new cases read right in 3 legs of 3, where the base had
  refused the witness in 2 and the first new case in 3, and a nested hold fell from 269 to 278 µs
  to 8 to 13.
- **A run GitHub's filters left out read as no run** (defect 3314). The texts' guard of round
  274's fourth push said ci.yml had no run for `1b861804b` and went red, while run 49297486016 was
  running; five hours later every list GitHub gives filtered by commit, event, branch or status
  still left it out, its record standing as it was created, and only the unfiltered list held it.
  The push guard asked a filtered list too, so a push would have cancelled that run unrefused.
  Both ask the unfiltered list beside the filtered one since `d4cac28cf`, reading the commit and
  the branch from each run; the old question alone, asked again, still said *judged by nothing*.
- **A callback's instructions on Linux x86-64 crossed their ceiling** (task 3004). The owed run
  over `1b861804b` read the base `991f06a12` 223.01 instructions a callback and today 600.00 at
  `-O2`, +376.99 against the +320 of 2026-12-11, the first count on that platform since defect
  3259's repair; how much of it is that repair's is unread. The author raised that platform's
  ceiling to +380, as Darwin's had been raised to +360, the slimming staying task 3296.

## What landed, and what carried forward

**The chain's entry**: **79 · M-homed-issues**, done 2026-12-14, `m-homed-issues`, every issue
open on 2026-12-03 run again against the tree and left closed, repaired or on the row that owes it;
every open defect repaired; and a rule of the close, that a row leaves none of its own issues open.

**What landed.** Step 1 (`9f181da26`): the chain re-ordered, `records/homes` taking a retirement
*into none*, and `/step` § 5 the close's bullet. Steps 2 to 5: panel 265 (`003ef4b16`,
`fa301b7ce`); batches 40 and 41, 132 defects closed at their gate (`604f28486`). Step 6
(`0ddd43a77`): the features and tasks still open from the start, and three filed since, run again
against `7706806e5`, each with its comment: 13 stayed on the row that names them, 2 closed as no
longer applying, 2 moved to M-published-packages, 1375 waited on its decision, 24 came here. The
sittings 268 (`d5f968da0`), 269 (`559637217`), 272 and 271 (steps 7 and 8), and step 9, the
author's answers of 2026-12-11 (`589321a4f`). The rounds: 268, 48 defects; 269, five and the
author's 1b; 270, seven; 271, defect 3216 and the colouring of the site and VS Code; 272, no
defect; 273, the project's rules starting `texts.yml` alone (`58794b8a7`); 274, four pushes,
the first three's ledger rows naming 27, 38 and 17 defects in their commits, the fourth carrying
3304 to 3309 and the latency close (`e7fc8e972`). Task 3171's MemorySanitizer leg read 148
failures in four classes on its first CI run, three of its own causes repaired (`5f03f9738`).
GitHub's search counts 264 defects closed from 2026-12-03 to 2026-12-14, 117 on this row's
milestone and 134 on M-rebel-packages-manager's, where batches 40 and 41 stood (read at 20:33 on
2026-12-14, before the close's own three).

**The counts, before and after.** Before, 2026-12-03: 103 open, 52 defects, 38 tasks, 13
features, no decision. After, `gh issue list` on 2026-12-14, before round 274's fourth push: 46
open, 6 defects, 27 tasks, 13 features, no decision; M-delivered-toolchain 19, M-homed-issues 11,
M-promised-surface 10, M-compared-languages 2, M-publication-gate 2, M-launch-posts 1, and defect
3306 on no milestone; M-rebel-packages-manager's GitHub milestone closed, 0 open. This row's 11 are
defects 3304, 3305, 3307, 3308 and 3309 and tasks 3004, 3007, 3013, 3015, 3049 and 3171; the
close's rule asks that list empty when the tag is placed. At the close, read at 20:33 on
2026-12-14 before its own closes: 42 open, 4 defects, 25 tasks, 13 features, no decision;
M-delivered-toolchain 19, M-promised-surface 10, M-homed-issues 8, M-compared-languages 2,
M-publication-gate 2, M-launch-posts 1. This row's 8 are defects 3311, 3312, 3313 and 3314 and
tasks 3004, 3015, 3049 and 3171: seven close after this commit, and defect 3313, `adjacent`, a resume
to address 0 told as a call through a null function pointer, goes to no milestone with a dated comment saying why, so 35
stay open, an arithmetic of those two lists and not a reading.

**The predictions the close scored**, 23 found by a reading of the sittings and the ledger
(`grep` of this row's name and its tag over `docs/panel/`, the milestone pages and the spec's
ledger): ten already scored where they stood; panel 265's P3 and panel 244's ffi-pragmatist
lapsed, their antecedents never met and no row spent; panel 266's ffi-pragmatist held, its
historian void and its compiler-engineer falsified as worded; panel 267's spec-warden falsified
as worded, held in substance; panel 268's P1 falsified, its P3 held; panel 271's ffi-pragmatist
held on Darwin arm64 with raylib 6.2's own header and on the stand-in run here, the three other
legs unrun as worded, no header there, and its compiler-engineer held, `check rebel --apply
--in-place` writing 20 marks in 13 files and the 47 roots then checking at exit 0; panel 272's
spec-warden (b) falsified, `clock` building past the planted slip as R1 means it to, (c) void,
its compiler-engineer falsified on the count and held on the place, its ffi-pragmatist held as
worded, the plant not deciding it. Each is written in its sitting's file, dated.

**The features and tasks two tags old**: of the 39 open that day, 23 were filed before
`m-compiler-layout` (2026-12-06 at 02:35), and every one carries a comment after that tag naming
the commit it was run again against, step 6's of 2026-12-07 or a later one; task 3158 was filed
an hour and 36 minutes after the tag (03:11:54Z against 01:35:40Z).

**Carried forward.** The start-up cost: about 5 ms more per invocation between m-package-manager's
compiler and m-compiler-layout's, measured on 100 checks of a two-line program and not located;
that it is about 0.27 s of the corpus clock's 0.35 s is an arithmetic, not a measurement. The
four tasks whose runs were owed through `.github/workflows/owed-runs.yml` ran on the author's
dispatch after the fourth push and closed on their readings: 3004 past its ceiling, raised (above);
3013 every Linux build at 987 to 999 stops in 1,000, its Darwin job never given a runner; 3015
green but for its fourth item, defect 3311; 3171 1,348 cases right and one wrong, defect 3312,
none of them the leg's own, so the leg went back into `ci.yml` at the close, its `msan` job, and
the push's run is the one that judges it (the coordinator's recommendation, taken with the author
not having chosen; the author's 1B of 2026-12-11 had asked a green dispatched run first).
Defect 3313, `adjacent`, found reading 3013's runs: four runs in 2,000 at `-O0` and `-O2` that a signal handler's
switch left at address 0 were told *a null function pointer was called*, a cause the program never
had; it leaves this row for the open list, where the batches' order takes it. The decision taking
the raised level is 3310, filed and closed on 2026-12-14 after the commit that raised it,
`e7fc8e972`. On other rows: task 3296 and
feature 3292 on M-promised-surface, task 2593 on M-delivered-toolchain.
