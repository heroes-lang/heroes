# Panel 265, shared brief: design.md says a second backend is scheduled, and the author has said never

**Read this first, then your own brief.** Written 2026-12-03 by the coordinator
of the lane `lane-chain`, and **repaired the same evening on the completeness
critic's first reading** (`docs/panel/265-reports/critic-briefs.md`, eleven
findings, every one taken; where this brief now says *the critic's reading* the
command is in that report and was run again by the coordinator). Every number
below was produced by the command written beside it or in
`docs/panel/265-briefs/commands.md`, run that day in the tree at `9f181da26002bf6eeb660c31c7fb24fd9bd9228c`
(`git log -1 --format=%H`), which is the tree you read. Where a sentence is a
question and not a premise it says so.

## The sitting, and what kind it is

**Four seats whose inputs differ**: `compiler-engineer`, `ffi-pragmatist`,
`spec-warden` and `historian`, and a completeness critic that read the briefs
before any seat started and reads the reports after. **The `llm-ergonomist`'s
blind reading is not convened**: under every option listed below no token of
`spec/heroes-spec.md` changes, so a reader of the spec alone has nothing new
to read, and its run is a paid one the author has not authorised for this
sitting. If the route adopted turns out to need a spec token, the reading is
offered with the synthesis.

**The specification does stand behind this question**, which is why the
spec-warden sits. It names no backend (`grep -c -i 'backend'
spec/heroes-spec.md`, 0) and it names clang once: § 13, lines 413-414, *clang
checks every result type, constant and record field against that header*
(`grep -n -i clang spec/heroes-spec.md`). The first draft of this brief read
the first count as *no sentence behind the question*; the critic read the
second.

**`retro-record` in its first half, provisional in its second.** The author
decided the first on 2026-12-03, in conversation, asked whether taking
M-qbe-backend out of the chain meant *not now* or *never*: **never**. That is
not put to you again. Record a real objection if you have one; do not stage
one. **The author ruled the row out of the chain, and did not rule where or
how `docs/design.md` says it**: the coordinator's plan said *Part 6, with its
falsifier*, which is a proposal and is among the things you judge.

## What happened to the chain

`ROADMAP.md` § The chain no longer holds a row for M-qbe-backend; its page,
`docs/roadmap/milestones/M-qbe-backend.md`, ends *Retired 2026-12-03 into
none*, and `docs/roadmap/scheduling.md`'s entry of 2026-12-03 records the
author's instruction.

## What design.md says today, every passage found

`grep -n -i 'qbe\|second backend\|backend-agnostic\|third backend\|wasm' docs/design.md`,
read on 2026-12-03, prints 19 lines, all in the rows below (the first draft's
grep had no bare `wasm` and missed `:623` and `:884`). Rows `:893-894` and the
second line of a pair (`:701`, `:4805`) are read beside them and are not the
grep's:

| lines | where | what it says |
|---|---|---|
| 623 | §1.11 | *Native compilation rather than wasm: wasm cannot call native C libraries at all* |
| 625-634 | §1.11, point 1 | *The internal IR stays clean and backend-agnostic, a claim that is only redeemable by actually building a second backend, which is why the QBE backend is scheduled post-fixpoint (Part 7 item 14) rather than left as "maybe"* |
| 700-701 | Part 2 | *Not for the web, for a long time. Frontend needs a wasm backend*, and *wasm can't call native C libraries* |
| 859 | §3.1 | a macOS note *that survives from the QBE era* |
| 866-875 | §3.2, the QBE bullet | *the scheduled second backend now (Part 7 item 14)*; a fuzz-tested C ABI, non-SSA temporaries; rejected as primary for *no headers*, *macros and inline functions unreachable* and *no DWARF*; *that lesson now lives in the scheduled second backend, `clang -S`, and the hand-written spikes*; two reference implementations *if that day comes* |
| 879-880 | §3.2, LLVM IR as text | *A possible future third backend* |
| 884-888 | §3.2, wasm | *interesting as a future backend*, and *wasm cannot call native C libraries* |
| 893-894 | §3.2 | the C emitters named, *Vala, Chicken Scheme, Cython and early Haskell*; *`zig cc` remains interesting for future cross-compilation* |
| 4265-4270 | Part 7 item 15 | *The QBE backend, scheduled, post-fixpoint. Not "if and when"* ... *Later still: LLVM textual `.ll`, or wasm* |
| 4804-4805 | Part 9 | *Frontend requires a wasm backend* |

§1.11 is in Part 1. Two files of the lane said *Part 3* for the
backend-agnostic sentence until the critic read them; they are corrected in
the commit this sitting stands on. Lines 634 and 867 cite *Part 7 item 14* for
the QBE backend; item 14 is declaration visibility and the QBE backend is item
15 (`sed -n 4208p docs/design.md`, `sed -n 4265p docs/design.md`).

## What earlier sittings and decisions ruled, which this one unmakes or orphans

`git grep -l -i -E 'qbe|second backend' -- docs/panel` and the issues, read
on 2026-12-03:

- **Decision 6**, closed 2026-08-03 (`gh issue view 6 --repo
  heroes-lang/heroes`): *QBE becomes a scheduled second backend
  (post-fixpoint), not "maybe"*. It is the decision the author's answer
  reverses.
- **Panel 019**, `docs/panel/019-the-ir-and-where-sugar-dies.md:199-201`: the
  IR takes slots and no phi, and *the mortgage is recorded: the post-fixpoint
  QBE backend consumes the slot form via QBE's documented non-SSA path, and if
  it ever needs phi insertion, the historian's prediction dies and this
  decision reopens*.
- **Panel 107**, `docs/panel/107-the-number-cannot-be-uniform-the-abort-can.md:300`
  and `:331-332`: a compiler-engineer prediction, *at least one function still
  exceeds 65,536 bytes of frame*, to be scored at *M-qbe-backend close*.
- **M-generated-programs**, `docs/roadmap/milestones/M-generated-programs.md:86-89`:
  *the sixth oracle is dated rather than promised: when M-qbe-backend exists,
  the same generated program through two backends is differential testing in
  the full sense*. The lane wrote a correction beneath it on 2026-12-03.
- **Issue 938**, open, on GitHub's milestone M-qbe-backend: the reading this
  row's sitting was meant to start from. It says two of §3.2's sentences
  about QBE expired with QBE's releases 1.2 and 1.3, and lists what a QBE
  backend could not keep. Its comments re-count the emitter's words on four
  later days **in lines**; this brief counts **occurrences**, so the two
  numbers for one word differ and neither is wrong.
- **Feature 813**, open: *every local is hoisted, so a recursive frame is
  sized by the whole body*. **Two written answers about where it belongs
  disagree**: its re-check of 2026-11-08 (a comment GitHub dates 2026-11-09)
  says *the question it asks, a slot's lifetime, belongs to the sitting of
  the second backend*; the lane's pages
  of 2026-12-03 say it is about the C the compiler emits today whatever the
  backend, and that M-homed-issues gives it its outcome. It stood on
  M-qbe-backend's milestone until about 20:00 on 2026-12-03, when the
  coordinator moved it to M-homed-issues by `edit`, its newest comment
  saying so and that this sitting is asked whether that home is right
  (`gh issue view 813 --repo heroes-lang/heroes --comments`).

## The proposal

The author's answer leaves design.md false in the passages above. The sitting
decides the text. **The first draft proposed one route** (item 15 struck and
left for Part 6, a Part 6 row with its falsifier, §1.11's point 1 restated,
§3.2's QBE bullet corrected, the two citations repaired) **and the critic
found that route one of several and its diff incomplete**. So the proposal is
put as its questions.

## The questions

- **Q-A, what would make the refusal wrong.** CLAUDE.md § 12 holds a refusal
  to a feature's standard, and Part 6 asks every row to name the program or
  the compiler fact that would make it wrong (`docs/design.md:3615-3625`).
  Candidates the tree holds, none of them adopted: a needed program that
  cannot run at all for want of a C compiler on its target (CLAUDE.md § 13's
  compiler-need); a class of defect only two implementations of one program
  find (M-generated-programs' sixth oracle); a route that keeps clang's
  reading of the headers and generates the code some other way, which would
  remove the refusal's reason and not its conclusion; a platform with another
  code generator and no clang.
- **Q-B, the claim.** *The IR stays clean and backend-agnostic* was called
  redeemable only by a second backend. Options, none adopted: withdrawn;
  weakened to a sentence an instrument in this tree holds; kept, and redeemed
  by an instrument that is not a backend (an interpreter of the IR's printed
  form run against the binary, which would also give M-generated-programs its
  sixth oracle back; or the IR's verifier, `compiler/ir/verify.hero`);
  inverted to its opposite, *the IR is the C emitter's IR*; or the whole
  passage of three points, `docs/design.md:625-644`, marked as the history
  of QBE against C (its point 3, `:642-644`, is the header check). **Facts for it, each a command's**: no module under
  `compiler/ir/` has a `use` line naming a module of `compiler/emit/`
  (direct lines, 0); **the chain of `use` lines does reach the emitter**,
  four of its modules, through `ir/dominators` to `checker` to
  `check/crossing` to `emit/synth` and `emit/key_pointer`
  (`python3 -I docs/panel/265-reports/critic-closure.py .`, 428 modules in
  the closure and 4 under `emit/`; 12 of the 36 modules under `compiler/ir/`
  have the line `use checker`, and 6 modules of `compiler/check/` a line
  opening `use emit/`); so a check of the shape that holds the lexical layer
  off the parser would be red on today's tree.
- **Q-C, how wide the refusal is and where it lives.** The author's *never*
  was said of the QBE backend. Options, none adopted: (1) a Part 6 row
  refusing every second code generator from the IR; (2) a Part 6 row naming
  QBE alone, item 15's *later still* clause left in Part 7; (3) a refusal by
  property and not by name, *a code generator whose path leaves out clang's
  reading of the headers*, resting on spec § 13; (4) a second code generator
  refused and a second emission of C from the IR left open in so many words;
  (5) **no Part 6 row**: the refusal recorded in §3.2, which exists *so they
  don't get relitigated* and asks no falsifier, or among Part 2's non-goals,
  Part 6's column being headed *Feature or tool* (`docs/design.md:3626`);
  (6) QBE in Part 6 with `.ll` and wasm sent to §3.2's rejected list, where
  both already stand; (7) the form Part 7's item 12 took at panel 119,
  *left this list and did not go to Part 6 either*, examined and
  deliberately unplaced in the paragraph under Part 6's table with its
  return conditions (`docs/design.md:4129-4131`; the coordinator's addition
  after the critic's reading, found running the spec-warden's brief's own
  grep). Whichever is adopted, the passages it contradicts are
  edited with it: under a wide refusal those are `:700-701`, `:880`, `:886`
  and `:4804` as well.
- **Q-D, the neighbours.** Is each of these a second backend from the IR, and
  what must the text say or avoid so that each stays a question of its own
  row? M-online-compiler, row 87, weighing the compiler's own C compiled to
  wasm (`docs/roadmap/milestones/M-online-compiler.md:40-46`);
  M-standalone-compiler, row 91, a C compiler and a linker inside `heroes`,
  **one of whose candidates is cproc, *needing QBE***
  (`docs/roadmap/milestones/M-standalone-compiler.md:59`), so a refusal that
  names QBE may refuse part of that row; the tcc question of
  `docs/roadmap/milestones/M-latency-ceiling.md:41`, where TinyCC's token
  table names no `__builtin_add_overflow` and no `__builtin_classify_type`
  (`M-standalone-compiler.md:50-52`), both of which the emitter writes, so
  that route may be a second emission from the IR and not the same C through
  another compiler; and `zig cc` (`docs/design.md:894`).
- **Q-E, what the earlier rulings become.** Is panel 019's mortgage
  discharged, or does its decision reopen? Where is panel 107's prediction
  scored now? Does this sitting's decision issue supersede decision 6? Does
  issue 938 close with the sitting, and which of feature 813's two written
  homes is right?

## Counts, today's

- `compiler/emit/` is 191 files and 47,404 lines, and its door
  `compiler/emit.hero` 435 more; `compiler/ir/` is 36 files and 11,569 lines,
  and `compiler/ir.hero`, the IR's own types, 380 more.
- The C-only words the emitter's source writes, occurrences in
  `compiler/emit/`, comments and tests included: `_Static_assert` 133,
  `_Generic` 44, `__builtin_classify_type` 31, `__typeof__` 57,
  `__builtin_types_compatible_p` 39, `#line` 193, `__builtin_[a-z]*_overflow`
  16.
- **The questions the compiler puts to clang about a header live mostly
  outside the emitted C**, in `compiler/cli/`: files naming `ast-dump`, 17 in
  `cli` and 1 in `emit`; `-fsyntax-only`, 39 and 5; `-fdump-record-layouts`,
  4 and 1 (`git grep -l -F -- <flag> -- 'compiler/*.hero'`, by directory).
- 23 lines in 13 files under `compiler/ir/` name clang. The critic's wider
  search, the word `C`, `emitter` and `_Noreturn` with `compiler/ir.hero`
  added, reads 144 lines in 24 of 37 files (its report, § 4).
- Of the 55 directories under `examples/` that hold a `main.hero` or a
  `whole.hero`, 23 hold a `.hero` file with a line opening `extern`. The
  critic split them by the headers they name, 11 binding only the language's
  own `hero_*.h`, 7 a system header with nothing linked and 5 linking an
  outside library (its report, § 9); that split is its reading and is not
  re-run here.
- `seed/heroes.c` is 383,918 lines; the tracked `.c` and `.h` files under
  `runtime/` are 155,137 lines.
- `spec/heroes-spec.md` is 14,517 tokens on the `real` row of `heroes measure
  spec/heroes-spec.md`, pinned 2026-11-30, 526 lines by `wc -l`.

## Rules for every seat

- **Write your report as you go**, to `docs/panel/265-reports/<your seat>.md`
  in this tree, and write nothing else in the tree. The tree is frozen from
  the moment these briefs go out until the synthesis.
- **No file outside the repository's root**, a scratch script included: the
  critic's first pass left six in the session's temporary folder, against the
  author's rule. A script you need goes under
  `.claude/worktrees/p265-<your seat>/` of the main checkout,
  `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/`.
- **Nothing here needs a build but one seat's point 1**, and its brief says
  so. If you find you must build, do it in a copy of your own,
  `.claude/worktrees/p265-<your seat>/` (`git archive HEAD | tar -x -C <that
  folder>`, then `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`
  inside it), never in this tree and never with another seat's compiler.
  **The machine is shared with nine lanes of a batch, so every build and
  every whole-compiler run waits on the lock that session gave this lane**:
  `lockf -k
  /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/rebel-scratch/locks/stage2-b
  <command>` (the second lock, asked of this lane at 19:23; the batch's own
  runs hold `stage2`). A grep, a `gh issue view` and an `--emit-c` of one small program
  need no lock. No duration is measured in this sitting: the load read 49.65
  by `uptime` at 18:51.
- **A program that may not end** is built and its binary run under `timeout`,
  its output bounded by `head -c`.
- **No paid run**: no `claude -p`, no API call, no cloud run. If one is worth
  running, say so with its size.
- **No credential printed**: `gh auth status` if you must know, never
  `gh auth token`.
- **A number is run, and the report says by which command.** A negative
  sentence says what was searched and where.
- **End with**: your verdict on each question you were asked, naming the
  option you would adopt and the one you would refuse; one falsifiable
  prediction and when it can be scored; and every framing fact of these
  briefs you found false.
