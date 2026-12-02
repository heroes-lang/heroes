# 076 · M-rebel-library: Rebel, a library a program takes or leaves, written from scratch in Heroes; `core` gone from every trace; and the libraries Rebel binds bring C's own control flow across the runtime's frames

## Goal

The row began from a question the author asked on 2026-11-15, *why do the core packages hold so few functions beside
Go's*, and ended that evening in a plan the author approved (`docs/roadmap/milestones/M-rebel-library.md`). Measured
that day: in four areas, files and processes, paths, text, and numbers as text, a census of 206 capabilities that Go
covered 160 of, Rust 143, Python 183, and `core` 0.6.0 with the built-ins 36; of the 176 functions of Go's `strings`,
`os`, `path/filepath` and `strconv`, 61 made 90 % of the calls over Go's own tree, and `core` answered 55 % of them
(the page's § What was measured).

The author's 21 decisions of that day set the shape: the library is **Rebel**, *the non-standard standard library*,
original and from scratch in idiomatic Heroes, inspired by Go, Rust and Python with equivalent coverage; everything in
one wave, *massive and fast*, with no issue opened and closed at every step and the whole net run three or four times
at most; the compiler never uses it to write itself; the examples become two groups, the compiler's using no library
and Rebel's a second group with a CI pipeline of its own; `core` removed from every trace; the new sentence everywhere,
*Heroes imposes no standard library and offers one that is optional*, law 18 of the Zen rewritten; one register of the
decisions it invalidates; `heroes doc` and the shape of a doc comment decided first; and building Rebel is also a
measure of how well models write Heroes. It enclosed M-core-packages and M-doc-generator, and on 2026-11-16 (the
author's decision 23) M-web-framework; the package manager written with Rebel kept a row of its own,
M-rebel-packages-manager.

**The prediction, registered before the first body was written** (2026-11-15, the page's § What it measures about the
thesis): at least two modules in three pass their first check; no mistake left at the gate that a compile error could
have told; and the mistakes the compiler does not refuse mostly a slice that splits a character, an overflow where
another language wraps, and a wrong edge case of an algorithm. **Scored at the close: lapsed.** The page asks *"every
`heroes check` and `heroes test` of the build ... recorded as the compiler said it"*, and no such record was kept:
`grep -rli 'first check'` over `docs/measurements/`, `rebel/` and the page, run again on 2026-12-02 at 10:18, finds the
page itself and seven Rebel modules whose comments say a validator *fails naming the first check that does not hold*,
and no first-check rate. Lapsed, not renewed, as `/step` § 5 and panel 046's R2 ask; what it would have measured goes
back to the thesis as an observation still owed.

## What surprised

**A library's bindings bring C's control flow with them.** Of the fourteen sittings that sat under this row, 251 to
264, nine are about a jump, a signal handler, a coroutine's stack or a callback C calls, by their titles (251, 255,
257, 258, 259, 261, 262, 263, 264; `git ls-tree` of `docs/panel/`); the other five are about modules in a ring,
design.md and `heroes doc`, values crossing threads, a mailbox in a wait, and the platform layer. The row was about a
library, and most of what the sittings ruled was the runtime's boundary with C: a coroutine library switching stacks
under a callback (OpenSSL's ASYNC jobs, Boost.Context), a watchdog's `siglongjmp` out of a handler that interrupted a
callback, a callback recursing past a stack C allocated. Panel 263, on the last of these, found no route that lifted
every seat's veto three times; its third amendment (2026-11-30) adopted route (b''), a callback C calls run on a stack
of the runtime's own, every veto lifted on push 4's tree with what stays unmeasured said (R24), and **the author
ratified it on 2026-12-01 at about 18:14, effective when push 6's CI reads green** (the sitting's § The author's
reading of the third amendment, committed at `624d49c24`). Push 6's run, 46813044611, ended with 49 jobs green, 4 red
and 2 skipped (the coordinator's log, 2026-12-02 09:08), the four reds below; push 7's run is 46893944772 (log
2026-12-02 14:40), cancelled by push 8's arrival at 39 jobs success and 0 failure; push 8's run 46914684356, on
`90b6dfc02`, read green on 2026-12-02 at 20:05 CET, 53 of its 55 jobs success and 0 failure. The coordinator's reading
beneath the sitting (§ The condition read, 2026-12-02): that green stands for push 6's, push 8 being push 6 with the
repairs of its reds; whether a red of push 6's suspended R24 for a seat is said there as a question, unread.

**What a C type does not say, the stub cannot count.** Route (b'') hands C a trampoline that switches to the runtime's
stack; where a callback takes arguments C passes in memory, the trampoline must copy them, and where the fold could
not count them from the C type the runtime kept a thunk, whose frame stands on C's own stack. Lane r23measure found
that frame below the stack, one past the alternation's deepest, at 5 of the 8 arm64 builds, told in the runtime's
words as C's own (R23 item 9); lane widedirect counted the bytes from the convention's own allocation, one parameter
at a time against clang (255a `aaed22e19`, 2,006 signatures equal to clang's); lane r29measure then found the shapes
the fold still kept, a record of two doubles, a 16-aligned record, a union, below the stack at 4, 4 and 6 of 8 builds,
and lane thunkfree handed C the trampoline for every callback on AArch64, the copy bounded by C's stack and by what the
kernel says can be read (259a `8859f277d`, 259c `42aca7eed`). **Lane sysv did the same for System V** (263a
`71782aed2`), measured on x86-64 Linux in an arm64 container, clang 22 targeting x86-64 over Ubuntu 24.04's glibc, the
programs run by Docker's Rosetta: before it the thunk's saved frame pointer and return address stood below C's stack
one past the deepest, after it none of 36 readings at one, two and fifty past named a thunk. And it found that a packed
record of 16 bytes passes in memory where its unpacked twin of the same size and alignment goes in two registers
(clang `-S`), so the fold cannot count such a record from its C type and the code alone, and keeps a bound instead
(263a's body).

**A translator is a machine with its own faults.** Two of lane sysv's alternations died at `-O2` exactly one past their
deepest with nothing said; the runtime's handlers were never entered. A six-line x86-64 program with no Heroes code
settled it: under Rosetta a push that is not the first of a run of pushes, faulting on a page of no access, kills the
process with no handler run, and Rosetta kills where Linux answers `EFAULT` (`sigaltstack`, `rt_sigprocmask`,
`clock_gettime`'s outputs, `xsave`) (the coordinator's log, 2026-12-01 09:55). Native x86-64 was unrun here: no such
machine stood here, and panel 263's R29 item 8 registered it unrun at the tag. **The first native x86-64 runs were the
CI's**, and on push 6 they read cases red that every run on this Mac, in Linux arm64 and under Rosetta had read right
(the jobs' logs, read 2026-12-02 06:48 to 07:26): step 264a's `swapcontext` case at `-O0`, whose timer never met its
window in 30 seconds; step 261a's carved-block case under `--sanitize`, AddressSanitizer reading a dead alloca's
redzone in `hero_ctx_watch_end`, and a second case the same way; and step 265d's storm case under `--sanitize`, a SEGV
in AddressSanitizer's fake stack inside `hero_sig_wrapper`'s entry. Darwin arm64's fourth shard read the same class as
the first, defect 2916's alternate-stack case at `-O0` with no timer landing in its window (log 07:23). **Lane ci18
read all four** (log 09:50): the 2916 cases waited for a timer that a runner of another speed did not land in the
window, and steps 266a (`4033e5bfe`) and 266d (`9058231f7`) pose the alarm at the switch's first instruction by a
trap's handler, or stop the C library's own load at its step, so every run lands there; the end's watch read a word of
a live frame a dead range overlapped, and 266b (`869a09be5`) has it read only the context `makecontext` was handed for
the range; the sanitizer gave `hero_sig_wrapper` and the hold a fake frame, so a signal landing in the fake stack's
collection re-entered it, and 266c (`b3a6037c5`) takes none there. Measured by that lane on this Mac, in Linux arm64
and under Rosetta; native x86-64 and Darwin x86-64 unrun, push 7's CI their judge.

**A residue a lane says it leaves is somebody's next defect.** Lane twofibres closed its repair with a residue it named;
panel 263's R29 asked it run, and it was two defects: past 64 stacks parked by C on one thread the oldest was forgotten
and its runtime stack given back while its frames stood, and a C jump's unwind ran libunwind about 22 KiB below the
stack C jumped from, zeroing the frame record of a door's C call on a fibre C had carved (*"a null function pointer
was called"*). Lane fib65 grew the table and moved the hook's work onto the thread's decision stack (260a
`89fa17a87`): the runtime's footprint below a C jump's frame went from 31,872 bytes to 160 at `-O2` on this Mac and
from 12,624 to 128 in Linux arm64, and a million unwound jumps out of a callback from 38.7 s to 44.8 s (260a's body).
The same shape came again the next day: lane thunkfree asked whether the runtime trusts a stack range C has already
freed, and lane stalerange measured that it did: a range `makecontext` was handed outlived its memory, and once a
helper that had carved a coroutine's stack from its own frame returned, the thread's own frames there were judged a
coroutine's, so a jump onto another thread's stack was made. Steps 261a to 261d end such a range by witnesses that ask
the world and not the table: the carving frame's record, the coroutine's own outermost record found by its return into
the runtime's trampoline, the thread seen above the range, and on glibc AArch64 a chain rising out of it.

**A label is a premise about the build.** `heroes build` compiles at `-O0` and `heroes run` at `-O2` (`heroes --help`),
so `build --sanitize` is the sanitized `-O0` build, byte for byte, and never the run form's `--sanitize`. Lane
ci17triage found it in its own tables on 2026-12-01 at 15:46; the coordinator then found the same shape in lane
h2916's script, whose 1,000-run tables of defect 2916 had a `--sanitize` column that was `-O0` a second time (log
15:46). Measured again at an explicit `--sanitize -O2`: before step 264a 977 of 1,000 runs in the stop's words, after
it 1,000. The forms of the net named their four builds right all along; the lanes' hand-made tables did not.

**Holding a signal is a repair with a price, and the price is measured.** Lane ci17triage's four defects of push 5's
`--sanitize -O0` reds were one family: work the runtime did between a handler's entry and a jump's landing with
signals let in, so a second alarm nested inside it (the alternate-stack case 50 of 50, a jump made from the stack it
lands on nesting alarms to an overflow, a `SA_NODEFER` watchdog inside the hook, and one handler interrupting another's
bookkeeping, which drove a count to -1 and a walk one slot before its arrays). Steps 265a to 265d hold every signal but
a fault's across those windows; the cost, a handled signal on a quiet host, +0.65 to +1.0 µs in Linux arm64 and +0.4 to
+0.7 µs on this Mac, and +0.4 µs per handler's jump (log 2026-12-01 16:11). Step 264a's stop added its own: after a
context switch each signal delivery costs about 2,600 ns more in Linux arm64 (lane h2916, an `improvement` drafted
open).

**A card's `github: none` is a premise about GitHub, not a reading of it.** Decision 5 kept issues out of the steps, so
what the lanes found lived as cards in a folder. On 2026-11-28 the coordinator counted 74 cards *unfiled* from that
field and a triage lane found 24 of its 32 already on GitHub (log, 01:16). At the close the same held at scale: of
the 238 cards the close read, 132 were already GitHub's issues (lane closeprep3's reading, 2026-12-02 06:54). A truth
kept in two places drifts, which is `.claude/rules/records.md` § A tree of entries in so many words; the instrument
that tells is the title and body on GitHub, read, never the card's own field. And a card's own date is a premise too:
the close's filing stopped at its first card on 2026-12-02 at 09:55, the issue program refusing a card dated more than
a day from GitHub's day, 81 of the 87 being dated 2026-11-26 to 30 (log 09:55).

**One text, until a platform's headers write otherwise.** The emission store held one blessed text per program.
Defect 2925 found 19 programs whose emitted C depends on the platform's headers (each blessed as
`<stem>@<platform>.c` since step 226a); then the CI's Windows leg read 40 programs red because a name the C library
leaves defined, `RSIZE_MAX`, was saved around `heroes_standard.h` on Windows alone, and its hand-back carried nothing
home, by its own rule: a one-text program's change is a defect to read, never bytes to bless. The instrument did what
it was written to do; what was wrong was a program called one text whose bytes were not. Step 252a saved such a name
only where the library writes otherwise with it, and the platform emissions went from 19 to 12 (252c).

**A pin of a line number is a pin of a file's length.** Two `unsupported` cases quote `heroes_runtime.h`'s line where
a header misuses a runtime macro; lanes widedirect and thunkfree grew the header, push 4's CI read the two red on
three legs (run 46577565609), repaired by hand in push 5 (589 to 767 and 611 to 789, log 2026-12-01 07:14 to 07:19),
and step 263a grew it again, so push 6's gate read them red once more (767 to 809, 789 to 831), repaired at
`ce1f19ea9` (log 2026-12-01 17:50 to 18:03). And a count two merges each moved: the programs Windows cannot build read
278 of a list holding 280 (254b), then 280 of 282 when lane fib65 listed two cases and left the count (push 5's CI,
log 08:30), and push 6's merges set it five times more, to 302 (log 09:48 to 16:12).

**A word list the compiler owes the runtime is judged at the round's gate, as the rule puts it.** Step 263a added
three macros and an `#elif` to `heroes_runtime.h`; the guard list the emitter keeps of every word the runtime's headers
write (`selfhost/emit/guarded_names.hero`) did not gain them, and the compiler's own tests read it red, 2412 and 1
failed, at push 6's early gate, never at the lane's narrowed gate (log 15:14; repaired at `e96c4846d`).

**The shape beside a repair found the class only once the tool itself was asked.** A long folder named by `CPATH`
(step 223a), then `SDKROOT` (2920), then `CCC_OVERRIDE_OPTIONS`' `-isysroot` (2921), then the same edits in two more
shapes (2922) and a `--sysroot` past 1,023 bytes (2923): each repair re-run at the shapes beside it opened the next
defect, four lanes in a row on 2026-11-28, until step 223f read the roots from clang's own `-###` jobs instead of
parsing the environment's edits (log, 02:55 to 08:11).

**What a sweep removes is chosen by the worktree, and the scratch beside it is read by someone else.** The sweep that
removes merged worktrees took scratch folders sessions were still reading: lane sig-family-3's built route for defect
2896 (2026-11-28, about 09:51), the critic's fifth reading of panel 263 (2026-11-29, about 02:16), panel 263's second
amendment before it was committed (2026-11-30, about 08:25), and lane stalerange's probes, which two of its defect
cards named as their reproducers until the coordinator pointed them at the eleven committed cases (2026-12-02, about
05:54 and 09:45) (log). A folder's age and its branch's merge say nothing about who reads it.

**A gate cut to a lane's own cases is cheap, and what it does not run is a question.** The author asked on 2026-11-29
why every lane ran everything; the lanes' gates were cut to their own cases and the whole forms run once on the
integrated tree (log, 21:37). Lane closeprep, running the `runtime` suite on `origin/main` at `452ff4766` to judge a
stale card, read it red on two objects two lanes of 2026-11-30 had written (steps 249f and 250b), which no lane's gate
had asked; push 3's CI read the same red on four legs that evening (log, 21:17), and lane statics moved both into the
frames that own them (254a `96e8ae2c8`).

**The blind reading** of panel 263's amendments (lane blind263, 2026-12-02 about 00:08 to 02:17, 31 sessions, 18.65
USD of the 20 the author set; `docs/panel/263-reports/llm-ergonomist-blind.md`, committed at `31c25eb40`): of 100
units an arm, the text as it stands read 56 right by the key, 39 right by the text and 5 wrong; the adopted texts 65,
32 and 3; the rival 63, 33 and 4; every wrong answer on one program, `q7`. Readers took the coroutines' 4 MiB stacks for
C's own and nothing of the runtime's as held: **the spec never says the runtime gives a callback a stack, or its
size**, so w1 failed its own row, and the verdict session would write c2's stack sentence with R16's clause and a
stated callback stack size. **The author's answer of 2026-12-02 at about 07:50**, meant as *I accept all your
recommendations*: a task after the tag, the sentence put to a sitting (CLAUDE.md § 4), the robustness not at stake and
the adopted text already reading better than today's, 65 right of 100 against 56 (a task drafted for the close,
filed with it). And beside it: `gt.hero` mode 4, which panel 263's R1
counted as a correct scheduler never refused (10 of 10 at each level on `de57f9129`), ends at `gt_run`'s return in
about one run in four on `624d49c24`, in panel 264's R3 words, which § 13 covers (*"may abort"*): a task drafted for
the close.

## What broke and why

**Measured at the close, the issues filed since the row opened** (`gh issue list --search "created:>=2026-11-15"
--state all`, 2026-12-02 10:17, counted to issue 2930, the newest before the close's filings began): 372, of which 257
defects (210 closed, 47 open), 77 features (75 closed), 30 decisions (28 closed) and 8 tasks (1 closed); of the
defects, `blocking` 175 (169 closed), `adjacent` 64 (33 closed), `improvement` 17 (7 closed), `systemic` 1 (closed).
The close's own filings were under way as this was counted, 382 issues and the newest 2940 at 10:17; at the tag,
read 2026-12-02 at 21:59: 484 issues filed since the row opened (`gh issue list --search "created:>=2026-11-15" --state all`), the newest 3042: 352 defects (303 closed), 80 features (78 closed), 34 decisions (34 closed), 18 tasks (1 closed); of the defects, `blocking` 260 (260 closed), `adjacent` 73 (35 closed), `improvement` 18 (7 closed), `systemic` 1 (1 closed). Open at the tag, of every kind and day: `blocking` 0, `systemic` 0, a defect with no class 0, `adjacent` 38, `improvement` 11; decisions 0 (none)

**The first push carried the row whole**: 1,076 commits on 2026-11-24 at 16:31 (log), and its CI read Darwin red at
the seed's stage 2, a Swift member of the platform layer typing `PMPrinterGetID` against the runner's SDK (step 170a).
**Rebel's own pipeline** read red on its runs at `77eb38534`, `0f9da0309` and `5c5afd489` and green, 66 jobs of 66,
at `336cf51a1` and `251df5d6f` (`gh run list --workflow rebel.yml`); it has not run since 2026-11-29, its `paths:`
being `rebel/**`, `runtime/platform/**` and the workflow, none of which moved after `251df5d6f`, while
`runtime/parts/` and `runtime/heroes_runtime.h` moved by 26 files, 9,952 lines in and 414 out by push 6 (`git diff
--shortstat 251df5d6f 624d49c24`, lane closeprep3, 2026-12-02). One of the reds was a runner GitHub lost 97 minutes
in. **The `rebel` suite** read 11 passed and 80 failed at `b5a97f982` (merge `1952ce696`'s body), then 68 findings on
the faces merged after its repair (2787); on push 6's tree, in Linux arm64, 18 passed and 0 failed, four floors
outgrown (log, 2026-12-02 00:27), raised in this close's commit.

**The pushes after the first** (each run read by `gh run view`): push 2 `b6e6d241e` (2026-11-30 08:24, run
46373339147: 38 green, 15 red); push 3 `452ff4766` (18:46, run 46476903666: 41 green, 9 red, 3 cancelled because no
macOS arm64 runner took them, 2 skipped); push 4 `c4e75d36f` (2026-12-01 05:41, run 46577565609: 44 green, 3 red on
the `unsupported` line pin, 7 cancelled by push 5's run); push 5 `cce985fa9` (07:40, run 46592235994: 55 jobs, 27
green, 26 red, 2 skipped; every red read and its cause repaired in push 6: the unused `hero_cb_hook_rec` on Windows, the
sanitized runtime refusing `sigset_t` there, the count of programs Windows cannot build, two emissions with nothing
blessed, and three watchdog cases at Linux arm64's `--sanitize -O0`, lane ci17triage's, log 10:12); push 6
`624d49c24` (`git push` from 2026-12-01 00:56, returned 2026-12-02 05:53 across the Mac's sleep, 46 commits, 26 on the
site's paths, log; run 46813044611: 49 green, 4 red, 2 skipped, log 09:08, the four reds the cases on the first native
x86-64 runs above and their Darwin twin, repaired by lane ci18 in steps 266a to 266d and merged at `2a99e9651`); push 7
`8165021f3` (`git push` 2026-12-02 14:40, 18 commits, 11 of the 13 that are not merges on the site's paths, log; its
gate on `2a99e9651`, before this close's commit and the README's banner, steps 267a to 267d: the fixpoint, stage 2 and
stage 3 emitting the same 42,647,728 bytes, `sources 36a442bd50d4fe68`, the compiler's own tests 2412 and 0 failed, the
net's own 734 and 0, the whole net in three pools and `warnings` in two shards across the Mac's sleep, 38 suites,
18,357 passed and 0 failed, the runtime for both Windows targets under `zig cc`; on its head `records` 32 and 0,
`unseen` 3 and 0, `spec` 38 and 0, `latency` 5 and 0, the site's build 680 pages; run 46893944772, cancelled by push 8's arrival
at 39 jobs success, 0 failure and 15 cancelled (the net: Linux x86-64 7 of 7, Linux arm64 5 of 7, Windows x86-64
21 of 24, Darwin arm64 0 of 9, six of those never given a runner); push 8 `90b6dfc02`, the close's blanks of push 7's
gate and the notes under sittings 217 and 262, its run 46914684356 53 of 55 jobs success and 0 failure). **The author's word of 2026-12-01 09:19**, meant as *enough pushes,
make one definitive*: push 6 was meant to be the last before the tag, gated whole on this Mac and in Linux arm64 before
it went (log 16:13 to 00:56: the fixpoint, `sources 38cb428b4fa4c110`, the compiler's own tests 2412 and 0 failed, the
net's own 734 and 0, the whole net on this Mac and in Linux arm64, the runtime for both Windows targets under `zig cc`,
the site's build); its CI's four reds made a seventh owed. On 2026-12-02 at about 09:55 the author left push 7's Linux
judgement to the CI, Linux arm64 having read green on push 6's run, and had every Docker image, volume and cache on
this Mac deleted (log 09:54 and 09:55).

**Push 6's gate broke on the machines, not the tree, three times** (log): the Linux image held libcurl and no `curl`
program, so 14 of the compiler's own tests read an index red (16:29; `curl` added in a layer of its own, `ecd8e3af4`);
building that image pulled 385 MB nobody announced and filled Docker's disk mid-gate (17:24); and the coordinator
edited the gate's script while it ran, which bash reads as it goes, so its Rebel phase never started (17:47, found at
00:08). Each was re-run, its verdict read on the final tree.

**The Windows box** found eight causes on the merged tree on 2026-11-24 (the coordinator's log, 00:10),
among them error codes answered as another (2746 to 2748), mDNS's second exchange (2749), and a test waiting 200
refused connects of two seconds each (2759); the CI's Windows leg later read the runtime-compiles test never starting
clang, its line opening with `-std=gnu11` (step 244a), and the 40 `RSIZE_MAX` emissions above. **From 2026-12-01 about
08:32 it ran and never answered** (Tailscale offline), so Windows x64's reading of R26 and the callback's cost there
are unrun (a task drafted for the close).

**The emission store fell behind its compiler**: `bool` where the compiler writes `_Bool` (defect 2874, 2026-11-27),
step 180a's spelling (`81abe28e8`) never blessed, and by lane emitstamp's count 1,111 files whose bytes the trunk's own
compiler no longer wrote, 979 + 2 of them in 2874's own words (239b's body), before the blessed form put the release and
the sources key in placeholders (steps 239a to 239c); blessed whole at push 2 (248b, 248e) and by class since. Push 3's
run read its six emission jobs green on the four legs; push 5's read red on three legs on two new cases with nothing
blessed, none of 2874's class.

**The compiler's latency crossed its level.** The close's record on push 6's stage 2 (`sources 38cb428b4fa4c110`, this
Mac still, load 1.69 then 1.78): `check` 11.16 s, the seed 11.15 s, the warm build 59.99 s, the best of six kept of
seven each, against decision 2396's level of 8.9, 10.3 and 49.1 s and the ledger's last row (2026-11-09, `0ef1321ad`:
8.10, 9.32, 44.68). The cause, measured (`b4d24fb97`'s body): the compiler's source grew from 205,645 lines in 786
modules to 248,113 in 951 since m-package-manager (+20.7 %), and `seed/heroes.c` from 32,967,237 to 40,969,191 bytes
since the ledger's last row (+24.3 %). The `compare` against m-package-manager's compiler could not run: that compiler
refuses today's sources, which form a ring of modules panel 252's R1 admitted (`module_cycle` at
`selfhost/parse/handle_type.hero`), so no input stands that both compilers read. **The author's answer of 2026-12-02 at
about 07:50**, meant as *I accept all your recommendations*: the level raised by decision 2282's own rule, 10 % above
the row and rounded to a tenth, to 12.3, 12.3 and 66.0 s, its cause named; the row, the pins and the level committed at
`b4d24fb97` (`docs/measurements/061-the-latency-ledger.md`, `tests/harness/suite_latency.hero`, `latency` 5 and 0), the
site saying the seed builds in under twelve seconds; its decision issue drafted ticked with that commit and
filed with the close, and a task after the tag to measure what part of `check`'s 37.8 % is the compiler's own on an
input both compilers read.

**Departures from the rules, recorded where they happened** (log): the interim push of `5c5afd489` went out without
gate B, the CI's four legs running the net instead (2026-11-28 02:39, written *DEVIATION*); a merge of step 214a reached
`main` with a regression the lane's gate had not run and was reverted (`e0328b090`, 2026-11-27 17:03); a triage lane
used `pkill -f` once; a clerk wrote three files under `/private/tmp`, removed and said in the amendment; the third
amendment's clerk and the blind reading's lane each say one listing the session's harness saved outside the root; on
2026-12-01 the coordinator's checks wrote transient files under `/tmp`, removed at once and said (log 12:12), and a lane
of that day ran two container jobs at once for a while and edited its tree while its gate read it (log 16:11, those
runs no verdict). The author's instruction of 2026-11-30 21:52 sent push 4 with the short pre-push only, the whole net
on the CI. And the machine itself: the five-hour limit stopped every lane several times (on 2026-12-01 at about 09:31
and 12:30 too), the Mac slept with its lid closed on 2026-11-29, 2026-11-30 and three times on 2026-12-01, the
coordinator's own process ended at about 07:52 on 2026-12-02 and was restarted at 09:08, and once a crash reporter for
every dying run of the lanes' loops drove the load to 74 (2026-12-01 08:53: no loop of crashing runs on this Mac since,
in a Linux container only).

**Why the signal family took so long.** Each repair of a C jump or a handler was measured at the shapes beside it
(CL-061), and C's control flow has many: a jump within a handler or out of it, on the thread's stack, an alternate
stack, a coroutine's heap stack or one carved from a C frame, seen by the runtime or by a save it cannot see, plain and
under `--sanitize`, on three systems and two architectures. Counted on GitHub on 2026-12-02 at 10:18, the row's
defects to issue 2930 whose titles name *signal*, *handler*, *callback*, *jump*, *longjmp*, *coroutine*, *setcontext*,
*swapcontext*, *makecontext*, *fibre*, *alarm*, *watchdog* or *stack* (a count by those words, so a lower bound on the
family): 50 of the 257, 43 closed and 7 open, the open ones 2870, 2913, 2914, 2915 and 2916, `blocking`, which close
on push 7's green or, for 2870, on its own program run on this Mac at the four builds, and 2756 and 2917, `adjacent`.

## What landed, and what carried forward

**What landed**, every item a commit on `main` or in push 7 (measured on push 7's head before this commit,
`2a99e9651`, 2026-12-02 10:17 to 10:18):

- **Rebel 0.1.0**, `rebel/library/0.1.0/`: 1,923 `.hero` files, 1,018,899 lines by `wc -l` with its generated tables,
  187 `*ledger*` files (`git ls-files`); the first 47 packages at step 3 (`89a33de42`, 2026-11-17), then the gap
  catalogue's rows against Go, Python, Rust, .NET, Java and Node (the author's answer *3c*, 2026-11-23); 25 generators
  in `rebel/generators/` and Rebel's index check in gate A (decision 2866).
- **The platform layer** under it, `runtime/platform/`: 73 files, 43 of C, 24 headers and 6 Swift, 106,664 lines by
  `wc -l`, 98,313 of them C and headers, one C file per capability (feature 2295), a group binding it saying `layer`
  (panel 260).
- **Rebel's examples**, `rebel/examples/`: 47 application folders, each with its `main.hero`, and `reach/` with 215
  `.hero` programs, 1,407 `.hero` files in all, held apart from the compiler's own examples, which use no library; the
  folders moved into `rebel/` at step 150a (`569dce63d`, the author's *1a 2a* of 2026-11-23).
- **`core` removed**: the compiler's home, the net's predicates, the examples' own functions, the goldens' fixture and
  the static index's `core` (steps 55a to 55g, `7ddb4ed74`).
- **`heroes doc`**, the seventeenth verb, and its sentence in § 1 (step 59a, `557c53420`, panel 253's R2); design.md
  written fresh where the decisions made it false (62a, `7abfcb719`); the site's sentence and law 18 (64a,
  `faf3a882a`); the chain's rows retired into this one (63a, `6fb4ee775`).
- **The runtime's boundary with C**: route (b''), its steps from 217a to 263c; the stacks C parks and a C jump's hook
  (260a); stale stack ranges ended by what the world says (261a to 261d); step 199j's stop seeing a switch from its
  first instruction (264a, defect 2916), its cases landing their alarm in the window on every machine (266a, 266d);
  signals held across the runtime's own windows (265a to 265d), a handler taking no fake frame of the sanitizer's
  (266c); the end's watch reading only its own context (266b); panel 264's R1 (233a).
- **Sittings 251 to 264**, thirteen ratified (decisions 2590, 2599, 2595, 2674, 2701, 2697, 2703, 2758, 2812, 2813,
  2827, 2901, 2929) and 263 by the author's reading of its third amendment on 2026-12-01, effective at push 6's CI
  green, and the author's second word on the cost beneath it (`1f44c76cb`); decision 2902, open at this writing, closed
  with its `## Prior art` once the CI reads green; the coherence review of Rebel (measurement 062: 282
  findings of ten checks, 22 repaired, 261 kept for the readers).
- **The compiler**: 951 modules, 248,113 lines (`git ls-files selfhost`, every `*.hero`, `wc -l`), where the ROADMAP's
  cell read 855 and 222,981 of 2026-11-15; the seed 368,732 lines and 40,969,191 bytes, last refreshed at step 207a
  (`43df12cbf`, 2026-11-26).
- **The pushes**: from `17c50eba6` (2026-11-22) to `2a99e9651`, push 7's head before this commit, 1,830 commits, 1,270
  of them not merges (`git rev-list --count`); 1,757 commits reachable from it open their subject `M-rebel-library`.
- **The floors push 6's gates told**, raised in this close's commit (`.claude/rules/verification.md` § The optimistic
  chain, item 6): `run`, `lines`, `warnings` and `determinism` 1344 cases of `run/`, `determinism`'s `doc/` 10,
  `emission` 1432, `fetch` 108, `order` 145 marks and 153 walks, `probe` three rows (selfhost 951 and 8559, tests 3775
  and 33975, Rebel's library 1923 and 17307), `rebel` 1923, 187, 187 and 227, `records/defects-cited` 12446, the
  runtime's files 182, objects between calls 612 and layer members 43, `unseen` 14723, `canonical` 4738.

**Carried forward**, as the close finds it: the tasks drafted for this close from what the lanes left unrun, each a
question until a program answers it (stale ranges on code without frame records and the platforms not run; step
264a's switch entries on native x86-64; route (b'') on native x86-64, its words one past, its cost and C's jump
footprint; route (b'') on the Windows box; `gt.hero` mode 4 against panel 263's R1); the signal cost after a context
switch (an `improvement`); panel 258's R2 on Windows, skipped there by name (`R2_ON_WINDOWS`); the open `adjacent` and
`improvement` defects, at their first tag; the features and tasks two tags old, owed their re-check before the tag, and
every open feature and task of this row owed a home on a row still to come, which the author was asked on 2026-12-02
at 10:00; **the callback's cost**, measured by lane intcost2 on 2026-12-02 at `-O2`, Darwin arm64 +306.00 and Linux arm64
+283.99 instructions a callback, Windows unrun, which the author's second word on the cost (about 07:50, *I accept all
your recommendations*) admits under a ceiling widened from +300 to +310, recorded beneath panel 263's sitting at
`1f44c76cb`, with a task after the tag to recover the nine instructions `hero_cb_give`'s outlining costs and to measure
the `HERO_CB_DIRECT 2` road and Windows x86-64 (drafted for the close); the specification's sentence on a
callback's stack, a task to a sitting (above); the latency's cost per line (above); M-rebel-packages-manager, row 78,
next, and the release `v0.7.0` once this row is tagged (task 2930).

**The close, 2026-12-02.** Row 76 reads `done`, journal 076 and its beat stand, and the tag `m-rebel-library` is placed
over `90b6dfc02`, push 8's head, annotated at 22:02 and pushed at 22:06, after push 8's run 46914684356 read green
and defects 2870, 2874, 2913, 2914, 2915 and 2916 closed on it at about 21:51; `records/tagged` read 32 passed and 0
failed with the tag in place (22:02 to 22:04). The chain's entry: **76 · M-rebel-library**, done 2026-12-02, `m-rebel-library`, Rebel, the
non-standard standard library, a package a program takes or leaves, written from scratch in Heroes, the compiler and
its examples using none; `heroes doc`, and `core` removed.
