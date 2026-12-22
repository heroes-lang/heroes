# Panel 275, compiler-engineer: report

Written as the work goes, in the seat's copy `.claude/worktrees/275-compiler-engineer` (detached at
`be08d4de6`, `git log --oneline -1`). Every number carries its command; a sentence not run says *unrun*.
A time is written only after `date`.

## 0. State of this report (updated as the seat works)

- 09:34 (`date`: `Mon Dec 21 09:34:35 CET 2026`): briefs read, stage 1 started. `sysctl -n vm.swapusage`:
  `used = 567.94M`. `uptime`: load averages `13.96 29.96 22.44`.
- 09:34:55: stage 1 done (`clang -I runtime seed/heroes.c runtime/runtime.c -o heroes-1`, exit 0).
- 09:39:16: stage 2 done (`./heroes-1 build compiler/main.hero -o heroes-2`, exit 0, its log's `date`).
- 09:44:51: stage 3 done (`./heroes-2 build compiler/main.hero -o heroes-3`, exit 0). `./heroes-3 --version`
  printed `heroes 0.7.0` and `sources 7054be7c6f54261f` before any edit; a pristine copy is `.seat/heroes-trunk`.
- 09:46:20 to 10:05:46 (its log's two `date` lines): the trunk side of the census, `xargs -P 5`, one
  `timeout 600 heroes-trunk check <file> --brief` per file of `git ls-files '*.hero'` (10,615 files, `wc -l`),
  each file's output and exit kept in `.seat/trunk/`. Exits: 4,762 at 0 and 5,853 at 1, no timeout
  (`grep -h '^EXIT' .seat/trunk/* | sort | uniq -c`). Taken under load (load average 40.81 read at 09:54,
  another seat's census beside it); nothing in it is a time.
- 10:02:17: the first prototype built (`./heroes-3 build compiler/main.hero -o heroes-p1`, exit 0), `sources
  0f7c24b90536905e`. ALL THREE MODES ARE BUILT, in one binary, each speaking under its own provisional code
  (section 2), so one census reads three routes.
- The seat was stopped by an API limit at about 09:57 and resumed at 10:37 (`date`: `10:37:08`); both
  background jobs above had finished by themselves, nothing was cut half-way (`pgrep -fl heroes` showed no
  process of this copy; `heroes-p1 --version` answers).
- 10:37 (`date`: `10:37:57`): first reading of `heroes-p1` (before the second round of edits, section 3 says which): the four
  cases of 00-shared section 2's table are refused by all three modes, exit 1 each
  (`./heroes-p1 check tests/golden/run/<case>.hero --brief`):

  | case | E-scope `copy_bound_at_end` | E-live `copy_read_after_end` | K `copy_used_after_end` |
  |---|---|---|---|
  | `limit-a-copy-given-back-after-c-reused-...` | lines 24, 27 | line 24 | line 27 |
  | `limit-a-copy-read-after-c-reused-...` | line 27 | line 27 | line 29 |
  | `limit-a-copy-read-after-a-million-later-ends-...` | line 22 | line 22 | line 31 |
  | `limit-a-stale-copy-faulting-in-c-...` | line 28 | line 28 | lines 30, 31 |

  and `handle-reference-joins-the-life-it-finds`, `handle-two-references-at-two-consuming-positions` and
  `dead-handle-two-releases-through-one-name-with-retains` stay at exit 0 with no line printed.

(Sections below are filled as each measurement lands; an empty heading is work not yet done.)

- 10:42:03: the second prototype built (`./heroes-3 build compiler/main.hero -o heroes-p2`, exit 0, `sources
  3676040d40e05a4f`), which is the one every number below section 2 is read from. It adds to the first: a
  copy handed to the same call that ends the place, a copy that is a parameter the function borrowed (both
  are reads no later line of the body shows), and messages that do not say which of the two names was the
  copy. Its census started at 10:42 (`xargs -P 6`, load average 15.33 read as it started).

- 10:57 (`date`: `10:57:40`): **a hole found in all three modes while the census ran, and a third prototype
  started for it.** `.seat/cases/s42_helper_ends_and_rebinds.hero`: `kept = p.l`, then `shut(@p)`, a
  function of the program whose body is `cell_close(c: p.l)` and `p.l @ cell_open()`, then
  `cell_value(c: kept)`. The trunk accepts `shut` with no mark (it re-binds what it ended, which is what
  `never_rebound` asks), `heroes-p2` says nothing at the read of `kept` under any of the three codes, and
  the binary built by `heroes-3` prints `3` there, the value of the cell `shut` opened, read through the
  stale copy: the second limit case with the end inside a helper. So *"decided inside the function and
  from the signatures of what it calls"* needs a THIRD part of the signature rule (section 3), and
  `heroes-p3` tells it under two codes of its own, `copy_bound_at_lend` and `copy_read_after_lend`, so the
  second census prices it apart and every `heroes-p2` number stays what it was. `sysctl -n vm.swapusage`
  before its build: `used = 567.94M`; load averages `34.13 30.36 24.54`.

- 10:42:35 to 11:04:57 (its log's two `date` lines): **the census of `heroes-p2`, complete**, 10,615 files,
  `xargs -P 6`, no timeout. Exits 4,460 at 0 and 6,155 at 1 (`grep -h '^EXIT' .seat/proto/* | sort | uniq
  -c`), against the trunk's 4,762 and 5,853: 302 files moved from 0 to 1 under some prototype code, none
  the other way. Read by `python3 -I .seat/analyze.py` (files) and `.seat/sites.py` (distinct source
  lines, paths normalised, since one library line is reached by many roots). Headline, section 6 has it
  whole: **E-scope 288 files, E-live 287, K 24**; distinct source lines refused **208, 124 and 16**; of
  E-live's 107 lines in Rebel's library **102 are the signature rule's** (`returned`, `stored`), every one
  read so far a correct program (`accepted = accept(listener)`, `pipe(@reader, @writer)`, a statement
  opened on a connection); no file of `examples/` moved under any mode; seven of the ten goldens of
  00-shared section 2 stopped compiling under all three modes, and **the other three did not under any**,
  because their end is inside a helper lent the record with `@` (`closed(@db)`), which is the hole of the
  10:57 line above, now with three witnesses in the project's own goldens.
- 11:04:56: the build of `heroes-p3` started (`./heroes-3 build compiler/main.hero -o heroes-p3`), with the
  signature rule's third part and, for a copy that is a parameter the caller keeps, the question asked at
  each way out of the function instead of at the end (the one line K refused in Rebel,
  `sql/sqlite/internal/statements.hero:88`, is a correct program: the next line drops the element).
  `sysctl -n vm.swapusage` read `used = 1196.31M` before it and `1482.25M` at 11:08, so its census waits
  for swap to fall under 1,500M with room.

- 11:10:05: `heroes-p3` built (exit 0, `sources 68c357c3443f0f2a`, which is the tree's key by the hook's
  mirror, `provenance.tree_sources`). On the 44 shape cases it differs from `heroes-p2` in two, `s41` and
  `s42`, both by the new codes; the three goldens `heroes-p2` let through are refused under them.
- 11:11:07 to 16:40:06 (its log's two `date` lines): **the census of `heroes-p3`, complete**, 10,615 files,
  `xargs -P 5`, exits 4,437 at 0 and 6,178 at 1, no timeout and no file without its `EXIT` line. Its files
  were written in bursts from 11:11 to 16:18 (`ls -lT`): the machine was not awake throughout. Nothing in
  it is a time. No file of the tree was edited while it ran.
- The seat was stopped a second time at about 11:14 (a network error, the coordinator's word) and resumed
  at 16:47 (`date`: `16:47:11`); `git status --short` showed the seven modified and five new modules as
  left, `heroes-p3 --version` answers.
- 16:48 (`date`: `16:48:27`): **two programs of other seats, run here on copies under `.seat/ext/`** (their
  folders read, never written). The spec-warden's `build/warden/t/d1c/main.hero`: `heroes-3`, `heroes-p2`
  and `heroes-p3` all exit 0 at `check`, and the binary `heroes-3` builds prints `100` at exit 0. It holds
  NO copy: `counter_close(c: counters[0])` on one branch, then `counter_next(c: counters[0])`, the same
  place, after C reused the address. So no mode of a walk that follows copies can see it, and the
  spec-warden's sentence stands: *a copy made before* is not the whole window (section 5 says what would
  see it). The ffi-pragmatist's `p275/h/wrapped_limit.hero`: `heroes-3` and `heroes-p2` exit 0, as that
  seat predicted for E and K, and the binary prints both lines at exit 0; `heroes-p3` refuses it at line
  22 under `copy_bound_at_lend` and `copy_read_after_lend`, and K says nothing. It is the shape of the
  three goldens above.

- 16:54 (`date`: `16:54:22`): every section below is written; the verdict is section 9. Checked last: no
  file moved from 1 to 0 on either prototype side (302 and 325 moved from 0 to 1, by a script over the
  three folders of results).

### The prototype in one paragraph (so a stopped seat leaves the design)

One knowledge, three refusals, all in one binary. The walk of `compiler/check/moved_walk.hero` now carries,
beside what it carried, a list of EDGES in the flow (`compiler/check/flow_copies.hero`): *place X and place
Y hold a copy of one value that can hold a handle*, each edge `must` (one value on every path, whole place
for whole place) or may, kept transitively closed, dropped at a write that covers either place and when the
block that declared either is left, joined by union where paths meet (`must` only where both paths say so).
What a value holds a copy of is one exhaustive `match` over the tree's expressions
(`compiler/check/moved_sources.hero`); whether a type can hold a handle is asked once per type
(`compiler/check/moved_reach.hero`, over `check/reaches.hero`). At a call that ends a place
(`compiler/check/moved_copies.hero`, `after_call`): **E-scope** refuses if an edge reaches the place
(`copy_bound_at_end`); **E-live** records the other end of the edge as owed and refuses the CALL at the first
later read of it (`copy_read_after_end`); **K** ends the other end too where the edge is `must`, so the
existing verdict refuses its read on every path (`copy_used_after_end`). A thread's `wait` speaks under
`copy_bound_at_wait`, `copy_read_after_wait`, `copy_used_after_wait`, so one census prices Q0. Since
`heroes-p3`: a place lent with `@` to a function of the program not marked `consumes` is taken for an end
of what it holds (`copy_bound_at_lend`, `copy_read_after_lend`), and a copy that is a parameter the caller
keeps is asked at each way out of the function (`at_exit`).

## 1. Brief sentences found wrong

Three, each with the command that shows it. None changes what the brief asked this seat to build.

1. **00-shared section 4, of E-scope, E-live and K alike: *"decided inside the function and from the
   signatures of what it calls, never from a callee's body"*.** As a premise it does not hold on today's
   signatures: a function that ends a PART of an `@` parameter, or ends it and binds another, carries no
   mark, so its caller cannot know a life ended. Shown by `./heroes-p2 check
   tests/golden/run/dead-address-copy-in-a-record-field.hero --brief` (exit 0, no line, under all three
   modes; the same for `-in-a-growing-array` and `-inside-a-fallible-value`), each a golden pinned at a
   `!panic`, and by `.seat/cases/s42`, whose binary prints the new cell's value through the stale copy. So
   the brief's own expectation, *"the ten goldens ... are expected to stop compiling"*, holds for seven,
   and for the other three only with a third part of the signature rule the brief does not name, whose
   price is section 6.6. (00-shared marked that expectation *unrun*; this is the run.)
2. **The seat brief, item 1: *"a value sent to a mailbox"* among the constructs that copy a handle.** For
   a value that holds a handle the spec says the opposite, `sed -n 393p spec/heroes-spec.md`: *"a handle,
   or a value holding one, crosses only through a mailbox, written `m.send(@v)`, which empties it, its
   life going with it"*. A send is a move, the one the language already has. The brief told the seat to
   enumerate from the compiler and not from its list, so this cost nothing but a row of section 2; the
   prototype's own `sent` edge is too wide for the same reason and section 6.3 says what it cost.
3. **Carried by both briefs from the record: an affine handle is *"core by §1.7"*** (00-shared section 3,
   quoting panel 145, panel 177's shared brief and design.md Part 6, line 3822). By §1.7's own test
   (design.md lines 433 to 436, *"the type checker and the lowering and the backend"*) it is not:
   `git show --stat --format= f57af53da | grep -c 'selfhost/ir/'` prints 0 for the kind never copied that
   landed, and this seat's whole prototype, three modes of a walk that follows copies, shows no file
   outside `compiler/check/` in `git status --short`. Section 8.2 has the argument; the sentence is the
   record's, the brief only repeats it as what was ruled, and it is the ground this seat's veto of panel
   145 stood on.

## 2. What the walk must follow (brief item 1)

**Enumerated from the tree, not from the brief's list.** `compiler/ast.hero` (737 lines, `wc -l`) declares
11 statement kinds (`StmtKind`) and 23 expression kinds (`ExprKind`); `compiler/ir.hero` declares 22
operations (`OpKind`) and 6 terminators (`sed -n 198,330p compiler/ir.hero | grep -E '^    [a-z_]+$'`). A value
that can hold a handle moves between places through ten of the operations and one terminator: `load`, `store`,
`call`, `construct`, `field`, `index`, `map_get`, `payload`, `copy_out`, and `return_term`. In the surface
tree that is the list below, and the prototype's `moved_sources.of` is one exhaustive `match` over the 23
expression kinds, so the language's own exhaustiveness rule (spec section 8) is what keeps a new kind from
being left out in silence. `compiler/check/lock_copies.hero`'s header (lines 5 to 13) lists six copies for a
kind never copied: *a binding from a place, a by-value parameter, a result, an argument handed on by value,
an element, a comparison*. The list here is longer because a handle, unlike a lock, is legal inside a value
that is built and passed.

| # | construct that copies | tree node | prototype | shape tag |
|---|---|---|---|---|
| 1 | a second name, `kept = a`, `kept @= a` | `bind`, `declare` of a place | reached, `must` | `bound` |
| 2 | a field or an element bound from it, `x = p.l`, `x = xs[0]` | `bind` of `field`, `index` | reached, `must` at a written index, may at an index only the run knows | `bound` |
| 3 | a re-binding, `kept @ a`, `p.l @ a`, `xs[i] @ a` | `mutate` | reached; the write first drops what the place shared | by the value |
| 4 | a record built holding it, `App(db: db)` | `call` of a record | reached, `must`, field by field | `built` |
| 5 | an array or a map written holding it, `[a, b]`, `{k: a}` | `array`, `map` | array: reached, `must`, element by element; map: reached, may | `built` |
| 6 | a variant's case holding it, `.full(c: a)` | `variant_case` | reached, may (no path names a payload) | `built` |
| 7 | a pattern's payload, `.full f =>`, `.ok h =>` | `Pattern.binding` | reached, may; skipped where the binding's own type holds none (`.err e`) | `payload` |
| 8 | a loop's variable, `for h in hs` | `for_in` | reached, may (`hs[?]`) | `loop` |
| 9 | a `T?` holding one: `e?`, `.must()`, `.default(v)` | `try_expr`, `method` | reached: `e?` as `e`; the two methods as a call's result, may | `returned` |
| 10 | an `if` or a `match` whose arms give it | `if_expr`, `match_expr` | reached, may; a block's value is its last expression | `chosen` |
| 11 | the result of a call of the program's own, by name, through a value, after a dot | `call`, `method` | reached by the signature rule (section 3), may | `returned` |
| 12 | a built-in that copies an element: `push`, `slice`, `sort`, `keys`, `map`, `filter`, `fold`, `find`, `m[k]` | `call`, `method`, `index` | reached as 11: what any argument or the receiver holds, may | `returned` |
| 13 | a value stored through an `@` parameter by the callee | `Arg.mutable` | reached by the signature rule, may | `stored` |
| 14 | a value sent to a mailbox, `m.send(@v)`, and received | `method` on a mailbox | NOT a copy for a value that holds a handle: the spec makes it a move (section 1 of this report). The prototype follows it as one all the same (the mailbox holds it, may; a receive is 12), which is too wide, and section 6.3 shows the correct goldens that costs | `sent` |
| 15 | a thread's argument, `spawn(f, x)` | `call` of a built-in | refused by the checker today for an `x` that holds a group's handle (spec section 11: it *"crosses only through a mailbox"*); for a mailbox or a thread, reached as 12 | `returned` |
| 16 | a by-value parameter: the callee's copy of the caller's value | `Param` without `@` | reached from both sides: in the caller by 11 and 13; in the callee an end through a copy of it is refused, the caller reading it after the return | `borrowed` |
| 17 | a copy handed to the same call that ends the place | two `Arg`s of one call | reached: refused at the call | `same-call` |
| 18 | `==` on it | `binary` | a READ of the copy (E-live, K), never a copy of its own | none |
| 19 | `return e` | `return_stmt` | not a copy inside the body; the caller's 11 | none |

**Not reached, said so:**

- **A copy C makes.** A `borrows` hand-back, a handle C passes to a callback, a handle C keeps in a struct of
  its own, an `extern`'s result of any word. `moved_sources.called` answers *nothing* for an `extern` on
  purpose (section 4). No route at check reaches these; they stay the dead set's.
- **Two parameters of one function holding one handle, read inside the callee.** The callee's walk sees two
  unrelated places. The caller's walk sees it only where the same call also ENDS one of them (row 17). A
  callee that ends neither and stores one is row 13.
- **A chain of copies through cells that needs more than two turns of a loop** (`d @ c`, `c @ b`, `b @ a`
  in one body): `moved_walk.looped` walks a body twice, which is the fixpoint for ends (its comment, lines 82
  to 85) and is not one for a chain of edges. Unrun as a failing case; the repair is to repeat the silent
  pass until the edges stop growing, a loop of about ten lines.
- **A record holding a thread** is not asked by `moved_reach.holds` (it descends a named record only through
  `check/reaches.hero`, which stops at `.thread_ty`); a list, a map, a `T?` and a mailbox of threads are.
- **A generic function's own body**: a `T` is no handle there (`.generic` holds none), and it cannot end one,
  no `extern` taking a `T`. The call site is typed at its instance and is row 11.
- **An end made inside a function of the program that was lent the place with `@`** and is not marked
  `consumes`, because it ends a PART of its parameter or ends it and binds another. `heroes-p2` does not
  reach it (`s42`; three of the ten goldens; the ffi-pragmatist's `wrapped_limit.hero`). `heroes-p3`
  reaches it for E-scope and E-live by the signature rule's third part (section 3) and prices it (section
  6.6). K cannot: a lend is no end on every path.
- **A built-in that TAKES a value**: `receive`, and whichever of `pop` and `remove` hand the element out.
  The prototype has one rule for every built-in, *the result may hold what the receiver holds*, so a
  taken value is followed as a copy of what stays behind.
- **A read of the SAME place after an end on some path**, no copy made (the spec-warden's `d1c`, run here:
  exit 0 at check under every binary, `100` at exit 0 at run). It is not a copy and a walk that follows
  copies has nothing to follow; section 5 says what would see it.

**The shapes it was attacked with** (CLAUDE.md: a repair is attacked at the shapes next to the one that
provoked it): 44 programs, `.seat/cases/s01` to `s44` in the seat's copy, each `./heroes-p2 check <case>
--brief`, and each again with `heroes-p3`, which differs on `s41` and `s42` alone. What each mode said, by
line:

| case | what it is | E-scope | E-live | K |
|---|---|---|---|---|
| `s01_eq_other` | the critic's `eq.hero`: `kept = a`, end of `a`, `kept == b` | 17 | 17 | 19 |
| `s02_eq_self` | the critic's `eq2.hero`: `kept == kept` after the end | 17 | 17 | 18 |
| `s03_bound_not_read` | a copy bound and never read after the end | 18 | none | none |
| `s04_end_through_copy` | the COPY ended, the first name read after | 17 | 17 | 18 |
| `s05_built_then_end_field` | `p = Pair(l: a, r: b)`, both ended through `p`, `a` and `b` never read again | 19, 20 | none | none |
| `s06_built_read_original` | the same, `a` read after `p.l` ended | 18, 20 | 18 | 19 |
| `s07_sibling_field` | `x = p.r`, `p.l` ended, `x` read and ended | 19 (the end of `x`, `p.r` bound) | none | none |
| `s08_one_branch` | the copy made on one branch only | 20 | 20 | **none** |
| `s09_rebound_before_end` | the copy re-bound before the end | none | none | none |
| `s10_scope_left` | the copy bound in a block already left | none | none | none |
| `s11_close_all_loop` | `for c in cells`, each ended; a CORRECT program | **17** | none | none |
| `s12_close_all_then_read` | the same, then `cells[0]` read | 17 | 17 | **none** |
| `s13_returned` | `b = same(c: a)` (returns it) and `y = fresh(c: x)` (returns a new one) | 24, 28, 30 | 24, **28** | **none** |
| `s14_stored` | `keep(@p, c: a)` stores `a` in `p` | 22, 24 | 22 | **none** |
| `s15`, `s16` | a reference added (`retains`), a copy before or after it, two names released | none | none | none |
| `s17_retains_result` | `b = cell_get(c: a)`, both released | none | none | none |
| `s18_two_in_one_call` | `cell_close_two(a: a, b: kept)` | 17 | 17 | 17 |
| `s19_must`, `s34_fallible` | `c = r.must()`, `c` ended, `r` never read again; CORRECT | **21** | none | none |
| `s20_loop_turn` | the copy made late in a turn, the end early in the next | 20, 25 | 20 | **none** |
| `s21_chosen` | `c = if .. a else b`, both ended, `c` read | 21, 22 | 21, 22 | **none** |
| `s22_marked_helper` | `finish(@a)` marked `consumes`, the caller holding a copy | 20 | 20 | 21 |
| `s23_param_copy_ended` | `mine = c` of a by-value parameter, `mine` ended (wart 20's class) | 16 | 16 | 16 |
| `s24_thread_copies` | `again = t`, two waits | 7, 8 | 7 | 8 |
| `s25_threads_waited_in_a_loop` | `for t in threads`, `t.wait()`; spec section 11's legal program | **10** | none | none |
| `s26_same_call_helper` | `both(seen: kept, gone: @a)`, the helper reading `seen` after its end of `gone` | 21 | 21 | 21 |
| `s29_swap` | `old = slot`, `slot @ new`, `old` ended; CORRECT | none | none | none |
| `s30_element` | `first = cells[0]`, `cells[0]` ended, `first` read | 17 | 17 | 18 |
| `s31_payload` | `match s`, `.full f => cell_close(c: f.c)`, `s` never read again; CORRECT | **23** | none | none |
| `s32_push_loop_len` | close-all loop, then `cells.len()`; CORRECT | **19** | **19** | none |
| `s33_owner_record` | `db = open()`, `app = App(db: db)`, closed through `app.db`; CORRECT | **22** | none | none |
| `s35_escapes_through_at` | `p.l @ a` into an `@` parameter, `a` ended, nothing read after in the body | 17 | 17 | 17 |
| `s36_returned_after_end` | `kept = a`, `a` ended, `return kept` | 17 | 17 | 18 |
| `s37_built_returned_after_end` | `p = Pair(l: a, r: b)`, `a` ended, `return p` | 18 | 18 | **none** |
| `s38_close_all_by_index` | `while i < cells.len()`, `cell_close(c: cells[i])`; CORRECT | none | none | none |
| `s39_built_from_names_ended_through_fields` | `s05` again, the record built from two names; CORRECT | **18, 19** | none | none |
| `s40_built_from_calls` | `p = Pair(l: cell_open(), r: cell_open())`, both ended; CORRECT | none | none | none |
| `s41_unmarked_helper_ends` | `shut(@a)` ends its parameter whole, unmarked | the trunk refuses `shut` first, `consumes_unwritten` | | |
| `s42_helper_ends_and_rebinds` | `kept = p.l`, `shut(@p)` ends `p.l` and binds another, `kept` read | **nothing at the lend or the read** under `heroes-p2` (line 23, a later end, for another reason); 21 as `copy_bound_at_lend` under `heroes-p3` | **none**; 21 as `copy_read_after_lend` under `heroes-p3` | **none** under both |
| `s43_end_on_one_branch` | `kept = a`, `a` ended on one branch, `kept` read | 19 | 19 | **none** |

Bold is a mode going the wrong way: a correct program refused, or a wrong one missed. `s27` and `s28` (an
`@` parameter ended whole through a copy) are refused before the walk runs, by the trunk's own
`never_rebound`, so they measure nothing here; `s44` did not parse (a function written as a value) and
measures nothing either. `s37` is the walk's own limit and not the copy's: K ends `p.l` with `a`, and a
read of the WHOLE `p` holding a dead part is not a read the trunk refuses.

## 3. The calls and the signature rule (brief item 2)

**The rule, as built** (`moved_sources.called` and `dotted`, `moved_copies.lent_beside`): a call of a function
of the program, by name, through a value or after a dot, and of a built-in,

1. gives back a value that may hold a copy of what ANY of its arguments holds, an `@` argument's place
   among them, where the result's type can hold a handle and the argument's can;
2. may have stored what any argument holds into any `@` argument whose type can hold a handle;
3. **(found missing at 10:57, built in `heroes-p3`)** may have ENDED what a place lent with `@` holds, and
   bound another there, where the parameter is not marked `consumes`. The trunk asks a mark only of a
   function that ends its `@` parameter whole on every path (`consumes_unwritten`, `s41`); one that ends a
   part of it (`closed(@db)` ending `db.handle`), or ends it and re-binds it (`s42`), carries none, and
   `never_rebound` in fact asks the second to be written so.

Nothing of a callee's body is read, which is `moved.hero`'s ground (its lines 28 to 35) and panel 271's R1's.
A call of an `extern` gives back nothing the program copied: its word says what it is, and for the same
reason part 3 is not asked of an `extern`'s `@` parameter, whose words are the header's.

**Without part 3 the rule is unsound, and the project's own goldens are the witnesses**: three of the ten
of 00-shared section 2 compile under `heroes-p2` in every mode (section 6.3), and so does the
ffi-pragmatist's `wrapped_limit.hero`, the first limit case with the handle in a record and the end in a
helper, which prints both of that case's lines at exit 0. With part 3 E-scope and E-live refuse all of
them, and 5,473 and 1,550 lines beside, the compiler's own among them (section 6.6).

**What it refuses that a body-reading rule would accept**: every call whose callee takes a handle-holding
argument and returns a handle-holding value it did not take from that argument (`s13`'s `fresh`), and every
`@` call beside a handle-holding argument the callee does not store (`s14` line 24, where `p.r` is ended and
`a` is said to hold it because `keep(@p, c: a)` MAY have put it anywhere in `p`). The count over the tree is
section 6's, by the tags `returned` and `stored`: **177 lines under E-scope and 102 under E-live for parts 1
and 2, none of them read as a wrong program, and for part 3 every line of section 6.6 but five goldens'.**

**Whether each mode is sound without it.** E-scope and E-live are not: `b = same(c: a)`, the end of `a`, a
read of `b` is the first limit case with one identity function in the way, and without rule 1 both accept it
(they would see no edge). K never uses it: an edge through a call is may, K acts on `must` alone, so K is
the same with and without the rule and leaves every copy through a call open (`s13`, `s14`: K silent on
the wrong program). There is no sound must-version of the rule from a signature: only a body says a result
IS the argument on every path. Nor is there a must-version of part 3, so K is blind to every end made in a
helper that was lent a record: the ffi-pragmatist's count of `examples/` (six of eight consuming call
sites close through a helper, that seat's number, not re-counted here) is K's blind share there.

**What would make the rule exact without reading a body** is a signature that says it: under route A a
result is always its caller's own and a parameter is always lent, so parts 1 and 2 have nothing to guess;
under E it takes a word on a function's result (*this is a new life*) and R1's mark widened to a part of
an `@` parameter, two changes to what every function that touches a handle must write.

**A narrower rule the signature could carry, unbuilt**: a result holds a copy of an argument only where the
result's type can hold a handle OF THE SAME GROUP RECORD as the argument reaches. `moved_reach` keeps one
bit a type; it would keep the set of handle declarations instead (`reaches.Reached.decl` is already the
first of them). It removes `fresh`-like refusals only across handle types, so not `s13`.

## 4. Two names for one counted object (brief item 3)

All three modes accept both goldens, and the one-name case does not move
(`./heroes-p2 check tests/golden/run/<case>.hero --brief`, exit 0 and no line, each):
`handle-reference-joins-the-life-it-finds`, `handle-two-references-at-two-consuming-positions`,
`dead-handle-two-releases-through-one-name-with-retains`. Two decisions make it so, and both are the walk's
existing ones carried to copies:

- **A `retains` RESULT is never an edge.** `b = ob_get(o: a)` is an `extern`'s result, and
  `moved_sources.called` answers nothing for an `extern`: what C hands back is what the header's word says,
  a life begun (`acquires`), a reference added (`retains`) or one C keeps (`borrows`), never a copy the
  program made. So route E's draft clause, *"a value a call it was handed to gave back"*, is sound only if
  it reads *a call of the program's own*; as drafted it refuses both goldens (00-shared's Q3 reads it so
  too).
- **A reference added keeps every copy alive with the place.** `flow.ending` already declines to end a place
  a `retains` position or result kept (`flow.hero`, `kept`). The prototype asks the same before any of the
  three refusals, and carries the keeping across an edge both ways (`moved_copies.keep_copies` after a call,
  `link` when the copy is made after the reference): `s15` (`kept = a`, `cell_up(a)`, both released) and
  `s16` (`cell_up(a)`, `kept = a`, both released) are accepted by all three.

What this leaves open is what the walk leaves open today for one name: after a `retains`, how MANY releases
are owed is the run's (`moved.hero`, lines 38 to 40), so three releases through two names are not refused
at check by any mode.

## 5. Must and may (brief item 4)

| mode | the question about the copy | the question about the end | what the other answer would do |
|---|---|---|---|
| E-scope | MAY: a copy is bound on some path to the call | none: the refusal stands at the call itself | with must-alias it would miss `s08`, `s12`, `s13`, `s14`, `s20`, `s21` |
| E-live | MAY, and a MAY read: some path from the call reads the copy before a write covers it | none | the same misses |
| K | MUST: the copy is the ended place on every path, whole place for whole place | MUST: dead on every path to the read, the lattice's existing meet | with may-alias it IS E-live told at the read, and refuses the correlated programs panel 177 refused route M (may) for |

**What K's must-alias leaves open**, each run above: a copy on one branch (`s08`); an element at an index
only the run knows, so every `for` over handles and every `push` (`s12`); a copy through any call (`s13`), an
`@` store (`s14`), a `T?` (`s19`), a payload (`s31`), a branch value (`s21`); a copy from an earlier turn of a
loop (`s20`); a copy in a callee or another thread; a record returned or handed on whole with a dead part
inside (`s37`); an end on one branch (`s43`); and every end made in a helper lent the place with `@`
(`s42`, three of the ten goldens, `wrapped_limit.hero`). K closes the four limit cases and the `==` shape
because all five are `kept = a` in a straight line. Its soundness direction is the walk's own: it refuses
no correct program among the shapes above (no bold cell in K's column on a correct program) and none in
the census once the caller's question is asked at the way out (section 6.6), and it misses nine of the
wrong shapes (`s08`, `s12`, `s13`, `s14`, `s20`, `s21`, `s37`, `s42`, `s43`).

**What neither a must nor a may question about COPIES sees**: the spec-warden's `d1c`, an element ended on
one branch and the same element read after. That is a may question about the END (*dead on some path*),
which the walk refuses to ask on purpose (`moved.hero`'s header; panel 177 refused route M's may form for
the correlated programs it stops). E-scope and E-live do not ask it either: they refuse a call for what
another name holds, never a read for what a path did. Under route A it is the same question as the move
(*reading the old name afterwards, on any path*), if an ending call is read as taking its argument; so A
closes `d1c` exactly where it also refuses `if c` then `close(a)`, later `if !c` then `use(a)`.

## 6. The census (brief item 5)

**How it was taken.** One `timeout 600 <compiler> check <file> --brief` per file of `git ls-files '*.hero'`
(10,615, `wc -l`; by first path component: `tests` 4,627, `rebel` 3,497, `docs` 1,278, `compiler` 1,069,
`examples` 144), each file's output and exit kept, `xargs -P 5` or `6`. The trunk's side is the pristine
`heroes-3` (`sources 7054be7c6f54261f`), run 09:46:20 to 10:05:46 before any edit. Two prototype sides:
`heroes-p2` (`sources 3676040d40e05a4f`, 10:42:35 to 11:04:57), which is sections 6.1 to 6.5, and
`heroes-p3` (`sources 68c357c3443f0f2a`), which adds the signature rule's third part and is section 6.6.
All three modes are in one binary, each under its own code, so one run reads three routes:
`copy_bound_at_end` (E-scope), `copy_read_after_end` (E-live), `copy_used_after_end` (K), and the same
three ending `_wait` where the end is a thread's `wait` (Q0). A file MOVED when its exit went 0 to 1; a
SITE is one source line refused, its path normalised, since one line of Rebel's library is reached by
many roots (`.seat/analyze.py` counts files, `.seat/sites.py` sites).

**One artifact, said**: four files differ between the sides in a line that is no prototype code,
`compiler/check/flow.hero`, `moved.hero`, `moved_state.hero` and `moved_walk.hero`. Each is a module
checked alone (red on both sides, `unknown_module`), the trunk's side read it before the prototype's
edits and the other side after, and the difference is one `unknown_module` line per `use` the prototype
added (`diff` of the two outputs). `compiler/main.hero` reads exit 0 on both sides with the same bytes
(`cmp`): **the prototype refuses nothing in the compiler**, under any mode.

### 6.1 The blind set

**5,853 of the 10,615 files are red on the trunk's side** (`grep -h '^EXIT' .seat/trunk/* | sort | uniq
-c`: 4,762 at 0, 5,853 at 1, no timeout), and a file red on both sides did not move whatever it copies:

| root | red on the trunk's side |
|---|---|
| `rebel/library` | 1,594 of 1,955 |
| `rebel/examples` | 1,152 of 1,462 |
| `tests/golden/check` | 954 |
| `compiler` | 948 of 1,069 |
| `docs` | 777 of 1,278 |
| `tests/golden/surface-fixtures` | 185 |
| `tests/golden/full` | 94 |
| `tests/golden/fetch` | 46 |
| `tests/golden/control` | 31 |
| `tests/golden/permissive` | 22 |
| `tests/golden/run` | 17 |
| `examples` | 14 of 144 |
| `tests/thesis` | 13 |
| `tests/golden/unsupported` | 5 |
| `tests/golden/doc_refused` | 1 |

Their first diagnostic is `unknown_module` in 2,689 and `unknown_entry` in 1,114: a module checked alone,
red for want of its root, as 00-shared section 5 says. So Rebel's library is read here only through the
roots that reach it, and that is where every Rebel site below was found: the lines are the library's,
the files that moved are the roots. Which library modules no green root reaches was not enumerated
(*unrun*). Of the 298 files holding the word `acquires` (`git grep -l -w acquires -- '*.hero'`), 181 are
green on the trunk's side and so judged, and 117 are red: `tests` 53, `docs` 27, `compiler` 25, `rebel`
12 (the last all library modules, reached through roots).

### 6.2 What moved, by mode and root (`heroes-p2`)

Exits on the prototype's side: 4,460 at 0 and 6,155 at 1, so 302 files moved under some code and none
moved the other way.

| mode | files moved 0 to 1 | `rebel/examples` | `rebel/generators` | `rebel/library` | `tests/golden/run` | `docs` | `examples` | `compiler` | red on both, lines added |
|---|---|---|---|---|---|---|---|---|---|
| E-scope | **288** | 151 | 51 | 69 | 17 | 0 | 0 | 0 | 1 |
| E-live | **287** | 151 | 51 | 69 | 16 | 0 | 0 | 0 | 0 |
| K | **24** | 11 | 0 | 0 | 13 | 0 | 0 | 0 | 0 |
| E-scope at a `wait` | 28 | 11 | 0 | 0 | 13 | 4 | 0 | 0 | 4 |
| E-live at a `wait` | 4 | 2 | 0 | 0 | 2 | 0 | 0 | 0 | 1 |
| K at a `wait` | 1 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |

**No file of `examples/` moved under any mode** (130 of its 144 are green on the trunk's side, the four
that write handles among them).

### 6.3 The sites, and which are correct programs

| mode | distinct lines refused | in Rebel | in `tests/golden` | by shape |
|---|---|---|---|---|
| E-scope | **208** | 183 (library 181, `rebel/examples/reach` 2) | 25 | `returned` 135, `stored` 45, `bound` 26, `built` 1, `loop` 1 |
| E-live | **124** | 107 (all library) | 17 | `returned` 77, `stored` 27, `bound` 19, `built` 1 |
| K | **16** | 1 | 15 | no tag (a straight-line copy) 15, `borrowed` 1 |

**Rebel, E-live: 107 lines, and not one of them read as a wrong program.**

- **102 are the signature rule's** (`returned` 75, `stored` 27): a function of the library that was
  handed one handle and gave back, or filled, another. Opened in the source, each a correct program:
  `accepted @= test_accept_from(listener, ...)`, then `close(@accepted)` and `close(@listener)`
  (`net/hero_net.hero:685` to `702`); `pipe(reader: @reader, writer: @writer)`, then both closed
  (`io/hero_stream.hero:537` to `552`); `p @= public_of(k)`, both closed (`crypto/hero_crypto.hero:664` to
  `672`); `s @= hero_odbc.statement_open(c)`, `s` closed, `c` the caller's (`sql/odbc/internal/
  running.hero:50` to `57`). Twelve such lines were opened; the other ninety were read by their message,
  which names two different variables with a call between them. By package: `sql` 30, `net` 19, `poll`
  11, `process` 9, `tls` 9, `ipc` 7, `io` 6, `serial` 5, `crypto` 4, `fs` 1, `term` 1.
- **3 carry `bound` and are the same class**, the last link of a chain the signature rule began
  (`one @= compile(connection, ...).must().compiled`, `sql/sqlite/internal/statements.hero:114`; `child @=
  begun` out of `start(plan)`, `process.hero:592`): the census's tag names the last link, so `bound`
  over-counts the program's own bindings by these.
- **2 are the program's own copy, and both are correct**: `oldest @= cached[0].compiled`, `finalize(@oldest)`,
  then `cached @ cached.slice(from: 1, ...)` (`statements.hero:87` to `89`), and `for kept in cached`,
  `ended @= kept.compiled`, `finalize(@ended)`, then `cached @ []` (lines 97 to 101). The copy is made in
  order to end it: Rebel ends a handle through `@`, a cell, so an element or a payload is first bound to
  one.

**Rebel, E-scope: 183 lines**, the same 107 and 76 more where the copy is never read again: 177 the
signature rule's, and 6 `bound` (the two above; two chains; and `p @= proc_begun` out of a `match`,
`process/internal/launch.hero:283`, and `child @= begun`, `process.hero:592`, a payload bound to a cell
to be ended).

**Rebel, K: one line**, `statements.hero:88`, the first of the two correct programs above, refused
because `heroes-p2` asked *is the copy a parameter the caller keeps* at the end and not at the function's
way out; the next line drops the element. Section 6.6 is the same question asked at the way out.

**So the answer to item 2's count**: of the calls the signature rule made an edge for and a mode then
refused an end over, **177 lines under E-scope and 102 under E-live are correct calls a rule reading the
callee's body would accept** (in each one opened the callee's result comes from an `extern` that begins
a life of its own), and they are what moved the 271 Rebel files (151 + 51 + 69); no line it refused was
found wrong. The narrower rule of
section 3 (a result holds a copy only of the same group record) would drop the edges between a statement
and its connection and keep `accepted` and `listener`, `reader` and `writer`, which are one type.

**`tests/golden/run`** (how each ends today is its `.expected`, read):

| golden | ends today | E-scope | E-live | K |
|---|---|---|---|---|
| the four `limit-*` cases of 00-shared section 2 | exit 0, 0, 0 and 134 | refused | refused | refused |
| `abort-handle-given-back-twice` | `!panic` | refused | refused | refused |
| `dead-address-copy-made-before-the-end-reaches-c` | `!panic` | refused | refused | refused |
| `dead-address-copy-reaching-a-callback-called-by-name` | `!panic` | refused | refused | refused |
| `dead-address-remembered-through-a-million-later-ends` | `!panic` | refused | refused | refused |
| `fixedbugs-a-freed-object-read-through-a-stale-copy-is-not-a-null-handle` | `!panic` | refused | refused | refused |
| `fixedbugs-a-real-deallocator-given-the-same-handle-twice` | `!panic` | refused | refused | refused |
| `handle-a-copy-made-before-the-end-is-the-runtime-s` | `!panic` | refused | refused | refused |
| `fixedbugs-a-double-release-before-any-acquisition-is-stopped-before-c` | `!panic` | refused | refused | refused |
| `place-a-handle-never-taken-given-back-names-the-call` | `!panic` | refused | refused | refused |
| `threads-a-handle-a-worker-received-is-not-the-senders` | `!panic` | refused | refused | compiles |
| `dead-address-copy-in-a-growing-array` | `!panic` | **compiles** | **compiles** | **compiles** |
| `dead-address-copy-in-a-record-field` | `!panic` | **compiles** | **compiles** | **compiles** |
| `dead-address-copy-inside-a-fallible-value` | `!panic` | **compiles** | **compiles** | **compiles** |
| `threads-a-c-handle-sent-is-held-by-the-thread-that-receives-it` | exit 0, prints 5050 | **refused** | **refused** | compiles |
| `fixedbugs-2692-records-and-a-variant-of-other-modules-holding-handles-are-handed-over` | exit 0 | **refused** | **refused** | compiles |
| `the-platform-layer-hands-a-connection-to-a-thread-as-a-number` | exit 0 | **refused** | compiles | compiles |

**Of the ten goldens of 00-shared section 2, seven stopped compiling under all three modes and three
under none** (rows 12 to 14). The three share one shape: the end is `closed(@db)`, a function of the
program whose `@` parameter is a record and whose body ends `db.handle`. The trunk asks no mark of it
(`consumes_unwritten` speaks of the parameter whole, `.seat/cases/s41`), so the caller's walk sees a lend
and no end, and the copy the caller kept (`handles = [db.handle]`, `kept = db`, `result`) is followed by
nothing. That is the hole section 3's third part closes, and section 6.6 prices.

**The correct goldens refused** are three shapes: a worker that receives a job holding a handle and
frees it, where the prototype takes `inbox.receive()`'s result for a copy of what the mailbox holds (a
receive TAKES the value: a landing owes a table of the built-ins that take and the ones that copy, and
the prototype has one rule for both); the same in a `.case` of two modules; and `for client in clients`,
each closed (`s11`'s shape, E-scope's own).

The four limit cases, the critic's two `==` shapes (`.seat/cases/s01`, `s02`), and the three
counted-object goldens of item 3 read in the census as they read by hand (sections 0, 2 and 4): refused
by all three modes, refused by all three, and exit 0 with no line. The fourteen files with a `retains`
result (`git grep -l -E '\) -> [A-Za-z_?]+ retains' -- '*.hero'`) carry no prototype line on either side.

### 6.4 Q0's price: the `_wait` codes

Reaching `(thread T)` refuses, under E-scope, **48 lines in 28 files moved and 4 more red on both**: in
Rebel twelve `for t in pool` loops with `t.wait()` in the body (`rebel/examples/chat/server/
serving.hero:541`, `gateway/listen/accept.hero:178` and `186`, `notes/http/server.hero:132`,
`registry/server/loop.hero:84` and five more in `rebel/examples`, `rebel/library/.../web/proxy/internal/
relay.hero:939` and `948`), three threads chosen by an `if`, five bound into a record in
`mail/imap.hero`'s tests; four reference programs of panel 256's blind set under `docs/`; and thirteen
`tests/golden/run` cases, nine of them pinned with no panic (`grep -c '^!panic'` of each `.expected`),
among them `threads-a-copy-of-a-thread-is-that-one-thread`, the golden of the very sentence of spec
section 11 that makes the copy legal. E-live refuses 6 lines (3 in Rebel, each a `for` over a list that is a
parameter, the function's caller keeping the list) and K one, the golden pinned at the abort.

### 6.5 What the census cannot say

It counts programs that exist. Every Rebel site sits in a library written by one hand in one style
(a handle ended through `@`), so the shapes of sections 2's table that Rebel does not write, an owner
record closed through its field (`s33`), a fallible bound and then unwrapped (`s19`), are priced at zero
here and are not free: `s05`, `s11`, `s19`, `s31`, `s33` are the witnesses. And it is blind to the 5,853.

### 6.6 The second census: the signature rule's third part, and the way out (`heroes-p3`)

`heroes-p3` changes two things and nothing else (on the 44 shape cases it differs from `heroes-p2` in
`s41` and `s42` alone): a place lent with `@` to a function of the program that is not marked `consumes`
is taken for an end of what it holds, told under `copy_bound_at_lend` (E-scope's side) and
`copy_read_after_lend` (E-live's), so its price reads apart; and a copy that is a parameter the caller
keeps is asked at each way out of the function instead of at the end. Exits 4,437 at 0 and 6,178 at 1:
325 files moved under some code.

**The three modes' own codes, read again:**

| mode | files moved | distinct lines | against `heroes-p2` |
|---|---|---|---|
| E-scope, `copy_bound_at_end` | 288 | 208 | the same |
| E-live, `copy_read_after_end` | 287 | 123 (library 106, `tests/golden/run` 17) | one line fewer: `statements.hero:99`, covered by `cached @ []` before the way out. Line 88 stays: `cached.slice(...)` on the next line READS the list to drop the element, `s32`'s shape |
| K, `copy_used_after_end` | **13** | **15, all in `tests/golden/run`** | the one Rebel line is gone |

**So K, with the question asked at the way out, refuses no correct program in 10,615 files**: its
thirteen files are the four limit cases and nine goldens pinned at a `!panic`, and nothing else
(`SEAT_P=.seat/proto3 python3 -I .seat/analyze.py K`).

**The third part:**

| | files moved 0 to 1 | red on both, lines added | distinct lines | `rebel/library` | `rebel/examples` | `docs` | `examples` | `compiler` | `tests/golden` |
|---|---|---|---|---|---|---|---|---|---|
| E-scope's side, `copy_bound_at_lend` | **294** | 29 | **5,473** | 4,238 | 1,092 | 87 | 27 | 22 | 7 |
| E-live's side, `copy_read_after_lend` | **291** | 26 | **1,550** | 865 | 604 | 51 | 12 | 11 | 7 |

Files moved by root, E-scope's side: `rebel/examples` 148, `rebel/library` 69, `rebel/generators` 51,
`compiler` 12, `tests/golden/run` 6, `examples` 5, `docs` 3; E-live's side the same but `rebel/examples`
147, `examples` 4, `docs` 2. Lines by shape, E-scope's side: `bound` 2,737, `returned` 1,700, `stored` 594,
`built` 308, `chosen` 114, `payload` 19, `sent` 1.

- **It refuses the compiler.** `compiler/main.hero` reads exit 1 under `heroes-p3`
  (`tail -1 '.seat/proto3/compiler%main.hero'`), and twelve of the compiler's roots moved: 22 lines under
  E-scope's side and 11 under E-live's, in `compiler/fetch/` (`add_package`, `add_wanted`, `fetch_all`,
  `git_source`, `index_source`, `staging`) and `compiler/module/unplaced.hero`. The value is real:
  `staging.Ledger` holds `lock: run_lock.Taken`, the run's lock. The shape, `add_package.hero:129` to
  `136`: `ledger: staging.Ledger @= begun.must()`, then `placing.placed_tree(@ledger, ...)`, `begun` still
  bound.
- **It refuses `examples/`**, which no mode's own code touched: `ledger/main.hero` (13 lines),
  `ledger/db/sqlite.hero`, `server/main.hero`, `server/http.hero`, `server/net.hero`. The shape,
  `server/main.hero:242` to `245`: `.ok taken =>`, `conn: net.Conn @= taken`, `net.close(@conn)`.
- **It refuses what it was built for**: the three goldens of the ten that `heroes-p2` let through
  (`dead-address-copy-in-a-growing-array`, `-in-a-record-field`, `-inside-a-fallible-value`), the two
  `fixedbugs-2258-*-on-a-handle-given-back-names-its-place` (each pinned at a `!panic`), and the
  ffi-pragmatist's `wrapped_limit.hero`. So with it **all ten goldens stop compiling under E-scope and
  E-live; under K seven do, with or without it**, K having no third part to add (a lend is no must-end).
- Of its 5,473 lines, the wrong programs found are those five goldens' lines and the ffi seat's program.
  Every other line opened is a correct program: the compiler's (it builds itself daily), `examples/`
  (pinned running by the net), and in Rebel the same two idioms as section 6.3, a payload or an element
  bound to a cell so it can be lent, and a value a call gave back beside the value it was handed.

**What this prices** is the sentence of 00-shared section 4, *"decided inside the function and from the
signatures of what it calls"*. Today's signatures do not say which `@` parameter a function ends a part
of, so a rule that trusts them is unsound (three goldens, `s42`, `wrapped_limit.hero`), and a rule that
does not trust them refuses 1,550 lines under its most lenient mode, the compiler among them. The third
way is a mark the signature carries, R1 widened from the parameter whole to any part of it; then the
third part fires only at a marked call. That is a change to what the checker asks of every function with
an `@` parameter that reaches a handle, and it was not built or priced here (*unrun*).

## 7. Size (brief item 6)

**The unit** is `layout`'s: non-blank lines outside `test` blocks, comments counted
(`tests/harness/suite_layout.hero`'s `code_lines`, read through its mirror `.claude/hooks/ceiling.py`;
`python3 -I .seat/lines.py <files>`, the trunk's side from `git show HEAD:<file>`). The prototype is
`heroes-p3`'s tree, all three modes and the signature rule's three parts:

| module of `compiler/check/` | trunk | prototype | delta | ceiling |
|---|---|---|---|---|
| `flow.hero` | 259 | 274 | +15 | 300 |
| `flow_groups.hero` | 195 | 199 | +4 | 300 |
| `flow_log.hero` | 55 | 55 | 0 | 300 |
| `flow_copies.hero` (new) | 0 | 96 | +96 | 300 |
| `moved.hero` | 122 | 132 | +10 | 300 |
| `moved_state.hero` | 71 | 103 | +32 | 300 |
| `moved_walk.hero` | 298 | **372** | +74 | 300 |
| `moved_calls.hero` | 143 | 143 | 0 | 300 |
| `moved_errors.hero` | 67 | 84 | +17 | 300 |
| `moved_mark.hero` | 220 | 221 | +1 | 300 |
| `moved_reach.hero` (new) | 0 | 47 | +47 | 300 |
| `moved_sources.hero` (new) | 0 | 185 | +185 | 300 |
| `moved_copies.hero` (new) | 0 | **581** | +581 | 300 |
| `moved_copy_errors.hero` (new) | 0 | 131 | +131 | 300 |
| **the walk and its lattice** | **1,430** | **2,623** | **+1,193** | |

**Two modules stand over their ceiling**: `moved_copies.hero`, 581 of 300, which a landing cuts in two
along the seam it already has (the edges and their upkeep; what an end asks), and `moved_walk.hero`, 372
of 300, which stood at 298 on the trunk, so ANY route that adds one call to the walk owes its split
(`.claude/rules/module-shape.md`). No file outside `compiler/check/` was touched (`git status --short`:
seven modified, five new, all there): no `ir/`, no `emit/`, no `runtime/`, no lexer, no parser. None of
the three modes is core by §1.7.

**Per mode.** The three share the knowledge and differ in the refusal, so the modes are not three sums.
By reading which functions one mode alone would keep (`python3 -I .seat/items.py`, lines per function);
none was built alone, so each figure is an estimate and says so:

| part | lines | needed by |
|---|---|---|
| the edges, their closure, upkeep at writes, at a scope's end and where paths meet; what a value holds a copy of; the reach table; the walk's hooks | about 730 | all three |
| what a call gives back or stores, a loop's variable, a payload, a branch's value (every edge that is only MAY) | about 135 | E-scope, E-live |
| the signature rule's third part (`replaced`, `lent_away`, its two messages) | about 70 | E-scope, E-live |
| E-scope's refusal and message | about 40 | E-scope |
| the owed reads, their meet, the read hook, the way out, three messages | about 150 | E-live |
| the `must` flag and its loosening, the shared end, `copy_of`, the way out, two messages | about 140 | K |

So, alone: **E-scope about 975, E-live about 1,085, K about 870** (K about 750 if its edges dropped every
field only a may edge reads; unbuilt). The compiler is 185,079 lines in this unit over 1,069 files, and
`compiler/check/` 21,861 (the same script over `git ls-files compiler`), so the whole prototype is +0.64%
of the compiler, +5.5% of the checker, and **+83% of the one analysis it extends** (1,430 to 2,623).

**What a landing adds to the prototype**, each owed and none built: the two splits (no lines, two files);
a table of the built-ins that TAKE a value against those that copy one (`receive`, section 6.3), about
40; the walk of a loop repeated until the edges stop growing (section 2), about 10; the codes entered in
`compiler/diag.hero` and explained; and the cases, one per row of section 2's two tables and per mode,
which are `tests/golden/check/` files and not code lines. **Prediction of a full landing's size: 1,050 to
1,200 code lines for E-live with the three-part rule, 850 to 950 for K alone.**

**Latency**: *unrun*. `heroes run tests/harness/latency.hero -- compare` needs a still machine and this one
read load averages between 6 and 52 through the sitting (`uptime`, each time a build or a census began).
What can be said without a clock: no edge is made for a value whose type cannot hold a handle (the reach
table, built once a check), each of the walk's new questions returns at once while a function holds no
edge, and where edges exist `link` keeps them closed at insertion, which is quadratic in the edges of one
function. The measurement is owed at the landing.

## 8. Judged without building: Q1, A, Q0, C, W, Q6

### 8.1 Q1: does the amendment of 2026-11-22 reach this seat's veto?

**Yes for the veto on cost, and the amendment is not what does it.** Three texts, each read in this
sitting (`grep -n` in `CLAUDE.md` and `docs/records/contract/case-law.md`):

- CLAUDE.md § Precedence, rank 3: robustness *"beats elegance, token cost, ergonomics, compiler size
  **and speed** (CL-012)"*. CL-012 is dated 2026-08-14, before panel 145. So this seat's ground, the size
  of the compiler, was already below robustness when panel 145 took the veto.
- What kept the veto standing then is CL-012's own clause: *"the rule does not suspend Principle 0: a form
  still enters only if the compiler needs it or it serves the thesis. What it decides is the case where two
  admissible forms disagree"*. The affine handle was not an admissible form, so rank 3 had nothing to
  decide.
- The amendment removes exactly that clause: *"the most robust solution now always wins, a new form
  included ... Principle 0, the spec's budget (design.md §1.6) and the spec-warden's vetoes yield to it,
  and the ceiling is raised to fit."* It does not name this seat, and it does not need to: once Principle
  0 yields, rank 3 over *compiler size* is CL-012's and stands as written.

So: a veto of this seat that says *core by §1.7, therefore refused* is a price and no longer a refusal,
where the route closes a measured class of memory corruption (design.md §1.12; the first two cases of
00-shared section 2 end, or read, an object the program still holds, at exit 0). CLAUDE.md § 4 says what
a veto still is: *"Seats veto on soundness, and a veto is a refusal rather than a price."* What this seat
keeps is therefore (a) the cost, measured and reported, and (b) a veto where a route adds a core
construct and robustness does NOT carry it, because the route leaves the class open or stops correct
programs. That is route C below and none of the others.

### 8.2 Route A: is a kind never copied a core construct by §1.7?

**No, by the section's own test, and the tree holds the evidence.** design.md §1.7 (line 427; the test is
at lines 433 to 436): *"Anything in the core must be implemented in the type checker and the lowering and
the backend. Anything that is sugar is erased by one function on the way into the IR and never touched
again."* The lock, a kind never copied, landed at `f57af53da` (`git show --stat f57af53da`): 24 files,
of them `check/lock_copies.hero`, four of `cli/`, `resolve/writes.hero`, `emit/lock_screen.hero` and the
cases; **no file of `ir/`** (`git show --stat --format= f57af53da | grep -c 'selfhost/ir/'` printed 0),
and the one `emit/` file is the C that ASKS clang which records hold a lock
(`compiler/emit/lock_screen.hero`, its header lines 1 to 11), no line of a program's emission. A handle
needs no such question: `check/reaches.hero` (382 lines, 298 in `layout`'s unit) already says which types
reach one.

What A adds to that module is a MOVE, and a move is not a construct the lowering sees either: `b = a`
lowers to the `load` and `store` it lowers to today (`compiler/ir.hero`, `OpKind`), and the place it
leaves is refused by the walk that exists. So A is a checker rule, erased before the IR. *"An affine
handle is core by §1.7"* (design.md Part 6, the borrow-checker row, line 3822; panel 145; panel 177's
shared brief) was true of its second half only, *"and touches every copy site in the checker"*: breadth,
which is a cost, never the three-pass test. This seat's veto at panel 145 stood on that sentence, and by
the section it cites the sentence is wrong. It is design.md's, not the brief's; the correction is owed to
Part 6 whichever route lands.

**And the language already moves a handle in one place.** Spec section 11 (line 393, read): *"a handle,
or a value holding one, crosses only through a mailbox, written `m.send(@v)`, which empties it, its life
going with it"*, and *"In a generic function every rule of this paragraph on what a value holds is judged
at each call, on the types that call gives its type parameters"*. So a move told by `@`, and a rule on
*holds a handle* judged per instance of a generic, are both in the checker today
(`compiler/check/crossing.hero`, 219 lines, 180 in the unit).

**What A adds, item by item, unbuilt here** (the builder's census and size are the measurement; these are
this seat's reading of where the lines land, and each number is an estimate):

| what A needs | where | estimate |
|---|---|---|
| the copy sites, as moves: bind, declare, store, construct, return | `check/lock_copies.hero` (293 of its 300) is the enumeration; the prototype's `moved_sources.hero` (185) is the same match | 150 to 250 |
| MAY-moved: *"reading the old name afterwards, on any path"* | `check/flow.hero` (259) is a must lattice, met by intersection; this is one more set, met by union, as the prototype's `owed` is | 60 to 100 |
| a lend is not stored, returned or ended | ended: `check/consuming.hero` (196) does it today; stored and returned: a new rule on every by-value parameter that reaches a handle | 100 to 150 |
| generics, judged at each instance | `check/crossing.hero` (180) is the precedent; a generic whose body copies a `T` is refused at a call that gives `T` a handle | 80 to 120 |
| the built-ins that copy an element (`slice`, `sort`, `map`, `filter`, `keys`, an index read bound to a name) | `compiler/inventory.hero` (286 of 300), `compiler/library_source.hero` (310 of its decided 310) | 60 to 100 |
| `for h in hs`: a lend each turn, or the list moved whole where the body ends `h` on every path | `check/moved_walk.hero` (298 of 300 on the trunk) | 60 to 100 |
| `T?` and a payload: `.must()`, `e?`, `.ok h =>` move out of the whole | the same walk | 40 to 80 |
| maps: `m[k]` is a copy of the value | refused for a `V` that reaches a handle, or a lend | 40 to 60 |
| the diagnostics | a module beside `check/moved_errors.hero` (67) | 100 to 150 |

Sum of the column: **about 700 to 1,100 code lines, all in `compiler/check/` and two tables**, against the
1,094 this seat measured for the walk that follows copies (section 7). Seven modules it touches stand
within 14 lines of their ceiling (`python3 -I .seat/lines.py`, the unit `layout` counts: `lock_copies` 293
of 300, `moved_walk` 298 of 300, `reaches` 298 of 300, `lending` 295 of 300, `inventory` 286 of 300,
`library_source` 310 of 310, `check/walk` 1,821 of 1,821), so A lands as new modules and at least one
split, exactly as the prototype here did.

**It touches none of**: `compiler/ir/own.hero` (601 lines, 281 in the unit), `compiler/ir/flatten.hero`
(1,507; 1,321 of its decided 1,321), `compiler/ir/own_sweep.hero` (105; 86), the seven
`compiler/emit/handle_*.hero` (993 in the unit together), `compiler/emit/descriptors.hero` (227; 193),
`runtime/parts/alloc.c` (1,866 lines). Panel P's poison and the set T stay as they are and guard what C
aliases.

**What A removes from the compiler that E needs**: the whole of sections 2 to 5 of this report. No edge,
no closure, no may-alias, no signature rule and its three parts, no owed read. Under A a copy does not
exist, so nothing follows it; a function's result is its caller's and a parameter is lent, so the
signature already says everything the walk asks of a call, with no word added. By §1.7's working
criterion, *"does it ... remove a special case from the compiler?"*, A is the simplification and E is the
special case.

**The strongest thing against A from this seat** is not its size: it is that a lend that may not be
returned refuses every function that hands back a handle it was given or found (an accessor, a lookup in
a registry, `chosen(a, b)`), with no local rewrite but an index or a key in its place, and that count is
the builder's census, not mine.

### 8.3 Q0: `(thread T)` and `(mailbox T)`

**The route should not reach them, and the reason is in the runtime.** A thread's value is no address: it
is `(generation << HERO_THREAD_SLOT_BITS) | slot`, and `hero_thread_slot_of`
(`runtime/parts/mail.c:823` to `833`) answers -1 for a value whose generation is not the slot's. So a
stale copy of a thread can never be taken for a later thread, whatever number of lives ended since: the
window of 00-shared section 2 does not exist for it, and every wait through a stale copy is the abort
`mail.c:873` to `882` writes, always. A mailbox has no ending call at all (`m.close()` *"closes it for
every copy, and closing it again does nothing"*, its queue dropped *"with its last copy"*, spec line 393):
it is already a counted box. Neither can corrupt memory through a copy, so §1.12 asks nothing here, and
section 11's sentence on copies of a thread stands.

What reaching them would cost is in the census (section 6, the `_wait` codes), and the canonical legal
program, a list of threads waited in a `for` (`.seat/cases/s25`, section 11's own words *"a `for` loop's
variable"*), is refused by E-scope. So the text needs the scope clause: *a handle a group declares*. In
the prototype that is `moved_reach.holds` without its `thread_ty` arm, about six lines fewer.

### 8.4 Route C: the copies counted at run time

**Where the count would live**: one more field of `hero_handle_entry` in the live set
(`runtime/parts/alloc.c:213`, `hero_handle_set`), under `hero_handle_lock` (line 164).

**What every copy and every scope's end would emit**: the ownership pass already places `incref`,
`decref` and `decref_slot` for the values the language counts (`compiler/ir.hero`, `OpKind`;
`compiler/ir/own.hero`, 601 lines). Under C a value that reaches a handle becomes one of them: every bind,
store, construction and return of it emits, per handle it reaches (found through its descriptor,
`compiler/emit/descriptors.hero` 227 lines and `descriptor_set.hero` 318), a call that takes the live
set's lock and probes it; every overwrite and every scope's end the same, downward. That is the checker
(which types reach a handle, existing), the lowering (`ir/own.hero`, and `ir/flatten.hero`, which stands
AT its decided ceiling, 1,321 of 1,321), the backend (`emit/handle_traffic.hero`, 278 of 300) and the
runtime: **core by §1.7's test in full**, the one route here that is. Estimate, unbuilt: 500 to 700 lines
across the three passes and `alloc.c`.

**Can a copy inside a group record's field be counted? No.** A handle written into a C struct's field is
then C's bytes: C copies the struct by assignment, passes it by value, frees it, and tells nobody. The
count can only be wrong there, in both directions: a copy C made is not counted (the end goes through
with a copy outstanding: unsound), and a struct C dropped is never counted down (the end aborts with no
copy left: a correct program stopped). It is the question that vetoed S at panel 177, unchanged.

**And where it can count, it is E-scope at run time**: *"an end with a copy outstanding aborts"* is the
refusal section 2's table shows E-scope making on `s05`, `s11`, `s19`, `s31` and `s33`, all correct
programs, as an abort instead of a message. A correct program refused at check is a price; a correct
program aborted at run is a crash, `blocking` by `.claude/rules/verification.md` § Bounded discovery.

### 8.5 Route W: the window removed

**Where**: `runtime/parts/alloc.c`, lines 1126 to 1230. The ring `hero_dead_ring` exists only to say
which mark is the one 2^20 ends old (`hero_dead_grow_ring`, line 1167; the eviction in
`hero_dead_mark_locked`, lines 1198 to 1215); without the window the index holds the addresses themselves
and the ring goes. By reading, unbuilt: about 25 lines of C removed and 10 changed, no line of
`compiler/`. Not core, not a form, no token of the spec but the clause it deletes.

**What the set's memory becomes.** Today, by the comment above line 1126: *"at most 16 MiB held (the
ring, 2^20 addresses of 8 bytes, and the index, 2^21 slots of 4)"*, 20 MiB at the last doubling. Under W
the index holds 8-byte addresses at a load of at most one half, so **16 bytes for every ended life whose
address C has not handed out again, with no upper bound**: the same 16 MiB at 2^20 such lives, 1.6 GB at
10^8. For a library whose allocator reuses addresses the set is bounded by that library's own peak of
live objects, since an address leaves the set when it is handed out again. For one that never reuses
(the third limit case's own header is one: *"A pool that never hands an address out twice"*,
`tests/golden/run/limit-a-copy-read-after-a-million-later-ends-is-not-caught.h`, lines 1 to 4) it grows
for the life of the process. That is W's whole price, and it is unmeasured on a real program: *unrun*.

**What it closes**: the third case of 00-shared section 2, for the program's copies and for the aliases C
makes, which no route at check reaches. Not the first two: there C has handed the address out again, and
the stale handle and the live one are the same bits (panel 177's ground against G).

### 8.6 Q6: the diagnostic

- **Where it points.** E-scope and E-live refuse THE ENDING CALL: its span is the primary one. K refuses
  the copy's later use, as `handle_used_after_end` does today.
- **What it carries** (design.md §4.17: fixed without opening another file). As the prototype prints it,
  every part from the one function: the callee, the place ended as written, the copy as written (`p.l`,
  `cells[?]`), the line the copy was made at and HOW in words (*one bound from the other*, *one built
  holding the other*, *one handed to the call the other came back from*), and under E-live the line of the
  read. Example, `tests/golden/run/limit-a-copy-read-after-c-reused-its-address-is-not-caught.hero`
  under E-live (`./heroes-p2 check <it> --brief`): *"`node_free` ends the life of `a` here, and `keep`, a
  copy of it (one bound from the other at line 26), is read after it at line 29"*; under K, at line 29:
  *"`keep` holds a copy of `a`, which was given to `node_free` at line 27, which ended its life, and this
  reads the copy"*.
- **Where the promise of §4.17 cannot be kept**: an edge the signature rule made (`returned`, `stored`,
  and the third part). The message can only say *may*, the fact that would settle it is in the callee's
  body, in another file, and where the callee is right the caller has no rewrite that keeps both names.
  That is a diagnostic no reader can act on locally, and it is the E routes' and not A's.
- **Class and code.** E is a new diagnostic class (a refusal of a call that is itself legal, for what
  another name holds), so a sitting's; one code, not the prototype's three per mode. K is no new class:
  `handle_used_after_end` with one clause more, which `moved_errors.used_after_end` already carries in
  the prototype (`copy_of`).
- **A `certain` fix: none exists** under any of the three. The repair is a choice among ending the life
  through the last name that holds it, dropping the copy, and re-binding the copy, and each is a different
  program. Under E-scope a fourth case has no fix in the language at all: the copy is never read again,
  and Heroes has no statement that unbinds a name, so the author must restructure (`c = open().must()`
  for `r = open()` then `c = r.must()`). A `guess` at most, and for the signature rule's edges not even
  that.

## 9. Verdict

In the panel's shape, one block a route. **In one line: this seat withdraws its veto of A (the ground it
stood on at panel 145 is wrong by the section it cited), vetoes C, approves W as the run-time half,
objects to E-scope and E-live in either form of their signature rule, objects to K as the answer and names
it the floor if A is refused on its census, and objects to D as a route.** Every route's
`needed_for_self_hosting` is **no**: `./heroes-3 check compiler/main.hero --brief` exits 0 today and the
compiler holds a handle of its own, the run's lock (`compiler/fetch/run_lock.hero:27`, `record Lock tag
hero_lock`), inside `compiler/fetch/staging.hero`'s `Ledger`.

**On the ceiling itself** (the seat's third question): none of A, E-scope, E-live and K adds a construct
the lowering or the backend sees; the largest of them is +0.64% of a compiler of 185,079 code lines. The
ceiling they differ on is not lines. It is whether one person can say the analysis is sound: A's soundness
is a property of a rule (a copy does not exist), E's of an enumeration (every construct that copies, every
built-in that takes, every function's unwritten effect on an `@` parameter), and this seat's own
enumeration was wrong three times in one day (parts 3, `send`, `receive`).

### Route A, the handle is moved and never copied

- `verdict`: **approve**; the veto of panel 145 is withdrawn.
- `section`: design.md §1.7, its three-pass test (lines 433 to 436) and its working criterion (line 439);
  §1.12 with CLAUDE.md § Precedence rank 3 (CL-012) for why cost is a price here and not a refusal.
- `implementation_cost`: unbuilt by this seat; the builder's number is the measurement. Estimated 700 to
  1,100 code lines, all under `compiler/check/` plus two tables: new modules beside
  `check/lock_copies.hero` (293 of 300), a split of `check/moved_walk.hero` (298 of 300), a may-moved set
  in `check/flow.hero` (259), rows in `compiler/inventory.hero` (286 of 300) and
  `compiler/library_source.hero` (310 of 310). Zero in `compiler/ir/own.hero` (281),
  `compiler/ir/flatten.hero` (1,321 of 1,321), `compiler/emit/`, `runtime/parts/alloc.c` (1,866 lines).
- `needed_for_self_hosting`: no.
- `argument`: A kind never copied landed as a checker module with no `ir/` file (`f57af53da`), and a move
  lowers as today's load and store. So A is not core by §1.7's test, and the veto stood on a sentence the
  section does not support. A is the one route at check that follows nothing: no edge, no closure, no
  signature rule, because a result is its caller's and a parameter is lent. The walk built here to avoid A
  costs 1,193 lines and is either unsound from today's signatures or refuses the compiler. A's price is
  programs, not passes: every function that returns a handle it was lent. That count is the builder's.
- `prediction`: at M-promised-surface, A's landing shows no path under `compiler/ir/`, `compiler/emit/` or
  `runtime/` in `git diff --stat` apart from blessed emissions of cases it adds, between 700 and 1,100
  added code lines in `layout`'s unit, and its census compiles `rebel/library/0.1.0/files/net/
  hero_net.hero:685` to `702` and `io/hero_stream.hero:537` to `552` (accept and pipe), which E refuses.
- `condition`: object if the builder's prototype needed a line in `compiler/ir/`, `compiler/emit/` or
  `runtime/` (then it is core and the cost returns as a price to weigh), or if its census refuses
  `compiler/main.hero` at more than the 11 lines E-live's three-part rule did, or more distinct correct
  lines of `rebel/` and `examples/` than E-live's 1,550.

### Route E-scope, the end refused while a copy is bound

- `verdict`: **object**.
- `section`: design.md §1.7's working criterion (it adds a special case to the checker and removes none);
  §1.1 for what one person can hold sound.
- `implementation_cost`: measured, about 975 of the prototype's 1,193 code lines (per-function estimate,
  section 7), all in `compiler/check/`: `moved_copies.hero` 581 (ceiling 300), `moved_sources.hero` 185,
  `moved_copy_errors.hero` 131, `flow_copies.hero` 96, `moved_reach.hero` 47, `moved_walk.hero` 298 to 372
  (ceiling 300).
- `needed_for_self_hosting`: no; made sound, it refuses the compiler at 22 lines.
- `argument`: It refuses a call for a name that is merely bound, so it refuses what the language's own
  rules make people write: a payload or an element bound to a cell so it can be lent and ended, `for c in
  cells` closing each, an owner record closed through its field, a fallible unwrapped. 208 lines with a
  two-part signature rule, none read as a wrong program in Rebel; 5,473 more with the third part, without
  which three pinned goldens compile. Heroes has no statement that unbinds a name, so several of these
  have no local fix at all.
- `prediction`: a sound E-scope at M-promised-surface reads `./heroes check compiler/main.hero` exit 1
  until at least 22 lines of `compiler/fetch/` and `compiler/module/unplaced.hero` are rewritten, and its
  census moves at least 260 of the 271 Rebel files that moved here.
- `condition`: a census of E-scope under two marks the signature would carry (a result that is a new
  life; an `@` parameter a part of which is ended), priced in the spec by the spec-warden, that refuses no
  correct line of `compiler/` or `examples/` and fewer than 20 of `rebel/`.

### Route E-live, the end refused while a copy is read later

- `verdict`: **object**.
- `section`: design.md §1.7's working criterion; §4.17 for the diagnostic it cannot keep.
- `implementation_cost`: measured, about 1,085 of the 1,193 lines (estimate), same modules; a landing
  1,050 to 1,200 with the built-ins' table and the loop's fixpoint.
- `needed_for_self_hosting`: no; made sound, it refuses the compiler at 11 lines.
- `argument`: The best of the E routes and still the wrong shape of analysis. From today's signatures it
  is unsound without the third part (three pinned goldens and `wrapped_limit.hero` compile), and with it
  refuses 1,550 lines, the compiler's among them. Parts 1 and 2 alone refuse 102 library lines, each one
  read a correct call: `accepted` from `listener`, `pipe(@reader, @writer)`. No rewrite in the caller
  fixes those; the fact is in the callee's body, where §4.17's promise does not reach. It is a may-alias
  analysis that fails open wherever its enumeration misses a construct: +83% on the one walk it extends.
- `prediction`: landed with two parts, the goldens `dead-address-copy-in-a-growing-array`,
  `-in-a-record-field` and `-inside-a-fallible-value` still compile and their `.expected` still read
  `!panic`; landed with three, the census reads at least 1,400 distinct lines refused under `rebel/` and
  `compiler/main.hero` at exit 1 before a rewrite. Checkable at M-promised-surface by the census of
  `.claude/rules/verification.md` § The batch's step 3.
- `condition`: the same two marks as E-scope's, with a census under them at zero correct lines in
  `compiler/` and `examples/`; or a ruling that a callee's body may be read, which `moved.hero`'s header
  (lines 28 to 35) refuses today.

### Route K, the copy shares the life

- `verdict`: **object** as the answer to feature 3332; it is the floor this seat would approve if A is
  refused on its census.
- `section`: design.md §1.7's working criterion; §1.12 for what it leaves.
- `implementation_cost`: measured, about 870 of the 1,193 lines as built alone, about 750 with the may
  fields stripped (both estimates), all in `compiler/check/`; no new diagnostic class
  (`moved_errors.hero`, 67 to 84).
- `needed_for_self_hosting`: no; it refuses nothing in the compiler.
- `argument`: K errs only in the safe direction: 13 files of 10,615, every one a golden pinned at a panic
  or a limit case, no correct program. That is also its measure: outside the tests written to pin the
  hole it refuses nothing, because nobody writes `kept = a`, the end and the read in one straight line.
  It leaves nine of section 2's wrong shapes, three of the ten goldens, every end made in a helper (six
  of eight in `examples/`, the ffi seat's count) and every element at an index the run knows. Spec section
  13's limit sentence stands almost whole after it, at +61% of the walk.
- `prediction`: K landed alone moves exactly the 13 files of section 6.6 in the census at
  M-promised-surface and no file under `rebel/`, `examples/` or `compiler/`; and
  `.seat/cases/s12`, `s42` and the ffi-pragmatist's `wrapped_limit.hero` still compile and still run past
  the stale read.
- `condition`: approve, in its must-only form and together with W, on the day A's census is judged too
  dear; K fails closed where its enumeration is incomplete, which E does not.

### Route C, the copies counted at run time

- `verdict`: **veto**.
- `section`: design.md §1.7 (core by its test in full) and §1.12 (it does not buy what would outrank the
  veto).
- `implementation_cost`: unbuilt; estimated 500 to 700 lines across the three passes and the runtime:
  `compiler/ir/own.hero` (601 lines; 281 in the unit), `compiler/ir/flatten.hero` (1,321 of its decided
  1,321), `compiler/emit/handle_traffic.hero` (278 of 300), `compiler/emit/descriptors.hero` (193),
  `runtime/parts/alloc.c` (1,866 lines; the count a field of `hero_handle_entry`, line 213).
- `needed_for_self_hosting`: no.
- `argument`: The one route here that is core by §1.7 in full: a counted handle in the checker, the
  ownership pass, the emitter and the runtime, a lock and a probe on every copy. Robustness does not carry
  it past the veto, because it does not close the class: a copy in a C struct's field cannot be counted in
  either direction, so the count is wrong exactly at the boundary §1.12 defends; and where it can count it
  is E-scope at run time, an abort of the correct programs E-scope refuses. The amendment of 2026-11-22
  buys the most robust route its price. This is not that route.
- `prediction`: a prototype of C either aborts `.seat/cases/s11` and `s33`, both correct, at run, or adds
  a last-use analysis to `compiler/ir/own.hero`; and it miscounts a handle written into a group record's
  field that C then copies, with a header of under 30 lines. Checkable the day one is built.
- `condition`: a counting rule, compiled, that is exact for a handle stored in a C struct and copied or
  dropped by C.

### Route W, the window removed

- `verdict`: **approve**, as the run-time half of whichever route lands at check.
- `section`: design.md §1.7's working criterion (it removes a special case) and §1.12.
- `implementation_cost`: unbuilt; by reading, about 25 lines of C removed and 10 changed in
  `runtime/parts/alloc.c` (1,866 lines), lines 1126 to 1230: the ring and its eviction go, the index holds
  the addresses. No line of `compiler/`.
- `needed_for_self_hosting`: no.
- `argument`: It deletes a special case from the runtime, and with it the one clause of section 13's
  sentence that is an arbitrary number. No pass changes. It is the only route that reaches the aliases C
  makes, which nothing at check can. Its price is memory with no bound: 16 bytes for every ended life
  whose address C never hands out again, for the life of the process, where today the set stops at 16
  MiB. For an allocator that reuses, that is bounded by the library's own peak; for one that never does
  it grows. A full memory is an abort; a forgotten address is a silent read. §1.12 takes the abort.
- `prediction`: with W, `limit-a-copy-read-after-a-million-later-ends-is-not-caught` ends at a `!panic`
  where it prints `-1` at exit 0 today, the net's `runtime` suite reads 0 failed, and that case's peak
  resident size stays under 64 MiB (2^20 + 2 addresses at 16 bytes, the table once doubled, the case's own
  8 MiB pool beside it). Checkable at the
  landing, M-promised-surface.
- `condition`: object if the dead set of a long-running program of `rebel/examples/` (a server, 10^6
  requests) is measured above 10^5 entries and still growing: then W needs a bound, and the bound is a
  window again.

### Route D, the documented limit

- `verdict`: **object** as a route.
- `section`: design.md §1.12, which outranks this seat's own ground.
- `implementation_cost`: none.
- `needed_for_self_hosting`: no.
- `argument`: Zero lines, the ceiling's cheapest answer, and still wrong: the first two cases end, or
  read, an object the program holds, at exit 0, and compiler size sits below that by CL-012. But D's
  sentence stays true and owed whatever lands. For the aliases C makes. For the same place read after an
  end on one branch, the spec-warden's `d1c`, which no route that follows copies sees. For everything K
  would leave. So D is the residue to write down beside the adopted route, in fewer words than today, and
  not a route.
- `prediction`: after any route at check but A lands, at least one of `d1c` and `wrapped_limit.hero` still
  runs to exit 0, and section 13 still carries a limit sentence. Checkable at M-promised-surface by
  building the two programs.
- `condition`: none on this seat's ground; D becomes the answer only if every route at check is measured
  to refuse more correct programs than the sitting will pay, and then with W beneath it.

