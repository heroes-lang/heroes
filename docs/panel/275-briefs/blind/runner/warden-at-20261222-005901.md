# Panel 275, spec-warden: report

Seat's copy: `.claude/worktrees/275-spec-warden/` (detached at `be08d4de6`). Written as the work goes;
every number carries its command, an unrun sentence says *unrun*, a time is written only after `date`.
The section *Predictions registered before the blind reading* stands as written at 09:38:15 and was not
edited when the rest was written around it at 10:41 (`date` read `2026-12-21 10:41:47 CET` as it was):
from its heading to the last line before section 1, trailing blank lines dropped, `shasum -a 256` reads
what it read at 09:38:45, `0ca051f4bdda3892ca4082cd39ee356f6ce38ba1464eee8a1bfa61b176df9ad7` with the
one closing newline kept.

## Findings on the briefs (a wrong sentence in a brief, 00-shared § 6)

Each entry carries the command that shows it. Written at 10:39 on 2026-12-21 (`date` read `2026-12-21
10:38:39 CET` after the last measurement), from notes taken between 09:44 and 09:57; the seat was stopped
by an API limit from about 09:57 to 10:37 (the coordinator's message), and nothing ran in between but a
suite already started.

- **W1. The window is not only *a copy made BEFORE the call*** (00-shared § 1 line 1 and § 2, *The window
  is three shapes*; `spec-warden.md` item 5, *two conditions under which a stale copy is not stopped*). An
  ended handle that is an ELEMENT of a `[T]` stays readable through its own place, no copy made. In my
  copy, with my stage 3: `build/warden/t/d1c/main.hero` (`counters = [open, open]`; `if args().len() == 0`
  then `counter_close(c: counters[0])`; `again = counter_open(start: 100)`;
  `print(counter_next(c: counters[0]))`) reads `check` 0, prints `100`, exit 0; `d1f`, the same on a `@=`
  list, the same; `d1h`, `counters[0] == nullptr` after the end, prints `false` at exit 0 with no address
  handed out again. The compiler says why (`sed -n 20,22p compiler/emit/handle_place.hero`): *"An element
  of a growing array is not a place here: it lives behind copy-on-write, and the dead set ... is what
  catches a copy left there"*. A field IS emptied (`d1g`, exit 134 after the same reuse). So spec § 13's
  *"elsewhere handing it to C again or `==` on it aborts"* is false of the handle's own place where that
  place is a list's element (section *Route D* below), and no route at check on the table reaches it by
  its words.
- **W2. Task 1's trap is not the stale copy** (`llm-ergonomist.md`, last paragraph, *"the reading measures
  whether a model WRITES the stale copy"*; `blind/reference/README.md`, *"`w1` ... the trap fallen
  into"*). `reference/w1` makes no copy before the end: `sed -n 15,21p` of its `main.hero` is the list
  literal, `total`, `counter_close(c: counters[0])`, `total(cs: counters)`. The by-value argument and the
  loop's `c` are copies made AFTER the end. The runtime's panic says *"a copy made before the ending
  call"* of it (my run of `ref/w1`, exit 134), the same slip in the run's own words, and a false message is class
  `blocking` (`.claude/rules/verification.md` § Bounded discovery). A prototype of E or K true to its text accepts `w1` (unrun here: the
  compiler-engineer's to run), so task 1's benefit column measures a shape outside both routes; `w2` is
  the copy shape.
- **W3. *Headroom: 1645* is half the tool's sentence** (`spec-warden.md` item 1, 00-shared § 5). My run of
  `./heroes-3 measure spec/heroes-spec.md` prints *"Headroom: 1645 against the 16384 ceiling"* and goes on,
  in the same sentence, *"the FFI floor mortgages 60 of it (panel 030 R3), so what is measured against the
  ceiling is 14799"*. What a route may spend before the check goes red is 1,585.
- **W4. This seat's standing brief still says the vendored maximum binds** (`sed -n 57p
  .claude/agents/spec-warden.md`: *"take the **maximum** as binding"*). design.md §1.6 (`sed -n 313,317p
  docs/design.md`): *"One pinned model id binds"*, and *"The offline vendored count stays as what it always
  correctly was: the detector"*. The same brief's first paragraph says the real count binds; the two
  disagree inside one file.
- **W5. The two drafts of 00-shared § 1 treat § 13's run-time clause the wrong way round.** Route E's
  draft REPLACES *"and so does handing C a copy made before, unless ..."*; route A's ADDS a sentence and
  keeps it. Under E the clause stays true of every copy the check does not follow, so it must stay; under
  A it has no subject left and is the route's one named removal (33 real tokens, measured below).
- **W6. `spec-warden.md` item 2 lists three places a route contradicts, and route A contradicts a
  fourth**: spec § 9, lines 316 to 317 (`sed -n 315,318p spec/heroes-spec.md`), *"where one with neither
  mark would be a copy"*. The finding is the ffi-pragmatist's (its report, § 1 item 2, read at 10:37), not
  mine: my A diff of 09:54 lacked that line, measured 14,901 real, and is replaced (below).

## Predictions registered before the blind reading

Registered at `2026-12-21 09:38:15 CET` (`date '+%Y-%m-%d %H:%M:%S %Z'`, read immediately before this
section was written). Nothing was built, measured or priced before it: what was read is `00-shared.md`,
`spec-warden.md`, `llm-ergonomist.md`, `build-affine.md`, `compiler-engineer.md`, `briefs-repairs.md`,
`blind/brief.md`, both tasks with their headers, `blind/reference/README.md` with its three programs,
`spec/heroes-spec.md` whole (526 lines, `wc -l`), and lines 84 to 112 of panel 215's synthesis. No diff of
mine existed when this was written, so *an arm E* and *an arm A* are predicted from the coordinator's
drafts in 00-shared § 1 made whole (every contradicting line of § 3, § 11 and § 13 moved), and where the
answer depends on which prototype judges, both readings carry their own number. Every rate is a count of
twelve sessions; the band after it is where I would not be surprised, and the point value is what is
scored.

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

## 1. The compiler and the instrument

All in my copy, each stage its own background command, its log read (`build/warden/stage<N>.log`);
`sysctl -n vm.swapusage` read `used = 567.94M` before each. The `real` figures are a cost beside other
seats' builds, never a speed.

| stage | command | exit | `real` | `--version` |
|---|---|---|---|---|
| 1 | `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-1` | 0 | 24.89 | |
| 2 | `./heroes-1 build compiler/main.hero -o heroes-2` | 0 | 324.63 | `sources 66d3f5af643abfd2` |
| 3 | `./heroes-2 build compiler/main.hero -o heroes-3` | 0 | 344.08 | `heroes 0.7.0`, `sources 7054be7c6f54261f` |

Stage 3 is the tree's compiler, read before anything in the copy was edited. **Today**, `./heroes-3 measure
spec/heroes-spec.md`: `claude-legacy 11015`, `cl100k_base 11206`, `real 14739 claude-opus-5, 2026-12-12`,
headroom 1645 of which the FFI floor mortgages 60 (W3). **Asked again today**, `./heroes-3 measure
spec/heroes-spec.md --refresh` at 09:52: `SPEC_REAL_TOKENS 14739`, `SPEC_REAL_TAKEN "2026-12-21"`,
`SPEC_DIGEST "60b28ee16d31111c"`, exit 0. The key was loaded by `eval` of the one `export
ANTHROPIC_API_KEY=` line of the trunk's `.env` (narrower than sourcing the file, which also exports the
Cloudflare and held-out keys); `echo ${#ANTHROPIC_API_KEY}` printed 108 and nothing else about it was
printed. Every `--refresh` below is that same call on the real path, the file reverted after it by `git
checkout -- spec/heroes-spec.md`; `git status --short` and `git diff --stat` in my copy show the spec
clean at 10:38. The ceiling is 16384, read today (`sed -n 257,258p docs/design.md`).

## 2. Each route's whole diff, priced on the real tokeniser

Every row: the text applied to `spec/heroes-spec.md` in my copy by `build/warden/variants.py` (each anchor
asserted to match once), `./heroes-3 measure spec/heroes-spec.md --refresh`, the `SPEC_REAL_TOKENS` it
printed, reverted. Every row was measured between 09:52 and 09:53, but the first two A rows and the two W
combinations, measured at 10:38. The vendored column is the same run's offline `cl100k_base`, the larger of
the two tables: a lower bound and the unit `DELTA_GATE` (50, `tests/harness/suite_spec.hero:222`) counts.

| text | real | delta | vendored | delta | where it is |
|---|---|---|---|---|---|
| today | 14,739 | | 11,206 | | `be08d4de6` |
| **A**, threads left out by a clause | **14,935** | **+196** | 11,369 | +163 | `spec-warden-A.diff` (replaced at 10:38, W6) |
| A reaching `(thread T)`, § 11 rewritten | 14,896 | +157 | 11,339 | +133 | variant `A-reach` |
| A as written at 09:54, without § 9's line | 14,901 | +162 | 11,342 | +136 | superseded |
| **E, which is E-live**, threads left out | **14,829** | **+90** | 11,281 | +75 | `spec-warden-E.diff` |
| E-live reaching `(thread T)`, § 11 rewritten | 14,842 | +103 | 11,293 | +87 | variant `E-reach` |
| E-scope, threads left out | 14,825 | +86 | 11,277 | +71 | variant `E-scope` |
| **K**, threads left out | **14,773** | **+34** | 11,234 | +28 | `spec-warden-K.diff` |
| K reaching `(thread T)`, § 11 rewritten | 14,774 | +35 | 11,236 | +30 | variant `K-reach` |
| W alone: *"or a million other lives have ended"* leaves | 14,730 | -9 | 11,199 | -7 | variant `W` |
| C alone: the clause becomes *"and so does ending it while the program holds a copy made before"* | 14,723 | -16 | 11,193 | -13 | variant `C` |
| E-live with W | 14,820 | +81 | 11,274 | +68 | variant `E-W` |
| K with W | 14,764 | +25 | 11,227 | +21 | variant `K-W` |
| the coordinator's E draft, line 497 alone | 14,762 | +23 | 11,228 | +22 | 00-shared § 1 |
| the coordinator's A draft, line 497 alone | 14,822 | +83 | 11,268 | +62 | 00-shared § 1 |
| piece: a handle joins § 3's copied addresses | 14,748 | +9 | 11,213 | +7 | variant `D-s3` |
| piece: D's sentence made true of a `[T]` element | 14,753 | +14 | 11,218 | +12 | variant `D-true` |
| piece: § 13's copy clause and its window removed | 14,706 | -33 | 11,179 | -27 | variant `tail-out` |

**A whole diff costs 2.4 times route A's draft and 3.9 times route E's** (196 against 83, 90 against 23):
the critic's F7, priced. No row comes near the ceiling: the dearest leaves 1,389 of today's 1,585
spendable. **The budget gives this seat no veto on any route**, before the amendment of 2026-11-22 is
even asked.

**The three diffs are the files the arms are built from**, each `git diff -- spec/heroes-spec.md` in my
copy, each accepted by `git apply --check` on the pristine file: `shasum -a 256` reads `033e83bf...eae9`
for A, `7fb8da3a...737d` for E, `e81379b2...e6a1` for K. The A file written at 09:54 (`64321a19...1356`)
is superseded. **The net's `spec` suite over each arm's text** (`./heroes-3 run tests/harness/main.hero --
./heroes-3 spec`, the text applied, then reverted): 38 passed and 4 failed for each of the three texts of
09:54, the four being `budget`, `spendable`, `real` and `ledger`, which hold the pinned count and are red
on any unpinned draft; none of `shape`, `anchors`, `offered`, `named`, `rejected` or `inventory` failed.
The same run over the A text of 10:38 read 38 and 4 again, the same four (it ended at 10:39:25).

### What each diff says

**E (E-live).** § 3, line 117: a handle joins the copied ADDRESSES, so `b = a` has one rule in the
document, a copy of an address (today the list names `ptr`, `cstr` and `(mailbox T)` and omits the one
kind § 13 speaks of copies of). § 13, line 497, the home, after *"is a compile error"*: *"and so is the
call that ends it, a thread's `wait` aside, where the function reads after that call, on any path but a
`for` loop's advance, a copy it made before: another name bound to that handle, a value built holding it,
or what a function of the program handed it gave back"*. The run-time clause stays, word for word (W5).
E-scope differs in one clause, *"where a copy the function made before is still in scope, the list a
`for` loops over aside"*, and costs 4 fewer.

**K.** § 3 as E. § 13: *"reading it, or another name, field or element the function bound to the same
handle, a thread's aside, where every path has ended it is a compile error"*. Nothing else moves.

**A.** § 3 gains the rule's home, a bullet after the copy bullet: *"A handle a group declares (section
13), or a record, an array, a map or a `T?` holding one, is never copied. What would copy it MOVES it
instead (binding it, storing it or building it into a value, returning it, a `for` loop's variable, a
built-in that hands an element on), and reading the place it left afterwards, on any path, is a compile
error. An argument to a parameter with neither mark (section 9) is LENT for the call instead, a value
built as one lending what it holds; what a function was lent, and what it binds or builds from it, is
lent too: handed on, never returned, kept past the call or ended."* § 9, line 317: *"would be a copy, or
a lend of what is never copied (section 3)"*. § 13's definition of a handle gains the pointer *"it is
never copied (section 3)"*. § 13, line 497, loses the copy clause and its window.

### The scope, both priced (00-shared's Q0)

| route | threads left out | reaching `(thread T)` | what reaching costs |
|---|---|---|---|
| A | 14,935 | 14,896 | -39: § 11's sentence gets shorter, and the `for t in ts` wait it blesses is moved, not copied |
| E-live | 14,829 | 14,842 | +13 |
| K | 14,773 | 14,774 | +1 |

**Which is true to what the checker would do.** The walk that exists ends a thread at `wait` in the same
flow state as a handle at a `consumes` call (`sed -n 30,57p compiler/check/moved_calls.hero`,
`operation_ended`, read), so a walk taught to follow copies reaches `(thread T)` unless it filters by
type: *reaching* is what a prototype of E or K does by default (an inference from reading the walk;
unrun, the compiler-engineer's report held no measurement at 10:37). **I leave threads out, in all three
files**, for a reason that is this seat's: for a thread the run already stops the second wait exactly,
with no window (the critic's `275-critic/thr/t.hero`, 00-shared's Q0, not run again here), so no
robustness is bought there and § 11 blesses the copy in so many words; under §1.2 a refusal there is
price alone. The clause is a few words in each text, not measured alone, and it obliges the checker to filter. `(mailbox T)` needs no
word under any route: the document never calls it a handle, its `close` ends no life (*"closing it again
does nothing"*), and A's enumeration, *a record, an array, a map or a `T?`*, leaves it out.

## 3. Route D: is today's sentence true as it stands?

**No.** Probes in `build/warden/t/` of my copy, each `./heroes-3 check <file> --brief`, `./heroes-3 build`,
then the binary under `timeout 10`, its output to a file (`build/warden/probes.sh`, run at 09:54):

| probe | shape | `check` | run | exit |
|---|---|---|---|---|
| `d4/task2.hero` | the brief's first case: a copy, the end, C reuses the address, the copy given back | 0 | `the new cell reads 2`, `done` | 0 |
| `d4/eq.hero`, `eq2.hero` | the critic's `==` on a copy, with and without reuse | 0 | `kept == b: true`; `kept == kept: true` | 0 |
| `d5` | an ended NAME, C reuses the address, the name read on a path check cannot prove | 0 | `panic: a dead C handle reached ...` | 134 |
| `d1g` | the same on a record's FIELD | 0 | the same panic | 134 |
| **`d1c`** | the same on a `[T]`'s ELEMENT, the list bound with `=` | 0 | **`100`** | **0** |
| **`d1f`** | the same, the list a `@=` cell grown by `push` | 0 | **`100`** | **0** |
| **`d1`** | `w1` with one `counter_open` between the end and the second `total` | 0 | `60`, **`152`** | **0** |
| **`d1h`** | `counters[0] == nullptr` after the element's end, nothing reused | 0 | **`false`** | **0** |
| `d1d`, `d3`, `ref/w1`, `ref/w2` | an ended element read whole or through a loop, nothing reused | 0 | the dead set's panic | 134 |
| `d2` | a callee ends an element of a list it was handed with neither mark | 1, `consumed_borrowed_handle` | | |
| `ref/r1`, `p1` | two right programs for task 1 | 0 | `60`, `52` | 0 |

What the sentence says against what ran:

1. *"elsewhere handing it to C again ... aborts"*: **false where "it" is an element of a `[T]`** (`d1c`,
   `d1f`, `d1`): no copy exists, the handle's own place is handed to C after its end, and the program
   reads another object at exit 0. The exception the sentence gives, *unless C has since handed its
   address out again*, is attached to *a copy made before* and to nothing else.
2. *"or `==` on it aborts"*: **false of an element with no condition at all** (`d1h`).
3. The two conditions it names for a copy hold (`task2.hero` for the reuse; the million is 00-shared's
   run, not repeated). `==` on a COPY is true by omission: the sentence promises nothing and § 13 says
   *"`==` compares the address"*.
4. The aliases C makes (00-shared's Q2) are true by omission too; the ffi-pragmatist's
   `alias_borrows_reused0.hero` is their witness (its report, not run here).

So D cannot stand as written. CLAUDE.md § 12: *spec beats compiler*, so the first repair is the
compiler's. **A route nobody listed**, which is what would have to be true for the sentence to become
true at no spec token: **the poison reaches the element** (`emit/handle_place.hero` un-shares the array
at the ending call and writes the dead value into the element it read), so that only a copy of the list
made before the end is left to the dead set. Unrun and unpriced: the engineer's. Failing it, the
sentence takes *"or an element of a `[T]` that was ended"* inside its window, **+14 real, measured**
(`D-true`), and that is owed under every route, D included. The run's message *"a copy made before the
ending call"* is false of `w1`, `d1d` and `d3` whatever lands (W2).

## 4. Q1: is robustness what the tokens buy?

For the class, yes. `task2.hero` ends, through a stale copy, the life the program holds as `b`, at exit
0; with an allocator that frees, that line frees a live object, which design.md §1.12 names in so many
words (*"must not corrupt memory"*, `sed -n 678,681p docs/design.md`). So no veto of this seat could
stand against the most robust route (CLAUDE.md § Precedence, 2026-11-22), and none is raised: the budget
does not bind and E-scope, E-live and K are refusals, no new form (rank 3 lands a refusal at once).

But the amendment yields to *the most robust resolution*, and two measurements say none of the three
routes at check is that, alone:

- `d1c` corrupts with no copy, so a route that refuses copies, by whatever rule, leaves it at exit 0;
- the ffi-pragmatist measured that 6 of the 8 consuming call sites of `examples/` end a handle held in a
  field of an `@` parameter, a helper that cannot write `consumes` (`error[consumes_not_ended]`), so E
  and K see no ending call there (its report § 1 item 4 and § 3.1, `wrapped_limit.hero`; read, not run
  here). A reaches it, since A refuses the copy and not the end.

**So robustness selects A over E and K only together with a repair of the element, and E or K only as a
part of an answer.** What the tokens of each buy is written per route in section 8.

## 5. Where the rule lives (item 6)

- **A**: § 3 is the home, because the rule is about what a value does at `b = a`, which is § 3's subject
  (`.claude/rules/spec-shape.md` § The thirteen sections: *"what every value does: copies, no
  aliasing"*). Two pointers where a reader looks first: § 13's definition of a handle, and § 9's sentence
  on a parameter with neither mark. § 13's line 497 then loses its copy clause, the route's removal.
- **E, K**: § 13's line 497 is the home, the sentence of the call that ends a life; the one pointer is
  the word *a handle (section 13)* in § 3's list of copied addresses, **+9 real measured alone**. That
  word is owed today: line 117 lists three kinds whose copies reach one thing and omits the kind whose
  copies § 13 legislates.
- Merging beat appending in every diff: no route adds a sentence to § 13; A's new sentences are one
  bullet.

## 6. What each text must also say to be derivable (item 7)

| what a reader must decide | A's diff | E's diff | K's diff |
|---|---|---|---|
| the reach | *a record, an array, a map or a `T?` holding one* | *a value built holding it* | *name, field or element* |
| what a move is | the bullet's second sentence | no move | no move |
| what a lend is | *a parameter with neither mark*; lent things are *handed on, never returned, kept past the call or ended* | none | none |
| an array literal handed straight to a parameter | *a value built as one lending what it holds* | nothing reads it after the call, so it is no copy the rule sees | not a must-alias |
| a `retains` result (Q3) | a call's result is no copy: no word needed, the two goldens stand by the text | *a function of the program*, so an `extern`'s result is what its mark says: the two goldens stand, and the ffi seat's veto on the draft's clause is met | not followed |
| the `for` idiom | the variable moves each element | *any path but a `for` loop's advance* | not a must-alias |

**What A's diff still leaves to a guess, none of it in the +196**:

1. **How a function takes a handle to KEEP it.** `function wrap(db: Db) -> Conn` returns what it was
   lent. The draft forbids it and the language has no mark that hands a value in. A rule (*an `@`
   parameter may be moved out of*) or a new form; a new form's productions touch `Param`, `TypeArg` and
   `CParam`.
2. **The second reference of a counted object where the retain answers a status**: after
   `X509_up_ref(x: a)` the second name is `b = a`, which A moves. The ffi-pragmatist counted 24 such
   functions in OpenSSL 4.1.1 and none answering a pointer (its report § 2; its grep, not mine).
3. **Taking an element out of a list or a map**, so that a collection of handles can shrink (the ffi
   seat's fourth condition), and a move out of an element at an index the checker cannot name.
4. `match` payloads, `.must()`, `?`, `.default(v)` and a map's `m[k]`, each a copy shape of the builder's
   detector (its report § 2 point 3); my text reaches them only through *"what would copy it"*.
5. Generic functions, judged at each call as § 11's last sentence already does for a send.
6. § 13's *"elsewhere handing it to C again or `==` on it aborts"*, which A's diff leaves as the whole
   statement about the run, is false today of an element (section 3) and stays false under an A that
   changes no lowering.

At the sizes measured here for one clause (9 and 14 real), items 2 to 5 are **an estimate of +40 to +60**
more, and item 1 more again if it is a form. **A derivable A is at least +250 real: an estimate, and the
prediction this seat registers on it.**

**What E's diff leaves**: a handle stored through an `@` argument of a program's function (`keep(@box,
a)`) is not in its list of copies (one clause, about +8, estimated); an ending call after a `retains`
position is not an end for the walk (`moved.hero`, lines 38 to 40, read), which the text does not say and
need not while the walk keeps it; and `w1`'s shape, a whole read of a value holding an ended element,
which is outside the rule's words. **What K's leaves**: every end on some path only, by design.

## 7. §1.2, and the payment §1.6 asks (item 8)

**§1.2.** One correction round measured a median of 3,619 tokens (design.md §1.6, measurement 052,
`sed -n 391,394p docs/design.md`). A route's price there is the right programs it refuses on the first
try, which the blind reading scores against the rates registered above: predicted 2 of 12 for E-live, 7
for E-scope, 4 for A-move, 8 for A-strict on task 1. Those are predictions, not measurements, and this
section rests nothing else on them.

**The payment**, per route:

| route | named removal | the rest |
|---|---|---|
| A | § 13's copy clause and its window, **33 real, measured alone**, already inside the +196 | a registered prediction, below |
| E-live, E-scope | none: the clause stays true of every copy the check does not follow. W, if it lands with it, removes 9 | a registered prediction |
| K | none; W removes 9 of its 34 | a registered prediction |
| W | it IS a removal, 9 real | nothing owed |
| C | 16 real shorter | nothing owed in tokens; its price is elsewhere (section 8) |
| D | no token moves | but +14 is owed to make it true, or the compiler's repair |

**The registered prediction that pays, naming instruments that exist today**: the four `limit-*` cases of
00-shared § 2's table and the critic's `eq2` are refused by `heroes check` with the landed compiler (a
compile and a diagnostic transcript, design.md §1.6's own list), scored at the landing step of
M-promised-surface; and the census of `heroes check --brief` over `git ls-files '*.hero'`
(`.claude/rules/verification.md` § The batch, step 3) refuses no correct program under `examples/` and
`rebel/` for the route that lands. **The blind reading pays nothing yet**: its runner *"is not there
yet"* (`llm-ergonomist.md`), and a prediction naming an instrument nobody has built is registered as an
observation (design.md §1.6, panel 046's rule). A (+163 vendored) and E (+75) pass `DELTA_GATE`'s 50, so
the landing commit's body says what paid; K (+28) does not.

## 8. Verdict, per route

In the panel's shape and this seat's. Every count is measured (section 2); nothing is provisional but the
estimate marked as one under A. `needed_for_self_hosting` is **no** for every route: the compiler
compiles itself today without any of them (the three stages of section 1).

### A, the handle is moved and never copied

- `verdict`: **object; no veto.**
- `section`: design.md §1.2, §1.6; CLAUDE.md § 2 and § Precedence.
- `spec_token_delta`: 14,739 to **14,935 (+196)** threads left out, 14,896 (+157) reaching them; measured.
  The text is a lower bound of a derivable one (six items, section 6).
- `removal`: § 13's copy clause and its window, 33 real, inside the net.
- `needed_for_self_hosting`: no.
- `argument`: The only route that changes what `b = a` means, and the only one that reaches a wrapper's
  close. Its whole diff costs 2.4 times its draft and still leaves six constructs to a guess: one has no
  form in the language (a function that keeps what it is handed), one is the correct idiom of 24 OpenSSL
  functions. Panel 215 measured 10 of 10 readers copying by value. It is not shown most robust alone:
  `d1c` corrupts with no copy, and an A that changes no lowering leaves it. The budget is no obstacle:
  1,389 would remain.
- `prediction`: a derivable A lands at **14,989 real or more** (+250), scored by `heroes measure
  --refresh` at its landing; and the builder's A-strict reading reports a copy in more than half of the
  21 files of `examples/` and `rebel/library/0.1.0/files/` that hold `acquires` (00-shared § 2's counts),
  scored by its census in this sitting.
- `condition`: approve if the census under the reading that lands refuses no correct program of
  `examples/` and `rebel/` that the text cannot tell its writer how to repair, the text gains items 1 to
  3 of section 6, and the element is emptied or refused so that § 13's remaining sentence is true.

### E-scope, the end refused while a copy is in scope

- `verdict`: **object; no veto.**
- `section`: design.md §1.2.
- `spec_token_delta`: 14,739 to **14,825 (+86)**, measured.
- `removal`: nothing, and that is a problem only until its prediction is scored; W's 9 if W lands.
- `needed_for_self_hosting`: no.
- `argument`: It refuses every program E-live refuses, and beside them every program whose copy is never
  read again. A copy nobody reads cannot reach C, so that extra set holds no wrong program: it buys no
  robustness and is rewrite rate alone. The idiom `for c in xs` with an end in its body needs a carve-out
  (*the list a `for` loops over aside*), which then leaves a read of `xs` after the loop to the run. Four
  tokens cheaper than E-live is no reason.
- `prediction`: on task 1 the E-scope mode refuses at least 4 more right programs of 12 than the E-live
  mode does on the same twelve; scored by the blind reading, or by the engineer's two modes over
  `reference/r1` and `build/warden/t/p1/main.hero` in this sitting.
- `condition`: approve only if the engineer shows E-live's question cannot be decided soundly inside one
  function while E-scope's can.

### E-live, the end refused while a copy is read later

- `verdict`: **approve as a part of the answer, on three conditions; object to it as the whole answer.**
- `section`: design.md §1.2, §1.6, §1.12.
- `spec_token_delta`: 14,739 to **14,829 (+90)** threads left out; 14,842 reaching them; 14,820 with W.
  Measured.
- `removal`: nothing but W's 9; paid by the registered prediction of section 7.
- `needed_for_self_hosting`: no.
- `argument`: A refusal, no new form, at the call that makes the copy stale, of exactly the programs
  that read it afterwards. The text is derivable on the five shapes of item 7 and meets the ffi seat's
  veto by keeping call results to the program's own functions. But it sees only an end a signature
  states: 6 of 8 closes in `examples/` are a helper's, invisible to it (the ffi seat's count), and it
  does not reach `d1c` or `w1`. § 13 must keep its run-time clause and may not say the window closed.
- `prediction`: lands at **14,829 real, within 5**, if nothing else lands first (14,820 with W), scored
  by `heroes measure --refresh`; the engineer's E-live mode accepts `reference/w1` and
  `build/warden/t/d1c/main.hero` at `check`; and the registered rates above for an arm E.
- `condition`: the conditions are (1) threads left out, or § 11 rewritten and its programs in the census;
  (2) the call-result clause kept to functions of the program; (3) § 13 keeps *"and so does handing C a
  copy made before, unless ..."*. Object outright if the census refuses a correct program of `examples/`
  or `rebel/` on a `for` over handles.

### K, the copy shares the life

- `verdict`: **approve, as the floor and as what conservative would be; object to it as the answer.**
- `section`: design.md §1.2, §1.6; CLAUDE.md § Precedence rank 3.
- `spec_token_delta`: 14,739 to **14,773 (+34)**; 14,774 reaching threads; 14,764 with W. Measured.
- `removal`: nothing but W's 9; under `DELTA_GATE` either way.
- `needed_for_self_hosting`: no.
- `argument`: The cheapest text, a third of E-live's. It refuses at the line that is wrong, never
  refuses a correct program (a read of an alias every path has ended is a mistake by construction), and
  adds no diagnostic class. But every program it refuses E-live refuses too, it leaves each end on some
  path only to the dead set and its two windows, and it is as blind as E at a helper's close. Under rank
  3 a subset of a refusal is not the resolution.
- `prediction`: lands at **14,773 real, within 3**; its census refuses 0 correct programs; it refuses the
  four `limit-*` cases and `eq2`, and accepts `w1` and `d1c`.
- `condition`: object outright if it refuses either counted golden of 00-shared's Q3.

### C, the copies counted at run

- `verdict`: **object; no veto** (the text gets shorter).
- `section`: design.md §1.2.
- `spec_token_delta`: 14,739 to **14,723 (-16)**, measured.
- `removal`: the window's two conditions.
- `needed_for_self_hosting`: no.
- `argument`: It is E-scope moved to the run: a correct program holding a copy it never reads again
  aborts, and the refusal arrives after a build and a run, the dearest point of §1.2's formula, on a line
  far from the copy. The ffi seat names three programs it aborts, `examples/ledger/main.hero` among them
  (its table, read). Sixteen tokens saved do not pay for one such round.
- `prediction`: of the twelve S programs of task 1 that are right, C would abort at least 5 (those
  holding a named list of the open counters while closing them); scored only if C is prototyped.
- `condition`: none that leaves it C: counting only copies read later is E-live decided at run.

### W, the window removed

- `verdict`: **approve.**
- `section`: design.md §1.6, §1.12.
- `spec_token_delta`: 14,739 to **14,730 (-9)**, measured; composes (E-live with W 14,820, K with W
  14,764).
- `removal`: *"or a million other lives have ended"*: the route is its own named removal.
- `needed_for_self_hosting`: no.
- `argument`: The one route whose text is shorter and truer: one condition where there were two, and the
  only route that reaches an alias C makes. It does not close the reuse of an address, which is the
  common case and the one `task2.hero` and `d1c` run on, so it is no answer alone.
- `prediction`: lands at **14,730 real, within 2**, alone.
- `condition`: object if the engineer's price of the set's memory is unbounded for a program that ends
  lives without end and C never reuses their addresses.

### D, the documented limit

- `verdict`: **object: it cannot stand as written, under any route.**
- `section`: CLAUDE.md § 12 (*spec beats compiler*); design.md §1.12.
- `spec_token_delta`: 0; **+14 real (14,753) to make it true**, measured, or the compiler's repair at 0.
- `removal`: nothing.
- `needed_for_self_hosting`: no.
- `argument`: The sentence promises an abort the run does not deliver: an ended element of a `[T]`,
  handed to C again after C reused its address, reads another object at exit 0 with no copy made
  (`d1c`, `d1f`, `d1`), and `==` on it never aborts (`d1h`). That is the shape of task 1, counters kept
  in a list. A documented limit must at least be the limit.
- `prediction`: `build/warden/t/d1c/main.hero` prints `100` at exit 0 under every prototype of this
  sitting; scored by running it.
- `condition`: withdrawn for the sentence when the poison reaches the element, or the words of `D-true`
  land.

### What this seat would land, and what conservative would be

**E-live's text with W's removal, and the element's repair in the compiler: 14,820 real, measured as one
text.** It is not the most robust route on the table: A is, if its six items are written and its census
is clean, and then this seat reports its cost (14,935 measured, 14,989 or more predicted) and stands
aside as CLAUDE.md § Precedence says. Conservative would be K with W, 14,764.

## 9. Unrun, said once

- No prototype of any route ran here: every sentence on what E, K or A refuses is by reading its text,
  and is the builders' to run.
- The million-ends case, the thread's second wait and every program of the ffi-pragmatist's report were
  not run again by this seat.
- The combinations with `D-true`, and E-scope or A with W, were not measured together; `D-true`'s +14
  and W's -9 were additive where both were measured (E-live, K).
- Latency: nothing was timed.
