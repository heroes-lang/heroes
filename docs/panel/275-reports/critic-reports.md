# Panel 275, completeness critic, pass 2: the reports against each other and the world

Written from 17:15 on 2026-12-21 (`date` read `Mon Dec 21 17:15:12 CET 2026`), its quotes checked
again from 17:20 (`date` read `17:20:02`). Read whole: `275-briefs/completeness-critic.md`, `critic-briefs.md`,
`briefs-repairs.md`, `00-shared.md`, the five seat briefs, the five reports, the three diffs,
`blind/arms.md`, `adopted-route.md`, `blind/runner/plan.txt` and the tail of `blind/runner/run.log`.

**How the runs below were made.** Every program was copied into `.claude/worktrees/275-critic2/` first
and run there; nothing was built or written in a seat's worktree or the lane but this file. The trunk's
compiler is a COPY of the compiler-engineer's pristine stage 3 (`.seat/heroes-trunk`), not a clang build of
the seed: swap read `used = 2660.88M` of 3072M and load 28 at 17:05 (`sysctl -n vm.swapusage`, `uptime`),
and the seed is 43 MB of C. Its `--version` printed `heroes 0.7.0`, `sources 7054be7c6f54261f`, the tree's
key; `git diff --stat be08d4de6 HEAD -- compiler runtime seed` printed nothing. The prototypes are copies
too: `heroes-p3` (`sources 68c357c3443f0f2a`, the compiler-engineer's) and `heroes-detector` (`sources
7ce2dd8f34116d35`, the builder's prototype 2), run with `check` only. A built program's binary ran under
`timeout 20`, its output read through `head -c`. No paid run, no GitHub write (`gh issue view` and `gh
issue list` only), no census, nothing timed.

The findings that could change the adopted resolution come first.

## G1. Under route A's diff, section 13 keeps a sentence that is false, and the ffi-pragmatist is right by a run

**What.** `spec-warden-A.diff` line 42 leaves section 13 saying *"reading it where every path has ended it
is a compile error; elsewhere handing it to C again or `==` on it aborts."* and deletes *"and so does
handing C a copy made before, unless C has since handed its address out again or a million other lives
have ended"*. The spec-warden's reason (its report, W5): *"under A it has no subject left"*. The
ffi-pragmatist (its section 1 item 8) says what remains is false of an alias C made and of an ended
element.

**Run** (copies in `275-critic2/ffi/`, `d1c/`, `d1h/`, trunk compiler):

| program | `check` | run | exit |
|---|---|---|---|
| `ffi/alias_borrows_reused0.hero` (`kept = cell_same(c: a)`, a `borrows` result; `cell_close(c: a)`; a new cell; `cell_value(c: kept)`, `cell_close(c: kept)`) | 0 | `read through the alias C made: 2`, `and the new cell's life ended through it` | **0** |
| `ffi/alias_borrows.hero` (the same, no reuse) | 0 | `panic: ... nothing has handed that address out since: a copy made before the ending call ...` | 134 |
| `ffi/list_inplace_stale_pool.hero` (no copy: `sock_close(s: socks[1])`, a new socket, the list lent to `served`) | 0 | `ids served: 6, open: 4`, `ids served: 105, open: 4`, `open: 0` | **0** |
| `d1c/main.hero` (the spec-warden's, defect 3356's first program) | 0 | `100` | **0** |
| `d1h/main.hero` (`counters[0] == nullptr` after the end, nothing reused) | 0 | `false` | **0** |

`./heroes-detector check <f> --brief` and `./heroes-p3 check <f> --brief` print nothing for
`alias_borrows_reused0`, `alias_borrows`, `d1c` and `d1h`; for `list_inplace_stale_pool` p3 prints
nothing and the detector one line, `26:17 handle_copy_strict` (a receiver), which A-strict refuses and
A-move does not. No route at check reaches the end those programs make.

**Who is right.** The ffi-pragmatist. The clause has a subject under A: the runtime itself calls C's
alias *"a copy made before the ending call"* (`alias_borrows`'s panic above), and `alias_borrows_reused0`
hands that handle to C again after its end at exit 0. Read *it* as the handle, the sentence is false
there; read *it* as the ended name, the document no longer says anything about C's aliases, and a reader
takes the deletion for the window closed. Of the element, the spec-warden concedes it in its own report
(section 6, item 6: *"is false today of an element ... and stays false under an A that changes no
lowering"*) while its diff deletes the clause anyway; `d1h` makes the `==` half false with no condition.

**What the synthesis must do.** Not adopt the A diff's section 13 as written. Keep *"unless C has since
handed its address out again"*, said of what C aliases (and of an element of a `[T]` until defect 3356's
repair lands), which is the ffi-pragmatist's condition (5); drop only *"or a million other lives have
ended"*, and only with W built. Arm A of the blind reading and Part A of `adopted-route.md` both carry the
false sentence (`grep -c 'million other lives' runner/arms/A.spec.md` prints 0).

## G2. The ffi-pragmatist's five conditions on A, against `spec-warden-A.diff` (10:38) as it stands

`arms.md` and `adopted-route.md` both say *"the ffi-pragmatist approves on five conditions"*. Read
against the diff's words (`275-reports/spec-warden-A.diff`, sha256 `033e83bf...`, the hash `arms.md` line 16 gives whole):

| condition (ffi-pragmatist.md, its verdict table) | the diff's words | state |
|---|---|---|
| (1) the lend stays *an argument to a parameter with neither mark*, so a handle reached through `@` may be ended | *"An argument to a parameter with neither mark (section 9) is LENT for the call instead"* | **met** |
| (2a) what is built from a lent handle stays lent | *"what a function was lent, and what it binds or builds from it, is lent too: handed on, never returned, kept past the call or ended"* | **met** |
| (2b) *handed on* includes an `@` argument C only reads (14 array parameters of `SDL_gpu.h`) | *handed on* is not defined; no word of `@` | **unaddressed** |
| (2c) a parameter marked `lent` lends as one with neither mark does | the lend is *"a parameter with neither mark"*; section 9's new words, *"or a lend of what is never copied (section 3)"*, speak of the parameter with neither mark too. A value built as the argument of a `lent` parameter (`sdl_mesh_inline.hero`'s `bindings: BufferBinding lent`) is, by the letter, *"building it into a value"*, which MOVES | **unmet by the letter** |
| (3) what a status-returning retain owes (24 `X509_up_ref`-shaped functions in OpenSSL 4.1.1) | nothing | **unaddressed** |
| (4) a form that takes an element out of a list or a map, with the landing | nothing; *"a built-in that hands an element on"* moves | **unaddressed** |
| (5) section 13 keeps *"unless C has since handed its address out again"* | the clause is deleted (diff line 41 to 42) | **contradicted** (G1) |

And the ffi-pragmatist's **veto on route E's call-result clause, "as drafted and as narrowed"** is a veto
on the words arm E's text carries: `spec-warden-E.diff` line 19, *"or what a function of the program
handed it gave back"*.

**What the synthesis must do.** Not write *"the ffi-pragmatist approves A"* of this diff: one condition
met, one half met, three not, one contradicted. Either the adopted text gains (2b), (2c), (3), (4) and
(5), or the synthesis records the approval as unmet and says which conditions it leaves.

## G3. The blind reading's judges are not the arms' texts (on `arms.md`'s departures)

1. **Arm A's judge refuses the coordinator's own right program for a reason arm A's text does not give.**
   `./heroes-detector check r1/main.hero --brief` (a copy of `blind/reference/r1`): `10:14
   handle_copy_move ... loop: ... copied out of a parameter the function was lent`, `17:21
   handle_copy_strict` argument, `19:21 handle_copy_move` receiver (`slice`). The text lends what a
   function was lent and what it binds from it (`build-affine.md` section 7, its own reading: *"`total`'s
   `for c in cs` binds from a lent list, so `c` is lent ... accepted"*). One line turns it: `for i in
   range(from: 0, to: cs.len())` with `counter_next(c: cs[i])` (`275-critic2/r1/r1_index.hero`, formatted,
   trunk `check` 0) leaves only 17:21 strict and 19:21 move. Every task-1 program with `for c in cs` in its
   `total` is therefore refused under A-move by the judge and accepted by the text, so arm A's price column
   measures the detector. `arms.md` (*"the builder's detector, A-move and A-strict, for A"*) says nothing
   of the builder's own subtraction (*"with a `for` loop's variable read as a lend"*).
2. **Departure 4 (E-scope has no arm) scores readers against a rule they were not given.** Arm E's text
   is E-live's (*"where the function reads after that call ... a copy it made before"*); a bound copy never
   read again is legal in it and refused by `heroes-p3`'s E-scope mode. And p3's E-scope mode is not the
   spec-warden's E-scope text either: the text carries *"the list a `for` loops over aside"* (spec-warden
   section 2), the mode refuses `for c in cells` closing each (`s11`, compiler-engineer section 2, bold).
   The E-scope rate can score the spec-warden's registered prediction; it says nothing of E-scope's text.
3. **Arm E's judge implements more than arm E's text.** `heroes-p3`'s E-live code includes the signature
   rule's part 2 (*stored* through `@`), which the spec-warden says its E text does not list (section 6,
   *"`keep(@box, a)` is not in its list"*), and part 3 (`copy_read_after_lend`), which no E text states.
   `arms.md` does not say which of p3's nine codes count for an arm. On the three references p3 accepts
   `r1` and `w1` and refuses `w2` at 21 (E-live) and 21, 23, 24 (E-scope) (`./heroes-p3 check
   <d>/main.hero --brief`), so task 1's natural shapes do not reach part 3; a reader's `@` helper would.
4. **Arm E's text carries the clause the ffi-pragmatist vetoes** (G2, last paragraph): a third of the
   reading reads a text no synthesis can adopt as read.
5. **The run log names each session's arm, task and replicate**, beside its folder: `tail -4
   runner/run.log` prints, at 17:19:43, `04f64015 S task2 #6 (spent 4.011224, cap 1.00)`. A session's
   folder name carries none of the three; task 2's items 1 and 3 (the rule cited, the repair) are scored
   by reading, and a scorer who reads the log is not blind.
6. **Departure 1 (three routes, four arms with S) is sound on the budget**: `grep -c 'run exit'
   runner/run.log` printed 21 at 17:20 and the next line reads `spent 4.011224`, about 0.19 USD a session,
   about 18 USD for 96, under the 45 USD stop. Its sentence on K, *"the floor the compiler-engineer, the
   ffi-pragmatist and the spec-warden each name as the conservative route"*, is two seats' K **with W**
   (G10); arm K is K without W (`grep -c 'million other lives' runner/arms/K.spec.md` prints 1).
7. **Departure 2 and 3 are sound**: the four `spec.md` hashes and three diff hashes match `arms.md`
   (`shasum -a 256 runner/arms/*`), and the predictions predate every diff, as `arms.md` says.

**What the synthesis must do.** Score arm A with a judge that implements the text's lend (Part A's
build, once it exists, or the detector with the `for` subtraction) and name it; report the E-scope column
as the judge's extra refusals, never as E-scope's text; name the p3 codes that count; keep the log out of
the scorer's sight or say the read items were scored unblind.

## G4. Route W: one seat's condition is already met by another seat's analysis, and Part W tests neither seat's condition as written

- The spec-warden's W verdict: *"approve"*, condition *"object if the engineer's price of the set's
  memory is unbounded for a program that ends lives without end and C never reuses their addresses"*. The
  compiler-engineer's section 8.5: *"16 bytes for every ended life whose address C has not handed out
  again, with no upper bound"*, and for an allocator that never reuses *"it grows for the life of the
  process"*. By reading, the condition is met; Part W's item 3 (a bump allocator, 10^5 to 10^7) meets it
  by construction. `adopted-route.md`'s *"every seat that judged it approves"* is false as a premise
  unless the spec-warden says its condition meant a measured real program.
- The compiler-engineer's condition names *"a long-running program of `rebel/examples/` (a server, 10^6
  requests)"*; `adopted-route.md` restates it as *"a server's dead set"* and points a synthetic bump
  allocator at it, which cannot settle it either way.
- The ffi-pragmatist's W condition, *"object if a correct program is found whose handle arrives from C
  without clearing its mark"*, has its probe (`fill_reused.hero`, its verdict row: *"probed one such
  arrival and ran at 0"*) outside Part W's list.
- **What W must also change, which no report and no brief lists**: the compiler's own diagnostic states
  the window. `compiler/check/consuming.hero:213`, the second note of `consumed_borrowed_handle`: *"unless C
  has handed the same address out again or 1,048,576 more lives have ended since"* (run: `heroes-trunk
  check ffi/alias_callback_ends.hero` prints it). Four goldens pin it: `git grep -l -F '1,048,576 more
  lives' -- 'tests/golden/**'` names `tests/golden/full/fixedbugs-2242-*` (four) besides the limit case
  and its frozen copy. And design.md lines 4906 and 4915 (Part 8, wart 20), and `runtime/parts/alloc.c`'s
  comment at 1098 to 1113. A W that lands `runtime/` alone leaves a false note, class `blocking` by
  `.claude/rules/verification.md`, section Bounded discovery.

**What the synthesis must do.** Ask the spec-warden which reading its condition has, before writing W
as unanimous; add `fill_reused.hero` to W's cases; list the note, its four goldens and wart 20 in W's
landing.

## G5. The two censuses count different things; *"0 in compiler/"* is measured for the detector and inferred for the text

- **Units.** The builder counts FILES (a root refused when any site it reaches is a move, 280) and SITES
  (file, line and column at the landing path, 423 `handle_copy_move`). The compiler-engineer's bar is
  DISTINCT SOURCE LINES: *"more distinct correct lines of `rebel/` and `examples/` than E-live's 1,550"*.
  The 1,550 is `copy_read_after_lend` alone over every root (`rebel/library` 865, `rebel/examples` 604,
  `docs` 51, `examples` 12, `compiler` 11, `tests/golden` 7: its section 6.6 table), so in `rebel/` and
  `examples/` it is 1,481, and E-live's own code adds 123 lines beside it.
- **The builder's move sites as distinct lines**, by a count of its `.scratch/census/move-all-handles.txt`
  (read, not written: `python3 -I` grouping by path and line): 399 lines, `rebel/library` 182,
  `rebel/examples` 179, `tests` 34, `docs` 4, `examples` 0, `compiler` 0; of the 423 sites 206 are `[lent]`
  (a copy out of a parameter without `@`) and 217 `[again]`. In the engineer's unit A-move refuses 361
  lines of `rebel/` and `examples/` against a bar of 1,481: under it fourfold. In files, A-move's 280
  against E-live's 287 (two-part) or 291 (third part): equal. A synthesis that sets 280 files beside 1,550
  lines compares two units.
- **Neither bound holds for the text.** 280 is an upper bound on the lent axis only (builder section 7,
  *"MORE"*); on its *"LESS"* list (`repeat`, `sort`, `filter`, `find`, `fold`, `map`, `default`, generic
  bodies, the Heroes library, places rooted elsewhere) the detector can only under-count. So *"A refuses
  at most 280 files"* is false as a claim about A.
- **"0 in compiler/"**: measured, for the detector, on `compiler/main.hero` (which reaches every module)
  and the 120 other clean roots; its compiler sites are 31, all `handle_copy_strict` (`grep -hE
  'error\[(handle|thread|mailbox)_copy_' .scratch/census/proto/compiler%main.hero.txt` in the builder's
  copy, read: the `Ledger` handed by value, `begun.must()`, constructions in `run_lock.hero`). One caveat:
  the builder's trunk side for `compiler/` ran 10:39 to 10:40, after its `checker.hero` edit, so the tree
  both sides read held the detector's modules (its sanity line, *"other lines moved: 0"*, says it changed
  no verdict). For the text it is an inference: the compiler's one handle chain is `Lock` in
  `run_lock.Taken` in `staging.Ledger` (`git grep` of `compiler/fetch/run_lock.hero` and `staging.hero`),
  and `git grep` found no list or map of any of the three, so the built-ins the detector misses have
  nothing to reach there. Unrun against a text-true build; Part A's census settles it.

## G6. A route nobody listed: route A scoped to a handle type some `extern` ends

Three of the four correct test programs A-move refuses (`build-affine.md` section 6, *"4 run to their
end"*) copy a handle whose type no call of the program ends: `grep -c -E 'consumes|transfers|acquires'`
prints 0 for `fixedbugs-a-handle-compares-as-an-address.hero`, `fixedbugs-419-...` and `fixedbugs-400-...`
(7 for the fourth, `the-platform-layer-...`). A copy of such a handle cannot be made stale by any end the
language sees, and the dead set never holds its address, so refusing it buys no robustness at check and
costs the programs that keep a handle to compare it later (the four goldens' own shape, `[a] == [b]`,
`Held(h: a, ...) == ...`). Section 13 already draws that line (*"where any `extern` consumes a handle
type"*). **For the route to exist** the rule's reach would be *a handle a group declares whose type some
`extern` consumes or transfers*, and what it saves is unmeasured: the detector's message does not name the
type, so the share of the 423 sites and 280 files is unrun; the command that settles it is the detector
with `releasers`' predicate added to `reaches_handle`'s answer, over the same census.

## G7. Defects in the reports that nobody filed (defect 3356 aside)

Searched with `gh issue list --state all --search '"copy made before" in:title,body'` and `--search
"callback consumes handle C hands"`: 3356, 2975, 2255 and older closed ones, none of these.

1. **The runtime's panic says *"a copy made before the ending call"* where there is none**
   (`runtime/parts/alloc.c:1248`). Run, trunk: `ffi/alias_borrows.hero` (C's `borrows` alias, no copy of
   the program's), `ffi/struct_from_c.hero` (the read is of the program's ORIGINAL `easy`, line 23, its
   life ended through the struct field C wrote), `w1/main.hero` (a copy of `blind/reference/w1`: the list's
   own element, the copies made after the end). All three exit 134 with that sentence. Found by the
   spec-warden (W2) and the ffi-pragmatist (item 6); a false message is `blocking`. 3356's repair changes
   the `w1` case and not the other two.
2. **`consumed_borrowed_handle`'s first note prescribes a fix with no spelling for a callback.** Run:
   `ffi/alias_callback_ends.hero` is refused with the note *"Write the parameter `@c` ... with `consumes`
   ... and `@` before its argument at every call"*; `ffi/alias_callback_ends_at.hero`, which does that,
   is `type_mismatch` (*"only `lent` fits where `@` is asked"*). So a destroy-notify callback (`uv_close`'s
   `close_cb`, GLib's `GDestroyNotify`, SQLite's `xDestroy`) cannot end the handle C hands it, and the
   message sends its reader into a second error. The ffi-pragmatist found it and searched once.
3. **Defect 3356 through a helper**: `ffi/list_inplace_stale_pool.hero` (G1's table) is 3356's cause
   (`compiler/emit/handle_place.hero` lines 20 to 22) reached through a lent parameter at an index only
   the run knows. Not a new defect: a case 3356's body does not run (it runs `main` at a constant index)
   and its repair owes. It is also the form route A bends a list of handles toward (ffi-pragmatist section
   3.5), which makes 3356 a precondition of A's robustness, not a side issue.
4. **A question, not filed here**: the rule `extern_across_modules` (*"an extern is never reachable across
   a module boundary"*, the message at `compiler/module/diagnostics.hero:226`, read; ruled at issue 697)
   is stated nowhere in the specification by this search: `grep -n -i -E 'extern_across|across a
   module|module boundary|across modules' spec/heroes-spec.md` printed nothing at 17:20, and section 1's
   lines 20 to 45, read, hold no such rule. The ffi-pragmatist's veto on E's narrowed clause rests on it.

## G8. Q0 and Q1: who answered, and whether they agree

- **Q0.** Compiler-engineer: leave threads and mailboxes out; a stale thread value can never name a later
  thread (`hero_thread_slot_of` checks the generation, `runtime/parts/mail.c:823` to `833`, read: true).
  Spec-warden: left out in all three diffs. Ffi-pragmatist: section 13 may claim the refusal only for a
  handle a group declares. Builder: counted apart, no verdict. **Historian: no answer**, and its evidence
  leans the other way: *"the four that own a non-copyable kind made the join handle one"*, and its
  condition 6 reads as a standing answer that the join handle is not copied. Nobody ran anything against
  the historian's reading. The synthesis should say the historian's precedent points the other way and
  why the runtime's generation check (mail.c) makes it moot here.
- **Q1.** Compiler-engineer: yes, through CL-012's own clause (*"the rule does not suspend Principle 0"*,
  `docs/records/contract/case-law.md:205` to `217`, read: quoted rightly), which the amendment removes.
  Spec-warden: yes for the class. Ffi-pragmatist: its earlier vetoes were robustness and stand; its
  objection to A was cost and is withdrawn. **Historian: no answer** (`grep -n -i 'Q1\|amendment'` prints
  nothing; it had no shell). The three that answered agree that the amendment turns a cost-veto on A into
  a price; they differ only on the mechanism.

## G9. Contradictions between seats, and which a run settles

1. **Is D's sentence true?** Compiler-engineer, route D: *"D's sentence stays true and owed whatever
   lands"*. Spec-warden: *"it cannot stand as written"*. `d1h` (G1's table: `check` 0, `false`, exit 0, no
   address reused) settles it for the spec-warden: the sentence promises an abort for `==` on it with no
   exception, and the run gives none.
2. **A is *"the only one that reaches a wrapper's close"*** (spec-warden, A's `argument`, line 400). True of A among
   texts that exist; the compiler-engineer's `heroes-p3` reaches it too, by a third signature rule no text
   states: `./heroes-p3 check ffi/wrapped_limit.hero --brief` prints `copy_bound_at_lend` and
   `copy_read_after_lend` at 22, at the price of 1,550 lines and the compiler.
3. **Is A blind to an end inside a helper lent a record with `@`?** Not where a copy exists, by both
   seats' data: the builder's table refuses all ten goldens of 00-shared section 2 under A-move, the three
   helper ones included (`dead-address-copy-in-a-growing-array` 28:16, `-in-a-record-field` 30:12,
   `-inside-a-fallible-value` 28:15), and `./heroes-detector check ffi/wrapped_limit.hero --brief` prints
   `21:18 handle_copy_move`. A is as blind as every route where no copy exists (`d1c`,
   `list_inplace_stale_pool`: silent under both prototypes, exit 0 on trunk). And *"6 of 8"* measures
   exposure, not wrong programs: `examples/` moves 0 files under A-move and under every mode of
   `heroes-p2`. It is also five fields and one whole `@` parameter ended under `when 0`
   (`examples/sqlite/main.hero:140`, the ffi-pragmatist's table); the spec-warden's *"held in a field"* is
   true of five.

## G10. The conservative route each report supports (no choice made here)

- Compiler-engineer: **K with W**, K's verdict *"object as the answer to feature 3332; it is the floor
  this seat would approve if A is refused on its census"*, its condition *"approve, in its must-only form
  and together with W, on the day A's census is judged too dear"*;
  D *"**object** as a route"* (its line 1018).
- Spec-warden: **K with W**, *"Conservative would be K with W, 14,764"*; D *"cannot stand as written"*.
- Ffi-pragmatist: **K** *"as what conservative would be"*, with W approved *"beside any route at
  check"*; D *"object if alone"*.
- Historian: **D**, *"approve as the conservative text on the record"*; K *"approve as a step"*.
- 00-shared section 4 named D.
Whatever is written, its section 13 needs 3356's repair or `D-true`'s +14 (spec-warden, measured) to be
true, and keeps the clause on C's aliases (G1). The K arm tests K without W.

## G11. `adopted-route.md`: framing facts it hands its agents

- *"At run, route W beside it: every seat that judged it approves"*: conditional, and one condition is met
  on paper (G4).
- *"the spec-warden ... stands aside if the census and the text come clean"*: its condition has a third
  part, *"the element is emptied or refused so that section 13's remaining sentence is true"*, and its
  items 1 to 3; the brief forbids Part A to touch 3356, so Part A alone cannot meet it. Say so to the
  agent, or the agent reports A as clean when the warden would not stand aside.
- *"the ffi-pragmatist approves on five conditions"* with the diff as the text: G2.
- Part W's *"the compiler-engineer's condition"* is restated wider than the seat wrote it (G4).
- No sentence found false about paths, hashes or the seats' numbers: the A diff's sha256 equals
  `runner/arms/A.diff`'s, the compiler-engineer's W figures and the ffi-pragmatist's *"96 addresses for
  2,097,152 statement lives"* are as the reports say.

## G12. Smaller, said once

- Q8's witnesses after a landing are the ffi-pragmatist's `alias_borrows.hero`, `alias_borrows_ends.hero`
  and `struct_from_c.hero` (134 through the dead set with no copy of the program's), which live in a seat's
  worktree that the sweep will remove; the synthesis owes them a place under `tests/golden/run/`.
- The historian had no shell and wrote no hour; its precedent table is the one report that neither ran
  nor could run, as it says.

## The question the sitting should have asked and did not

1. Which handles does a never-copied rule need to reach for robustness: every `tag` record, or the types
   some `extern` ends (G6)?
2. Which of the language's own messages state the window or call C's alias a copy, and change with the
   landing (G4's note and goldens, G7.1's panic)?
3. What a real binding hands out as a `tag void` handle that is not a reused address (an id, a counter),
   which is where W's memory grows without bound; the reports priced SQLite alone.
