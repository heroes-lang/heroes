# Panel 264, the compiler-engineer's report

Written 2026-11-28 from 18:53 (`date`), as the runs went. Brief: `docs/panel/264-briefs/compiler-engineer.md`, with
`00-shared.md` and `264-reports/critic-briefs.md`, read whole first.

**Ground**: `.claude/worktrees/264-compiler-engineer` at `90682b99d`, detached; the seed's compiler there (`clang`,
`real 23.27 user 19.69`, at a load of 20 to 27, not a duration) and stage 2 `heroes-next` from it; scratch
`.claude/worktrees/264-compiler-engineer-scratch/`. Each route is a copy of that tree's `runtime/` in the scratch,
named to the compiler by `HEROES_RUNTIME`; the tree's own `runtime/` is never edited. The diffs are beside this file,
`compiler-engineer-<route>.diff`. This Mac is arm64 Darwin; Linux arm64 is one container `264-compiler-engineer` of
`heroes-linux-arm64:latest`.

**How to read it**: the sections are numbered in the order the runs ended, so a later section can amend an
earlier one. The brief's items: 1, the shapes, §§ 1, 9; 2, the goldens a route refuses, §§ 15, 19, 20; 3, Q2, §§ 2,
10, 10a, 12, 13; 4, Q3, §§ 3, 3b, 3c, 3d; 5, Q4, § 4; 6, Q5, §§ 8, 9; 7, cost, §§ 7, 15a, 17. Routes nobody listed:
(a') § 6, (a'') § 11, (a4) § 14, R-d' § 15a, R-d'' § 17. A hole of today's runtime: § 5; a hole every route
keyed on callbacks leaves: § 17. The verdict and what I did not run are at the end.

## 0. What each route is in code (`compiler-engineer-<route>.diff`, against `90682b99d`'s `runtime/`)

Made by `264-compiler-engineer-scratch/mkroutes.py`, each edit an anchor asserted once; each copy passes `clang -std=gnu11
-Wall -Wextra -fsyntax-only` plain and under `-fsanitize=address,undefined` on this Mac, 0 warnings (run 18:57).

- **(a)**, 158 lines of diff, in `parts/sigentries.c` (781 lines at `90682b99d`), its Darwin twin `parts/rebind_entries.c`
  (749) and `parts/sigguard.c` (1138): `hero_sig_off_stack` parks (a new mark, 6) a handler a jump made inside its frames
  leaves for another stack where no save was seen, unless `hero_sig_back_into` says the landing is back into the
  interrupted call; `hero_sig_parked_off_alt` no longer asks `e->saved`; a new refusal, `HERO_SIGNAL_OFFSTACK`, whose
  words claim no save (*"where a save point this runtime cannot see ... may switch back into them"*), since PARKED's say
  one was made. `back_into` is today's function, one stack: (a) as lane sig4 wrote it, with no door followed.
- **R-d**, 80 lines: at the return of the handler through its wrapper (`hero_sig_wrapper`, `parts/siginstall.c`, 335;
  `hero_rebind_tramp`, Darwin), where no live entry carries the handler's own serial, stop the program through
  `hero_signal_stop` in words of its own (*"a signal handler of C's returned after this runtime had judged it left by a
  jump out of it ... so a function of the program may have run while the handler was still to run again"*). It is the
  critic's probe made an abort.
- **R-d with (a)**, 229 lines: both, unchanged.

## 1. The 2919 shapes, this Mac, plain, 3 runs each at `-O0` and at `-O2` (`mac-shapes.txt`, 18:59 to 19:03)

`as_0` to `as_3` are `held-2919/`'s four (F10: these are 2919's `as_N`, not panel 257's). Written here, in
`264-compiler-engineer-scratch/shapes/as-shapes.h` (the held header widened): **`as_4`** shape 1 with the save in a
`malloc`'d buffer; **`as_5`** shape 0 with the save in a `malloc`'d buffer; **`as_6`** shape 0 whose coroutine calls no
function of the program while the handler is away (a program in which nothing of Heroes runs inside a signal), then
`answer(9)` from `main` after. Controls: `c2705` (panel 257's `as_0`, the golden `fixedbugs-2705-...-runs`), `ck`
(`fixedbugs-2872-...-left-by-a-jump-runs`), `b2918` (`...-jumped-back-into-the-call-the-signal-interrupted-runs`),
`r2918` (`...-jumped-into-a-coroutine-is-refused`). Every cell below held 6 of 6 (3 at `-O0`, 3 at `-O2`): no level
differed.

| case | `90682b99d` | (a) | R-d | R-d with (a) |
|---|---|---|---|---|
| `as_0` | runs, `answer ran for 7`, exit 0 | refused **before** `answer`, ONSTACK's words | `answer ran for 7`, **then** R-d's abort, 134 | as (a) |
| `as_1` | runs, exit 0 | refused before, OFFSTACK's words | `answer` ran, then abort | as (a) |
| `as_2` | runs, exit 0 | refused before, OFFSTACK | ran, then abort | as (a) |
| `as_3` | refused before, INSIDE's words (F8) | refused before, ONSTACK's words | INSIDE's, as today | as (a) |
| `as_4` (heap save) | runs, exit 0 | refused before, OFFSTACK | ran, then abort | as (a) |
| `as_5` (heap save) | runs, exit 0 | refused before, ONSTACK | ran, then abort | as (a) |
| `as_6` (no Heroes inside) | runs, `after: 90` | runs | **refused**: R-d's abort before `after`, with no function run inside the signal | runs |
| `c2705` | runs, `as_0: 510` | **runs** | runs | runs |
| `ck` | runs (all its lines) | **refused** (OFFSTACK) | runs | refused |
| `b2918` | runs | runs | runs | runs |
| `r2918` | refused, ONSTACK | refused, ONSTACK | refused | refused |

Two findings beside the brief's question:

- **R-d refuses `as_6`, a program in which no function of the program ran while the handler was away**: R-d asks
  whether the runtime judged the handler left, never whether a Heroes function ran meanwhile, so a handler brought
  back by its own save after pure C is stopped at its return. (a) and today run it.
- **(a) as written does not refuse `c2705`**, against lane sig4's account (*"refuses ... `as_0`, 2705's"*). A probe
  (`rt-a-dbg`, a `write` in `hero_rebind_prune_to`, scratch only) read `off=1 oncor=1 saved=0` at the jump: **`back_into`
  answered true**, since 2705's coroutine stack is carved from the runner's frame, above the interrupted stack pointer
  on the thread's own stack, and `back_into` judges by one stack's addresses. So (a)'s exception reads a jump into a
  carved coroutine as a jump back into the interrupted call; whether 2919's hole stays open there is `as_7`, § 2.

## 2. Q2: does (a) keep R1's end-clause true? This Mac, plain, 6 runs each (3 at `-O0`, 3 at `-O2`; `mac-q2.txt`, 19:20 to 19:22)

Programs (`shapes/q2.h`, written here): **`wd_0`, `wd_1`**, a watchdog across a door: C calls the program's `spin`, which
runs on a stack of the runtime's (route (b'')); a one-shot `ITIMER_REAL` alarm lands in it and the handler, on the
interrupted stack (`wd_0`) or an alternate one (`wd_1`), `siglongjmp`s back into C's call on C's stack; C then calls
`after(5)`, which must run (-950 is right). **`un_0`, `un_1`**, a coroutine on a `malloc`'d stack entered by the program's
own assembly switch (no `makecontext`: the runtime was never handed it), raising a signal whose handler, on that stack
(`un_0`) or an alternate one (`un_1`), `siglongjmp`s back to the coroutine's save made just before the raise (back into
the interrupted call); the coroutine then calls `answer(6)`. **`as_7`**, 2919's shape 0 with the coroutine's stack carved
from the runner's own frame, above the interrupted call (2705's geometry).

| case | R1 says | `90682b99d` | (a) | R-d | R-d with (a) |
|---|---|---|---|---|---|
| `wd_0` | an end: must run | runs, -950 | **refused**, OFFSTACK's words | runs | refused |
| `wd_1` | an end: must run | runs, -950 | **refused**, OFFSTACK | runs | refused |
| `un_0` | an end (unless the runtime cannot tell) | refused, STANDING's words | refused, STANDING | refused, STANDING | refused, STANDING |
| `un_1` | an end | runs, 60 | **refused**, OFFSTACK | runs | refused |
| `as_7` | a jump into a coroutine: may | runs, `answer` inside | **runs, `answer` inside** | `answer` ran, then R-d's abort | `answer` ran, then R-d's abort |

So **(a) as lane sig4 stated it breaks R1's end-clause** on the two shapes F6 named and I could build here (a watchdog
across a door, own and alternate stack; a jump back into a stack the runtime never handed), each 6 of 6: the
handler's own `back_into` judges by one stack, and both landings are on another. **And (a) does not close 2919's class**:
`as_7` runs under it, 6 of 6, because the same `back_into` reads a landing on a coroutine carved above the interrupted
stack pointer as a landing back into the interrupted call (the probe of § 1, `off=1`). `un_0` is refused by every route,
today included: a handler whose own stack is unknown keeps its entry at any jump (`sigentries.c`'s *"a jump or an entry
this file cannot judge keeps every entry"*), a told refusal R1's *"unless this runtime cannot tell"* covers.

## 3. Q3, the run that decides by robustness: can today's runtime, route (b), be made to crash or corrupt?

**Yes.** Programs (`shapes/q3.h`, written here): 2919's shape 0 (a handler on the thread's own stack saves its point by
the program's own assembly, `siglongjmp`s into a coroutine, which calls the program's `answer`, then `as_restore`s the
handler, which returns into the code the signal interrupted) driven by an interval timer of CPU time, `ITIMER_PROF`
every 200 µs, instead of `raise`. `answer` builds and drops 64 small arrays. What the signal interrupts:
**`q3c`**, C's own `malloc` and `free` called from C, 3,000,000 blocks of 16 B to 4 KiB; **`q3h`**, a Heroes loop
building arrays, so the signal lands in Heroes code and in this runtime's allocator; **`q3p`**, a Heroes loop of
arithmetic alone, so it lands in Heroes code and never in an allocator. Each program checks its own counts (signals
fired, `answer`'s calls, handlers brought back, the loop's result). Each run bounded at 60 s and 64 KiB of output,
`nice -n 19`; `-O0`; this Mac; `mac-q3-base.txt`, from 19:23.

| program | plain, 40 runs | `--sanitize -O0`, 40 runs |
|---|---|---|
| `q3c` (signal in C's `malloc`) | 39 exit 0, checks true; **1 killed, SIGKILL**: the crash report (`~/Library/Logs/DiagnosticReports/base-O0-q3c-2026-11-28-192317.ips`) reads *"BUG IN CLIENT OF LIBPLATFORM: Trying to recursively lock an os_unfair_lock"*, its stack `mfm_alloc` ← `hero_malloc_raw` ← `hero_alloc_block` ← `hero_array_new` ← `hero_array_push_owned` ← **`h_q3c_answer`** ← `hero_cb_enter_s` ← `q_body` | 3 exit 0; **37 killed, SIGKILL**; the 25 crash reports written for them all read the same recursive lock, ASan's allocator's, every one with `h_q3c_answer` on the stack (`hero_array_push_owned` → `hero_array_decref` → ... → `wrap_free`) |
| `q3h` (signal in Heroes code and this runtime's allocator) | **40 stopped by panel 258's stop at the seen jump**, exit 134, *"a signal handler jumped out of the code it interrupted while that code was inside this runtime's allocator ..."* | (below) |
| `q3p` (signal in Heroes arithmetic) | 40 exit 0, checks true: 58,959 calls of `answer` inside a handler brought back, none corrupted | (below) |

So under (b) **a Heroes function crashes inside its own allocation**, the process killed with nothing said, 1 run in 40
plain and 37 in 40 under the sanitizer, whenever the signal it runs under interrupted C's allocator: the one place panel
258's stop and the allocator's bracket (`parts/alloc.c`, *"WHAT IT DOES NOT CLOSE, said: a handler that interrupts C's
own allocator inside a C call"*) do not reach. Where the signal lands in this runtime's allocator the stop fires at the
jump, 40 of 40 (the brief's question: it does). Where it lands in Heroes code outside any allocator, nothing was seen to
go wrong in 40 runs.

**What each route does with `q3c`** (`mac-batch2.txt`, from 19:27; 10 runs each, plain and `--sanitize -O0`): (a) and
R-d with (a), refused at the first signal before `answer` runs, ONSTACK's words, 10 of 10 each build; R-d, `answer`
ran once and R-d's abort followed, 10 of 10 each build. R-d's abort comes only after the function has run once inside
the signal, so it cannot prevent the crash above, only end the program after a run that survived it; how often the one
run does not survive is § 3b.

## 4. Q4: once or for good, and in which words? This Mac, 6 runs each (3 `-O0`, 3 `-O2`; `mac-batch2.txt`)

`q4` (`shapes/q4.h`, written here): `ck`'s shape (a handler on a coroutine's heap stack, saving nothing, leaves by
`siglongjmp` to the runner's save), then the runner goes on as a scheduler would: it runs a second coroutine on a fresh
stack to its end, frees the first coroutine's stack, runs a third to its end, and only then calls the program's
function five times (102 is right). **`90682b99d` and R-d: runs, 102, 6 of 6. (a) and R-d with (a): refused at that
first later callback, 6 of 6, in OFFSTACK's words**: the park outlives two coroutines run to their end and the first's
stack given back, since nothing but the handler's own end or a landing in its frames drops it (`sigentries.c` rule 5;
I read no event in (a) that does). So (a)'s refusal of `ck`'s thread is **for good**: a scheduler whose handler once
left a coroutine this way can never call the program again. The words of my build of (a) claim no save
(OFFSTACK, written for it); had (a) reused PARKED's, as lane sig4's account proposes (*"its words the true ones PARKED
already has (a save point made inside them that can switch back)"*), they would claim a save of `ck` and of `q4`,
which make none: defects 2705's and 2872's class. R-d's abort says *"may have run"*, true of every case it fires on,
and is told once, at the return.

(`c2918`, 2918's refused shape on a carved coroutine, crashed 18 of 18 with SIGSEGV under every route in this batch:
**my program's bug**, not a route's: `al_back = back` made mode 2 jump to a buffer never filled (`lldb`: `_longjmp`
faulting). Repaired in `shapes/c2918.h` and run again in § 5.)

## 5. A hole in today's runtime beside 2919, found by `as_7`'s geometry (`mac-batch3.txt`, from 19:28)

**`c2918`** (`shapes/c2918.h`): the golden `fixedbugs-2918-...-jumped-into-a-coroutine-is-refused`'s program with one
change, the coroutine's stack carved from the runner's own frame (2705's geometry) instead of `malloc`'d. Its handler
saves by `sigsetjmp` inside itself, **a save the runtime sees**, jumps into the coroutine, which calls `answer`, then
jumps back into the handler's save. No assembly. **At `90682b99d` it runs, `answer ran for 7`, `al_2: 70`, exit 0,
6 of 6 (`-O0` and `-O2`)**: the function runs while the handler is still to run again, the very class defect 2918
closed, reopened by where the coroutine's stack lies. The cause is the one § 1's probe read: `hero_sig_parked_off_alt`
asks `hero_sig_back_into`, which judges the landing on the thread's own stack above the interrupted stack pointer and
calls a carved coroutine the interrupted call. **(a) runs it too** (6 of 6), its exception being that same function;
R-d and R-d with (a) end it after `answer` ran (6 of 6); **(a') refuses it before `answer`, ONSTACK's words** (§ 6).
This is a `blocking` defect of `90682b99d` by its class (a wrong program accepted), not a ruling (unrun on `main`,
where 2918's repair has not landed: lane sig4 is unmerged); I file nothing (the brief forbids a GitHub write) and hand it to the coordinator.

## 6. A route nobody listed: (a'), (a) with its exception made true (`compiler-engineer-a2.diff`, 225 lines; with R-d, `compiler-engineer-a2d.diff`, 296)

What would have to be true for (a) to keep R1's ends and close 2919's class: its `back_into` must follow the door and
must not read a carved coroutine as the interrupted call. Built so (`mkroutes.py`'s `route_a2`, on top of (a)):
- `hero_cb_back_across` (`parts/cbstack.c`, 2475 lines at `90682b99d`; 13 lines, and a 4-line stub for the targets
  that do not switch): where the interrupted stack pointer lies on the runtime stack of the callback the thread runs
  (`hero_cb_current`), a landing on C's known stack at or above that callback's `c_sp` (the lowest byte C had in use
  when it called the program), or its outer callbacks' through their doors, is back into the interrupted call;
- `hero_sig_back_into` and its Darwin twin ask it first, and answer false where the landing lies on a coroutine's range
  (`makecontext`'s, live) that does not hold the interrupted stack pointer (3 lines each).

It reads a thread-local (`hero_cb_current`) inside the jump's hook, which `sigentries.c`'s own doc avoids for a thread
nothing claimed; on the claimed threads these programs run, measured below, it held; whether a delivery on an unclaimed
thread can reach it is read, not run. Compiles with 0 warnings, both platforms (`clang -Wall -Wextra -fsyntax-only`,
this Mac and Linux arm64, plain and ASan).

This Mac, 6 runs each, every route (3 at `-O0`, 3 at `-O2`; `mac-batch3.txt`, 19:28 to 19:31); every cell 6 of 6:

| case | `90682b99d` | (a) | **(a')** | **R-d with (a')** |
|---|---|---|---|---|
| `as_0` to `as_5`, `as_7` (2919) | 5 of 7 run | 6 of 7 refused before, `as_7` runs | **all 7 refused before `answer`** | all 7 refused before |
| `as_6` (no Heroes inside) | runs | runs | **runs** | **runs** (the entry is parked, not dropped, so R-d never fires) |
| `c2918` (§ 5's hole) | **runs** | **runs** | refused before | refused before |
| `wd_0`, `wd_1` (R1's end across a door) | run | **refused** | **run, -950** | **run** |
| `un_1` (R1's end on a never-handed stack) | runs | refused | refused | refused |
| `un_0` | refused | refused | refused | refused |
| `b2918` (R1's end, alternate stack) | runs | runs | runs | runs |
| `c2705`, `ck`, `q4` (R1: *may*) | run | `c2705` runs; `ck`, `q4` refused | **refused, all three** | refused |
| `r2918` | refused | refused | refused | refused |

So (a') is the first route here that refuses every 2919 shape **before** the function runs and keeps both of R1's ends
I could build across a door; its price is `un_1` (R1's *"unless this runtime cannot tell"*), and `ck`, `c2705`, `q4`,
which R1 classes *may* and which today's goldens pin as running (§ 7 counts them).

### 3b. R-d's cost, measured: the run it cannot save

`bin/d-O0-san-q3c` (R-d, `--sanitize -O0`), run 300 times by `many.sh` (`mac-rd-q3c.txt`, from 19:31): **295 ended in
R-d's abort after `answer` ran once; 5 were killed, SIGKILL, before R-d's abort was reached** (exit 137, nothing said).
No crash report was written for those five: the 25 reports the system kept for that binary's name are all R-d's own
SIGABRT, so their cause is **inferred**, not read, from today's identical kills, whose 25 reports each read the
recursive lock inside `h_q3c_answer` (§ 3). So R-d does not make (b)'s crash impossible: it lowers it from about 37
runs in 40 to about 5 in 300 here, by ending the program after the first function the parked handler let through, and
whatever that first function does to C's allocator happens before R-d can speak.

## 7. Cost: a handler's entry and exit with no jump, plain `-O2`, this Mac

`shapes/cost.hero`: a handler of C's that increments a counter and returns, raised three times; built `-O2` per route.
Counted by `264-compiler-engineer-scratch/count_handler.py` (panel 263's `count.py`, made to start at the wrapper and end
at the kernel's return): every instruction retired from `hero_rebind_tramp`'s first to `__sigreturn`'s first, by
function, the second and the third delivery (identical, each route). Instructions are counts, not a timing, so the
machine's load does not void them.

| route | total | the program's handler | the runtime's share | of which the route's own |
|---|---|---|---|---|
| `90682b99d` | 171 | 5 | 166 | |
| (a) | 171 | 5 | 166 | 0: (a) touches only the jump's path |
| R-d | 182 | 5 | 177 (+11, +6.6 %) | 12 in `hero_rebind_returned` (the scan of the record for the handler's own serial, one entry deep here) |
| R-d with (a') | 182 | 5 | 177 (+11) | 12, as R-d |

(a') costs nothing here for the same reason as (a). Linux arm64 (`hero_sig_wrapper`): see § 9.

## 8. Q5 on a real library: Boost.Context 1.92.0, this Mac

`shapes/bk.h` binds `make_fcontext` and `jump_fcontext` from `/opt/homebrew/lib/libboost_context.dylib` by their C++
linker names (`nm -gU`: `__ZN5boost7context6detail13jump_fcontextEPvS2_`, `...13make_fcontextEPvmPFvNS1_10transfer_tEE`),
`extern "bk.h" link "boost_context"`, built with `--library /opt/homebrew/lib`. The shape: a handler on the thread's own
stack switches by Boost's own assembly into a coroutine Boost made on a heap stack, which calls `answer` and switches
back into the handler; no jump of the setjmp family. **Every route, `90682b99d`, (a), R-d and R-d with (a'), refuses it
before `answer` runs, STANDING's words, exit 134, 3 of 3 each, `-O0`**: no event the runtime sees leaves the handler, so
its entry stands and R-d has nothing to judge. What I could not write in the time: a Boost shape with a **seen** jump as
well (the library's switch as the unseen save, a `siglongjmp` as the seen exit), which is where 2919's class would meet
Boost; every one I drew put a frame on a stack the runtime was never handed, where today's rule already keeps the entry
(`un_0`). Linux arm64 has no Boost.Context (F11): unrun there.

## 9. Linux arm64 (Q5's first half, and §§ 1, 2, 4, 5, 6 again)

Container `264-compiler-engineer` (`heroes-linux-arm64:latest`), the tree copied in (`tar`, no `.git`, no `build`), the
seed's compiler and stage 2 built there (`sources 02bfc8a6246bf181`, the same key as this Mac's), every route's runtime
copied in and compiled `-Wall -Wextra -fsyntax-only` with 0 warnings. The same 18 programs under six routes, 3 runs at
`-O0` and 3 at `-O2` each, every build and run under `nice -n 19` (`lx-shapes.txt`, from 18:32 UTC). **Every cell held
6 of 6.** Where it differs from this Mac:

- **`as_3` (2919's alternate-stack shape) runs at `90682b99d` in Linux arm64**, `answer ran for 7`, exit 0, where this
  Mac refuses it in INSIDE's words (F8 is Darwin's alone). (a) refuses it before (ONSTACK); R-d after `answer` ran.
- `c2918` (§ 5's hole) **runs at `90682b99d` in Linux arm64 too**, 6 of 6, and under (a); R-d ends it after.
- Everything else reads as on this Mac: (a) refuses `wd_0`, `wd_1`, `un_1`, `ck`, `q4` and lets `as_7`, `c2705`,
  `c2918` run; R-d lets every R1 end run and ends `as_0` to `as_5`, `as_7`, `c2918` after `answer` ran, refusing `as_6`;
  R-d with (a) takes (a)'s refusals and R-d's late ends.

**So Q5: R-d holds in Linux arm64** (`hero_sig_wrapper`'s return, every 2919 shape that runs ended there, `as_4`'s heap
save included, and `as_3` besides), with the same two faults as on this Mac: after the function, and `as_6`.
- **(a') and R-d with (a') read in Linux arm64 exactly as on this Mac**, cell for cell, 6 of 6 each (18:32 to 18:35
  UTC): every 2919 shape and `c2918` refused before `answer`; `as_6`, `b2918`, `wd_0`, `wd_1` run; `ck`, `c2705`, `q4`,
  `un_1` refused; `un_0` refused (STANDING), as by every route.

### 3c. Q3 in Linux arm64: today's runtime corrupts the heap

The same three programs, `90682b99d`'s runtime, `-O0`, 40 runs each, bounded at 60 s and 64 KiB, `nice -n 19` inside
the container (`lx-q3.txt`, from 18:35 UTC). **`q3c`, plain: 40 of 40 died.** 38 by SIGABRT, glibc's heap checks
catching a heap already corrupted (*"corrupted size vs. prev_size"* 9, *"malloc(): mismatching next->prev_size
(unsorted)"* 10, *"corrupted double-linked list"* 7, *"Fatal glibc error: malloc.c:4434 (_int_malloc): assertion
failed"* 4, *"malloc(): invalid size (unsorted)"* 3, *"malloc(): unsorted double linked list corrupted"* 2) or this
runtime's fault handler reading *"a null pointer was read through, at offset 0x2a, called from q3c.main"* 3; and **2 by
SIGSEGV with nothing said** (exit 139). glibc takes no recursive lock as Darwin's does, so the Heroes function's
allocation inside the interrupted `malloc` goes through and corrupts the arena: the memory corruption §1.12 names, in
plain builds, every run.

## 10. Q2 where `int_sp` reads 0: `hero_stack_regs`'s arms removed (this Mac, `-O0`, 3 runs each; `mac-noregs.txt`)

`noregs` in `mkroutes.py` turns each of `hero_stack_regs`'s four arms (`parts/stack.c`) into the fallback, so every
register it reads is 0, as on riscv64, loongarch64, 32-bit arm or FreeBSD (F6); stacked on each route. Every cell 3 of 3:

| case | `90682b99d`, no regs | (a), no regs | (a'), no regs | R-d, no regs |
|---|---|---|---|---|
| `b2918` (R1's end, alternate stack, a save seen) | **refused, PARKED** | refused, PARKED | refused, PARKED | refused, PARKED |
| `wd_0`, `wd_1` (R1's end across a door) | run | refused, OFFSTACK | **refused**, OFFSTACK | run |
| `un_1` | runs | refused | refused | runs |
| `ck` | runs | refused | refused | runs |
| `as_0`, `as_1` (2919) | **run** | refused before | refused before | `answer` ran, then R-d |
| `c2918` | refused, ONSTACK | refused | refused | refused |

So where `int_sp` is 0, **today's runtime already refuses `b2918`**, a jump R1 calls an end, since defect 2918's rule
asks `back_into`; (a) adds `wd_0`, `wd_1`, `un_1` and `ck` to it; **(a') loses its door there**, its
`hero_cb_back_across` keyed on the same stack pointer, so it reads as (a); R-d alone changes no R1 end on such a target.
2522's own alternate-stack `h1` (no save) was not in this set; by `b2918` and (a)'s rule it would be parked under (a) and
(a'), and run under today's runtime and R-d: **read, not run**.

Linux arm64, `--sanitize -O0` (`lx-q3-san.txt`, 18:38 to 18:41 UTC; a first pass bounded at 60 s, `lx-q3-first.txt`, was
stopped by me after 5 runs of `q3c` because its hangs cost a minute each, and its five read the same: 3 ASan checks, 1
hang, 1 clean), 20 runs each bounded at 10 s: **`q3c`, 19 of 20 died or hung**: 10 hung until the bound (exit 124,
nothing said, a deadlock inside the sanitizer's allocator), 9 ended in *"AddressSanitizer: CHECK failed:
asan_allocator.cpp:191 "((old)) == ((kAllocBegMagic))""* (the sanitizer finding its own allocator's records
overwritten), 1 clean. `q3p` 20 of 20 clean, checks true (43,076 calls); `q3h` 20 of 20 stopped by panel 258's stop.

**So Q3's answer, both platforms: yes.** Today's runtime lets a Heroes function run inside a handler its own assembly
save will bring back, and where that handler's signal interrupted C's allocator the function's own allocation kills
the process on this Mac (a recursive lock, SIGKILL, inside `h_q3c_answer`), corrupts glibc's heap in Linux arm64 (38
aborts on a corrupted arena and 2 SIGSEGV in 40 plain runs), or deadlocks the sanitizer's allocator. Panel 258's stop
covers the runtime's own allocator (40 of 40 on each platform) and nothing of C's. By §1.12, (b) is the form that can
be made to crash.

## 10a. 2522's `h1` where `int_sp` is 0 (this Mac, `-O0`, 2 runs each)

`fixedbugs-2522-a-callback-after-a-siglongjmp-out-of-a-handler-on-an-alternate-stack-shallow-first-runs`, copied as
`shapes/h1.hero`: **runs** at `90682b99d` with or without the registers, under (a), (a') with R-d, and R-d without the
registers; **refused under (a) and (a') without the registers**, OFFSTACK's words, 2 of 2 each. F6's prediction, run:
on a target where `int_sp` reads 0, (a) and (a') refuse the alternate-stack `siglongjmp` back to the caller's save that
every reader expects to run.

## 11. A second route nobody listed, measured: (a'') with R-d (`compiler-engineer-a3.diff`, 282 lines; `-a3d.diff`, 353)

What would have to be true for the critic's *"R-d with (a), (a) where the landing can be judged and R-d where it cannot"*
to keep every R1 end measured: (a') must say *cannot tell* rather than *not back into* where it cannot judge. Built so
(`route_a3`): `hero_sig_back3` and its Darwin twin answer 1 (back into), 0 (not) or -1 (cannot tell: no interrupted
stack pointer read, its stack unknown, or a door whose C stack is unknown, `hero_cb_back_across3`); a handler with no
save seen is parked only on 0; on -1 today's rule stands (the jump leaves it), and R-d is the backstop if a save the
runtime cannot see brings it back. A handler with a seen save keeps today's rule (parked unless 1). 0 warnings, both
platforms, plain and ASan.

This Mac (`mac-a3d.txt`), 6 runs each (3 `-O0`, 3 `-O2`), every cell 6 of 6; without the registers 2 runs `-O0`:

| case | (a'') with R-d | the same, `int_sp` 0 |
|---|---|---|
| `as_0` to `as_5`, `as_7` (2919) | **refused before `answer`** (ONSTACK or OFFSTACK) | `as_0`, `as_1`: `answer` ran, then R-d |
| `c2918` (§ 5's hole) | refused before | refused before |
| `as_6` (no Heroes inside) | **runs** | (not run) |
| `wd_0`, `wd_1`, `un_1`, `b2918`, `h1` (R1's ends) | **run, all five** | `wd_0`, `wd_1`, `un_1`, `h1` run; `b2918` refused, PARKED, as at `90682b99d` without registers |
| `ck`, `c2705`, `q4` (R1: *may*) | refused (OFFSTACK, ONSTACK, OFFSTACK) | `ck` runs |
| `un_0`, `r2918` | refused, as today | |

So **(a'') with R-d is the one route of seven measured here that refuses every 2919 shape and `c2918` before the
function runs where the runtime can tell, ends them after where it cannot, and runs every R1 end I could build**
(`b2918` without registers excepted, which `90682b99d` refuses too). Its price is the three programs R1 classes *may*:
`ck`, `c2705`, `q4` (and with them their goldens, § 12).

## 12. Route A's simulation (Linux arm64, `HERO_JMP_NO_DECODE` with `HERO_JMP_MAKE_IN_C`, `-O0`, 3 runs each; `lx-routeA.txt`)

| case | `90682b99d` | (a) | (a') | R-d |
|---|---|---|---|---|
| `as_0`, `as_1`, `as_4` | run | refused before | refused before | `answer` ran, then R-d |
| `as_7`, `c2918` | run | **run** | refused before | `answer` ran, then R-d |
| `wd_0`, `wd_1` | run | refused | **refused** (the door is not followed under route A: read, not run, why) | run |
| `un_1` | runs | refused | refused | runs |
| `b2918` | runs | runs | runs | runs |
| `ck`, `q4` | run | refused | refused | run |
| `c2705` | runs | runs | refused | runs |
| `r2918` | refused | refused | refused | refused |

Under route A (a) breaks R1's end across the door as it does under route C, and (a') does too; (a'') under route A is
in `lx-a3d.txt` (§ 13). R-d's late end holds under route A on every 2919 shape run.

### 3d. R-d in Linux arm64, sanitized `q3c`, 300 runs (`lx-rd-q3c.txt`)

**290 ended in R-d's abort after `answer` ran once; 10 hung until the 10 s bound** (exit 124, nothing said: the
sanitizer's allocator deadlocked inside that one `answer`, before R-d's abort could be reached). As on this Mac (5 of
300 killed), R-d ends the program after the harm, never before it.

## 13. (a'') with R-d in Linux arm64, and under route A's simulation (`lx-a3d.txt`, 18:45 to 18:47 UTC)

Route C (the decode, Linux arm64's own): **cell for cell as on this Mac**, 6 of 6 each: every 2919 shape and `c2918`
refused before `answer`; `as_6`, `wd_0`, `wd_1`, `un_1`, `b2918`, `h1` run; `ck`, `c2705`, `q4` refused; `un_0`,
`r2918` refused. Without the registers (2 runs each, `-O0`): `as_0`, `as_1` `answer` ran then R-d; `wd_0`, `wd_1`,
`un_1`, `h1`, `ck` run; `b2918` PARKED and `c2918` refused, as at `90682b99d` without registers.

**Under route A's simulation (2 runs each, `-O0`) (a'') refuses `wd_0` and `wd_1`**, OFFSTACK's words, while `as_0`,
`as_1`, `c2918`, `ck` are refused before and `un_1`, `b2918`, `h1` run. So on glibc's other architectures, where
contexts fall to route A, (a'') breaks R1's end across a door as (a) and (a') do. Why, read and not run: route A's
target is a bound, *"a frame just below the target's stack pointer"* (`sigentries.c`'s doc), which can lie below the
callback entry's `c_sp`; answering *cannot tell* (-1) wherever the target is route A's bound would put it with route
C, a change I have not built.

## 14. What the family found first, and (a4), the repair it asked for

The family's first filter under R-d with (a') (`fam/mac-a2d-fixedbugs-27.log`, this Mac, the run form's four builds,
from 19:40): **92 passed, 3 failed**, each refused at `-O0` before its function: `fixedbugs-2702-a-handler-jumps-into-a-
coroutine-on-the-own-stack-which-calls-the-function-runs` and `fixedbugs-2705-a-siglongjmp-out-of-a-handler-into-a-live-
coroutine-runs` (ONSTACK's words; R1: *may*), and **`fixedbugs-2745-a-nested-handler-jumps-to-the-runners-buffer-on-an-
alternate-stack-runs`** (OFFSTACK's words): *"the inner of two nested handlers jumps to a buffer the runner saved before
either began: both handlers are left"*, an end by R1's words, since the inner signal interrupted the outer handler's
call and with it the call the outer signal interrupted. (a') judged the inner handler against its own interrupted stack
pointer alone (the outer handler's, on the alternate stack). I stopped that run there (its later filters are the old
route's) and wrote **(a4)** (`mkroutes.py`'s `route_a4`, on (a'')): a landing back into a call any older standing
handler's signal interrupted is back into the inner's too; 14 lines in each `back3`. `compiler-engineer-a4.diff` and
`-a4d.diff` are beside this file.

This Mac, R-d with (a4), 6 runs each (3 `-O0`, 3 `-O2`; `mac-a4d.txt`): every cell as R-d with (a'') in § 11, 6 of 6;
and `n2745` (the 2745 golden's program): **runs** under `90682b99d` and R-d with (a4), refused under R-d with (a''),
2 of 2 each at `-O0`. The family under R-d with (a4), (a), R-d and R-d with (a) followed on this Mac from 19:56
(`fam-mac.txt`), § 15.

Linux arm64, R-d with (a4) (`lx-a4d.txt`, from 18:57 UTC): every cell as this Mac, 6 of 6 (`n2745` included: runs);
without the registers as (a'') was (§ 13), `n2745` running; under route A's simulation `wd_0` and `wd_1` still refused
(§ 13's reason), `n2745`, `un_1`, `b2918`, `h1` run, every 2919 shape and `c2918` refused before.

**R-d's residue under (a4)**: where (a4) cannot tell and falls back to today's rule, R-d is what refuses, and it
refuses after a function ran or, as `as_6` shows, where none did: `as_6` under R-d with (a4) **without the registers**,
this Mac, 2 of 2 at `-O0`, ends in R-d's abort before `after`, a program that ran nothing of Heroes inside the signal.
Neither 257's sentence nor R1 says a program may abort at a handler's return when no callback was called: R-d in any
form needs words of its own (the spec-warden's), or a narrowing to *"a callback was let through since the handler was
judged left"*, which I have not built (it would add one count per callback let through).

## 15a. R-d', R-d narrowed to a callback let through (`compiler-engineer-a4dp.diff`)

Built (`mkroutes.py`'s `route_dp`): the thread's record counts the callbacks its question lets through
(`let_through`, +1 in `hero_callback_asked`), the wrapper reads the count before the handler and R-d fires at the return
only where the entry is gone **and** the count moved. This Mac, `-O0`, 2 runs each: R-d' alone ends `as_0`, `as_1`,
`as_4`, `as_7`, `c2918` after `answer` ran, and **runs `as_6`** (no callback, no refusal), `ck`, `wd_0`; R-d' with (a4)
**without the registers** runs `as_6`, `ck`, `wd_0`, ends `as_0`, `as_1`, `as_4`, `as_7` after, refuses `c2918` before.
So the narrowing removes R-d's one refusal of a program that ran nothing of Heroes inside a signal; it keeps R-d's
timing (after the function).

**Cost, plain `-O2`, this Mac, counted by lldb**: a handler's entry and exit with no jump, `90682b99d` 171, R-d with
(a4) 182 (+11), **R-d' with (a4) 176 (+5)**; one callback C calls (`shapes/cbcost.hero`, panel 263's `count.py`
unchanged, the third call), `90682b99d` 486, R-d with (a4) 486, **R-d' with (a4) 488 (+2)**.

**The same count in Linux arm64** (lldb 22 inside the container, panel 263's `count.py` unchanged, `count
hero_sig_wrapper 2`: the wrapper's first instruction to its return into the kernel's restorer, the second delivery):
`90682b99d` 197 (the handler's own 5 included), R-d 208 (+11, `hero_sig_returned` 12), R-d with (a4) 208, R-d' with
(a4) 197 (+0 measured).

## 15. Item 2: what each route refuses that runs today, the run form (four builds a case: `-O0`, `-O2`, `--sanitize`, `--sanitize -O0`)

The harness built once with `90682b99d`'s own runtime (`harness-bin-mac`), each route named to the compiler by
`HEROES_RUNTIME`, one filter at a time: `fixedbugs-27` (95 cases), `fixedbugs-28` (49: 2848, 2850, 2851, 2868, 2870 to
2873, and every other 28xx), `fixedbugs-29` (12), `fixedbugs-2522` (25), `fixedbugs-2494` (15), `unwind` (9),
`a-watchdog` (2), `a-coroutine-that-yields` (2): 209 cases (`fam/mac-<route>-<filter>.log`, `family.sh`). A case
expected to exit 0 must write nothing on stderr, so a refusal or R-d's abort on a correct program is a FAIL.

**R-d with (a4), this Mac, from 19:56 to 20:26: 193 passed, 16 failed.** No line of R-d's abort in any log
(`grep -c 'returned after this runtime had judged'`: 0 in all eight), so every route flip is (a4)'s refusal, at the
first build, `-O0`, before the function, ONSTACK's words but `ck`'s (OFFSTACK):

- the 13 of F4's 26 a handler's jump lands in: `fixedbugs-2702-a-handler-jumps-into-a-coroutine-on-the-own-stack-which-
  calls-the-function-runs`, `fixedbugs-2705-a-siglongjmp-out-of-a-handler-into-a-live-coroutine-runs`,
  `fixedbugs-2850-a-handler-jumps-into-a-coroutine-a-uc-link-started-on-the-heap-runs`, `...-on-the-runners-frame-runs`,
  `fixedbugs-2850-a-handler-jumps-into-a-coroutine-made-after-the-uc-link-naming-it-runs`, `fixedbugs-2850-a-handler-
  jumps-into-the-third-coroutine-of-a-chain-of-uc-links-runs`, `fixedbugs-2851-a-handler-jumps-into-a-coroutine-that-
  yielded-unseen-saving-into-its-heap-context-runs`, `...-its-static-context-runs`, `fixedbugs-2868-a-handler-saving-
  nothing-jumps-into-a-coroutine-that-yielded-unseen-into-another-context-runs`, `fixedbugs-2872-a-handler-on-a-
  coroutines-stack-left-by-a-jump-runs` (`ck`), `fixedbugs-2872-a-handler-on-the-own-stack-saving-nothing-left-by-a-jump-
  onto-a-coroutine-on-the-heap-runs`, `fixedbugs-a-coroutine-that-yields-by-saving-into-another-context-on-the-heap-runs`,
  `...-on-the-own-stack-runs`;
- 2 beside F4's list: `fixedbugs-2848-a-handler-jumps-into-a-coroutine-setcontext-started-on-the-heap-runs` and
  `...-on-the-runners-frame-runs`;
- 1 known red, not the route's: `fixedbugs-2873-a-watchdog-jumping-out-of-the-allocator-is-stopped-in-words-naming-the-
  jump` at `--sanitize -O0`, *"ERROR: starting fiber switch while in fiber switch"*, `d-lane-sig4-2`'s words (Q6).

Every one of the 15 is a jump R1 classes *may* (*"a jump into a coroutine the signal did not interrupt"*, or `ck`'s
*"not back into the interrupted call"*); none is an R1 end. The 13 F4 names that stay running: the other nine 2702
rows, 2850's and 2851's `...-a-siglongjmp-out-of-a-handler-onto-frames-that-reuse-...-ended-stack-runs`, and 2868's two
`...-run-to-its-end-then-a-handler-that-saved-inside-itself-jumps-back-onto-...` rows.

## 17. A hole every callback-keyed route leaves: the program's own code, by a return (`as_8`)

What would have to be true for 2919's class to reach Heroes code with no callback: that C returns into the program
while the handler is away. **`as_8`** (`shapes/as-shapes8.h`, `as8.hero`): shape 1 (a handler on a coroutine's heap
stack saves by assembly and jumps to the runner's save), but the runner **returns to the program**, whose own code
builds 1,000 arrays while the handler is still to run again; the program then calls `as8_back`, which brings the
handler back. This Mac, `-O0`, 2 runs each: **runs, exit 0, at `90682b99d`, under (a), under R-d with (a4) and under
R-d' with (a4)**; R-d alone ends it after (its entry was dropped); (a4) parks the handler and refuses at the next
callback, and there is none. So the class is wider than callbacks, and **no route here refuses it before**; a route
that did would ask at every return from C into the program, which I have not built or priced.

**R-d'' with (a4)** (`compiler-engineer-a4dx.diff`, `route_dx`): R-d firing also where the handler's entry still stands
parked with no save seen (marks 3, 4, 6, `saved` 0), since its return then proves an unseen save brought it back. This
Mac, 2 runs each at `-O0`: **ends `as_8` after**, and refuses `as_6` (no Heroes code inside) as R-d did; every other
shape as R-d with (a4). So at the wrapper `as_6` and `as_8` cannot be told apart without counting the program's
resumptions: R-d' runs both, R-d'' ends both. By §1.12's rank the one that can be made to crash decides: R-d''.

**R-d'' with (a4)'s cost, counted the same way**: a handler's entry and exit with no jump, plain `-O2`, **189 on this
Mac** (`90682b99d` 171: +18, of which `hero_rebind_returned` 20) and **216 in Linux arm64** (197: +19,
`hero_sig_returned` 20); one callback C calls, this Mac, **486**, as `90682b99d` (+0).

## 19. Item 2 continued: (a) in the run form, this Mac (`fam/mac-a-*.log`, 20:26 to 20:58)

**(a): 202 passed, 7 failed** of the same 209, every failure at `-O0`, the first build:

- **`fixedbugs-2745-a-nested-handler-jumps-to-the-runners-buffer-on-an-alternate-stack-runs`**, refused (OFFSTACK):
  an R1 **end** (both handlers left by a jump back into the call the outer signal interrupted);
- **`a-watchdog-jumping-out-of-the-allocator-is-stopped-at-the-jump`**: expected panel 258's stop at the jump, *"a
  signal handler jumped out of the code it interrupted while that code was inside this runtime's allocator ..."*; under
  (a) the door watchdog's jump parks the handler, so the jump no longer leaves every handler, the stop at the jump is
  never asked (`hero_signal_jump_checked` runs only then), and the next callback is refused in OFFSTACK's words, which
  name a jump off a stack and not the allocator the program was inside: **a true cause replaced by another**;
- five R1 *may* goldens: `fixedbugs-2848-a-handler-jumps-into-a-coroutine-setcontext-started-on-the-heap-runs`,
  `fixedbugs-2850-a-handler-jumps-into-a-coroutine-a-uc-link-started-on-the-heap-runs`, `fixedbugs-2872-a-handler-on-a-
  coroutines-stack-left-by-a-jump-runs` (`ck`), `fixedbugs-2872-a-handler-on-the-own-stack-saving-nothing-left-by-a-jump-
  onto-a-coroutine-on-the-heap-runs`, `fixedbugs-a-coroutine-that-yields-by-saving-into-another-context-on-the-heap-runs`.

(a) leaves running every *may* golden whose coroutine stack is carved from the runner's frame or the thread's own
(2702's, 2705, 2848's and 2850's `...-on-the-runners-frame-runs`, 2851's, the own-stack *yields* row): the same
`back_into` that lets `as_7` and `c2918` run. `fixedbugs-2873-...-at-the-jump` at `--sanitize -O0` passed in this run
(it failed once in R-d with (a4)'s: `d-lane-sig4-2`'s flake, Q6). R-d with (a4) passes both of (a)'s worst two:
`2745`'s golden and the watchdog's stop at the jump (§ 15, `a-watchdog` 2 passed).

## 20. Item 2 in Linux arm64: R-d'' with (a4) (`fam/lx-a4dx-*.log` in the container, copied beside, 20:00 to 20:17 UTC)

The harness built in the container with `90682b99d`'s runtime (`harness-bin-lx`), the same filters and the two that
hold the four signal-naming `coroutine` cases outside `fixedbugs-2xxx` (`handlers-left-by-a-jump-on-two-stacks`, 2;
`coroutines-on-carved-stacks-made-by-a-makecontext-dlsym`, 4): **215 cases, 200 passed, 15 failed: the same 15 names
as R-d with (a4) on this Mac** (§ 15), every one refused at `-O0` before its function in ONSTACK's or OFFSTACK's words,
and **R-d'''s abort in none** (`grep -c 'returned after this runtime had judged'`: 0 in all ten logs). The 2873 flake
did not show in this run. `2745`'s golden, the door watchdog's stop at the jump, every 2522 row, every 2494 row and
every `unwind` row pass.

**R-d alone, this Mac** (`fam/mac-d-*.log`, 21:00 to 21:23): **209 passed, 0 failed**, R-d's abort in no log: R-d
flips no golden of the family (the critic's probe's reading, § 6 of `critic-briefs.md`, held as an abort).

**(a) in Linux arm64** (`fam/lx-a-*.log`, 20:17 to 20:32 UTC): **215 cases, 208 passed, 7 failed, the same seven as
this Mac** (§ 19): `fixedbugs-2745-...-nested-handler-...-runs` (an R1 end), `a-watchdog-jumping-out-of-the-allocator-
is-stopped-at-the-jump` (panel 258's words replaced by OFFSTACK's), and the five *may* goldens on heap coroutines; the
six cases of the two extra filters pass.

**R-d'' with (a4), this Mac** (`fam/mac-a4dx-*.log`, 21:21 to 21:47, the ten filters): **215 cases, 200 passed, 15
failed, the same 15 names as Linux arm64's** (§ 20), R-d'''s abort in none of the ten logs. So on both arm64 platforms
the recommended route's whole cost in the family is those 15 goldens, every one a jump R1 classes *may*.

**R-d with (a), this Mac** (`fam/mac-ad-*.log`, 21:26 to 21:49): **202 passed, 7 failed, (a)'s seven exactly**, R-d's
abort in none: R-d adds no refusal to (a) in the family, and (a)'s two worst (2745's R1 end, the watchdog's stop)
stand.

**R-d alone in Linux arm64** (`fam/lx-d-*.log`, 20:32 to 20:50 UTC): **214 passed, 1 failed**, R-d's abort in none:
`a-watchdog-jumping-out-of-the-allocator-is-stopped-at-the-jump` at `--sanitize -O0`, refused in STANDING's words
instead of the allocator's stop. **Not R-d's**, by a run: the same filter three times more under `90682b99d`'s runtime
and three under R-d (`wd-check-*.log`, 20:50 UTC): `90682b99d` itself failed that golden once in three (at `-O0`; its
words lost, my loop overwrote the log) and R-d passed it three times; `fixedbugs-2873-...-in-words-naming-the-jump`
failed twice in three at `--sanitize` under R-d (`d-lane-sig4-2`'s flake, Q6). So the watchdog golden is a red of
`90682b99d` itself in Linux arm64, about one run in three here; that it is `d-lane-sig4-3`'s class (a watchdog refused
as a handler not seen to end) is read from the words, not run.

**The six cases of the two extra filters on this Mac** (`fam-mac-extra.txt`, 21:49 to 21:52): R-d with (a4), (a), R-d
and R-d with (a), 6 passed, 0 failed each. So this Mac's 215 read: R-d'' with (a4) 200 and 15; R-d with (a4) 199 and 16
(the 2873 flake its sixteenth); (a) 208 and 7; R-d 215 and 0; R-d with (a) 208 and 7.

**R-d with (a) in Linux arm64: void past its first filter, by a full disk.** `fixedbugs-27` read 94 passed and 1 failed
(`2745`'s golden, as on this Mac); from `fixedbugs-28` on, 8 cases *"did not build (exit 2)"*: the Docker machine's
disk stood at **98 %, 1.2 GB free of 59 GB** (`df -h /` in the container, 21:59), my container's build cache 7.7 GB of
it. I stopped the run, removed the cache (84 %, 9.2 GB free after) and the container, and did not run it again. What
stands for that route in Linux: (a)'s seven and R-d's none, each measured whole, and R-d with (a)'s whole run on this
Mac, (a)'s seven exactly. **If another session's container wrote to that disk between about 21:50 and 22:00, it may have
met the same full disk** (sg5 and sgd were up): said here so its reds are read with this in view.

The Linux logs are in `264-compiler-engineer-scratch/lx-logs/` (copied out before the container was removed).

## 18. The verdict

- `verdict`: **object** to (a) as lane sig4 stated it and as the sitting adopted it provisionally; **no veto**: no
  route adds a construct the checker, the lowering and the emitter must handle (every line is under `runtime/parts/`,
  none under `selfhost/`), and none breaches the ceiling by itself. The route my runs admit as the most robust is
  **R-d'' with (a4)** (`compiler-engineer-a4dx.diff`), with its two known costs said (§§ 15, 17).
- `section`: design.md §1.12 (*"where two admissible forms disagree and one of them can be made to crash, the other
  wins"*) orders the routes; §1.1 (*"simplicity ... sets the ceiling"*) prices them.
- `implementation_cost`: no line under `selfhost/`. (a): +31 -6 in `runtime/parts/sigentries.c` (781 lines at
  `90682b99d`), `rebind_entries.c` (749), `sigguard.c` (1138). R-d: +31 in those three and `siginstall.c` (335).
  R-d'' with (a4): +186 -14 in those four and `cbstack.c` (2475), a prototype carrying (a')'s superseded pieces (about
  30 lines a clean version drops). The machinery they land in is already 7,418 lines (`wc -l runtime/parts/sig*.c
  rebind*.c`), near twice Pascal-P4's whole compiler; the recommended route adds about 2.5 % to it. Per handler with no
  jump, plain `-O2`: +18 instructions on 171 on this Mac, +19 on 197 in Linux arm64; per callback, 0 (§§ 7, 17).
- `needed_for_self_hosting`: no (Principle 0): the compiler binds no `sigaction` (`grep -rn sigaction selfhost` finds
  test strings only).
- `argument`: (a) as stated is too wide and too narrow, on both platforms: it refuses R1's own ends (a watchdog
  jumping back across a door, a jump back into a never-handed stack) and runs 2919's class on a carved coroutine
  (`as_7`), and 2918's (`c2918`), which today's runtime runs too. Today's runtime crashes or corrupts under a timer:
  37 of 40 killed sanitized here, 40 of 40 dead in Linux arm64. R-d alone ends every shape only after the function ran
  (5 of 300 killed, 10 of 300 hung first). R-d'' with (a4) refuses every callback shape before the function wherever the runtime
  can tell, keeps every R1 end measured, and pays 15 *may* goldens, the same on both arm64 legs.
- `prediction`: at M-rebel-library's close, a golden of `c2918`'s program (2918's refused shape on a coroutine carved
  from the runner's frame) reads exit 0 under any runtime whose `hero_sig_back_into` judges one stack's addresses
  (`90682b99d`, (a)) and exit 134 before `answer ran` under (a4); and the run form over these 215 cases under R-d''
  with (a4) reads 200 passed on every arm64 leg, the 15 names of § 15 its only failures (the `d-lane-sig4-2` flake
  aside).
- `condition`: a run of R-d'' with (a4) refusing, in the run form or a shape, a program R1 calls an end on a target the
  CI runs (route A's door excepted, § 13); or R-d alone shown never overtaken by the harm (Q3 read 5 of 300 and 10 of
  300 overtaken); or a route that refuses `as_8` before the program's code runs at a price the ceiling admits.

## What I ran, and what I did not

**Ran** (every output in `.claude/worktrees/264-compiler-engineer-scratch/`, named where used; this Mac's crash reports
in `~/Library/Logs/DiagnosticReports/`, read only): my worktree at `90682b99d`, the seed's compiler and stage 2 there
and in the container (`sources 02bfc8a6246bf181` both); route copies of the runtime made by `mkroutes.py` ((a), R-d,
R-d with (a), (a'), (a''), (a4), R-d', R-d'', each alone or combined as named, with and without `hero_stack_regs`'s arms
and under route A's simulation where named), each compiled `-Wall -Wextra` with 0 warnings on both platforms, plain
and ASan; the 2919 shapes, `as_4` to `as_8`, `c2918`, `q4`, `wd_0`, `wd_1`, `un_0`, `un_1`, `h1`, `n2745` and the four
controls, `-O0` and `-O2`, this Mac and Linux arm64, 2 to 6 runs a cell; Q3's three programs 40 runs plain and 40 (this
Mac) or 20 (Linux) sanitized each, R-d's sanitized `q3c` 300 runs on each platform, every run bounded in time and
output; the Boost.Context shape on this Mac; instruction counts by lldb on both platforms; the run form over 215 cases
of the signal family under five routes on this Mac and three in Linux arm64, a fourth void past its first filter
(§§ 15, 19, 20). Every build and run under `nice -n 19` from 19:03, as the coordinator asked; one heavy run at a time
until 21:00 but three small shape batches, run beside a sanitized run hung on its bound (19:38) or a family run (19:45,
19:56); three side by side after 21:00, the load then 9 to 15; no timing claimed.

**Not run**: Darwin x86-64 and Linux x86-64 (no Rosetta here, F12; the CI's legs); Windows; the Boost shape with a seen
jump as well as the library's switch (§ 8); R-c (key the park on what the signal interrupted); a route-A-aware (a4)
answering *cannot tell* on route A's bound (§ 13); a route refusing `as_8` before the program's code runs (a question at
every return from C: § 17); the family's `coroutine` cases outside `fixedbugs-2xxx` but the four that name a signal (34
cases: none names `sigaction`, `signal`, `raise`, a timer or a kill, by `grep` of each case and its headers, so no route's
code is reached: read, not run); `main`'s runtime as a second column (every comparison is against `90682b99d`); the
census; the llm-ergonomist's blind reading (not convened). I committed, pushed, filed and merged nothing. Outside the
repository: the container (removed), and the crash reports macOS's reporter wrote itself for my crashing programs in
`~/Library/Logs/DiagnosticReports/` (`base-O0-q3c-*`, `base-O0-san-q3c-*`, `d-O0-san-q3c-*`, `base-O0-q3h-*` and the
like), left in place: deleting them is the author's to ask.
