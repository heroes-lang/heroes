## Amendment of 2026-11-30: R23 as built, every veto read once more

**Resolution adopted: provisional — author ratification pending.** **Route (b'') is adopted for the main question (R24),
on the tree push 4 carries: on `lane-push4` at `8530af2de` every seat's veto is lifted, each with what stays unmeasured
said, and no row stands on a finding against the route.** Read on R23's fifteen items as the lanes built them since the
second amendment's draft (lanes r23-goldens, spec2, route-sig2's landing, fakestack, ci13win, winsan, sighold, sigjudge,
push2, push3, twofibres, winemit, r23measure, statics, pin2870, note2242 and widedirect) and on the CI's runs of push 2
(`b6e6d241e`, run 46373339147) and push 3 (`452ff4766`, run 46476903666). **On `main` as it stands (`02accc86d`: push
3's `452ff4766`, which is `origin/main`, and three local commits, SITE's 270c and two records) one row does not hold**:
lane r23measure found the thunk's frame below the stack, one past the alternation's deepest, for a callback whose C type
passes arguments in memory, at 5 of the 8 arm64 builds (R23 item 9), the compiler-engineer's class, the last clause of
c1 as § 9 has stated it since push 3, and the runtime's own words at those builds; lane widedirect's `aaed22e19` repairs
it, on its lane and `lane-push4`, not on `main`. **So, as the sitting's second amendment read a repair that had not
landed (R21, lane route-sig2's), R24 takes effect on `main` when push 4's merge of lane widedirect, `96946a249`, is an
ancestor of `origin/main`**, its CI the verdict listed below; until then R14 stands on `main`. Beside the vetoes this
reading finds: **c1 landed in § 9 at push 3 before two of the four items R23 item 1 made its condition** (R27); the
thunk kept where a callback's stacked bytes cannot be counted, R15 unmeasured there (R26); R17's property held by no
case since its pins dropped the count (R28); and three Darwin jobs of push 3's CI that never ran (no runner). CLAUDE.md
§ 4 and § Precedence bind this amendment as they bound the sitting and its two amendments: what lifts every seat's veto
is adopted, or nothing is, and a veto lifted by a condition is lifted only with that condition built.

Drafted 2026-11-30 from 22:59 (`date`: 23:09 at the first write) by the critic and the synthesis's clerk, from the
coordinator's brief (`.claude/worktrees/rebel-scratch/coord/amend3-brief.md`), having read whole the second amendment's
draft (`docs/panel/263-reports/synthesis-amendment-2-draft.md`, R14 to R23) and lane r23measure's report
(`docs/panel/263-reports/r23-runs.md`); every closing of `coord/closing/` written since 2026-11-29 22:00 (`ls -lt`:
`widedirect`, `d-lane-statics-1` and `-2`, `d-lane-closeprep-1`, `d-lane-ci14-triage-1` to `-3`, `d-lane-cposix-1`,
`d-lane-fakestack-1` to `-3`, `d-lane-spec2-1`, `d-lane-sigjudge-1` and `-2`, `d-lane-sighold-1` and `-2`, `cposix2`,
`bppwin2`, `fakestack`, `d-lane-ci13-triage-1` to `-3`, `d-lane-route-sig2-1`, `route-sig2-walks`,
`d-lane-route-sig-1`); the open drafts `d-lane-statics-3`, `d-lane-route-sig2-2` and the closed-form
`d-lane-r23-goldens-1` (`coord/issues/`); the bodies of steps 242a, 245a, 245b, 243c and 253a and `git log -p` of
`spec/heroes-spec.md`; lane widedirect's notes and cost files (`.claude/worktrees/lane-widedirect-scratch/`); the
comment over `HERO_CB_FOLD` in push 4's `runtime/heroes_runtime.h`; the coordinator's log (`coord/agents-live.md`) from
2026-11-29 17:49 on; `coord/before-tag.md`, `coord/before-push2.md` and `coord/close/close-issues.md`; and the CI's logs
under `.claude/worktrees/rebel-scratch/logs/ci14/` (push 2) and `ci15/` (push 3). Lane r23-goldens' scratch no longer
stands; its items are read from the commits 245a to 245c on `main`. **What it ran, and nothing else**: `git` reads
(`log`, `show`, `diff --stat`, `ls-tree`, `merge-base --is-ancestor`) on this checkout; `gh issue view` of decision 2902
and defect 2913 (both `OPEN`, read at 23:06); `gh run view` of runs 46373339147, 46476903666, 46373339121 and
46476903584 (their conclusions) and of 46476903666's jobs; `grep`, `sed` and `awk` over files and logs; `date`. No
sub-agent, no build or run of any program, no paid run, no commit, push or GitHub write. **Every program outcome below
is a lane's, the CI's or an earlier reading's, cited**; a fact no document holds is written *unmeasured*. **Said,
against CLAUDE.md § Hard stops**: one listing of `.claude/worktrees/` (32 KB) was saved by the session's harness, not by
a command of this clerk, at
`/Users/joseph/.claude/projects/-Users-joseph-Temp-heroes-heroes-lang/9d1670cb-db5d-4975-9d5b-1db104217e45/tool-results/bww6m8n0z.txt`,
outside the repository's root; left where the harness put it, nothing else written there.

### The ground: which tree each reading stands on

- **Push 2**, `main` `b6e6d241e` (pushed 08:24): lanes r23-goldens (245a to 245c), spec2 (242a, 242b; c1 out again at
  248a), route-sig2 (240a to 240g: `60344f5f1` is an ancestor of `b6e6d241e` and not of `a1d66991d`), fakestack's 243a,
  ci13win, winsan, sighold. **Its CI, run 46373339147, `failure`**: every red named in its logs (38 `FAIL` lines, 32
  distinct, in fourteen of the fifteen failed jobs' logs, read here; the fifteenth, Windows' `emission 1/2`, holds a
  failed fetch, not its log) is one lane ci14-triage assigned, and each was repaired in push 3 (the room's counts by
  243c, the watchdogs by 249a, 249f and 251b, the transcribed 2919 twin by 250a, the two fibres by 251a, Windows'
  handler case skipped by 252b, Windows' emissions by 252a). Deploy site 46373339121 `success`.
- **Push 3**, `main` `452ff4766` (pushed 18:46): fakestack's 243b and 243c, sigjudge (249a to 249f), push3 (250a to
  250d; **253a, c1 back in § 9**; 253b), twofibres (251a, 251b), winemit (252a to 252c). **Its CI, run 46476903666,
  `failure`**: 41 green, 9 red, 3 never run; the reds four kinds, the skip count (254b), `runtime/threads` (254a), the
  raw-installed watchdog hung at `--sanitize` in both Linux legs (254c), the mutual recursion's pin at Linux x86-64
  `-O0` (256a); **the three never acquired a runner** (`gh run view --json jobs`, read here): `Darwin arm64` (the build
  job, whose twins on the other legs ran the net's own tests, red there on 254b's count), `the net 3 of 9 (run 3/4,
  probe)` and `the net 6 of 9 (determinism 2/2, corpus)`, so a quarter of the `run` cases has no Darwin verdict on push
  3's tree. Deploy site 46476903584 `success`: § 9's c1 is published.
- **Lane r23measure's trees**, `98566c1ff` and `cc85d151e`, both ancestors of `main` (push 3's).
- **Push 4**, `lane-push4` at **`8530af2de`**, not pushed (the log, 22:59: waiting on SITE's head, site paths alone):
  statics (254a to 254c, merge `255d96263`), pin2870 (256a, merge `9343cfe81`; 257a), note2242 (258a), widedirect (255a
  `aaed22e19`, 255b `5b6cbffe5`, merge `96946a249`, re-blessed at 257b). `git diff --stat main lane-push4 -- spec
  runtime selfhost/emit` (run here): `spec/` unmoved; the runtime's moves `cbstack.c`, `heroes_runtime.h`, the two guard
  headers, `unwind.c` and `rebind_decode.c`. Lane widedirect's gate was cut by the author's word of 21:52 to the
  fixpoint, its own tests, its cases, R15's watch after the repair and the bless: in Linux arm64 it ran `fixedbugs-2913`
  (15 passed) and the watch, not the callback family's other forms, which push 4's CI is the first to run there on its
  stub.

### R23, item by item

| item | what stands, the commit and the runs | verdict |
|---|---|---|
| **1. c1 in § 9, `spec-w1` and R16's sentence in § 13** | w1 (*"and a stack this runtime gave them"*) and R16's sentence (*"and one C suspends inside a call it made and resumes on another thread aborts there, saying so"*) in line 438 since 242a `ec8af32bf` (push 2); c1 out at 248a, **back at 253a `98566c1ff`** (push 3), line 341 (all three read here on `main`); real 14,489 to 14,517 (+28), vendored 11,018 to 11,041, the ledger's row 11041, `spec` 38/0 and `records` 32/0 (253a's body); the site published by Deploy site 46476903584. **Its condition**, *"c1 lands only with items 2, 5, 8 and 9 below and the CI's native x86-64 verdict"* (restated in `coord/before-push2.md`): 253a's body names item 8 alone; items 5 and 9 were read by lane r23measure at 19:47, an hour after push 3, and item 9 read **unmet** | **stands as text; landed out of its order** (R27) |
| **2. E's golden** | 245a `648026bd5`: `fixedbugs-2913-a-callback-c-suspends-on-one-thread-and-resumes-on-another-is-refused` and `...-a-callback-holding-values-c-suspends-...-is-refused`, `hero_cb_moved`'s words, exit 134, the four builds on both arm64 platforms (14 of 14 `run fixedbugs-2913`); skipped on Windows by name (245a, 245c); in no `FAIL` line of push 2's or push 3's CI (`grep` of the failed jobs' logs; a green job prints none), the skip list naming them for Windows alone | **stands** |
| **3. `d-lane-cposix-2`** | repaired at 243b `e37801bd0` (`cposix2.md`): a jump leaving the innermost handler the record holds leaves the handlers nested past it too; the cause measured first (`depth 0 lost 29`); the draft's third shape at both sanitized builds in Linux arm64, 2 of 60 refused before, **60 of 60 right after**, and 10 of 10 each again at 243c's tree; new case `fixedbugs-a-jump-out-of-handlers-nested-past-the-record-ends-them-all` (12 of 12 at the four builds, before refused 12 of 12); on `main` since push 3, its two cases in no `FAIL` line of push 3's CI (one run a build). The ten-run count is the lane's tree's, before push 3's later runtime steps (249a to 251b) | **stands** |
| **4. lane route-sig2 merged with its gate** | 240a to 240g on `main` since push 2; `d-lane-route-sig-1` (240a `cdc4a29f1`: 0 of 48 right before, 58 of 58 after, this Mac, every form) and `d-lane-route-sig2-1` (240d, 240e: the `-O3` link) in closed form, unfiled; its cases at the four builds: the four threads' `--sanitize` SEGV in Linux arm64 (`d-lane-route-sig2-3`) repaired by 243a `820d6eb2c` (10 of 10 at both sanitized builds, `fakestack.md`), the Guard Malloc refusals on Darwin (`d-lane-fakestack-2`) by 249a `8b602fbb5` (30 of 30), the Windows header case skipped by 252b; `special` 16/0 on this Mac at the lane's gate and on push 3's CI in the Darwin, Linux arm64 and Linux x86-64 logs (read here: the `-O3` check and the walks' check among the 16) | **stands** |
| **5. `d-lane-winfibre-1`'s reproducer on the box** | lane r23measure, clang 20.1.8: `-O0` 1,089 (`98566c1ff`) and 1,092 (`cc85d151e`) by median against **692**; `-O2` **2,543.5** and **2,549.5** by median over 20 rounds a tip, the trunk at `3dd4206de` beside it in the same rounds 2,547 and 2,545.5, not told apart (Mann-Whitney p 0.24 and 0.09); `n` 2,000 and 640 right at every binary | **stands by R25's reading**; by the letter's bare 2,546, `-O2` falls 2.5 short in one session of two |
| **6. R19's count** | lane r23measure at `cc85d151e`: this Mac, the 14 `watchdog` cases 20 of 20 at the four builds and under Guard Malloc; Linux arm64, the 12 that run there 20 of 20 at the four builds, the two Boost cases skipped (no `boost_context` in the image) and judged by their transcribed twins; at `98566c1ff` R19's own case read 18 of 20 at Linux `--sanitize -O0`, the case header's race, repaired by 251b `9fc660c96` (`d-lane-cposix-1`) | **stands** at `cc85d151e`; push 4's runtime moves (254a, 255a) unmeasured on the count, one run a build on push 4's CI |
| **7. R17 built and measured** | 243c `6a3c2eed6` (`bppwin2.md`): a runtime stack holds `here − lo` to the byte, never under 64 KiB; **the box's nested twin 30 of 30 at `-O2` with one count** (1,791 callbacks, 2 stacks; before R17 30 of 30 at 1,919, 1 stack, the draft's 1 in 30 not met in that sample), **under clang 23.1.1, the CI's 20.1.8 unrun for it**; in Linux arm64 the nested case takes its own stack at `-O0` and `-O2` under 8 and 16 MiB; the room's form 22 of 22 under both limits there, 22 here, the box's four builds right. **The band after R17**, read off lane r23measure's control on push 3 (`alt`): this Mac 5,460 / 1,488 / 4,094 / 1,076, Linux arm64 5,460 / 1,637 / 4,094 / 1,169, against the base's 3,274 / 778 / 2,044 / 677 and 3,275 / 817 / 2,337 / 707 (`critic-win.md` § 6.1); the box's `walt` 2,729 / 1,169 / 2,338 / 909, lane bpp-win's route to the level, the base 2,728 / 743 / 2,333 / 627: **no build shallower than the base**. **Unmeasured since R17**: the smallest rooms (`n` 0, `n` 1), `held.hero`'s and `hmc`'s sizes, the POSIX twin's 240 runs. The room's cases pinned by the abort's words without the count (R28) | **stands, with what stays unmeasured said**; `d-lane-bpp-win-2` closed form |
| **8. D on the CI's native Linux x86-64 at `-O2`** | 245a's case `fixedbugs-2913-a-callback-calling-a-helper-that-recurses-past-a-coroutines-malloc-stack-is-told-with-nothing-written-below` (n 100,000; `stack exhausted in <case>.walk` plain, ASan's `stack-overflow` sanitized, 0 bytes below); push 2's three Linux x86-64 run shards, **1,287 passed and 7 failed, D in no `FAIL` line and in no `SKIP` line** (433+2, 426+1, 428+4, `grep` of jobs 141695159957, 141695160334, 141695159831, Ubuntu clang 21.1.8, `ubuntu-26.04`), at the four builds the leg runs (its `FAIL` lines name `-O0` and `--sanitize`); push 3's shard 1 red on 2870 and the raw-installed watchdog alone, shards 2 and 3 green | **stands** |
| **9. R15's owed runs** | **Windows x86-64**: met at the four builds, lane r23measure on the box, `walt` one past told every run, every word below C's own, each named by the lane's own watchpoint debugger (`wwatch.c`), and the wide signature (`waltw`, an aligned block) the same; **the wide signature on arm64**: on push 3's tree the thunk's frame below at **5 of 8** (this Mac `-O0`, `--sanitize -O2`, `--sanitize -O0`; Linux `-O2`, `--sanitize -O2`), the lowest word the thunk's at four of them; **after lane widedirect** (255a, its tree from `452ff4766`): nothing below but C's own frames at the eight builds, each word named, deeper at each (this Mac 1,022 / 527 / 480 / 226 to 1,488 / 818 / 545 / 272, Linux 1,023 / 542 / 743 / 258 to 1,488 / 853 / 908 / 320); Linux `--sanitize -O2` one past (`n` 909) right, exit 0, with C's own 8 bytes below under its sanitizer, untold, and told from `n` 959 (R25); the `--sanitize -O0` ends ASan's report (R25); **native x86-64**: the words one past **unrun** (no machine; the CI's leg names no word); System V's direct path built and read by its disassembly only (`leaq hero_cbd(%rip), %r11; jmp hero_cb_enter_s`), first run natively by push 4's CI | **stands on push 4's tree for every shape the fold counts; on `main` it does not** (5 of 8); native x86-64 unrun; the kept shapes unmeasured (R26) |
| **10. R13 item 8, the compiler not slowed** | **no report names such a run** (searched: the log from 2026-11-29 17:49 on, and every closing above, for `latency` and `compare`); the close's `compare --clock all` against `m-package-manager`'s compiler (`/step` § 5; `coord/close/close-issues.md`'s item 6) will judge the milestone whole, not the route apart; the eleven examples declaring `hero_thread_spawn`: untimed | **unrun** |
| **11. R13 item 10's notes** | 245b `720653723`: `runtime/parts/thread.c`'s note stale and rewritten (x86-64 and Windows switch since 221p), `callback_guard.hero:28-30` and its correction said underneath, the heads of `callback_door.hero` and `thunk_text.hero` no longer a prototype's; comments only | **stands** |
| **12. `held.hero`'s golden** | 245a: `fixedbugs-2913-coroutines-c-never-resumes-each-holding-a-suspended-callback-end-at-the-rooms-bound-naming-the-stacks`, 300 coroutines of 4 MiB each, `.expected` read here: *"... while 255 callbacks C called have not returned, 255 stacks this runtime gave callbacks holding"*, at the four builds; skipped on Windows; in no `FAIL` line of push 2's or push 3's CI | **stands** |
| **13. R18's counts** | **the integrated tree's is the author's question before the tag** (`coord/before-tag.md`). Beside it, held by lane widedirect's files and by nobody's report till now (`.claude/worktrees/lane-widedirect-scratch/ox/cost/`, `notes.md` at 22:36): lane wincost's instrument (`mcount.py`, lldb) over `wcost.hero` at `-O2` on this Mac, **481 on push 3's tree** (48,101 and 96,200) **and 486 on lane widedirect's** (48,601 and 97,200); the wide signature 732 (the thunk) and 700 (the trampoline). Against lane wincost's base of 209 on `main` `991f06a12` (the second amendment's R18) that would read **+272 and +277**, an inference across two lanes' runs, the base not run again beside them; lane costcut's 453 on `00d608c30` is 28 under push 3's 481. Linux arm64, Windows and Linux x86-64 on the integrated tree: **unmeasured** | **open, the author's** |
| **14. decision 2902's `## Prior art`** | written when the route is ratified, the historian's pages re-read then (`.claude/rules/records.md` § And the record says whose idea it was) | **owed then** |
| **15. the integrated tree's verdict** | run 46309685007 read by lane ci13-triage; push 2's and push 3's runs above, every red assigned and repaired by push 4 at the latest; **push 4's run: pending**, the cases it reads per veto listed at the end | **pending** |

### Each seat's veto, read once more

**The ffi-pragmatist.** Its veto of (b) as stated, on `csh.hero`; its class, a correct program refused.

| what | the runs, and the tree | verdict |
|---|---|---|
| **`csh.hero` and `cshv.hero`** | lifted at the second amendment on both arm64 platforms and x86-64's plain levels, emulated; **x86-64's sanitized builds, then *"unrun anywhere"***, now run natively: the two `fixedbugs-2913-shared-stack-coroutines-...` cases in no `FAIL` line of push 2's or push 3's Linux x86-64 run shards, whose `FAIL` lines name `--sanitize` builds of other cases | **lifted** |
| **the band and a single callback's room** | item 7: no build shallower than the base at the eight arm64 builds and the box's four on push 3's tree, R17 in it; this Mac's `--sanitize -O0` reads 1,076 where lane cposix's tree read 1,091, deeper than the base's 677, its end moved to ASan's report (R25); the rooms since R17 unmeasured | **lifted**; the rooms owed (R29) |
| **`main`'s own fibre loss on Windows** (`d-lane-winfibre-1`) | item 5 | **lifted, by R25's reading** |
| **E, a callback resumed on another thread** | told (R16); the sentence in § 13 (item 1) and its golden (item 2) | **lifted** |
| **the held stacks** | callbacks C leaves by a jump or `setcontext` given back (221t, 221w, 221x, the second amendment); callbacks suspended for good told at the room's bound in the stacks' words, w1 in § 13 (item 1) and `held.hero`'s golden (item 12): the price the seat accepted under w1 | **lifted, its condition built** |
| **the never-allocating watchdog** (R19) | item 6 | **lifted** |
| **`d-lane-cposix-2`** | item 3 | **lifted** |
| **`d-lane-route-sig-1`** | item 4 | **lifted** |
| **found since: the watchdogs under Linux's sanitizer** (`d-lane-statics-2`, `-3`) | push 3's CI hung the raw-installed watchdog at `--sanitize` on both Linux legs; lane statics measured a livelock, a jump off the alternate stack 63 µs a jump against C alone's 48 under the same sanitizer, 33 µs on the thread's own stack against C's 0.8; 254c gives the case's alarm 1 ms under Linux's sanitizer, as its two siblings'; the runtime's share drafted apart, `adjacent` | **not the seat's class** (R28); the base's own edge unmeasured |
| **panel 264's R3's known cost** | R20, unchanged | **not this sitting's veto**; the author's |

**The compiler-engineer.** Its one veto is of (c1), the route, which nothing here touches: **untouched**. Its class,
bytes below a stack in a shape the route claims, and its seven conditions on (b), held to (b''):

| what | the runs, and the tree | verdict |
|---|---|---|
| **bytes the runtime writes below a stack** | lifted on both arm64 platforms (the second amendment); **Linux x86-64, native**: the four bytes-below cases (`fixedbugs-2913-a-callback-recursing-past-a-coroutines-malloc-stack-...`, `...-in-a-static-array-...`, `...-within-a-coroutines-malloc-stack-returns-right-...`, `fixedbugs-2870-...-on-a-spawned-thread-aborts`, the second amendment's list) in no `FAIL` line of push 2's or push 3's run shards at the leg's four builds; **Windows**: the canary skipped (245c), the box's `walt` and `waltw` nothing of the runtime's below at the four builds (item 9) | **lifted on the four platforms** |
| **D** | item 8 | **lifted** |
| **one past the alternation's deepest, R15** | item 9: a callback whose arguments all travel in registers met at the eight arm64 builds since 234a, again on push 3 (`alt`: 0 or C's `c_again_` below, the `--sanitize -O0` end ASan's); **a callback C passes arguments in memory**: met at the eight on push 4's tree, **unmet on `main`** (5 of 8); Windows met; native x86-64 unrun; the shapes whose stacked bytes cannot be counted keep the thunk, unmeasured (R26) | **lifted on push 4's tree; STANDING on `main` until push 4 lands** |
| **(1) the spawn doors run in place** | every gate's fixpoint since; lane widedirect's: stage 2 and stage 3, selfhost's C 42,609,016 bytes equal by `cmp`, `sources 22b32eb555af6278` | **lifted** |
| **(2) CFI on every switch, and panel 258's R2 across the stacks** | POSIX as the second amendment read it; on Windows lane winsan's 246a (a C jump over a nested callback clears its frames on the caller's runtime stack for the sanitizer) and 246b (the abort's walk crosses the stub and a door's return, frame by frame), each with new cases; panel 258's Windows arm still its open item | **lifted on POSIX**; on Windows as panel 258's text gives |
| **(3) the signal-guard cases** | every red of the family on push 2's and push 3's CI is named above and repaired by push 4 at the latest; the lanes' gates passed the family's forms narrowed (fakestack, sigjudge, push3 515/0 here and 484/0 in Linux arm64, twofibres, statics, widedirect here) | **lifted on the lanes' trees; push 4's CI the integrated verdict** |
| **(4), (5) the sanitizer's fibre annotations** | 243a gives a jump's landing stack its own fake stack back and destroys the abandoned (the CI's `0x59` SEGV gone: 10 of 10 at both sanitized builds in Linux arm64); 249d copies the move's record before the mask is given back (4 of 30 SEGV to 30 of 30) | **lifted** |
| **(6) a bound on held stacks, its words** | built; `held.hero`'s golden names the stacks (item 12) | **lifted** |
| **(7) the cost** | R18; item 13 | **the author's**, by the author's word no soundness veto |

**The spec-warden.** Its veto as cast: *"any route that leaves a callback's stack unguarded while § 9 stays unmoved"*.

| what | the runs, and the tree | verdict |
|---|---|---|
| **its letter** | c1 in § 9 (line 341), w1 and R16's sentence in § 13 (line 438), read here on `main` | **lifted**, c1 landed out of its order (R27) |
| **its ground, P4's clause** | unchanged since the second amendment | **met** |
| **c1's *"C that a callback calls runs on the stack C called the callback on"*** | unchanged; and for a callback with arguments in memory the stub now copies them from C's stack pointer (255a) | **met where run** |
| ***"running out of stack aborts"*** | arm64 as before; native Linux x86-64 by D and the bytes-below cases on the CI (items 8, 9); Windows on the box | **met on the four platforms** |
| ***"where running out is C's"*** | on push 4's tree at the eight arm64 builds for every shape the fold counts, and on Windows; **on `main` false for a callback with arguments in memory at 5 of the 8 arm64 builds**, where the lowest words below were the thunk's while the runtime said *"C's own frames had already run past it"* (lane r23measure: this Mac `-O0`, the words at K 8 to 144 the thunk's); x86-64 unnamed; the kept shapes unmeasured (R26) | **met on push 4's tree where counted**; on `main` not |
| **the counts** | real 14,517, vendored 11,041, measured at 253a by `heroes measure --refresh` (its body) | **lifted** |

**The historian** (advisory): unmoved.

**So, per seat.** On push 4's tree: the ffi-pragmatist's veto and class lifted; the compiler-engineer's (c1) veto
untouched and its class lifted, the kept shapes and native x86-64's words unmeasured; the spec-warden's veto lifted by
its letter and its ground met where run. On `main` as it stands: one row of the compiler-engineer's class, and with it
c1's last clause, does not hold, and push 4 is what lifts it. **No row stands on a finding no named build lifts.**

### What this amendment adopts

- **R24**, the route adopted, on push 4's tree; its effect on `main` at push 4.
- **R25** to **R28**, the readings and rulings below, each in its own paragraph.
- **R29**, what is owed before the tag.
- **R10 to R13 stand** as R15 to R22 amended them, and R1 to R8 as the first amendment left them; **R14 is superseded by
  R24** from the moment R24 takes effect on `main`.

### R24: route (b'') adopted for the main question

**Adopted, provisional**: for decision 2902's question (a callback C calls on a stack C allocated, recursing past it),
**route (b'')** as push 4 lands it: a callback C calls runs on a stack of the runtime's own, sized as the room C's stack
had left at the entry (R17), C's own calls from it run on the stack C called it on (c1), entered through the trampoline
wherever the callback's C type lets its stacked bytes be counted (234a, 255a) and through the thunk elsewhere (R26); the
held stacks counted against the room, told at 1 GiB (w1); a callback resumed on another thread told (R16); every walk of
its lists bounded (240c). **Why**: every seat's veto is lifted on that tree, each by the commit and the runs named
above, and nothing still open is a finding against the route: what is not lifted by a run is unmeasured, said, and R29
owes it before the tag, whose clean list (CLAUDE.md § Verification) holds any `blocking` defect those runs file.

**When it takes effect on `main`**: when `96946a249`, push 4's merge of lane widedirect, is an ancestor of
`origin/main`. Until then R14 stands on `main`, as the sitting's R21 held `d-lane-route-sig-1` standing on `main` while
its repair stood on a lane. **If push 4's run reads red on a case listed below under a seat**, that seat's row reopens
and R24 is suspended for it, until the red is repaired or shown not the route's by its own count, as R14 read the CI's
run; **if push 4 lands without lane widedirect**, R27's rule holds and R24 waits.

**What the author ratifies, a reading** (CLAUDE.md § 4):

1. **The route**, R1 to R13 as R15 to R22 amended them, and R24 to R29.
2. **Its three texts, on `main` since push 2 and push 3**, each beside its rival: c1 (the rival c2, the first
   amendment's); w1 (the rival w1b, the warden's own condition's text, R22); R16's sentence (the rival the critic's *"a
   function of the program C calls back, or resumes, on a thread the program did not start aborts, saying so"*).
3. **The rulings the second amendment left to the author**: R17 (its conservative pin, and 243c's pin without the count,
   which is neither: R28); R18's reach, four platforms (the letter: this Mac alone); R20, panel 264's R3's known cost,
   kept (the recommendation and its reason unchanged); R22, w1 over w1b.
4. **This amendment's own**: R25's three readings, R26's account of the kept shapes, R27's account of c1's landing,
   R28's classes.

**The costs a robust reading accepts, said each once**:

- **The thunk, kept where a callback's stacked bytes cannot be counted** (R26): R15 unmeasured there, by inference unmet
  at some builds; and c1's last clause unmeasured with it.
- **The `--sanitize -O0` ends told by AddressSanitizer's own words**: one past the deepest, ASan's report of a stack
  overflow on a stack of the runtime's, nothing below C's stack, the runtime's words not said (this Mac's `alt` on push
  3, *"in `hero_cb_held_open`"* at `98566c1ff`, then *"in `hero_fiber_finish`"* at `cc85d151e`; Linux arm64's `altw`,
  *"in `hero_fiber_finish`"* then *"in `hero_cb_door_open`"* before lane widedirect, *"in `hero_cb_door_open`"* after
  it) (R25).
- **C's own overrun past the deepest, untold**: Linux arm64 `--sanitize -O2`, the wide alternation at `n` 909 right with
  8 bytes below the stack by C's own instrumented frame, no callback called past the end (R25).
- **Native x86-64's words one past, unmeasured**: no native machine; the CI's leg judges the bytes counted and the told
  ends, never the writers.
- **Item 10, the compiler's latency: unrun until the close's `compare`**, which judges the milestone whole; the eleven
  spawn examples untimed.
- **Item 13, the integrated callback cost**: this Mac +272 to +277 by an inference across two lanes' runs, the other
  three platforms unmeasured; the author's question before the tag.
- **Item 15, push 4's CI: pending**; push 3's three Darwin jobs never ran, so push 4's run is the first Darwin verdict
  on the build, a quarter of the `run` cases and half of `determinism` since push 2.
- **R17's property pinned by no case** (R28), the box's 30 of 30 under clang 23.1.1 its one measure.
- **`d-lane-statics-3`**, `adjacent`, and lane twofibres' named residues (R28).

**Recommended to the author**: ratify R24 once push 4 is on `main` and its run's listed cases read right, R29's runs
owed before the tag. **Its reason, measured**: on that tree every veto row has the commit and the runs that lift it, and
the rows the second amendment found standing (the spec-warden's letter and w1, two texts then unbuilt; `d-lane-cposix-2`
and `d-lane-route-sig-1`, repaired on lanes alone; D, which no case could judge) each stand on `main` with their runs;
what is left is unmeasured, not found against the route. **The rival, recorded** (CLAUDE.md § 4): adopt nothing until
R26's run and push 4's run have both read, since c1 states the kept shapes and the only two runs of their mechanism read
it unmet; not adopted, because an adoption here moves no program (the route is on `main` since `a1d66991d`), the
ratification is the author's reading in any case, and the tag, which is where a wrong claim would be sealed, waits on
R26's run by R29.

### R25: three readings of R23's letter

**(a) Item 5's *"no shallower than 2,546 at `-O2`"* is read as *no shallower than the trunk before the three commits, in
the same session's rounds*.** The 2,546 was lane winfibre's median of three bisections, inside the fibre's own motion of
about 13 levels a side (lane bpp-winedge read 2,536 to 2,551 over 30 rounds for `3dd4206de`), and lane r23measure's
same-session baseline moved 1.5 levels between two sessions of twenty rounds; what the number stood for is the trunk's
edge, which two sessions do not tell from push 3's (p 0.24, 0.09). **The rival**: the bare number, which push 3's median
misses by 2.5 in one session of two and meets in the other.

**(b) R15's *"told every run"* admits, under `--sanitize`, AddressSanitizer's own report.** The runtime installs no
fault handler under the sanitizer by design (`runtime/parts/stack.c`'s head, *"NOTHING UNDER THE SANITIZER. ASan
installs its own SIGSEGV/SIGBUS handler ... ours would replace a richer report with a poorer one"*), and where the stack
that runs out is one of the runtime's own (by its address; which one, unread by lane r23measure), ASan's
*stack-overflow* is the told end, nothing below C's stack. **What it costs**: the runtime's words, which name the
callback and C's stack, are not said at the `--sanitize -O0` one past of this Mac's `alt`, where lane cposix's tree said
them (57 bytes below, C's), nor of Linux arm64's `altw`, first run on push 3's tree (Linux's `alt` there is still told
in the runtime's words): the end moved between lane cposix's tree and push 3's, unbisected (R17's 64 KiB floor under
`-O0`'s large frames is a question rather than a premise). **The rival**: the runtime's own words at every build, which
would hold R15 unmet at `--sanitize -O0` on both arm64 platforms.

**(c) R15's *"told"* binds a run in which the callback is called past the stack's end; C's own overrun before any is
C's, untold, as c1 says.** At Linux arm64 `--sanitize -O2` the wide alternation one past its deepest returned right with
8 bytes below the stack, written for C's `cw_level` under its sanitizer (`__asan::PoisonShadow` under
`__asan_stack_malloc_2`), no callback entered below the stack, and from `n` 959 it is told with only C's words below
(lane widedirect). R15's own reason extends to it: no route can tell what runs before any of its code does.

### R26: the thunk kept where the stacked bytes cannot be counted

**The shapes**, from the comment over `HERO_CB_FOLD` in push 4's `runtime/heroes_runtime.h` and lane widedirect's
closing: a callback one of whose parameters is **a record by value none of whose named fields is an integer, a `bool` or
a pointer** (a record of two doubles; a program record of two mailboxes, the one record of the blessed corpus left so,
by the closing), **a record aligned past 8 bytes, a union, a scalar wider than 8 bytes**, and **on System V a record of
16 bytes or less**, or there **a result of a type the fold does not count** (`HERO_CB_FOLD_IN`); and every callback
where no switch is written. On Windows x64 C is handed the trampoline for every signature (item 9). The thunk is the
callback's whole entry wherever one parameter is such, whether or not anything travels in memory.

**R15 there: unmeasured.** No run of any kept shape one past its deepest exists. **The inference**, said as one: the
thunk's frame is pushed by C's call before any code of the runtime's runs, and the only two runs of that frame one past
the deepest found it below the stack at 5 of the 8 arm64 builds each (lane cposix's `alt` before 234a, whose arguments
all travel in registers; lane r23measure's `altw` before 255a), with the runtime's words then naming C for what was the
thunk's. **Owed before the tag** (R29): the alternation with a kept shape (a record of two doubles each way) one past
its deepest at the eight arm64 builds, a watchpoint a word, as lane r23measure ran `altw`. **If it reads the thunk
below**, it is a `blocking` defect of the compiler-engineer's class and a false message (`.claude/rules/verification.md`
§ Bounded discovery), and c1's last clause is false for those shapes; the routes then, none built: the shapes counted
after all (the fold asking clang more than `__builtin_classify_type` answers); a thunk that takes no frame before the
stub decides; or c1 saying the thunk's frame, with its count. **Refusing such a callback type at compile time is not one
of them**: a correct binding refused, the ffi-pragmatist's class.

### R27: c1 landed before its condition, said

**What happened, read**: R23 item 1 let c1 land *"only with items 2, 5, 8 and 9 below and the CI's native x86-64
verdict"*, and `coord/before-push2.md` restated it; step 253a (`98566c1ff`, 14:26) put c1 back in § 9 on item 8 alone
(its body: *"its condition met by the CI's native x86-64 verdict on D's case"*); lane r23measure, opened at 14:37, read
items 5 and 9 at 19:47; push 3, pushed at 18:46, published c1 (Deploy site 46476903584). **What it cost**: from push 3
until push 4 lands, § 9 says *"where running out is C's"* of every callback, false at 5 of the 8 arm64 builds for a
callback C passes arguments in memory, and the runtime's words there name C's frames for the thunk's. **Ruled**: not
undone, since push 4 makes the clause true for every shape the fold counts, and push 4 is built and waits on site paths
alone; **if push 4 lands without lane widedirect, c1 comes out of § 9 in it, under one real count, as 248a did for push
2**. The kept shapes are R26's. 253a's commit body stands as written; this paragraph is its correction.

### R28: beside the vetoes

- **`d-lane-statics-3`**, `adjacent` as drafted: under the sanitizer a jump out of a callback clears the shadow of the
  callback's whole stack, 16 MiB of room under the CI's limit (R17 sizes it so), and makes and destroys a fake stack
  (243a), 33 µs a jump on the thread's own stack against C's 0.8, 63 off the alternate stack against C's 48, so a
  watchdog at 60 µs spins where C alone runs; on push 3's CI the raw-installed watchdog's 100 µs hung both Linux legs at
  `--sanitize`, and 254c gave the case 1 ms there, as its two siblings had. **Ruled not the ffi-pragmatist's class**: no
  implementation ends a watchdog whose period is shorter than its jump takes (C alone dies at 45 µs), the route moves
  where that edge lies under the sanitizer and nowhere else (0.9 µs a jump against C's 0.2 without it), and the base's
  own edge under the sanitizer is unmeasured. **The rival**: the class read as *a program that ends under C alone hangs
  under the route*, which makes it `blocking` and its repair (clearing from the lowest frame the abandoned callback
  reached) a condition before the tag. Filed `adjacent` either way; its repair recommended beside the close, unrun.
- **Lane twofibres' residues** (251a, `d-lane-ci14-triage-3`'s closing, *"What it does not reach, said"*): more than 64
  stacks parked on one thread (the oldest forgotten), a first switch into a carved fibre the runtime never saw, a parked
  stack whose frame record holds the same two words again; each *"read as before"*, which before 251a gave a runtime
  stack to the spares while its frames stood, and whether a spare given so is then taken at the same room is the
  closing's own *"question rather than a premise"*. **A question in the compiler-engineer's class, unrun**; its run owed
  (R29).
- **R17's property, pinned by no case**: 243c pins the room's five cases by the abort's words without the count, since
  the count moves with a thread's own stack (the nested case 2,015 under Linux's 8 MiB, 1,983 under 16 MiB, 1,791 on the
  box, `bppwin2.md`); the nested case's `.expected` (read here) ends at *"while"*, and the stacks' count, 2 in all three
  readings, is left out with the callbacks', so no case would see the nested choice move from run to run again, which is
  what `d-lane-bpp-win-2` was. Neither R17 as adopted nor its recorded conservative pin. **An instrument owed** (R29):
  whether the run form can pin the words around a count it leaves out is unread here.
- **Darwin x86-64**: 250b's load gives a context's mask to the loading thread alone on Darwin arm64; on x86-64 the
  contexts stay the C library's (`d-lane-fakestack-1`'s closing: compiled, never run), so `d-lane-route-sig-1`'s class
  stands on an Intel Mac, no leg of the CI's; and 250b's decoding of `setcontext` before `main` has an unmeasured cost.

### R29: what is owed before the tag

1. **Push 4 on `main`**, lane widedirect in it, and its run read per veto (the list below).
2. **R26's run**: a kept shape's alternation one past its deepest at the eight arm64 builds, each word named.
3. **Lane twofibres' residue**: 65 fibres parked by C on one thread at the same room, a callback jumped out of the
   first, plain and under Guard Malloc and `--sanitize`, whether a stack given back is taken while its frames stand.
4. **R17's rooms** (`n` 0 and `n` 1) and `hmc`'s sizes at the eight arm64 builds; **R17's instrument** (R28).
5. **Item 10**: the close's `compare`, and the eleven spawn examples timed beside it.
6. **Item 13**: the author's question (`coord/before-tag.md`).
7. **Item 14**: decision 2902's `## Prior art` at ratification.
8. **Native x86-64's words one past** and **Linux x86-64's cost**: no machine here; registered unrun at the tag if none
   is found.
9. **The blind reading** of the first and second amendments: unrun, the author's to authorise.

### The lines decision 2902 and defect 2913 need

- **Decision 2902** (`OPEN`, read 23:06; its title opens *"Panel 263: No route stops a callback overrunning a stack C
  allocated without a seat's veto standing, so none is adopted ..."*). **Now**, a `comment` through
  `tests/harness/issues.hero` once this amendment is committed beneath the sitting: *"Panel 263's third amendment
  (2026-11-30), provisional, author ratification pending: route (b'') is adopted (R24) on the tree push 4 carries, every
  seat's veto lifted there, each with what stays unmeasured said; it takes effect on `main` when push 4's merge
  `96946a249` lands. The author's reading ratifies it."* **At the author's reading**, `edit` (the issue is open) its
  title to say the route adopted (proposed: *"Panel 263: route (b''), a callback C calls run on a stack of the runtime's
  own and C's calls from it on the stack C called it on, is adopted with every seat's veto lifted; step 199j's stop is
  said in § 13 once its gap is repaired"*, the last clause kept as it stands, whether that gap is repaired being unread
  here), and its body's `## Prior art` (R29 item 7); then `close 2902` with `## What was done`: the route, its texts
  (242a `ec8af32bf`, 253a `98566c1ff`), the author's reading and its day, ending with the hash of the commit that
  records the ratification.
- **Defect 2913** (`OPEN`, `blocking`). **What closes it if the route is adopted**: (1) push 4 on `main`; (2) push 4's
  run reading its fourteen `fixedbugs-2913-*` run cases (`git ls-tree` of `lane-push4`; thirteen on `main`, lane
  widedirect's `...-callbacks-c-passes-arguments-in-memory-are-handed-them-as-c-passed-them` the fourteenth) right on
  every leg that runs them, Windows skipping by name; (3) the author's reading of R24. Then `close 2913` with `## The
  repair`: route (b''), a callback C calls run on a stack of the runtime's own, nothing of the runtime's written below a
  stack C allocated; its commits named by step (lane bpp's 217a to 217g and lane bpp-land's 221a to 221y; 228a, 229a and
  232a to 232d, the signal lanes'; 234a `df52c4bc0`, C handed the trampoline; 238a to 238g, the cost; 240a to 240g, lane
  route-sig2; 243a to 243c, lane fakestack; 245a to 245c; 255a, lane widedirect; the list read again from `git log` when
  the text is written); what stays unmeasured (R24's list); and that from push 3 to push 4 a callback with arguments in
  memory left the thunk's frame below at 5 of 8 arm64 builds, said in the runtime's words as C's (R27); ending with
  `aaed22e19981c9c8f91c7153bdd04088c67c7860`. **If R26's run then reads the thunk below**, it files a new `blocking`
  defect naming 2913, as `.claude/rules/verification.md` § The optimistic chain item 5 has a red on a closed defect's
  case do.
- **The cards of the sitting's family** (`coord/issues/`, unfiled): `d-lane-winfibre-1`, open and `blocking`, closable
  by R25(a) with lane r23measure's item 5 as its text and the route's landing as its repair; `d-lane-bpp-win-2`,
  `d-lane-cposix-2`, `d-lane-route-sig-1`, `d-lane-route-sig2-1` and `d-lane-route-sig2-3` in closed form with their
  closings (`bppwin2.md`, `cposix2.md`, `d-lane-route-sig-1.md`, `d-lane-route-sig2-1.md`, `fakestack.md`). Defects
  2870, 2914, 2915 and 2916, which `coord/close/close-issues.md` has waiting on panel 263: the adoption is what they
  waited on; their own closings are not read by this amendment.

### Push 4's run: the cases that judge each veto

Names are run cases under `tests/golden/run/` on `lane-push4` (`git ls-tree`, read here). **A green line proves a case's
one run a build**; a count of runs is a lane's.

- **The ffi-pragmatist**: `fixedbugs-2913-shared-stack-coroutines-` (two); the band's three
  (`fixedbugs-2913-a-c-and-heroes-alternation-...`, `...-with-sixteen-bytes-...`, `...-of-ten-integers-two-doubles-...`)
  and `fixedbugs-2913-callbacks-c-passes-arguments-in-memory-are-handed-them-as-c-passed-them` (System V's first native
  run of the fold); the held stacks (`fixedbugs-callbacks-c-leaves-by-setcontext-` two,
  `fixedbugs-nested-callbacks-c-leaves-by-setcontext-...`, `fixedbugs-2752-` four, their Windows twins merged into them
  by 243c, `fixedbugs-2854-...`, `fixedbugs-a-loop-of-longjmps-` two, `fixedbugs-2913-coroutines-c-never-resumes-...`);
  E (`fixedbugs-2913-a-callback-c-suspends-...`, `...-holding-values-...`, `fixedbugs-2492-...`,
  `a-callback-a-librarys-own-worker-thread-calls-is-refused`, `fixedbugs-2494-...-on-a-thread-c-made-is-refused`); the
  watchdogs (the fourteen `watchdog` cases, the raw-installed one with its alarm at 1 ms under Linux's sanitizer since
  254c); `d-lane-cposix-2` (`fixedbugs-a-jump-out-of-a-handler-interrupting-a-callback-gives-its-records-back`,
  `fixedbugs-a-jump-out-of-handlers-nested-past-the-record-ends-them-all`); `d-lane-route-sig-1`
  (`fixedbugs-a-watchdog-on-main-beside-two-threads-...`, `fixedbugs-a-watchdog-on-each-of-four-threads-...`,
  `fixedbugs-a-handler-jumping-to-a-buffer-another-thread-saved-is-refused`, skipped on Windows,
  `fixedbugs-a-setcontext-or-swapcontext-on-one-thread-leaves-every-other-threads-mask-as-it-was`); the fake stacks and
  the fibres (`fixedbugs-jumps-out-of-callbacks-give-each-thread-its-own-fake-stack-back-and-leave-none-mapped`,
  `fixedbugs-two-fibres-...`, `fixedbugs-a-fibre-yielding-...`, `fixedbugs-tasks-parked-...`). Verdict: ____
- **The compiler-engineer**: the bytes-below cases (`fixedbugs-2913-a-callback-recursing-` three,
  `fixedbugs-2870-a-callback-recursing-past-a-coroutines-stack-on-a-spawned-thread-aborts`); D
  (`fixedbugs-2913-a-callback-calling-a-helper-...`); R2 and CFI (`unwind-` ten, `abort-calls-` nine,
  `fixedbugs-2752-a-c-longjmp-over-a-callback-holding-large-values-gives-their-room-back`, one of the four above); the
  signal family's run forms as the lanes narrowed them; the spawn doors (each leg's two-stage build, `emission`, `emit`,
  `determinism`, `wholes`, `descriptors`); `runtime` (254a's `runtime/threads`). Verdict: ____
- **The spec-warden**: `spec`; `fixedbugs-2913-c-recursing-under-a-callback-writes-what-c-alone-writes`. Verdict: ____
- **Beside them**: Darwin's build job and its `run 3/4` and `determinism 2/2`, unrun on push 3; the net's own tests
  (254b's count). Verdict: ____

### For the coordinator

- **The route goes to the author once push 4 is on `main`**, in ten lines, with R24's list of what the reading ratifies;
  R26's run and lane twofibres' residue are the two runs before the tag that could reopen a row.
- **Nothing of this amendment ran a program**; its one file is this one. The harness's file outside the root is said
  above.
