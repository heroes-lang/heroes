# Panel 271, compiler-engineer

Started 2026-12-11 01:48:03 CET (`date`). Copy: `.claude/worktrees/271-compiler-engineer/`, detached at `792b884f2`
(`git log -1 --oneline`), `git status --short` empty at the start. Compiler: `./heroes` in the copy, `cmp`-equal to
`.claude/worktrees/round-274/heroes`, `--version` `heroes 0.7.0`, `sources 0d8e35f037428249`, read before any run.
`TMPDIR` set to the copy's `.tmp/` for every command. `uptime` read load 20.77 at 01:48, so **nothing below is a
timing**: the work a route adds is counted (lines, walks, instructions), never clocked. Written as I go.

## Question 1, the reading (line counts by `wc -l` in my copy at `792b884f2`)

- **In what order the checker sees a program's modules and a package's.** It sees them as ONE program.
  `compiler/modules.hero` (339) `load_edited`, lines 72-137: the root first, then every module its `use` lines reach,
  depth-first in `use_key`'s order (a package's module found through `packages.file_of`, line 105), each loaded once,
  and the library appended last (line 133); `source.from_files(files)` makes one `Source`, one parse makes one `Ast`
  and one `decls`, and `compiler/checker.hero` (346) `check` (line 54) runs every rule over that whole list, `moved`
  at line 110. So the declaration order is load order: **a caller's module comes before its callee's** (the root is
  first, a package after the module that uses it), the reverse of what a bottom-up summary wants.
- **Whether the body of a package function is in reach when the caller's body is walked: yes, already.**
  `compiler/check/moved_walk.hero` (344) `named`, line 273, reads `decls[at]` for the callee of every call by name,
  a package's included (the resolver's `.top t` index, line 235), and `fd.value.body` is right there; the walk simply
  does not open it. For a non-`extern` callee it reads the arguments (line 284) and then treats every `@` argument as
  a write that revives the place (lines 289-291, `write`, line 137). That is the whole of today's *"inside a helper
  is the runtime's"* (`moved_errors.hero` (88) line 48; `moved.hero` (150) lines 25-32 and 41-42).
- **What a summary needs.** No cache across files and no new order: every body is in one `decls`, and every local of
  the program is in one `r.locals`, so the walk's own `by_start` map (`moved.hero` lines 53-56) already names a
  callee's `@` parameters. It needs (1) the **ways out** of a body, which the walk does not keep today: `return`
  sets the flow unreachable and records nothing (line 66-69), and a `?`'s early return is not modelled at all (line
  175, `try_expr` reads its value and goes on), which is right for reads and wrong for a summary; (2) a memo by
  declaration index and a ring guard, because the load order puts callers first; (3) for (S\*), the memo threaded
  through the walk of every body, since one top-level walk may ask the summary of a callee whose own walk has not run.
- **The cheapest thing in the tree for (M)**: `ast.Param` already has `consumes: bool` (`compiler/ast.hero` line 396)
  and `parse/members.hero` (461) `read_marks` already reads `consumes` (lines 246-248); it is refused outside an
  `extern` group by ONE condition, line 226 (*"Outside a group a parameter carries one word, `lent`"*). Every checker
  rule that reads `.consumes` but one is gated on `fd.value.is_extern` (`acquiring.hero` 101, 145, 166;
  `marks.hero` 48; `releasers.hero` 41, 192; `contracts.hero` 51, 65); the exception is `consuming.hero` (265)
  `consuming_positions` (line 78), whose rule (a borrowed value may not be handed to an ending position) is right for a
  marked Heroes parameter too. **The emitter never sees it**: every reader of `.consumes` under `compiler/emit/` is
  reached from `emit/extern_call.hero` alone (lines 122, 126, 177), so the mark on a Heroes function emits no C.
- **Function values.** A function type's positions carry a MODE string, `""`, `"@"` or `"lent"`
  (`parse/type_arg.hero` `mode_after`, `check/table.hero` `intern_function` line 291, interned by string run, so a
  new mode is a new type with no table change). The readers of the mode `"@"`: `check/markers.hero:128`,
  `check/walk.hero:1424`, `check/read_lends.hero:327`, `check/render.hero:172`, `ir/flatten.hero:648`,
  `print/types.hero:44`; `emit/types.hero:175` reads any non-empty mode as a pointer, so it needs nothing.
  `check/function_value.hero` `declared_modes` (line 98) is where a top-level function's type takes its modes.

## Resumed after the API limit (the first instance stopped at about 01:55)

Resumed 2026-12-11 02:02:52 CET (`date`), load averages 7.86 37.45 31.82 (`uptime`), so nothing below is a timing
either. The copy stood as the first instance left it, `git status --short`: eleven tracked files edited (334 lines
added, 13 removed by `git diff --stat`) and `compiler/check/moved_mark.hero` new, unbuilt. Read whole before going on;
the prototype is the first instance's design, finished and repaired here:

- `heroes check compiler/main.hero` refused it twice (`exit`, a built-in's name, as a local in `param_ends`);
  renamed `out_of`, then exit 0.
- **A hole in the prototype itself, closed**: `moved.hero:58` returns before the walk where no `extern` ends a life
  (`calls.ends_a_life`, `moved_calls.hero:18-30`), so a `consumes` mark on a Heroes function in such a program would
  never be held to its body. Under M and E the walk now also runs where any function of the program marks a
  parameter (`moved_mark.any_marked`, 10 code lines). A landing of M owes the same.
- A fifth route added, **E1**: route E's missing-mark diagnostic told from the function's own route-M walk, which reads
  a callee's mark and never its body, instead of from the summary through any depth (`walk.summarised`). Below.

**One compiler answers for every route**: the route is read from `HEROES_P271_ROUTE` (`""` today's, `S1`, `S`, `M`,
`E`, `E1`), set per command, so one build is compared with itself and with the trunk. `heroes-next` (routes `""` to E)
built by the tree's compiler at 02:10:34, exit 0, `sources 25a428b748f1769f`; it does not touch
`compiler/library_source.hero`, so one stage judges it. Every touched module through `heroes fmt --in-place`.

### What each route costs, in the `layout` suite's unit (`.claude/hooks/ceiling.py`'s `code_lines`, the suite's mirror)

| module | at `792b884f2` | prototype | what it holds |
|---|---|---|---|
| `check/moved_walk.hero` | 295 | **520** | the ways out (`way_out`, 5; the `return` and `?` hooks), `param_ends` 13, `routed` and `Ran` 26, `named_shown` 20 (the name a qualified call is told by), `by_helper` 19, `ended_under` 7; S: `summary` 41 (its memo, ring guard and inner walk), `any_at` 8; M: `marked` 9, `through_a_value` 28; E: `summarised` 20 |
| `check/moved.hero` | 86 | 130 | the route, the memo threaded through every body, the mark's judge called |
| `check/moved_mark.hero` | new | 116 | M: `judged` (the mark held to the body, `consumes_needs_at`, `consumes_not_ended`), `whole` 9, `any_marked` 10; E/E1: `unwritten` 27 (`consumes_unwritten` with its certain fix) |
| nine modules, the mode `"@consumes"` | | +21 / -6 lines by `git diff --numstat` | `parse/members.hero:226` (one condition), `parse/type_arg.hero` (`@T consumes` in a function type, 5), `check/function_value.hero` (a marked top-level function's type), `check/markers.hero`, `walk.hero`, `read_lends.hero`, `ir/flatten.hero`, `render.hero`, `print/types.hero` |

So, by route, from the table (each a sum of prototype lines, not a landing's count): **S1/S** about 110 shared lines
plus about 70 of its own (`summary`, `any_at`, the memo threading), all in the checker; **M** the same 110 shared (a
mark is held to its body by the same ways out) plus about 115 of its own, the checker's but for 8 lines of parser and
2 of printer; **E** M plus `unwritten` and its call, about 30, plus `summarised` (20) where it tells through depth.
**The emitter and the runtime change for no route**: `emit/types.hero:175` reads any non-empty mode as a pointer, and
the C a marked function emits is the unmarked one's (`u2` and `fv4` below build and run). **`moved_walk.hero` at 520
is past the 300 ceiling** (`tests/harness/suite_layout.hero:49-50`; it had a row of 308 once and lost it at 295, its
lines 542-545): every route owes a split, the summary or the mark's walk in a module of its own.

**What a landing of M owes that the prototype does not do**, found by reading every reader of the mode `"@"`
(`grep -rn '== "@"' compiler`, 14 lines): `check/generic_runs.hero:100-108` `spelled` does not know the new mode, so
`fv2` and `fv3` below are refused with a **false note**, *"parameter 1 is unmarked (a copy) in the value's type"* of an
`@slot.Slot consumes` position, which shipped would be a `blocking` defect (a false message); about 3 lines. And
`check/type_fit.hero:104` and `:173` fit and join `@` with `lent` alone, so `@consumes` fits nothing but itself: a
table `[slot.close, slot.close_if]` is refused under M, the strict default the spec-warden asks for, not built here.
The formatter round-trips arm C's module and `fv1` (`heroes-next fmt` output `diff` equal to the file); the trunk's
`fmt` refuses `fv1`, exit 1, as it refuses arm C.

### The reproducers, every route (02:11 to 02:13; `heroes check`, exit status; trunk is `./heroes`)

Arm A's package (`reproducer/2298/` as given, copied to `.tmp/r2298/`):

| program | trunk | `""` | S1 | S | M | E |
|---|---|---|---|---|---|---|
| `direct.hero` | 1 | 1 | 1 | 1 | 1 | 1 |
| `u1.hero` | 0 | 0 | **1** | **1** | 0 | 1 |
| `u2.hero` | 0 | 0 | 0 | 0 | 0 | 1 |
| `u3.hero` | 0 | 0 | 0 | **1** | 0 | 1 |
| `leak.hero` | 0 | 0 | 0 | 0 | 0 | 1 |

Arm C's package (`blind/t1/slot-C.hero.txt` as `slots/slot.hero`, `.tmp/r2298C/`), with four programs of mine: `fv1`
a call through `f: (function(@slot.Slot consumes) -> ()) = slot.close` then `print(slot.value(s: a))`; `fv2` the
marked `slot.close` into a value typed `(function(@slot.Slot) -> ())`; `fv3` an unmarked `let_go(@s)` into a value
typed `@... consumes`; `fv4` a call through a `consumes`-typed value of `slot.shut`, then a second handle read:

| program | trunk | `""` | S1 | S | M | E |
|---|---|---|---|---|---|---|
| `u1.hero` | 1 (parse) | 0 | 1 | 1 | **1** | 1 |
| `u2.hero` | 1 (parse) | 0 | 0 | 0 | **0** | 0 |
| `u3.hero` | 1 (parse) | 0 | 0 | 1 | **1** | 1 |
| `fv1.hero` | 1 (parse) | 0 | 0 | 0 | **1** | 1 |
| `fv2.hero` | 1 (parse) | 1 | 1 | 1 | 1 | 1 |
| `fv3.hero` | 1 (parse) | 1 | 1 | 1 | 1 | 1 |
| `fv4.hero` | 1 (parse) | 0 | 0 | 0 | **0** | 0 |

The words, read (`.tmp/o-*.txt`):
- **S1** refuses `u1` at `u1.hero:6:25`, *"`a` was given to `slot.close` at line 5, which ended its life, and this reads
  it again"*, and accepts `u3`: R16's one level reaches `close` and not `shut`, which ends `s` through `close(@s)`.
  **S** refuses `u3` the same way, *"given to `slot.shut` at line 5"*. Both keep the error's second note, *"this is
  decided one function at a time ... inside a helper is the runtime's to stop"*, which under S is **false** and must
  change with it (`moved_errors.hero:48`).
- **M** on arm C: `u1` and `u3` refused at `:6:25` in the same words, `u2` accepted; **`fv1` refused at
  `fv1.hero:7:25`, *"`a` was given to `f` at line 6, which ended its life"*: the spec-warden's condition, a call
  through a function value whose parameter is `consumes`, followed by a read, refused, measured.** `fv4` accepted.
  `fv2` and `fv3`, refused under every route by `type_mismatch` (*"expected `(function(@slot.Slot) -> ())`, found
  `(function(@slot.Slot consumes) -> ())`"*), carry the false note above.
- `heroes-next run` under M (02:12): arm C's `u2` prints `7`, exit 0; `fv4` prints `8`, exit 0. A marked Heroes
  function builds and runs.
- **E on arm A refuses every program that uses the package**, `u2` and `leak` included, since the package's own
  `close` and `shut` are told in the program's one check: `error[consumes_unwritten]: \`close\` ends its \`@\`
  parameter \`s\` on every path, and its signature does not say so: a caller that reads the value after the call is
  stopped only by the run`, at `slots/slot.hero:13:17`, `fix (certain): write \`consumes\``, and the same at `:20:16`
  for `shut`; `close_if` not told. **`heroes-next check slots/slot.hero --apply --in-place` under E rewrote arm A's
  module into arm C's byte for byte** (`diff` against `slot-C.hero.txt`: no output); then `u1` refused at `:6`, `u2`
  exit 0.

**The mark held to its body** (`.tmp/rmarks/`, a package of nine functions, `heroes-next check` under M and E, the
same five errors each, exit 1): `close_if(@s: Slot consumes, really: bool)` **`consumes_not_ended`** at
`slot.hero:16:20` (*"a way out of its body leaves `s` alive, so a caller would be refused a read the run allows"*);
`peek(s: Slot consumes)` **`consumes_needs_at`** with a `guess` fix writing `@`; `reopen` (ends `s`, then `s @
slot_open(n: 1)`) `consumes_not_ended`; `early` (a `return` before the end) `consumes_not_ended`; `tried` (`k = n?`
before the end: the `?`'s early return is a way out) `consumes_not_ended`. Accepted: `close`, `shut` (through the
marked `close`) and `either` (ended on both branches, one through `close(@s)`). One over-refusal the prototype keeps,
by reading: a marked function with no way out at all (every path aborts) has no ends, so its mark is refused,
though vacuously true; rare, harmless, unbuilt.

## Question 5: the aborting frame named twice is a defect, not panel 253's R5 as ruled

**R5 as written in the code says the place's own function is not repeated**: `runtime/parts/calls.c:31-35`, *"What is
not repeated is the place itself: where that frame is the place's own function ... the walk's first lines would say
the place again, and they are left out (`hero_calls_choose`)"*, and `hero_calls_choose` (`:610-631`) leaves the first
frame out where `hero_calls_names_place` (`:400-414`) matches its spelled name against the place's function. The
same file says why a repeated line misleads: a thunk's frame told at `-O0` *"reads as a second call of the function it
enters"* (`:322-326`). So `called from 0x100033467, in h_1slotsslot_value` beneath `at <slots>/slot.hero:11:12, in
slot.value` reads as a call of `slot.value` from `slot.value` that the program never made.

**The cause, read and measured.** A package module's C component is led by `1`: `compiler/module/names.hero:92-101`
(panel 235's R17, defect 2327; *"`0` leads the names the emitter invents ... and `1` a package's module"*), so
`slot.value` is `h_1slotsslot_value`, and `u1`'s emitted C hands the runtime the row `1slotsslot\tslot`
(`heroes build u1.hero --emit-c`, line 404, `hero_stack_spell("1slotsslot\tslot\n")`). But both runtime spellers take
**any** leading digit for a callback thunk's marker: `stack.c:466-476` (defect 2277, *"A component that begins with a
digit is the compiler's own marker, which no source file's component does"*) and `calls.c:368-374`, which copies it.
So `rest` skips to the first `_` (`value`), finds no second `_`, and the raw symbol is told (`calls.c:376-378`); it
cannot match `slot.value`, so `hero_calls_choose` marks the frame 2 instead of 0. The parent repeats the premise:
`compiler/cli/abort_calls.hero:297-298` `is_glue` (any digit), so `told` (`:281-282`) rejects every level of a package
function, `after_place` (`:258-268`) finds none, and `told_with` falls back to the runtime's raw line (`:211-212`). `hero_calls_is_glue`
(`calls.c:327-330`) and `abort_calls.spelled` (`:304-328`) read the same way.

**It is wider than the place.** In `.tmp/r5/` (arm A's package plus `twice(s: Slot) -> i64` returning
`value(s: s) + value(s: s)`; `mid.hero`: open, `close(@a)`, `print(slot.twice(s: a))`), `trunk-heroes run mid.hero`:
exit 134, `at <slots>/slot.hero:11:12, in slot.value`, then **`called from 0x1000336c3, in h_1slotsslot_twice`**, then
`called from mid.hero:6, in mid.main`. A package function's frame is told by its address and C name, never by
`<slots>/slot.hero:<line>`, whether or not it is the place's own; and the stack guard's report names a package
function's frame raw by the same test (`stack.c:456-500`, read, not run).

**Its history, by `git log -S`**: the digit test entered `stack.c` with defect 2277 on 2026-11-01 (`3cb9f7c90`); a
package's `1` lead on 2026-11-08 (`b17a032da`, then under `selfhost/`); the abort walk on 2026-11-20 (`274b31992`),
which copied the older test after the `1` existed. So the walk was born with it, consistent with the critic's run at
`7706806e5`.

**Class: `blocking`, my reading**, by `.claude/rules/verification.md` § Bounded discovery's list (*"a false
message"*): the repeated line states a call that did not happen, by the file's own reading of such a line; the lost
package lines alone would be `adjacent` (true, less exact). The repair is one character class in four places, a thunk
being `0` and a package `1` (`emit/ctype.hero:116-117` `SYNTHETIC` is `"0"`): `stack.c:473`, `calls.c:329` and
`:371`, `abort_calls.hero:298` and `:314`, each `== '0'`; and a `run` case with a package frame above the place and
one in the middle, both told by their `.hero` lines. Unbuilt here: it is not this sitting's question to repair.

## Question 2: the leak's program line, priced in the compiler and the ABI; (W) built and run

**What stands today**: the acquisition hands the runtime one place, the package's own call site,
`hero_handle_acquired_at(h, by, &hero_here)` (`compiler/emit/handle_traffic.hero:185-195`; `runtime/parts/alloc.c`
`hero_handle_acquired_at`, the entry keeping it as `where`), and the exit gate groups the live lives by that place
(`place.c:134-208`). The program's call is in no field.

**(P), panel 230's `hero_caller` handed to every package function.** The compiler: `emit/stop_place.hero:64-73`
`in_library` widened to a package's modules for the parameter alone; `emit/signature.hero:90-91` (the parameter),
`:156` `takes_caller`, `:163` `has_twin` (a package function used as a value needs the twin the library's have, which
hands its declaration's place); `emit/heroes_call.hero:67-74` (the program hands `&hero_here`, a package hands its own
`hero_caller` on); `handle_traffic.hero:193-195` (the acquisition hands `hero_caller` beside `&hero_here`). And one
thing must **not** widen: `stop_place.declared` (`:100-103`) aliases `hero_here = *hero_caller` inside the library, so
every stop there names the program's call; done for packages it would rewrite what every abort inside a package says,
panel 253's ruling. The runtime: `hero_handle_acquired_at` gains a parameter, so **the ABI of the runtime's entry and
of every package function changes**, and every program's emitted C with it. Per call: one argument more at every call
of a package function, the program's and a package's own, and a static record per program call site. Per acquisition:
one pointer stored. About 20 to 30 lines of emitter and 15 of runtime, by the files above; unbuilt.

**(T), panel 253's (B) at leak time: a thread-local place of the program's last call into a package.** The compiler:
one branch in `emit/heroes_call.hero:67-74` for a call from a function of the program's own into a package's function
(a package's module is the one `module/names.hero:100` reads as led by `<`): the site's record
(`stop_place.declared`), the slot saved, set to `&hero_here`, the call, the slot restored; about 15 lines and a
predicate. The runtime: `_Thread_local const HeroPlace *` read by `hero_handle_acquired_at` itself, so the entry's
ABI does not move; kept beside `where`, grouped and told, about 20 lines. Per call into a package: one thread-local
read and two writes; **on Darwin arm64 each access of a `_Thread_local` the runtime defines goes through its accessor,
a `blr`** (two of them in `hero_taken_frames` below, read in its `-O2` assembly). What it cannot name: a call through
a function value whose target is a package's (the emitter does not know the target); a C jump that unwinds past the
call (panel 258) leaves the slot holding an outer call's record. It names the program's call alone, never the chain
(panel 253's *"less complete"*).

**(W), a walk at acquisition, named at exit: built** in my copy's `runtime/parts/alloc.c`, +74 lines, **no line of
the compiler and no ABI change**: `hero_taken_frames` keeps the return addresses of the eight frames above the
acquisition, by R5's checks (`calls.c:476-497`: bounds, alignment, climbing), on the thread's own stack; the entry
holds them (`uintptr_t from[8]`); at exit, for each place's earliest standing life, `hero_taken_tell` names the first
frame that is a Heroes function and neither the library's (`h_library_`) nor a package's (`h_1`), by
`hero_calls_symbol` and `hero_calls_spell`. `clang -std=c11 -fsyntax-only -Wall -Wextra -I runtime runtime/runtime.c`:
exit 0, no diagnostic. Run with the **trunk's** compiler (`.tmp/trunk-heroes`, `sources 0d8e35f037428249`), which
finds my copy's `runtime/` above it:

```
$ heroes run leak.hero                     (exit 134; the same lines from ./leakW run alone, its own address)
7
panic: 1 C handle(s) never given back — every life a mark began, `acquires` or `retains`, owes one release, and this program is missing that many. The first is at 0x10290fbb0
  1 taken at <slots>/slot.hero:8:12, in slot.open
  the program's call that took the one at <slots>/slot.hero:8:12: 0x100033817, in leak.main
$ atos -o leakW -i 0x10004a6cf
h_leak_main (in leakW) (leak.hero:4)
```

So the frame told is `leak.hero:4`, the line the report names nowhere today; the line's words are the prototype's,
not a proposal. **Under `heroes run` the parent does not yet turn the address into the line**: the runtime writes the
abort's frames to the file `HEROES_CALLS` names (`calls.c:736-780`) and `cli/abort_calls.hero` resolves them; a
`taken` line through the same channel and about 30 lines there are owed, unbuilt. **Its work, counted in clang's
`-O2` arm64 assembly of `runtime.c`** (`.tmp/rt-O2.s`): `hero_taken_frames` 118 instructions, its loop unrolled eight
times at about 14 each, plus two `blr` for the thread's bounds; `hero_handle_acquired_at`, which already takes a
mutex and probes a hash table, is 158 with the new call. Per acquisition: the walk and a 64-byte copy under the lock;
per live handle: 64 bytes; **per call: nothing**. **The Windows arm, by reading**: the walk there is the system's,
`RtlCaptureStackBackTrace` (`calls.c:68-80`, `:541-585`), called at acquisition, and the names come from the PDB at
exit through `hero_calls_symbol`'s Windows arm (`calls.c:302`); the prototype's Windows branch walks nothing, so on
Windows it prints today's report unchanged. Unrun there (the box is the coordinator's); its cost per frame is an
unwind by the image's tables, more than POSIX's two loads, and still nothing per call. What (W) cannot reach, said:
an acquisition on a callback's runtime stack (R5 crosses there by `hero_cb_bounds_of`; the prototype does not), C
frames without records between the program's frame and the acquisition, and a stripped binary, which names nothing,
as R5's walk.

**Not tried**: two package groups, a package calling a package, a program's own wrapper (W would name the wrapper's
frame, the first of the program's own; the chain above it is in the eight addresses and unused by the prototype).

## Question 4: the size rule, read

- **The 16 KiB is the stack's record's page, confirmed from the code**: `hero_cb_map` (`cbstack.c:1485-1498`)
  computes `size = (want + page - 1) & ~(page - 1)` (`:1486`) and `counted = size + page` (`:1498`), the field
  `counted` (`:1119`) saying *"its usable bytes and its record's page (R11)"*, as `:74-76` and `:1342-1345` do; `want`
  is `hero_cb_size_wanted` (`:1475-1482`), the room left, `here - lo`, never under 64 KiB, 8 MiB where no range is
  known. So 4,210,688 is the room rounded **up** to a 16 KiB page plus one page, and the room's rounding is why the
  count is exactly 4 MiB + 16 KiB though C's own frames used a little of the 4 MiB before the call. **A sentence
  saying *"as large as the room left"* is true to within one page, upward**, never less.
- **On a 4 KiB-page Linux** the same lines give 4 MiB + 4 KiB and 64 KiB + 4 KiB, 4,198,400 and 69,632 (where C's
  frames above the call took under 4 KiB); `hero_page_size` reads the system's page (`parts/page.c:70`). Unrun; the
  ffi-pragmatist's container settles it.
- **On Windows** the counted size is the same formula, `counted = size + page` before the Windows arm (`:1498`), and
  `whole = HERO_CB_WIN_LOW + size + page + guard` (`:1503`) reserves 256 KiB of growth below (`:1065`) and a guard
  that are not counted. The range a thread's callback is measured against is its thread block's `[DeallocationStack,
  StackBase)` (`hero_cb_c_range_tib`, `:1802-1809`), so **on Windows *"the room left"* runs to the bottom of the
  thread's reservation, committed or not**, the room a thread grown by guard pages really has; a fibre's block names
  the fibre's stack while it runs, by reading. So 2B's words hold there, the page being Windows' 4 KiB by
  `hero_memory_page` (unrun; the box is the coordinator's).
- **The file's head is stale**: `cbstack.c:22-27`, rule 1, says *"sized as the room C's stack gave the callback
  (R11): the thread's own stack's size, a known range's (`makecontext`'s)"*, the whole range, while `:953-962` says
  panel 263's R17 replaced exactly that (*"sized as the range's whole size until then"*) and `hero_cb_size_wanted`
  computes the room left. **A comment defect, class `adjacent` in my reading** (`.claude/rules/verification.md`
  § Bounded discovery: real, found beside the work, no wrong value, crash or message a user is shown), and it has
  already misled once: issue 3006's comment of 2026-12-07 quoted it as *"the rule the text would state"*. The repair
  is the head's sentence made `:953-962`'s.

## Question 3: panel 244's static initialiser is unsound for floats and records; C2's own slices asked as enumerators are not

**(d) first, since it shapes the rest: the build never uses the value.** The probes' only product is refusals:
`cli/value_ask.hero:63-73` `judged` returns `ok()` or diagnostics, and a fetched unit's are `value_fetched.refusals`
(`:88-103`). The emitted C reaches each constant by its C name: `heroes build main.hero --emit-c` of
`reproducer/2358/viapath/` (trunk's compiler) writes `int64_t h_1kbdkbd_KEY_B(void) { ... return KEY_B; }`, the
float and the record the same (`.tmp/o-2358-viapath.c:267-301`). So the question is only whether C defines the value.

**Panel 244's route, measured under C5's own words** (`constant_dump.hero:112-118` `STRICT`, `-std=gnu11`, plus the
seat's `-Werror=integer-overflow`, `-fsyntax-only`, the header behind `-isystem`; Apple clang 21.0.0; `.tmp/q3probe/`,
one probe file per shape, `static const <T> hero_q = (NAME);`):

| shape (header `#define`) | exit |
|---|---|
| `F_OK 0.25`, `F_INF (1.0 / 0.0)`, `F_OBJ ((double)pk_k)`, `R_OK`, `R_OBJ` (a `static const` record) | 0 |
| `F_SHIFT ((double)(1 << 31))`, `F_ADD ((double)(2147483647 + 1))`, `R_SHIFT ((P){ 1 << 31, 0.5 })` | 1 |
| **`F_DIV ((double)(INT64_MIN / -1))`, `F_BADOBJ ((double)folded_k)` (`folded_k = INT_MIN / -1`), `F_ENUM ((double)E_SHIFT)` (`E_SHIFT = 1 << 31`), `R_DIV`, `R_BADOBJ`, `R_ENUM`** | **0** |

**Six values C leaves undefined accepted, every one defect 2109's class.** And not because of `-isystem` alone:
written on the probe's own line, `static const int q = INT_MIN / -1;`, `static const long long q =
(-9223372036854775807LL - 1) / -1;`, `static const double q = (double)(INT_MIN / -1);`, `static const P q = {
((int)(INT_MIN / -1)), 0.5 };` and `static const int q = (int)(1e20);` each exit 0: **a static initialiser is not
checked for division overflow or an out-of-range conversion at all**. The same texts asked as an enumerator, `enum {
q = (INT_MIN / -1) };` and `enum { q = ((int)(1e20)) };`, exit 1, *"expression is not an integer constant expression;
folding it to a constant is a GNU extension"*. The spec-warden found the integer half of this (`PK_MINDIV` as a static
initialiser, its report's § Question 3(e)); the float and record half is new here. **Panel 244's route as written
admits, in a fetched package, a value the program's own module refuses: a robustness defect (CLAUDE.md § Precedence
rank 3), and the ground of my veto on it.**

**The route that holds, named and simulated by hand, not built**: C2's own questions without C2's run. Panel 218's
C2 already reads every initialiser a value reaches from clang's JSON dump of the probe, enumerators and `const` objects
followed transitively, a brace list leaf by leaf, each reference spliced at its type as `((T)(NAME))`
(`cli/value_init.hero:9-27`, `questions` `:49`, `spliced` `:316`), and then writes each as a function it **runs** at
`-O0` (`function_of`, `:357-362`). A fetched unit asks the same slices as **enumerators**, `enum { hero_q_N = (<slice>)
};`, every integer slice, and for a float slice each maximal integer-typed subexpression the dump shows (float
arithmetic being Annex F's), under `STRICT`, `-fsyntax-only`: clang's front end, nothing linked, nothing run. The
probe lines I wrote as that route would (`.tmp/q3probe/probe2.sh`, header behind `-isystem`):

- **defect 2351's case** (`pk.h`): `PK_HALF` (no integer part) 0; `PK_GREEN` as `(7)` and `(((int)(PK_RED)) + 1)`
  0 and 0; **`PK_MINDIV` `((INT64_MIN / -1))` 1, *"not an integer constant expression"***; `PK_OBJECT` as `pk_k`'s
  initialiser `((int)(5))` **0**; `PK_FINE` 0.
- **`reproducer/2358/fetched/`** (`keys.h`): `KEY_B` as `(65)` and `(((int)(KEY_A)) + 1)`, `KEY_ESCAPE` `(256)`,
  `KEY_REPEAT_DELAY` (no integer part), `KEY_HIGHLIGHT`'s four leaves at `uint8_t`: every one 0.
- **defect 2109's folded shapes** (`fixedbugs-2109-folded.h`): `E_SHIFT`'s `(1 << 31)`, `S_DIV`'s, `R_BRACE`'s leaf,
  `EB` through `EA`'s initialiser, `TB` as `(((int)(2147483647)) + 1)`, `M_OBJ` through `folded_k`'s initialiser,
  `R_FILL`'s leaf: **every one 1**, by *"signed shift result ... sets the sign bit"*, *"not an integer constant
  expression"* or *"overflow in expression"*.

So under this route the four `ffi_constant_type` of the 2351 case become one (`PK_MINDIV`), the reproducer's four
become none, and 2109's stay refused. **`PK_OBJECT` is accepted, and should be**: its value is defined (5), a program's
own module builds it (the spec-warden's `own-OBJECT`, `5`), and the route judges it from its initialiser with nothing
run; the 2351 case's annotation on it moves with the landing. That meets the spec-warden's condition for 3B.

**Its price, by the files it reuses** (unbuilt): `value_init.questions` as it stands; a writer of an enumerator per
question beside `function_of` (about 10 lines); for a float slice, its maximal integer-typed subexpressions read from
the dump's types (about 40); one `-fsyntax-only` compile per fetched unit, its errors mapped to questions by the probe's
line as `value_told` maps a run's (about 40); `value_fetched.refusals` asking that instead of refusing by kind (about
30). About 120 lines in `cli/`, none in the checker, the emitter or the runtime. **What it cannot value**, and a
program's own module refuses as well: a slice that is no constant expression after splicing (a call, a non-`const`
object), which the accessor's own `_Static_assert(__builtin_constant_p(...))` (`o-2358-viapath.c:292`) refuses there
too. Over-refusal it keeps: a float-to-integer cast of a computed float, `(int)(x * 2.0)`, is no integer constant
expression and is refused where a run would value it. **Unrun**: clang 18 (C2 runs there today on the CI's Ubuntu leg,
`clang_floor.hero:28-29`, its dump and enumerators included, which is evidence, not a run) and Windows.

**(c)** It stays inside C5's ground as R9 states it, *"no code of a fetched package runs at build"*: clang's front end
reads the header, and nothing is linked or run; it is not *"clang's dump"* alone, since the verdict is the front
end's errors on spliced text, so the text of C5 owes a word. **(e)** Under this route the clause at § 13:464 can go
whole (3B, -30 real): what it would still refuse, a value C leaves undefined or no constant expression, a program's own
module refuses as well. **(f), (g)**: not my seat's to answer; the need is carried (issue 2358's count, no float and no
`enum` in Rebel's platform headers), so the route lands on robustness alone, which only the static-initialiser route
threatened.

## Question 1, continued: route E1, two shapes beside the reproducers, and the sub-questions

**E1** (`heroes-e1`, built 02:16:35 by the tree's compiler, exit 0, `sources 578090483fb16648`; route E told from the
body's own route-M walk, `moved_mark.unwritten` called with the walk's `ends`, no `walk.summarised`): on arm A,
`heroes check u1.hero` tells **`close` alone** (`shut` calls an unmarked `close`, so its own walk ends nothing yet);
yet **one `heroes check slots/slot.hero --apply --in-place` rewrote arm A into arm C byte for byte** (`diff` against
`slot-C.hero.txt`, no output), passes 2 and 3 writing nothing, because `--apply` asks the stage again of the text a
round left until no certain fix is given (`cli/check.hero:166-175`), at most `ROUNDS`, 64 (`:251-252`), so a
chain of wrappers deeper than 64 would take a second `--apply`. Every reproducer reads as under E (`u1`/`u3` refused, `u2` refused on arm A by
the missing marks and accepted on arm C; `fv1` refused, `fv4` accepted). So E and E1 reach the same fixpoint on the
measured depth; **E1 needs none of S's machinery** (`summary`'s memo and ring guard, `any_at`, `summarised`: about 70
lines), and its verdict on a function reads that function's body and its callees' signatures, never their bodies.
And E as the first instance built it calls `walk.summarised` with a fresh memo for every function with an unmarked
`@` parameter (`moved_mark.judged`), so a chain of n wrappers is walked about n²/2 times, by reading; E1 walks nothing
more.

**Two shapes beside the reproducers** (`.tmp/rshapes/`, `heroes-e1 check`, exit status):

| program | `""` | S1 | S | M | E1 |
|---|---|---|---|---|---|
| `ring.hero`: `ping(@s, n)` closes at 0 else calls `pong(@s, n - 1)`, which calls `ping`; `main` reads after `ping(@a, n: 3)` | 0 | 0 | 0 | 0 | 0 |
| `field.hero`: `drop_handle(@b: Box)` runs `slot_close(b.h)`; `main` reads `b.n`, then `slot_value(s: b.h)` | 0 | **1** | **1** | 0 | 0 |

The ring terminates under every route; S's ring guard answers *alive*, the sound direction (a read the run would stop
is left to it). **S reaches a field a helper ends**: `field.hero:18:25`, *"`b.h` was given to `drop_handle` at line
16, which ended its life"*, with `print(b.n)` accepted. **A whole-parameter mark cannot say *"this field"*, so M and
E1 leave that read to the run, as today.** That is the one class measured here that S closes and M does not.

**The work each route adds to `heroes check`**, by the code: S, for each call by name of a function of the program
with an `@` argument, a summary read from the memo or, once per callee per check, a second walk of its body (each body
walked at most twice), plus the ways out on every walk; M and E1, per such call a mark read from the callee's
parameters (the prototype builds the list per call; a landing reads it once per declaration), per call through a
value one type lookup, per function one pass over its parameters, and no second walk. **Counted on the compiler's own
check** (`/usr/bin/time -l`'s *instructions retired*, a count and not a clock; `heroes check compiler/main.hero` from
the pristine tree; the walk runs there, the compiler's threads' `wait` ending lives): trunk 173,658,299,432 and
173,655,597,807 (two runs, 0.0016% apart); the route compiler under `""` 174,292,177,361 (+0.37%, the prototype's
plumbing, which no route needs); **E1 176,126,176,501 (+1.42%)**; **S 178,400,619,010 (+2.73%)**. The clock is the
coordinator's, by `latency.hero compare`.

**The sub-questions, from the compiler's side:**
- **(b) panel 177's ground.** S gives it up as `xmod` said: `u3`'s verdict turns on `shut`'s body two levels down, in
  another package, and a package's patch that makes `close` end conditionally would flip a caller's verdict with no
  line of the caller or of a signature changed. M keeps it: the caller reads a signature, and the mark is held to the
  body in the callee's own check. E1 keeps it on the author's side too; E (through depth) gives it up there, for the
  author's diagnostic alone.
- **(d) the words.** At the caller every route reuses `handle_used_after_end` (*"`a` was given to `slot.close` at line
  5, which ended its life, and this reads it again"*, measured); its second note, *"this is decided one function at a
  time ... inside a helper is the runtime's to stop"* (`moved_errors.hero:48`), is false under S and owes *"a helper
  whose `@` parameter is not marked `consumes`"* under M. At the package, under M: `consumes_not_ended`,
  `consumes_needs_at` (a `guess` fix writing `@`), and under E/E1 `consumes_unwritten` with a `certain` fix, each
  measured above with its words; three new codes for `diag.hero`'s list, each owing a witness (`annotations`).
- **(e) M written by S.** Adopted as E1, with one condition the census below forces: **the missing mark is an error
  only in a module the program may edit**, its own and a `path` package's. A fetched package's placed tree is held to
  its fingerprint, and no edit of it is the program's (`value_fetched.hero`'s `NOTE`, panel 244's R4); told there as
  an error, every program over an older published version of a package with an unmarked closer would be refused for
  ever. Left unmarked there, its callers fall back to the run, today's behaviour, which is sound.
- **(f)** The prototype's S reaches a package's function (every declaration is in one `decls`, `modules.hero:72-137`):
  `u1` over a `path` package is refused under S. Whether the spec's *"a function of the program"* says so is the
  warden's.
- **(g) a call through a function value.** Under M with the mark in `TypeArg` (`parse/type_arg.hero`, 5 lines; the
  mode `"@consumes"`, a new interned function type with no change to the table), `fv1` is refused at `fv1.hero:7:25`
  and `fv4` accepted, measured; a marked function fits no type asking `@` alone, nor the reverse (`fv2`, `fv3`,
  `type_mismatch`, the false note above). S cannot see through a value: `fv1` exit 0 under S1 and S. So 1B's
  sentence holds only as *"a call by name of"*, as the warden says.

## Question 1: the census

**How it ran.** `heroes check <file>` over the brief's list, `git ls-files '*.hero'` but `docs/panel/` (9,118 files,
`.tmp/census-files.txt`), from a pristine export of `792b884f2` (`git archive 792b884f2 -- ':!docs/panel'` into
`.tmp/pristine/`, every listed file present), since my copy's `compiler/` is edited; per file its exit, a hash of its
whole output and its diagnostic codes counted (`.tmp/census-one.sh`), the trunk's compiler (`.tmp/trunk-heroes`, a
`cmp`-equal copy of `./heroes`, `sources 0d8e35f037428249`) against `heroes-e1` (`.tmp/route-heroes`) with the route
set, **one process each, two at most** (the bound), at load averages from 19 to 37. The trunk's run started 02:13:25
and was **stopped at its 60-minute bound at 03:13:05** by its PIDs; E1's started 02:16:40 and was paused at 02:40:08
to give its process to the library's marking below. **Reordered twice while running** (02:27 and 02:29), by my
choice and said: `git ls-files`' order put `compiler/`'s nested modules first, which exit 1 alone under both
compilers, and Rebel's library modules checked alone exit 1 on `unknown_module` (a package's `use` lines resolve
through a catalogue); the remaining files were taken Rebel's examples first, then the goldens, `compiler/` last.

**Trunk against E1, today's tree** (`.tmp/census-read.py E1`): the trunk read 2,294 files (469 exit 0, 1,825 exit 1),
E1 1,745, **both 1,745**: `compiler/` 1,042, `examples/` 144, `rebel/examples/` 511, `rebel/library/` 48. **They
differ on 18 files, every one exit 0 to exit 1 and every difference a `consumes_unwritten`**: 13 Rebel example roots
(of the 17 roots read; the other four reach no closer) and 5 of Rebel's top-level modules. **No other output moved in
any file**, `compiler/` and `examples/` included (the hash of the whole output equal). **Not read**: `tests/golden/`
(4,252), `tests/` beside it, `rebel/generators/`, the rest of Rebel's library and examples, and the golden **forms**
the rule names (`check`, `run`, `emission`, `determinism`, `corpus`), none of which ran: the bound and the load did
not leave them room. The census is a sample of the tree, not its whole, and says so.

**What the 18 are: the migration, not the programs.** Every Rebel program reaches a closer whose mark is not yet
written. So the question E1's census must answer is the tree **after** the landing marks Rebel. In a second copy
(`.tmp/marked/`, Rebel and the runtime from the pristine export) one root `use`s all 115 of Rebel's top-level modules
(`rebel/examples/zall/`), checked under E1 with `--permissive` (115 `use` lines read nothing, which `unused_binding`
refuses first and the permissive arm drops; `consumes_unwritten` is no thesis code and stays):

- **round 1** (02:46:53 to 02:53:48): **14 functions**, each a closer: `close` in `audio`, `io/hero_stream`,
  `net/hero_net`, `crypto`, `poll`, `ui`; `number` (`net/hero_net.hero:283`, the socket given up for a number, its
  comment saying *"from this call no handle names it"*); `map_close` (`os/hero_disk`); `close_listener`,
  `memory_close`, `semaphore_close`, `lock_close` (`ipc`); `release` (`process`); `close_listener` (`tls`). Written by
  `.tmp/apply-marks.py` (` consumes` after the parameter's type, the certain fix's text) into ten files;
- **round 2** (02:54:09 to 03:01:44): **1 more**, `round_trip_on_a_pipe(@pipe)` (`ipc/hero_ipc.hero:568`), a test
  walk of the module that *"closes"* its listener and now calls a marked closer; **no mark failed its body**
  (`consumes_not_ended` 0);
- **round 3** (03:04:12 to 03:08:12): exit 0, nothing told.

**So Rebel 0.1.0 reaches E1's fixpoint with 15 marks in two rounds, none of them contested by its own body.** One
`heroes check --apply --in-place` per root does the same (rounds, `cli/check.hero:166-175`), unrun over Rebel whole.

## Resumed again (the seat stopped by the API limit after 03:30; resumed 2026-12-11 07:01:51, `date`, load 1.38)

**Question 5, its class settled by a false name.** The ffi-pragmatist's report (`ffi-pragmatist.md:60-67`) found
the same cause giving a name that exists nowhere: a package function `read_via` told as `read.via`. Re-run here **on the
frozen runtime** (`.tmp/pristine/`, whose `runtime/` the binary takes first; the trunk's compiler), arm A's package plus
`read_via(s: Slot) -> i64` returning `value(s: s)`: `heroes run via.hero`, exit 134, `at <slots>/slot.hero:11:12, in
slot.value`, **`called from 0x10003377b, in read.via`**, `called from via.hero:6, in via.main`; and `mid.hero` the same
day, the same runtime, `called from 0x1000336c3, in h_1slotsslot_twice`. By the code (`calls.c:368-397`): the `1` is
taken for a thunk's marker, `rest` skips to `read_via`, the first `_` is taken for the module's end, and `read` is told
as a module. **So the class is `blocking` by the list's own words (*"a false message"*), measured, not my reading
alone**; any package function whose name holds `_` is misnamed in every abort that passes through it.

**Question 2, my reading changed by a count I did not take.** I proposed (W) on the ceiling: no compiler line, no
ABI change, nothing per call. The ffi-pragmatist counted what I only read statically: by `callgrind` on Linux arm64,
an acquire, read and close loop costs **+173 instructions an iteration at `-O2` (+14.2%) and +485 at `-O0` (+23.6%)
under (W)**, against **+9 (+0.7%) and +49 (+2.4%) under (T)** (`ffi-pragmatist.md:74-79`, carried, unrun here); the
entry grows from 88 bytes to 160 under (W), 96 under (T) (`:90-92`). My static count agrees in kind (118 instructions
in `hero_taken_frames`). And (W)'s *"no compiler line"* is true only while it names addresses: to print `leak.hero:4`
under `heroes run` it owes the channel record and about 30 lines of `cli/abort_calls.hero`, and it would carry the
speller defect of question 5. (T) costs about 15 emitter lines in `emit/heroes_call.hero:67-74` (beside the library's
`stop_place.around`) and about 20 of runtime, names the program's line in a binary run alone, and changes no ABI.
**So I adopt (T) and refuse (W) as the default**; my (W) prototype stands as the measure of what (W) would name
(`leak.hero:4` by `atos`) and of what it costs the runtime, and as the shape of an opt-in, should one ever be asked.

**Question 3, my route amended.** The ffi-pragmatist's 66 probes ran on **clang 18.1.3**, the floor I left unrun, and
on 19.1.7, 21.0.0 and 22.1.8, with identical verdicts (`ffi-pragmatist.md:139-142`, carried); they confirm the static
initialiser's six unsound acceptances I measured and add `R_AE` and `M_ROBJ`. They also show **my enumerator route
over-refuses**: `E_FDIV`, `(int)(1000.0 / 60)`, which C defines as 16 and a program's own module builds, is no integer
constant expression (`:150`, `:163`); I had named the class (*"a float-to-integer cast of a computed float"*) and called
it an over-refusal to keep. Their mending, a 6.3.1.4 range assertion with GNU folding allowed on that line alone,
judges 8 of 8 shapes on every clang (`:167-171`). **The route I adopt is theirs completed**: C2's slices, references
followed; an integer leaf as an enumerator; a float converted to an integer by the range assertion; a float leaf by its
static initialiser once its integer parts are judged. The veto on panel 244's route as written stands.

## Question 1: the census, finished

- **E1 over Rebel's 47 example roots, library marked** (`.tmp/marked/`, the 15 marks of the top-level packages;
  03:10:21 to 03:28:44, one process): 35 exit 0, 12 exit 1, **every refusal a `consumes_unwritten` in a nested
  package** (`sql/sqlite`'s `finalize` and `backup_finish` among them), **no `handle_used_after_end`**.
- **The 72 nested packages** (a second root, `zall2`, each bound `as` a unique name since `i18n/names` and
  `unicode/names` share theirs; 07:02:34 to 07:03:21): **5 more marks**, `close` (`fs/watch`), `disconnect` and
  `statement_close` (`sql/odbc`), `finalize` and `backup_finish` (`sql/sqlite`); round two exit 0. **Rebel 0.1.0's
  fixpoint under E1: 20 marks in 13 files, two rounds in each half, no mark contested by its body.** Rebel has 187
  packages by their `.ledger` files, 115 top-level and 72 nested.
- **The 12 roots again, library fully marked** (07:05:00 to 07:18:42, `xargs -P 2`): **12 of 12 exit 0**. So under
  E1, Rebel marked, **all 47 example roots are accepted**: E1 refuses no Rebel program once the migration is made.
- **S over the same 47 roots, today's library** (03:13:12 to 03:30:51, one process): **47 of 47 exit 0**. No Rebel
  example reads a handle after a helper ends it, so on Rebel's programs (S) refuses nothing and (M) nothing either:
  both close a class these programs do not hold, which is what a census of correct programs should read. The trunk
  read 34 of the 47 in its own census, all exit 0; that the other 13 are exit 0 under the trunk is an inference from
  S's 47 (S adds refusals to the trunk's walk and nothing else), not a run.
- **Unrun, said**: the golden trees under any route but the 1,745 files above, and every golden form; S1 and M as
  census routes (on today's tree M refuses nothing a mark does not name, and no tracked file outside `docs/panel/`
  writes `consumes` on a function's line, `git grep`, 0 lines; S1's refusals are a subset of S's by the code, since
  its summary walks one level of what S walks).

**Load and processes, said once**: the census held to two processes but at three moments: the instruction counts
(about 02:17 to 02:21) ran beside the two census runs, the all-of-Rebel checks of 02:40 to 03:08 beside the trunk's
run alone, and one `heroes run` at about 07:09 beside the twelve. The coordinator's message of about 07:15 read load
115 and 16 processes of my copy: at that moment two `heroes check` under one `xargs -P 2`, each with the clang
compiles of its extern groups, and two idle waiters; I started nothing after it.

## Verdicts, conditions, prediction

**Core or sugar, design.md §1.7 and Part 5.** Part 5's core is seven constructs, *"Only these need implementing in
the type checker *and* the lowering *and* the backend"* (`docs/design.md:3653-3663`). The `consumes` mark on a Heroes
`@` parameter decorates construct 2 in the checker alone: the lowering reads `"@consumes"` as `"@"`
(`ir/flatten.hero:648`, one condition), the emitter never sees it (`emit/types.hero:175`; every emitter reader of
`.consumes` is reached through `emit/extern_call.hero` alone, re-verified by its `use` lines), as with `lent`. **So
(M) adds no core construct**, and the agent file's veto for one does not arise. (S) adds no construct; it is the cost
§1.3 names, *"constructs whose meaning lives elsewhere"* (`docs/design.md:208-220`): under (S) a caller's line means
what a body two calls away says, which panel 177's R3 refused in so many words (*"its verdict would move with a
callee's body"*, `177-...md:148-152`).

- **Question 1: adopt (M), the mark required as route E1, with conditions; object to (S) and (S1); no veto.** (S1)
  misses `u3`. (S) refuses soundly what it refuses, but gives up R3's locality, cannot see through a function value
  (`fv1` exit 0), and costs more per check (+2.73% of the compiler's own check's instructions against E1's +1.42%);
  what it alone closes, a helper ending a record's field (`field.hero`), stays the run's under (M), and no Rebel
  program holds that shape (S refuses none of 47). Conditions: (1) the mark in `TypeArg` as built, a marked function
  fitting no `@`-only type and the reverse; (2) the missing mark an error only in a module the program may edit, its
  own and a `path` package's, never in a fetched placed tree; (3) `generic_runs.spelled` learns the mode (the false
  note) and `moved_errors.hero:48` says *"inside a helper whose `@` parameter is not marked `consumes`"*; (4) the walk
  runs wherever a mark stands (`any_marked`); (5) `moved_walk.hero` split under its ceiling; (6) Rebel's 20 marks in
  the landing's own commit, by `heroes check --apply --in-place`; (7) the census's unrun half (the goldens, the forms)
  at the landing's gate; (8) the ffi-pragmatist's: no `when` form for a Heroes function, a wrapper over a `when 0`
  release staying unmarked.
- **Question 2: adopt (T), refuse (W) as the default, (P) the conservative alternative.** Changed from my first
  reading by the ffi-pragmatist's dynamic counts (above). Compiler cost: about 15 lines in `emit/heroes_call.hero`
  beside `stop_place.around`, no ABI change; runtime about 20. Conditions: the bracket saved and restored around every
  call of the program into a package, a call through a value included (unpriced here); the coordinator's clock.
- **Question 3: veto panel 244's static-initialiser route on soundness (design.md §1.12); adopt the completed route.**
  Six values C leaves undefined accepted by it, measured here; none by C2's slices as enumerators plus the 6.3.1.4
  range assertion. About 130 lines in `cli/`, none elsewhere. Conditions: 2351's case, the reproducer, 2109's
  `folded.h` and `defined.h` as fetched cases, `PK_MINDIV` refused, `PK_OBJECT` and `E_FDIV` valued; the Windows leg.
- **Question 4: the reading confirmed** (the ffi-pragmatist measured the 4 KiB arm, 4,198,400 and 69,632); the head
  of `cbstack.c` a comment defect, `adjacent`.
- **Question 5: a defect, `blocking`** (a false name, measured), not R5 as ruled; one character class in five places
  and a `run` case with a package frame named `x_y`.

**Prediction (checkable at the landing commit of M-homed-issues that carries (M)):** run under the landed rule,
`heroes check --apply --in-place` over Rebel 0.1.0's roots writes **exactly 20** `consumes` marks, in **13** files
(the five named nested ones and the fifteen named above), and after it all **47** example roots check at exit 0. A
21st mark, a missed one of the 20, or a root refused for a read after a marked call falsifies the census above.

**What would change my verdicts.** On (1): a program the trunk accepts and a correct run allows that E1 refuses once
its packages are marked; or a shape (S) closes that Rebel or the goldens hold and (M) cannot express, found by the
unrun half. On (2): a case where (T) names a wrong line that (W) names right, short of a C jump the runtime did not
see. On (3): panel 244's static initialiser refusing `INT_MIN / -1` in a record under some word not passed here.

## What I did not do

No timing: the instruction counts are the kernel's counter, and the coordinator times. No commit, no GitHub, no
paid run, no credential printed, no file outside the repository's root (`TMPDIR` my copy's `.tmp/`). My copy holds,
uncommitted: the prototype in eleven `compiler/` modules and the new `check/moved_mark.hero`, (W) in
`runtime/parts/alloc.c`, `heroes-next` and `heroes-e1` (`git status --short`), and `.tmp/` (the pristine and marked
copies, every census table, every probe). In the frozen tree I wrote this file alone. Finished 2026-12-11
07:19:26 CET (`date`).
