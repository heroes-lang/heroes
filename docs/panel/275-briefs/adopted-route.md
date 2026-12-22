# Panel 275, the build of the route the seats leave standing

Written by the coordinator on 2026-12-21 at 17:00 CET (`date`), after the five seats had reported and
before the synthesis. `/panel` step 3c: *a seat with Bash builds the adopted route in its own copy and
runs the cases the sitting named, before the synthesis is written. A route that does not build is not
adopted.* No seat built route A as its text states it, and none built W. This brief hands those two
builds to two agents, one each, in two worktrees. Neither gives a verdict.

Every sentence below that reports what a seat found is that seat's, named with its file: **a claim to
check, never a premise**. Where your run disagrees with it, your run is what you report, with the
command.

## What the seats left standing (the coordinator's reading of their final verdicts)

- At check, **route A**: the compiler-engineer and the historian approve, the ffi-pragmatist approves on
  five conditions, the spec-warden objects with no veto and stands aside if the census and the text come
  clean. Its text is `275-reports/spec-warden-A.diff` (sha256 `033e83bf...9eae9`, read with
  `shasum -a 256` at 16:57), the same bytes as `275-briefs/blind/runner/arms/A.diff`.
- At run, **route W** beside it: every seat that judged it approves.
- Defect 3356 (an ended element of a `[T]`, no copy made) is filed and is being repaired by another
  session in a lane of its own. It is not yours: do not repair it, and say what your build does on its
  two programs (`build/warden/t/d1c` and `d1h` in `.claude/worktrees/275-spec-warden`, copied first).

## Rules for both agents

- Your worktree is yours alone and detached at `be08d4de6`; build your own compiler inside it,
  `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-1`, then
  `./heroes-1 build compiler/main.hero -o heroes-2`, then stage 3 the same way from `heroes-2` (stage 3
  is the tree's compiler: `./heroes-3 --version` must print `sources 7054be7c6f54261f` before any edit).
  Never read a result from the trunk's `./heroes` or from another seat's binary, and never build or
  write inside another worktree: copy a file out of it first.
- Write your report file as you go, after each part, not at the end. An agent stopped by a limit or the
  network leaves what it had.
- A part you did not build is written `unbuilt`, a run you did not make `unrun`. Never describe as
  working what was not run.
- This Mac is shared and saturated (load average 57 at 16:59, `uptime`): one build at a time, a census
  with `xargs -P 4` at most, no timing of anything (a duration taken now is noise; say `latency unrun`).
- A program that may not end is built with `heroes build` and its binary run under `timeout`, its
  output through `head -c`; never `timeout heroes run`.
- No paid run (`claude -p`, an API call), no GitHub write, no `git commit`, `git add` or `git stash`,
  no credential printed, no file outside the repository's root. A time is written only after `date`.
- English, ASCII punctuation, no em dash. Format a `.hero` file you write with `heroes fmt <file>
  --in-place`.

## Part A: route A as its text states it

Worktree `.claude/worktrees/275-adopted`. Report `275-reports/adopted-route-A.md` (in the lane
`.claude/worktrees/panel-275/docs/panel/`).

Read first: `275-briefs/00-shared.md` (§ 2, the named cases; § 5, what is owed back), the A diff,
`275-reports/build-affine.md` § 2 (the detector), § 4, § 5 and § 7 (where the detector refuses more and
less than the text), `275-reports/ffi-pragmatist.md` (its five conditions on A, and its programs under
`.claude/worktrees/275-ffi-pragmatist/p275/h/`), `275-reports/compiler-engineer.md` § 9 (its conditions
on A).

Start from the builder's detector: copy `compiler/check/handle_copies.hero`,
`compiler/check/handle_copies_walk.hero` and its change to `compiler/checker.hero` out of
`.claude/worktrees/275-build-affine` into your worktree. Then make it the rule of the text:

1. what the detector tells as a `*_copy_move` of a handle becomes a refusal at `check`, with one
   diagnostic code and a message that carries what is needed to fix it (which place moved, where it is
   read again);
2. the text's lend: an argument to a parameter with neither mark is lent, **a value built as an
   argument lending what it holds**, and what a function was lent and what it binds or builds from it is
   lent too: handed on, never returned, kept past the call or ended. The builder says its detector
   refuses more than this in two places (§ 7); close both;
3. where the builder says the detector reaches less than the text (`repeat`, `sort`, `filter`, `find`,
   generic bodies): reach them, or write exactly which you did not;
4. `(thread T)` and `(mailbox T)` stay out, as the text's *a handle a group declares* says.

Then run and tabulate, `check` exit, run exit and output for each: the four `limit-*` cases of a copy
and both `==` shapes of the critic (00-shared § 2); the ten run goldens 00-shared § 2 names; the two
counted-object goldens; `275-briefs/blind/reference/w1`, `w2`, `r1` and `blind/task2/main.hero`; the
ffi-pragmatist's programs; defect 3356's two; `./heroes check compiler/main.hero` (the compiler must
still compile itself: say the count of lines refused if it does not); every root program of
`examples/`; and the census of `check` over every tracked `.hero` file, your compiler against your
unedited stage 3, files moved 0 to 1 by root, with the blind set (red on both sides) counted apart.

For every correct program your rule refuses in `examples/` and `tests/`, and for each SHAPE of refusal
in `rebel/` (the builder's § 6.2 and § 6.3 list them: a list of handles, a handle in a record and beside
it, a loop over a lent list, a handle taken out of a map, a wrapper built from a parameter and
returned): write the rewrite the text allows, compile it and run it, or say `no spelling under the
text` and show the nearest attempt and its refusal. This is the ffi-pragmatist's question: does the rule
leave every correct program a way to be written.

Owed at the end: the code lines added in the `layout` suite's unit and every module over its ceiling;
which paths you touched (the compiler-engineer predicts none under `compiler/ir/`, `compiler/emit/` or
`runtime/`); what is unbuilt.

## Part W: the dead set with no window

Worktree `.claude/worktrees/275-w`. Report `275-reports/adopted-route-W.md`.

Read first: `275-briefs/00-shared.md` § 2 and § 4 (route W), `runtime/parts/alloc.c` around
`HERO_DEAD_WINDOW` (line 1126 at `be08d4de6`, `grep -n HERO_DEAD_WINDOW runtime/parts/alloc.c`),
`275-reports/compiler-engineer.md` (its section on W: about 25 C lines, 16 bytes an ended life whose
address is never reused, its prediction of a peak under 64 MiB on the million case),
`275-reports/ffi-pragmatist.md` (its emulation on SQLite: 96 addresses for 2,097,152 statement lives),
`275-reports/spec-warden.md` (W's text and count).

Build it: an ended life stays in the dead set until C hands its address out again, whatever number of
lives end after it. Then run, with a compiler of yours carrying the edited runtime:

1. `tests/golden/run/limit-a-copy-read-after-a-million-later-ends-is-not-caught.hero`: today exit 0;
   say what it does now, and its peak memory (`/usr/bin/time -l`, the `maximum resident set size` line;
   a size, not a duration);
2. the other `limit-*` goldens and the ten run goldens 00-shared § 2 names: unchanged, or say which
   moved;
3. the growth: a program that opens and closes N lives through a C allocator that never reuses an
   address (a bump allocator in a header) for N of 10^5, 10^6 and 10^7, peak memory at each; and the
   same through `malloc` and `free`, where addresses come back. This is the compiler-engineer's
   condition: *object if a server's dead set passes 10^5 entries and keeps growing*. Report what the
   memory does; the judgement is not yours;
4. `heroes run tests/harness/main.hero -- <your stage 3> runtime` and the `run` form narrowed to
   `limit-` and to `handle`, their count lines whole (never through `head` or `tail`);
5. clang's warnings on the runtime as the seed's command builds it, and under
   `-fsanitize=address,undefined` on the million case.

Owed at the end: the diff of `runtime/` (`git diff --stat` and the diff itself in the report), the C
lines removed and added, and what is unrun (Linux and Windows are).

## Corrected 2026-12-21 17:23 CET, after the critic's second pass (`275-reports/critic-reports.md`, G11)

Three sentences above handed the two agents a framing the critic showed wrong or incomplete. They stand
as written; the corrections were sent to both agents at 17:23, while they worked.

- *"every seat that judged it approves"* (route W): the spec-warden's approval carries a condition,
  *object if the engineer's price of the set's memory is unbounded*, which the compiler-engineer's own
  analysis meets on paper (G4). Part W now reports the memory as its first question, on a real program
  where one can be driven, and what W must also change in the compiler's note, its goldens and the
  runtime's comment.
- *"the spec-warden ... stands aside if the census and the text come clean"*: its condition has a third
  part, the ended element of a `[T]` emptied or refused (defect 3356), which Part A may not repair. Part
  A reports what A leaves at exit 0 and never calls A clean for that seat.
- *"the ffi-pragmatist approves on five conditions"*: of the five the A diff meets one and half of a
  second, leaves three unaddressed and contradicts the fifth (G2). Part A builds the rule with the two
  that are the checker's, (2b) and (2c), and reports each condition by a program.

Added to Part A by the same message: a second binary for the route nobody listed (G6), route A reaching
only a handle type some `extern` ends, with its own table and census; the census in files and in lines
both (G5); and a heading naming the binary that judges the blind reading's arm A (G3).
