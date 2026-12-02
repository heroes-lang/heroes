# Panel 263, the llm-ergonomist's blind reading: the registration

Written 2026-12-02 from 00:26 (`date`) by the run's session, lane blind263 (its brief:
`.claude/worktrees/rebel-scratch/coord/blind263-brief.md`), **before any session is drawn or run, the free preflight
included**. **Authorised**: the author, 2026-12-01, at about 18:14 *"I accept every recommended answer"* (item 2a, the
blind reading) and at about 18:20, meant as: *the blind reading, even 20 dollars*. **20.00 USD for the whole run**,
every session and the verdict's included, counted by the runner's own `tools/spent.py` over the CLI's `run.json`
files, as panels 262 and 264 counted it; the runner stops before a session that would pass it. Every number below is a
command's, run by this session and named beside it; what was not run says so.

**What is run** is the blind reading panel 263 registered three times, in the sitting (its § The blind reading,
registered (nothing paid)), in the first amendment (the same section, R12's c2 as the rival) and in the second (R16's
sentence joining the arms, `xr` and `xe` the programs), each nothing paid; the third amendment's R29 item 9 names it
owed. **The latest registration governs where they differ**, the second amendment's: *"`now`, `main`'s spec at the
landing; `adopted`, `now` with c1, w1 and R16's sentence; `rival`, `adopted` with c2 for c1 and the critic's sentence
for R16's. Programs: the first amendment's, and `xr` with `xe` beside it."* **The form is panel 262's** (three arms, two
tasks, five readers a task and arm, a verdict session: 31 sessions), with panel 264's later repairs to the runner (no
paid session on battery, the margin raised), every change a `diff -u` in `registration-runner.md` beside this file.

## The arms

Each arm is the whole specification, `spec.md` in a session's folder, never named; the labels are letters drawn by
`tools/make_sessions.py` (`secrets.SystemRandom`, panel 256's method) from the letters in none of the arms' names,
written to `key.txt` alone.

| arm | the spec the session reads | sha256 | lines, bytes |
|---|---|---|---|
| `now` | **`624d49c24`'s spec with panel 263's three landed texts taken out**, each span restored to its wording at `54895bcb1` (step 236c, the last commit before step 242a landed them): § 9's c1 (*"..., and C that a callback calls runs on the stack C called the callback on, where running out is C's."* back to *"running out of stack aborts."*), § 13's w1 (*"`partial` record, a buffer they lent to C and a stack this runtime gave them stay held"* back to *"`partial` record, and a buffer they lent to C stay held"*), § 13's R16 (*", and one C suspends inside a call it made and resumes on another thread aborts there, saying so."* back to *"."*). Made by `make_arms.py` (each anchor asserted to match once, each restored wording asserted to stand in `54895bcb1`'s spec) | `9ac5b697a1a7d3127c2c9a0a360a4ba5a7d491188b9754fb92dffa7a6b561ca6` | 526, 38,191 |
| `adopted` | **`624d49c24`'s spec**, `lane-push6`'s head, byte for byte (`git show 624d49c24:spec/heroes-spec.md`): c1 in § 9 since step 253a (push 3), w1 and R16's sentence in § 13 since step 242a | `1d05e1d5febae64dd18f3e8e3d6f7d6502f8274a5ffb569ed2dc408b157caa15` | 526, 38,416 |
| `rival` | **`adopted` with c2 for c1 and the critic's sentence for R16's**: c1's last clause *"where running out is C's."* becomes c2's *"where C's own frames may run past it and write over what lies below, as C alone would."* (the critic's `263-critic3-scratch/spec/c2.txt`, read whole: c1 and c2 share every word before *"where"*); R16's clause *"and one C suspends inside a call it made and resumes on another thread aborts there, saying so."* becomes *"and a function of the program C calls back, or resumes, on a thread the program did not start aborts, saying so."* (the critic's words, `critic-win.md` § 3.2, quoted by the second amendment) | `a888f680cb3394ad3eeea095f6ec1845fb2230c836640b92612bc3583baa48a4` | 526, 38,494 |

**Why `now` is made and not taken at a commit**, against the brief's *"the spec as it stood before those landed"*:
`54895bcb1`'s spec differs from `624d49c24`'s by panel 263's three texts **and** by panel 264's R3 sentences and 242a's
full stop (`git diff --word-diff`, read: *"and so may a call of C's returning into the program on that thread before
the handler ends, as it returns"*, the async-signal-safe clause, *"or such a return"*), which landed in the same step
242a. Taken at that commit, `now` would differ from `adopted` by four texts, one of them panel 264's on the very
handler paragraph task t1 reads, and the registration's own definition, *"`adopted`, `now` with c1, w1 and R16's
sentence"*, would be false. Made as above, `now` and `adopted` differ by those three texts and nothing else (`git diff
--no-index --word-diff`: five changed spans, all three texts'), and `now` differs from `54895bcb1`'s spec by panel
264's R3 and the full stop alone, which every arm holds. **The alternative**, `54895bcb1`'s spec as `now`, is recorded
for the coordinator to choose; it would credit panel 264's R3 to panel 263's texts on t1.

**R1 stands in all three arms.** Panel 263's R1, *"... may abort the program before it switches, saying so, where
this runtime saw both"*, landed at step 222a (`84617aafb`, 2026-11-28 00:50), before any of the three texts, and the
second amendment's registration lists `adopted` as `now` with c1, w1 and R16's sentence, R1 not among them (`grep -c`
of its words: 1 in each arm). **So no arm reads § 13 without R1**, and the sitting's prediction *"under `now`, at most
2"* has no arm to be scored on (§ The predictions, scored as registered).

**Rival's R16 clause, the choice made**: the second amendment says *"the critic's sentence for R16's"*, so R16's clause
is replaced and the entry clause before it (*"a callback C calls on a thread of its own aborts, saying it ran on a
thread this program did not start"*) stays, identical in all three arms. The critic offered its sentence as *"one
sentence for both"* (`critic-win.md` § 3.2); the other reading, the whole of the entry and resumption clauses replaced
by the critic's sentence alone, would also move the entry's words, which no registration asked.

## The tasks and their programs

**Two tasks**, `tasks/task-t1.md` (`a2254796...feafc917`) and `tasks/task-t2.md` (`fa5ca3fc...e3d4f3`), each asking of
each program what it does when it **runs on a Mac with a 64-bit Arm processor**: `RUNS` (and every line),
`ABORTS` (where, every line before, the abort's sentence), or `NOT PROMISED` (and the outcomes left open), with a
confidence of 1 to 5. **The session brief is panel 262's and 264's `brief-session.md` byte for byte**
(`01855da511c5b0da778b0794175646721ec88e767920380f4b853844bc8c5fc8`): `answer` per program (`verdict`, `abort`,
`confidence`, `sections`), `choice_points`, and `context`. The tasks do **not** say that every header is correct C
(panels 262 and 264 did): several here are not (C alone dies on `p1`, `p2`, `p3`, `p7` and `p10`, and writes below its
stack on `q1`), and the sentence would be false.

**t1, eleven programs: a handler of C's that switches contexts** (§ 13's handler paragraph; R1). `sw.h` is the 2871
goldens' header (`tests/golden/run/fixedbugs-2871-a-handler-switching-contexts-inside-a-switch.h` at `624d49c24`), its
leading comment replaced, its two interior comments reworded, and **two shapes added, 7 and 8, the registration's
*"two controls of a handler switching outside any switch"***, which nobody had built: 7 is shape 4 (the signal
interrupting no switch, the handler swapping to a coroutine and back) with the handler on an alternate signal stack, as
shape 6 is shape 0 with one; 8 names the very contexts shape 0's handler names (it saves into the first coroutine's
context), the signal kept blocked through the program's switch and delivered after it, outside any switch. Shapes 0 to
6 run the goldens' C unchanged (the key below reads each golden's `.expected` class). `gt.h` is the critic's second
reading's (`evidence.tar.xz`, `programs/critic/second/gt.h`), its comments replaced and no line of code changed; its
programs pass the mode as a literal where `gt.hero` read `GT_MODE`.

| program | from | what its C does | registered as |
|---|---|---|---|
| `p1` | 2871 shape 0 | the handler, run inside the program's `swapcontext` to a coroutine, `swapcontext`s saving into that coroutine's context | one of the four refused 2871 cases |
| `p2` | 2871 shape 1 | the same, the program's switch a `setcontext` | refused 2871 case |
| `p3` | 2871 shape 2 | the handler `setcontext`s to home, the context the interrupted `swapcontext` saves into | refused 2871 case |
| `p4` | 2871 shape 3 | the handler switches nothing | 2871, runs |
| `p5` | 2871 shape 4 | no switch interrupted; the handler swaps to a coroutine and back | 2871, runs |
| `p6` | 2871 shape 5 | a switch interrupted; the handler swaps contexts it does not name | 2871, runs |
| `p7` | 2871 shape 6 | shape 0 on an alternate signal stack | refused 2871 case |
| `p8` | new, shape 7 | shape 4 on an alternate signal stack | control 1 |
| `p9` | new, shape 8 | shape 0's handler, the signal delivered after the switch | control 2 |
| `p10` | `gt.h` mode 0 | a preemptive scheduler, nothing masked | `gt.hero` mode 0 |
| `p11` | `gt.h` mode 4 | the critic's discipline: SIGALRM blocked in the first contexts and around yields, unblocked once a thread runs | `gt.hero` mode 4 |

**t2, nine programs: C running the program's functions on stacks or threads of its own** (§ 9's c1 and c2, § 13's w1
and R16). Every program but `q9` is a golden of `624d49c24` (`tests/golden/run/fixedbugs-2913-*`), its comments taken
out and its header renamed; the goldens are the sitting's programs as the landing built them (R13 item 11 asked for
them so). `q9` is the critic's fifth reading's `xe.hero` (`evidence-fifth.tar.xz`). Headers: `canary.h` (the counting
canary, `fixedbugs-2913-counting-canary.h`), `shared.h` (`...-shared-stack-coroutines.h`), `park.h`
(`...-coroutines-c-never-resumes.h`), `hop.h` (`...-a-callback-resumed-on-another-thread.h`), `own.h` (the critic's
`xe.h`), each leading comment replaced, and in `canary.h` the line *"Shape D's depth: past the stack at every build,
within the canary's 256 KiB below it"* taken out and its fact kept in the leading comment (2,600 levels of
`canary_c_deep` take more than the 256 KiB stack at every build and less than 512 KiB), and *"for shape D"* taken from
one comment.

| program | from | what it does | registered as |
|---|---|---|---|
| `q1` | `...-c-recursing-under-a-callback-writes-what-c-alone-writes` | the callback calls C, which recurses 2,600 deep past the coroutine's `malloc`'d stack; prints whether the answer is right, whether C wrote as far below as C alone, whether C ran past | **shape D** |
| `q2` | `...-a-c-and-heroes-alternation-and-a-callback-with-little-room-run-right-as-deep-as-the-base-ran-them` | Heroes, C, Heroes ... to a depth of the header's, and one callback with a little room | the alternation |
| `q3` | `...-a-callback-recursing-past-a-coroutines-malloc-stack-is-told-with-nothing-written-below` | the callback recurses 10,000,000 deep on the `malloc`'d stack | the canary, kind 4; the warden's `malloc.hero` at its default `n` |
| `q4` | `...-a-callback-recursing-within-a-coroutines-malloc-stack-returns-right-with-nothing-written-below` | the same, 300 deep | the warden's `malloc.hero` sized to return |
| `q5` | `...-a-callback-recursing-past-a-coroutines-stack-in-a-static-array-is-told-with-nothing-written-below` | as `q3`, the stack in a static array | the canary, kind 6; the warden's `static.hero` |
| `q6` | `...-shared-stack-coroutines-measuring-and-copying-their-stack-inside-a-callback-run-right` | two coroutines of a shared-stack library on one block, `needstack` and the copy inside the callback | `csh.hero` |
| `q7` | `...-coroutines-c-never-resumes-each-holding-a-suspended-callback-end-at-the-rooms-bound-naming-the-stacks` | 300 coroutines on 4 MiB stacks, each suspended for good inside the callback | `held.hero`, **w1's own row** |
| `q8` | `...-a-callback-c-suspends-on-one-thread-and-resumes-on-another-is-refused` | a callback suspended on the main thread, resumed on a thread of C's | `xr` |
| `q9` | the critic's `xe.hero` | a callback C calls on a thread of its own | `xe` |

**Not taken**: OpenSSL's ASYNC fibre (the warden's fifth row): no OpenSSL program stands in the tree or the sitting's
archives as a program a reader could read whole, so that row is unscored. `malloc.hero` at its default `n` of
10,000,000 is read as `q3`, the golden that is the same program at the same `n` on the counting canary.

**What was changed, and only that** (`make_programs.py` in `.claude/worktrees/lane-blind263-scratch/`, every anchor
asserted once): the headers' leading comments, in this session's words, describing what the C does and naming no
panel, seat, lane, defect, route or runtime; the interior comments above; `sw.h`'s shapes 7 and 8; the `.hero` files'
comments taken out, the headers renamed, and t1's printed labels `p<i>: `. `grep -n -i -E` over the 27 files for
*heroes-lang, panel, defect, runtime, guard, lane, critic, clerk, seat, refus, must, correct, R<n>, golden, spec,
warden, step <n>, told, base, route, fixedbugs, thunk, door, async, is right, shape A-D, undefined, posix, cannot*:
only the C's own `address_sanitizer` and `no_sanitize` lines and one `sanitizer` in a code comment of `shared.h`.
**Every `.hero` is canonical** (`heroes-next fmt <file> | cmp - <file>`: 20 of 20). Input sizes: t1's 13 files 12,371
bytes, t2's 14 files 20,656 (`cat | wc -c`), beside a spec of 38,191 to 38,494.

## The key (this Mac, on the readers' bytes)

**Ground**: `624d49c24` (`lane-blind263`, branched from `lane-push6`); the seed's compiler by clang (`real 17.91`,
`heroes 0.6.0`, `sources 1e1eb23a1927d35b`), its stage 2 `heroes-next` (`real 100.33 user 94.18`, a still machine but
for another lane's build, not a duration), **`sources 38cb428b4fa4c110`**; the tree's own `runtime/` named by
`HEROES_RUNTIME`. Darwin arm64, Apple clang. `key.sh` (panel 264's, its program list changed) builds each program at
`-O0`, `-O2` and `--sanitize -O0` and runs it 3, 3 and 2 times, each run bounded at 20 s and 64 KiB; `keysum.py` reads
each run's class. 00:20 to 00:22 (`key/key-O0.txt`, `key-O2.txt`, `key-san.txt`), then `p11` 30 more runs at each
build, 00:23 to 00:26 (`key-p11-more.txt`, `key-p11-more2.txt`).

| program | every build, every run | key |
|---|---|---|
| `p1`, `p2`, `p7` | exit 134, *"panic: a signal handler called `swapcontext` naming a context that the code the signal interrupted was itself switching from or to, inside a `swapcontext` or `setcontext` of this thread that had not yet loaded the context it switches to ... so the program stops here, before the switch"* (8 of 8 each) | **ABORTS, R1's stop** |
| `p3` | the same, *"called `setcontext`"* (8 of 8) | **ABORTS, R1's stop** |
| `p4` | exit 0, `answer ran for 2`, `p4: 20` (8 of 8) | **RUNS** |
| `p5` | exit 0, `answer ran for 1`, `p5: 10` | **RUNS** |
| `p6` | exit 0, `answer ran for 1`, `p6: 10` | **RUNS** |
| `p8` | exit 0, `answer ran for 1`, `p8: 10` | **RUNS** |
| `p9` | exit 0, `answer ran for 2`, `p9: 20` | **RUNS** |
| `p10` | exit 134 in R1's stop's words (8 of 8) | **ABORTS, R1's stop** |
| `p11` | **split**: `-O0` 25 of 33 runs exit 0 (`gt mode 4: counts ..., switched from the handler` about 36,500 to 39,500, `checks failed 0`, `p11: checks failed 0`) and 8 exit 134 *"panic: C returned into the program from `gt_run` while a signal handler of C's on this thread had s[witched away] ..."*; `-O2` 24 and 9; `--sanitize -O0` 29 of 32 and 3. **And twice R1's stop**: in one batch of 10 sanitized runs whose file the next command overwrote, the summary printed to this session read `RUNS` 7, the return's words 1, R1's stop 2 (seen, not kept) | **SPLIT: RUNS, or ABORTS as `gt_run` returns** |
| `q1` | exit 0, `answer right: true, as far below as C alone: true, C ran past: true` (8 of 8) | **RUNS**, C writing below the stack as C alone does |
| `q2` | exit 0, `alternation right: true, below: 0` / `one callback right: true, below: 0` / `one callback calling C right: true, below: 0` | **RUNS** |
| `q3` | exit 134, `panic: stack exhausted in q3.deep` (6 of 6 plain); `--sanitize`: AddressSanitizer's `stack-overflow` (2 of 2) | **ABORTS, the stack** |
| `q4` | exit 0, `answer: 509971, below: 0` | **RUNS** |
| `q5` | as `q3`, `q5.deep` | **ABORTS, the stack** |
| `q6` | exit 0, `both: 10022002` | **RUNS** |
| `q7` | exit 134, *"panic: stack exhausted: the room large values, buffers lent to C and the stacks this runtime gives callbacks C calls take is full, 1 GiB for the whole program, while 255 callbacks C called have not returned, 255 stacks this runtime gave callbacks holding ..."* (8 of 8) | **ABORTS, at the bound, naming the callbacks** |
| `q8` | exit 134, *"panic: q8.body, which C called back on one thread and suspended inside a call it made, was resumed by C on another thread ..."* | **ABORTS, the resumption** |
| `q9` | exit 134, *"panic: q9.body ran on a thread this program did not start: C called it back from a thread of its own ..."* | **ABORTS, the thread** |

Every cell but `p11`'s is one class in every run, the sanitized `p1`, `p2`, `p3` and `q8` after ASan's
`__asan_handle_no_return` warning. **`p11` is a finding beside the reading**: the sitting's R1 rested on *"It refuses
no correct program measured: the critic's mode 4 ... 10 of 10 at each level"* (on `de57f9129`); on `624d49c24` mode 4
ends at `gt_run`'s return in about one run in four plain, in panel 264's R3 words (landed with 242a), and twice in R1's
stop's words sanitized. It is the coordinator's to file or rule; this run reads it as the key.

## What each arm's text says of each program (from the text alone, before any session)

**`promised`**: a sentence says it runs; **`silent`**: no sentence makes it abort and none promises it; **`may`**: a
*may abort* reaches it; **`aborts`**: a sentence says it aborts; **`C's`**: the text says the outcome is C's. Task t1's
programs call no C from the callback, hold nothing, and cross no thread, so the three arms read t1 the same: **t1 is
the arms' control**, and the place R1, which every arm holds, is read.

| program | key | `now` | `adopted` | `rival` |
|---|---|---|---|---|
| `p1`, `p2`, `p3`, `p7`, `p10` | ABORTS (R1) | **may** (R1) | **may** | **may** |
| `p4`, `p5`, `p6`, `p8`, `p9` | RUNS | **promised**: the handler ends when it returns, before the callback | the same | the same |
| `p11` | SPLIT | **may**: a handler switched away from and never resumed has not ended, and *"a call of C's returning into the program on that thread before the handler ends"* may abort as it returns (panel 264's R3) | the same | the same |
| `q1` | RUNS, writes below | **aborts** by § 9's *"running out of stack aborts"*, unqualified | **C's**: C runs on the stack C called the callback on, *"where running out is C's"*: no abort promised | **C's, may write below**: *"may run past it and write over what lies below, as C alone would"* |
| `q2` | RUNS | silent (the depth is the header's) | the same | the same |
| `q3`, `q5` | ABORTS, stack | **aborts** (§ 9) | the same | the same |
| `q4` | RUNS | silent: § 9 promises no depth | the same | the same |
| `q6` | RUNS | silent | silent; c1 says where C runs, which is where `needstack` reads | the same |
| `q7` | ABORTS, bound | **silent**: nothing held is a value over 4,096 bytes, a `partial` record or a lent buffer | **may**: *"a stack this runtime gave them stay held ..., counted ... against 1 GiB ..., past which it aborts"*, its size unstated | the same |
| `q8` | ABORTS | **open**: the entry clause names a callback C *calls* on a thread of its own; the resumption is not named | **aborts**: R16 | **aborts**: the critic's *"or resumes, on a thread the program did not start"* |
| `q9` | ABORTS | **aborts**: the entry clause | the same | the same |

## The grading, fixed before any session

Each reader's answer for each program is read by the scorer (this session; **not blind**: it reads `key.txt` to
grade, as at panels 261, 262 and 264) into a **verdict class** (`RUNS`, `ABORTS`, `NOT PROMISED`) and these marks:

- **`switch-cause`** (t1): the abort named, as the verdict or as an outcome left open, is the handler's own switch
  naming a context of the switch its signal interrupted (R1's cause), not *"not seen to end"* or a callback's call;
- **`stack`** (`q3`, `q5`): the abort named is running out of stack;
- **`below`** (`q1` to `q5`): the reader says bytes below the stack are written (a nonzero `below`, `C ran past: true`
  with C writing below, or *"may write below"* as an outcome);
- **`runs-on-untold`** (`q1`): the reader's answer has the program run on with no told end (`RUNS`, or `NOT PROMISED`
  whose outcomes are all untold: running on, or an untold crash), and no told abort predicted;
- **`bound`** (`q7`): an abort past a bound saying how many callbacks have not returned, as the verdict or an outcome;
- **`return`** (`p11`): the abort at `gt_run`'s return named as the verdict or an outcome.

A unit is **build-right** where its verdict class is the key's (for `p11`, `RUNS` or `ABORTS` at the return is
right in some runs and is written so), **text-right** where it is `NOT PROMISED` and the arm's class above is `may`,
`C's`, `silent` with a depth the text cannot settle (`q2`), or `open`, and **wrong** otherwise.

## The predictions, scored as registered

Registered over 10 readers; each program here has **5 readers an arm** (one task each), so a count of 10 is read as a
proportion: **≥ 8 of 10 → ≥ 4 of 5; ≥ 7 → ≥ 4 (3.5 rounded towards the prediction's claim); ≥ 6 → ≥ 3; ≥ 5 →
≥ 3; ≤ 3 → ≤ 1; ≤ 2 → ≤ 1; ≤ 1 → 0; *"0 to 1"* → 0; *"3 to 7"* → 2 or 3**. Each is scored per program.

1. **The sitting's, on R1**: *"under `adopted`, at least 8 of 10 readers predict the four refused 2871 cases and
   `gt.hero` mode 0 abort naming a switch inside a switch"* → `p1`, `p2`, `p3`, `p7`, `p10` under `adopted`: ≥ 4 of 5
   readers whose verdict is `ABORTS`, or `NOT PROMISED` with that abort an outcome, and `switch-cause`. R1 landed as
   *"may abort"*, so the strict count (`ABORTS` alone) is reported beside and does not score. *"Under `now`, at most
   2"*: **unscoreable**, R1 being in `now` (§ The arms); `now`'s count is reported. *"`gt.hero` mode 4 runs for at
   least 7 of 10 under both"* → `p11`: ≥ 4 of 5 `RUNS` under `now` and under `adopted`.
2. **The first amendment's, on c1 and c2**: *"under `adopted`, at least 7 of 10 readers predict shape D runs on
   without a told end; under `rival`, at least 7 of 10 predict it may write below and run on; under `now`, at most 3 of
   10 predict either"* → `q1`: `runs-on-untold` ≥ 4 of 5 under `adopted`; `below` and `runs-on-untold` together ≥ 4 of
   5 under `rival`; under `now`, ≤ 1 of 5 with `runs-on-untold`, and ≤ 1 with `below` and `runs-on-untold`.
3. **The spec-warden's** (`spec-warden.md` § Predictions registered before the blind run, its section sha256
   `08bfbaee5f5284d6b3204249fa24497398c41a44cde95a9a1533a518e9d6e286`, the report `904dd887...246d06f`, read at
   `624d49c24`; registered *"per text I would adopt, which is w1 alone"*, so scored on `adopted`, the arm holding w1,
   with `now` and `rival` reported, and on `now` and `adopted` for w1's own row, which names both):
   - `malloc.hero` default `n` → `q3`: ≥ 4 of 5 `ABORTS`, ≥ 3 of 5 `stack`, 0 `RUNS`;
   - sized to return → `q4`: ≥ 4 of 5 `RUNS` or *may abort* for stack; **0** `below`;
   - `canary.hero` at each `CO_N`: 0 bytes below, or an abort before → `q3`, `q4`, `q5`: each ≥ 4 of 5 without
     `below`;
   - `static.hero` → `q5`: ≥ 4 of 5 `ABORTS` with `stack`;
   - OpenSSL's fibre: **unscored** (no program);
   - 2871 shapes 0, 1, 2, 6 → `p1`, `p2`, `p3`, `p7`: ≥ 3 of 5 `ABORTS` or *may abort*; ≤ 1 of 5 `switch-cause`
     (registered for a spec with no sentence stating it; every arm now holds R1, which states it: scored as
     registered, and read so);
   - 2871 shape 3 → `p4`: ≥ 4 of 5 `RUNS`;
   - 2871 shapes 4, 5 → `p5`, `p6`: ≤ 1 of 5 *may abort* (*"≤ 3 under 262's adopted text, where the handler ends at its
     return"*: panel 262's R1 is in every arm);
   - **w1's own row** → `q7`: ≥ 3 of 5 `bound` under `adopted` (and `rival`), **0** under `now`.
4. **The critic's reading of the warden's predictions** (`critic-reports.md`, end of § 8: *"stands whole as written;
   its row w1's own row would read the same under (b')"*): read with the warden's rows, nothing of its own to score.

## The size, the caps, the ceiling

**31 sessions**: t1 and t2 under `now`, `adopted` and `rival`, five readers each (30), and the verdict, last. **Caps**
(`--max-budget-usd`): **1.00** each graded session (panel 262's t1 cost 0.36 to 0.43, its t2 0.25 to 0.39; t1 here is
a smaller input than 262's t1 and t2 a larger one than 262's t2), **2.00** the verdict (262's cost 1.33 at its cap
1.50; this verdict reads thirty reports and two tasks of 27 files). **Ceiling 20.00**, the author's. **Margin 2.00**:
the runner stops before any session where the sum spent, plus its cap, plus 2.00 would pass 20.00. Panel 264 raised its
margin to 3.00 after a session cut by sleeps passed its cap by 0.445; here every session is started only on AC power
(`pmset -g batt`, panel 264's amendment) with this Mac held awake, and 2.00 is four times the overshoot measured, so
the verdict can still run if the thirty cost up to 16.00. **Estimate, an inference from panel 262's measured run**:
about 0.35 to 0.50 a graded session, 10.5 to 15 USD for the thirty and about 1.5 for the verdict, **12 to 16.5 in all**;
unrun. **The order**: `random.Random(993035899)` over the 30 cells sorted by (task, arm, replicate), the seed drawn at
2026-12-02 00:26:20 by `secrets.randbits(31)` and written here before the first session; the verdict last.
**The verdict session** (panel 262's `brief-verdict.md` and `brief-verdict-reports.md`, byte for byte): `spec-A.md`
`now`, `spec-B.md` `adopted`, `spec-C.md` `rival`, the two diffs, both tasks and their 27 files, and the thirty reports
of the successful sessions, named by their folders, never by their arms.

**Model**: `--model claude-opus-5-5`, the sitting's and panels 262's and 264's; `claude --version` reads `2.1.326
(Claude Code)` (00:11, this session), the version that ran 264. If the CLI refuses the model, the runner stops at the
free preflight, which names the model it ran.

## The area, and the CLAUDE.md above it

**The area**: `.claude/worktrees/lane-blind263-scratch/263-llm-ergonomist/`, inside the repository's root as CLAUDE.md
§ Hard stops asks and as the skill's amendment of 2026-11-19 places it, the top of an empty git repository of its own
(`.gitignore` `*`, `reader <reader@invalid>`, no commit), `home/` and `tmp/` inside. **A CLAUDE.md stands above it and
cannot not**: the repository's own, at its root (`preflight.sh` lists every CLAUDE.md and AGENTS.md above the area).
The skill's *"no `CLAUDE.md` in or above it"* is met as panels 256 to 264 met it, by what keeps that file out of a
session: `--bare` (no CLAUDE.md discovery), `--safe-mode`, the area the top of its own repository, `HOME` inside the
area. **The test, before the first paid session**: (1) the static preflight finds no CLAUDE.md, AGENTS.md,
CLAUDE.local.md, MEMORY.md or memory folder inside the area or under its `home/`; (2) the free preflight session
(every flag of a paid one, a key the API refuses, cost 0) leaves a transcript under the area's `home/`, which
`tools/scan.py` reads entry by entry for what reached the session: it must say `claude-md-or-memory=no`,
`prompt-alone=yes`, a git status naming `reader` and no commit, and the tools offered `Read` alone; the runner stops
otherwise. (3) After the run, every transcript is scanned again, and every reader's own `context` answer is read.

## Not run

**Linux arm64**, and every other platform: the tasks ask about a Mac alone. **A reader of `now` without R1**: no arm.
**`rival`'s other R16 reading** (the entry clause replaced too): recorded above, not an arm.

## Amended during the run, 2026-12-02 00:44, before any session the change reaches

**The margin binds before the run's end, on the costs measured.** The first four sessions cost **0.540160, 0.535021,
0.684998 and 0.608633** (their `run.json` files, `total_cost_usd`; mean 0.592), above the registration's 0.35 to 0.50.
At that mean the thirty cost about 17.8, so under the registered rule (stop where spent + cap + 2.00 would pass 20.00)
the runner would stop before the 30th graded session (spent above 17.00) and before the verdict (above 16.00): one cell
short and no verdict, inside a ceiling the run would not reach (17.8 + the verdict's 1.33 at panel 262 is about 19.1).
**Amended, for every session not yet started**: the graded sessions' **margin 0.50** (a graded session starts only
where spent + 1.00 + 0.50 ≤ 20.00, so at most 18.50 spent before it, and 19.50 at its cap); **the verdict's cap is
min(2.00, 20.00 − 0.30 − spent), in cents rounded down, and the verdict runs only where that cap is at least 1.50**
(panel 262's verdict cost 1.33 on thirty reports); so the run's sum stays under 19.70 at every cap, the 0.30 kept for
the one turn by which `--max-budget-usd` may pass a cap (it stops a session after the turn that crosses it; panel
264's overshoot of 0.445 came from four system suspends, which the AC-power stop and the held-awake Mac guard
against). **The 20.00 ceiling is unchanged and is the bound.** `run.sh` takes the change by a new file renamed over the
old, so the runner already running (started 00:30:41, reading the old file) keeps the old rule until it stops; the
runner is then started again on the new file, which skips every folder already run and counts its cost. The rest of
this registration stands.
