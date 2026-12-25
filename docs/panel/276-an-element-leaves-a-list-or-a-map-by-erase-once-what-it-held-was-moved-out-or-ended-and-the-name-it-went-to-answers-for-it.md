# Panel 276: an element leaves a list or a map by `erase`, once what it held was moved out or ended, and the name it went to answers for it

**Status: ratified by the author's reading on 2026-12-25** (§ Author's verdict); provisional until then. A **full panel** on condition (4) of panel 275's R1,
*a form that takes an element out of a list or a map*, owed at the landing of feature 3332: the
compiler-engineer, the ffi-pragmatist, the spec-warden, the historian (advisory), the llm-ergonomist as a blind
reading of 96 paid sessions, half of the run it was granted, and the completeness critic twice, over the briefs
and over the reports; then a second reading by three seats of a route the critic found. **Adopted, provisionally**: `erase(@xs, at: i)` and `erase(@m, key: k) -> ()?`, built in, which hand nothing back
and which `check` accepts, for an element that reaches a handle, only where every path has moved it out or ended it; and
the name an element was moved to must have ended it or moved it on by every way out. **Conservative, recorded**: D for a map
alone, a drain and nothing else. The decision issue: https://github.com/heroes-lang/heroes/issues/3432.

Every verdict, number and quotation below is a report's own, under `docs/panel/276-reports/`, unless it says
otherwise. The briefs are `docs/panel/276-briefs/`.

## The proposal, as put to the seats

From `276-briefs/00-shared.md`, verbatim:

> Condition (4) in its own words, panel 275's R1 (iv): *a form that takes an element out of a list or a map*.
> Which, if any? Whether the element is handed to the program is part of the question, not of its terms.
> Robust first (CLAUDE.md § Precedence, as amended 2026-11-22): the spec's budget and Principle 0
> yield to robustness, and a veto on soundness is a refusal.

**The routes**, one line each: **N**, nothing, today's rewrite shown; **T**, a built-in that takes from a place,
`pop(@xs, at: i) -> T` and `pop(@m, key: k) -> V?`; **X**, an exchange, `old = swap(@place, new)`; **W**, a value
without the element, `xs.without(at: i)`; **S**, a list split in two; **L**, an entry lent in place, `f(@m[k])` or
a `match` that lends its payload; **D**, a drain; **P**, the last element alone, or the gap filled with it. T was
put as `take`; `pop` is the seats' name for it.

**Why a form is owed at all.** Under route A a handle, or a value holding one, moves and is never copied. A
program that keeps handles in a list or a map and wants one of them out has, today, two ways: the whole
container moved out and rebuilt without the one, or the handle ended in place and an ended one, or a null, left
where it stood.

## How it sat

- The author's yes to the sitting was given on 2026-12-22, and their bound on the blind run, 50 USD, the same day.
- The briefs were read by the critic before any seat was launched, and its twelve findings changed them
  (`critic-briefs.md`): L, D and P were not among the routes; two of the brief's framing facts were false.
- The seats that build worked in copies of their own from `c02db976c`, the first commit that holds route A whole.
  The spec-warden's and the blind run's reports were written before it, over the build before that one, which
  they name.
- The spec-warden registered its predictions before the first paid session, and the runner copied and hashed them.
- The blind run is in two halves by the coordinator's choice, and the second had not run when this was written.
- One seat's folder was removed by the hourly sweep before its evidence was archived; its commands and what each
  printed were read back out of its transcript into `spec-warden-work.txt`.

## The verdicts

| Route | compiler-engineer | ffi-pragmatist | spec-warden | historian (advisory) |
|---|---|---|---|---|
| **T** | **approve**, spelled `pop` | **approve**, five conditions, a veto on one of them left out | **approve**, four conditions, named `pop` | **approve**, lists and maps |
| **L** by `f(@m[k])` | **approve**, beside T, for maps alone | object until § 13 names what moves an entry | object as the answer; +78 beside T | approve, as a question of its own |
| **L** by a `match` that only reads | built, an offer to the rule | **approve**, beside T | not priced | the same |
| **N** | object | object | object | object |
| **D** | object | not owed, no objection | object, **the conservative choice** | defer |
| **P** | object | object as the default | object | the last alone, as an addition |
| **W** | object | object | object | object for a handle |
| **X** | object | object | **veto**, Principle 0 | not as the only form |
| **S** | object | object | **veto**, Principle 0 | object |

Neither veto meets the route adopted: X and S can be written in Heroes today, and neither takes a key out of a
map. **No seat approves any route but T and L.**

**What each rests on.**

- **The compiler-engineer built T and L.** T: 274 lines in `compiler/` and 126 in `runtime/`, nothing in the lexer,
  the parser, the types or the intermediate form; the compiler's own tests built with it, 2,913, passed; the net's
  `lldb` suite, 17 of 17; a model of the runtime's half under the sanitizers, 400,000 random steps on a map and
  200,000 on a list, agreed at every one. L over it: 44 lines and 19.
- **The ffi-pragmatist ran 64 programs over real C**, a socket pair, SQLite, libcurl and zlib. T is the one route
  under which all four needs are written, a live handle leaving a map among them.
- **The spec-warden counted each text on the reader's tokeniser**: today 15,012; the base, route A's text,
  15,302; T 15,425, **+123**; T and L 15,503, **+201**; D for a map alone +65; the ceiling 16,384. *"The count
  does not choose the route."* It also found where the need is: a generic function that takes an entry out
  of a **map** of handles, tried three ways, is refused each time; for a **list** the function is written today.
- **The historian opened ten languages whose elements move or are linear**: nine give a list a removal by index
  that closes the gap and hands the element back, and the tenth exchanges.

## Disagreements, stated plainly

1. **What a removal does to the map's other entries.** The ffi-pragmatist's runtime shifts entries back into the
   gap: `HeroMapHeader` stays as it is, `HERO_RUNTIME_ABI` stays at 32, and one take moves another entry that nobody
   named, 8 times in 930. The compiler-engineer's marks the bucket GONE: no other entry moves, the header is
   8 bytes longer, and the table is rebuilt at a later insertion when what is gone and what lives pass half of it.
   The two seats were not shown each other's. **They agree on the condition**: the ffi-pragmatist's fourth says
   *"if `f(@m[k])` is ever adopted, the removal must leave the other entries where they are"*, which is what the
   other build does.
2. **`f(@m[k])`**: approve, against object. The objection is to an address inside the table handed to C, which may
   keep it, and it names its own end: § 13 saying what moves an entry.
3. **What to do with `_ = pop(@xs, at: i)` of a live handle.** The compiler-engineer would refuse a `_ =` of a life at
   every call, as a rule of its own. The ffi-pragmatist shows a right program that writes it: the element ended in
   place first, then removed. Both agree that the fix which writes `_ =` must not be `certain` there.
4. **Whether a list needs it.** The spec-warden finds the list's half writable today and prices it at 68 of the
   123; the ffi-pragmatist's own `take<T>` over a list is fourteen lines of Heroes. The engineer counts 84 loops
   written by hand that rebuild a container without one element, 7 of them in the compiler.
5. **The census's classes.** The critic's first pass sorted by a pattern, the engineer by reading: entries removed or
   drained 15 against 17, map reads 34 against 33, `maps.remove` escapes 5 against 8. The engineer's stand,
   being a reading of each line.

## The critic's second pass, and what each finding changed

`critic-reports.md`, every program of it given to `check` by the critic, none run.

1. **The form takes back a refusal route A gives.** An entry read, used and stored back, with one path that forgets the
   store, is refused when it is written as a move and accepted when it is written as a `pop`, the handle lost in silence:
   `p1` against `p5` for a map, `p7` against `p8` for a list, and one function of Rebel's reduced, `k2` against `k3`. No report said
   so. It changed the sitting: route **E** (finding 3) was built and judged before the resolution was written (below).
2. **A hole in route A's own rule**: `c = m[from].must()` then `m[to] @ c` left one handle at two keys, accepted. The
   coordinator widened it the same morning: 11 of 12 wrong programs beside it were accepted, a record's other field and a list's
   other element among them. Repaired in the rule before it landed (`compiler/check/handle_copies_places.hero` and
   `handle_copies_moves.hero`; feature 3332). It bears on every route here, since *move and store back* is only as good as knowing
   which place was stored.
3. **A route nobody listed, E**: an erase that hands nothing back, accepted for a handle only where the walk has seen the place
   moved out or ended. Sent back to two seats.
4. **The map's third state fits the header as it stands**: the count of what is gone kept in the block, after the order
   region, so entries stay, the header stays and the number stays at 32. It ends the first disagreement below.
5. **The end C may refuse is spelled `_ = pop(@m, key: k).must()` for a map**, not `_ = pop(...)`, which is `discarded_failure`; and that
   refusal's message must not offer `.is_err()` over a value that holds a handle, since it drops it.
6. **The spec-warden's registered flip had fired**, today's rewrite at 6 of 6 on the task that was to defeat it, and its verdict had
   not been reopened. So no form rests on the blind reading: a form rests on three things measured by running or by `check`: no generic function
   takes an entry out of a map of handles, the null a rewrite leaves is handed to C by the next reader (134), and panel 275's R1 (iv).
7. **Nobody priced a refusal of a lost life.** After route A each life has one holder, and nothing at `check` asks what happens when that
   holder loses it: by a store over a live entry, by `slice`, by `filter`, by a `?`, with no form at all. It is older and wider than this
   question, and has an issue of its own: https://github.com/heroes-lang/heroes/issues/3433.

Three figures of the seats were corrected by it: the lines that remove or drain are **32 places**, not 40, eight of them counted
twice; the calls of `maps.remove` and `maps.remove_all` are 39, not 41; *"the third state is what the map's removal cannot do without"* is false as
said, the ffi-pragmatist's model passing 92,546 takes with two states.

## The second reading: route E

`276-briefs/erase.md` put one route to three seats on 2026-12-23: **E**, `erase(@xs, at: i)` and `erase(@m, key: k)`, which hand
nothing back and which, for an element that reaches a handle, `check` accepts only where every path moved it out or ended it, by the
same named index, and nothing was stored there since. T was put beside it as it stood.

The compiler-engineer built both forms and then one rule more: **the local that took an element out answers for it**.

| Route | compiler-engineer | spec-warden | historian (advisory) |
|---|---|---|---|
| **E with the local's rule** | **approve**, *"the one I would adopt"* | **approve**, two conditions | not asked: written after its report |
| **E** alone | object while the rule can land, **approve** if it cannot | **approve**, four conditions | **approve** for an element that reaches a handle, three conditions |
| **T** alone | **object**, where its first reading approved | **object**, where its first reading approved | not refuted; preferred the day a lost life is refused |
| **T** with the local's rule | object as built | not asked | not asked |
| **E and T** | object | **veto**, Principle 0 | not asked |

- **What each loses in silence**, of the critic's and the engineer's twenty mistakes, each program written in both forms and checked: T **20**, E **7**, E
  with the rule **1**, T with the rule **4** and five spellings more that it does not name, `_ = cell_close(c: pop(@m, key: k).must())` the plainest.
  *"E asks one question of the place, and what it does not know it refuses. The local's rule names the ways a value may go, and what it does not
  name it accepts."* That is why the two are adopted together, and why the rule is not adopted under T.
- **What each refuses though right**, as first written: T 2, E 9, E with the rule **11**, T with the rule 6. Every one has a small rewrite, checked and
  run.
- **The two cost the reader the same**: over a base of 15,368, T with the two warnings it cannot do without reads 15,604, **+236**, and E
  **+209**; both together **+318**; the ceiling 16,384. *"What differs is that T's two sentences advise and E's one says what is refused."*
- **T is a function over E, never the reverse** (the spec-warden's `g8`): a program that wants the element handed back moves it out,
  erases, and returns it, in a generic function of its own.
- **E's rule has old parents and no parent that is a container** (the historian): LCLint in 1996, SPARK, Linear Dafny, Verus and Cogent
  refuse to free, close or overwrite what still owns something, each asking that the place be emptied first; nobody was found who erases
  one element of a list or map so. Its weak point is knowing that two indexes are one, which Rue answers at a constant index
  only and Linear Dafny and Verus with a prover: so an index `check` cannot name is refused, never guessed. (Rust took the move out
  of an array's element away in 2014 for another reason, dropping without zeroing: RFC 533.)
- **What E alone does not guard**: the local the element went to. `c = m[k].must()`, the erase, and a path that forgets `c` is accepted.
  The languages whose removal hands the element back refuse to lose it; the local's rule is that refusal, for what was taken
  out of a container. **It half fires the historian's flip** (*"to prefer T: `check` comes to refuse a taken handle lost on some path out of
  its scope"*): T with the rule was therefore built and asked, and it is the rule's own blind spots, not T's, that keep it second.
- **An end C refuses** (`consumes when 0`) left the life on and E credited it (the spec-warden's `g2`). As built, the walk asks what the
  answer was asked: `== 0` empties the place on its yes side, `!=` on its no side, through `&&`, `||`, `!`, a `match` or a name. An answer
  compared with a constant of C, `!= SQLITE_OK`, is refused, since `check` has not its value: `!= 0` is accepted.
- **`c = m[k]?` in a function given `@m` was refused though right**, in route A's own rule (`h1`, `h2`, `h8`). Repaired before it landed,
  feature 3332.
- **The spec-warden's four conditions are met by what was built**: a refused end is not credited; `m[k]?` is accepted; a missing key fails
  `missing_key` and a list's index aborts; and the refusal says which path left the place full, and to bind an index that calls something. **The
  historian's three** too: an index with no name is refused, `?` and `fail` count as ways out, and what E does not guard is said above.
- **The rule's sentence costs 53 more**, counted on 2026-12-24 over a base of 15,380: T 15,616, **+236**; E with the rule 15,642, **+262**; 15,677,
  **+297**, in the wording the spec-warden asks at the landing, whose every clause a program of its 81 pays for (`spec-warden-rule.md`, sections 3 and 4).
- **And two things that wording says and the first did not**: a `?` between the move and the erase of a local map's entry, and an element built into a list
  or a record that is then lost, pass `check`. They are feature 3433's.
- **T is four lines of Heroes over E**, run with a handle and with a `str`: a package that wants a hand-back writes `take` once.

## The resolution

**R1. Two built-ins take an element out, and hand nothing back.** `erase(@xs, at: i)` removes the element at `i`, those after it moving down one;
an index out of range aborts, naming its line. `erase(@m, key: k) -> ()?` removes `k`, or fails `missing_key`, as `m[k]` does. The name is taken: a program's own function
may not be called `erase`, as none of ours was (0 declarations at `027b24df0`, where `pop` had 4).

**R2. Where the element reaches a handle, `check` asks the place first.** The call is accepted only where, on every path to it, each handle there was
moved out or ended, by the same index, whose name nothing has changed since. What `check` cannot name it refuses, and says to bind it first. An end
C may refuse empties the place only on the side where C said yes, asked of the call, of a name bound to its answer, or of a name bound to the
test itself, `closed = close(..) == 0`, which the build refused though right and the landing accepts (the spec-warden's first condition). After the call the list or the map is whole. Any other element has no precondition.

**R3. The name an element went to answers for it.** By every way out, `return`, `?`, the end of the function, and before that name is given another
value, it was ended, stored, returned or handed on. In a generic body the debt is told at the call that gives it a handle. Its
refusal, `handle_lost`, says it where C may have refused the end and nobody asked. Section 10 says R1 to R3 in the spec-warden's words.

**R4. No other entry of a map moves.** A bucket left is marked gone, neither full nor empty; the count of them is kept in the block, after the order region, so
`HeroMapHeader` and `HERO_RUNTIME_ABI`, 32, stay. An insertion later may build the table again. The order of the keys stays that of insertion.

**R5. No hand-back is built in.** `take` is a function a program writes over `erase`, four lines, and `pop` stays a name a package may use.

**R6. The entry lent in place is a question of its own**, `f(@m[k])` and a `match` whose arm only reads its payload. Both were built and approved beside a form,
and R4 is the condition the ffi-pragmatist's objection asked for. Neither is what condition (4) asks, and neither is adopted here.

**R7. A life lost by any other holder is a question of its own** too, filed as a feature with its shapes: https://github.com/heroes-lang/heroes/issues/3433. R3 is its narrow half, the
one with no doubt about whether a life is there, since the element was in a container.

**R8. It lands with feature 3332**, behind one gate, and not before: with no `erase` in the language R3 is dead code. The landing owes what the engineer's
report calls owed, run: the rule's own tests after their repair, the net, the time `check` takes on a program that never erases, on a still machine, and a map's
time where nobody removes.

**What would turn it.** More than **16** of the 32 places the census found that remove or drain, rewritten with `erase`, refused as first written, or one
with no rewrite of two lines or fewer: then T with the rule, once its five spellings are closed and run. If R3 cannot land, E alone. The reading of blind
sessions below may turn it too, by the numbers its predictions name.

**What a conservative sitting would have taken**: D for a map alone, a drain and nothing else, +65 tokens, which leaves the rewrite of a list as it is; short of that,
E without R3.

**The third reading, not run when this was written.** 72 blind sessions, T's text against the text of R1 to R3, inside the 50 USD the author granted
(21.09 spent on the first half). The predictions are registered before the first, `276-reports/spec-warden-rule.md`. Its result is written underneath.

**The thirty-two places, read on 2026-12-24** (`276-reports/thirty-two-places.md`): **the resolution does not turn.** 8 of the 32 are refused as first written,
against the 16 that would have turned it and the 12 the compiler-engineer predicted, and each of the 8 has an accepted rewrite of two lines or fewer. All 8 are
right programs by the reader's judgement, `check` alone being asked: `handle_erased` refuses 4, `handle_erased` with feature 3332's `handle_copied` 3,
`handle_copied` 1, and `handle_lost` none.

**It found a hole in what was built, not in what is ruled.** R3 says the name an element went to answers for it; in the prototype a second name did not take the
debt over: after `held = w`, or `w = match m["a"]` with `.ok got => got`, a live handle was lost with `check` at 0. The landing closes it. And section 10 owes two
facts a reader would not have known: a function given the element by `@` counts as ending it only where its signature says `consumes`, and one given the whole
container between the move and the `erase` undoes the move.

**The 72 blind sessions, read on 2026-12-24** (`276-reports/spec-warden-third.md`): **nothing that would turn the sitting fired, and the run is no
reason for the resolution either.** All 72 counted, 18.90 USD, 39.99 for the two halves of the 50 granted. `check` took all 72 programs, and read whole by the seat, no path of one that can run loses an
element, ends one twice or leaves an ended one for a reader: 0 wrong of 12 in each of the six cells. The six rows predicted hold inside their bands; the
sentences that said how a reader of R1 to R3 would fail do not, since none failed. So the two texts are not told apart, and R1 to R3 stand on robustness alone, as
the seat says in those words. For them: 6 of the 36 readers of T believe that a value popped and not stored back is refused, where their text says the
opposite. Against them: the readers approve T 32 times of 36 and this text 20, a count nobody registered.

**It found a promise the build did not keep**: a `?` between the move and the `erase` of a local map drops the name with a live handle, `check` at 0, where the text says such a
way out is refused. The landing refuses it. Three things more are the text's to say there: that nothing between may touch the container whole, that an end C refused leaves the element
in its place (11 of 12 readers of that task could not tell), and that only a closer marked `consumes` counts as an end.

**The 72 programs, built and run on 2026-12-24, ended by 20:06** (`276-briefs/blind/runner-erase/score.tsv`, by the prototype compiler whose `check` had
read them): **72 of 72 build, print what their task asks and give back every handle once**, 12 of 12 in each of the six cells, none refused and none that did not
build. What was still to be seen, three of the 36 programs of R1 to R3 with a handle lost or ended twice, did not come: none has one. So the reading above is no
longer the seat's eyes alone, and nothing the sitting named would turn it is left unrun but one thing: that R3 lands.

**The run was interrupted once**: two sessions, one of each arm, were cut by the network in the night of 2026-12-24 and run again; what was set aside and why is in
`276-briefs/blind/runner-erase/README.md`, its cost inside the 18.90.

## Prior art, per resolution

Pages opened by the historian on 2026-12-22 and 23, and opened again by the coordinator on 2026-12-23 and 24. Every one was *reached first*: the
critic named the route from Heroes' own programs, before anybody looked for its parents.

- **R2, what still owns something is not given up**: LCLint (1996), SPARK, Linear Dafny, Verus, Cogent.
- **R3, a name may not lose what it holds**: Cadence.
- **R4, the order of insertion after a removal, and a key put back last**: Inko, Python.
- **R1, the loop that skips after a removal**: IntelliJ's inspection.

What each page says, with its address, is in the decision's `## Prior art`, one line a page.

## Predictions to score

The rows of the first reading were registered for T, and are scored on `erase` where the sentence still has a meaning, at its
landing in M-promised-surface, unless said:

| seat | prediction | how it is scored |
|---|---|---|
| compiler-engineer | T and L add at most 520 lines to `compiler/` and `runtime/` outside tests, and no case to `compiler/ir.hero` | `git diff --numstat` of the landing |
| compiler-engineer | of the 40 lines that remove or drain, rewritten with `pop`, none is refused again | `heroes check --brief` on each file |
| ffi-pragmatist | libcurl's `t_curl.hero` keeps its binding, loses its hand-written `take`, checks at 0 and prints `easy opened 4, cleaned 4`; `HERO_RUNTIME_ABI` still 32 | `check`, `build`, run, `grep` |
| ffi-pragmatist | SQLite's `t_cache.hero` needs no shim and evicts `SELECT 2` then `SELECT 1` | run |
| ffi-pragmatist | `lent_launder.hero` is refused the day T lands | `check` |
| ffi-pragmatist | `place_zlib_take.hero` still prints `taken: -2, left: -2 -2` | run |
| spec-warden | the specification reads 15,425 within 5 if the base and T land as drafted and nothing else does | `heroes measure --refresh` |
| spec-warden | `check` accepts a generic take from a map of handles written over the form, and none of Rebel's rewritten removals writes a null | `check`, `git grep` |
| historian | with order kept and no tombstones, taking every entry in `keys(m)` order at 80,000 costs at least three times what it costs at 40,000 | `/usr/bin/time -p`, best of five |
| historian | a `range` loop that takes at `i` ends at 134, and `while i < xs.len()` stepping on every turn ends at 0 with the wrong list | run |

**Scored already.** The historian's second holds: the compiler-engineer's `c04` stopped at 134 and `c05` printed
`[4 5]` where `[5]` was meant. The spec-warden's table gave N 4 of 12 on `evict-one`; at half size it wrote 6 of 6
right programs there and 24 of 24 over the four tasks (`llm-ergonomist-run.md`).

## The errors the seats found in the briefs

- *"An index loop, `for i in range(...)`, with a take at `i`, which skips the next element in silence"*: false of that
  loop, which aborts on its last turns; the silent one is `while` (spec-warden, by a run; historian, by reading).
  Corrected in the brief the same evening.
- *"A loop that takes each handle out of a map with `m[k].must()` and ends it is refused"*: only where the handle is
  bound first (spec-warden). Corrected.
- Panel 006's row was quoted by half (historian). Corrected.
- *"`list_inplace_stale_pool` runs at exit 0"*: it stops at 134 since defect 3356's repair (ffi-pragmatist).
- `historian.md` listed Go among the maps that keep the order of insertion; Go's does not (historian).
- The counts of disagreement 5 above (compiler-engineer).
- Neither brief asked what a take **moves**, nor what a take from a lent list does (ffi-pragmatist). Both became
  conditions of the resolution.

## What is open and unrun

- No program was run on Linux or on Windows by any seat.
- The net but for `lldb`; Rebel's lines rewritten; a map that crosses a mailbox after a removal (`check` 0, its run queued). The prototype's second
  emission of itself, listed here as unrun until the evening of 2026-12-24, had run: equal byte for byte to the first (`276-erase/build/stage4.out`).
- What a map pays where nobody removes from it: 0.96 s against 1.01 s at the median, ranges that overlap, on a
  machine at load 17 to 19. A quiet machine owes the number before the landing.
- Everything timed: the machine was never still. The programs of T alone that lose a handle inline ran `check` and were not run.
- The eleven right shapes refused as first written, over programs no seat wrote: the 32 places are the first such reading.
- **An `@` argument whose callee moves the handle out** leaves the caller a place `check` still lets it read: found while Rebel's library was moved to feature
  3332's rule, after the reports. It is that rule's, not this form's, and it is told in the feature.

## Author's verdict

**Pending** until 2026-12-25. The decision issue is https://github.com/heroes-lang/heroes/issues/3432. A yes ratifies R1 to R8 as § The resolution writes them; what the author might have
turned to is the conservative route recorded there, D for a map alone, a drain and nothing else.

**Ratified by the author's reading, 2026-12-25** (the coordinator's `date` read 10:15:47 as the answer was applied), on decision 3432, in the author's words, meant as: *I ratify
panels 276 and 261*, given to the recommendation *1a*: `erase` as adopted, for a list and for a map. So R1 to R8 stand as written; the two holes the readings found in the prototype are closed in
the landing (a second name takes the debt over, and a way out between the move and the `erase` is refused, lane `promised-erase`, 88cba5479); the three facts the text owed are in section 10's
wording for the landing; and R6 and R7, the entry lent in place and a life lost by any other holder, stay questions of their own.
