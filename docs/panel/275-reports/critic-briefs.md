# Panel 275, completeness critic, pass 1: the briefs against the world

Written from 08:27 on 2026-12-21 (`date` read `Mon Dec 21 08:27:25 CET 2026`), pass begun at 08:14
(`date` read `Mon Dec 21 08:14:33 CET 2026`), on `.claude/worktrees/panel-275` at `be08d4de6`
(`git log --oneline -1`). Every program below was run from the critic's own scratch
`.claude/worktrees/275-critic/` with the tree's compiler `.claude/worktrees/rattle-ideas-scratch/heroes-3`
(`--version`: `heroes 0.7.0`, `sources 7054be7c6f54261f`), copies of the files only; nothing was built
or written in the lane or the root but this file. Swap read `used = 575.94M` and load `15.04` at 08:14.
No paid run, no GitHub write.

Findings are ordered by how much each would change a seat's work. Each carries the command that shows
it; a sentence I did not run says *unrun*.

## F1. The sitting's closest precedent is in this tree, and no brief names it: panel 215's `ffi_lock_copied`

A kind whose values are never copied has already landed here. Panel 215 (its file added in `c4fc7979b`, 2026-10-14), Q2, *"a record C
forbids to copy"*: a group record holding a `pthread_mutex_t` is refused as a value, as
`error[ffi_lock_copied]`. Its checker is `compiler/check/lock_copies.hero`, 345 lines (`wc -l`), last
touched `f0d0e058b` on 2026-12-04 (`git log -1 -- compiler/check/lock_copies.hero`). Its header, lines 5
to 12, already lists the copy shapes for such a kind: *"a binding from a place, a by-value parameter, a
result, an argument handed on by value, an element, a comparison. A Heroes record or a fixed array holding
one by value holds it too"*, and it allows *"an `@` lend of the cell or of a field"*. The synthesis,
`docs/panel/215-*.md` lines 84 to 96 and 110, reports what it cost: *"Census of the 905 files with an
`extern`: 0 move at `check` and at `--emit-c`"*, 0 spec tokens. It also reports the blind reading:
*"C 10 of 10 correct and 10 of 10 copying an initialised lock: every reader's read-only helper takes the
counter by value and copies it again to lend it to C"* (lines 101 to 105).

Commands: `grep -rn 'lock_copies\|ffi_lock_copied\|panel 215' docs/panel/275-briefs/` prints nothing.
`git grep -l ffi_lock_copied -- compiler` names `compiler/check/lock_copies.hero` and
`compiler/resolve/aliased_arguments.hero`. `sed -n 84,112p docs/panel/215-*.md`.

What it changes:
- **compiler-engineer**, *"is a type whose values are never copied a core construct by §1.7"*: one has
  landed as a checker module, with no IR or lowering change and no new word. Whether A is that module
  widened to handles plus a move rule is a measurable question, and it starts here.
- **build-affine**, items 1 and 2 (*"enumerate them from the checker and the lowering"*): the
  enumeration exists for a non-copyable kind. Start from it, then say what handles add: moves, `T?`,
  maps, `for`, mailboxes, and the program's own `consumes` functions.
- **llm-ergonomist and spec-warden**: panel 215's 10 of 10 readers copying by value is a prior measurement
  of the very behaviour arm A tests, and it should be in the predictions' ground.
- **00-shared § 3**, *"What was ruled before"*: panel 215 belongs in it. It is the one ruling that went
  the other way, a copy refused on robustness, and it is dated before 2026-11-22.

## F2. The route texts reach `(thread T)`, which the spec calls a handle and lets be copied

Spec § 3, line 110 (`sed -n 110p spec/heroes-spec.md`): *"`(thread T)` | a running thread whose
function answers a `T`; a handle (section 13) with no null, which its `wait` ends"*. Spec § 11, line 393:
*"A copy of a `(thread T)`, bound, kept in a list or a map, or a `for` loop's variable, is that one
thread, and a wait through any copy is its one wait: a second, through any copy, aborts"*. The checker
ends a thread's life at `t.wait()` (`compiler/check/moved_calls.hero` lines 30 to 38 and 54 to 57,
feature 2647), and `moved.hero` line 59 walks threads and mailboxes even where no `extern` ends a life.

Route A's draft says *"A handle, and a value holding one, is never copied"*. Route E's says *"a call that
ends a life is a compile error where the function can still read a copy"*. Read as written, both refuse
what § 11 allows in so many words. A pinned correct program copies a mailbox, `copy = m`:
`tests/golden/run/threads-a-mailbox-number-is-one-for-every-copy-and-another-for-another.hero`. Threads
are also a class the run already stops. I ran `t = spawn(work, 41).must(); copy = t; t.wait();
copy.wait()` in `275-critic/thr/t.hero`: `check` exit 0, run `panic: a thread was waited for twice ... and
every copy of it with it`, exit 134. So §1.12 does not reach threads, and the robustness argument of Q1
does not reach them either.

At the same time, the builder's predicate (build-affine.md item 1: *"what `compiler/check/acquiring.hero`,
`releasers.hero` and `handle_built.hero` already call one"*) is *"a group's `record` with a `tag` and no
fields"* (`handle_built.hero` line 3). That excludes threads and mailboxes, and 00-shared § 2's census
of *"Who writes handles"* counts `-w acquires` alone. So the route texts and the instruments disagree
on what a handle is, and nothing in the briefs says which reading wins.

The sentence owed in 00-shared § 4, a question for every seat: does A or E reach the language's own
handles, `(thread T)` and `(mailbox T)`, whose copies spec § 11 makes legal and the run already stops?
If not, each text needs a scope clause, priced, *a handle a group declares* or the like. If so, § 11's
sentence changes too, and its programs enter the census.

## F3. Q3's test case cannot tell the routes apart; the two-owner shape in the tree is a `retains` result

00-shared Q3 says *"`retains` makes two names for one object legitimate ... (`moved.hero`, lines 38 to
40)"*. Those lines say something else: *"so `X509_free` twice after `X509_up_ref` is correct"*, which is
**one** name released twice. The case the compiler-engineer (item 3) and the ffi-pragmatist (item 2) are
told to run, `tests/golden/run/dead-handle-two-releases-through-one-name-with-retains.hero`, is one
name, `cert`, from line 18 to its end (`sed -n 18,30p`). There is no copy in it, so it moves under
neither route and decides nothing.

The two-name programs in the tree are a `retains` **result**: `b = ob_get(o: a)`, then `ob_put(o: b)` and
`ob_put(o: a)`, in `tests/golden/run/handle-reference-joins-the-life-it-finds.hero` and
`tests/golden/run/handle-two-references-at-two-consuming-positions.hero` (`grep -n retains` on each:
`function ob_get(o: Ob) -> Ob retains ob_put`). `git grep -l -E '\) -> [A-Za-z_?]+ retains' -- '*.hero'`
names 14 files: `tests` 12 and `compiler` 2.

Route E's draft counts *"a value a call it was handed to gave back"* as a copy. So `b` is a copy of `a`,
and `ob_put(o: b)` is an end while `a` is readable: refused. Both programs are correct and pinned at
exit 0. Under route A, `b` is a fresh value C handed out and nothing refuses it. *Unrun: no prototype
exists yet; this is a reading of the draft.*

Replacement for Q3's parenthesis: *"(`moved.hero` lines 38 to 40 speak of one name released twice; two
names for one counted object are a `retains` result, `b = ob_get(o: a)`, in
`handle-reference-joins-the-life-it-finds.hero` and `handle-two-references-at-two-consuming-positions.hero`,
14 files holding `-> T retains`)"*. The compiler-engineer's item 3 and the ffi-pragmatist's item 2 should
name those two files beside the one-name case.

## F4. *"Every refusal above ... rests on cost"* is false, and one brief hands the coordinator's reading to a seat as a premise

00-shared § 3, last bullet: *"Every refusal above is dated before it and rests on cost."* The records
say otherwise:
- **Panel 145**: *"A refcounted box is an ABI break (FFI veto); an affine handle is core (engineer veto)"*
  (`sed -n 314,319p docs/panel/145-*.md`).
- **Panel 177, item 5**: *"R, S and G are refused, R and S on the ffi seat's vetoes"*. Only *"A stays
  refused on cost"* rests on cost (`sed -n 159,162p docs/panel/177-*.md`).

The amendment of 2026-11-22 (CLAUDE.md § Precedence) names what yields: *"Principle 0, the spec's budget
(design.md §1.6) and the spec-warden's vetoes"*. It does not name the compiler-engineer's §1.7 veto or
the ffi-pragmatist's.

Replacement: *"Every refusal above is dated before it. A's at panel 177 rests on cost; at panel 145 A
was refused on the compiler-engineer's veto (core by §1.7), the refcounted box and, at panel 177, R and S
on the ffi seat's vetoes. The amendment names Principle 0, §1.6 and the spec-warden's vetoes as what
yields, and not those two seats' vetoes; whether it reaches them is part of Q1."*

**Leaning sentence**, compiler-engineer.md lines 3 to 5: *"Since 2026-11-22 the most robust solution wins
(CLAUDE.md § Precedence), so a cost you measure is reported and weighed, never a reason by itself to take
a weaker route."* This tells the one seat whose veto panel 145 used against A that its veto ground is
gone. That is the coordinator's reading (feature 3332) stated as a premise. spec-warden.md frames the
same thing correctly, as Q1, *"yours to judge first"*. Replacement: *"Whether the amendment of
2026-11-22 reaches a veto on a core construct is 00-shared's Q1, and yours to judge first: panel 145
refused A on this seat's veto, and the amendment names the spec-warden's vetoes, not yours."*

## F5. The option set: three routes nobody listed, and one draft that is two routes

00-shared § 4 lists A, E, C and D, and says S and G stand refused. Read against
`docs/panel/177-briefs/00-shared.md` lines 62 to 96 and panel 177's resolution:

- **B, the shared box**, is missing from the refused list. Panel 145 refused it on the ffi veto (F4).
  Panel 177's historian (`sed -n 243,247p docs/panel/177-reports/historian.md`): *"`SafeHandle` suggests
  the break is confined: it keeps each C function's signature by unwrapping at every call; it fails at a
  handle inside a C struct, the same place S fails. What B would change is Heroes' value semantics."* It
  belongs beside S and G, with its reason.
- **K, M taught to follow copies.** Teach the existing must-walk (`moved_walk.hero`) that a name, a field
  or an element at a written index bound from a handle place shares that place's life. Then a READ or an
  end of the copy after the end, on every path, is the existing `handle_used_after_end`. It differs from
  E in where it refuses: the copy's later use, not the end. So it accepts a copy that is never used
  again, and it may need no new diagnostic class. Panel 177's brief folded this into A (lines 66 and 67:
  *"copies made before the call, which M cannot see and which is the affine handle itself"*), so it was
  never listed on its own. For it to exist, must-alias facts inside one function would have to be enough
  for the three `limit-a-copy-*` shapes. Each of them is a plain `keep = a` (F6's cases, read).
- **W, the window removed at run time.** The dead set would forget an address only when C hands it out
  again, never after 2^20 ends (`HERO_DEAD_WINDOW`, `runtime/parts/alloc.c:1126`). That closes the
  million-window, `limit-a-copy-read-after-a-million-later-ends-is-not-caught` (run: `ends after the
  target: 1048576`, `the target reads: -1`, exit 0). It closes it for program copies and for the
  aliases C makes (`borrows` hand-backs, callbacks), which no compile-time route reaches (Q2). For it to
  exist, the set's memory would have to stay bounded by the dead addresses C has not reused, a price to
  measure. W does not replace A or E. It is the run-time half of Q2 whichever lands.
- **E is two routes.** Its draft says *"where the function can still read a copy"*. If *can still read*
  means **in scope** (E-scope), a bound copy refuses the end even when it is never read again. If it
  means **read later on some path** (E-live), E comes close to K. My task-1 program `v1` (F8) binds
  `kept = [a, b, c]`, closes `a` and never reads `kept` again. E-scope would refuse it and E-live would
  accept it (*unrun: no prototype*). The compiler-engineer's item 4 asks the may and must question but
  not this one. Both readings should be priced, and the census should carry both.

## F6. More moves than the proposal's item 3 says, and the run-time half loses its witnesses

00-shared § 1, item 3: *"The three `limit-a-copy-*` cases of tests/golden/run/ turn from a run at exit 0
into a refusal at check."* The fourth case of § 2's table,
`limit-a-stale-copy-faulting-in-c-names-the-copy-the-program-kept.hero`, has the same shape (`kept = a`
at line 26, `release(o: a)` at line 28; I ran it: `check` 0, then `before: 42`, `null: false`, `panic:`,
exit 134). It moves under both routes. compiler-engineer.md item 5 says four cases; item 3 should say
the same.

Further, `git grep -l 'nothing has handed that address out since' -- 'tests/golden/**/*expected'` names
**10** run goldens. Each pins the dead set stopping a copy made before the end at exit 134:
`dead-address-copy-in-a-growing-array`, `-in-a-record-field`, `-inside-a-fallible-value`,
`-made-before-the-end-reaches-c`, `-reaching-a-callback-called-by-name`,
`-remembered-through-a-million-later-ends`, `abort-handle-given-back-twice`,
`fixedbugs-a-freed-object-read-through-a-stale-copy-is-not-a-null-handle`,
`fixedbugs-a-real-deallocator-given-the-same-handle-twice` and
`handle-a-copy-made-before-the-end-is-the-runtime-s` (run: `through the copy: 5`, then the panic,
exit 134). Under A or E, most of these programs stop compiling (*unrun*). But panel 177's P and T still
guard C's aliases, so **the unasked question** is: where do the run-time half's program witnesses live
after the landing? The control arm `tests/golden/control/` runs what the strict build refuses (panel
226; `.claude/rules/verification.md`'s map). A census line *"a wrong program now refused"* must not hide
that coverage loss.

## F7. Blind reading: arms A and E contradict the specification they sit in

llm-ergonomist.md: *"one change, in § 13's paragraph at line 497"*. Arm A then still says, at § 3 line
114, *"Every value behaves as an independent copy: after `b = a`, mutating `b` never changes `a`"*, and at
line 117 *"A `ptr`, a `cstr` or a `(mailbox T)` is a copied ADDRESS"*. Arms A and E both still say, at
§ 11 line 393, *"A copy of a `(thread T)`, bound, kept in a list or a map ... a wait through any copy is
its one wait"* (F2). A reader of arm A meets two rules for `b = a` on a handle, so its score measures the
contradiction as much as the text. The arms need the sentences each route would change elsewhere,
from the spec-warden's item 4 (*where the rule lives*). Commands: `sed -n 110,118p
spec/heroes-spec.md`; `sed -n 393p spec/heroes-spec.md`.

## F8. Blind reading, task 1: no wrong program to fall into

I ran `blind/task1`'s header with two programs of my own (`275-critic/task1/`):
- `v1`: `kept = [a, b, c]`, `total(cs: kept)`, then `counter_close(c: a)`, then reads through `b` and
  `c`.
- `v2`: the same, closing `kept[0]` and reading `kept[1]` and `kept[2]`.

Both: `check` exit 0, run `60`, `21`, `31`, exit 0. (A first try named the binding `all` and was refused,
`error[builtin_name_taken]`: a trap a session may meet on any arm.) The task closes the first counter
and never touches it again. So every natural program is correct at run time under every arm, and arm
S's rate can only fall for reasons that have nothing to do with copies. So task 1 measures each route's
refusal of correct model-written programs (the price). It never measures whether a text keeps a model
from writing a stale copy (the benefit), which is the half of the question that §1.12 rests on.

What is missing is a trap task. For example: after closing the first counter, *"print `counter_next` of
each counter still open, from the list you kept"*. The natural program iterates the whole list and hands
C the closed one. Arm S's run then shows the program aborting or reading freed memory, and arms E and A
should refuse it. Under E-scope (F5), `v1` and `v2` are both likely refused (*unrun*), which is the price
half, measurable now.

## F9. Blind reading, task 2: the answers differ in kind by arm, and E and A refuse at one line

I ran `blind/task2/main.hero` as it stands: `check` 0, `fmt` 0, run `the new cell reads 2`, `done`,
exit 0.
- **Arm S**: the right answer needs the run's dead set and C's address reuse. `cell.h`'s first comment
  states the reuse.
- **Arms E and A**: the right answer is a compile error, at line 10, `cell_close(c: a)`, under both. E
  refuses the end with `kept` readable. A refuses reading `a` after `kept = a` moved it.

Item 2 is vacuous when the program is refused, so for E and A the score *"items 1 and 2 together"*
reduces to item 1. And line 10 cannot tell E from A. So the arm-S rate against the E or A rate compares a
run-time prediction with a refusal spotted in the text, not the clarity of two sentences. The scorer
should at least read item 1's cited rule, which separates E from A, and item 3 (the repair), which
separates every arm.

## F10. Blind reading: arm A is scored by an instrument that implements less than arm A's text

build-affine.md: *"a checker pass that REPORTS every place a value reaching a handle is copied ... no
move semantics"*. Arm A's draft also says *"a lent one is not stored, returned or ended"*. So a session's
arm-A program that ends a lent parameter passes the detector while breaking A's text.

The draft is also silent on an array literal handed straight to a parameter, which is a lend or a store
of each element. That is exactly the coordinator's reference for task 1 (*"an array literal handed to
`total`"*). By build-affine.md item 3's definitions, a literal built from places whose sources are read
again (`counter_close(c: a)`) is refused under A-strict and under A-move alike, so the reference itself
would fail arm A (*unrun; an inference from the brief's definitions, to check with the detector*).
Either the draft says what a literal argument is, or the scoring names the reading it used.

## F11. Blind reading: six an arm can see only a gap of five

Two-sided Fisher exact test, 6 against 6 (`python3 -I`, exact enumeration, in my scratch):
- p below 0.05 only at 5/6 vs 0/6 (0.015), 6/6 vs 0/6 (0.002) and 6/6 vs 1/6 (0.015);
- 6/6 vs 2/6 is p 0.061, 5/6 vs 1/6 is 0.080, and 6/6 vs 3/6 is 0.18.

llm-ergonomist.md says *"a difference of one or two of six is noise"*. Replacement: *"a difference below
five of six is not distinguishable from noise at 5 %: 6 against 2 reads p 0.06"*.

Power, same test, exact:
- 0.9 against 0.5: n = 6 gives 0.06, n = 16 gives 0.58, n = 24 gives 0.83;
- 0.9 against 0.3: n = 6 gives 0.26, n = 12 gives 0.83;
- 1.0 against 0.5: n = 12 gives 0.81.

**The smallest design that could say something**: two arms (S and the route the seats lean to), not
three, on a trap task (F8) and task 2. Twelve sessions an arm and a task resolve 0.9 against 0.3 or 1.0
against 0.5 at 80 %. That is 48 sessions, about 11.4 USD at the brief's 0.2375 a session. Three arms at
12 is 72 sessions, about 17.1 USD, above the 15 USD ceiling the brief asks of the author
(`python3 -I -c 'print(48*0.2375, 72*0.2375)'` prints `11.4 17.1`).

## F12. A third shape beside the *"two windows"*: `==` on a copy made before

`275-critic/task2/eq.hero` (task 2's header): `a = cell_open(); kept = a; cell_close(c: a); b =
cell_open(); print(kept == b)`. Run: `check` 0, `kept == b: true`, exit 0.

`eq2.hero` makes no reuse: `kept = a; cell_close(c: a); print(kept == kept)`. Run: `check` 0, `kept ==
kept: true`, exit 0, while the address is still in the dead set.

Spec § 13 promises an abort for `==` on *"it"*, the ended name, and says nothing of `==` on a copy. Panel
231 item 3 (`sed -n 280,285p docs/panel/231-*.md`) defaulted this to *"no abort"*. It is a wrong value,
not a memory fault. But 00-shared § 2's *"The window is two windows"* and the spec-warden's item 3 (*is
D's sentence true*) should carry it, and so should Q4's reach.

## F13. The ffi-pragmatist's brief omits its own predecessor's objection to A

`sed -n 15,25p docs/panel/177-reports/ffi-pragmatist.md`, route A's row: *"object (argued, not compiled):
A handle placed in a C struct view and then released is two uses (SDL3's `SDL_GPUBufferBinding`, then
`SDL_ReleaseGPUBuffer`)"*. The same table's R row speaks of *"6 of 8 correct real-library programs"*, a
corpus of eight that the 275 census of `examples/` does not hold. ffi-pragmatist.md items 1 to 5 name
neither. A struct of handles handed to C by value is the C idiom A would refuse most often in real
bindings (*unmeasured*), so it belongs in item 4 or a sixth item, with the eight programs as a corpus
to rerun under both routes.

## F14. The census has a blind set, and `rebel/examples/` is not named

`heroes check <file> --brief` per file, on the trunk's compiler (copies in `275-critic/tree/`):
- `rebel/library/0.1.0/files/poll/hero_poll.hero`: exit 1, `error[unknown_module]` (a library module
  checked alone);
- `rebel/examples/auth/accounts/accounts.hero`: exit 1, `error[unknown_entry]` (a nested module of an
  app);
- `rebel/examples/auth/main.hero`, a root: exit 0;
- `examples/ledger/db/sqlite.hero`: exit 0.

A file red on both sides *"did not move"* whatever it copies. build-affine.md item 4 asks for *"every
report by line"* in `rebel/library/0.1.0/files/`, and those modules are reached only through roots. The
census owes the count of files whose trunk verdict is already red (*unrun here: no census on this
machine*), and it must read library modules through the roots that reach them.

Also, `git grep -l -w acquires -- 'rebel/*.hero' | grep -v '^rebel/library/0.1.0/files/' | wc -l`
prints 0, while `rebel/examples` holds 1,462 `.hero` files that take handles through `use <rebel>/net`
and the like (`git ls-files 'rebel/*.hero' | awk -F/ '{print $1"/"$2}' | uniq -c`). That is where
programs keep lists of sockets, and the by-line report should name `rebel/examples/` beside `examples/`.

## F15. The negative sentences, and what each rests on

- 00-shared § 2, *"nobody has counted it"*, and build-affine.md, *"nobody has counted it: you count it"*:
  `grep -n -i 'affine\|route A\b\|copies of a handle\|copy sites' docs/panel/177-reports/*.md` found no
  count of copies. That is my vocabulary, so it goes out as *"no count found by <that grep>"*. Panel
  215's census (F1) counted copies of a lock, not of a handle.
- 00-shared § 4, E *"Unbuilt"*: `grep -rln -i 'while a copy\|copy can still be\|copy is still\|copy
  still' docs/panel/` names 165, 064, 215 and 272. I read the hits, and none is route E. Panel 177's
  prototypes were M, P and T. This rests on that grep.
- 00-shared § 3, *"`grep -l -i affine docs/panel/*.md` names it and 125 and no other sitting's own
  file"*: true as run. `grep -rl -i affine docs/panel/` also names the briefs and reports of 147, 177 and
  251. Panel 177's historian approved A *"as the complete answer"* (`177-reports/historian.md:32`), a
  fact the brief does not give.
- historian.md item 2, *"The coordinator knows of none and searched nothing"*: correctly a question.

## F16. `blind/runner/` is not there yet

llm-ergonomist.md: *"its arms and names are rewritten for this sitting and the copy kept in
`blind/runner/`"*. `find docs/panel/275-briefs/blind -type f` lists `brief.md` and five task files, and
no runner. `blind/arms.md` is also absent, but the brief says it is written later. The sentence should
say the copy is owed before the preflight.

Panel 274's figures check out: `7.599924 USD` is `blind/runner/run.log` line 112, and 32 sessions are
its synthesis's line 23. The per-arm spend there ran from 0.69 to 2.55 USD.

## F17. Checked and true, for the record (no finding)

- spec line 497 and its quotation; panel 232's R3 at lines 235 to 238.
- The four cases' outputs and exits, and the fifth case's shape.
- `git ls-files 'tests/golden/run/limit-*'`: 15 files.
- `HERO_DEAD_WINDOW` at `alloc.c:1126`.
- The first case's lines 15 to 28.
- `wc -l` of the six `moved*` modules and of `consuming`, `acquiring`, `releasers` and `handle_built`.
- `handle_used_after_end` at `moved_errors.hero:61`; `consumed_borrowed_handle` at `consuming.hero:196`.
- The `acquires`, `retains` and `borrows` counts by root, and the four `examples/` files.
- design.md line 3822's row and its *"13 of 17"* and *"2 of 17"*; wart 20 from line 4857 (quotations at
  4873 and 4875).
- Panel 177's lines 62 to 96 and 159 to 162.
- `heroes measure spec/heroes-spec.md`: `real 14739 claude-opus-5, 2026-12-12`, *"Headroom: 1645"*.
- `git diff --stat 6ba5b3d4f be08d4de6 -- compiler runtime seed`: empty.
- Panel 274's `real 214.66` and `real 258.28`.
- The spec names no panel, no `design.md` and no repository (`grep -i` for each: nothing).
  `blind/brief.md` and the tasks name no project.

Minor: `moved.hero`'s list of what it leaves to the run spans lines 25 to 29, not 25 to 28.

## F18. The questions the sitting should ask and does not

1. **Scope** (F2): does the route reach the language's own handles, threads and mailboxes, or the
   handles a group declares alone?
2. **The run-time half after the landing** (F6, F5's W): which witnesses keep P and T tested, and does
   the million-window stay for the aliases C makes?
3. **Why not widen panel 215's rule** (F1): a non-copyable kind already landed, census 0 of 905. Is
   route A that checker widened to handles, plus a move rule, and what is the measured difference?
4. **Where the refusal points** (F5, E-scope against E-live against K): at the end, or at the copy's
   later use? The diagnostic of Q6 depends on it, and so does the census.
