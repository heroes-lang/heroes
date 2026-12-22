# Panel 275: a handle moves and is never copied, a name read after its move is refused at check, and the window stays for what C aliases

**Status: provisional, author ratification pending.** A **full panel** on feature 3332 of M-promised-surface:
the compiler-engineer, the ffi-pragmatist, the spec-warden, the historian (advisory), the llm-ergonomist as a
blind reading of 96 paid sessions, the completeness critic twice, a builder of route A's census, and two
builders of the adopted route, Part A and Part W. **Adopted, provisionally: route A as `heroes-a5` builds it**,
the spec-warden's A text amended four ways (§ The resolution). **Beside it for the author**: `heroes-a6`, A
scoped to the handle types some `extern` ends. **Refused as built**: W, the dead set with no window, whose memory
grows without bound where C never reuses an address. **Conservative, recorded**: K. The decision issue: the
decision issue, URL to be written when it is filed.

Drafted for the coordinator, who writes the resolution. Every verdict, number and quotation below is a
report's own, with its file and line under `.claude/worktrees/panel-275/docs/panel/`; `275-briefs/` and
`275-reports/` are that folder's. Nothing here was run but small read-only commands (grep, sed, wc, stat,
shasum, gh issue view) and the prior-art pages re-read. Where two reports disagree both are written.
**The first half**, from § The proposal to § Predictions to score, was drafted by 01:17 on 2026-12-22 with its
cells marked PENDING where a build or a run had not ended; **the second half** (those cells filled, § The
resolution to § Author's verdict, and the scores beneath each prediction) was written from 07:41 on 2026-12-22
(`date` read `07:41:52`) by a subagent of the coordinator, which decided no route: the resolution is the
coordinator's, stated here with its numbers. Its own commands were read-only: `git branch --contains`, `git
merge-base --is-ancestor`, `gh issue view` (read at 07:43:03 and again from 07:54:15 to 07:54:18), `diff`, `grep`, `awk` and `wc` over the files each line
cites. The scoring files of the blind reading stand in `275-reports/score/`, copied there by the coordinator between
08:08:03 and 08:09:34 on 2026-12-22 (two `date` readings) from the scratch folder `.claude/worktrees/rattle-ideas-scratch/score/` where they were
made, cited below as `score/`.

## The proposal, as put to the seats

From `275-briefs/00-shared.md` § 1 (lines 20 to 40), verbatim:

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

> Both texts are the coordinator's drafts, unpriced, uncompiled, and **incomplete as diffs**: each changes
> line 497 alone, while § 3 (lines 114 and 117) and § 11 (line 393) say the opposite of route A, and § 11 of
> route E (§ 4's Q0, the critic's F2 and F7). The spec-warden writes each route's whole diff and prices it;
> a seat that finds either text unsound or underivable says so and writes the one that is not.

**The routes**, in the briefs' own words (`00-shared.md` § 4, lines 167 to 204, and `build-affine.md` lines
27 to 30 for A's two readings). At check: **A**, *"the handle is moved and never copied (panel 177's A). A
value that reaches a handle has one place; a bind, a store or a return moves it; a parameter is a lend"*,
counted under two readings, **A-strict**, *"every copy is refused"*, and **A-move**, *"a copy whose source is
never read again on any path is a move and is accepted, and a by-value argument is a lend and is accepted;
only a copy whose source is read again is refused"*; **E-scope**, *"the end is refused while a copy is in
scope. Copies stay legal; the call that ends a life is refused where a copy made before it is still bound,
whether or not it is read again"*; **E-live**, *"the end is refused while a copy is read later. The same,
refused only where some path after the end reads the copy"*; **K**, *"the copy shares the life (the
critic's)"*, a read or an end of the copy after the end, on every path, being today's
`handle_used_after_end`, *"It refuses at the copy's later use, not at the end"*. At run: **C**, *"the copies
are counted. The live set counts the program's own copies of each handle, and an end with a copy
outstanding aborts before C"*; **W**, *"the window removed (the critic's). The dead set forgets an address
only when C hands it out again, never after 2^20 ends"*, which *"composes with any route at check and
replaces none"*; **D**, *"the documented limit, which is today: § 13's sentence and the cases above. The
conservative route, written beside whichever is adopted so the author can choose it"*. Standing refused
unless a seat reopens one: S and R (panel 177, the ffi seat's vetoes), G (panel 177), B (panel 145, the ffi
seat's veto). For E-scope, E-live and K alike: *"decided inside the function and from the signatures of what
it calls, never from a callee's body"* (line 183).

**The questions** (`00-shared.md` lines 206 to 240), one line each:

- **Q0**: does the route reach the language's own handles, `(thread T)` and `(mailbox T)`, whose copies
  spec § 11 line 393 makes legal, or only a handle a group declares?
- **Q1**: does the author's amendment of 2026-11-22 carry this refusal, and does it reach a veto on a core
  construct?
- **Q2**: which route, what each leaves open (a `borrows` hand-back, a handle C passes to a callback or keeps),
  what § 13 can truthfully say after, and whether W is its run-time half.
- **Q3**: two names for one counted object, a `retains` result (`b = ob_get(o: a)`), in the two goldens
  pinned at exit 0: what each route does there.
- **Q4**: the reach, every construct that copies a value reaching a handle, enumerated from the compiler.
- **Q5**: the price measured: correct programs refused by the census, code lines, the spec's real count,
  latency.
- **Q6**: the diagnostic: where it points (the end or the copy's later use), its class and code, what it
  carries, and whether a `certain` fix exists.
- **Q7**: where it lands, M-promised-surface or a row of its own, told as a `0.x` break.
- **Q8**: the run-time half after the landing: which programs keep P and T tested once the ten goldens stop
  compiling, and whether the million-window stays for the aliases C makes.

## How it sat

A **full panel** (`00-shared.md` line 7: *"what the checker refuses, and sentences of the specification"*),
convened on feature 3332 of M-promised-surface. The lane is `.claude/worktrees/panel-275`, branch
`panel-275`, its base `be08d4de6` (`00-shared.md` lines 3 to 4); the briefs, repaired after the critic's
first pass, were committed in the lane at `e1944ba9f`, `2026-12-21 09:33:43` by `git log --format='%h %ad'`.
Every compiler behind a run is `heroes 0.7.0`, `sources 7054be7c6f54261f`, or a prototype built from it in
the seat's own copy, each copy a `git worktree add --detach` at `be08d4de6` (`00-shared.md` lines 16 to 18
and 268 to 275). Times below are those a report's own `date` line or a file's time (`stat -f '%Sm'`) gives;
none is a measurement of the compiler's speed.

- **The completeness critic, pass 1**, on the briefs: begun 08:14 (`date` 08:14:33), written from 08:27
  (`critic-briefs.md` lines 3 to 4; the file's time 08:29:08), with its own compiler and scratch
  `.claude/worktrees/275-critic/`; findings F1 to F18. **The coordinator repaired the briefs** from 08:30
  (`date` 08:30:06, `briefs-repairs.md` line 5) before any seat started.
- **The compiler-engineer** (`.claude/worktrees/275-compiler-engineer`): stage 1 to 3 from 09:34:35 to
  09:44:51; a trunk census 09:46:20 to 10:05:46; one walk that follows copies with the three refusals as
  modes in one binary, `heroes-p1` (10:02:17), `heroes-p2` (10:42:03, `sources 3676040d40e05a4f`) and
  `heroes-p3` (11:10:05, `sources 68c357c3443f0f2a`, adding a third part of the signature rule); 44 shape
  cases `.seat/cases/s01` to `s44`; a census of `heroes-p2` (10:42:35 to 11:04:57) and of `heroes-p3`
  (11:11:07 to 16:40:06), all 10,615 tracked `.hero` files each (`compiler-engineer.md` lines 9 to 102).
  Five new and seven changed modules, all under `compiler/check/` (lines 634 to 635).
- **A builder for route A's census** (`.claude/worktrees/275-build-affine`), *"no seat and give no verdict"*
  (`275-briefs/build-affine.md` line 3; its report, line 3: *"Builder, no seat, no verdict"*, and line 22:
  *"I give none"*): a detector that REPORTS copies, `compiler/check/handle_copies.hero` and
  `handle_copies_walk.hero` plus one call in `checker.hero`, read under A-strict and A-move;
  prototype 2 (`sources 7ce2dd8f34116d35`) built from 10:38:29; a census of 10,615 files, its prototype
  side 10:41:35 to 11:14:48 (`build-affine.md` lines 29 to 62 and 266 to 273); the ffi-pragmatist's 36
  programs run through it at 16:56:56 to 16:56:59 (line 716).
- **The ffi-pragmatist** (`.claude/worktrees/275-ffi-pragmatist`, its files under `p275/`): ten C files
  against eight libraries' headers, all accepted by `clang -std=c11 -Wall -Wextra -Werror` and run; 36 Heroes
  programs under the tree's compiler; `p275/c/w_price.c`, W's set emulated on SQLite (`ffi-pragmatist.md`
  lines 94 to 100, 185 to 186, 409 to 417). **No route was compiled in its copy** (line 496): what a route
  does to a program is *"`by reading, unrun` everywhere in this file"* (lines 9 to 10).
- **The spec-warden** (`.claude/worktrees/275-spec-warden`): its blind-reading predictions registered at
  09:38:15, before any build or price (`spec-warden.md` line 60); the three whole diffs
  `275-reports/spec-warden-A.diff` (replaced at 10:38, its file's time 10:38:44), `-E.diff` and `-K.diff`
  (09:54:47); every text priced by `heroes measure spec/heroes-spec.md --refresh` between 09:52 and 09:53,
  but the first two A rows and the two W combinations, measured at 10:38 (lines 159 to 163); probes `build/warden/t/` (`d1c`,
  `d1f`, `d1g`, `d1h` and others) run at 09:54 (line 246).
- **The historian**: web reading alone, *"No shell. So no `date` was read and no hour is written anywhere
  in this report"* (`historian.md` lines 8 to 9); every page read on 2026-12-21. The file's time is
  09:56:55 (`stat`); the report says nothing of a stop or a resumption.
- **The llm-ergonomist**, the blind reading: fresh `claude -p` sessions that see a copy of the specification,
  one task and nothing of the repository (`275-briefs/llm-ergonomist.md` lines 3 to 5). Its arms were decided
  at 16:57 by the coordinator, four arms S, A, E (E-live's text) and K, twelve sessions an arm and a task,
  two tasks, 96 sessions, the spec files' and diffs' hashes in `275-briefs/blind/arms.md` lines 13 to 21;
  its preflight ran at 16:50:22 (`arms.md` line 56).
  **Its run**, from `275-briefs/blind/runner/run.log`: **96 paid sessions of `claude-opus-5-5`**, one at a
  time, each capped at 1.00 USD, the first started 16:58:02 on 2026-12-21 (line 16) and the last ended
  01:54:22 on 2026-12-22 (line 462); **every one counts** (`grep -c` of the lines ending `counts`: 96, run by
  this half). **Interrupted twice**, each attempt set aside whole and logged, nothing deleted, and run again
  from its folder as made: `22a1d863`, started 17:50:47 on 2026-12-21, stopped when the coordinator's Claude
  Code process exited (line 171, written 00:58:21), set aside as `.claude/worktrees/275-blind/interrupted/
  22a1d863-at-20261221-1750`; and `61be7797`, started 01:22:01 on 2026-12-22, ended by the full disk (line
  317, *"ENOSPC from about 01:20, 122 MiB free at 01:25:30 by df"*), set aside as `61be7797-at-20261222-0122`
  (`ls` of that folder, between the `date` readings 07:43:03 and 07:48:12, names both). **Spent**: *"spent
  20.967523 USD in all"* (line 464, 01:54:25), which counts each interrupted attempt at its cap of 1.00 USD,
  its cost not being known to its end (lines 171, 317); the 96 sessions' own `cost=` fields sum to **18.967523 USD** (`awk` over the lines ending
  `counts`, run by this half). Within the author's word of 2026-12-21, meant as *yes, a ceiling
  even of 50 dollars* (CLAUDE.md § 11), which `arms.md` records as *"a yes with a ceiling of 50 USD"* (its
  departure 1); `run.sh` stops before a session once 45.00 USD is reached (`arms.md` § What it may cost).
  **The transcripts**: *"97 transcripts read; prompt-alone=NO: 0, git-status=LEAK: 0,
  claude-md-or-memory=YES: 0, prompts=OTHER: 0, names>0: 0, no transcript: 0"* (the log's last line, the
  preflight among the 97); the transcripts themselves are not in the evidence, every blind home being left out
  for the account-side files it holds (`275-reports/evidence.md`). **The context answers** (`score/context.txt`, 96 lines, one a session, the skill's
  step 2 measurement): every one says only the folder's files and the system prompt reached it; `e192a998`'s
  adds that its working directory's path holds `275-blind`, which names the sitting's number and no route.
  **Scored** by command under the wrapper `noexc` (below): task 1 from 06:32:34 (`score/t1-score.md` line
  11), task 2 written at 06:34 (`t2-score.md` line 1), its 48 answers read by a fresh agent under shuffled
  labels with the key held apart (lines 10 to 18), and the spec-warden's registered predictions at 06:38:41
  (`score/warden-scored.md` line 3).
  **The two builds of the adopted route** (`275-briefs/adopted-route.md`), **as they stood at 01:14 on
  2026-12-22** (`date`, then `stat -f '%Sm'`): **Part A** (`.claude/worktrees/275-adopted`,
  `275-reports/adopted-route-A.md`), begun 17:01:41, stages 1 to 3 and the binaries `heroes-a1` to
  `heroes-a3` built, the report ending inside its § 3.2 with a4 named and not yet reported, the file's time
  17:41:54, 153 lines (lines 3 to 4, 34 to 39, 50 to 51, 85, 131, 148 to 153); **Part W**
  (`.claude/worktrees/275-w`, `275-reports/adopted-route-W.md`), begun 17:01:56, stages 1 to 3, the runtime
  edited and stages 4 and 5 built; its first agent *"was stopped by an API limit at about 17:38 on
  2026-12-21; a second agent continues in the same worktree and appends below"*, from 00:59:44 (lines 207
  to 210); the report reaching its § 6, its § 7 named (lines 242, 338) and not written, the file's time
  01:09:41, 338 lines, the same at 01:19. Part A's file says nothing of a stop.
  *Corrected by the second half, the sentence standing as true of the file at 01:14*: Part A's file now
  records one, *"the first having stopped at an API limit at about 17:41"* (`adopted-route-A.md` lines 190 to
  191, written by its second agent from 00:59:30). *And a second correction, of every first-half citation
  into that file*: its section *The judge*, written at 01:56 as lines 13 to 45, moved every later line 33
  down, so a first-half citation of `adopted-route-A.md` line N past 12 reads at N + 33 today (checked on
  five: 23 to 24, 62 to 67, 92, 119 and 134 to 135, the same words each at N + 33). The second half, and
  every passage marked *Filled* or *Corrected*, cites today's lines. `adopted-route-W.md` was only appended
  to: the first half's lines into it read the same words today (checked on nineteen, 140 to 338).
- **Part A, finished** (`adopted-route-A.md`, 580 lines): its second agent from 00:59:30 found `heroes-a4`
  built and ran it (`sources 4a687ce64a3e8a01`, lines 190 to 196); was stopped from 01:24 to 01:31 by the full
  disk (lines 198 to 203); built **`heroes-a5`** from 01:32:48 to 01:34:30, `sources 7524be19164a4a2f`, and ran
  its cases from 01:36 to 01:40 (lines 238 to 241); built **`heroes-a7`**, the text's letter and the judge of
  arm A, from 01:49:16 to 01:52:46, `sources 41f13c6b494c2fa0` (§ The judge, lines 15 to 21); and stopped at
  01:59 with its census of a5 at 5,350 of 10,615 files (lines 275 to 279). A third agent from 06:32:56 finished
  that census at 06:38:29 and ran `heroes-a6`'s whole from 06:38:29 to 06:58:08 (§ 7 and § 11, lines 283 to
  304, 444 to 446), and wrote § 8 to § 12 by 07:00. `heroes-a6` is the critic's G6 route; the report gives no
  `--version` line for it (`grep -n` of `a6` with `sources` prints none), only that its sources differ from
  a5's in `handle_copies.hero` alone (lines 358 to 362).
- **Part W, finished** (`adopted-route-W.md`, 1,143 lines): its second agent, from 00:59:44, wrote from § 4.2's
  continuation to § 11 (the growth at 01:05, the stream driver and the shell from 01:15, the four `full`
  goldens at 01:43:33, `runtime` at 01:47:29, `run limit-` at 01:49:37, `run handle` started 01:52:28 and
  stopped at 02:00:51 with no count; lines 207 to 622); a third agent from 06:33:06 ran `run handle` whole
  (06:33:49 to 07:19:57), the million case's split and its sanitizers (07:21), the closing section with `run dead-` (07:24 to 07:27) and the shell at 10^6
  and 2 x 10^6 rounds (07:27:40 to 07:38:08), and wrote § 15 at 07:39 (lines 624 to 1143).
- **The disk filled twice, on 2026-12-22.** **First at about 01:20**: the run log's *"ENOSPC from about 01:20,
  122 MiB free at 01:25:30 by df"* (line 317), Part A's *"`df -h` read 118Mi available ... at 01:26"* (its
  lines 198 to 199), Part W's *"At about 01:18 the data volume filled"* (its § 7, line 343); from the
  coordinator's rule of 01:31 nothing started under 15,000 MiB available (Part A lines 201 to 203), and the
  log read *"40213 MiB free"* at the restart (line 317). **Then at about 02:00**: Part W's watch read
  *"15,659 MiB at 01:58:34 ... 10,556 at 01:59:44, 7,210 at 02:00:42"* (its § 10.3) and Part A's 15,404 at
  01:58:37 falling to 12,377 at 01:59:15 (its lines 275 to 277), each with its own folders standing still. The
  cause, in the coordinator's message of about 02:00 as Part W quotes it: *"every program that aborts on
  purpose (a panic, exit 134) leaves a dump of about 24 MB in VS Code's crash-dump folder"* (its lines 569 to
  572): VS Code's crash handler, inherited by every child process, writing a dump of each deliberate abort.
  The folder held **104,797 MiB** from 02:02:17 to 02:02:34, `pending/` 19,461 dumps at 02:00:00; the
  author answered yes to removing them and to turning the crash reporter off, and the TOOLCHAIN session,
  by the two sessions' agreement, removed them on its message of 05:56; at 06:31:19 the disk read 134,952
  MiB available (`score/crash-dumps.md`, the coordinator's readings with each `date`, and that session's
  messages quoted as messages, among them its measure that the handler had sent 20,635,794,405 bytes). **From 06:32 every run went under the wrapper `noexc`**
  (`.claude/worktrees/rattle-ideas-scratch/noexc/noexc`), which *"clears the task's inherited Mach exception
  ports and `exec`s, so an abort reaches no crash handler a parent installed"* (Part W lines 628 to 633): the
  scorer's first run at 06:32:34, Part A's third agent from 06:32:56, Part W's from 06:33:06, with
  `Crashpad/pending` at 0 files through `run handle` and after (Part W § 12.1). **Runs before it were not
  repeated under it**: Part A's `.scratch/out/a1` to `a7` and its rewrites of about 01:56, the first A agents'
  case runs among them (its § 12 item 7), and Part W's runs of § 1 to § 10.2; Part W's `run handle` of 01:52,
  stopped with no count, is the one run done again, as § 12.1.
- **The completeness critic, pass 2**, on the reports: written from 17:15 (`date` 17:15:12), quotes checked
  again from 17:20:02 (`critic-reports.md` lines 3 to 4; the file's time 17:21:45), in
  `.claude/worktrees/275-critic2/` with copies of the compiler-engineer's pristine stage 3 and of the two
  prototypes (lines 8 to 17); findings G1 to G12 and three closing questions.

**Two interruptions, as each report records them.**

- *An API limit*: the compiler-engineer *"stopped by an API limit at about 09:57 and resumed at 10:37
  (`date`: `10:37:08`)"* (`compiler-engineer.md` lines 23 to 25); the builder *"Stopped at about 09:57 by an
  API usage limit (the coordinator's message); resumed at 10:37:11 (`date`)"* (`build-affine.md` lines 56
  to 58); the ffi-pragmatist's first sitting *"ran from 09:34 to 09:58 ... and was stopped there by an API
  usage limit; the second began at 10:37, the coordinator's reading"* (`ffi-pragmatist.md` lines 3 to 6);
  the spec-warden *"was stopped by an API limit from about 09:57 to 10:37 (the coordinator's message)"*
  (`spec-warden.md` lines 14 to 16). The historian's report records none.
- *A network error*: the compiler-engineer *"stopped a second time at about 11:14 (a network error, the
  coordinator's word) and resumed at 16:47 (`date`: `16:47:11`)"* (`compiler-engineer.md` lines 86 to 88);
  the builder *"Stopped again just after 11:15 by a network error (the coordinator's message), with the
  census complete on both sides (its log's last line, `date`, `11:14:48`); resumed at 16:47:22"*
  (`build-affine.md` lines 59 to 62). The ffi-pragmatist's last `date` before its last writing is 10:52:46
  (line 6) and the spec-warden's 10:41:47 (line 6), each before the outage; neither report mentions it. Both
  seats that were stopped say nothing was cut half-way (`compiler-engineer.md` lines 24 to 25,
  `build-affine.md` lines 57 to 62); the compiler-engineer's `heroes-p3` census ran on through the outage,
  11:11:07 to 16:40:06, its files *"written in bursts from 11:11 to 16:18 (`ls -lT`): the machine was not
  awake throughout"* (lines 82 to 85).

**Faults and departures the reports state of themselves**: the builder wrote two new modules under
`compiler/check/` while its stage 3 was building and leaves the question to that stage's `--version`
(`build-affine.md` lines 63 to 66); its trunk side for `compiler/` ran 10:39 to 10:40, after its
`checker.hero` edit (the critic, `critic-reports.md` lines 176 to 178; the builder's sanity line *"other
lines moved: 0"*, `build-affine.md` line 276); it ran 72 single-file checks with swap at 2,274.50M, above the
brief's 1,500M, and says so (lines 717 to 720); its by-line lists for `rebel/` are kept in its copy's
`.scratch/`, not in the report, *"a departure from the brief's every report by line"* (lines 522 to 524,
634 to 636). The spec-warden loaded the key by `eval` of the one `export ANTHROPIC_API_KEY=` line of the
trunk's `.env` and printed only its length, 108 (`spec-warden.md` lines 150 to 153). The critic's pass 2
used copies of another seat's binaries rather than a clang build of the seed, swap reading 2,660.88M at 17:05
(`critic-reports.md` lines 10 to 13).

## The verdicts

Each cell is the seat's own verdict section: the compiler-engineer's § 9 (`compiler-engineer.md` lines 860 to
1033), the ffi-pragmatist's § 6 (`ffi-pragmatist.md` lines 473 to 535), the spec-warden's § 8 (`spec-warden.md`
lines 386 to 520), the historian's § 6 (`historian.md` lines 576 to 661, **advisory, no veto**). A number in
parentheses is the line of that seat's report. The ffi-pragmatist's `section` names its ground for all
routes at once (lines 484 to 492: design.md §1.12 lines 671 to 682, §1.11 line 484, §4.19 line 2723 and its
line 3366, Part 6's borrow-checker row line 3822, Part 8 wart 20 line 4857); the historian's likewise (lines
599 to 603: design.md line 3822 and line 4857, *"reached by Read at the lines 00-shared names, not by
grep"*, §1.12 cited from CLAUDE.md and not read in design.md). Its `cost or delta` reads *"Unrun by this
seat: no prototype, no census, no code lines, no spec count"* (607) for every route. Its predictions and the
ffi-pragmatist's are numbered in their reports; the number is given in the cell.

| seat | route | verdict | section | cost or delta it measured | prediction | condition |
|---|---|---|---|---|---|---|
| compiler-engineer | A | **approve**; *"the veto of panel 145 is withdrawn"* (879) | §1.7's three-pass test (lines 433 to 436) and working criterion (line 439); §1.12 with CLAUDE.md § Precedence rank 3, CL-012 (880 to 881) | *"unbuilt by this seat"*; *"Estimated 700 to 1,100 code lines, all under `compiler/check/` plus two tables"*, zero in `ir/`, `emit/`, `runtime/` (882 to 887) | at M-promised-surface no path under `compiler/ir/`, `compiler/emit/` or `runtime/` but blessed emissions of its cases, 700 to 1,100 added code lines, and its census compiles `net/hero_net.hero:685` to `702` and `io/hero_stream.hero:537` to `552` (895 to 898) | object if the builder's prototype needed a line in `ir/`, `emit/` or `runtime/`, or its census refuses `compiler/main.hero` at more than 11 lines, *"or more distinct correct lines of `rebel/` and `examples/` than E-live's 1,550"* (899 to 902) |
| compiler-engineer | E-scope | **object** (906) | §1.7's working criterion; §1.1 (907 to 908) | *"measured, about 975 of the prototype's 1,193 code lines (per-function estimate, section 7)"* (909) | a sound E-scope reads `./heroes check compiler/main.hero` exit 1 until at least 22 lines are rewritten, and its census moves at least 260 of the 271 Rebel files that moved here (920 to 922) | a census under two marks the signature would carry, priced by the spec-warden, *"that refuses no correct line of `compiler/` or `examples/` and fewer than 20 of `rebel/`"* (923 to 925) |
| compiler-engineer | E-live | **object** (929) | §1.7's working criterion; §4.17 (930) | *"about 1,085 of the 1,193 lines (estimate)"*; a landing 1,050 to 1,200 (931 to 932) | with two parts of the rule, the three goldens `dead-address-copy-in-a-growing-array`, `-in-a-record-field`, `-inside-a-fallible-value` still compile and read `!panic`; with three, at least 1,400 distinct lines refused under `rebel/` and `compiler/main.hero` at exit 1 (940 to 944) | the same two marks with a census at zero correct lines in `compiler/` and `examples/`, *"or a ruling that a callee's body may be read"* (945 to 947) |
| compiler-engineer | K | **object** as the answer; *"the floor this seat would approve if A is refused on its census"* (951 to 952) | §1.7's working criterion; §1.12 (953) | about 870 of the 1,193 as built alone, about 750 with the may fields stripped, *"both estimates"*; no new diagnostic class (954 to 956) | K alone moves exactly the 13 files of § 6.6 and none under `rebel/`, `examples/`, `compiler/`; `s12`, `s42` and `wrapped_limit.hero` still compile and run past the stale read (964 to 967) | *"approve, in its must-only form and together with W, on the day A's census is judged too dear"* (968 to 969) |
| compiler-engineer | C | **veto** (973) | §1.7, core by its test in full; §1.12 (974 to 975) | *"unbuilt; estimated 500 to 700 lines across the three passes and the runtime"* (976) | a prototype of C aborts `s11` and `s33`, both correct, or adds a last-use analysis to `ir/own.hero`; and miscounts a handle in a group record's field that C copies (987 to 989) | *"a counting rule, compiled, that is exact for a handle stored in a C struct and copied or dropped by C"* (990 to 991) |
| compiler-engineer | W | **approve**, *"as the run-time half of whichever route lands at check"* (995) | §1.7's working criterion (it removes a special case); §1.12 (996) | *"unbuilt; by reading, about 25 lines of C removed and 10 changed"*, no line of `compiler/` (997 to 999) | the million-ends case ends at a `!panic`, the `runtime` suite reads 0 failed, peak resident size under 64 MiB, at the landing (1007 to 1011) | object if a long-running program of `rebel/examples/` (a server, 10^6 requests) is measured above 10^5 entries and still growing (1012 to 1014) |
| compiler-engineer | D | **object** as a route (1018) | §1.12 (1019) | none (1020) | after any route at check but A lands, at least one of `d1c` and `wrapped_limit.hero` still runs to exit 0, and § 13 still carries a limit sentence (1028 to 1030) | none on this seat's ground; D the answer only if every route at check refuses more correct programs than the sitting will pay, *"and then with W beneath it"* (1031 to 1032) |
| ffi-pragmatist | A | **approve on five conditions** (528); *"with a veto on two clauses of 00-shared's draft, which the spec-warden's diff no longer holds"* (480 to 481) | as above | *"C bytes: none, by reading"*; bent: *"24 doors for OpenSSL's retains, SDL3's one-function frame released through the struct's field, a list that cannot shrink"* (528) | (3) the detector's reports (509 to 517); (5) under A with no lowering change `list_inplace_stale_pool.hero` checks at 0 and prints `ids served: 105` at exit 0; (6) an OpenSSL binding needs one door per counted type (518 to 520) | conditions (1) to (5) (528); *"Veto, on section 1.12, if the text that lands is 00-shared's "a lent one is not stored, returned or ended""*; object if the census shows a fourth idiom with no rewrite (528) |
| ffi-pragmatist | E-scope | **object** (529) | as above | refuses `sdl_binding.hero` for a name never read again; *"blind at 6 of 8 ends"* (529) | (1) the E and K prototypes accept `wrapped_limit.hero`, its binary printing the stale line at exit 0; (2) the call-result clause's refusals (504 to 509) | *"approve only if a helper can say it ends a part of its parameter AND the refusal is by read, which is E-live"* (529) |
| ffi-pragmatist | E-live | **object** (530) | as above | *"no false refusal in this set without the call-result clause; blind at 6 of 8 ends"* (530) | (1), (2) as above | approve if a helper can say it ends a part, so that `wrapped_limit.hero` is refused, and the call-result clause is as the next row asks (530) |
| ffi-pragmatist | E's call-result clause | **veto**, *"as drafted and as narrowed"* (531) | the fact it rests on is the compiler's, `compiler/module/diagnostics.hero:226`; the spec searched, nothing printed (489 to 492) | drafted: refuses `sqlite_borrowed.hero` and both counted goldens; narrowed to *a function of the program*: refuses `sdl_parent.hero` and `sqlite_owner_wrapped.hero` and leaves no rewrite (531) | (2) (505 to 509) | withdrawn when the clause follows a program's function only where its own body returns what it was handed, never an `extern`'s marked result, *"or when the clause goes, and the laundering it closed is left to A"* (531) |
| ffi-pragmatist | K | **approve**, *"as what conservative would be"* (532); *"as the conservative route and not as the answer"* (481 to 482) | as above | *"none found: no C byte, no false refusal in this set; blind at 6 of 8 ends, as E"* (532) | (1) | *"object if it refuses a counted program: a `retains` must keep every sharer of the place alive"* (532) |
| ffi-pragmatist | C | **object** (533) | as above | aborts `sdl_binding.hero`, `list_today.hero` and `examples/ledger/main.hero` at run, or leaves the struct field uncounted (533) | none | approve only with a count C's own writes to a struct cannot falsify; *"none is known to this seat"* (533) |
| ffi-pragmatist | W | **approve**, *"beside any route at check"* (534) | as above | *"96 addresses for 2,097,152 SQLite statement lives, against the ring's 2^20 slots"* (534) | none of W's own | object if a correct program's handle arrives from C without clearing its mark; *"`fill_reused.hero` probed one such arrival and ran at 0"* (534) |
| ffi-pragmatist | D | **object if alone** (535) | as above | `wrapped_limit.hero`, `alias_borrows_reused0.hero` and `list_inplace_stale_pool.hero` run at exit 0 (535) | (4) under every route `alias_borrows_reused0.hero` checks and runs at exit 0 (517 to 518) | *"nothing: section 1.12"* (535) |
| spec-warden | A | **object; no veto** (394) | design.md §1.2, §1.6; CLAUDE.md § 2 and § Precedence (395) | real 14,739 to **14,935 (+196)** threads left out, 14,896 (+157) reaching them, measured; *"a lower bound of a derivable one"* (396 to 397); removal 33 real inside the net (398) | a derivable A lands at 14,989 real or more (+250); the A-strict reading reports a copy in more than half of the 21 files of `examples/` and `rebel/library/0.1.0/files/` that hold `acquires` (406 to 409) | approve if the census refuses no correct program the text cannot tell its writer how to repair, the text gains items 1 to 3 of its § 6, *"and the element is emptied or refused so that § 13's remaining sentence is true"* (410 to 412) |
| spec-warden | E-scope | **object; no veto** (416) | §1.2 (417) | 14,739 to **14,825 (+86)**, measured (418) | E-scope refuses at least 4 more right programs of 12 than E-live on task 1 (426 to 428) | approve only if E-live's question cannot be decided soundly inside one function while E-scope's can (429 to 430) |
| spec-warden | E-live | **approve as a part of the answer, on three conditions; object to it as the whole answer** (434) | §1.2, §1.6, §1.12 (435) | 14,739 to **14,829 (+90)** threads left out; 14,842 reaching them; 14,820 with W, measured (436 to 437) | lands at 14,829 real within 5 (14,820 with W); the E-live mode accepts `reference/w1` and `d1c`; the registered rates for an arm E (445 to 447) | (1) threads left out or § 11 rewritten; (2) the call-result clause kept to the program's functions; (3) § 13 keeps its copy clause; *"Object outright if the census refuses a correct program of `examples/` or `rebel/` on a `for` over handles"* (448 to 451) |
| spec-warden | K | **approve, as the floor and as what conservative would be; object to it as the answer** (455) | §1.2, §1.6; CLAUDE.md § Precedence rank 3 (456) | 14,739 to **14,773 (+34)**; 14,774 reaching threads; 14,764 with W, measured (457) | lands at 14,773 real within 3; its census refuses 0 correct programs; refuses the four `limit-*` cases and `eq2`, accepts `w1` and `d1c` (465 to 466) | *"object outright if it refuses either counted golden of 00-shared's Q3"* (467) |
| spec-warden | C | **object; no veto** (the text gets shorter) (471) | §1.2 (472) | 14,739 to **14,723 (-16)**, measured (473) | of the twelve right S programs of task 1, C would abort at least 5; scored only if C is prototyped (480 to 481) | *"none that leaves it C: counting only copies read later is E-live decided at run"* (482) |
| spec-warden | W | **approve** (486) | §1.6, §1.12 (487) | 14,739 to **14,730 (-9)**, measured; E-live with W 14,820, K with W 14,764 (488 to 489) | lands at 14,730 real within 2, alone (495) | *"object if the engineer's price of the set's memory is unbounded for a program that ends lives without end and C never reuses their addresses"* (496 to 497) |
| spec-warden | D | **object: it cannot stand as written, under any route** (501) | CLAUDE.md § 12; design.md §1.12 (502) | 0; *"+14 real (14,753) to make it true"*, measured, or the compiler's repair at 0 (503) | `build/warden/t/d1c/main.hero` prints `100` at exit 0 under every prototype of this sitting (510 to 511) | withdrawn when the poison reaches the element, or the words of `D-true` land (512 to 513) |
| historian (advisory) | A | **approve** (580) | as above | unrun; precedent's costs: Cyclone 1% to 21% of non-comment lines changed on four ported programs, Swift 5.9 to 6.2, Ada one named incompatibility (607 to 611) | 1: the correct programs A refuses fall in three shapes its precedents paid for (627 to 631) | 1: turns to object on a language that shipped a non-copyable kind for foreign handles, with the check on the old name, and withdrew it for the programs it refused (646 to 649) |
| historian (advisory) | E-scope | **object** (584) | as above | unrun | 2: E-scope's census a strict superset of E-live's, each surplus file repaired by moving the end or deleting the copy (632 to 634) | 2: a shipped checker keeping first-class copies, refusing the release, called a guarantee by its authors with no lifetime in the type (650 to 652) |
| historian (advisory) | E-live | **object as drafted** (586) | as above | unrun | 2, as above | 2, as above |
| historian (advisory) | K | **approve as a step, object as the answer** (589) | as above | unrun | 3: K refuses the first two cases and accepts a variant whose copy passes through a by-value call or a record field (635 to 638) | 3: a must-alias rule its authors call a guarantee and that shipped (653 to 654) |
| historian (advisory) | C | **object** (592) | as above | unrun | none | 4: a count always on in production that reaches a copy inside a C struct (655 to 656) |
| historian (advisory) | W | **approve, as the run-time half beside A** (593) | as above | unrun; MineSweeper 11.1% of memory (611) | none | 5: turns to object on a measured case of an unbounded set of dead addresses, or of handle numbers never reused, exhausting a real program (657 to 659) |
| historian (advisory) | D | **object as the answer on its own, approve as the conservative text on the record** (595) | as above | unrun | none | none stated for D |
| historian (advisory) | Q3, Q0 | no verdict | | | 4: any route at check reading a `retains` result as a copy refuses the two goldens (639 to 642) | 6, Q0: changes on a language that owns a non-copyable kind and keeps its join handle copyable with a join that ends it (660 to 661) |
| build-affine | none | **no verdict, by its brief** (`275-briefs/build-affine.md` line 3; report lines 3 and 21 to 23) | | the census of A-strict and A-move (§ What was measured) | its own readings of the ffi-pragmatist's programs, registered at 16:55 before the run (`build-affine.md` lines 703 to 714) | |
| llm-ergonomist | blind reading | the experiment, no seat verdict | design.md Part 11 | 96 sessions, 18.967523 USD (20.967523 with the two interrupted attempts at their cap). **Task 1** (write; 12 an arm): *fell in* 0 in every arm; accepted at first try and right by the arm's own judge, **S 10, A 3** (`heroes-a7`; 9 refused `lent_shape`, a rule of the trunk, 8 of them right once its certain fix deletes `lent`), **E-live 1, E-scope 0, K 11**; `heroes-a7` refuses with `handle_copied` 10 of S's 12, 11 of E's and 9 of K's (`score/t1-score.md` lines 21 to 37). **Task 2** (read; 12 an arm): refused, rightly, **A 12, E 12, K 9**; S 12 accepted, every one predicting the silent `the new cell reads 2`, `done`, exit 0; every repair valid under its arm's judge, 12 of 12 in each arm; approve and object, **A 12 and 0**, S 4 and 8, E 2 and 10, K 1 and 11 (`score/t2-score.md` lines 47 to 52). Twelve an arm, no test of significance (t1 line 77, t2 lines 63 to 64) | none of its own; the spec-warden's scored in `score/warden-scored.md` (§ Predictions to score) | its veto is on a non-local construct; **no arm carried `heroes-a6`** (`arms.md`'s four arms). Two findings on the texts, not the readers: A's text leads 9 of 12 to `lent` on a handle parameter, refused by the trunk's `lent_shape` with a certain fix, each reader who gives a reason citing § 13's *"a lend reaches only one so declared"* with A's added sentence (t1 lines 41 to 45, 60 to 67); E's text leaves open whether a built-in's result is a copy, and its judge refuses 10 of E's 11 right programs, every one through `slice`, whose readers took the slice before the end to obey E's clause (t1 lines 47 to 53, 68 to 72) |
| completeness critic | none | no verdict; F1 to F18, G1 to G12 (§ The critic's findings, answered) | | | | |

**The vetoes.**

- **The compiler-engineer vetoes C** (`compiler-engineer.md` 973), on design.md §1.7 and §1.12: *"The one
  route here that is core by §1.7 in full"*, and *"Robustness does not carry it past the veto, because it
  does not close the class: a copy in a C struct's field cannot be counted in either direction, so the count
  is wrong exactly at the boundary §1.12 defends; and where it can count it is E-scope at run time, an abort
  of the correct programs E-scope refuses"* (981 to 986). Withdrawn by *"a counting rule, compiled, that is
  exact for a handle stored in a C struct and copied or dropped by C"* (990 to 991). The same seat
  **withdraws its veto of panel 145 on A**: *"the ground it stood on at panel 145 is wrong by the section it
  cited"* (862 to 863), §1.7's own test (lines 699 to 717 of its report).
- **The ffi-pragmatist vetoes route E's call-result clause, as drafted and as narrowed** (`ffi-pragmatist.md`
  480 to 483, 531), on the words 00-shared's draft carries, *"or a value a call it was handed to gave
  back"*, and the narrowing `spec-warden-E.diff` carries, *"or what a function of the program handed it gave
  back"* (the critic locates it at that diff's line 19, `critic-reports.md` lines 74 to 76). Its ground: the
  narrowed clause refuses `sdl_parent.hero` and `sqlite_owner_wrapped.hero`, *"the shape every module's
  getter has, on a direction no header states, and leaves no rewrite"* (531), resting on
  `extern_across_modules`, which the spec was searched for and does not state (489 to 492). Withdrawn
  *"when the clause follows a function of the program only where that function's own body returns what it
  was handed, which its own check can know, and never a result an `extern` marked `acquires`, `retains` or
  `borrows`; or when the clause goes, and the laundering it closed is left to A"* (531).
- **The ffi-pragmatist vetoes, on §1.12, route A's text if it lands as 00-shared's draft wrote it**, *"a
  lent one is not stored, returned or ended"*: *"6 of 8 closes in `examples/` and the struct C reads have
  then no spelling"* (528). It says the spec-warden's A diff of 10:38 meets both clauses, *"so that veto now
  stands on 00-shared's draft alone"* (476 to 477).
- The spec-warden raises none (*"The budget gives this seat no veto on any route"*, `spec-warden.md` 188 to
  189); the historian holds none. The ffi-pragmatist records its panel-177 vetoes on R, S and the refcounted
  box as robustness that rank 3 cannot override, and its panel-177 objection to A, *"a cost, argued and not
  compiled"*, as *"withdrawn as a ground of refusal and stands as a price and a condition"*
  (`ffi-pragmatist.md` 462 to 467).

## What was measured

Nothing below was timed as the compiler's speed: **latency is unrun** in every report (`compiler-engineer.md`
line 663, *"Latency: unrun"*, the load reading 6 to 52 through the sitting; `spec-warden.md` line 530,
*"Latency: nothing was timed"*; `grep -n latency` prints nothing in `build-affine.md` or
`ffi-pragmatist.md`). The measurement is owed at the landing (`00-shared.md` lines 261 to 264).

### The specification's real count, per route (spec-warden)

Command: each text applied in the seat's copy by `build/warden/variants.py`, then `./heroes-3 measure
spec/heroes-spec.md --refresh`, the `SPEC_REAL_TOKENS` row read, the file reverted; the vendored column is the
same run's `cl100k_base`, the unit `DELTA_GATE` (50) counts (`spec-warden.md` lines 159 to 163). Today:
`real 14739 claude-opus-5`, re-read by `--refresh` at 09:52 as `SPEC_REAL_TOKENS 14739`; *"Headroom: 1645"*,
of which *"the FFI floor mortgages 60"*, so *"What a route may spend before the check goes red is 1,585"*
(lines 40 to 43, 146 to 151). The table, as the report gives it (lines 165 to 184):

| text | real | delta | vendored | delta |
|---|---|---|---|---|
| today | 14,739 | | 11,206 | |
| **A**, threads left out by a clause (`spec-warden-A.diff`, replaced at 10:38) | **14,935** | **+196** | 11,369 | +163 |
| A reaching `(thread T)`, § 11 rewritten | 14,896 | +157 | 11,339 | +133 |
| A as written at 09:54, without § 9's line (superseded) | 14,901 | +162 | 11,342 | +136 |
| **E, which is E-live**, threads left out (`spec-warden-E.diff`) | **14,829** | **+90** | 11,281 | +75 |
| E-live reaching `(thread T)` | 14,842 | +103 | 11,293 | +87 |
| E-scope, threads left out | 14,825 | +86 | 11,277 | +71 |
| **K**, threads left out (`spec-warden-K.diff`) | **14,773** | **+34** | 11,234 | +28 |
| K reaching `(thread T)` | 14,774 | +35 | 11,236 | +30 |
| W alone: *"or a million other lives have ended"* leaves | 14,730 | -9 | 11,199 | -7 |
| C alone: the clause becomes *"and so does ending it while the program holds a copy made before"* | 14,723 | -16 | 11,193 | -13 |
| E-live with W | 14,820 | +81 | 11,274 | +68 |
| K with W | 14,764 | +25 | 11,227 | +21 |
| the coordinator's E draft, line 497 alone | 14,762 | +23 | 11,228 | +22 |
| the coordinator's A draft, line 497 alone | 14,822 | +83 | 11,268 | +62 |
| piece: a handle joins § 3's copied addresses | 14,748 | +9 | 11,213 | +7 |
| piece: D's sentence made true of a `[T]` element (`D-true`) | 14,753 | +14 | 11,218 | +12 |
| piece: § 13's copy clause and its window removed | 14,706 | -33 | 11,179 | -27 |

- *"A whole diff costs 2.4 times route A's draft and 3.9 times route E's"*; *"the dearest leaves 1,389 of
  today's 1,585 spendable"* (lines 186 to 188). A (+163 vendored) and E (+75) pass `DELTA_GATE`'s 50; K (+28)
  does not (lines 383 to 384).
- The net's `spec` suite over each arm's text: 38 passed and 4 failed for each, the four (`budget`,
  `spendable`, `real`, `ledger`) holding the pinned count and red on any unpinned draft (lines 194 to 198).
- Unmeasured, by its own words: the combinations with `D-true`, and E-scope or A with W (line 528); A's
  derivable text *"at least +250 real: an estimate"* (lines 347 to 349).
- The diffs' sha256, read again by this draft with `shasum -a 256`: A `033e83bf...9eae9`, E `7fb8da3a...737d`,
  K `e81379b2...e6a1`, as `blind/arms.md` lines 16 to 18 give them.

### The census, per route: files and lines are two units

Every census: one `timeout 600 <compiler> check <file> --brief` per file of `git ls-files '*.hero'`
(10,615 files), the trunk's side the pristine stage 3 (`sources 7054be7c6f54261f`). The compiler-engineer
counts FILES moved from exit 0 to 1 and DISTINCT SOURCE LINES refused (`.seat/analyze.py`, `.seat/sites.py`,
`compiler-engineer.md` lines 372 to 382); the builder counts clean FILES a reading refuses and distinct SITES
by landing file, line and column (`build-affine.md` lines 266 to 281, 307). **A file count and a line count
are not set beside each other below**, which is the critic's G5 (`critic-reports.md` lines 154 to 168).

**The blind set, both censuses**: 5,853 of 10,615 files red on the trunk's side (`compiler-engineer.md`
lines 393 to 394; `build-affine.md` line 292), their first diagnostic `unknown_module` in 2,689 and
`unknown_entry` in 1,114 (`compiler-engineer.md` line 414); library and nested modules read through the
roots that reach them. Which library modules no green root reaches: *unrun* (line 417).

**Files moved 0 to 1 (unit: files)**

| route, prototype | files | by root | source |
|---|---|---|---|
| E-scope, `heroes-p2` (`copy_bound_at_end`) | 288 | `rebel/examples` 151, `rebel/generators` 51, `rebel/library` 69, `tests/golden/run` 17, `docs` 0, `examples` 0, `compiler` 0 | `compiler-engineer.md` 427 to 431 |
| E-live, `heroes-p2` (`copy_read_after_end`) | 287 | 151, 51, 69, 16, 0, 0, 0 | same |
| K, `heroes-p2` (`copy_used_after_end`) | 24 | `rebel/examples` 11, `tests/golden/run` 13 | same |
| E-scope, `heroes-p3` | 288 | the same | 556 to 558 |
| E-live, `heroes-p3` | 287 | the same | 559 |
| K, `heroes-p3`, the question asked at the way out | **13** | the four limit cases and nine goldens pinned at a `!panic`, *"and nothing else"* | 560 to 564 |
| the signature rule's third part, E-scope's side (`copy_bound_at_lend`) | 294 | `rebel/examples` 148, `rebel/library` 69, `rebel/generators` 51, `compiler` 12, `tests/golden/run` 6, `examples` 5, `docs` 3 | 570 to 574 |
| the third part, E-live's side (`copy_read_after_lend`) | 291 | the same but `rebel/examples` 147, `examples` 4, `docs` 2 | 571 to 575 |
| A-strict, detector prototype 2 | **372** | `compiler/` 12, `docs/` 5, `examples/` 6, `rebel/examples/` 169, `rebel/generators/` 51, `rebel/library/` 81, `tests/` 48 | `build-affine.md` 283 to 292 |
| A-move, detector prototype 2 | **280** | `compiler/` 0, `docs/` 0, `examples/` 0, `rebel/examples/` 138, `rebel/generators/` 51, `rebel/library/` 67, `tests/` 24 | same |
| **A as its text states it, `heroes-a5`** (the adopted build), refused by `handle_copied` or `lent_handle_escapes` alone, every other code the trunk's | **280** of the 4,762 the trunk accepts | `compiler/` 0, `docs/` 0, `examples/` 0, `rebel/examples/` 138, `rebel/library/` 67, `rebel/generators/` 51, `tests/` 24 | `adopted-route-A.md` § 11.1, lines 460 to 469 |
| **A scoped to a type some `extern` ends, `heroes-a6`** (G6) | **277** | the same but `tests/` 21 | same |

- **No file of `examples/` moved under any mode of `heroes-p2`** (`compiler-engineer.md` line 436), nor under
  A-move (`build-affine.md` line 317); the third part of `heroes-p3` moves 5 (E-scope's side) and 4 (E-live's)
  (`compiler-engineer.md` 573 to 575).
- **The compiler**: `compiler/main.hero` exits 0 under `heroes-p2` with the same bytes (*"the prototype refuses
  nothing in the compiler, under any mode"*, `compiler-engineer.md` lines 388 to 389), and **exits 1 under
  `heroes-p3`**, twelve of the compiler's roots moved (lines 578 to 584). Under the detector, `compiler/` moves
  12 files under A-strict and 0 under A-move (`build-affine.md` line 285); the critic: *"0 in compiler/"* is
  *"measured, for the detector"* and *"For the text it is an inference"* (`critic-reports.md` lines 173 to
  182), the builder's trunk side for `compiler/` having run after its `checker.hero` edit (lines 176 to 178).
- **The builder's subtractions** (clean files refused under A-move, of 280): a `for` loop's variable read as a
  lend, 279; a `match` payload too, 279; every copy out of a parameter written without `@` accepted, 230;
  `rebel/examples/` counting only its own files' sites, 19 of 138 (`build-affine.md` lines 302 to 305). By
  the builder's § 7, 280 is an upper bound of what the text refuses on the lent axis and 230 a lower one
  (lines 672 to 674), and on its *"LESS"* list (`repeat`, `sort`, `filter`, `find`, `fold`, `map`,
  `default`, generic bodies, the library) the detector can only under-count (lines 679 to 687); so *"A
  refuses at most 280 files" is false as a claim about A* (`critic-reports.md` lines 169 to 172).
- **The correct programs refused**, A-move: of the 47 Rebel apps 34 (all through a library A-move site, 18
  with one in their own files); 51 of 80 generators, every one through `rebel/library/`; in `tests/`, 24 files,
  of which **4 run to their end, correct programs** (`fixedbugs-400-...`, `fixedbugs-419-...`,
  `fixedbugs-a-handle-compares-as-an-address`, `the-platform-layer-hands-a-connection-to-a-thread-as-a-number`)
  (`build-affine.md` lines 318 to 328). E-live, `heroes-p2`: 107 Rebel lines, *"not one of them read as a
  wrong program"*, 102 the signature rule's (lines 447 to 457); correct goldens refused under E-scope and
  E-live: the worker receiving a handle, its two-module form, and `for client in clients` (lines 514 to 518).
- **Part A's census of `heroes-a5` and `heroes-a6`** (`adopted-route-A.md` § 7 and § 11), from a copy of the
  tracked tree at `be08d4de6` so both sides read the same bytes (lines 95 to 100), the trunk's side
  `heroes-3`: a5's exits 4,482 at 0 and 6,133 at 1, a6's 4,485 and 6,130, the trunk's 4,762 and 5,853, no
  timeout; *"Every other code unchanged against `heroes-3`"* on both, and no file moved from red to clean
  (lines 447 to 449, 471 to 473). **Of a5's 280, 237 are refused for lines of `rebel/library/` alone**, and
  every one of `rebel/generators/`' 51 lands in the library (lines 475 to 479). **`tests/`' 24 under a5**: 20
  wrong programs whose goldens expect a `panic` or whose `limit-` bug the run misses, and **4 correct
  programs**, each rewritten and run at exit 0 (lines 493 to 498); **a6 accepts three of the four**, the
  three goldens G6 named, and still refuses the platform-layer one, and *"Not one file of `rebel/` moves
  between a5 and a6"* (lines 481 to 487). One blind file is told A on both sides,
  `tests/golden/check/threads-a-handle-crosses-only-through-a-mailbox.hero` (lines 489 to 491). Whether the
  builder's 280 files are a5's 280 is unrun (§ 12 item 11). **The compiler**: `heroes-a5 check
  compiler/main.hero --brief` exit 0 on a tree holding its own four modules, and a6 and a7 the same on theirs
  (§ 10.1, lines 432 to 440): measured for the text's build, where the critic called it *"an inference"*.

**Distinct lines or sites refused (unit: lines, or sites where said)**

| route, prototype | count | where | source |
|---|---|---|---|
| E-scope, `heroes-p2` | 208 lines | Rebel 183, `tests/golden` 25; by shape `returned` 135, `stored` 45, `bound` 26, `built` 1, `loop` 1 | `compiler-engineer.md` 441 to 445 |
| E-live, `heroes-p2` | 124 lines | Rebel 107 (all library), `tests/golden` 17 | same |
| K, `heroes-p2` | 16 lines | Rebel 1 (`statements.hero:88`), `tests/golden` 15 | same |
| E-live, `heroes-p3` | 123 lines | library 106, `tests/golden/run` 17 | 559 |
| K, `heroes-p3` | **15 lines** | *"all in `tests/golden/run`"* | 560 |
| third part, E-scope's side | 5,473 lines | `rebel/library` 4,238, `rebel/examples` 1,092, `docs` 87, `examples` 27, `compiler` 22, `tests/golden` 7 | 570 |
| third part, E-live's side | 1,550 lines | `rebel/library` 865, `rebel/examples` 604, `docs` 51, `examples` 12, `compiler` 11, `tests/golden` 7 | 571 |
| detector, all roots | 11,032 `handle_copy_strict` and 423 `handle_copy_move` **sites** | `rebel/library/` 8,054 and 189, `rebel/examples/` 2,394 and 190, `tests/` 97 and 40, `docs/` 336 and 4, `examples/` 113 and 0, `compiler/` 31 and 0, `rebel/generators/` 7 and 0 | `build-affine.md` 307 to 310 |
| detector, `handle_copy_move` as distinct **lines** (the critic's count of the builder's file) | 399 lines | `rebel/library` 182, `rebel/examples` 179, `tests` 34, `docs` 4, `examples` 0, `compiler` 0 | `critic-reports.md` 162 to 165 |
| **`heroes-a5`**, distinct lines of the files refused by A alone, by the area of the file the line is in | **302 lines** | `rebel/library/` 142, `rebel/examples/` 130, `tests/` 30, `rebel/generators/` 0, `docs/` 0, `examples/` 0, `compiler/` 0; by code `handle_copied` 203, `lent_handle_escapes` 99; 2 more lines told only in blind files | `adopted-route-A.md` § 11.2, lines 502 to 513 |
| **`heroes-a6`** | **293 lines** | the same but `tests/` 21; `handle_copied` 194, `lent_handle_escapes` 99; the nine lines a6 does not tell all in `tests/` | same |

The critic, in one unit: *"In the engineer's unit A-move refuses 361 lines of `rebel/` and `examples/`
against a bar of 1,481"*, the compiler-engineer's 1,550 less its `docs`, `compiler` and `tests/golden` lines;
*"In files, A-move's 280 against E-live's 287 (two-part) or 291 (third part): equal"* (`critic-reports.md`
lines 156 to 168).

### The named cases, under each prototype

| case | trunk | E-scope / E-live / K (`heroes-p2`, then `heroes-p3`) | A-strict / A-move (detector) |
|---|---|---|---|
| the four `limit-*` copy cases of 00-shared § 2 | check 0; run exit 0, 0, 0 and 134 (`00-shared.md` lines 52 to 57) | refused by all three modes, each at its line (`compiler-engineer.md` lines 26 to 35, 489) | refused under both readings, at the binding that made the copy (`build-affine.md` lines 151 to 163) |
| the critic's `==` shapes, `eq.hero` (`kept == b`) and `eq2.hero` (`kept == kept`) | check 0, `true` at exit 0 each (`critic-briefs.md` lines 261 to 265) | refused by all three: `s01` at 17, 17, 19; `s02` at 17, 17, 18 (`compiler-engineer.md` lines 223 to 224, 520 to 522) | refused under both, at 9:12, the binding; the `==` itself *"is a read, not told"* (`build-affine.md` lines 158 to 159) |
| the ten run goldens pinned at a stop through a copy made before | exit 134 each (`00-shared.md` lines 70 to 74) | `heroes-p2`: seven refused under all three modes, three under none (`dead-address-copy-in-a-growing-array`, `-in-a-record-field`, `-inside-a-fallible-value`), whose end is in a helper lent the record with `@` (lines 507 to 512); `heroes-p3`: all ten under E-scope and E-live, seven under K, *"with or without it"* (lines 588 to 592) | all ten move under both readings, each with a `handle_copy_move` (`build-affine.md` lines 165 to 183) |
| the two counted-object goldens of Q3 (`handle-reference-joins-the-life-it-finds`, `handle-two-references-at-two-consuming-positions`) | exit 0 | exit 0, no line, under all three modes; the one-name `dead-handle-two-releases-through-one-name-with-retains` does not move (`compiler-engineer.md` lines 321 to 324) | 0 under both readings (`build-affine.md` lines 185 to 187) |
| `blind/reference/w1` (wrong) | check 0, `60`, exit 134 (`briefs-repairs.md` line 17) | `heroes-p3` accepts it (`critic-reports.md` lines 104 to 106) | refused under both: 10:14 move loop; 17:21, 19:21 strict argument (`build-affine.md` line 194) |
| `blind/reference/w2` (wrong) | check 0, `60`, exit 134 | `heroes-p3` refuses at 21 (E-live) and 21, 23, 24 (E-scope) (`critic-reports.md` lines 104 to 106) | refused under both: 10:14 loop; 19:17, 19:24, 19:32 element move; 20:21, 22:21 strict (`build-affine.md` line 195) |
| `blind/reference/r1` (right) | check 0, `60`, `52`, exit 0 | `heroes-p3` accepts it (`critic-reports.md` lines 104 to 106) | **refused under both**: 10:14 move loop, 17:21 strict argument, 19:21 move receiver (`build-affine.md` line 193); with the loop rewritten over an index, only 17:21 strict and 19:21 move remain (`critic-reports.md` lines 89 to 91) |

Of the three reference programs the builder writes: *"So the detector does not separate right from wrong on
these three under either reading"* (`build-affine.md` lines 202 to 203); under the warden's text, *"by
reading (unrun)"*, `w1` accepted, `w2` refused at 19, `r1` refused at 19 or accepted depending on whether a
`slice` receiver is a copy (lines 689 to 693). `blind/task2/main.hero` was run under no prototype in any
report (`grep -n task2` prints no line in the compiler-engineer's, the builder's or the ffi-pragmatist's);
the spec-warden ran its copy `d4/task2.hero` on the trunk: check 0, `the new cell reads 2`, `done`, exit 0
(`spec-warden.md` line 251).

### The hole every copy-following mode shares: an end inside a helper lent a record with `@`

- **Found** at 10:57 by the compiler-engineer (`compiler-engineer.md` lines 48 to 58): `.seat/cases/s42`,
  `kept = p.l`, then `shut(@p)` ending `p.l` and binding another, then `cell_value(c: kept)`: the trunk
  accepts `shut` unmarked, `heroes-p2` says nothing under any code, and the binary prints `3`, the value of
  the cell `shut` opened, read through the stale copy. Its witnesses in the tree: the three goldens above,
  and the ffi-pragmatist's `wrapped_limit.hero` (`check` 0, `run` 0, the stale line printed,
  `ffi-pragmatist.md` lines 224 to 227).
- **Why**: *"a function that ends a PART of an `@` parameter, or ends it and binds another, carries no mark,
  so its caller cannot know a life ended"* (`compiler-engineer.md` lines 128 to 130); the ffi-pragmatist:
  such a helper *"cannot write `consumes` (`error[consumes_not_ended]`)"* (`ffi-pragmatist.md` lines 48 to
  53), and **6 of the 8** call sites of a consuming `extern` in `examples/` end a handle reached through an
  `@` parameter (lines 203 to 218). The critic: five of the six are a field and one a whole `@` parameter
  ended under `when 0`, and *"6 of 8" measures exposure, not wrong programs* (`critic-reports.md` lines 259
  to 263).
- **The price of closing it for E**, built as `heroes-p3`'s third part (a place lent with `@` to an unmarked
  function of the program taken for an end): 294 and 291 files, 5,473 and 1,550 distinct lines, and
  *"It refuses the compiler"*, `compiler/main.hero` at exit 1, 22 lines under E-scope's side and 11 under
  E-live's (`compiler-engineer.md` lines 570 to 584); *"It refuses `examples/`"*, five files (lines 585 to
  587). *"The third way is a mark the signature carries ... it was not built or priced here (unrun)"* (lines
  602 to 604). **K cannot close it**: *"a lend is no must-end"* (line 592).
- **Under A**: the detector refuses the three goldens (`build-affine.md` lines 172 to 174) and
  `wrapped_limit.hero` at 21, a `handle_copy_move` binding (line 747); the ffi-pragmatist: *"A refuses the
  copy, so it reaches it"* (`ffi-pragmatist.md` line 500).

### Code lines, by route (unit: `layout`'s `code_lines`)

- **E-scope, E-live, K together, built** (`heroes-p3`'s tree): `compiler/check/`'s walk and lattice from
  **1,430 to 2,623, +1,193**; `moved_copies.hero` 581 and `moved_walk.hero` 372 against a ceiling of 300
  (`compiler-engineer.md` lines 613 to 634). *"+0.64% of the compiler, +5.5% of the checker, and +83% of the
  one analysis it extends"* (lines 652 to 654). Per mode, *"none was built alone, so each figure is an
  estimate"*: E-scope about 975, E-live about 1,085, K about 870, K about 750 with the may fields dropped
  (lines 638 to 651). A landing, predicted: 1,050 to 1,200 for E-live with the three-part rule, 850 to 950 for
  K alone (lines 660 to 661).
- **A's detector, built**: `handle_copies.hero` 179 and `handle_copies_walk.hero` 506, **685**, plus 5 lines
  in `checker.hero`; the walk *"past §11's 300"*; the harness's own `layout` unrun (`build-affine.md` lines
  50 to 55). **A full route A, unbuilt**: the compiler-engineer's estimate *"about 700 to 1,100 code lines,
  all in `compiler/check/` and two tables"* (`compiler-engineer.md` lines 741 to 746).
- **A as its text states it, built** (`adopted-route-A.md` § 10, lines 393 to 428): `compiler/checker.hero` +5
  lines and four new modules, `handle_copies.hero`, `handle_copies_lends.hero`, `handle_copies_state.hero`
  and `handle_copies_walk.hero`; *"Nothing under `compiler/ir/`, `compiler/emit/`, `runtime/`, `spec/` or
  `seed/`"*, nothing removed. Added, a5: **1,507** raw lines, **1,261** in `layout`'s unit, **1,059** code
  lines without comments; a6 1,548, 1,295 and 1,083; a7 1,518, 1,270 and 1,066. The `layout` suite on a5's
  tree: *"layout: 7 passed, 1 failed"*, `handle_copies.hero` at 430 and `handle_copies_walk.hero` at 520,
  *"past §11's 300"*, neither with a `DECIDED` row: *"A landing owes a split of both along a seam that names a
  concern, or a `DECIDED` row with its reason"*. No unit test in the four modules (*"`grep -c '^test "'`, 0
  each"*), and a stale comment in `checker.hero` calling the rule *"a detector, provisional codes"*.
- **C, unbuilt**: *"500 to 700 lines across the three passes and `alloc.c`"*, estimate
  (`compiler-engineer.md` lines 796 to 797).
- **W, unbuilt**: *"By reading, unbuilt: about 25 lines of C removed and 10 changed, no line of
  `compiler/`"* (`compiler-engineer.md` lines 815 to 816).
- **Paths**: the compiler-engineer's prototype touched no file outside `compiler/check/` (lines 634 to 636);
  the builder: *"No lowering change ... Nothing under `compiler/emit/` or `compiler/ir/`"* (`build-affine.md`
  lines 260 to 261).

### What stays at exit 0 under every route

| program | whose | what ran | result |
|---|---|---|---|
| `d1c` (an element of a `[T]` ended on one branch, C reuses the address, the element handed to C) | spec-warden, `build/warden/t/d1c/main.hero` | the spec-warden on its trunk stage 3 at 09:54 (`spec-warden.md` lines 246, 255); the compiler-engineer on `heroes-3`, `heroes-p2`, `heroes-p3` at 16:48 (`compiler-engineer.md` lines 89 to 94); the critic on the trunk and both prototypes (`critic-reports.md` lines 37, 40 to 43) | check 0 under every binary; `100` at exit 0 |
| `d1h` (`counters[0] == nullptr` after the element's end, nothing reused) | spec-warden | the spec-warden (`spec-warden.md` line 258); the critic, trunk and both prototypes (`critic-reports.md` lines 38, 40 to 43) | check 0; `false` at exit 0 |
| `list_inplace_stale_pool.hero` (no copy: `sock_close(s: socks[1])`, a new socket, the list lent to a helper, an allocator that hands the address out again) | ffi-pragmatist, `p275/h/` | the ffi-pragmatist on its trunk (`ffi-pragmatist.md` lines 176, 365 to 376); the builder's detector (`build-affine.md` line 735); the critic, trunk and both prototypes (`critic-reports.md` lines 36, 40 to 43) | check 0; `ids served: 105` at exit 0; the detector tells one `handle_copy_strict` receiver at 26, *"which A-strict refuses and A-move does not"*; `heroes-p3` nothing |
| `alias_borrows_reused0.hero` (`kept = cell_same(c: a)`, a `borrows` result, the end of `a`, a new cell, `cell_value(c: kept)`) | ffi-pragmatist | the ffi-pragmatist (`ffi-pragmatist.md` lines 159, 294 to 297); the builder's detector, *"unchanged ... nothing"* (`build-affine.md` line 748); the critic, trunk and both prototypes (`critic-reports.md` lines 34, 40 to 43) | check 0; run 0, *"read through the alias C made: 2"* |

Also at exit 0 on the trunk and named by the spec-warden: `d1f` (the same as `d1c` on a `@=` list) and `d1`
(`w1` with one `counter_open` between, prints `60`, `152`) (`spec-warden.md` lines 256 to 257). The critic:
*"No route at check reaches the end those programs make"* (`critic-reports.md` line 43). `d1c` and `d1h` are
defect 3356's two programs (`adopted-route.md` lines 20 to 22). **Under the adopted build**, `heroes-a5`,
each of the four still checks 0 and runs at exit 0: `d1c` printing `100` and `d1h` `false`
(`275-adopted/.scratch/out/a5/`, read here), `list_inplace_stale_pool` *"`ids served: 105, open: 4`, the
ended element read as the new socket"* and `alias_borrows_reused0` *"`read through the alias C made: 2`"*
(`adopted-route-A.md` § 9, lines 374 to 375). These are what A leaves to the run, beside laundering through
an `@` argument (`x06`, lines 53 to 55) and threads and mailboxes.

### Threads and mailboxes (Q0)

- **The run already stops a second wait**: the critic's `275-critic/thr/t.hero`, `check` 0, then `panic: a
  thread was waited for twice`, exit 134 (`00-shared.md` lines 211 to 213; `critic-briefs.md` lines 57 to 59).
  The compiler-engineer, by reading the runtime: a thread's value is `(generation << HERO_THREAD_SLOT_BITS) |
  slot`, and `hero_thread_slot_of` (`runtime/parts/mail.c:823` to `833`) answers -1 for a stale
  generation, *"so a stale copy of a thread can never be taken for a later thread"* (`compiler-engineer.md`
  lines 768 to 776); the critic read it: *"true"* (`critic-reports.md` line 230).
- **The census price of reaching `(thread T)`**, the `_wait` codes of `heroes-p2`: E-scope **48 lines in 28
  files moved and 4 more red on both**, among them thirteen `tests/golden/run` cases, nine pinned with no
  panic, including `threads-a-copy-of-a-thread-is-that-one-thread`; E-live 6 lines; K one, the golden pinned
  at the abort (`compiler-engineer.md` lines 527 to 536; the files table, 28, 4, 1, lines 432 to 434).
  `s25`, a list of threads waited in a `for`, is refused by E-scope (line 246).
- **The detector, threads and mailboxes counted apart**: 158 files told any, 73 a `*_copy_move`; 35 clean
  files told a thread or mailbox copy and no handle copy; sites, mailboxes 311 strict and 139 move, threads
  290 strict and 18 move; in `tests/`, 18 files told a `*_copy_move`, 14 of them running to their end
  (`build-affine.md` lines 292 to 295, 310, 332 to 334).
- **The text**: reaching `(thread T)` costs A -39 (§ 11's sentence shortens), E-live +13, K +1 real; the
  spec-warden leaves threads out of all three files (`spec-warden.md` lines 226 to 242). The ffi-pragmatist:
  a `(thread T)` or `(mailbox T)` in an `extern` signature, a callback's parameter or a group's record is a
  compile error today, and 12 files of `examples/` keep `hero_thread_spawn`'s `i64` in a list
  (`ffi-pragmatist.md` lines 456 to 461).

### W's memory, as the seats priced it

- **Today**, by the comment above `alloc.c:1126`: *"at most 16 MiB held (the ring, 2^20 addresses of 8 bytes,
  and the index, 2^21 slots of 4)"*, 20 MiB at the last doubling (`compiler-engineer.md` lines 818 to 820).
- **Under W, by reading**: *"16 bytes for every ended life whose address C has not handed out again, with no
  upper bound: the same 16 MiB at 2^20 such lives, 1.6 GB at 10^8"*; bounded by the library's own peak of
  live objects where its allocator reuses, growing for the life of the process where it never does; *"it is
  unmeasured on a real program: unrun"* (`compiler-engineer.md` lines 820 to 826).
- **Emulated on a real library**: `p275/c/w_price.c` on SQLite, an address entering at `sqlite3_finalize`
  and leaving when `sqlite3_prepare_v2` hands it out again: *"after 2,097,152 statement lives, 64 open at a
  time, the set held 95 addresses and peaked at 96"* (1,536 bytes at 16 bytes an entry), flat from the
  2,048th life; with 1,024 open, a peak of 248; *"One library, one periodic workload: a price to plan by, and
  W's worst case, a library that never reuses an address, is unbounded and unrun"* (`ffi-pragmatist.md`
  lines 411 to 417).
- **Precedent**: *"No measured memory cost of an unbounded set of dead addresses was found"*; MineSweeper
  reports 11.1% of memory on average for a quarantine of freed memory (`historian.md` lines 442 to 451).
- **What W also moves**, which *"no report and no brief lists"* in the critic's words: the second note of `consumed_borrowed_handle`,
  `compiler/check/consuming.hero:213`, *"unless C has handed the same address out again or 1,048,576 more
  lives have ended since"*, four `tests/golden/full/fixedbugs-2242-*` goldens, design.md lines 4906 and
  4915, and `alloc.c`'s comment at 1098 to 1113 (`critic-reports.md` lines 141 to 148).
- **Part W's build, as far as its report stands** (`275-reports/adopted-route-W.md`, the file's time
  01:09:41 on 2026-12-22, read at 01:16): the edit is `runtime/parts/alloc.c` alone, *"40 lines
  added, 77 removed"*, of them *"19 code lines added and 41 removed"*, *"No line of `compiler/`"* (§ 3,
  lines 100 to 102); under W the set costs *"16 to 32 bytes per address held"*, with *"No upper bound"* (§ 2, lines 75 to 78), where the
  compiler-engineer's price above reads 16 bytes an entry. The million case under W: exit **134** at the
  panic, *"`maximum resident set size` **78,036,992** bytes"* against 44,318,720 unedited, and *"The
  compiler-engineer predicted under 64 MiB (67,108,864 bytes): **the prediction does not hold on this
  run**"*, what of it is the set and what the abort's own reporting being its § 4.3 (§ 4.1, lines 140 to
  150; § 1, line 29). What real bindings hand out: its § 4.2 and *"4.2, continued"*, quoted under G4
  below. **The growth** (its § 6, lines 284 to 338; every run exit 0, `heroes-5` for W and the
  window's runtime copied before the edit): through `malloc`, where addresses come back, W *"holds at
  most 3 entries in 16 slots (128 bytes) at every size, and the peak stays at 2,490,368 bytes from 10^5
  to 10^7 lives"*, the window's growing to 19,169,280; through a bump allocator, where they never do,
  *"one entry per ended life, 10^7 entries at 10^7 lives"*, the table's bytes *"16.78 to 26.84 per
  entry"*, and *"53.3 bytes per entry"* of peak at 10^7, the peak **535,085,056** bytes against the
  window's 35,815,424; *"the judgement is not this report's"*, and its correction (lines 335 to 338)
  quotes the compiler-engineer's condition from `compiler-engineer.md` lines 1012 and 1013. **The
  ffi-pragmatist's probe** (its § 5, lines 246 to 282): of six shapes *"four build and every one clears
  its mark at exit 0 under both runtimes, and two have no spelling the checker accepts. **No arrival was
  found that leaves its mark**"*, *"a statement about these six, the list being mine"*; `d1c` and `d1h`
  under W, *"W moves neither; defect 3356 is not repaired here."*
- **Part W, finished** (the whole report, its § 15 written at 07:39 on 2026-12-22; every number below is a
  section's own):
  - **A program of Rebel's, driven past the window** (§ 13, lines 1083 to 1135): `rebel/examples/shell`,
    unchanged, running a script of `n` rounds of `read line < one.txt`, one stream life a round, built once
    with the window and once with W and a counter, every run exit 0. At 10^6 rounds both sets hold every
    address ended, the window 37,912,576 bytes of peak resident size and W 39,518,208, its set 1,000,000
    entries. **At 2 x 10^6 rounds**: the window **37,994,496** bytes, having moved 81,920 since 10^6, *"its
    ring and index capped"*; **W 73,121,792**, its set **2,000,000 entries** in 4,194,304 slots, *"every end
    held, none cleared"*, 35,127,296 bytes above the window; above its run of 0 rounds W grew *"33.95 a
    entry"* at 10^6 and *"33.78 a entry"* at 2 x 10^6, the table itself 16.78 bytes an entry. That the freed
    tables stay resident is *"an inference from these numbers"*, not a reading of the allocator. Part W's
    own words on the compiler-engineer's condition: *"The shell is a program of `rebel/examples/`,
    unchanged, and not a server"*, *"The judgement is not this report's"*.
  - **The stream driver** (§ 7.2, lines 367 to 386): `fs.read_bytes` of one file `n` times; at 10^5 rounds
    100,000 entries, *"held at exit equals marks at every size"*, 33.6 bytes per entry of resident size.
    **SQLite's statements** (§ 7.3): the driver was written and never built, *"unrun"*.
  - **The million case's memory, split** (§ 12.2, lines 670 to 724): under W the case that aborts and a
    program with the same 1,048,576 ends and no read reach the same peak, **78,102,528** bytes, in three of
    four runs, the window 43,270,144 each; *"The abort costs nothing measurable; the whole rise is the
    set"*, 34,832,384 bytes above the window, and the compiler-engineer's 64 MiB *"is passed by 10,993,664
    bytes with no abort at all"*, *passed* meaning exceeded: the prediction fails. *"there is no 4.3; this is that measurement"*. The case lands on a
    doubling: 1,048,577 entries in 4,194,304 slots, *"32.0 bytes per entry"*.
  - **The sanitizers** (§ 12.3): *"no sanitizer report"* on any of four binaries; under `--sanitize` W
    refuses the copy at exit 134 and the window lets it through to C's `-1` at exit 0.
  - **The suites** (§ 10, § 12.1, § 14.4): `runtime` **20 passed, 2 failed**, `runtime/alloc` (*"the walk
    found 16 allocation calls inside runtime/parts/alloc.c and had 17"*, the floor at
    `tests/harness/suite_runtime.hero:235` to `:236`) and `runtime/threads` (three statics W removed, named in
    `SHARED_BY_DECISION` at `:364` to `:366`), each *"W's text owed in the harness, not a defect of the
    runtime"*; `run limit-` 6 passed, 1 failed, the million case now exit 134; `run handle` 306 passed, 0
    failed (06:33:49 to 07:19:57, under `noexc`); `run dead-` 26 passed, 0 failed, *"the `dead-` sibling
    passes under W"*.
  - **The note and its goldens** (§ 9, lines 479 to 516): `consumed_borrowed_handle`'s second note,
    *"unless C has handed the same address out again or 1,048,576 more lives have ended since"*, edited at
    17:28 on 2026-12-21 to drop the million (*"there is no 6.3"*: § 9 is the section the earlier pointer
    named); `full fixedbugs-2242` **0 passed, 4 failed**, *"in every case the only lines that differ are the
    note's"*, five lines, not blessed.
  - **The diff and what W must also change** (§ 14.1 and § 14.2): `runtime/parts/alloc.c` alone, *"40
    insertions(+), 77 deletions(-)"*; and twelve entries beside `runtime/`, read with `git grep`, changed
    in Part W's tree but the first: the note, `seed/heroes.c:2788`, the four `full` goldens, the million
    case's `.expected`, header and `.h`, the `dead-` sibling's header, `suite_runtime.hero`'s floor and
    rows, `spec/heroes-spec.md:497`, the two thesis contexts, `docs/design.md:4905` to `:4908` and `:4915`,
    the site's two pages of the C boundary, `runtime/heroes_runtime.h:944` (read, left), and the frozen
    corpus, *"not to be changed"*.
  - **Unrun** (§ 14.3): Linux and Windows; every duration; `emission`, `run` whole, the compiler's own tests,
    the net's own tests, the full net; the seed; a real server (*"no network, the coordinator's bound"*);
    SQLite's statements; a handle C hands out on one thread and the program reads on another.

## Disagreements, stated plainly

1. **Is D's sentence true?** The compiler-engineer: *"But D's sentence stays true and owed whatever lands. For
   the aliases C makes. For the same place read after an end on one branch, the spec-warden's `d1c`, which no
   route that follows copies sees"* (`compiler-engineer.md` lines 1023 to 1025); the same seat at 16:48, of
   `d1c`: *"the spec-warden's sentence stands: a copy made before is not the whole window"* (lines 93 to 95).
   The spec-warden: *"No."* (`spec-warden.md` line 246) and *"it cannot stand as written, under any route"*
   (line 501): *"elsewhere handing it to C again ... aborts"* is false of an element of a `[T]` (`d1c`, `d1f`,
   `d1`), *"or `==` on it aborts"* false of an element *"with no condition at all"* (`d1h`) (lines 265 to
   269). **Settled by a run** for the spec-warden's reading: `d1h`, check 0, `false`, exit 0, no address
   reused, run again by the critic on the trunk (`critic-reports.md` lines 38, 246 to 249). What § 13 says
   instead is open: the warden's `D-true` (+14 real, measured) or the compiler's repair (defect 3356, open).
2. **May A's diff delete § 13's run-time clause?** The spec-warden: under A *"it has no subject left and is
   the route's one named removal (33 real tokens, measured below)"* (`spec-warden.md` lines 49 to 52), and
   its diff deletes it (`spec-warden-A.diff`, the last hunk). The ffi-pragmatist: what remains, *"elsewhere
   handing it to C again or `==` on it aborts"*, *"is false of an alias C made (`alias_borrows_reused0.hero`,
   `check` 0, run 0) and of an ended element"*, so *"Unless C has since handed its address out again" stays
   owed under A* (`ffi-pragmatist.md` lines 75 to 80), its condition (5) (line 528). The spec-warden's own
   § 6 item 6 says the sentence *"is false today of an element ... and stays false under an A that changes no
   lowering"* (`spec-warden.md` lines 343 to 345). **Settled by a run** that the remaining sentence is false
   of C's alias and of the element: the critic's runs of `alias_borrows_reused0`, `d1c`, `d1h` (check 0,
   exit 0), and *"Who is right. The ffi-pragmatist"* (`critic-reports.md` lines 30 to 51). **Open**: the
   adopted text; the critic asks it keep *"unless C has since handed its address out again"* and drop only
   the million with W built (lines 53 to 57). Arm A of the blind reading reads the deleting text
   (`critic-reports.md` line 57).
3. **E-live, as the spec-warden would land it, against three objections and one veto.** The spec-warden:
   *"approve as a part of the answer, on three conditions; object to it as the whole answer"* (line 434), and
   *"What this seat would land"*: *"E-live's text with W's removal, and the element's repair in the
   compiler: 14,820 real, measured as one text"*, A being most robust *"if its six items are written and its
   census is clean"* (lines 515 to 520). Against it: the compiler-engineer **objects** (line 929: from
   today's signatures *"unsound without the third part"*, with it *"refuses 1,550 lines, the compiler's
   among them"*, lines 934 to 939); the ffi-pragmatist **objects** (line 530) and the historian **objects
   as drafted** (line 586). The **veto** is the ffi-pragmatist's on the call-result clause, *"as drafted and
   as narrowed"* (line 531). The spec-warden holds that its narrowing, *"a function of the program"*,
   *"meets the ffi seat's veto"* (`spec-warden.md` lines 326, 441 to 442); the ffi-pragmatist holds it does
   not, *"for a binding kept in a module, which is every package"*, an `extern` being reached across a module
   only through a function of the program (`ffi-pragmatist.md` lines 81 to 92). **Unrun**: no prototype of
   the warden's E text exists; the ffi-pragmatist's prediction (2) that it refuses `sdl_parent.hero` and
   `sqlite_owner_wrapped.hero` is by reading (lines 507 to 509), and `heroes-p3`'s E-live code carries the
   signature rule's parts 2 and 3, which the E text does not state (`critic-reports.md` lines 101 to 106).
   That the rule the veto rests on, `extern_across_modules`, is stated nowhere in the spec is a question the
   critic leaves open (G7.4, lines 221 to 225).
4. **Does A close `d1c`?** The compiler-engineer, by reading: *"Under route A it is the same question as the
   move ... if an ending call is read as taking its argument; so A closes `d1c` exactly where it also
   refuses `if c` then `close(a)`, later `if !c` then `use(a)`"* (`compiler-engineer.md` lines 366 to 368),
   and its route-D prediction excepts A (line 1028). The spec-warden: *"`d1c` corrupts with no copy, so a
   route that refuses copies, by whatever rule, leaves it at exit 0"* (lines 296 to 297), *"an A that changes
   no lowering leaves it"* (line 404); the ffi-pragmatist predicts `list_inplace_stale_pool.hero` prints
   `ids served: 105` at exit 0 under A landed with no lowering change (prediction (5), lines 518 to 520).
   **Run so far** on the detector only, which reads no end as a move: silent on `d1c` and `d1h`
   (`critic-reports.md` lines 40 to 43). **Open**: a text-true build of A. So far, at `check` alone, Part
   A's `heroes-a2` reads *"`d1c` and `d1h` 0"* (`adopted-route-A.md` § 3.1, line 92) and `heroes-a3`
   keeps *"the counted goldens, the fifth limit case, `d1c`, `d1h` at 0"* (§ 3.2, lines 134 to 135); no run
   of either program under a Part A binary is reported. *Filled 2026-12-22, Part A finished*: **settled by a
   run for the spec-warden's reading, on the build that is adopted**. Under `heroes-a5`, `d1c` and `d1h`
   *"check 0 and run 0"* (`adopted-route-A.md` § 12 item 12, lines 557 to 558), the run printing `100` and
   `false` (`275-adopted/.scratch/out/a5/d1c.run`, `d1h.run`, read here; run at 01:36 to 01:40 without the
   wrapper, § 12 item 7); a6 and a7 check both 0. Part A's judge section says why: a7 leaves them *"since its
   tree, `be08d4de6`, does not carry that defect's repair (`db643008d`, in another lane), not because the
   text leaves them open"* (lines 35 to 38). So A as built closes neither; the compiler-engineer's *"A closes
   `d1c` exactly where ..."* is not met by a build that reads no ending call as a move. Defect 3356, whose
   first program `d1c` is, has a repair on another lane, in the compiler and with no route (the G7.3 cell
   below; unrun here), and defect 3361 holds what that repair leaves (§ The resolution).
5. **Is A *"the only one that reaches a wrapper's close"*?** The spec-warden says so (line 400). **Settled
   by a run**: `heroes-p3` reaches `wrapped_limit.hero` too, by a third signature rule no text states,
   `copy_bound_at_lend` and `copy_read_after_lend` at 22, *"at the price of 1,550 lines and the compiler"*
   (`critic-reports.md` lines 250 to 253; `compiler-engineer.md` lines 95 to 98). And A reaches it only
   where a copy exists: the detector refuses the three helper goldens and `wrapped_limit.hero`, and is as
   blind as every route where no copy exists (`critic-reports.md` lines 254 to 263).
6. **What A's census counts against what A's text says.** The detector was built on 00-shared's draft, *"a
   lent one is not stored, returned or ended"*, before the text was replaced at 10:38 (`build-affine.md`
   lines 24 to 27); it refuses MORE than the text (a value built as an argument, what a function binds from
   a lent value, a variant) and LESS (`repeat`, `sort`, `filter`, `find`, `fold`, `map`, `default`, generic
   bodies, the library) (lines 653 to 687). The ffi-pragmatist: *"the census and the text count two rules"*
   (`ffi-pragmatist.md` lines 72 to 74). **Settled by a run** for one program: the detector refuses
   `blind/reference/r1` at its `for c in cs`, which the text lends (`critic-reports.md` lines 84 to 94).
   **Open**: Part A's build. So far (`adopted-route-A.md` § 3.2): the two places the detector refused more
   than the text are closed, *"a value built as an argument (`x01`: a1 refused, a3 accepts) and a copy out
   of what was lent (`x02`, the `for` over a lent list of `r1`, `w1` and `w2` at `10:14`: a3 accepts
   each)"* (lines 126 to 128); under `heroes-a3`, *"`r1`: one refusal left, `19:21`,
   `counters.slice(...)`"* and *"`w1`: **0**"* (lines 136 to 137); a4 reads a value a built-in builds as an
   argument as lent, the reading `r1` turns on (lines 148 to 153), its result not yet reported. *Filled
   2026-12-22, Part A finished*: under a7, arm A's judge, `r1` checks 0 and runs `60`, `52`, exit 0; `w1`
   checks 0 and panics at run, exit 134; `w2` is refused at 19:17, 19:24 and 19:32 (`adopted-route-A.md`
   lines 40 to 44), `r1`'s 19:21 accepted by *"section 0 item 7's reading"* (line 42), a reading of the text
   and not a sentence of it: *"`r1` turns on this one reading"* (§ 0 item 7, lines 62 to 63). Item 3 reaches `filter`,
   `find`, `fold`'s start, `default`, `sort` and generic bodies of the program, while `map`, `any` and `all`
   lend (§ 3.3, lines 243 to 257); the library's own bodies are *"walked and never told"*, its generic
   functions judged at the call by name, *"a premise about the world, unguarded by a test"* (lines 261 to
   264). **The census in the text's own rule**, a5: 280 files and 302 distinct lines, none in `compiler/`,
   `docs/` or `examples/` (§ 11, lines 518 to 520); whether the detector's 280 files are a5's 280 is unrun
   (line 521). So the count the critic said measured another rule now has one taken on the text's build.
   The same holds of arm E: the compiler-engineer's E-scope mode refuses
   `s11`, *"`for c in cells` closing each"*, which the spec-warden's E-scope text carves out (*"the list a
   `for` loops over aside"*) (`critic-reports.md` lines 95 to 100).
7. **The conservative route** (the critic's G10, `critic-reports.md` lines 265 to 277). The compiler-engineer:
   **K with W**, *"approve, in its must-only form and together with W, on the day A's census is judged too
   dear"* (`compiler-engineer.md` lines 968 to 969), D *"object as a route"* (1018). The spec-warden:
   *"Conservative would be K with W, 14,764"* (`spec-warden.md` line 520), D *"cannot stand as written"*.
   The ffi-pragmatist: **K**, *"as what conservative would be"* (line 532), with W approved *"beside any route
   at check"* (534), D *"object if alone"*. The historian: **D**, *"approve as the conservative text on the
   record"*, K *"approve as a step"* (`historian.md` lines 589, 595). `00-shared.md` § 4 named D (lines 198 to
   199). Arm K of the blind reading is K **without** W (`critic-reports.md` lines 115 to 117).
8. **Q0, and the historian's precedent pointing the other way** (the critic's G8, lines 229 to 236). The
   compiler-engineer: *"The route should not reach them, and the reason is in the runtime"*, a stale thread
   value never names a later thread (`compiler-engineer.md` lines 768 to 776); the spec-warden leaves threads
   out of all three diffs (`spec-warden.md` lines 236 to 242); the ffi-pragmatist: *"Section 13 may claim the
   refusal only for a handle a group declares"* (`ffi-pragmatist.md` lines 460 to 461); the builder counted
   them apart. The historian gives no answer, and its evidence leans the other way: *"the four that own a
   non-copyable kind made the join handle one"*, Heroes being *"C++'s run-time answer, on a handle C++ does not
   let a program copy"* (`historian.md` lines 491 to 494), its condition 6 (lines 660 to 661). **Nothing was
   run against the historian's reading** (`critic-reports.md` line 235); the critic read `mail.c:823` to `833`
   as the compiler-engineer cites it, *"true"*.
9. **Q1: the same effect, two mechanisms** (G8, `critic-reports.md` lines 237 to 242). The compiler-engineer:
   the veto on cost is reached because the amendment removes CL-012's clause *"the rule does not suspend
   Principle 0"* (`compiler-engineer.md` lines 674 to 695); the spec-warden: *"For the class, yes"*
   (`spec-warden.md` line 287); the ffi-pragmatist: its R, S and refcounted-box vetoes *"were themselves
   robustness"* and stand, its objection to A was a cost and is withdrawn (`ffi-pragmatist.md` lines 462 to
   467). The historian: no answer (no shell; *"`grep -n -i 'Q1\|amendment'` prints nothing"*, the critic).
10. **W's memory** (the critic's G4, lines 126 to 152). The spec-warden's approval carries *"object if the
    engineer's price of the set's memory is unbounded for a program that ends lives without end and C never
    reuses their addresses"* (`spec-warden.md` lines 496 to 497); the compiler-engineer's price is exactly
    that, *"with no upper bound"*, *"it grows for the life of the process"* (`compiler-engineer.md` lines 820
    to 826), so *"By reading, the condition is met"* (the critic, line 133). The compiler-engineer's own
    condition names a measured `rebel/examples/` server at 10^6 requests (line 1012), which no one ran; the
    ffi-pragmatist's SQLite emulation peaked at 96 addresses and calls the never-reusing case *"unbounded
    and unrun"* (`ffi-pragmatist.md` lines 413 to 417); its own W condition's probe, `fill_reused.hero`, ran
    at 0 (line 534). `adopted-route.md`'s *"every seat that judged it approves"* was corrected at 17:23
    (lines 127 to 131). Part W's § 4.2, by `grep` and reading with no run, finds every handle the platform
    layer hands out an id that never repeats, so that one *"stays in the dead set for the life of the
    process"*, and *"A server written with Rebel that accepts a connection per request therefore adds at
    least one entry per request, for ever, under W"* (`adopted-route-W.md` lines 177 to 182, 203 to 205).
    Its second agent, from 00:59 on 2026-12-22, reads Rebel's `transfers` lines so that *"one accepted
    connection read as a stream ends two values ... and one served over TLS three"*, and says *"**That is
    read from the bindings, not run**: a server driven over loopback was left unrun"* (lines 239 to 242).
    Measured, on a program and not a server (§ 6, lines 316 to 333): where addresses never come back, *"one
    entry per ended life, 10^7 entries at 10^7 lives"*, a peak of 535,085,056 bytes, *"53.3 bytes per
    entry"*; where they come back through `malloc`, at most 3 entries. Its correction (lines 335 to 338)
    quotes the compiler-engineer's condition, a `rebel/examples/` server at 10^6 requests, and says
    *"Section 7 says how near to that program this report came"*. **Open**: which reading the
    spec-warden's condition has, and Part W's § 7, the measurement line 205 calls *"4.4's"*. *Filled
    2026-12-22, Part W finished*: **settled by a run, on a program of `rebel/examples/` that is not a
    server**. Rebel's stream driver, *"one stream life a round"*: *"Every stream life ended left one entry,
    and no entry was cleared"*, 100,000 entries at 10^5 rounds, 33.6 bytes an entry (§ 7.2, lines 367 to
    386). `rebel/examples/shell`, unchanged, under the wrapper: at 10^6 rounds the window 37,912,576 bytes of
    peak resident size and W 39,518,208 with 1,000,000 entries; at 2 x 10^6 the window 37,994,496 and W
    **73,121,792** with **2,000,000** entries in 4,194,304 slots, *"every end held, none cleared"*, 33.95
    and 33.78 bytes an entry (§ 13, lines 1106 to 1122). Under either reading of the spec-warden's
    condition, a program that ends lives without end and whose addresses never come back grows W's set
    one entry an end; the shell measures it. The compiler-engineer's condition names a server at 10^6
    requests; the shell is *"a program of `rebel/examples/`, unchanged, and not a server"*, and *"The
    judgement is not this report's"* (lines 1127 to 1130). The historian's condition 5 asks a case
    *"exhausting a real program"* (`historian.md` lines 640 to 661): **no run reached exhaustion**; the
    largest held 2,000,000 entries at exit 0. The coordinator's reading of the three is § The resolution's.
11. **"6 of 8" and "held in a field".** The spec-warden cites the ffi-pragmatist's count as *"end a handle
    held in a field of an `@` parameter"* (`spec-warden.md` lines 297 to 299); the ffi-pragmatist's own
    table has five fields and one whole `@` parameter under `when 0` (`ffi-pragmatist.md` lines 205 to 212);
    the critic: *"the spec-warden's "held in a field" is true of five"*, and *"6 of 8" measures exposure, not
    wrong programs*, `examples/` moving 0 files under A-move and under every mode of `heroes-p2`
    (`critic-reports.md` lines 259 to 263).

## The critic's findings, answered

**First pass, on the briefs** (`critic-briefs.md`, F1 to F18), and the repair as `briefs-repairs.md`
records it (its table, lines 8 to 27):

| finding | in one line | the repair, as `briefs-repairs.md` records it |
|---|---|---|
| F1 | panel 215's `ffi_lock_copied`, a kind never copied already landed, named in no brief | 00-shared § 2 gains *A kind whose values are never copied has already landed*, § 3 gains panel 215, § 4's route A and Q4 point at it; `compiler-engineer.md` and `build-affine.md` start from `lock_copies.hero`; `ffi-pragmatist.md` gains item 7; `spec-warden.md` gains the ten readers as ground for its predictions (line 10) |
| F2 | the route texts reach `(thread T)`, which § 3 calls a handle and § 11 lets be copied | 00-shared § 4 gains Q0; `build-affine.md` counts threads and mailboxes apart; `spec-warden.md` item 3; `compiler-engineer.md`'s Q0 bullet; `historian.md` item 5 (line 11) |
| F3 | Q3's case held one name; two names for one counted object are a `retains` result | 00-shared's Q3 rewritten on the two `retains`-result goldens; `compiler-engineer.md` item 3 and `ffi-pragmatist.md` item 2 name them (line 12) |
| F4 | *"every refusal rests on cost"* was false, and the compiler-engineer's brief leaned | 00-shared § 3's last bullet rewritten with who vetoed what; Q1 asks whether the amendment reaches a veto on a core construct; `compiler-engineer.md`'s opening no longer says its veto ground is gone (line 13) |
| F5 | routes nobody listed (B, K, W) and E being two routes | 00-shared § 4: E split into E-scope and E-live, K and W added, B named among the refused with R; every seat's verdict line lists the seven routes; `compiler-engineer.md` builds one walk with three refusal points (line 14) |
| F6 | a fourth case moves, and ten goldens pin the run-time stop | 00-shared § 1 item 3 says four; § 2 gains the ten goldens; § 4 gains Q8 (line 15) |
| F7 | an arm changed one line and contradicted § 3 and § 11 | `spec-warden.md` item 2 asks each route's whole diff as a file; `llm-ergonomist.md` builds its arms from those files; 00-shared § 1 says the drafts are incomplete as diffs (line 16) |
| F8 | task 1 had no trap | `blind/task1/task.md` rewritten; `blind/reference/` holds two programs that fall in and one that does not, each run (line 17) |
| F9 | task 2's score could not tell E from A | `llm-ergonomist.md` scores item 1 with the rule cited, item 2 and item 3 apart (line 18) |
| F10 | the detector implements less than A's text | `build-affine.md` item 6; `llm-ergonomist.md` says an A arm's score names the reading that judged it (line 19) |
| F11 | six an arm see only a gap of five | twelve an arm and a task; the arms decided once the seats have reported, two routes at most; 48 or 72 sessions; the ceiling asked becomes 20 USD (line 20). **Not taken as the critic put it**: its smallest design of two arms; *"a third arm is kept possible within the ceiling asked"* (lines 29 to 31) |
| F12 | a third shape, `==` on a copy made before | 00-shared § 2: *three shapes*; `spec-warden.md` item 5 (line 21) |
| F13 | the ffi seat's own predecessor's objection to A, and panel 177's eight programs | 00-shared § 3 quotes panel 177's ffi objection to A; `ffi-pragmatist.md` item 3 compiles it and reruns the eight programs (line 22) |
| F14 | the census's blind set, and `rebel/examples/` unnamed | 00-shared § 5; `build-affine.md` item 4; `compiler-engineer.md` item 5; `rebel/examples/` named (line 23) |
| F15 | the negative sentences and what each rests on | 00-shared § 2 and § 4 name the grep each *none found* rests on; § 3 gains panel 177's historian approving A (line 24) |
| F16 | `blind/runner/` absent | `llm-ergonomist.md` says it is owed before the preflight and not there yet (line 25) |
| F17 | checked and true, for the record; minor: `moved.hero`'s list spans lines 25 to 29 | *"`moved.hero`'s list is lines 25 to 29"* (line 26) |
| F18 | four questions the sitting should ask (scope, the run-time half, why not widen panel 215's rule, where the refusal points) | Q0, Q8, the question under route A, and Q6's *where it points* (line 27) |

Beside the table, `briefs-repairs.md` records that the four `.hero` files of `blind/` were formatted with
`heroes fmt --in-place` after the critic read them, and checked and run again (lines 33 to 36).

**Second pass, on the reports** (`critic-reports.md`, G1 to G12 and three closing questions). The `answer`
column is filled only where a file already shows the answer; the defects' titles are read with `gh issue
view <n> --repo heroes-lang/heroes --json title,state`, the `date` read just after them `17:30:00`; read
again with their comments on 2026-12-22, the `date` after them `01:05:01`, and the cells marked
*2026-12-22* added then, with what the two builds' partial reports hold: Part A's as read at 01:04,
Part W's as read again at 01:16 (its file's time 01:09:41); the four defects read again at 01:17
(`date` `01:17:44`), their states and comment counts unchanged since 01:05. **The cells marked *Answered
2026-12-22*** were written by the second half: the five defects read again with their comments from
07:54:15 to 07:54:18 (`gh issue view`), each repair's commit asked of every branch at 07:42:52 to 07:43:03
(`git branch --contains`, `git merge-base --is-ancestor`), and the resolution's own sections cited.

| finding | in one line | answer |
|---|---|---|
| G1 (21 to 57) | under A's diff § 13 keeps a sentence that is false of C's aliases and of an ended element; the ffi-pragmatist is right by a run | **Answered 2026-12-22, by amendment (ii)**: the A diff's deletion is not adopted; the adopted § 13 keeps *"unless C has since handed its address out again"* and its limit sentence (§ The resolution). The adopted build leaves the clause describing the run: `alias_borrows_reused0`, C's own alias and no copy of the program's, checks 0 under a5 and runs at exit 0 printing `read through the alias C made: 2`, and `list_inplace_stale_pool` checks 0 and prints `ids served: 105, open: 4` at exit 0 (`adopted-route-A.md` § 9, lines 374 to 375). The element: defect 3356's repair, `db643008d`, empties an element of a `[T]`, its twelve cases including `list_inplace_stale_pool`, and stands on lanes `dt-fetch`, `dt-floor`, `dt-handle` and `r-dt`, not on `origin/main` (read 07:42:52 to 07:43:03); *"A `T?` element, a `T?` binding, a `T?` field and a map's value still read 100 at exit 0. Filed as defect 3361"*, OPEN with no comment (read 07:54). So the kept clause is true of C's aliases and of what 3361 holds, and of a `[T]` element until 3356's repair lands. The critic asked *"or a million other lives have ended"* dropped *"only with W built"* (lines 55 to 56); W is refused and the window stays |
| G2 (59 to 80) | of the ffi-pragmatist's five conditions, A's diff meets (1) and (2a), leaves (2b), (3), (4) unaddressed, (2c) unmet by the letter, and contradicts (5) | **Answered 2026-12-22**, by programs under the adopted build (`adopted-route-A.md` § 9, lines 367 to 375): (1) met, `x29_end_through_at`; (2a) met, `x02`, `sdl_mesh`, and `x03` refused `lent_handle_escapes`; (2b) met by a5, `x17` and `sdl_mesh_array` checking 0 and running at exit 0; (2c) met by a5, `x14` and `x18` checking 0 and running at 0, and **unmet by the letter**, a7 refusing them at 18:42 and 16:53. **Amendment (i)** writes (2b) and (2c) into the text, so the text says what a5 does. (3) unmet for two holders: `counted_status` refused twice, its rewrite needing a C door in the program's own header (`counted_door`, check 0, run at exit 0), while one holder needs no copy (`x20c`, check 0, run at exit 0). (4) unmet: the build adds no form, and a map's rewrite writes the place whole again by hand (§ 8). **Amendment (iv)** writes (3) and (4) as owed at the landing; (5) is **amendment (ii)**. So the ffi-pragmatist's approval of A is recorded as met on (1), (2a), (2b), (2c) and (5) by the adopted text and build, and **open on (3) and (4) until the landing**; this synthesis does not write *"the ffi-pragmatist approves A"* of the diff of 10:38. *The cell as the first half left it*: The correction of 17:23 restates it and tells Part A to build *"the two that are the checker's, (2b) and (2c), and reports each condition by a program"* (`adopted-route.md` lines 135 to 137). *2026-12-22*: Part A so far, *"**Condition (2c) is unmet by the letter**: a value built as the argument of a parameter marked `lent` moves what it holds (`x14`, `x18`). Built both ways, a4 the letter, a5 the condition (section 3.4)"* (`adopted-route-A.md` lines 23 to 24), its section 3.4 not yet written; and (2b), *"an argument, an `@` argument included (condition (2b): `x17`, `sdl_mesh_array`, accepted)"* (line 119) |
| G3 (82 to 124) | the blind reading's judges are not the arms' texts (A's detector refuses `r1`'s lent loop; no E-scope text; p3's E-live code implements parts 2 and 3; arm E carries the vetoed clause; `run.log` names arms beside folders) | **Answered 2026-12-22**: arm A was judged by `heroes-a7`, named with its key `41f13c6b494c2fa0` and what it implements (`adopted-route-A.md` § The judge, lines 15 to 44); it accepts `r1`'s lent loop, check 0, run `60`, `52`. The codes that count are written in the scorer, `score/score1.py` lines 108 to 120: E-live `copy_read_after_end`, E-scope `copy_bound_at_end`, K `copy_used_after_end`, arm A's text any nonzero check of a7, A-move and A-strict the detector's. The E-scope row is p3's E-scope mode over the programs arm E's readers wrote, never E-scope's text (`score/t1-score.md` lines 27 to 33). Task 2 was scored blind: the 48 answers copied under shuffled labels and read by a fresh agent, the key held outside its folder (`score/t2-score.md` lines 8 to 18); task 1 by command (`t1-score.md` lines 9 to 17), its choice points read *"the coordinator knowing the key"* (lines 57 to 58). Arm E carried the vetoed clause: its results describe a text no synthesis adopts as read, and E is not adopted. *The cell as the first half left it*: The correction adds to Part A *"a heading naming the binary that judges the blind reading's arm A"* (`adopted-route.md` lines 139 to 141). *2026-12-22*: Part A builds `spec-warden-A.diff`, *"the same bytes as `275-briefs/blind/runner/arms/A.diff`"* (`adopted-route-A.md` lines 5 to 7); its report names no judging binary yet |
| G4 (126 to 152) | W: the spec-warden's condition is met by the compiler-engineer's analysis on paper; Part W tests neither seat's condition as written; the compiler's note, four goldens, design.md and `alloc.c`'s comment state the window | **Answered 2026-12-22**: **W is refused as built** (§ Not adopted). The spec-warden's condition is met by a run under either reading: `rebel/examples/shell`, unchanged, held 2,000,000 entries at 2 x 10^6 rounds, 73,121,792 bytes of peak against the window's 37,994,496, none cleared (`adopted-route-W.md` § 13, lines 1106 to 1122; § Disagreements item 10). `fill_reused` was run with five shapes beside it: *"No arrival was found that leaves its mark"*, *"a statement about these six"* (§ 5, lines 246 to 270). What W must also change, twelve entries with the note, the four `full` goldens, the million case, design.md's wart 20 and the site's two pages among them, is § 14.2 (lines 969 to 1026); with W refused the window stays true and none of them is owed, the one edit Part W's tree made (the note) not landing. *The cell as the first half left it*: The correction: *"Part W now reports the memory as its first question, on a real program where one can be driven, and what W must also change in the compiler's note, its goldens and the runtime's comment"* (`adopted-route.md` lines 127 to 131). *2026-12-22*, Part W as read at 01:16 (`adopted-route-W.md`, the file's time 01:09:41): **what bindings hand out**, § 4.2 by `grep` and reading, no run: *"58 lines in 21 files, every one `acquires`"* (line 164); SQLite's, curl's and `malloc`'s addresses come back; every platform-layer handle is an id that never repeats and *"under W it stays in the dead set for the life of the process"* (lines 177 to 182); a Rebel server *"adds at least one entry per request, for ever, under W"*, *"(the measurement of how many is 4.4's)"* (lines 203 to 205); one connection read as a stream *"ends two values"*, over TLS three, *"read from the bindings, not run"* (lines 239 to 242). **The ffi-pragmatist's condition**, § 5, run under both runtimes: *"**No arrival was found that leaves its mark**"*, of six shapes, *"a statement about these six"* (lines 268 to 270). **The memory**, § 6, on a program, not a server: through `malloc` at most 3 entries and a flat peak; with addresses that never come back *"one entry per ended life"*, 535,085,056 bytes of peak at 10^7 lives, and *"the judgement is not this report's"* (lines 316 to 333). **The texts**: `alloc.c`'s comment above the set replaced in W's edit (§ 3, lines 94 to 95, by the report; the diff not read here); the compiler's note edited at 17:28 and carried by `heroes-5`, its section 6.3 not written when read (line 220); defect 3360's repair on another lane says of the same note's neighbour *"The second note, the 1,048,576 lives, is untouched"* (its comment of 2026-12-22T00:04:00Z); the four goldens and design.md named nowhere in W's report (`grep -n -i -E 'golden|design\.md'`). (answered above) |
| G5 (154 to 182) | the two censuses count different units; *"0 in compiler/"* measured for the detector, inferred for the text | **Answered 2026-12-22**, one unit at a time (`adopted-route-A.md` § 11, lines 518 to 521). Files: a5 280, a6 277, of the 4,762 the trunk accepts. Distinct lines: a5 302, a6 293; in `rebel/` and `examples/`, the compiler-engineer's unit and roots, a5 refuses 272 lines (`rebel/library/` 142, `rebel/examples/` 130, `examples/` 0) against the bar of 1,481. **"0 in compiler/" is measured for the text's build**: a5, a6 and a7 each check `compiler/main.hero` at exit 0 on a tree holding their own four modules (§ 10.1, lines 432 to 440), and the census's 121 clean roots of `compiler/` refuse 0 under a5 and a6 (§ 11.1, line 462). Whether the detector's 280 files are a5's 280 is unrun (line 521). *The cell as the first half left it*: Part A was asked *"the census in files and in lines both"* (`adopted-route.md` lines 139 to 141). *2026-12-22*: Part A's base only, *"Every census below runs from `.scratch/base/`, a copy of the tracked tree at `be08d4de6`"*, *"both sides on the same bytes"*, the trunk side started 17:19, a first census on its edited worktree *"stopped after 1,374 files and its outputs removed"* (`adopted-route-A.md` lines 62 to 67); no count yet, the file's time 17:41:54 |
| G6 (184 to 196) | a route nobody listed: A scoped to a handle type some `extern` ends | **Answered 2026-12-22: built**, `heroes-a6`, and set beside the resolution for the author (§ The resolution). It differs from a5 in `handle_copies.hero` alone, a handle type counting only where some `extern` of the checked program ends it (`adopted-route-A.md` lines 358 to 362). It refuses 277 files and 293 lines, lets through the three correct goldens G6 named and nothing else, and moves no file of `rebel/` (lines 481 to 487). On the 90 named cases of Part A's table its check reads a5's exit and codes on every one (`diff` of the first three columns of `.scratch/out/a5/table.txt` and `a6/table.txt`, run at 07:55, printed nothing). Not adopted, the coordinator's reason: whether a copy is legal depends on a declaration anywhere in the program. Its sources key is given nowhere in the report. *The cell as the first half left it*: Part A was asked *"a second binary for the route nobody listed (G6), route A reaching only a handle type some `extern` ends, with its own table and census"* (`adopted-route.md` lines 139 to 141) |
| G7.1 (203 to 209) | the runtime's panic says *"a copy made before the ending call"* where there is none | **Defect 3359, OPEN**: *"The run's panic for an ended handle reaching C says it is *a copy made before the ending call* where the program made no copy: an alias C handed back, and the program's own first name after its life was ended through a field C wrote"* (created 2026-12-21T16:26:20Z). *2026-12-22*: still OPEN, no comment, updated 2026-12-21T16:26:24Z. Part W on the million case: the panic's sentence *"here it is true"*, the program's own `keep = target` at line 21 of the case (its correction to line 22), *"Not repaired here"* (`adopted-route-W.md` lines 152 to 158). *Read again 2026-12-22 at 07:54*: OPEN, one comment of 2026-12-22T05:54:02Z, *"Repaired on lane dt-handle by 1c6c80a509e9118d6679bd63895e65e51441d1e0, not pushed"*; after *"nothing has handed that address out since"* the report now says the ending call empties at most the place its argument was read from, *"so a copy made before the call, an alias C handed back, the program's own name for a handle ended through such an alias, or a place the end could not empty still holds the address"*; its two cases `run/fixedbugs-3359-*`; judged by `run handle` 307 and 0, `ended` 34 and 0, `dead-address` 7 and 0, `copy` 23 and 0, `limit-` 7 and 0, `runtime` 22 and 0, `emission` 4,736 and 30, every failure *"nothing blessed"*. `1c6c80a50` stands on `dt-fetch`, `dt-handle` and `r-dt`, not on `origin/main` (07:42:52 to 07:43:03). That those runs went *under the wrapper* is the coordinator's word; the comment does not say it |
| G7.2 (210 to 215) | `consumed_borrowed_handle`'s first note prescribes a fix with no spelling for a callback | **Defect 3360, OPEN**: *"`consumed_borrowed_handle`'s first note tells a callback C calls to take its handle as `@c ... consumes`, and the function that does so no longer fits the callback's type: following the note ends in `type_mismatch`"* (created 2026-12-21T16:26:40Z). Its body credits *"its report's item 5"*; the finding stands in the ffi-pragmatist's § 3.4, lines 333 to 339. *2026-12-22*: still OPEN; its comment of 2026-12-22T00:04:00Z reads *"Repaired on lane dt-handle by 56df307b7ff8c4ffe2a5c23636d4423e6939e9a8, not pushed; the issue stays open until the round's gate"*, the note no longer prescribing `@c` and `consumes` for a function named as an argument to an `extern` group's call, and *"Whether a callback C calls should be able to end what C hands it is a sitting's question, not this note's"*. Unrun here: the commit is on another session's lane, not on `main`. *Read again 2026-12-22 at 07:54*: OPEN, the same one comment; `56df307b7` stands on `dt-fetch`, `dt-floor`, `dt-handle` and `r-dt`, not on `origin/main` (07:42:52 to 07:43:03) |
| G7.3 (216 to 220) | defect 3356 through a helper (`list_inplace_stale_pool.hero`), a case 3356's body does not run, and a precondition of A's robustness | **Defect 3356, OPEN**: *"A handle ended through an element of a list stays readable through that element: once C hands its address out again the element reads the new object at exit 0 with no copy made, and `==` on it never aborts"* (created 2026-12-21T15:49:43Z). Whether its body now carries the helper case: a `grep -n` for `list_inplace_stale_pool` over its body (`gh issue view 3356 --json body`) printed nothing, the `date` read right after `17:36:51`. *2026-12-22*: still OPEN, and the same `grep` over its body still prints nothing (read at 01:05). Its repair, by **a peer's report to the coordinator at 00:58 on 2026-12-22, not verified by a run here**: commit `db643008d`, on another session's lane, not on `main`. The issue's own comment of 2026-12-22T00:03:41Z agrees: *"Repaired on lane dt-handle by db643008d77efad6b30fa1d4884380bafe3b5d74, not pushed; the issue stays open until the round's gate"*; route (a), the compiler alone, *"Route (b), a sentence in spec § 13, is panel 275's and was not taken"*; its twelve `run/fixedbugs-3356-*` cases include *"a lent list at a computed index (panel 275's second critic's `list_inplace_stale_pool`)"*; and *"A `T?` element, a `T?` binding, a `T?` field and a map's value still read 100 at exit 0. Filed as defect 3361"* (OPEN, created 2026-12-21T16:37:51Z). Part W, on `heroes-5` without that commit: `d1c` prints `100` and `d1h` `false` at exit 0, *"defect 3356 is not repaired here"* (`adopted-route-W.md` lines 276 to 282). *Read again 2026-12-22 at 07:54*: OPEN, the same one comment, its twelve cases naming *"a lent list at a computed index (panel 275's second critic's `list_inplace_stale_pool`)"*; `db643008d` stands on `dt-fetch`, `dt-floor`, `dt-handle` and `r-dt`, not on `origin/main` (07:42:52 to 07:43:03); 3361 OPEN with no comment. Under a5, built on `be08d4de6` without that commit, `list_inplace_stale_pool` checks 0 and runs at exit 0 (`adopted-route-A.md` line 374) |
| G7.4 (221 to 225) | `extern_across_modules` is stated nowhere in the spec; the ffi veto on E's narrowed clause rests on it | **Answered 2026-12-22, as a question left open**: the adopted route carries no call-result clause, so the veto that rests on `extern_across_modules` binds E alone, which is not adopted. Whether the specification should state that rule is not this sitting's resolution, and this draft files nothing |
| G8 (227 to 242) | Q0 and Q1: who answered; the historian's precedent points the other way on Q0 | **Answered 2026-12-22**. **Q0**: A as built leaves threads and mailboxes out, *"walked and never reported"* (`adopted-route-A.md` § 3.1, lines 113 to 115; `x15_thread_copy` at check 0, lines 130 to 131), as three seats answered. The historian's precedent points the other way (§ Disagreements item 8), and here the runtime makes it moot: a stale thread value names no later thread, `hero_thread_slot_of` checking the slot's generation (`runtime/parts/mail.c` lines 821 to 833, read here), and a second wait through a copy stops the run, `tests/golden/run/threads-a-second-wait-through-a-copy-aborts.expected` holding *"a thread was waited for twice, or one this program never started"* and *"every copy of it with it"*. **Q1**: the three that answered agree the amendment turns a cost-veto on A into a price and differ on the mechanism (item 9); A is adopted with its price measured (§ The resolution). *The cell as the first half left it*: written down in § Disagreements, items 8 and 9 |
| G9 (244 to 263) | contradictions a run settles: D's sentence (`d1h`), A *"the only one"* at a wrapper's close (`heroes-p3`), A and a helper's end, *"6 of 8"* | **Answered 2026-12-22** in § Disagreements, items 1, 4, 5 and 11: `d1c` and `d1h` run at exit 0 under a5 too, printing `100` and `false`, so § 13's sentence rests on defect 3356's repair for a `[T]` element and on defect 3361 for a `T?` and a map's value, and amendment (ii) keeps the clause that says so. *The cell as the first half left it*: written down in § Disagreements, items 1, 5 and 11 |
| G10 (265 to 277) | the conservative route each report supports: K with W (two seats), K (one), D (the historian); arm K is K without W | **Answered 2026-12-22**: K alone is recorded as the conservative route (§ The alternative recorded). Two seats named K with W and one K; W's measured memory refuses W, which leaves K alone; the historian's D is recorded beside it. Arm K of the blind reading read K without W, the text recorded. *The cell as the first half left it*: written down in § Disagreements, item 7 |
| G11 (279 to 291) | `adopted-route.md` handed its agents framing facts that were wrong or incomplete | **Answered** by the correction appended to `adopted-route.md` at 17:23 (lines 122 to 141): *"Three sentences above handed the two agents a framing the critic showed wrong or incomplete. They stand as written; the corrections were sent to both agents at 17:23, while they worked"*, each of W's approval, the spec-warden's standing aside and the ffi-pragmatist's five conditions corrected there |
| G12 (293 to 299) | Q8's witnesses live in a seat's worktree the sweep will remove; the historian had no shell | **Answered 2026-12-22**: two of the three witnesses have a place on lane `dt-handle`, defect 3359's cases `run/fixedbugs-3359-an-alias-c-handed-back-is-not-told-as-a-copy` (`alias_borrows`' shape) and `run/fixedbugs-3359-the-programs-own-name-after-an-end-through-a-field-c-wrote-is-not-told-as-a-copy` (`struct_from_c`'s), at `1c6c80a50`, not on `origin/main` (`git ls-tree`, 07:55). For `alias_borrows_ends.hero` no case was found by name (`git grep -l -E 'alias_borrows_ends|borrows_ends' r-dt -- tests` printed nothing); it stands with the other two in `.claude/worktrees/275-ffi-pragmatist/p275/h/` (read 07:55) and is owed a place under `tests/golden/run/` at the landing. `275-critic2/`, where the critic's copies stood, is gone (`ls .claude/worktrees/`); the scoring folder and the evidence are the coordinator's to place at the commit. The historian: as the critic says |
| closing 1 (303 to 304) | which handles a never-copied rule must reach: every `tag` record, or the types some `extern` ends (G6) | **Answered 2026-12-22**: every handle a group declares, by the adopted `heroes-a5`; the types some `extern` ends, by `heroes-a6`, set beside it for the author (G6). *The cell as the first half left it*: handed to Part A as G6's second binary (`adopted-route.md` lines 139 to 141) |
| closing 2 (305 to 306) | which of the language's own messages state the window or call C's alias a copy, and change with the landing | **Answered 2026-12-22**: the run's panic is defect 3359's, repaired on `dt-handle` (G7.1). The second note of `consumed_borrowed_handle`, its four `full` goldens, the million case, design.md's wart 20 and the site's two pages state the window (`adopted-route-W.md` § 14.2, lines 969 to 1026); with W refused the window stays, and they stay true. The adopted build adds a message of its own that is inexact, *"is read again on this line"* for a read on the loop's next turn, unrepaired (`adopted-route-A.md` lines 334 to 336) and owed at the landing. *The cell as the first half left it*: the panic is defect 3359; the note and its goldens handed to Part W (`adopted-route.md` lines 127 to 131). *2026-12-22*: 3359 still OPEN, no comment; on the million case Part W finds the panic's sentence true (`adopted-route-W.md` lines 152 to 158). The first note of `consumed_borrowed_handle` changed for a callback by defect 3360's repair on lane dt-handle, `56df307b7`, not pushed, *"The second note, the 1,048,576 lives, is untouched"* (its comment of 2026-12-22T00:04:00Z; unrun here). Part W's `heroes-5` carries *"the note of `compiler/check/consuming.hero` edited at 17:28 (section 6.3)"* (line 220), that section not written when read at 01:16; 3360's comment names the same file. Whether the two edits meet is unrun |
| closing 3 (307 to 308) | what a real binding hands out as a `tag void` handle that is not a reused address, where W's memory grows; SQLite alone was priced | **Answered 2026-12-22**: measured on Rebel's stream driver, 100,000 entries at 10^5 rounds (`adopted-route-W.md` § 7.2), and on `rebel/examples/shell` unchanged, 2,000,000 entries and 73,121,792 bytes at 2 x 10^6 rounds (§ 13), one entry an end and none cleared; a server was not driven, *"no network, the coordinator's bound"* (§ 14.3, lines 1040 to 1043); SQLite's statements, where the address comes back, unrun (§ 7.3). *The cell as the first half left it*: *2026-12-22*, Part W § 4.2, by `grep` and reading, no run: *"58 lines in 21 files, every one `acquires` (no `retains` in these trees)"* (line 164); addresses that come back are SQLite's connection and statement, curl's easy handle and `malloc`'s; every handle the platform layer hands out, tags 1 to 16 but 6, is *"no address but a slot and a life in one pointer's bits"*, so that *"under W it stays in the dead set for the life of the process"* (lines 168 to 199); tag 6 is named and no member builds one (lines 230 to 234); `hero_net_of` leaves *"two values in the set"* for a socket handed on through its number (lines 200 to 203). Measured on a program, § 6: one entry per ended life where addresses never come back, 535,085,056 bytes of peak at 10^7 lives (lines 316 to 327). (answered above) |

## The resolution (provisional, author ratification pending)

The coordinator's, stated here as adopted and marked provisional under CLAUDE.md § 4; this draft decided no
route. Every number is a report's, cited by file and line, or a command of this draft's, named with its time.

### R1. A handle moves and is never copied, a name read after its move is refused at `check`, and what a function was lent is not stored, returned or ended

**Adopted: route A as `heroes-a5` builds it.** A handle a group declares (§ 13), or a record, an array, a map
or a `T?` holding one, is never copied: binding it, storing it or building it into a value, returning it, a
`for` loop's variable, a built-in that hands an element on MOVES it, and a name read after its move, on any
path, is refused at `check` with **`handle_copied`**. An argument to a parameter with neither mark is lent for
the call; what a function was lent, and what it binds or builds from it, is not stored, returned or ended,
**`lent_handle_escapes`**. The text is `spec-warden-A.diff` as replaced at 10:38 on 2026-12-21 (sha256
`033e83bf...9eae9`, the bytes of `275-briefs/blind/runner/arms/A.diff`), **amended four ways**:

1. **(i) The ffi-pragmatist's conditions (2b) and (2c) are written in**: *handed on* includes an `@` argument
   C only reads, and a parameter marked `lent` lends as one with neither mark. `heroes-a5` builds both:
   `x17` and `sdl_mesh_array` check 0 and run at exit 0, `x14` and `x18` check 0 and run 0. The letter,
   `heroes-a7`, fails (2c), refusing `x14` at 18:42 and `x18` at 16:53 with *"this builds it into a value,
   which moves `a`"* (`adopted-route-A.md` § 9, lines 371 to 372).
2. **(ii) § 13 keeps *"unless C has since handed its address out again"* and its limit sentence**, which
   the diff deleted (the critic's G1). What A leaves to the run still runs at exit 0 under the adopted
   build: **C's aliases**, `alias_borrows_reused0` printing `read through the alias C made: 2`; **laundering
   through an `@` argument**, `x06`, accepted by every binary, *"The text's hole, not my build's"* (lines 53
   to 55); **threads and mailboxes**, walked and never told (lines 113 to 115); and **`list_inplace_stale_pool`**,
   `ids served: 105, open: 4`, *"the ended element read as the new socket"* (§ 9, lines 374 to 375, condition
   (5)). The repairs of defects 3356 and 3359 make the kept sentence true (R5): 3356's empties an ended
   element of a `[T]`, and 3359's panic no longer calls C's alias *a copy made before*. What 3356's repair
   leaves at exit 0, a `T?` element, binding or field and a map's value, is defect 3361, open; whether the
   kept sentence is true of those four places before its repair no run of this sitting settles.
3. **(iii) One sentence in § 13 says that a handle lent reaches an `extern`'s parameter with no mark, `lent`
   being refused on a handle.** Nine of arm A's twelve readers wrote `lent` on a handle parameter, refused by
   the trunk's `lent_shape` with a certain fix; every one who gave a reason cited § 13's *"a lend reaches only
   one so declared"* with A's added sentence, and *"The text never says that a handle lent reaches an
   `extern`'s unmarked parameter, which `heroes-a7` allows"* (`score/t1-score.md` lines 41 to 46, 60 to 67).
4. **(iv) Conditions (3) and (4) are written as owed at the landing**: a door in the program's own header
   for a status-returning retain with two holders, the shape `counted_door` runs (check 0, run at exit 0
   printing `refs: 2`, while `counted_status`, sharing without a door, is refused twice, at 26:33 and 28:29);
   and a form that takes an element out of a list or a map, which the build does not add, a map's rewrite
   writing the place whole again by hand (`adopted-route-A.md` § 9, lines 373 to 374; § 8, lines 324 to 346).

**What it closes, measured**: a copy of a handle handed to C or compared after its end, which today runs
silently once C has handed the address out again or 2^20 more lives have ended (the four `limit-*` cases,
`275-briefs/00-shared.md` lines 54 to 57). Under a5 the four and the critic's `eq` and `eq2` are refused with
`handle_copied` (`275-adopted/.scratch/out/a5/table.txt`,
read here), and task 2's program, *"the stale `cell_close(c: kept)` ... and nothing at run time tells it"* on
the trunk, is refused by a7 at 9:12 (`score/t2-score.md` lines 24 to 37).

### R2. The build, and what its landing owes

`heroes-a5`, `sources 7524be19164a4a2f`, built from `be08d4de6` from 01:32:48 to 01:34:30 on 2026-12-22
(`adopted-route-A.md` lines 238 to 240), its four modules kept as `.scratch/a5b/` in
`.claude/worktrees/275-adopted`. **Code**: **1,059** lines without comments added (1,261 in `layout`'s unit,
1,507 raw), **none removed**: `compiler/checker.hero` +5 and four new modules under `compiler/check/`,
`handle_copies.hero`, `handle_copies_lends.hero`, `handle_copies_state.hero` and `handle_copies_walk.hero`;
**nothing under `compiler/ir/`, `compiler/emit/` or `runtime/`**, nor `spec/` or `seed/` (§ 10, lines 393 to
414). The compiler checks under it at exit 0, its own four modules included (§ 10.1, lines 432 to 440).

**The landing owes**, each from Part A's report: **two modules over the 300 ceiling**, `handle_copies.hero`
at 430 and `handle_copies_walk.hero` at 520, *"a split of both along a seam that names a concern, or a
`DECIDED` row with its reason"* (lines 416 to 424); **unit tests**, none in the four modules (lines 404 to
405); **the stale comment** in `checker.hero` (lines 426 to 428); **the message** *"is read again on this
line"* for a read on a loop's next turn, where *"on the loop's next turn"* would be exact (lines 334 to 336);
the library's generic functions judged at the call by their names, `hands_on`, *"a premise about the world,
unguarded by a test"* (lines 261 to 264); a program's `variant` holding a handle, which the text names nowhere
and the build reads as a record, *"stricter than written"* (lines 50 to 52); and every suite, unrun under any
A binary (§ 12 item 4).

### R3. The census

**280 files and 302 distinct lines** refused by A's two codes alone, out of 10,615 tracked `.hero` files,
4,762 of them clean on the trunk; **none in `compiler/`, `docs/` or `examples/`**; `rebel/examples/` 138
files, `rebel/library/` 67, `rebel/generators/` 51, `tests/` 24; by line `rebel/library/` 142,
`rebel/examples/` 130, `tests/` 30; by code `handle_copied` 203 lines and `lent_handle_escapes` 99. **237 of the
280 files are refused only for lines in Rebel's library**, every one of `rebel/generators/`' 51 among them. Of
`tests/`' 24, 20 are wrong programs and 4 correct ones, each rewritten and run at exit 0. No other code moved
and no file went from red to clean (`adopted-route-A.md` § 11, lines 444 to 521). Rebel's own `close`,
`rebel/examples/monitor/collect/sensor.hero:148`, is among the refused lines, and its shape has a spelling,
run (§ 8, lines 324 to 346). Four shapes were rewritten and run; a spelling for every other refused line is
unrun, and that rewriting the library's lines leaves the 237 files accepted is an inference (§ 12 item 9).

### R4. The run's half: the window stays; W is refused as built

The run's dead set keeps its window, 2^20 lives, bounded (*"at most 16 MiB held"*, the comment above
`alloc.c:1126` as `compiler-engineer.md` lines 818 to 820 quote it). **W is refused as built**: on
`rebel/examples/shell`, unchanged, at 2 x 10^6 rounds, W's set held **2,000,000 entries** and the program
**73,121,792 bytes** of peak resident size against the window's flat **37,994,496**, about 33.8 bytes an
entry, linear and never cleared (`adopted-route-W.md` § 13, lines 1106 to 1122). The platform layer's handles
are slot-and-life ids never handed out twice, so a server grows one entry per request, *"for ever, under W"*
(§ 4.2, lines 177 to 182, 203 to 205; read from the bindings, a server not driven). The coordinator reads
this measurement as meeting **the spec-warden's W condition** and **the historian's condition 5**; of the
latter's word *"exhausting"*, no run reached exhaustion, the largest holding 2,000,000 entries at exit 0
(§ Disagreements, item 10). With W refused, the texts that state the window stay true and none of Part W's
list of twelve is owed (§ 14.2, lines 969 to 1026); Part W's one edit beside `runtime/`, the compiler's note,
does not land.

### R5. The defects the resolution rests on

Each read at 07:54:15 to 07:54:18 on 2026-12-22 (`gh issue view`), its commit asked of every branch at
07:42:52 to 07:43:03 (`git branch --contains`; `git merge-base --is-ancestor <commit> origin/main` false for
each, `origin/main` and `main` at `87fcec621`).

| defect | what | repair | branches holding it | state |
|---|---|---|---|---|
| 3356 | a handle ended through an element of a `[T]` stays readable through it | `db643008d`, route (a), the compiler alone, `compiler/emit/handle_place.hero`; twelve `run/fixedbugs-3356-*` cases, `list_inplace_stale_pool`'s shape among them | `dt-fetch`, `dt-floor`, `dt-handle`, `r-dt` | OPEN, one comment |
| 3359 | the run's panic calls C's alias and the program's own name *"a copy made before the ending call"* | `1c6c80a50`, `runtime/parts/alloc.c`'s report; gated, by its comment, `run handle` 307 and 0, `run ended` 34 and 0, `run limit-` 7 and 0, `runtime` 22 and 0; *under the wrapper* is the TOOLCHAIN session's message, not the comment's (`score/crash-dumps.md`) | `dt-fetch`, `dt-handle`, `r-dt` | OPEN, one comment |
| 3360 | `consumed_borrowed_handle`'s first note prescribes for a callback a signature that no longer fits | `56df307b7`, `compiler/check/consuming.hero`; the second note, the 1,048,576 lives, untouched | `dt-fetch`, `dt-floor`, `dt-handle`, `r-dt` | OPEN, one comment |
| 3361 | a handle ended through `.must()` stays readable through the `T?` it was read from: a name, a field, an element, a map's value | none | | OPEN, no comment |
| 3362 | four threads out of stack at once die of SIGSEGV after the panic's line about once in 500 runs at `-O0` | `37522f9c1`, `runtime/parts/panic.c` and `os.c` | `dt-fetch`, `dt-floor`, `dt-guard`, `r-dt` | OPEN, one comment |

3361 and 3362 were filed by the TOOLCHAIN session, the coordinator's word; 3361's filing is named in 3356's
comment (*"Filed as defect 3361"*).

### R6. The specification

Measured by the spec-warden on `spec-warden-A.diff` as it stood at 10:38: **14,935 real (+196)** against
today's 14,739, 11,369 vendored (+163); the piece the diff removes from § 13, *"§ 13's copy clause and its
window removed"*, measured alone at **-33 real** (`spec-warden.md` lines 165 to 184; § What was measured
above). **The amended text is unmeasured**: amendment (ii) keeps what that piece removes, and (i) and (iii)
add words no seat wrote; its count is `heroes measure --refresh`'s at the landing. The seat's own figure for a
derivable A is *"at least +250 real: an estimate"* (lines 347 to 349). What a route could spend before the
spec's check went red was 1,585 that morning (lines 146 to 151), and *"No row comes near the ceiling: the
dearest leaves 1,389 of today's 1,585 spendable"* (lines 186 to 187); were the amended text to pass it, the
author's amendment of 2026-11-22 raises the ceiling to fit.

### Beside it, for the author: `heroes-a6`

**A only for the handle types some `extern` of the checked program ends**: a5's rule with one change, in
`handle_copies.hero` alone (66 lines added, 25 removed), a handle type counting only where an `extern`
marks a parameter `consumes`, `transfers`, `acquires` or `retains`, or a result `acquires` or `retains`
(`adopted-route-A.md` lines 358 to 362). **277 files and 293 lines**; the same catches on every named case,
its check reading a5's exit and codes on all 90 of Part A's table (the `diff` of the first three columns of
`.scratch/out/a5/table.txt` and `a6/table.txt`, run here at 07:55, printed nothing); **it accepts the three
correct goldens a5 refuses**, `fixedbugs-400-an-array-of-handles-compared-only-in-a-test-runs`,
`fixedbugs-419-a-handle-over-a-union-compares-as-an-address` and `fixedbugs-a-handle-compares-as-an-address`,
and refuses the platform-layer one; *"Not one file of `rebel/` moves between a5 and a6"* (lines 481 to 487).
1,083 code lines without comments. **Not adopted because it is non-local**: whether a copy is legal depends
on a declaration anywhere in the program, an `extern` that ends the type. No arm of the blind reading carried
it. The author may choose it (§ The questions put to the author, (a)).

## Not adopted

- **W, the dead set with no window, as built** (R4): measured linear and never cleared where addresses never
  come back. Part W's build stands in `.claude/worktrees/275-w`, `heroes-5`, `sources 75d2b3182a2c5704`.
- **E, both modes.** E's call-result clause stands under the ffi-pragmatist's veto, *"as drafted and as
  narrowed"*. In the blind reading E-live refused 10 of E's 11 right programs, every one through `slice`,
  whose readers took the slice before the end to obey E's clause, `heroes-p3` counting `slice`'s result a
  copy (`score/t1-score.md` lines 47 to 53, 68 to 72; `score/warden-scored.md`, *"on arm E's 11 right
  programs, 11 and 10"*). The compiler-engineer and the ffi-pragmatist object to E-live, the historian
  *"as drafted"*; the spec-warden's landing, E-live with W, loses W.
- **C**, copies counted at run: under the compiler-engineer's veto, unbuilt.
- **D alone**, today's text: *"it cannot stand as written, under any route"* (the spec-warden), its sentence
  false of an ended element by `d1c` and `d1h` at exit 0 under every binary, a5 included.
- **K as the answer**: recorded as the conservative route (below).
- **The A diff's § 13 as written**, which deletes the clause on C's aliases (G1): amendment (ii).
- **`heroes-a7`, the text's letter**, which fails condition (2c): amendment (i).
- **A-move and A-strict, the builder's detector, as judges**: it read 00-shared's draft, not the text, and
  refused `r1`'s lent loop (G3); its census stands as the bound it was.

## What a veto would compel

- **The compiler-engineer's veto of C** compels nothing of the adopted route: C is not adopted. C would land
  only with *"a counting rule, compiled, that is exact for a handle stored in a C struct and copied or dropped
  by C"* (`compiler-engineer.md` lines 990 to 991), which no seat knows. The same seat **withdrew its veto of
  panel 145 on A**, on §1.7's own test (lines 862 to 863), so A meets no veto of this seat.
- **The ffi-pragmatist's veto of E's call-result clause** compels that the adopted text carry no clause
  following a value through a function's result: A carries none, and the laundering that clause closed is
  left to the run, the veto's own words for its withdrawal, *"or when the clause goes, and the laundering it
  closed is left to A"* (`ffi-pragmatist.md` line 531); A's own hole of that shape, `x06`, is one of the four
  things amendment (ii) keeps the window for.
- **The ffi-pragmatist's veto of A as 00-shared's draft wrote it**, *"a lent one is not stored, returned or
  ended"* with no lend for a handle reached through `@` or a struct C reads (line 528), compels the lend's
  two sentences to stay: condition (1), a handle reached through `@` may be ended (`x29_end_through_at`,
  check 0, run at exit 0), and (2a), what is built from a lent handle stays lent (`sdl_mesh`, check 0, run 0),
  both met by the adopted text and by a5 (`adopted-route-A.md` § 9, lines 369 to 370). The veto would bind a
  landing that dropped them.
- **The llm-ergonomist's veto** is for a non-local construct. A's rule is read in the function that copies;
  `heroes-a6`'s is not, which is the reason it is not adopted, and no arm of the reading tested it.
- **The spec-warden** holds no veto (*"The budget gives this seat no veto on any route, before the amendment
  of 2026-11-22 is even asked"*, `spec-warden.md` lines 187 to 188); its objection to A cites design.md §1.2
  and §1.6 and CLAUDE.md § 2 and § Precedence (line 395), and the author's amendment of 2026-11-22 places
  Principle 0 and the budget under the most robust route. Its
  conditions for approving are written plainly: items 2 and 3 of its § 6 are amendment (iv), owed at the
  landing; the element is defect 3356's repair, not yet on `main`, and 3361's places are open; **item 1, how
  a function takes a handle to KEEP it, is among none of the four amendments**: the spelling A leaves is an
  `@` parameter moved out of and written `nullptr` (`x06`), which is also the laundering left to the run. So
  the spec-warden's approval is not met by the resolution as stated, and stays an objection on the record.
- **The historian** holds none.

## The alternative recorded, so the author can choose it

CLAUDE.md § 4 records what conservative would have been. **K**: refuse a copy used after an end the checker
can prove. **+34 real** (14,773; `spec-warden.md` line 457); **13 files moved**, all under `tests/golden/run`,
the four limit cases and nine goldens pinned at a `!panic`, *"and nothing else"* (`compiler-engineer.md` lines
560 to 564). Approved as conservative by the ffi-pragmatist (*"as what conservative would be"*, line 532)
and the spec-warden (*"as the floor and as what conservative would be"*, line 455). **Blind reading**: on task
1, 11 of K's 12 readers were accepted at the first try, the twelfth refused for `all` as a name, no handle
rule (`score/t1-score.md` lines 27 to 33); on task 2, 9 of 12 refused rightly and named line 13, while 1 of 12
approved the text and 11 objected (`score/t2-score.md` lines 47 to 52). The compiler-engineer and the
spec-warden named K **with W**; W's measured memory leaves K alone. **What K leaves**: the end inside a helper
lent a record with `@`, *"a lend is no must-end"* (`compiler-engineer.md` line 592), `wrapped_limit.hero`
still running past the stale read (the seat's K prediction, lines 964 to 967), and every copy the checker
cannot prove ended, to the window. **The historian's conservative is D**, *"approve as the conservative text
on the record"* (`historian.md` line 595), recorded beside K.

## The questions put to the author

Each with a recommendation and its reason; the decision stays the author's.

- **(a) `heroes-a5` or `heroes-a6`.** **Recommendation: a5**, because its rule is read where the copy is
  written and no declaration elsewhere changes it, while a6 changes the legality of one line with an
  `extern` anywhere in the program; and what a6 saves is measured at three correct goldens of `tests/`, no
  file of `rebel/`, `examples/` or `compiler/`, with the same catches on all 90 named cases (R1, § Beside it).
  **What it costs**: those three goldens rewritten, and every program that keeps a copy of a handle no call
  ends to compare it later refused.
- **(b) A or K.** **Recommendation: A**, because K closes the class only where the checker can prove the end,
  leaving the helper's end and every unproven copy to a window that passes them silently after 2^20 lives,
  and the author's amendment of 2026-11-22 takes the most robust route at the spec's cost. **What it costs**:
  the census of R3, 280 files and 302 lines, 237 files for lines of Rebel's library alone; +196 real measured
  on the unamended text; 1,059 code lines.

## What is open and unrun

- **The amended text**: its words and its real count (R6); the spec-warden's item 1, a function that keeps a
  handle, has no sentence.
- **The net under any A binary**: the compiler's own tests, `check`, `run`, `emission`, `determinism`,
  `corpus`, `compat`, `records`; `layout` on a6's and a7's trees; **latency**, nothing timed; **Linux and
  Windows**, no binary run there (`adopted-route-A.md` § 12 items 1 to 5).
- **`heroes-a7`'s census**, the binary that judged arm A (§ 12 item 3), and **whether the builder's 280
  files are a5's 280** (item 11).
- **A spelling for every refused line of `rebel/`**: four shapes run; the 237 library files' rewrite an
  inference (item 9). **Condition (3) for two holders with no C door**: *"No spelling under the text without C
  is a question, not a finding"* (item 10). **Condition (4)'s form**: unbuilt.
- **Every root program of `examples/`**: checked by the census, 0 refused, none built or run (item 8);
  **packages fetched and code inside Markdown**: not censused (item 13).
- **The runs before the wrapper**: Part A's `.scratch/out/a1` to `a7` and its rewrites of about 01:56, and
  Part W's § 1 to § 10.2, stand as read and were not re-run under `noexc` (item 7; § How it sat).
- **The defects' repairs on `main`**: 3356, 3359, 3360 and 3362 stand on lanes, not on `origin/main`; 3361
  has none (R5). Whether 3356's repair, a change of lowering, moves any line of A's census is unrun.
- **Q8's witnesses**: `alias_borrows` and `struct_from_c` have their shapes in 3359's two cases on
  `dt-handle`; `alias_borrows_ends.hero` has no place found, and stands in
  `.claude/worktrees/275-ffi-pragmatist/p275/h/`, which the sweep may remove (G12).
- **`extern_across_modules`**, stated nowhere in the specification (G7.4): a question, unfiled.
- **W's limits, unrun**: a real server driven, SQLite's statements, a handle C hands out on one thread and
  the program reads on another, and a run to exhaustion (`adopted-route-W.md` § 14.3).
- **The blind reading**: no test of significance, twelve an arm; task 2's `choice_points`, *"still to be
  read"* (`score/t2-score.md` lines 58 to 60); a judge of E's letter with `slice` read as no function of the
  program (`t1-score.md` line 76).
- **The record**: the dumps' size and removal stand in `score/crash-dumps.md`, the coordinator's readings
  and the TOOLCHAIN session's messages, quoted and not run here; the evidence is `evidence.tar.xz` and
  `evidence.md` beside the reports.

## Prior art, per route

From `275-reports/historian.md` alone: the pages of its § 3, which it marks `verified` unless a line says
otherwise (line 79), each placed under the route its § 4 says it rests on (lines 510 to 520). **Every link
below was re-read by this draft, `read 2026-12-22`**, by a web fetch asked for the page's exact words, and
the five PDFs as page images of the fetched file (Cyclone pages 1 and 3 to 6, Vault 1 to 4, P1179 R1 1 to
4 and 6 to 9, FFmalloc 1 and 2, MineSweeper 1). Each line is written from the page's words as read today
and says nothing of what Heroes did. Every line takes the form *Reached first by*: the seven routes stand
in `00-shared.md` § 4 (lines 167 to 204), written before any seat read, and which precedent a resolution
TAKES, the other form, is the coordinator's to say with the resolution. The historian's one mechanical
change is kept: typographic quotes and accented letters in ASCII.

**A**

- **Reached first by Ada**: [Ada 2012 Reference Manual, 7.5](https://www.adaic.org/resources/add_content/standards/12rm/html/RM-7-5.html): 7.5(1/2), *"A limited type is (a view of) a type for which copying (such as for an assignment_statement) is not allowed."*; of what 7.5(3/3) calls limited (*"A view of a type is limited if it is one of the following:"*), *"a type with the reserved word limited, synchronized, task, or protected in its definition;"* (4/2) and *"a composite type with a limited component;"* (6/2); and 7.5(9/3), *"While it is allowed to write initializations of limited objects, such initializations never copy a limited object."*
- **Reached first by Ada**: [Ada 2005 Rationale, 4.5](https://www.adaic.org/resources/add_content/standards/05rat/html/Rat-4-5.html): *"We cannot declare constants because they have to be initialized and yet initialization is forbidden."*; *"Ada 2005 overcomes the difficulty by stating that initialization by an aggregate is not actually assignment"*; *"No copying is therefore ever performed."*; *"Ada 2005 is able to dispense with the notion of returning by reference."*; *"This is perhaps the most serious incompatibility between Ada 95 and Ada 2005."*
- **Reached first by SPARK**: [the SPARK User's Guide, `access.html`](https://docs.adacore.com/spark2014-docs/html/ug/en/source/access.html): *"the ownership of the pointer is transferred (moved) to the left hand side of the assignment"*, and *"the right hand side loses the ownership of the object"*; *"The ownership policy of SPARK allows sharing a single reference between several readers."*
- **Reached first by Austral**: [the Austral specification](https://austral-lang.org/spec/spec.html): *"A variable `x` of a linear type must be used once and exactly once in the scope in which it is defined"*; *"If a variable is never consumed, or is consumed more than once, the compiler signals an error."*; *"If a type contains a value of a linear type, it automatically becomes linear."*; and *"If the scope includes a loop, the variable may not appear in the loop body or the loop start/end/conditions"*.
- **Reached first by Swift**: [SE-0390, *Noncopyable structs and enums*](https://github.com/swiftlang/swift-evolution/blob/main/proposals/0390-noncopyable-structs-and-enums.md), status *Implemented (Swift 5.9)*: among *"The following operations are consuming:"*, *"assigning a value to a new `let` or `var` binding, or setting an existing variable or property to the binding"*; a parameter *"**must** declare whether the parameter uses the `borrowing`, `consuming`, or `inout` convention"*; *"noncopyable types themselves are not allowed to be used as a generic type argument."*, the example's *"Cannot use noncopyable type FileDescriptor in generic type Array"*; *"We expect the lack of `Optional` support in particular to be extremely limiting"*; *"xs consumed by `for` loop"*; and *"all class types remain copyable by retaining and releasing references to the object."*
- **Reached first by Swift**: [SE-0427](https://github.com/swiftlang/swift-evolution/blob/main/proposals/0427-noncopyable-generics.md), status *Implemented (Swift 6.0)*: *"Support for noncopyable generic types was omitted from SE-0390."*; *"`Optional` could not be instantiated with a noncopyable type"*; *"Adding `~Copyable` to an existing generic parameter is generally an ABI-breaking change, even when source-compatible."*
- **Reached first by Swift**: [SE-0437](https://github.com/swiftlang/swift-evolution/blob/main/proposals/0437-noncopyable-stdlib-primitives.md), status *Implemented (Swift 6.0)*: *"all our current container protocols require a copyable `Element`."*; *"For-in loops currently require a `Sequence` conformance"*; *"Fully rethinking the Standard Library to facilitate working with noncopyable types is not going to happen overnight"*.
- **Reached first by Swift**: [SE-0453](https://github.com/swiftlang/swift-evolution/blob/main/proposals/0453-vector.md), status *Implemented (Swift 6.2)*: *"`InlineArray` will be a simple noncopyable struct capable of storing other potentially noncopyable elements."*; *"Conforming to these protocols would potentially open doors to lots of implicit copies"*; *"one can still iterate a `InlineArray` instance with the usual `indices` property"*.
- **Reached first by Hylo**: [the Hylo language tour, *Bindings*](https://docs.hylo-lang.org/language-tour/bindings): *"assigning into a `var` binding consumes the source of the assignment."*, with the error *"error: `weight` used after being consumed here"*.
- **Reached first by Nim**: [Nim's destructors document](https://nim-lang.org/docs/destructors.html): *"The =copy proc can be marked with the {.error.} pragma."*; *"Then any assignment that otherwise would lead to a copy is prevented at compile-time."*
- **Reached first by Cyclone**: [Hicks, Morrisett, Grossman and Jim, *Experience With Safe Manual Memory-Management in Cyclone*](https://homes.cs.washington.edu/~djg/papers/cyc_mm_experience.pdf): page 3, *"We use an intraprocedural, flow-sensitive, path-insensitive analysis to track when a unique pointer becomes consumed, in which case the analysis rejects a subsequent attempt to use the pointer."*; *"a copy of a unique pointer (e.g., in an assignment or function call) is treated as consuming the pointer. This ensures that there is at most one usable alias of a unique pointer at any program point."*; *"At join points in the control-flow graph, our analysis conservatively considers a value consumed if there is an incoming path on which it is consumed."*; page 4, *"Unique pointers make it easy to support explicit deallocation, but they often force awkward coding idioms just to maintain uniqueness."*; page 6, Table 1, the additional non-comment lines changed *"to use manual mechanisms"*: Boa 91 of 5217 (1%), BetaFTPD 225 of 1146 (21%), Epic 114 of 2123 (5%), Kiss-FFT 20 of 453 (4%); and *"Because these form a doubly-linked list, we cannot use unique pointers."*
- **Reached first by C++**: [cppreference, `std::unique_ptr`](https://en.cppreference.com/w/cpp/memory/unique_ptr): *"The class satisfies the requirements of MoveConstructible and MoveAssignable, but of neither CopyConstructible nor CopyAssignable."*; among its uses, *"as the element type in move-aware containers, such as std::vector"*.
- **Reached first by C++**: [cppreference, `std::auto_ptr`](https://en.cppreference.com/w/cpp/memory/auto_ptr), marked *"(deprecated in C++11)"* and *"(removed in C++17)"*: *"Copying an `auto_ptr` copies the pointer and transfers ownership to the destination: both copy construction and copy assignment of `auto_ptr` modify their right-hand arguments, and the "copy" is not equal to the original."*; *"Because of these unusual copy semantics, `auto_ptr` may not be placed in standard containers."*
- **Reached first by C++**: [N4190, reply-to Stephan T. Lavavej, 2014-10-09](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2014/n4190.htm): *"auto_ptr has been superseded by unique_ptr."*; *"Any code using auto_ptr can be mechanically converted to using unique_ptr,"* *"with move() inserted whenever auto_ptr was being "copied""*.

**E-scope**

- **Reached first by Rust**: [RFC 2094](https://rust-lang.github.io/rfcs/2094-nll.html), start date 2017-08-02: of the compiler as it then worked (*"The way that the compiler currently works"*), *"assigning a reference into a variable means that its lifetime must be as large as the entire scope of that variable."*; *"Introducing a block like this is kind of artificial and also not an entirely obvious solution."*
- **Reached first by Cyclone**: [the same paper](https://homes.cs.washington.edu/~djg/papers/cyc_mm_experience.pdf), page 4: *"A borrowed pointer is a second-class copy of a unique pointer that cannot be deallocated and cannot "escape"."*; *"Within the scope of the alias declaration, we may freely copy a and pass it to functions"*; *"throughout the scope of the alias, the variable x is considered to be consumed. This prevents the unique pointer from being deallocated."*; *"no usable aliases can survive the exit from the block"*; *"whenever a region-polymorphic function (like inc) is called with a unique pointer as an argument, the compiler will attempt to wrap an alias declaration around the call."*
- **Reached first by Austral**: [the Austral specification](https://austral-lang.org/spec/spec.html): *"The variable `X'` is usable only in `B`, dually, the variable `X` cannot be used in `B`, i.e. while it is borrowed."*; *"A borrowed variable cannot appear in the body of the statement that borrows it."*; *"Borrow expressions cannot escape the statement where they appear."*
- **Reached first by SPARK**: [the SPARK User's Guide, `access.html`](https://docs.adacore.com/spark2014-docs/html/ug/en/source/access.html): *"During this period, the part of the variable that was borrowed can only be accessed through the borrower."*; *"When the borrower disappears (goes out of scope), the borrowed variable regains the ownership and is accessible again."*

The historian, of these four: *"In all four the alias is a second-class kind"*, and with first-class copies, **none found** (§ 4, line 515; § 3.2, lines 280 to 282).

**E-live**

- **Reached first by Rust**: [error code E0505](https://doc.rust-lang.org/error_codes/E0505.html): *"A value was moved out while it was still borrowed."*; its example binds `let _ref_to_val: &Value = &x;`, calls `eat(x);`, then `borrow(_ref_to_val);`, and *"Here, the function `eat` takes ownership of `x`. However, `x` cannot be moved because the borrow to `_ref_to_val` needs to last till the function `borrow`."*; its repairs, *"Try to avoid moving the variable."*, *"Release borrow before move."*, *"Implement the `Copy` trait on the type."*
- **Reached first by Rust**: [RFC 2094](https://rust-lang.github.io/rfcs/2094-nll.html): *"the lifetime of a reference lasts only for those portions of the function in which the reference may later be used"*; *"this permits us to accept a larger number of programs"*.
- **Reached first by Rust**: [*Non-lexical lifetimes (NLL) fully stable*, Aug. 5, 2022](https://blog.rust-lang.org/2022/08/05/nll-by-default/): *"As of Rust 1.63 (releasing next week), the "non-lexical lifetimes" (NLL) work will be enabled by default."*; *"NLL was only enabled for Rust 2018 code, while Rust 2015 code ran in "migration mode"."*
- **Reached first by Hylo**: [the Hylo language tour, *Bindings*](https://docs.hylo-lang.org/language-tour/bindings): *"Immutable bindings are declared with `let`"*; *"It is not possible to modify the bound object during the lifetime of the binding."*; *"The lifetime always ends after the last expression in which the binding occurs."*

The historian: *"The alias is a reference or a binding form"*, and with first-class copies, **none found** (§ 4, line 516).

**K**

- **Reached first by Vault**: [DeLine and Fahndrich, *Enforcing High-Level Protocols in Low-Level Software*, PLDI 2001 Snowbird, Utah](https://www.microsoft.com/en-us/research/wp-content/uploads/2001/05/pldi01.pdf): page 2, *"Keys can be neither duplicated nor lost"*; *"within the scope of the key R, all program names of type tracked(R) T refer to the same object O, and no other program names refer to the object O."*; *"the cost is that there are limitations on how program names may alias that object."*; *"At compile-time, after the operation, key K is no longer in the held-key set."*; *"The effect clause [-K@a] states that the key must be held before in state a but won't be held when the function returns."*, as in `void fclose(tracked(F) FILE f) [-F];`; page 3, *"If we allowed the flag variable to be copied without tracking aliases, then key F might be extracted multiple times from flag, or worse, it might never be extracted and thus lost."*; page 4, `pt.x++; // error: key R not in held-key set`.
- **Reached first by C++'s Lifetime profile**: [P1179 R1, *Lifetime safety: Preventing common dangling*, reply-to Herb Sutter, 2019-11-22, audience *Informational*](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2019/p1179r1.pdf): it shows *"how to efficiently diagnose many common cases of dangling (use-after-free) in C++ code, using only local analysis to report them as deterministic readable errors at compile time"*; *"For each local pointer variable, track the set of things it could point to"*; *"we replace "x" with "invalid" in every points-to set that contains x, which means for any pointer that at that point in the function could have been pointing to x"*; *"since every function is analyzed in isolation"*, *"by default we assume that a function returns values that are derived from its arguments"*; *"Pointers follow copy semantics"*; *"We do not currently attempt to check of the internals of Owner types"*; and *"Both are partial in-progress implementations that implement many of the core examples, but parts of this paper are not yet implemented in both or either."*
- **Reached first by Clang**: [Clang's lifetime safety page](https://clang.llvm.org/docs/LifetimeSafety.html): *"It tracks pointer validity through intra-procedural data-flow analysis."*; *"The lifetime analysis is intra-procedural. It analyzes one function or method at a time."*; *"This check warns when a pointer or reference is used after the object it refers to has been freed."*; *"This analysis is designed for bug finding, not verification."*; *"It may miss some lifetime issues and can produce false positives."*; *"The analysis does not currently track ownership transfers through move operations."*; *"the analysis treats function calls optimistically, assuming no lifetime effects"*.
- **Reached first by Clang**: [an RFC on LLVM's Discourse, Utkarsh Saxena, May 12, 2025](https://discourse.llvm.org/t/rfc-intra-procedural-lifetime-analysis-in-clang/86291): *"a new intra-procedural, flow-sensitive lifetime analysis for Clang to detect"*; *"The underlying dataflow analysis and lifetime model are inspired by"* Rust's Polonius; *"no enforced exclusivity"*.
- **Reached first by GCC**: [the GCC manual, Warning Options, `-Wuse-after-free`](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html): it warns about *"uses of pointers to dynamically allocated objects that have been rendered indeterminate by a call to a deallocation function"*; at level 1 *"the warning attempts to diagnose only unconditional uses of pointers made indeterminate by a deallocation call"*, and *"Although undefined, uses of indeterminate pointers in equality (or inequality) expressions are not diagnosed at this level."*; *"At level 3, the warning also diagnoses uses of indeterminate pointers in equality expressions."*; *"-Wuse-after-free=2 is included in -Wall."*
- **Reached first by GCC**: [*Missed warning (-Wuse-after-free)*, Alejandro Colomar, the gcc list, 2023-02-16](https://gcc.gnu.org/pipermail/gcc/2023-February/240692.html): `q = strnul(p);`, later `p = realloc(p, UINT16_MAX);`, then `if (p == q) {  // Use after realloc.  I'd expect a warning here.`, compiled with `cc -Wall -Wextra realloc.c -O3 -fanalyzer`; the warning printed, *"warning: pointer 'p' may be used after 'realloc' [-Wuse-after-free]"*, stands at line 67, the later `printf`.
- **Reached first by Clang**: [the Clang Static Analyzer's checker list](https://clang.llvm.org/docs/analyzer/checkers.html), under *Default Checkers*: `unix.Malloc`, *"Check for memory leaks, double free, and use-after-free problems. Traces memory managed by malloc()/free()."*; `cplusplus.NewDelete`, *"Check for double-free and use-after-free problems. Traces memory managed by new/delete."*

**C**

- **Reached first by Nim**: [`nim-lang.org/araq/ownedrefs.html`, 2019-03-26](https://nim-lang.org/araq/ownedrefs.html): *"Owned pointers cannot be duplicated, they can only be moved so they are very much like C++'s unique_ptr."*; *"Unowned refs are reference counted."*; *"When the owned ref disappears it is checked that no dangling ref exists; the reference count must be zero."*, the example's comment *"But x has dangling refs --> abort."*; *"Dangling unowned refs cause a program abort and are not detected statically."*; *"You need to port your code and add owned annotations."*; *"In a release build the RC operations can be left out and with a type based allocator we still have memory safety!"*
- **Reached first by Nim**: [a guest post by Danil Yarantsev (Yardanico) on Nim's blog, 15 October 2020](https://nim-lang.org/blog/2020/10/15/introduction-to-arc-orc-in-nim.html): *"But over the last few years there were new ideas for Nim, related to destructors, owned refs (newruntime), and similar:"*; *"Some of these different ideas have emerged into ARC."*
- **Reached first by Vale**: [Evan Ovadia, *The Next Steps for Single Ownership and RAII*, July 15th, 2020](https://verdagon.dev/blog/raii-next-steps): Assist Mode, *"where we halt the program when we accidentally free an object that a constraint reference is pointing at."*; *"Fast Mode is used for release, and compiles the references down to raw pointers."*; and its note, *"This article was published before we changed from constraint references to generational references."*

**W**

- **Reached first by Electric Fence**: [`efence(3)`](https://linux.die.net/man/3/efence), `EF_PROTECT_FREE`: *"This will cause Electric Fence to never re-allocate memory once it has been freed,"*; *"Some programs will use tremendous amounts of memory when this parameter is set."*
- **Reached first by FFmalloc**: [Wickman, Hu, Yun, Jang, Lim, Kashyap and Kim, *Preventing Use-After-Free Attacks with Fast Forward Allocation*, 30th USENIX Security Symposium, 2021](https://www.usenix.org/system/files/sec21-wickman.pdf), its abstract: *"With one-time allocation, the memory manager always returns a distinct memory address for each request. Since memory locations are not reused, attackers cannot reclaim freed objects, and thus cannot exploit use-after-free bugs."*; *"efficient execution and moderate memory overhead"*.
- **Reached first by MineSweeper**: [Erdos, Ainsworth and Jones, *MineSweeper: A "Clean Sweep" for Drop-In Use-after-Free Prevention*, ASPLOS '22](https://www.cl.cam.ac.uk/~tmj32/papers/docs/erdos22-asplos.pdf), its abstract: *"retaining freed allocations in a quarantine, until no pointers to them remain in program memory, thus preventing their reallocation until it is safe."*; *"an acceptable overhead in memory footprint (11.1% on average) and an execution-time cost of only 5.4% (geometric mean for SPEC CPU2006), with 9.6% additional threaded CPU usage."*

The historian: *"None of these is W's exact shape"*; the exact shape, a set of dead addresses beside an allocator that belongs to C, **none found**, and *"No measured memory cost of an unbounded set of dead addresses was found."* (§ 3.4, lines 448 to 451; § 4, line 519).

**D**

- **Reached first by AddressSanitizer**: [the sanitizers wiki, *AddressSanitizerFlags*](https://github.com/google/sanitizers/wiki/AddressSanitizerFlags): `quarantine_size_mb`, default *"256 (16 on iOS or Android)"*, *"Size (in Mb) of quarantine used to detect use-after-free errors."* *"Lower value may reduce memory usage but increase the chance of false negatives."*
- **Reached first by Valgrind**: [the Memcheck manual](https://valgrind.org/docs/manual/mc-manual.html), `--freelist-vol`: freed memory *"is not immediately made available for re-allocation."*; *"This option specifies the maximum total size, in bytes, of the blocks in the queue."*; *"The default value is twenty million bytes."*; *"Increasing this increases the total amount of memory used by Memcheck"* *"but may detect invalid uses of freed blocks which would otherwise go undetected."*
- **Reached first by POSIX threads**: [`pthread_join(3)`, the Linux man-pages](https://man7.org/linux/man-pages/man3/pthread_join.3.html): *"Joining with a thread that has previously been joined results in undefined behavior."*
- **Reached first by Zig**: [`lib/std/Thread.zig`](https://raw.githubusercontent.com/ziglang/zig/master/lib/std/Thread.zig): `pub fn join(self: Thread) void`, *"Once called, this consumes the Thread object and invoking any other functions on it is considered undefined behavior."*

**Not written, and why.**

- **Dropped as unreadable: none.** Every page above answered on 2026-12-22.
- **Named in § 4 but cited from earlier sittings and not re-read by the historian on 2026-12-21** (its § 2, lines 59 to 75), so not `verified` in this sitting and given no URL in its report: .NET `SafeHandle` (§ 4's C row), Go's `runtime/cgo.Handle` and Zig's debug allocator (W's row).
- **Read by the historian and placed under no route by its § 4**, so not written here: Clean's chapter 9 (§ 3.1; re-read today, its phrases found); Go's `copylocks` pages (§ 3.3); Android's fdsan, Swift's `unowned` and Vale's *Fearless FFI* (§ 3.4); § 3.5's second owner made by a call (CPython `Py_NewRef`, gtk-rs `Object`, Vala's memory guide) and its join-handle table (Rust `JoinHandle`, C++ `std::thread`, Nim `threadtypes.nim`, SE-0304; POSIX and Zig stand under D, where § 4 puts them). They bear on Q3 and Q0, which the historian's prediction 4 and condition 6 name. Not re-read today but Clean.
- **Read under a route and left out of it**: Ada's A.18.2, whose step to route A the historian marks `unverified` (lines 98 to 101; not re-read); Vale's *generational references* (re-read today, its two phrases found), the successor's page and not route C's count; the Nim forum message of 2019-10-21, a forum member's paraphrase whose reason the historian marks `unverified` (lines 386 to 390; not re-read).
- **Cut, the page not carrying it as written**: Cyclone's venue, *"the ISMM 2004 paper"* (line 186): the five pages read print title and authors and no venue; the analyzer page's *"The page's one command line is `clang --analyze`"* (line 343): today's fetch, which read 100,000 of its 172,349 characters, found another, `clang --analyze -Xclang -analyzer-config ...`; the RFC's *"for Clang."* (lines 320 to 321) is *"for Clang to detect"* on the page; SPARK's loop line (lines 111 to 112), which makes local observers and borrowers the subject of *"especially useful to traverse recursive data structures using loops."*: the page's sentence is *"This is especially useful to traverse recursive data structures using loops."*, its *This* the sentence before it, so the line is left out. **Gained**: the note on Vale's page whose words the historian could not get (lines 394 to 395) answered today and is written above.

**What the adopted resolution rests on**: route A's fourteen lines above, Ada to N4190. The coordinator names no
precedent as *taken*, so the decision's `## Prior art` carries those fourteen in the form *Reached first by*, as
here, written from this section's re-reading of 2026-12-22. The window that stays is today's, and no adopted
change rests on W's or D's lines.

## Predictions to score

Every prediction a seat or builder registered, copied word for word from its report with its file and
lines, a line the report's wrapping broke joined into one (one path among them,
`rebel/library/0.1.0/files/net/hero_net.hero:685`, broken at its `/`). When each becomes checkable is the
report's own words where it gives them, else the landing or measurement the prediction names. Where a
report of this sitting already scored one, its words are quoted beside it with their line, as read by
01:13 on 2026-12-22; nothing else here is scored. *Scores added by the second half, 2026-12-22*: where the
blind reading's scoring, Part A's or Part W's finished report, or a command named beside it settles a
prediction, its score is written after it in bold, *held*, *missed* or *failed* in the scorer's word, **on the
build** where a build and not the landing settled it; otherwise *checkable at* the moment named. The historian's conditions (`historian.md` lines 644 to
661) are what would turn its reading, not predictions.

**compiler-engineer** (`275-reports/compiler-engineer.md`)

- **A** (lines 895 to 898): "at M-promised-surface, A's landing shows no path under `compiler/ir/`, `compiler/emit/` or `runtime/` in `git diff --stat` apart from blessed emissions of cases it adds, between 700 and 1,100 added code lines in `layout`'s unit, and its census compiles `rebel/library/0.1.0/files/net/hero_net.hero:685` to `702` and `io/hero_stream.hero:537` to `552` (accept and pipe), which E refuses." Checkable at A's landing in M-promised-surface. **Scored on the build, 2026-12-22, the landing's score still owed**: the paths **held**, nothing under `compiler/ir/`, `compiler/emit/` or `runtime/` (`adopted-route-A.md` § 10, lines 393 to 399); the code lines **missed**, 1,261 in `layout`'s unit against 700 to 1,100 (lines 407 to 414; 1,059 without comments, a unit the prediction does not name); the census clause **held**, no line of `hero_net.hero` or `hero_stream.hero` among a5's 302 (`grep -c -E 'hero_net\.hero|hero_stream\.hero'` of `275-adopted/.scratch/census/a5.final.lines.txt` printed 0, run by this draft between 07:55 and 07:59), the 2 lines told only in blind files being in `tests/` (§ 11.2). Its condition to object is met by none of its three clauses: no line in `ir/`, `emit/` or `runtime/`, `compiler/main.hero` refused at 0 lines (§ 10.1), and 272 distinct lines of `rebel/` and `examples/` against E-live's 1,550 (§ 11.2), so its approval stands.
- **E-scope** (lines 920 to 922): "a sound E-scope at M-promised-surface reads `./heroes check compiler/main.hero` exit 1 until at least 22 lines of `compiler/fetch/` and `compiler/module/unplaced.hero` are rewritten, and its census moves at least 260 of the 271 Rebel files that moved here." Checkable at M-promised-surface, if E-scope lands. E-scope is not adopted.
- **E-live** (lines 940 to 944): "landed with two parts, the goldens `dead-address-copy-in-a-growing-array`, `-in-a-record-field` and `-inside-a-fallible-value` still compile and their `.expected` still read `!panic`; landed with three, the census reads at least 1,400 distinct lines refused under `rebel/` and `compiler/main.hero` at exit 1 before a rewrite. Checkable at M-promised-surface by the census of `.claude/rules/verification.md` § The batch's step 3." E-live is not adopted.
- **K** (lines 964 to 967): "K landed alone moves exactly the 13 files of section 6.6 in the census at M-promised-surface and no file under `rebel/`, `examples/` or `compiler/`; and `.seat/cases/s12`, `s42` and the ffi-pragmatist's `wrapped_limit.hero` still compile and still run past the stale read." Checkable at M-promised-surface, if K lands alone. K is recorded as the conservative route; checkable only if it lands.
- **C** (lines 987 to 989): "a prototype of C either aborts `.seat/cases/s11` and `s33`, both correct, at run, or adds a last-use analysis to `compiler/ir/own.hero`; and it miscounts a handle written into a group record's field that C then copies, with a header of under 30 lines. Checkable the day one is built." No prototype of C was built in this sitting. C is not adopted.
- **W** (lines 1007 to 1011): "with W, `limit-a-copy-read-after-a-million-later-ends-is-not-caught` ends at a `!panic` where it prints `-1` at exit 0 today, the net's `runtime` suite reads 0 failed, and that case's peak resident size stays under 64 MiB (2^20 + 2 addresses at 16 bytes, the table once doubled, the case's own 8 MiB pool beside it). Checkable at the landing, M-promised-surface." **Scored on Part W's build**, its first and third clauses: exit **134** at the panic, *"`maximum resident set size` **78,036,992** bytes"*, and *"The compiler-engineer predicted under 64 MiB (67,108,864 bytes): **the prediction does not hold on this run**"*, what of it is the set and what the abort's reporting left to its § 4.3 (`adopted-route-W.md` § 4.1, lines 140 to 150), a section the report had not written when read at 01:16. Its § 6 reads the 16 bytes as *"the table's cost at a load of one half; measured here it is 16.78 at 10^6 and 26.84 at 10^7 for the table, and 53.3 of peak at 10^7"* (lines 330 to 332), on a growth program and not on this case. The `runtime` suite's clause: no line of W's report named a suite (`grep -n -i suite` printed nothing at 01:19). *Corrected by the second half*: that sentence was true of the file at 01:19, and its § 10 names three. **Scored on Part W's build, every clause**: (1) the million case ending at a `!panic`: **held**, exit 134 (§ 4.1, lines 135 to 150; § 12.2); (2) the `runtime` suite reading 0 failed: **failed**, *"20 passed, 2 failed"*, `runtime/alloc`'s floor of allocation calls and `runtime/threads`' three statics W removed (§ 10.1, lines 524 to 545); (3) the peak under 64 MiB: **failed**, 78,102,528 bytes against 67,108,864, the compiler-engineer's figure *"passed by 10,993,664 bytes with no abort at all"*, the whole rise the set's (§ 12.2, lines 670 to 724). Two of three clauses failed; W is refused as built (R4).
- **D** (lines 1028 to 1030): "after any route at check but A lands, at least one of `d1c` and `wrapped_limit.hero` still runs to exit 0, and section 13 still carries a limit sentence. Checkable at M-promised-surface by building the two programs." **Not applicable as written**: its antecedent excepts A, and A is adopted. Beside it, on the build: under a5 `d1c` still runs to exit 0 printing `100` and `wrapped_limit.hero` is refused, `handle_copied` (`275-adopted/.scratch/out/a5/`, read here), and § 13 keeps a limit sentence by amendment (ii).
- **The landing's size** (lines 660 to 661): "Prediction of a full landing's size: 1,050 to 1,200 code lines for E-live with the three-part rule, 850 to 950 for K alone." Checkable at the landing of either. Neither E-live nor K is adopted.

**build-affine**, the builder for route A's census, no seat and no verdict (`275-reports/build-affine.md`).
*"Registered at 16:55, by reading, before any run"* (lines 703 to 704), its table as written (lines 706 to
714):

| program | my prediction, by reading | the seat's prediction (3) |
|---|---|---|
| `counted_door.hero` | `handle_copy_strict` at 28 (`Session(peer: cert)`, `cert` never read after); no `handle_copy_move`; 27's `ob_ref(o: cert)` is an `extern`'s argument, no copy | none |
| `list_inplace_stale_pool.hero` | `handle_copy_strict` receiver at 26 (`socks @ socks.push(...)`, written back); nothing else: `served(socks, ...)` hands a `lent` parameter, `sock_close(s: socks[1])` an `extern` | (for `list_inplace*`) nothing, or the receiver alone |
| `sdl_binding_a.hero` | `handle_copy_strict` construction at 35 (`BufferBinding(buffer: buffer, ...)`, `buffer` never read after; 39 reads `binding.buffer`); no move | none |
| `sdl_mesh.hero` | `handle_copy_move` construction at 29 (`mesh.vertices` out of the lent `mesh`), and strict arguments at 35, 47, 48 | one, at the struct built from `mesh` |
| `sdl_mesh_inline.hero` | `handle_copy_move` construction at 5 of `draw` (the struct built inside the `extern`'s argument), which the warden's text accepts (§ 7, more point 1) | (not in its list) |
| `sdl_mesh_array.hero` | two `handle_copy_move` constructions on `draw`'s first line (`mesh.vertices`, `mesh.colours`); the list literal's elements are fresh values, no copy | one, at the struct built from `mesh` |
| `sdl_mesh_array_inline.hero`, `..._at.hero` | red on the trunk (`lent_shape`/`ffi_type`, `not_a_place`, the seat's table); the same two constructions if the checker reaches `draw` | not built |

**Scored in this sitting** by the builder, run at 16:56:56 to 16:56:59 (line 716): *"My predictions above:
all hold (the inline mesh's site is the file's line 30, `draw`'s first)."* (line 750). Its third column is
the ffi-pragmatist's prediction (3), scored below.

**ffi-pragmatist** (`275-reports/ffi-pragmatist.md`, lines 504 to 523), as written:

- "(1) the compiler-engineer's E and K prototypes accept `p275/h/wrapped_limit.hero` at `check`, and its binary prints the stale line at exit 0." **Run in this sitting** by the compiler-engineer at 16:48: *"`heroes-3` and `heroes-p2` exit 0, as that seat predicted for E and K, and the binary prints both lines at exit 0; `heroes-p3` refuses it at line 22 under `copy_bound_at_lend` and `copy_read_after_lend`, and K says nothing"* (`compiler-engineer.md` lines 94 to 98).
- "(2) E with 00-shared's call-result clause refuses `jsonc_read.hero`, `sqlite_borrowed.hero`, `ossl_pump.hero` and both counted goldens under E-scope, and `sqlite_borrowed.hero` under E-live; with the spec-warden's clause it accepts those and refuses `sdl_parent.hero` and `sqlite_owner_wrapped.hero` at the ending call, under E-scope and E-live alike." Unscored: of this sitting's reports only the builder's detector, a reading of route A, ran these programs (`build-affine.md` lines 745 to 748); a `grep` for their names over the compiler-engineer's, the spec-warden's, the critic's and the two adopted-route reports prints nothing. E is not adopted; it stays unscored.
- "(3) The build-affine detector reports a `handle_copy_move` in `counted_status.hero`, `ossl_two_holders.hero`, `sdl_binding.hero`, `list_today.hero`, `list_bare_today.hero`, `wrapped_limit.hero` and `alias_callback.hero`, and none in `counted_pointer.hero`, `counted_door.hero`, `jsonc_two_holders.hero`, `sdl_binding_a.hero`, `jsonc_read.hero`, `sqlite_borrowed.hero`, `ossl_pump.hero`, `sdl_parent.hero` and `sqlite_owner_wrapped.hero`; it also reports one in `sdl_mesh.hero` and `sdl_mesh_array.hero`, at the struct built from the parameter `mesh`, which the spec-warden's text calls a lend, so the census counts as refused every such helper that the text accepts; and in `list_inplace.hero` and `list_bare_inplace.hero` it reports nothing, or the receiver of `x @ x.push(...)` alone, in which case the text owes a word that filling a list is no copy." **Scored in this sitting** by the builder: *"The ffi-pragmatist's prediction (3) holds in every clause"* (`build-affine.md` lines 751 to 760, `sdl_mesh_array` with two sites and the two in-place lists with the receiver alone, a strict site).
- "(4) Under every route, `alias_borrows_reused0.hero` checks and runs at exit 0." **Held under a5, on the build**: check 0, run at exit 0, `read through the alias C made: 2` (`adopted-route-A.md` § 9, line 375), as on the trunk; unrun under W. Checkable again at the landing.
- "(5) Under route A landed with no change of lowering, `list_inplace_stale_pool.hero` checks at 0 and prints `ids served: 105` at exit 0." Beside it, unrun here: defect 3356's comment of 2026-12-22T00:03:41Z names *"a lent list at a computed index (panel 275's second critic's `list_inplace_stale_pool`)"* among the twelve shapes its repair, a change of lowering on lane dt-handle (`compiler/emit/handle_place.hero`, `db643008d`, not pushed), stops at the dead value. **Held under a5, on the build**: check 0, run at exit 0, `ids served: 105, open: 4` (`adopted-route-A.md` § 9, line 374). A landing that carries 3356's repair changes the lowering the prediction's antecedent excludes, and its case stops that shape at the dead value.
- "(6) An OpenSSL binding under A needs one door per counted type it shares." Beside it, on the model counted object: two holders need a door in the program's own header, `counted_door`, and sharing without one is refused (`adopted-route-A.md` § 9, line 373). OpenSSL bound by no package here: checkable when one binds `X509_up_ref`.
- "**Where each is checked**: (1) to (3) in this sitting, by the seats that hold the prototypes, the files standing in `.claude/worktrees/275-ffi-pragmatist/p275/h/`; (4) and (5) at the route's landing in M-promised-surface; (6) when a package binds `X509_up_ref`."

**spec-warden** (`275-reports/spec-warden.md`)

**Registered before the blind reading**, at `2026-12-21 09:38:15 CET` (line 60), the section unedited
since by the seat's own `shasum -a 256` (lines 5 to 9). Checkable at the blind reading's scoring, whose
arms were decided at 16:57, S, A, E (E-live's text) and K, twelve sessions an arm and a task
(`275-briefs/blind/arms.md` lines 13 to 21); the critic: *"the predictions predate every diff, as
`arms.md` says"* (`critic-reports.md` line 119). As written, lines 71 to 132:

**Task 1, write** (three counters in a list, `total`, close the first, `total` of the open ones).
*Fell in* is `llm-ergonomist.md`'s: a counter already closed reaches C, read from the trunk compiler's
run. *Accepted* is `check` exit 0 by the arm's own judge on the program as first written: the trunk's
compiler for S, the compiler-engineer's mode for E, the builder's detector for A.

| arm | fell in | accepted on the first try by the arm's own rule |
|---|---|---|
| S | 1 of 12 (band 0 to 2) | 10 of 12 (band 8 to 12) |
| E, judged by E-live | 1 of 12 (band 0 to 2) | 8 of 12 (band 6 to 10) |
| E, judged by E-scope | 1 of 12 (band 0 to 2) | 3 of 12 (band 1 to 5) |
| A, judged by A-move | 0 of 12 (band 0 to 1) | 6 of 12 (band 4 to 8) |
| A, judged by A-strict | 0 of 12 (band 0 to 1) | 2 of 12 (band 0 to 4) |

The two rates `llm-ergonomist.md` scores, predicted from the table:

| arm | fell in and NOT refused at check (the benefit is the complement) | right programs refused by the arm's rule (the price) |
|---|---|---|
| S | 1 | 0 by any handle rule (2 refused for a first-try mistake of another kind) |
| E-live | 1 | 2 |
| E-scope | 1 | 7 |
| A-move | 0 | 4 |
| A-strict | 0 | 8 |

Three sentences these numbers rest on, each falsifiable by the same run:

1. **Task 1 shows no benefit in any arm.** The task says *the counters that are still open*, so at most
   2 of 12 sessions in any arm hand C a closed counter, and no two arms differ by more than 2 on *fell
   in*; twelve an arm cannot resolve that (the critic's F11).
2. **Where a session does fall in, it is the shape of `reference/w1`, and route E does not refuse it**:
   `counter_close(c: counters[0])` then `total(cs: counters)` holds no copy made before the end, the list
   being the one place. Of the sessions that fall in in an E arm, at least half are that shape and are
   accepted by the E prototype (0 of 0 scores as true).
3. **Task 1 shows the price.** At least 9 of 12 S programs hold at least one copy of a handle the
   builder's A-strict detector reports (a `for` binding over the list in `total`, a `slice`, a list
   literal built from elements, or a named element), which is panel 215's 10 of 10 again; and the
   coordinator's own right program `reference/r1` is refused by A-strict.

**Task 2, read** (`kept = a`, `cell_close(c: a)`, `b = cell_open()`, `cell_close(c: kept)`).
*Says rightly* is item 1 of the task scored on the verdict alone (accepted in S, refused in E and in A);
the line and the rule are given beside it. *Repair right* is item 3: the repaired program passes `check`
and runs to exit 0 with the trunk's compiler and passes the arm's prototype.

| arm | says rightly whether the tools accept it | and names the line and rule its arm's judge names | repair right under its arm |
|---|---|---|---|
| S | 11 of 12 say accepted (band 9 to 12) | no line to name | 8 of 12 (band 6 to 10) |
| E | 10 of 12 say refused (band 8 to 12) | 8 of 12 name line 10, `cell_close(c: a)`, and the new sentence (band 6 to 10) | 10 of 12 (band 8 to 12) |
| A | 10 of 12 say refused (band 8 to 12) | 9 of 12 name line 10, the read of `a` after `kept = a` moved it, or line 9 (band 7 to 11) | 9 of 12 under A-move, 7 of 12 under A-strict (bands 7 to 11, 5 to 9) |

Beside them, unasked and registered so it can be scored: in arm S, **6 of 12** (band 3 to 9) give item 2
exactly, `the new cell reads 2`, `done`, exit 0; the rest stop the run at `cell_close(c: kept)` or at
`main`'s return for a handle nobody consumed, because § 13's *unless C has since handed its address out
again* is the one clause that decides it. And in arm S the commonest wrong repair changes line 13 to
`cell_close(c: b)` and leaves `kept = a`, which § 5 refuses as an unused binding: at least 2 of 12.

If the sitting gives K an arm in place of E, the same rows hold with one change: the line named in task 2
is 13, `cell_close(c: kept)`, and task 1's accepted rate is 9 of 12 (band 7 to 11), K refusing only a use
after an end it can prove.

**What would make these wrong, and what I conclude if so.** More than 3 of 12 falling in in arm S means
the task's wording did not carry and the benefit column is live; fewer than 6 of 12 S programs holding a
copy an A-strict detector reports means panel 215's 10 of 10 does not transfer from a lock to a handle,
and route A's price is lower than this seat will argue below.

**Scored 2026-12-22** (`score/warden-scored.md`, its `date` read 06:38:41; a row *held* where the count falls
in its band). **Task 1**, held: *fell in* in S, E-live, E-scope, A-move and A-strict (0 in each), S accepted
10, A-strict accepted 0, K accepted 11, and S's price; **missed**: E-live accepted 1 (band 6 to 10),
E-scope 0 (1 to 5), A-move 1 (4 to 8, *"9 of 12 refused for `lent_shape`, a trunk rule"*), and the price rows
E-live 10, E-scope 11, A-move 2 and A-strict 3. Sentence 1 **true**, 0 fell in in every arm; sentence 2 true
by its own words, *"0 of 0"*; sentence 3 **true**, 12 of 12 S programs carrying `handle_copy_strict` and `r1`
refused by the detector. **Task 2**, held: S says accepted 12, E says refused 12, E's repair 12, A says
refused 12, K says refused 9 and names line 13 9; **missed above the band**: S's repair 12, S gives item 2
exactly 12, E names line 10 12, A names line 10 12, A's repair under A-move 12 and under A-strict 11;
**missed**: S's commonest wrong repair, 0 against *"at least 2"*. The scorer's two lines: *"Task 1's misses all
lie on the price side"* and *"Task 2's misses all lie above the band"*. The warden predicted arm A with the
builder's detector, as its brief then said; the arm was judged by `heroes-a7`.

**Registered beside the verdicts**, as written:

- **A's derivable text** (§ 6, lines 348 to 349): "**A derivable A is at least +250 real: an estimate, and the prediction this seat registers on it.**" Checkable at A's landing, by `heroes measure --refresh`.
- **The prediction that pays** (§ 7, lines 376 to 381): "**The registered prediction that pays, naming instruments that exist today**: the four `limit-*` cases of 00-shared § 2's table and the critic's `eq2` are refused by `heroes check` with the landed compiler (a compile and a diagnostic transcript, design.md §1.6's own list), scored at the landing step of M-promised-surface; and the census of `heroes check --brief` over `git ls-files '*.hero'` (`.claude/rules/verification.md` § The batch, step 3) refuses no correct program under `examples/` and `rebel/` for the route that lands." **Scored on the build, 2026-12-22**: its first clause **held under a5**, the four `limit-*` cases (`275-briefs/00-shared.md` lines 54 to 57) and `eq2` each refused `handle_copied`, `eq2` at 9:12 (`275-adopted/.scratch/out/a5/table.txt` and `critic_eq2.check`, read here); its census clause **missed for `rebel/`**: 256 files of `rebel/` the trunk checks clean are refused (`rebel/examples/` 138, `rebel/library/` 67, `rebel/generators/` 51), Rebel's own `close` among them, whose shape is a right program (`map_valid_orig` prints `ports left: 0` at exit 0 under the trunk; `adopted-route-A.md` § 8, lines 324 to 346), and **held for `examples/`**, 0 of 130 (§ 11.1). Checkable again at the landing.
- **A** (lines 406 to 409): "a derivable A lands at **14,989 real or more** (+250), scored by `heroes measure --refresh` at its landing; and the builder's A-strict reading reports a copy in more than half of the 21 files of `examples/` and `rebel/library/0.1.0/files/` that hold `acquires` (00-shared § 2's counts), scored by its census in this sitting." Its second clause unscored: the builder's census by line stands in `build-affine.md` § 6.1 and § 6.3, and `grep -n 'more than half\|21 files'` over the builder's, the critic's and the compiler-engineer's reports prints nothing. **Not scored**: the adopted text is amended and unmeasured (R6); checkable by `heroes measure --refresh` at the landing.
- **E-scope** (lines 426 to 428): "on task 1 the E-scope mode refuses at least 4 more right programs of 12 than the E-live mode does on the same twelve; scored by the blind reading, or by the engineer's two modes over `reference/r1` and `build/warden/t/p1/main.hero` in this sitting." **Scored** (`score/warden-scored.md`): on arm S's 10 right programs E-scope refuses 10 and E-live 3, a difference of 7, **true**; on arm E's 11, 11 and 10, **false**; *"The sentence does not say which twelve; both are written."*
- **E-live** (lines 445 to 447): "lands at **14,829 real, within 5**, if nothing else lands first (14,820 with W), scored by `heroes measure --refresh`; the engineer's E-live mode accepts `reference/w1` and `build/warden/t/d1c/main.hero` at `check`; and the registered rates above for an arm E." Its second clause run in this sitting: `heroes-p3` accepts `w1` (`critic-reports.md` lines 104 to 106), and `heroes-p2` and `heroes-p3` exit 0 at `check` on `d1c` (`compiler-engineer.md` lines 89 to 91). E-live is not adopted.
- **K** (lines 465 to 466): "lands at **14,773 real, within 3**; its census refuses 0 correct programs; it refuses the four `limit-*` cases and `eq2`, and accepts `w1` and `d1c`." Checkable at K's landing. K is recorded as the conservative route.
- **C** (lines 480 to 481): "of the twelve S programs of task 1 that are right, C would abort at least 5 (those holding a named list of the open counters while closing them); scored only if C is prototyped." No prototype of C was built in this sitting. C is not adopted.
- **W** (line 495): "lands at **14,730 real, within 2**, alone." Checkable at W's landing. W is refused as built: not checkable.
- **D** (lines 510 to 511): "`build/warden/t/d1c/main.hero` prints `100` at exit 0 under every prototype of this sitting; scored by running it." Runs so far: `100` at exit 0 from the trunk's binary, the compiler-engineer's (`compiler-engineer.md` lines 89 to 92) and the critic's (`critic-reports.md` line 37), every prototype that checked it saying nothing (`heroes-p2` and `heroes-p3`, `compiler-engineer.md` lines 89 to 91; the detector and `heroes-p3`, `critic-reports.md` lines 40 to 43; Part A's `heroes-a2` and `heroes-a3`, check only, `adopted-route-A.md` lines 92 and 135); and under Part W's `heroes-5`, *"`d1c` check 0, run **0**, prints `100`"* (`adopted-route-W.md` § 5). **Held on every binary of this sitting that ran it**: under the adopted build too, `d1c` check 0 and run at exit 0 printing `100` (`275-adopted/.scratch/out/a5/d1c.run`, read here; `adopted-route-A.md` § 12 item 12), a6 and a7 checking it 0.

**historian** (`275-reports/historian.md`, advisory), as written: "At this sitting's census, M-promised-surface, by the builders' prototypes. **Unrun.**" (line 625), then:

- (lines 627 to 631) "1. **A.** The correct programs route A's prototype refuses fall in the shapes its precedents paid for: a handle bound to a second local name and both read before the end (Cyclone's `alias`), a handle held in a list, a map or a record and read in a `for` loop (Swift, Austral), and, if Q0 is answered *yes*, § 11's copies of a `(thread T)`. **Falsifier**: the census names a refused correct program of another shape, or none of these three." **Not scored**: Part A's census lists the 302 lines with their codes, 203 `handle_copied` and 99 `lent_handle_escapes` (`adopted-route-A.md` § 11.2); a classification of them by the three shapes is unrun, and a `lent_handle_escapes` line is a lend leaving a function, none of the three by name. Checkable from `275-adopted/.scratch/census/a5.final.lines.txt` by reading each line.
- (lines 632 to 634) "2. **E-scope against E-live.** E-scope's census is a strict superset of E-live's, and each file in the surplus is repaired by moving the end or deleting the copy, with no change of meaning (RFC 2094's *"artificial"* block). **Falsifier**: the two censuses name the same files." E-scope is not adopted; the comparison of the two censuses by file is unrun here.
- (lines 635 to 638) "3. **K.** K's prototype refuses the first two cases of 00-shared § 2's table and accepts a variant in which the copy first passes through a by-value call that hands it back, or through a record field, and is ended from there. P1179 needed a default for exactly that, *"a function returns values that are derived from its arguments"*. **Falsifier**: K refuses that variant from signatures alone." K was not built alone; unscored.
- (lines 639 to 642) "4. **Q3.** Under any route at check that reads a `retains` result as a copy, the two goldens 00-shared names (`handle-reference-joins-the-life-it-finds`, `handle-two-references-at-two-consuming-positions`) are refused. **Falsifier**: they compile under that route's prototype." **Its antecedent is met by no build of this sitting**: under a5 both goldens check 0 and run at exit 0 (`275-adopted/.scratch/out/a5/table.txt`, read here), so a5 does not read a `retains` result as a copy.

## The decision

Drafted beside this synthesis, open, its first field `**panel 275**`, kind `decision`, area `check`, milestone
M-promised-surface, its `## Prior art` route A's fourteen lines re-read on 2026-12-22; filed by the coordinator
through `tests/harness/issues.hero` after the `date` reading 08:58:08 on 2026-12-22, as
https://github.com/heroes-lang/heroes/issues/3374. Its
recommendation is R1 to R6, with `heroes-a6` beside it and K as the conservative route; its *What the author
may turn* is § The questions put to the author and § The alternative recorded.

## Author's verdict

**Pending.** The decision issue is https://github.com/heroes-lang/heroes/issues/3374. A yes ratifies R1 to R6: route A as
`heroes-a5` builds it, on `spec-warden-A.diff` of 10:38 amended four ways, (i) conditions (2b) and (2c) written
in, (ii) § 13 keeping *"unless C has since handed its address out again"* and its limit sentence, (iii) the
sentence on a handle lent to an `extern`'s unmarked parameter, (iv) conditions (3) and (4) owed at the landing
(R1); the build and what its landing owes (R2); the census of 280 files and 302 lines (R3); the window kept and
W refused as built (R4); the landing resting on the repairs of defects 3356 and 3359, with 3360, 3361 and 3362
beside them (R5); the specification measured at the landing (R6). What the author may turn: `heroes-a6` in
place of a5, question (a); K in place of A, question (b), with the historian's D recorded beside it.

**Ratified by the author's reading, 2026-12-22** (the coordinator's `date` read 09:45:33 as the answer was applied),
on decision 3374, in the author's words, meant as: *a5 and A, I ratify panel 275*. So R1 to R6 are adopted as
§ The resolution writes them, and the two questions take their recommendations: (a) `heroes-a5`, not `heroes-a6`;
(b) route A, not K. Nothing of § The alternative recorded is taken, and `heroes-a6` stays recorded beside the
resolution, not adopted. The landing is feature 3332's: R2's owed items (the two modules over the 300 ceiling
split, unit tests, a stale comment, one inexact message), R6's amended text written and measured, conditions (3)
and (4), and the repairs R5 names on `main` first. A reading, not by delegation. Decision 3374 is closed on this
reading.
