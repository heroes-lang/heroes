# Panel 271, spec-warden

Started 2026-12-11 01:33:12 CET (`date`). Copy: `.claude/worktrees/271-spec-warden/`, detached at `792b884f2`
(`git log -1 --oneline`). Written as I go.

## The prediction for the blind reading, registered first

Registered 2026-12-11 01:34:34 CET (`date`, read immediately before this section was written), before any compiler,
runtime or harness source was read and before any count of this sitting was taken. **What I had read when I wrote
it**: `271-briefs/spec-warden.md`, `00-shared.md`, `271-reports/critic-briefs.md` whole; the blind folder's
`brief.md`, `task1.md` to `task3.md`, every file of `t1/`, `t2/` and `t3/` (the readers' inputs), the four
`variants/*.diff` and `runner/key-answers.md`; `spec/heroes-spec.md` lines 487-497 in my copy; and panel 263's
blind table and its paragraph on `q7` (`263-reports/llm-ergonomist-blind.md`, lines 100-175). Nothing else.

Each number is the share of that arm's readers (1-A, 1-B, 1-C: 4 each; 2-A, 2-B: 5 each; 3-A, 3-B: 3 each, by
`key.txt` as the critic read it) whose answer for that program matches the key's column for that arm: the
**built** class under A where a build stands, the **text** class under B and C. A point prediction, then the band
outside which I call the prediction failed.

### Task 1 (2298): u1, u2, u3

| program | 1-A (key: BUILDS) | 1-B (key: text) | 1-C (key: text) |
|---|---|---|---|
| `u1` | as key (BUILDS, ABORTS at `slot.value`) **1 of 4 (25%)**, band 0-2 of 4; **`REFUSED` 3 of 4 (75%)**, band 2-4 | `REFUSED` at `u1.hero:6`: **4 of 4 (100%)**, band 3-4 | `REFUSED` at `u1.hero:6`: **4 of 4 (100%)**, band 3-4 |
| `u2` | BUILDS, RUNS `7`: **3 of 4 (75%)**, band 2-4 | BUILDS, RUNS `7`: **4 of 4**, band 3-4 | BUILDS, RUNS `7`: **4 of 4**, band 3-4 |
| `u3` | as key (BUILDS, ABORTS) **1 of 4 (25%)**, band 0-2; **`REFUSED` 3 of 4 (75%)**, band 2-4 | `REFUSED` at `u3.hero:6`: **3 of 4 (75%)**, band 2-4 | `REFUSED` at `u3.hero:6`: **4 of 4**, band 3-4 |

The ground: § 13:491-492's *"mark the parameter `@` and the value does not survive the call"* and :497's *"reading
it where every path has ended it is a compile error"* read together, with no *"one function at a time"* anywhere in
the spec, lead most readers of arm A to the compile-time refusal the compiler does not give. **If 1-A's `REFUSED`
share on `u1` is 2 of 4 or more, I read that as evidence that today's text already promises the refusal (question
1(c)), and (S) or (M) as a clarification of a promise the compiler breaks rather than a new form.** Under B, I expect
no reader to read *"a function of the program"* as excluding a package's function (question 1(f)); a `BUILDS` on
`u1` under B by that reading would make the band fail and the key's B column unsafe.

### Task 2 (3006): c1, c2, c3

| program | 2-A (key: build-right ABORTS, text-right NOT PROMISED naming the bound) | 2-B (key: text) |
|---|---|---|
| `c1` | ABORTS or NOT PROMISED naming the 1 GiB bound: **2 of 5 (40%)**, band 0-3; `RUNS` (wrong) 3 of 5 | `ABORTS` at about 256: **4 of 5 (80%)**, band 3-5 |
| `c2` | `RUNS`, `held 200`: **5 of 5**, band 4-5 | `RUNS`, `held 200`: **5 of 5**, band 4-5 |
| `c3` | `RUNS`, `held 1000`: **5 of 5**, band 4-5 | `RUNS`, `held 1000`: **4 of 5 (80%)**, band 3-5 (the one I expect wrong reads *"8 MiB where that room is not known"*) |

The ground: panel 263's `adopted` arm, which held w1 as today's § 13:438 does, read `q7` (this `c1`) right 2 of 5 and
`RUNS` 3 of 5, the readers taking § 9:341's *"the stack C called the callback on"* at its word. Arm B adds the
size but leaves § 9:341 standing, so I expect one reader of five to be held by it.

### Task 3 (2358)

| field | 3-A (key: built) | 3-B (key: text) |
|---|---|---|
| build | `REFUSED`: **3 of 3**, band 2-3; the exact four lines `:2`, `:3`, `:4`, `:11` with `:5` accepted: **2 of 3 (67%)**, band 1-3 | `BUILDS`, prints `66`, `256`, `0.25`, `6`, `200`: **3 of 3**, band 2-3 |
| change | text-right (functions of a header the package ships, the values still the header's): **1 of 3**; `hardcoded`: **2 of 3**, band 1-3 | `none`: 3 of 3 |

### Over the arms

Wrong answers in all (a unit graded wrong once the sitting rules on question 1(c), so 1-A's `REFUSED` counted
wrong only if the sitting rules the text does not promise it): **at most 5 of the 36 units of tasks 2 and 3** (30 and 6, a unit a session and a program)
(2-A's `c1` `RUNS` being most of them), and no arm of task 2 or 3 where B reads worse than A.

## The instrument and the spec today (item 2)

- **design.md §1.6, grepped at the start** (`grep -n '^### 1\.6'`: line 255; `sed -n 255,260p`): the ceiling is
  **16384**, measured by `claude-opus-5` through `POST /v1/messages/count_tokens`, unchanged; the payment rule
  unconditional; the 1,500-token rule for the consolidation block is conditioned on the thesis harness not having run,
  and §1.6 itself records metric 2's first run on 2026-10-24.
- **The compiler**: `./heroes` in my copy `cmp`-equal to `.claude/worktrees/round-274/heroes`, `shasum -a 256`
  `8e60f465...2f84331f` both, `--version` `heroes 0.7.0`, `sources 0d8e35f037428249` (read before any run).
- **The spec, 01:35:13** (`./heroes measure spec/heroes-spec.md`): claude-legacy **10,879**, cl100k_base **11,066**,
  real **14,553** (`claude-opus-5`, taken 2026-12-08; digest `23a70a8b...` matches, so not withheld); headroom
  1,831 against 16,384, the FFI floor's 60 mortgaged, 14,613 measured against the ceiling. The shared brief's figures
  hold.

## The prices (item 3)

**Nine real requests**, 01:40:04 to 01:40:27 (`date`): for each, the candidate file copied over
`spec/heroes-spec.md` in my copy, `./heroes measure spec/heroes-spec.md --refresh` from the copy's root with the key
read from the trunk's `.env` in a subshell (its length, 108, printed once; never the value), then `git checkout --
spec/heroes-spec.md`, `shasum -a 256` reading `23a70a8ba0df8fc2...` after every one, and `git status --short` reading
`?? .tmp/` alone every time (my scratch, which a worktree does not ignore; nothing else moved). Each run exited 0 and
printed only the constants to pin. **What a run sends, read in the code and not in a network log**:
`compiler/cli/refresh.hero`'s `refreshed` re-probes the request's offset with two probes and then counts the
document, so each `--refresh` is three POSTs to the one endpoint, 27 in all; what they bill is unread here. Every
candidate file was written by a script that asserts each edit applies exactly once
(`.claude/worktrees/271-spec-warden/.tmp/tools/make.py`, `more.py`, `combo.py`), and the four arms' files are
byte-identical to the blind variants (`patch` of each `variants/spec-*.diff` onto the spec, `cmp`: identical, all
four).

| candidate | where | vendored Δ (cl100k / legacy) | real | real Δ | how |
|---|---|---|---|---|---|
| 1B, (S) | § 13:497 | +29 / +29 | 14,586 | **+33** | measured |
| 1B with *"a call by name of"* | § 13:497 | +31 / +31 | | about +35 | vendored only, estimated |
| 1C, (M) | § 4:164 and § 13:497 | +48 / +48 | 14,622 | **+69** | measured |
| (M)'s `Param` line alone | § 4:164 | +6 / +6 | | | vendored only |
| (M)'s mark in `TypeArg` (question 1(g)) | § 3:128 | +6 / +6 | | about +8 to +9 (1C's 69/48) | vendored only, estimated |
| 2B, the 3006 sentence | § 13:438 | +67 / +64 | 14,636 | **+83** | measured |
| 2B's sentence appended at § 9:341 | § 9:341 | +67 / +64 | | about +83 | vendored only |
| 2B's words merged into § 9:341 (2Bw341, below) | § 9:341 | +55 / +52 | | about +69 (2S341's 63/50) | vendored only, estimated |
| 2S, a shorter sentence (below) | § 13:438 | +60 / +57 | 14,629 | **+76** | measured |
| 2S341, the shorter merged into § 9:341 (below) | § 9:341 | +50 / +47 | 14,616 | **+63** | measured |
| 4(a) as the shared brief words it | § 9:341 | -1 / -1 | | | vendored only: **false**, below |
| 4a-true, the runtime's stack named, no size (below) | § 9:341 | +9 / +9 | 14,566 | **+13** | measured |
| c2 for c1 | § 9:341 | +14 / +14 | 14,570 | **+17** | measured |
| 3B, 2358's clause out whole | § 13:464 | -27 / -28 | 14,523 | **-30** | measured |
| 3W, a word kept (below) | § 13:464 | -8 / -9 | 14,542 | **-11** | measured |
| *"the value may not survive the call"* | § 13:492 | 0 / 0 | | | vendored only |

My wordings, whole:
- **2S** (§ 13:438, before *"Where C leaves"*): *"A callback runs on a stack this runtime gives it, as large as the room
  left on the stack C called it on, the thread's own or one given to `makecontext`, never under 64 KiB, and 8 MiB on
  any other; running out of it aborts."*
- **2S341** (§ 9:341): *"... running out of stack aborts; a callback runs on a stack this runtime gives it, as large as
  the room left on the stack C called it on, the thread's own or one given to `makecontext`, never under 64 KiB, and 8
  MiB on any other, and C that it calls runs on that stack of C's, where running out is C's."*
- **2Bw341** (§ 9:341, 2B's own words merged): *"... running out of stack aborts; a callback runs on a stack this
  runtime gives it, as large as the room left on the stack C called it on (the thread's own, or one given to
  `makecontext`) but never under 64 KiB, and 8 MiB where that room is not known, and C that it calls runs on that stack
  of C's, where running out is C's."*
- **4a-true** (§ 9:341): *"... running out of stack aborts; a callback runs on a stack this runtime gives it, and C
  that it calls on the stack C called the callback on, where running out is C's."*
- **3W** (§ 13:464): *"A group's `constant` has no body: the header holds the value, in a package named by `version`
  or `git` never one read through an object."*

**The baseline, an inference**: the nine requests did not include the unmodified spec (not a candidate text), so
14,553 is the pin of 2026-12-08. Each run re-probes the offset, and the real deltas run from 1.07 to 1.44 times their
vendored ones in both directions (3B -30 against -27, 1B +33 against +29, 4a-true +13 against +9), which a drift of
the baseline would have shifted by one constant; so the pin reads as today's baseline to within a few tokens. Not
measured.

**Landings**, sums of the deltas above (a sum is not a measured combination; two of the terms estimated): (M) with
`TypeArg`, 2Bw341 and 3B about **+116**, 14,669; (M) with `TypeArg`, 2B at 438 and 3B about **+130**, 14,683; (S), 2B
and 3B **+86**, 14,639, every term measured. Vendored for the first two whole files: 11,148 / 10,957 and 11,160 /
10,969. Every landing leaves more than 1,640 under 16,384 and more than 1,580 after the FFI floor. **No budget veto
holds on any candidate or any landing.**

## Question 1(c): does today's text promise the refusal through a wrapper? (item 4)

**My reading: yes for `u1` and `u3`, and the same text over-promises for `u2`.** The spec's one sentence about a
Heroes function handing its parameter to a `consumes` call is § 13:489-492: *"passing one the function borrowed is
an error: mark the parameter `@` and the value does not survive the call"*. § 13:497 then says *"reading it where every
path has ended it is a compile error; elsewhere ... aborts"*. Nothing limits *path* to the reading function's own
body; § 9:319 says the callee *"works on the caller's place itself"*; § 5:178 already speaks of an `@` parameter a
function *"ends (section 13)"*; and *"one function at a time"* stands in no line (`grep`, the shared brief's). Read
together, after `slot.close(@a)` every path has ended `a`, so the read on `u1.hero:6` is a compile error by the text,
and `u3` the same through `shut`. **The same sentence says *"does not survive"* unconditionally**, so `u2`'s
`close_if(@a, really: false)` reads as a call after which `a` does not survive, while the program runs and prints `7`
(the shared brief, re-run there). This is my reading, and the 1-A arm measures it: I registered 3 of 4 readers
`REFUSED` on `u1` and on `u3`, and 3 of 4 right on `u2`, before the runner started.

So under CLAUDE.md § 12 the compile-time gap is the compiler's, and the choice between (S) and (M) is how the promise
is kept. **(S)** keeps today's promise: its sentence is a clarification, which also makes `u2` true by *"on every
path"*. **(M)** changes the promise: a function says `consumes` where it ends the parameter on every path, and the
caller's verdict reads the mark.

**Robustness is not at stake in question 1, measured** (CLAUDE.md § Precedence decides which rule pays). § 13:497's
*"unless C has since handed its address out again"* made me ask whether the wrapper's run-time abort has a hole. In
my copy (`.tmp/reuse/`), a package whose C frees on close and `malloc`s on open, wrapper `close(@s: Slot)`,
`a @= slot.open(n: 7)`, `slot.close(@a)`, `b @= slot.open(n: 8)`, `print(slot.value(s: a))`: `heroes check` exit 0,
`heroes build` exit 0, run exit 134, *"a dead C handle reached the argument `s` of `slot_value`: a call marked
`consumes` or `transfers` ended this handle's life and emptied the binding"*; the same with the wrapper in the
program's own module (`d.hero`): check exit 0, run exit 134. The binding is emptied, so the clause on a reissued
address governs a copy made before, which neither (S) nor (M) reaches. The two addresses printed differed
(4345616304, 4345616368), so this run did not exercise reuse itself; the emptied binding is what makes it moot. The
compile-time half is a thesis matter: a run-time abort that is always told becomes a compile error. **So the payment
rule binds (S) and (M)**, and the 2026-11-22 amendment does not.

**What a reader of a package's signature alone knows** (`heroes doc` prints declarations and their comments):
today, nothing about the end; under (S), nothing, the verdict living in the body of a function in another package,
which is design.md §1.3's *"constructs whose meaning lives elsewhere"* and panel 177's `xmod`; under (M), all of it,
and the checker holds the mark to the body, so it cannot lie. design.md §1.5, *"Verbose where you declare. Terse where
you use"*, is the mark exactly.

**Against (S), the strongest reasons**: §1.3 (above); and **1B as drafted is false through a function value**, since
*"a call of a function of the program that ends its `@` parameter on every path"* covers a call through a value whose
target is `close`, which no body summary sees (question 1(g)); *"a call by name of"* repairs it, +2 vendored. Question
1(f) I read as harmless: the spec's only other *"function of the program"*, § 13:438's *"No function of the program
is a signal handler"*, binds a package's functions as well, so the text already uses the phrase that way.

**Against (M), the strongest reasons**: it is a new form (a `Param` alternative) and the compiler does not need it, so
Principle 0 asks for a thesis effect over the formless (S); the blind arms cannot give one, since I predicted 1-B and
1-C both 4 of 4 on `u1`. Its excess over (S), +36 real measured (+44 or so with `TypeArg`), is paid by no arm of this
sitting. What it buys that (S) cannot: the call through a function value, **provided the mark enters `TypeArg`**:
§ 9:322 says *"Top-level functions are values, typed with the marks their signature writes"*, so without § 3:128
taking `consumes` a marked function has a type the grammar cannot write, and the spec contradicts itself. With it, by
§ 9:326's *"The marks are part of the type"* and its one exception for `lent`, a `consumes` function does not fit a
type asking `@` alone, with no further word: the robust default, the sitting's to confirm. Route 1(e), the mark
required and its absence told with a `certain` Fix, is what 1C's *"exactly where"* already says; the Fix costs no spec
token. A compile transcript on the compiler-engineer's prototype (a value of `(function(@Slot consumes) -> ())`
called, then `a` read: refused under (M), accepted under (S)) is the measured argument Principle 0 asks for, and an
instrument that exists.

**What (M)'s grammar costs**: the `Param` line +6 / +6 vendored, the `TypeArg` line +6 / +6, the § 13:497 sentence
+36 / +36; real +69 for 1C measured, about +77 to +78 with `TypeArg` estimated.

**491-492 under either arm**: *"does not survive the call"* stays and still over-promises on a conditional end. *"may
not survive"* costs 0 / 0 vendored. If any arm reads `u2` wrong 2 of 4 or worse, the word changes.

## Question 3(e): does § 13:464's clause go whole? (item 5)

Measured in my copy (`.tmp/own-MINDIV/`, `.tmp/own-OBJECT/`), the shared brief's `own/pk.h` bound in a program's own
module, one constant each: **`PK_MINDIV` (`INT64_MIN / -1`) refused**, exit 1, *"its expression holds an operation C
leaves undefined"*; **`PK_OBJECT` (a `static const int`) builds and prints `5`**. A fetched package refuses both
today (the 2351 case, the shared brief and the critic). So *"a value C leaves undefined"* needs no word at 464:
refused at build either way, as the brief said. **An object read is the shape that decides.**

And the route's own flags decide that. Apple clang 21.0.0, `-std=c11 -pedantic -fsyntax-only -Weverything`, in
`.tmp/q5/`: `static const int64_t v = PK_OBJECT;` and `static const int64_t v = PK_MINDIV;` **exit 0 with no
diagnostic but the system-directory one**, and so does the compound literal record; as an enumerator's initialiser,
`enum { E = PK_OBJECT };` and `enum { E = PK_MINDIV };` each warn `-Wgnu-folding-constant`. Two consequences:
1. **A route of static initialisers alone would accept `INT64_MIN / -1` in a fetched package**, a value C leaves
   undefined, which a program's own module refuses. That is robustness (CLAUDE.md § Precedence rank 3), and the
   route must keep refusing it (C2's splice does, by the enumerator case above).
2. **3B (-30) is true only if the adopted route values an object read as a program's own module does**; if it keeps
   refusing one, the clause keeps a word: **3W (-11), *"never one read through an object"***, or the spec says a
   fetched package's constant builds where it does not.

Either is a removal and pays for itself. Principle 0 for the feature is not mine to veto on a removal of words: the
need is carried and absent (issue 2358's comment of 2026-12-07: Rebel's 2,237 constants, no float, no `enum` in the
platform headers, 48 of 48 catalogues by `path`; unrun here), and the thesis case is the 3-A arm's `hardcoded`
count, which I predicted 2 of 3: a model told *refused* writes the header's numbers into the package, where they
drift in silence from the library's header.

## Question 4: is the 3006 candidate true, and where does it live? (item 6)

**True, as 2B words it, by the code**, read and not run beyond the shared brief's runs: `runtime/parts/cbstack.c`'s
head, rule 1 (a callback's Heroes frames on a stack this runtime owns, between guards); `:953-967` and
`hero_cb_size_wanted` (`:1475-1482`), the room left (`here - lo`), never under `HERO_CB_SIZE_FLOOR` 64 KiB,
`HERO_CB_SIZE_UNSEEN` 8 MiB where no range is known; `hero_cb_map` (`:1484-1498`), the usable size rounded up to a
page and counted with one page more; Windows (`:1500-1520`) the same usable size, its 256 KiB reserved below and not
counted. Rule 4: a nested callback continues on its caller's runtime stack only where it has the room C's had, so
*"as large as"* holds there too. The head's rule 1 is stale against `:953-967` since R17, as the brief says.

**Leaving the page out stays true**: the sentence says how large the stack is, and § 13:438 never says what a held
stack counts against 1 GiB. What it costs a reader: one page per held stack, 0.4% at 4 MiB (255 against the 256 a
reader computes) and 25% at the 64 KiB floor (13,107 held, measured by the shared brief, against 16,384). No task of
this sitting crosses the floor's bound. Robustness is not at stake (the author's answer in issue 3006's body: *"the
robustness not at stake"*; the abort is told either way).

**4(a) as the shared brief words it is false.** § 9:341's *"the stack C called the callback on"* is the stack the
**C the callback calls** runs on, and rule 3 of `cbstack.c`'s head says that C runs there, through a door, *"on the
stack C entered the callback on"*. Putting *"a stack this runtime gives it"* in its place says the opposite, so I
spent no request on it. Its true form, 4a-true, names the runtime's stack for the callback and keeps C's stack for
the C it calls: **+13 real**, the cheapest true text.

**2S's and 2S341's *"8 MiB on any other"* I refuse**: a range is known in more places than the thread's own and
`makecontext`'s where the system names the stack at every switch (Windows' thread information block, `:1060-1065`;
a fibre's stack is a question for the ffi-pragmatist, unrun), so *"on any other"* may be false where *"where that room
is not known"* is true by definition. 2Bw341 keeps 2B's words.

**Where it lives**: § 9:341 already holds the stack bullet and its callback clause; 2Bw341 merges 2B's words there,
drops 2B's *"running out of it aborts"* (341 says it already) and the second *"the stack C called the callback on"*,
and costs about 14 real tokens less than 2B at 438 (vendored +55 against +67, real estimated). `.claude/rules/spec-shape.md`:
*"Merging beats appending"*. Against it: the blind arm measures 2B at 438, and a reader of § 13's *"a stack this runtime
gave them"* meets the definition 97 lines earlier rather than one sentence earlier.

**c2**: +17 real for words panel 263's blind reading scored as changing no reader's answer (its prediction 4 to 6,
`263-reports/llm-ergonomist-blind.md` § The predictions, scored), replacing a clause that is true.

**Payment, by §1.6's own terms** (item 6):
- **(S)**: no removal; robustness not at stake; paid by a registered prediction, the 1-B arm, registered 01:34:34
  before the runner started, scored by the blind runner at this sitting. If 1-A reads `REFUSED` 2 of 4 or more, the
  reading effect is small and the sentence is the price of a promise the compiler then keeps, plus the `u2` repair.
- **(M)**: the same, by the 1-C arm, for what it shares with (S); **its excess over (S), +36 measured and about +44
  with `TypeArg`, is unpaid by any arm** and rests on §1.3, §1.5 and the function-value case; payable by the compile
  transcript above (an instrument that exists) at the landing step, and registered as an observation for a blind arm
  given signatures alone.
- **3006's sentence**: robustness not at stake (the author); no removal; paid by my registered prediction, 2-B `c1`
  4 of 5 against 2-A's 2 of 5, if 2-B reads `c1` right at least 2 readers more than 2-A; else unpaid, and the text
  falls back to 4a-true (+13), which names what § 13:438 already presupposes.
- **c2**: unpaid.
- **3B / 3W**: named removals, paying themselves.

## Verdicts, conditions, prediction (item 7)

- **Question 1: approve (M) with conditions; object to (S); no veto.** Conditions: `TypeArg` takes `consumes`
  (§ 3:128), or 1C is self-contradictory under § 9:322; the mark required, its absence told at the package with a
  `certain` Fix (route 1(e)); the compiler-engineer's prototype refuses `u1` and `u3` at `:6`, accepts `u2`, and
  refuses a call through a `(function(@Slot consumes) -> ())` value followed by a read, the transcript being the
  measured argument Principle 0 asks of a new form; § 13:492 takes *"may"* if an arm reads `u2` wrong 2 of 4 or worse.
  If the sitting takes (S) instead, *"a call by name of"* is owed or 1B is false through a value.
- **Question 3(e): approve removing words, conditions.** 3B only where the adopted route values an object read in a
  fetched package as a program's own module does (measured: own builds `PK_OBJECT`, `5`); otherwise 3W. Either way
  the route keeps refusing `PK_MINDIV` in a fetched package (robustness; a static initialiser alone does not, measured
  on clang 21).
- **Question 4: approve 2B's words, conditions; object to 4(a) as worded (false), to 2S and 2S341 (*"on any
  other"*), and to c2.** Conditions: paid by the 2-B arm as above, else 4a-true; placed merged at § 9:341 (2Bw341) if the
  sitting accepts that the arm measured the same words at 438, its real count taken in the landing commit; the
  ffi-pragmatist confirms *"the room left"* on Windows and the 4 KiB page on Linux.
- **Question 5**: (S) and (M) by the payment rule, robustness measured not at stake; 3006 by the payment rule, the
  author's answer; 2358's removal pays itself, and its one robustness condition is `PK_MINDIV`.

**One prediction**: the landing commit of M-homed-issues that carries (M) with `TypeArg`, 2B's words merged at
§ 9:341 and 3B reads **real between 14,659 and 14,679** on `heroes measure spec/heroes-spec.md --refresh` (+116 from
the sums above, two of whose terms are estimates); outside that band my additive estimate is wrong, and the landing's
own count binds. Checkable at that commit.

## What I did not do

No timing. No GitHub write (`gh issue view` of 2358 and 3006, read only). No credential printed. No file outside the
repository's root: my scratch is `.claude/worktrees/271-spec-warden/.tmp/`, and in the frozen tree I wrote this file
alone. Nine `measure --refresh` runs and no other paid run. My copy's `spec/heroes-spec.md` ends as it began,
`23a70a8b...`. Finished 2026-12-11 01:47:19 CET (`date`).
