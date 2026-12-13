# Panel 271, compiler-engineer (read `00-shared.md` first; written 2026-12-11 between 00:56 and 01:00:34 CET (`date`, `stat`); repaired from 01:20 on the critic's first pass)

**Your copy**: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/271-compiler-engineer/`, a detached worktree of
`792b884f2` (the shared brief's rules say how it is made and checked). Build in it and nowhere else. **Your
compiler is stage 3 or a byte copy of `.claude/worktrees/round-274/heroes`** (the shared brief's rules give both
commands), and `./heroes --version` must say `sources 0d8e35f037428249` before any run: the seed's compiler is
`6a6f271f7d98b0d9` and stage 2 `27306505327f225f` (each built and read on 2026-12-11), since
`compiler/library_source.hero` has moved twice since the seed's last refresh (`0baca4205`, `f9241764d`;
`.claude/rules/verification.md` § The compiler that judges is a build artifact, its correction of 2026-12-10: the
compiler that judges is the first stage whose `--version` names the tree's key). For every route you prototype in
`compiler/`, the compiler that judges it is built from your edited tree by that compiler, `./heroes build
compiler/main.hero -o heroes-next`, and by `heroes-next` once more where the route touches
`compiler/library_source.hero`. **Never print a credential** (`gh auth status`, never `gh auth token`). **No paid run.** **Write your
report as you go** to `.claude/worktrees/panel-271/docs/panel/271-reports/compiler-engineer.md`, and nothing else in
that tree.

Your ceiling is the compiler's cost and soundness (design.md §1.1, §1.7, Part 5; grep them, never from memory); your
veto stands on soundness. You judge questions 1, 2, 3 and 4 of the shared brief, each for what it costs the compiler
and the runtime and whether it is sound; the spec's words are the spec-warden's, the reader's the blind seat's.

## Where to read (line counts by `wc -l` at `792b884f2`; cite lines in your report)

- **Question 1**: `compiler/check/moved.hero` (150; its head, lines 1-38, states the intraprocedural rule and the
  refusal of a program-wide summary at 25-32), `moved_calls.hero` (166), `moved_walk.hero` (344),
  `moved_errors.hero` (88; the note at 48), `check/flow.hero` (461), `check/crossing.hero` (219),
  `check/consuming.hero` (265) and `check/acquiring.hero` (348); the parser's parameter marks, `compiler/parse/marks.hero` (342)
  and `parse/decl.hero` (516); the grammar line `spec/heroes-spec.md:164`. Find, and say with the lines: in what
  order the checker sees a program's modules and a package's, whether the body of a package function is in reach when
  the caller's body is walked, and what a summary would need cached or ordered.
- **Question 2**: the acquisition's entry `hero_handle_acquired_at` (`runtime/parts/alloc.c:1400`, the file 1844),
  emitted by `compiler/emit/handle_traffic.hero:193` (299) with `&` and `stop_place.HERE`; the leak's report
  (`alloc.c:585-600`) and its places (`runtime/parts/place.c:150-208`, the file 390); panel 253's R5 walk,
  `runtime/parts/calls.c` (814), and its line resolution under `heroes run`; panel 230's `hero_caller`,
  `compiler/emit/stop_place.hero:50-80` (248) and `compiler/emit/signature.hero` (350).
- **Question 3**: `compiler/cli/value_fetched.hero` (138), `constant_dump.hero` (413), `enumerator_value.hero` (56),
  `value_c2.hero` (218), `value_init.hero` (404), `value_ask.hero` (355), `value_run.hero` (385),
  `compiler/cli/clang_floor.hero` (240); where the build uses a constant's value once it has one (find the readers of
  what `value_fetched.refusals` and `value_ask` produce, and say whether the emitted C names the constant or its
  value).
- **Question 4**: `runtime/parts/cbstack.c` (5388), lines 22-27, 950-972 and `hero_cb_decide`; and where the held
  stacks are counted against the gibibyte (find the bound's code; the abort's words are in the shared brief).

## What to build and run, in your copy

1. **Question 1, three routes built far enough that their numbers are yours**: (S1) R16's one-level summary;
   (S\*) the summary through any depth of calls (the shared brief's (S)); (M) the `consumes` mark on a Heroes `@`
   parameter, checked against the body, and say whether it should be required wherever the body ends the parameter
   on every path. Run each on `docs/panel/271-briefs/reproducer/2298/` (`u1`, `u2`, `u3`, `direct.hero`, copied into
   your folder; arm C's marked module is `docs/panel/271-briefs/blind/t1/slot-C.hero.txt`, named so because it does
   not parse today, copy it as `slots/slot.hero`): the blind seat's key for arms B and C
   (`docs/panel/271-briefs/blind/runner/key-answers.md`, task 1) is a text key until your build answers it. Then the
   census of what each refuses: `heroes check`, trunk against route, over the tracked `.hero` files that build today
   **but `docs/panel/`'s**: `git ls-files '*.hero'` read 10,356 on 2026-12-11, of them 4,252 under `tests/golden`,
   1,952 under `rebel/library`, 1,408 under `rebel/examples` and 1,238 under `docs/panel` (`git ls-files '<dir>/*.hero' '<dir>/**/*.hero' | sort -u | wc -l`), the last being sittings' probes, many written to fail, so they are left out; and the golden forms the
   rule names (`check`, `run`, `emission`, `determinism`, `corpus`; `.claude/rules/verification.md`, *A NEW CHECKER
   RULE*), with Rebel's packages among them, since every package over C is where (S) and (M) bite (`rebel/library/`).
   **Bound it**: at most two processes side by side (`xargs -P 2`), since the other seats with a shell and other sessions' lanes build beside you, and a
   census not finished within 60 minutes of wall per route is stopped and reported with how far it got and which
   routes it covered; take the full census on the route you would adopt first. A correct program refused is a
   finding. Report each route's lines and the work it adds to `heroes check` (what is computed, cached or walked
   again per call); **time nothing** (the shared brief's rule): the coordinator times the adopted route by
   `latency.hero compare` with the machine still.
2. **Question 2**: price (W), (P) and (T) in lines and in the work added per acquisition and per call, and build the
   one you would adopt far enough to run `leak.hero` and say what it prints; say what the Windows arm prints (the walk
   there is the system's today, `runtime/parts/calls.c:68-80` and `:528-585`, not the absence panel 253's R5 found).
   (T) is panel 253's conservative route (B) in its leak-time form (the shared brief's question 2); price it under
   that name. The ffi-pragmatist writes each route's C and counts the work it adds; you say what the compiler and the
   ABI must change; nobody times (the shared brief's rule).
3. **Question 3**: build panel 244's route (or a better one you can name) in `value_fetched.hero` and its neighbours,
   and run defect 2351's case and `reproducer/2358/fetched/` (copied): what is accepted, what is still refused, and
   with which words. Defect 2109's shapes and `PK_MINDIV`/`PK_OBJECT` must still be refused (or say why not).
4. **Question 4**: read the size rule against the measured 4,210,688 and 81,920 bytes. The 16 KiB is stated in the
   code as the stack's record's page (`runtime/parts/cbstack.c:74-76`, `:1119`, `:1342-1345`, `hero_cb_map` at
   `:1484-1498`, `counted = size + page`; the shared brief's § What the tree does today): confirm or refute that
   reading, say whether it differs on a 4 KiB-page Linux and on Windows (`:1503`, `HERO_CB_WIN_LOW` at `:1065`; code
   reading; the ffi-pragmatist runs Linux arm64), and say whether the file's head, `:22-27`, which states the old
   rule (a range's whole size) against `:953-962` and `hero_cb_size_wanted` (`:1475-1482`, the room left, panel 263's
   R17), is a comment defect to file, and of which class.
5. **The unfiled finding**: `heroes run u1.hero` prints `called from 0x100033467, in h_1slotsslot_value` between
   the stop's place and `called from u1.hero:6`. `h_1slotsslot_value` is `slot.value` itself by its C name (`heroes
   build u1.hero --emit-c`, line 270), so the aborting frame is named twice, the second time by an unresolved
   address, and the same line stood with `7706806e5`'s runtime (the shared brief). Say, from the code, whether that
   is panel 253's R5 working as ruled (*"start at the aborting frame"*, its file, line 791) or a defect (with its
   class).

## End with

A verdict per question (adopt / adopt with conditions / refuse; your veto only on soundness), the route you would
adopt for each with what it costs (lines, per-call or per-acquisition work, the census's count of programs it newly
refuses), your conditions, and one falsifiable prediction with the milestone at which it becomes checkable.
