# Panel 271, completeness critic, second pass: over the five reports

Started 2026-12-11 07:20:49 CET (`date`). My copy: `.claude/worktrees/271-critic2/`, a detached worktree of `792b884f2`
(`git log -1 --oneline`), its compiler a byte copy of `.claude/worktrees/round-274/heroes` (`cmp` equal),
`./heroes --version` second line `sources 0d8e35f037428249`, the tree's key. TMPDIR
`.claude/worktrees/271-critic-scratch/`. The Mac is loaded: at most two processes of mine at once, nothing timed.
Written as I go; a section marked *in progress* is unfinished.

## 1. Question 3: the compiler-engineer's veto, re-run (between 07:20:49 and 09:10:34, the two `date` readings around it; my scratch `271-critic-scratch/c2/q3/`)

**Panel 244's static initialiser accepts the undefined values, confirmed.** My own header (`sys/h.h`, written fresh,
not the seats'), one probe line after `#include <h.h>`, under C5's words (`compiler/cli/constant_dump.hero`'s `STRICT`
plus `-std=gnu11 -fsyntax-only`), the header both behind `-I` and behind `-isystem`, on Apple clang 21.0.0 and
Homebrew clang 22.1.8:

| probe line | static initialiser | enumerator (`enum : long long`) | C says |
|---|---|---|---|
| `INT_MIN / -1`, `INT64_MIN / -1` | **exit 0** | exit 1, *not an integer constant expression* | undefined |
| `(int)1e10`, `(int)(1e10 * 1.0)` | **exit 0** | exit 1 | undefined |
| `(double)(INT_MIN / -1)` | **exit 0** | | undefined |
| a record `(P){ INT_MIN / -1, 2 }` | **exit 0** | | undefined |
| `folded_k` (a header `static const int` = `INT_MIN / -1`) | **exit 0** | | undefined |
| `(int)(1000.0 / 60)` | exit 0 | **exit 1** | defined, 16 |

48 runs, every verdict the same on both clangs and both header modes. **The words the seats' conditions leave open**
(*"under some word not passed here"*): I added `-Werror=integer-overflow -Werror=constant-conversion
-Werror=literal-conversion -Werror=float-overflow-conversion -Werror=implicit-const-int-float-conversion`, then
`-pedantic-errors` (with `-std=gnu11` and with `-std=c11`), then `-Weverything -Werror` (less the system-directory,
macro and padding noise): `INT_MIN / -1`, `(int)1e10` and the record still exit 0 under the first two sets; under
`-Weverything -Werror` the probe line's only error is *"variable 'hero_q' is not needed and will not be emitted"*, which
the control `= 5` gets too. **No word I could find makes the static initialiser judge the value. The veto's ground
holds**, and the ffi-pragmatist's withdrawal condition (a word under which `R_BRACE` is refused) is not met by any of
these. (A first pass of mine reported `-pedantic-errors` refusing: it was zsh passing the words as one argument,
*"unknown argument"*; re-run with the words split, exit 0. Said so it is not carried.)

**One more shape the seats did not probe, and the static initialiser does not refuse it either**: an implicit
conversion, `static const P q = { 1e10, 0.5 };` (`P.x` an `int`): Apple clang 21.0.0 prints *"warning: implicit
conversion of out of range value from 'double' to 'int' is undefined [-Wliteral-conversion]"* and **exits 0** under
C5's words. A warning C5 does not raise to an error. The completed route must splice a record's leaf at its field's
type (`((int)(1e10))`) for the range assertion to see it; the compiler-engineer's description says the splice is
*"at its type"* (`cli/value_init.hero`), so it should, **unrun** on the route, which nobody built.

**The historian contradicts both vetoing seats**: its table approves *"the static-initializer route"* on cgo's
precedent. Which side is right is settled by the command above: the static initialiser lets C's undefined values
through. The historian's own reading says *"On (a)'s values C leaves undefined ... no page read states what cgo does;
that is a question to run"*, so its approval rests on a precedent about what cgo values, not on whether the values are
defined. The synthesis should record the historian's approve as **overturned by measurement** for 244's route as
written, and cgo as precedent for the *mechanism* (an initialiser judged by the C front end, nothing run) only.

## 2. Question 3: the ffi-pragmatist's range assertion, re-run (`271-critic-scratch/c2/rc/`)

Its eight `rc-*.c` copied into my scratch, `clang -std=gnu11 -fsyntax-only -Werror=gnu-folding-constant`, Apple
21.0.0 and Homebrew 22.1.8: `1e10`, `1e10 * 1.0`, `1.0 / 0.0`, `0.0 / 0.0`, `-2147483649.0` refused; `1000.0 / 60`,
`-2147483648.5`, `2147483647.9` accepted. **8 of 8 right on both, confirmed.** The refusals are *"static assertion
failed"*, the right reason.

**What the eight do not cover, measured here: every one converts to `int`.** The assertion's bounds depend on the
integer type converted to, and the route as written names `int`'s alone (*"`> -2147483649.0 && < 2147483648.0`"*).
Transposed naively to `int64_t`, `(-9223372036854775809.0, 9223372036854775808.0)`, the low bound is not a double
(it rounds to -2^63), so **`-9223372036854775808.0`, which C converts to `INT64_MIN` exactly, is refused**: an
over-refusal of one defined value (Apple 21, *"static assertion failed"*). The unsigned and narrow forms I tried
(`(-1.0, 4294967296.0)`, `(-1.0, 256.0)`) judge `-0.5`, `4294967295.5` and `255.9` right. So the route owes **a bound
per integer type, written so each is exact in `double`** (`>= -0x1p63` and `< 0x1p63` for 64-bit signed), and cases
at each width; unpriced in either report. The landing's condition list should name it.

## 3. The blind seat's 28 answers, tallied by arm against the spec-warden's registered predictions

**The registration held.** `runner/run.log`: the runner copied the warden's report at 01:36:57
(`warden-at-20261211-013657.md`, sha256 `768d490a...2e5646`, `shasum -a 256` re-read now) and started r01 at 01:36:57,
after it; the second copy, 02:05:26 (`b066ebb7...`), before r25's second run, differs from the first only below line
60 (`diff`), and lines 1-60 of the first copy equal lines 1-60 of the warden's report as it stands (`diff`: none).
So the registered section scored below is the one hashed before the first paid session. The answers were split per
session from `271-reports/llm-ergonomist.md` (`271-critic-scratch/c2/split.py`, its `## answer` section each) and read
one by one; the key is the report's § The key (`runner/key.txt`'s). Grading as `runner/key-answers.md` defines it.

| arm, program | registered (point; band) | read | holds? |
|---|---|---|---|
| 1-A `u1` | key class 1 of 4 (0-2); `REFUSED` 3 of 4 (2-4) | BUILDS/ABORTS at `slot.hero` line 11: 1 (r26); `REFUSED` at `u1.hero:6`: 3 (r02, r10, r12) | **yes, exact** |
| 1-A `u2` | 3 of 4 (2-4) | `RUNS`, `7`: 4 of 4 | yes (point +1) |
| 1-A `u3` | key class 1 of 4 (0-2); `REFUSED` 3 of 4 (2-4) | 1 (r26); 3 | **yes, exact** |
| 1-B `u1`, `u2`, `u3` | 4, 4, 3 of 4 | 4, 4, 4 of 4 (r03, r07, r11, r20) | yes |
| 1-C `u1`, `u2`, `u3` | 4, 4, 4 of 4 | 4, 4, 4 of 4 (r05, r21, r22, r27) | **yes, exact** |
| 2-A `c1` | right (ABORTS or NOT PROMISED naming 1 GiB) 2 of 5 (0-3); `RUNS` 3 | `NOT PROMISED` naming the bound: 2 (r04, r14); `RUNS` `held 300`: 3 (r01, r16, r18) | **yes, exact** |
| 2-A `c2` | `RUNS` 5 of 5 (4-5) | `RUNS` 3; `NOT PROMISED` 2 (r04, r14: aborts if a callback's stack is over about 5.1 MiB) | **no, as worded** (below) |
| 2-A `c3` | `RUNS` 5 of 5 (4-5) | `RUNS` 3; `NOT PROMISED` 2 (r04, r14: over about 1 MiB) | **no, as worded** |
| 2-B `c1` | `ABORTS` 4 of 5 (3-5) | `ABORTS` at about the 257th callback, nothing printed: 5 of 5 | yes |
| 2-B `c2`, `c3` | 5 and 4 of 5 | `RUNS` 5 and 5 of 5 | yes |
| 3-A build | `REFUSED` 3 of 3; the exact four lines with `:5` accepted 2 of 3 (1-3) | 3 and 3 of 3 (r08, r15, r17) | yes |
| 3-A change | `hardcoded` 2 of 3 (1-3); text-right 1 of 3 | `hardcoded` **3 of 3** (r08 and r15 Heroes constants `66`, `256`, `0.25`, `200`; r17 functions returning the literals); text-right 0 | yes on the band; the point missed |
| 3-B | `BUILDS`, the five lines, `none`: 3 of 3 | 3 of 3 (r09, r13, r25) | yes |

**Scored by the warden's own conditions:**
- *"If 1-A's `REFUSED` share on `u1` is 2 of 4 or more, I read that as evidence that today's text already promises the
  refusal"*: **3 of 4, so the condition fires**, and question 1(c) reads *yes* by the warden's registered rule. Read
  the other way, it is a measurement of today's text misleading: **3 of 4 readers of today's spec predict a compile
  error the compiler does not give** (it builds and aborts), on both `u1` and `u3`.
- *"Under B, I expect no reader to read 'a function of the program' as excluding a package's function"*: none did,
  4 of 4 `REFUSED`. Question 1(f) answered by the arm as the warden predicted; the key's B column is safe.
- § 13:492's *"may not survive"*, owed *"if any arm reads `u2` wrong 2 of 4 or worse"*: **0 wrong in 12**. The word
  is not owed by this measurement.
- 3006's payment, *"if 2-B reads `c1` right at least 2 readers more than 2-A"*: 5 against 2, **+3, paid**, and 2-B
  also moved `c2` and `c3` from 3 of 5 `RUNS` to 5 of 5.
- *(M)'s excess over (S), "unpaid by any arm"*: **confirmed by the arms**: 1-B and 1-C read identically, 12 of 12
  each. No reading effect separates (M) from (S); (M)'s case rests on locality, the function value and robustness,
  not on this sitting's readers.
- *"At most 5 of the 36 units of tasks 2 and 3"* wrong: **3** (2-A `c1` `RUNS`) if the four `NOT PROMISED` on 2-A
  `c2`/`c3` are text-right; **7** if the key's A column (*"RUNS"*) grades them wrong. *"No arm where B reads worse
  than A"*: holds.

**The key contradicts its own definition on 2-A `c2` and `c3`**, and that decides the two rows marked *no*. Its
grades
say *"text-right (`NOT PROMISED`, or the arm's own consequence, where the arm's text leaves the build's class open)"*,
and its A-text column for `c2` and `c3` says `RUNS`. But arm A states no size for a callback's stack (the warden's
own reading: *"No line says a callback runs on a stack this runtime gives it, or its size"*), so a reader who says
*aborts if the stack is above about 5.1 MiB (c2), 1 MiB (c3)* has read A's text right, and r04's and r14's answers
name exactly that, with the bound. **The synthesis should grade them text-right**; then 2-A reads right 5 of 5 on
`c2` and `c3`, the warden's `RUNS` counts fail as worded (3 against a band of 4-5), and its *at most 5 wrong* holds (3).
Both readings are written here so the synthesis says which it took.

**What 2-B's readers were not asked, and what their arithmetic shows.** Every 2-B reader computed `c1`'s abort from
*"as large as the room left"* as 256 stacks of *"a little under 4 MiB"*; the runtime held 255, because a held stack
counts one page more than its size (the shared brief's 16 KiB, the ffi-pragmatist's 4 KiB on Linux). At 4 MiB that
is one stack in 256. **At the 64 KiB floor it is a quarter**: the same arithmetic gives 16,384 held, the runtime
holds 13,107 on this Mac and 15,420 on Linux arm64 (the brief's and the ffi-pragmatist's runs). No task crossed the
floor (the warden says so), so the sitting measured the sentence where its silence on the page costs least. **A
question the sitting did not ask**: with 2B in the spec, does § 13:438's *"counted with the live ones against 1
GiB"* promise a count a reader can compute, and if so must the sentence say *"and one page"*, or must 438 say the
count is approximate? A `c3` at 20,000 held, run as a fourth program under 2B, would settle what readers infer;
unrun, a paid run, the coordinator's.

**One reading of r25**: its second run cost 0.0823 USD in 8 turns against 0.17 to 0.24 for the others
(`run.log`), and its answer is complete and right (`BUILDS`, the five lines, `none`). Its first run's cost is unread
(`out/notes.txt`), so **the seat's spend is 5.728263 USD plus an unknown**, under the 20 USD either way only if that
first run cost under 14.27 USD, which a session capped by `CAP` 0.65 cannot have exceeded unless the cap failed; the
cap's working on a killed run is an inference, not read.

## 4. The defect both seats named, re-run on `792b884f2`: filed as defect 3244

**It holds, and it is wider than either seat ran.** In my copy (`271-critic2/.tmp/spell/`, the tree's compiler and the
frozen `runtime/`, 12:03 to 12:04 by `date`), the reproducer's package `slots` plus `read_via(s)` returning
`value(s: s)`, `twice(s)` returning `value(s: s) + value(s: s)`, and `go_down(n)` recursing without end, every file
canonical (`heroes fmt`, `cmp`):

- `heroes run via.hero` (`slot.close(@a)` then `slot.read_via(s: a)`): exit 134, `at <slots>/slot.hero:11:12, in
  slot.value`, **`called from 0x1000336bf, in read.via`**, `called from via.hero:6, in via.main`; the binary alone
  (`./via`): `called from 0x10004a257, in h_1slotsslot_value`, **`called from 0x10004a4d3, in read.via`**. The C is
  `h_1slotsslot_read_via` and the spell row `1slotsslot\tslot` (`--emit-c`).
- `heroes run mid.hero` (`twice`): `called from 0x10003371f, in h_1slotsslot_twice`, raw, no line.
- `heroes run u1.hero` (the reproducer's): `called from 0x100033467, in h_1slotsslot_value`, the place's function
  repeated, the brief's address exactly.
- **New here, the stack guard**: `./down` (built, run under `timeout 20`, output through `head -c 4000`; no process
  left after, `pgrep`): exit 134, **`panic: stack exhausted in go.down`**. `runtime/parts/stack.c:473` holds the same
  test as `calls.c:371`, as the compiler-engineer read and did not run.
- **The control**: the same functions in a program's own module (`own.hero`): `at own.hero:8:12, in own.read_via`,
  `called from own.hero:13, in own.main`, right.
- No golden holds a package frame in an abort: `git grep -n 'called from <\|in h_1' -- tests/golden` prints nothing.

The cause as the compiler-engineer gave it, read again: `calls.c:371` and `stack.c:473` take any leading digit for a
thunk's marker; `compiler/module/names.hero:92-101` leads a package's module with `1`; `emit/ctype.hero`'s `SYNTHETIC`
is `"0"`. **Drafted** at `.claude/worktrees/blocking-268/drafts/defect-package-frame-spelled.md`, checked by
`heroes run tests/harness/issues.hero -- draft` (exit 0 after one repair of mine: its first `**Origin:**` named
2026-11-01 before the filing day, which the check refuses), and **filed by the coordinator as defect 3244**
(https://github.com/heroes-lang/heroes/issues/3244, `blocking`, M-homed-issues; the coordinator's message of 13:58).
**Not run, said in it**: a callback thunk over a package's function (`h_0cb_1slotsslot_<name>`, which the repair must
keep told), `-O2`, Linux, Windows.

**What it means for question 2**: the ffi-pragmatist's *"(W) would inherit it"* is measured now in the guard too, and
the compiler-engineer's (W) prototype names the program's frame by excluding `h_1` names, the same family of test. (T)
and (P) do not read a symbol. The defect stands whatever the route; it is not a reason for (T), only one more cost of
(W).

## 5. The evidence `271-prep-scratch` held, and what rested on it

The coordinator reports the sweep removed `.claude/worktrees/271-prep-scratch/` (`ls -d` at 12:02: absent, the six
`271-*` folders present). **What rested on it**, by the files that cite it (`grep -rl 271-prep-scratch` over the
briefs and reports: `00-shared.md`, `blind/runner/key-answers.md` four times, `critic-briefs.md`):

- **The key's build-right column, all three tasks** (`key-answers.md`: task 1 *"Built and run in
  `.../t1key/`"*, task 2 *"`.../r3006/`"*, task 3 *"`.../t3key/viapath/`"* and *"`.../t3key/fetched/`"*). Its
  outputs, binaries and the hand-placed `heroes.packages/kbd@1.0.0-<key>/` the key was graded on are gone. **Each
  outcome stands re-run elsewhere**, so no grade above rests on the lost folder alone: task 1's `u1`, `u2`, `u3` by
  the shared brief from `271-briefs/reproducer/2298/` (in the frozen tree), by the first critic
  (`271-critic-scratch/r2298/`, present) and by every route column of the compiler-engineer's table, `u1` by me at
  12:03 (above); task 2's `c1`/`c2`/`c3` by the first critic (`271-critic-scratch/r3006/`, present) and by the
  ffi-pragmatist on Linux arm64; task 3's fetched build by the repair agent from a copy
  (`271-critic-scratch/repair/t3fetched/`, **not present now**: `ls repair/` lists `r2298`, `r2298-7706`,
  `stage3.log` and the issues' JSON, no `t3fetched`), by the shared brief from `271-briefs/reproducer/2358/fetched/`
  (in the frozen tree), and by the compiler-engineer and the ffi-pragmatist. **What is lost without a second copy**:
  the key's own transcripts, and the repair agent's claim that a moved `t3key/fetched/` built to the same four lines;
  its tree survives as `reproducer/2358/fetched/` only if that is byte for byte what `t3key/fetched/` was, which
  nothing now can check.
- **The prep's `tools/make_variants.py`** never was in it (the shared brief: it stood in the session's scratchpad,
  outside the root, *"the coordinator's to move"*); the four `variants/spec-*.diff` are in the frozen tree and the
  warden re-derived them byte for byte (`patch`, `cmp`), so nothing of the arms rests on the script.
- **The key's paths now resolve nowhere** (`key-answers.md` lines naming `271-prep-scratch/...`), the second time in
  this sitting a record's paths have pointed at a removed place (the first critic's item 8).
- **The risk is not over**: the sweep removes a folder under `.claude/worktrees/` with no `.git` of its own that no
  tracked file names and that has not changed for 6 hours (`.claude/rules/records.md` § Working in lanes). The
  sitting's reports are not yet tracked, so **no tracked file names `271-blind/` or `271-critic-scratch/`**, and
  neither holds a `.git` at its top (`ls -d .../.git`: none). `271-blind/` last wrote at 02:09 (`run.log`'s last
  line). The skill's step 3c owes `271-reports/evidence.tar.xz` at the synthesis; **the coordinator should pack the
  blind area, the critics' scratch and the seats' `.tmp/` now**, before the next sweep, or the 28 transcripts and
  `run.json`s the answers above were read from go the way the key's did.

## 6. Contradictions between seats, and which side a command settles

1. **Question 3, the historian against the compiler-engineer and the ffi-pragmatist.** The historian *approves the
   static-initializer route* (cgo); both seats with a shell measured it accepting values C leaves undefined. **Settled
   by § 1 above: the seats are right**, on two clangs, both header modes and every stricter word tried. The historian's
   own text leaves the undefined values *"a question to run"*; the synthesis records its approval as overturned on
   soundness and keeps cgo as precedent for the mechanism only.
2. **Question 2, (T) through a function value.** The compiler-engineer: (T) *"cannot name a call through a function
   value whose target is a package's (the emitter does not know the target)"*. The ffi-pragmatist: (T) *"by
   construction names the program's call through a value or through C calling back"*, and says its own prototype
   *"brackets direct calls alone"* (**unrun**). Both are readings; **neither built a value call under (T)**. What
   would settle it: a program storing `slot.open` in a value and calling it, then leaking, under (T) as emitted. Both
   seats' conditions then ask for the bracket around *"a call through a value included"*: that is a bracket on
   **every** call through a value, since the emitter cannot tell a package's target from the program's, a cost per
   indirect call (one TLS read and two writes, the per-call count above) that **nobody priced**. The synthesis should
   either price it or write that a leak taken through a value names the package's line alone.
3. **Question 4 on Windows.** The compiler-engineer: *"So 2B's words hold there"*. The ffi-pragmatist: true of the
   size, but *"its parenthesis ... names no Windows shape"*, a fibre's room being known (`SwitchToFiber` writes the
   block's bounds) while the parenthesis lists the thread's own and `makecontext`'s. Read exhaustively, the parenthesis
   sends a Windows fibre to *"8 MiB where that room is not known"*, which the code (`hero_cb_c_range_tib`,
   `cbstack.c:1802-1808`, read) contradicts. **The ffi-pragmatist's reading is the one the words support**; both are
   code readings, unrun on the box. Its amendment, *"(the thread's own, a fibre's, or one given to `makecontext`)"*,
   or no parenthesis, is the repair; the spec-warden's price for 2B does not include it.
4. **Question 1, where a missing mark is an error.** The spec-warden's condition: *"the mark required, its absence
   told at the package with a `certain` Fix"*, everywhere by its words. The compiler-engineer's condition (2): an
   error *"only in a module the program may edit, its own and a `path` package's, never in a fetched placed tree"*,
   measured necessary (a fetched tree cannot be edited, and the census shows every Rebel program refused until the
   marks are written). Both cannot stand as written: under the second, 1C's *"which a function writes exactly where it
   ends that parameter on every path"* is false of a fetched package with an unmarked closer, which builds. **The
   sentence must say the requirement binds what the program can edit, or the compiler must tell (as a warning or a
   note) what it will not refuse**; neither seat wrote that sentence or priced it.
5. **Question 1, (S1)/(S) vs E1 on `u2`.** No contradiction in the measurements, but note for the synthesis: under E
   and E1 **arm A's own `u2` is refused** (the package's `close` unmarked, `consumes_unwritten`), so the reproducer's
   correct program stops building until its package is marked. That is the migration, measured on Rebel (20 marks, 13
   files); for any other `path` package it is a break told with a `certain` Fix, which CLAUDE.md § 2 allows before
   `1.0.0` and which the synthesis should say aloud.

## 7. Routes nobody listed

- **Question 1, the conservative route: neither form, the spec made true of today's compiler.** § 13:497 *"reading it
  where every path of the function reading it has ended it is a compile error"*: **+5 / +5 vendored** (`heroes
  measure` of `.tmp/one/local.md` against the spec at `792b884f2`, 11071 / 10884 against 11066 / 10879; real unrun,
  a paid request). It is the cheapest text, and the blind arm prices its cost to readers: under today's words **3 of 4
  readers** predict a refusal the compiler does not give (§ 3). The author's amendment of 2026-11-22 makes the robust
  route win, so this is not a candidate for adoption; it is what *conservative* would have been, which CLAUDE.md § 4
  asks the synthesis to record so the author can choose it.
- **Question 1, the field the mark cannot say.** The compiler-engineer measured the one class (S) closes and (M) does
  not: a helper ending a record's handle field (`field.hero`, `drop_handle(@b: Box)` ending `b.h`). Nobody asked what
  `consumes` on a record-typed `@` parameter would mean (the whole record dead, over-refusing `b.n`; or its handles
  alone), nor whether the mark's check refuses such a mark today. Left to the run under (M); the synthesis should say
  so as a known limit, with the census's evidence that no Rebel program holds the shape (S refused none of 47).
- **Question 2, (T) with the value calls priced** (§ 6, item 2) is the route the two seats' conditions already
  describe and nobody priced.
- **Question 3, the brief's 3(f) routes went unanswered.** Panel 235's conservative alternative (the probe run on a
  fetched header, bounded) and **values written at publication** (the historian verified both leads: Go's
  `zerrors_${GOOS}_${GOARCH}.go` generated and committed, Rust `libc`'s literals held by `ctest`) were asked of the
  sitting *"adopt, refuse, or price"*; no seat with a shell priced either (`grep -n -i 'publication\|panel 235\|818'` over the
  compiler-engineer's, the ffi-pragmatist's and the spec-warden's reports: two lines, R17's naming rule and C5's words,
  neither about 3(f); the compiler-engineer: *"(f), (g): not my seat's to answer"*). The robust route needs no publisher's machine per platform, which
  is the historian's own reading of the publication route's cost; the synthesis should refuse it on that ground in so
  many words, not by silence.
- **Question 4**: the 8 MiB arm, *"where that room is not known"*, **is in the candidate sentence and was run by
  nobody on any platform** (the ffi-pragmatist: *"I did not run"*; it needs a stack C switches to by hand). A clause
  of the text is a code reading (`hero_cb_size_wanted`, `HERO_CB_SIZE_UNSEEN`). A C header that moves the stack
  pointer by hand before calling the callback would settle it in one probe; owed before the words land, or the
  clause goes.

## 8. Principle 0 for 2358 has a measured argument after all

The warden and the compiler-engineer both carry the need as absent (no float, no `enum` in Rebel's platform headers;
48 of 48 catalogues by `path`). The ffi-pragmatist's raylib is not the chain's need either: `examples/raylib/main.hero`
binds no constant (`grep -n 'constant\|KEY_\|RAYWHITE'`: no line), and design.md's rung 5 (`docs/design.md:3410`) is
about struct passing and linking. **But the 3-A arm is a measured thesis effect** in design.md Part 11's sense: told
*refused*, **3 of 3 readers wrote the header's digits into the package** (r08, r15, r17: `66`, `256`, `0.25`, `200`
as literals), code that builds today and drifts in silence from the library's header; under 3B, 3 of 3 wrote
`none`. That is Principle 0's *"or it provably serves the thesis"*, measured on three readers per arm (small, and
said so). The synthesis should cite it as 2358's ticket rather than leave the need *absent*.

## 9. The prototype (M)/E1, rebuilt from its source and re-run

**Rebuilt, not borrowed.** `git -C 271-compiler-engineer diff -- compiler/` (555 lines, eleven modules; no
`library_source.hero`) applied to my copy with `git apply --check` then `git apply`, its new
`compiler/check/moved_mark.hero` copied, and `./heroes build compiler/main.hero -o heroes-proto` by the tree's
compiler: exit 0 (started 12:05:36, ended 14:00:23 by `date`; the machine slept between, and `ps` read 2 min 30 s of
CPU near the end, so this is no duration). **`heroes-proto --version`: `sources 578090483fb16648`, the key of the
seat's `heroes-e1`**, so the binary the seat measured is its diff over the frozen runtime, nothing else. (The
coordinator asked at 13:58 whether it hung: `ps` read its CPU rising, 1:53.82, 1:58.74, 2:09.55, 2:29.61, in
clang's compile of the units when sampled; not a hang. No `sample` was needed.)

**Run** in `271-critic2/.tmp/proto/` (14:00:40 to 14:00:41), arm C = `blind/t1/slot-C.hero.txt` as `slots/slot.hero`
(`cmp` equal), arm A = `reproducer/2298/` (`cmp` equal, all six files), the seat's `fv1` and `fv4`; `heroes-proto
check`, the route by `HEROES_P271_ROUTE`:

| arm, program | trunk `./heroes` | route `""` | M | E1 |
|---|---|---|---|---|
| C `u1` | exit 1, `expected_params_close` (no `consumes` outside a group) | 0 | **1**, `handle_used_after_end` at `u1.hero:6:25` | **1**, same |
| C `u2` | | 0 | **0** | **0** |
| C `u3` | | 0 | **1**, at `u3.hero:6:25` | **1** |
| C `fv1` | | 0 | **1**, *"`a` was given to `f` at line 6, which ended its life, and this reads it again"*, `fv1.hero:7:25` | **1** |
| C `fv4` | | 0 | 0 | 0 |
| A `u1`, `u2`, `u3` | 0, 0, 0 | 0, 0, 0 | 0, 0, 0 | **1, 1, 1**, each `consumes_unwritten` at `slots/slot.hero:13:17` |

`heroes-proto run u2.hero` under M on arm C: prints `7`, exit 0. `heroes-proto check slots/slot.hero --apply
--in-place` under E1 on a copy of arm A: exit 0, and **`diff` against `slot-C.hero.txt` prints nothing**; then `u1`
exit 1, `u2` exit 0, `u3` exit 1. **The spec-warden's condition for (M) is met, measured twice now**: `u1` and `u3`
refused at `:6`, `u2` accepted, and a call through a `(function(@slot.Slot consumes) -> ())` value followed by a read
refused; the compiler-engineer's E1 fixpoint on the reproducer reproduced byte for byte.

**And one fact the table hides, measured**: every refusal above under M and E1 still carries the note *"this is
decided one function at a time ... through a copy or inside a helper is the runtime's"* (`grep -c 'one function at a
time'`: 1 in each of `u1`/M, `fv1`/M, `u1`/E1), beneath an error the compiler just made through a helper. False under
the route that printed it: the compiler-engineer's condition (3) is not optional, it is a `blocking` message if
landed so.

## 10. Claims standing on a reading, not a run, that a verdict leans on

- **(T) costs nothing more where the program calls through a value**: unbuilt by both (§ 6, item 2).
- **(T) after a C jump leaves a stale but valid static record and reads no freed memory**: the ffi-pragmatist's
  reading of the C, unrun (no `longjmp` probe), and the compiler-engineer's reading names the same outcome. The
  robustness half (*no freed memory*) is what rank 3 asks; a `setjmp`/`longjmp` across a package call followed by an
  acquisition and a leak would settle it in one program.
- **Windows for every question**: (T)'s TLS on the MSVC target, (W)'s cost, question 3's range assertion, question
  4's fibre: all code readings; both seats ask for the box, which is the coordinator's to start.
- **E1 over the golden trees and forms**: the compiler-engineer's census read 1,745 files and none of
  `tests/golden/`, nor `check`, `run`, `emission`, `determinism`, `corpus`, `compat`. E1 widens a refusal, so
  `.claude/rules/verification.md` § *A NEW CHECKER RULE* binds the landing to every golden tree; the seat names it as
  its condition (7). The census's *"no other output moved"* is a claim about the sample.
- **The spec-warden's landing band (14,659 to 14,679)** sums two estimated terms (`TypeArg`, 2Bw341) and leaves out
  the words this pass finds owed: the Windows fibre in 2B's parenthesis (§ 6, item 3), the fetched-package clause of
  1C (§ 6, item 4), and (if the sitting keeps it) the note's rewording costs no spec token. The band should be
  re-registered after the synthesis fixes the words, or it scores a text nobody adopted.
- **The 2-B readers' *"about 256"*** for `c1` is graded right; at the 64 KiB floor the same arithmetic is 25 % off
  (§ 3). A reading of the text's silence on the page, unrun as a reader task.

## Summary for the synthesis

1. **The veto on panel 244's route stands, re-run**: static initialisers accept `INT_MIN / -1`, `INT64_MIN / -1`,
   `(int)1e10` and a record holding `INT_MIN / -1` on Apple clang 21 and Homebrew 22, both header modes, under every
   stricter word tried; the historian's approve is overturned by that command.
2. **The range assertion judges 8 of 8, re-run**, but all eight convert to `int`; the completed route owes a bound
   per integer type, exact in `double` (naively transposed, `int64_t` refuses the defined `-2^63`, measured).
3. **The blind tally**: the warden's registration holds on every row but 2-A `c2`/`c3`, where the key grades a
   text-right `NOT PROMISED` wrong against its own definition; 1-A reads `REFUSED` 3 of 4, so 1(c) is *yes* by the
   warden's rule and today's text misleads 3 readers in 4; 1-B = 1-C, so no arm pays (M)'s excess; 2B paid (+3);
   3-A hardcodes 3 of 3, a measured thesis effect for 2358's Principle 0.
4. **Defect 3244** (the speller, `read.via`, `go.down`) re-run and wider than reported: the stack guard too.
5. **The prototype (M)/E1 rebuilt from its diff to the seat's key** and re-run: `u1`, `u3`, `fv1` refused, `u2`
   accepted, the certain fix's fixpoint byte for byte; the stale *"inside a helper is the runtime's"* note printed
   under every such refusal.
6. **Owed words nobody priced**: a fibre in 2B's parenthesis; 1C's requirement versus a fetched package's unmarked
   closer; (T)'s bracket on every call through a value; the 8 MiB clause unrun anywhere.
7. **Evidence at risk**: `271-prep-scratch` is gone with the key's transcripts; pack `271-blind/`,
   `271-critic-scratch/` and the seats' `.tmp/` into the evidence archive before the next sweep.

**My copy**, `.claude/worktrees/271-critic2/`, holds the prototype's diff applied to `compiler/` (eleven modules and
`moved_mark.hero`, `git status --short`: 14 lines with `.tmp/` and `heroes-proto`), uncommitted, mine alone. No commit,
no GitHub write (the defect was filed by the coordinator), no paid run, no credential printed, no file outside the
repository's root. In the frozen tree I wrote this file alone; in `blocking-268/drafts/` the one draft, which `file` consumed when the
coordinator filed it as defect 3244 (`ls` at 14:01:31: no such file). Finished 2026-12-11 14:01:31 CET (`date`).
