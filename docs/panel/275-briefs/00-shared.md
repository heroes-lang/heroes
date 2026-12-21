# Panel 275, shared brief: no copy of a handle outlives the call that ends its life

Written from 08:09 on 2026-12-21 (`date` read `2026-12-21 08:09:38 CET`), in the worktree
`.claude/worktrees/panel-275`, branch `panel-275`, at `be08d4de6` (`git log --oneline -1`), `git status
--short` empty when the writing began. Every number, path and count below carries the command that
produced it, run while this brief was written; a fact read from a record and not run again says so and
names the record. A FULL panel (CLAUDE.md § 4: what the checker refuses, and sentences of the
specification), five seats, one builder and the completeness critic, which reads these briefs first. The
item is feature 3332 (`gh issue view 3332 --repo heroes-lang/heroes`), of M-promised-surface.

**Repaired after the critic's first pass** (`275-reports/critic-briefs.md`, findings F1 to F18), from 08:30
on 2026-12-21 (`date` read `08:30:06`), at the same commit; what changed is `275-reports/briefs-repairs.md`.
A fact marked *the critic's* was measured by the critic in this sitting, between 08:14 and 08:29, with the
command its report names; the coordinator re-ran the ones marked *re-read*.

**The compiler behind every run below** is `heroes 0.7.0`, `sources 7054be7c6f54261f` (its `--version`),
three stages from the seed at `6ba5b3d4f`; `git diff --stat 6ba5b3d4f be08d4de6 -- compiler runtime seed`
printed nothing, so it is the compiler of the tree at `be08d4de6`.

## 1. The proposal, in ten lines

```
1. Today a copy of a handle made BEFORE the call that ends its life stays readable, and spec § 13 says the
   run stops it "unless C has since handed its address out again or a million other lives have ended".
2. Proposed: that window closes at check. Two texts to attack, neither the sitting's choice:
   route E  - ...and so does handing C a copy made before, unless C has since handed its address out again
              or a million other lives have ended.
            + ...; a call that ends a life is a compile error where the function can still read a copy of
              that handle made before it: another name, a field or an element bound from it, or a value a
              call it was handed to gave back.
   route A  + A handle, and a value holding one, is never copied: binding, storing or returning it MOVES
              it, and reading the old name afterwards, on any path, is a compile error; handing it to a
              parameter lends it for the call, and a lent one is not stored, returned or ended.
3. The four cases of § 2's table turn from a run into a refusal at check.
```

Both texts are the coordinator's drafts, unpriced, uncompiled, and **incomplete as diffs**: each changes
line 497 alone, while § 3 (lines 114 and 117) and § 11 (line 393) say the opposite of route A, and § 11 of
route E (§ 4's Q0, the critic's F2 and F7). The spec-warden writes each route's whole diff and prices it;
a seat that finds either text unsound or underivable says so and writes the one that is not.

## 2. What stands today, run

**The sentence.** spec § 13, `grep -n 'million other lives' spec/heroes-spec.md` → line 497: *"reading it
where every path has ended it is a compile error; elsewhere handing it to C again or `==` on it aborts, and
so does handing C a copy made before, unless C has since handed its address out again or a million other
lives have ended."* Written by panel 232's R3 (its file, lines 235 to 238, read).

**The window is three shapes, and they run at exit 0.** Each case below: `heroes check <case>.hero` exit 0,
then `heroes run <case>.hero`, at 08:08 that day.

| case of `tests/golden/run/` | what it prints | exit |
|---|---|---|
| `limit-a-copy-given-back-after-c-reused-its-address-is-not-caught` | `the new cell reads 2`, then `the stale copy was given back, and the new cell's life ended with it` | 0 |
| `limit-a-copy-read-after-c-reused-its-address-is-not-caught` | `read through the stale copy: 2` | 0 |
| `limit-a-copy-read-after-a-million-later-ends-is-not-caught` | `ends after the target: 1048576`, then `the target reads: -1` | 0 |
| `limit-a-stale-copy-faulting-in-c-names-the-copy-the-program-kept` | `before: 42`, `null: false`, then a `panic:` naming a null read through and the copy as one of two causes | 134 |

The third shape is the critic's (F12, its `275-critic/task2/eq.hero` and `eq2.hero`): `kept = a`, the end
of `a`, then `kept == kept` prints `true` at exit 0 while the address is still dead, and `kept == b` prints
`true` once C has handed the address out again. § 13 promises an abort for `==` on the ended name and says
nothing of `==` on a copy; panel 231's item 3 defaulted it to no abort (its file, lines 280 to 285, the
critic's reading).

`git ls-files 'tests/golden/run/limit-*'` names fifteen files, five cases; the fifth,
`limit-a-handle-c-kept-and-hands-a-callback-after-the-release-is-not-caught`, is a handle C keeps, no copy
of the program's, and was not run for this brief. The million is `HERO_DEAD_WINDOW ((size_t)1 << 20)`,
`runtime/parts/alloc.c:1126` (`grep -n HERO_DEAD_WINDOW`).

**Ten run goldens pin the run stopping a copy made before the end, at exit 134** (the critic's F6: `git
grep -l 'nothing has handed that address out since' -- 'tests/golden/**/*expected'`), among them
`handle-a-copy-made-before-the-end-is-the-runtime-s` and six `dead-address-copy-*`. A route that refuses
the copy or the end at check stops most of them compiling (unrun), and they are today's witnesses of the
run-time half, which still guards the aliases C makes: where those witnesses live afterwards is Q8.

**The first case's body**, so the shape is in front of every seat (`sed -n 15,28p` of its `.hero`):

```
extern "limit-a-copy-given-back-after-c-reused-its-address-is-not-caught.h"
    record Cell tag cell
    function cell_open() -> Cell acquires cell_close
    function cell_close(c: Cell consumes)
    function cell_value(c: Cell) -> i64

function main()
    a = cell_open()
    kept = a
    cell_close(c: a)
    b = cell_open()
    print("the new cell reads ", cell_value(c: b))
    cell_close(c: kept)
    print("the stale copy was given back, and the new cell's life ended with it")
```

**What the checker does today.** One flow analysis, `compiler/check/moved.hero` and five modules beside it
(`wc -l`: `moved.hero` 210, `moved_calls.hero` 166, `moved_errors.hero` 130, `moved_mark.hero` 248,
`moved_state.hero` 82, `moved_walk.hero` 345; lines, not code lines). Its header, lines 25 to 29, lists
what it leaves to the run: *"an end on one branch only, an earlier turn of a loop, a copy made before the
call, a helper whose `@` parameter is not marked `consumes`, and an end under `when`"*. Its refusal is
`handle_used_after_end` (`moved_errors.hero:61`). Beside it: `consumed_borrowed_handle`
(`compiler/check/consuming.hero:196`, the file 272 lines), a by-value handle parameter being *borrowed* and
never ended; `acquiring.hero` 348, `releasers.hero` 278, `handle_built.hero` 40.

**A kind whose values are never copied has already landed** (the critic's F1, re-read):
`compiler/check/lock_copies.hero`, 345 lines (`wc -l`), panel 215's R2. A group record holding a lock is
refused as a value, `error[ffi_lock_copied]`. Its header, lines 5 to 13, names what stays allowed, *"an
`@` lend of the cell or of a field, a field read or write through it, and a construction"*, and what
copies: *"a binding from a place, a by-value parameter, a result, an argument handed on by value, an
element, a comparison. A Heroes record or a fixed array holding one by value holds it too"*. Panel 215's
synthesis (`docs/panel/215-*.md`, lines 84 to 105, re-read): *"Census of the 905 files with an `extern`: 0
move at `check` and at `--emit-c`"*, no spec token, and of its ten blind readers *"10 of 10 copying an
initialised lock: every reader's read-only helper takes the counter by value"*.

**What the run does today** is panel 177's P and T (its resolution, items 1 and 2, read): the place an
ending call read its argument from is overwritten with a dead value, and the set remembers dead addresses
until C hands one out again or the window above is passed.

**Who writes handles.** `git grep -l -w acquires -- '*.hero'` → 298 of the 10,615 files `git ls-files
'*.hero'` names: `tests` 202, `docs` 45, `compiler` 30, `rebel` 17, `examples` 4 (first path component,
`awk -F/`). The four of `examples/`: `curl/main.hero`, `ledger/db/sqlite.hero`, `server/net.hero`,
`sqlite/main.hero`. The seventeen of `rebel/` are all under `rebel/library/0.1.0/files/`; `rebel/examples/`
holds 1,462 `.hero` files, none with the word, which take handles through `use <rebel>/...` (the critic's
F14). `-w retains`: `tests` 35, `compiler` 29. `-w borrows`: `compiler` 23, `tests` 20, `rebel` 6,
`examples` 1. A file holding the word is not a file holding a copy of a handle. **How many copy one is
what the sitting owes.** No count of them was found: `grep -n -i 'affine\|route A\b\|copies of a
handle\|copy sites' docs/panel/177-reports/*.md` printed none (the critic's F15), and panel 215's census
counted copies of a lock.

## 3. What was ruled before, and what changed (read, not run)

- **Panel 145** (`docs/panel/145-*.md`, lines 314 to 319, re-read): *"A refcounted box is an ABI break (FFI
  veto); an affine handle is core (engineer veto) and is the one route that would close 031's class, so it
  is owed a price at the prototype step rather than a veto by silence"*.
- **Panel 147**, sat 2026-09-14: linear types were the historian's route there
  (`147-reports/completeness-critic.md:40`).
- **Panel 177**, 2026-09-24 (`docs/panel/177-*.md`): its shared brief lists the routes M, R, P, S, G, A, D
  (`177-briefs/00-shared.md`, lines 62 to 96), A being *"the affine handle: copies refused. Core by §1.7,
  Part 6's row's cost."* Its resolution, item 5 (lines 159 to 162): *"R, S and G are refused, R and S on
  the ffi seat's vetoes. A stays refused on cost; Part 6's row is corrected where it says nobody has: SPARK
  ships a move for every type holding a pointer (historian), so what remains open is the price here."* Its
  historian approved A *"as the complete answer"* (`177-reports/historian.md:32`); its ffi-pragmatist
  objected to A, argued and not compiled: *"A handle placed in a C struct view and then released is two
  uses (SDL3's `SDL_GPUBufferBinding`, then `SDL_ReleaseGPUBuffer`)"* (`177-reports/ffi-pragmatist.md`,
  its routes table, re-read).
- **Panel 215**, 2026-10-14: the lock above. The one ruling that went the other way, a copy refused on
  robustness, by type identity read from the header and with no word.
- **design.md Part 6**, the borrow-checker row (line 3822), stands on cost and names its falsifier; **Part
  8**, wart 20 on a freed handle (from line 4857): *"What no mark catches is the class: the copy
  `b: Holder @ a`, whose refusal is an affine handle"* and *"the affine handle is owed a priced count"*.
- **What changed.** CLAUDE.md § Precedence, amended by the author on 2026-11-22: *"the most robust
  solution now always wins, a new form included and at the cost of the spec's size: Principle 0, the
  spec's budget (design.md §1.6) and the spec-warden's vetoes yield to it, and the ceiling is raised to
  fit."* Every refusal above is dated before it. A's at panel 177 rests on cost; at panel 145 A was
  refused on the compiler-engineer's veto (core by §1.7), and the refcounted box there and R and S at
  panel 177 on the ffi seat's vetoes. The amendment names Principle 0, §1.6 and the spec-warden's vetoes
  as what yields, and not those two seats' vetoes; whether it reaches them is part of Q1.

**A question, not a premise**: whether that amendment carries this refusal is Q1. That it does is the
coordinator's reading in feature 3332, and a seat that reads it otherwise says so.

## 4. The routes and the questions

**The routes.** Enumerated from panel 177's list, feature 3332's question, this morning's reading of
`compiler/check/moved.hero` and the critic's F5. **The list is a measurement too**: say what would have to
be true for a route that is not here, and name it.

At check:

- **A, the handle is moved and never copied** (panel 177's A). A value that reaches a handle has one
  place; a bind, a store or a return moves it; a parameter is a lend. Whether A is panel 215's checker
  widened to handles plus a move rule, and what the measured difference is, is a question for the two who
  build.
- **E-scope, the end is refused while a copy is in scope.** Copies stay legal; the call that ends a life
  is refused where a copy made before it is still bound, whether or not it is read again.
- **E-live, the end is refused while a copy is read later.** The same, refused only where some path after
  the end reads the copy.
- **K, the copy shares the life** (the critic's). The must-walk that exists learns that a name, a field or
  an element bound from a handle place shares that place's life, so a read or an end of the copy after
  the end, on every path, is today's `handle_used_after_end`. It refuses at the copy's later use, not at
  the end, and may need no new diagnostic class. Whether must-alias facts inside one function close the
  shapes of § 2 and how much of the class they leave is the question.

For E-scope, E-live and K alike: decided inside the function and from the signatures of what it calls,
never from a callee's body (the ground `moved.hero`'s header refuses a program-wide summary on). No
prototype of any was found: `grep -rln -i 'while a copy\|copy can still be\|copy is still\|copy still'
docs/panel/` names four sittings, none of them this route (the critic's F15), and panel 177's prototypes
were M, P and T.

At run:

- **C, the copies are counted.** The live set counts the program's own copies of each handle, and an end
  with a copy outstanding aborts before C. Where a copy inside a C struct is counted is the question that
  vetoed S.
- **W, the window removed** (the critic's). The dead set forgets an address only when C hands it out
  again, never after 2^20 ends. It closes the third case of § 2 for the program's copies and for the
  aliases C makes, which no route at check reaches. Its price is the set's memory. It composes with any
  route at check and replaces none.
- **D, the documented limit**, which is today: § 13's sentence and the cases above. The conservative
  route, written beside whichever is adopted so the author can choose it.

Refused before, each with its reason, and standing refused unless a seat brings the fact that reopens
one: **S**, a serial carried by the value, and **R** (panel 177, the ffi seat's vetoes); **G**, a
generation in the set only (panel 177: the stale handle and the live one are the same bits); **B**, the
refcounted or shared box (panel 145, the ffi seat's veto: an ABI break).

**The questions.**

- **Q0, what a handle is here.** Spec § 3, line 110, calls `(thread T)` *"a handle (section 13) with no
  null, which its `wait` ends"*, and § 11, line 393, makes its copies legal in so many words: *"A copy of a
  `(thread T)`, bound, kept in a list or a map, or a `for` loop's variable, is that one thread, and a wait
  through any copy is its one wait: a second, through any copy, aborts"*. The run already stops that class
  (the critic's `275-critic/thr/t.hero`: `check` 0, then `panic: a thread was waited for twice`, exit
  134). Does the route reach the language's own handles, `(thread T)` and `(mailbox T)`, or only a handle
  a group declares? Either answer has a price: a scope clause in the text, or § 11's sentence and its
  programs in the census.
- **Q1.** Does the amendment of 2026-11-22 carry this, and does it reach a veto on a core construct?
  design.md §1.12 says a Heroes program must not corrupt memory; the first two cases above end, or read,
  an object the program still holds, at exit 0.
- **Q2.** Which route, and what each leaves open. Under any route at check C still makes aliases no
  checker sees: a `borrows` hand-back, a handle C passes to a callback, a handle C keeps in its own
  struct. What § 13 can truthfully say after the route lands, and whether W is its run-time half.
- **Q3.** Two names for one counted object. `moved.hero`, lines 38 to 40, speaks of ONE name released
  twice. Two names are a `retains` RESULT, `b = ob_get(o: a)`, then `ob_put(o: b)` and `ob_put(o: a)`:
  `tests/golden/run/handle-reference-joins-the-life-it-finds.hero` and
  `handle-two-references-at-two-consuming-positions.hero`, both pinned at exit 0; `git grep -l -E '\) ->
  [A-Za-z_?]+ retains' -- '*.hero'` names 14 files (the critic's F3). Route E's draft calls *"a value a
  call it was handed to gave back"* a copy, which reads as refusing them. What each route does there.
- **Q4.** The reach: every construct of the language that copies a value reaching a handle. Enumerate it
  from the compiler; `lock_copies.hero`'s header is where an enumeration for a non-copyable kind already
  stands.
- **Q5.** The price, measured: the correct programs refused, by the census below; code lines; the spec's
  real count; latency.
- **Q6.** The diagnostic and where it points: at the end, or at the copy's later use. Its class and code,
  what it carries so the mistake is fixed without opening another file (design.md §4.17), and whether a
  `certain` fix exists or only a `guess`.
- **Q7.** Where it lands: M-promised-surface, or a row of its own; it refuses programs that compile today,
  so it lands while `0.x` stands (CLAUDE.md § 2), and which programs it breaks is told.
- **Q8.** The run-time half after the landing: which programs keep P and T tested once the ten goldens of
  § 2 stop compiling (`tests/golden/control/` runs what the strict build refuses, panel 226), and whether
  the million-window stays for the aliases C makes.

## 5. What the sitting owes back, measured

- **The census.** For every file of `git ls-files '*.hero'`, `heroes check <file> --brief` with the
  trunk's compiler and with the prototype's, side by side (`xargs -P`, as
  `.claude/rules/verification.md` § The batch's step 3 runs it), and every file whose verdict moved, named
  and sorted: a wrong program now refused, a correct program now refused, by root. One census per
  prototyped route. **Its blind set is counted and said** (the critic's F14): a file red on both sides did
  not move whatever it copies, and a module checked alone is red for want of its root
  (`rebel/library/0.1.0/files/poll/hero_poll.hero` reads `unknown_module`,
  `rebel/examples/auth/accounts/accounts.hero` `unknown_entry`), so library and nested modules are read
  through the roots that reach them, `rebel/examples/` beside `examples/`, and the count of files red on
  the trunk's side stands beside every census.
- **The four cases of § 2's table refused at check** by each prototype, with the message it prints, and
  the critic's `==` shape.
- **Code lines** of each prototype, in the unit `layout` counts.
- **The spec's real count** with each route's whole diff, `heroes measure spec/heroes-spec.md --refresh`
  on the real path in the seat's own copy, reverted after (`.claude/rules/spec-shape.md` § How a change to
  the document is made). Today: `heroes measure spec/heroes-spec.md` prints `real 14739 claude-opus-5,
  2026-12-12`, and *"Headroom: 1645 against the 16384 ceiling"*.
- **Latency.** `heroes run tests/harness/latency.hero -- compare <trunk> <prototype>` is the one comparison
  the rule admits (`.claude/rules/verification.md` § The latency ceiling's instrument) and it needs a still
  machine, which this one is not today (§ 6). A seat that runs it says the load it read and calls the
  result a price to plan by; the measurement is owed at the landing.

## 6. Rules for every seat

- **Your copy is yours alone**: `.claude/worktrees/275-<seat>/`, made by the coordinator with `git
  worktree add --detach` at `be08d4de6`, its `build/` removed. Never build, write or run inside the
  repository's root, inside `.claude/worktrees/panel-275` (but your report, below) or inside another
  seat's copy.
- **Your compiler is yours alone**, built in your copy: `clang -I runtime seed/heroes.c runtime/runtime.c
  -o heroes-1`, then `./heroes-1 build compiler/main.hero -o heroes-2`, then `./heroes-2 build
  compiler/main.hero -o heroes-3`. Stage 2 carries the seed's library, so the tree's compiler is stage 3:
  its `--version` must read `sources 7054be7c6f54261f` before you edit anything. Run each stage as its
  own command, in the background, and read its log: beside other work a stage took minutes at panel 274
  this night (its `274-briefs/compiler-engineer.md`, read: `real 214.66` and `real 258.28`), and one
  foreground command holding two passes the 600 s a seat's command is watched for.
- **The machine is shared.** Another session's lanes build on it (`git worktree list` names `dt-cli`,
  `dt-fetch`, `dt-index`, `dt-musl`, `dt-stack`, `dt-tls`, `r-dt`). Read `sysctl -n vm.swapusage` before a
  build or a census and wait while `used` stands above 1,500 M of its 2,048 M (575.94 M at 08:15; the
  critic read load 15.04 at 08:14). Nothing here is timed as a measurement of speed. Touch neither
  `.claude/worktrees/273-clock` nor `.claude/worktrees/dt-containers.lock`, and start no container.
- **A run that may not end is bounded in time and in bytes**: `heroes build` the program and run its binary
  under `timeout`, its output through `head -c` or to `/dev/null`
  (`.claude/rules/verification.md` § A run that may not end).
- **No credential is printed**: `gh auth status` if you must know, never `gh auth token`. **No GitHub
  write.** **No paid run**: no `claude -p`, no API call but the spec-warden's `measure --refresh`, which
  its brief names.
- **Your report** is `.claude/worktrees/panel-275/docs/panel/275-reports/<seat>.md`, written as you go,
  so a stopped seat leaves what it had. Every number in it carries its command; a sentence you did not
  run says *unrun*. A time is written only after `date` is read. English, ASCII punctuation, no em dash.
- **Its last section is your verdict in the panel's shape**: verdict (approve, object or veto, per route),
  section (the design.md section it rests on, reached by grep), cost or delta, a falsifiable prediction
  and the milestone at which it becomes checkable, and the condition that would change the verdict.
- **A wrong sentence in a brief is a finding**: write it in your report's first section, with the command
  that shows it, and go on from the fact.
