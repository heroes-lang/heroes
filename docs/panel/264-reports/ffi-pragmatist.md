# Panel 264, the ffi-pragmatist's report

Written 2026-11-28 from 23:28 (`date`), as the runs went. Brief: `docs/panel/264-briefs/ffi-pragmatist.md`, with
`00-shared.md`, `264-reports/critic-briefs.md` and `264-reports/compiler-engineer.md`, read whole first; charter
`.claude/agents/ffi-pragmatist.md`.

**Ground**: `.claude/worktrees/264-ffi-pragmatist` at `90682b99d`, detached; the seed's compiler there (`clang`, `real
11.74 user 11.18`) and stage 2 `heroes-next` from it (`real 143.60 user 107.94`, at a load of 2 to 3, not a duration),
**`sources 02bfc8a6246bf181`**, the key every seat's stage 2 names. Scratch `.claude/worktrees/264-ffi-pragmatist-scratch/`.
Each route is a copy of my tree's `runtime/` in the scratch, the compiler-engineer's diffs applied by `patch -p1`, and
`diff -rq` against that seat's own route folders reads **identical** for `rt-a4dx` (R-d'' with (a4), the recommended
route), `rt-a` ((a) as lane sig4 stated it) and `rt-a4dp` (R-d' with (a4)); `rt-base` is `90682b99d`'s runtime
unchanged. Each named to the compiler by `HEROES_RUNTIME`. My programs and headers:
`docs/panel/264-reports/programs/ffi-pragmatist/`.

(The sections follow, in the order the runs ended.)

## 1. The binding: what a Heroes program needs to bind Boost.Context, and whether clang accepts it (23:35 to 23:45)

**Boost.Context publishes no C header.** `jump_fcontext`, `make_fcontext` and `ontop_fcontext` are declared in the C++
header `/opt/homebrew/include/boost/context/detail/fcontext.hpp` (lines 23 to 34, inside `namespace
boost::context::detail`), and the dylib exports them C++-mangled: `nm -gU /opt/homebrew/lib/libboost_context.dylib`
prints `__ZN5boost7context6detail13jump_fcontextEPvS2_`, `...13make_fcontextEPvmPFvNS1_10transfer_tEE`,
`...14ontop_fcontextEPvS2_PFNS1_10transfer_tES3_E`, each a one-instruction branch (`otool -tV`: `b _jump_fcontext`)
to the library's own assembly, 28 instructions for `jump_fcontext` (`sub sp, sp, #0xb0`, the callee-saved registers and
the return address stored on the current stack, `mov sp, x0`, the target's loaded, `ret x4`). A Heroes `extern` group
names a header clang compiles as C, so **the binding is a door**: `programs/ffi-pragmatist/bkdoor.h`, 128 lines, 88 of
C that are not comment or blank (`awk` count), which name the three functions by their linker names (`__asm__` labels), the `transfer_t` struct, a stack made as
Boost's `protected_fixedsize_stack` makes one (mapped, a guard page), and `bk_switch`, which brackets the raw jump
with `__sanitizer_start_switch_fiber`/`__sanitizer_finish_switch_fiber` under AddressSanitizer, as Boost's own
`continuation` does under `BOOST_USE_ASAN`.

**What `importc`-style verification reaches, and what it does not.** The Heroes build checks the program's `extern`
declarations against `bkshapes.h` (it refused my first header, `error[ffi_header_refused]`, *"implicit conversion
loses integer precision: 'long' to '__darwin_suseconds_t'"* at `it.it_interval.tv_usec = usec`: Darwin's
`suseconds_t` is `int`; repaired with a cast). It never reads the C++ header, so **the door's agreement with Boost is
outside the thesis's net**. I closed that with `programs/ffi-pragmatist/bkdoor_check.cpp`, compiled by clang++ (Apple
clang 21.0.0) against the real `fcontext.hpp`: `fcontext_t` the same type, `transfer_t`'s size, alignment, field
offsets and field types the same, trivially copyable and standard-layout, and each door function's type **derived
from the real declaration** (a template reading `transfer_t` as the door's struct) and compared. Runs:

| check | result |
|---|---|
| `clang++ -std=c++17 -Wall -Wextra -c bkdoor_check.cpp` against the real header | **accepted**, 0 warnings |
| `nm -u` of that object against `nm -u` of `bkdoor_refs.c` (the door's own references, compiled as C) | **the same three linker names** (`diff` empty) |
| control: the door's `transfer_t.data` written `int` | refused, *"static assertion failed ... std::is_same<int, void *>"* (its size and offsets alone had passed: 16 and 8 either way, so a layout check without the field types would have accepted it) |
| control: the door's `make_fcontext` taking `unsigned size` | refused, *"std::is_same<void *(*)(void *, unsigned long, ...), void *(*)(void *, unsigned int, ...)>"* |
| `clang -std=gnu11 -Wall -Wextra` of the shapes, plain and `-fsanitize=address,undefined` | accepted, 0 warnings |

So a C++-only library is bindable today at the price of a door and a C++ check the Heroes build does not run. **No
route of this sitting changes that price**: every route's diff is under `runtime/parts/` (the compiler-engineer's
§ 18, `grep` of each diff's paths) and touches no line the binding compiles against. What the routes change is which
of the programs below run.

**The programs**, `programs/ffi-pragmatist/bkshapes.h` (one per value of `BK_SHAPE`, its header comment listing
them) and `bk.hero` (one program; `answer` builds and drops 64 small arrays, the compiler-engineer's `q3c` answer,
and gives `n * 10`). **Control, with no Heroes runtime at all**: the same header compiled as plain C with a C function
in place of `answer` (one that allocates 64 blocks, one that does not), linked against the installed
`libboost_context.dylib`: every shape ran to exit with its checks true, 1 run each (`264-ffi-pragmatist-scratch/`,
`cmain`, `cmainm`). So the C of every program here is a working program over the real library before any route
judges it.

**Correction, 23:56, of the control's sentence above**: the plain-C control ran thirteen shapes with the C function
that does not allocate and three (`ret`, `q_alt_lj`, `q_alt_nolj`) with both, 1 run each, every one exit 0; the
`swback_carve_lj` line then printed `checks false` because my report counted coroutine iterations a shape with no
coroutine never makes (repaired in `bk_report` before any run below), and the `s_*` shapes print no `checks`. The
`wd_main_*` shapes were added later (§ 3) and ran in plain C under `-fsanitize=address,undefined`, exit 0.

**Darwin hands a handler a context only 8-aligned.** My first header read the interrupted `pc` through `ucontext_t`,
and UBSan reported *"member access within misaligned address ... for type 'ucontext_t' ..., which requires 16 byte
alignment"* in a plain C build with **no Heroes runtime** (`cmain-san`, `ret_alt` and `ret`), so it is Darwin's own,
not a runtime's: the header now reads the context by `memcpy`. A binding that reads a signal context on this Mac owes
the same care; it is no route's concern.

## 2. Linux arm64: the library is not in the image, so its machine code is transcribed (23:44 to 23:52)

`ls /usr/lib/aarch64-linux-gnu | grep -c boost_context` in my container `264-ffi-pragmatist`
(`heroes-linux-arm64:latest`, glibc 2.41, Debian clang 22.1.8) prints **0**, and nothing may be downloaded. So
`programs/ffi-pragmatist/bkfctx_elf.S` transcribes, instruction for instruction, the installed dylib's
`make_fcontext` (and its `finish`, `_exit(0)`), `jump_fcontext` and `ontop_fcontext` as `otool -tV` prints them, at
the same C++ linker names, for ELF; built in the container as `/w/lib/libboost_context.so` (`clang -shared -fPIC`).
**Check**: the 55 instruction words of `jump_fcontext` and `ontop_fcontext`, `otool -t` of the dylib against `objdump
-d` of the `.so`, `diff` empty (`mac-words.txt`, `lx-words.txt`); `make_fcontext`'s two position-dependent words (`adr`
to `finish`, `bl _exit`) are written as a label and a call. **It is the library's own code, not Boost's own ELF
build**, said wherever a Linux result is read. The same `bk.hero`, `bkdoor.h` and `bkshapes.h` build there against
it (`--library /w/lib`), with that container's own seed compiler and stage 2 (**`sources 02bfc8a6246bf181`**, the
same key), under each route's runtime copied in.

## 3. Items 1 and 2 on this Mac: today's runtime against R-d'' with (a4), 3 runs a cell (`mac-shapes.txt`, 23:43 to 23:47)

`bk.hero` built by my stage 2 under `rt-base` and `rt-a4dx`, plain (`-O2`, the build's default) and `--sanitize
-O0`; each run bounded at 60 s and 64 KiB of output, `nice -n 19` (`runall.sh`). The words that ended a run are named
by the refusal they open with (`summ.py`): **R-d** *"a signal handler of C's returned after this runtime had judged
it left by a jump out of it: C brought the handler back by a save point this runtime cannot see ... so a function of
the program may have run while the handler was still to run again"*; **STANDING** *"bk.answer was called while a
signal handler of C's that this runtime saw begin had not been seen to end"*; **OFFSTACK** the route's *"was called
after C, inside a signal handler, jumped off the stack the handler ran on ... to anywhere but back into the call the
signal interrupted"*; **ALLOC** panel 258's stop, *"a signal handler jumped out of the code it interrupted while that
code was inside this runtime's allocator"*; **FIBER** ASan's own *"starting fiber switch while in fiber switch"*.
*(cb ran)*: the program printed `answer`'s result before the refusal.
This batch's header still read the context through `ucontext_t`, so its sanitized runs printed UBSan's misalignment
report (§ 1), which ended none of them (exit 0 where the table says run).

| shape (correct programs, item 1) | today, plain | today, sanitized | R-d'' with (a4), plain | R-d'' with (a4), sanitized |
|---|---|---|---|---|
| `ret`, `ret_alt` (the handler counts and returns) | run, 3 of 3 each | run, 3 of 3 each | run | run |
| `ljback_alt` (alternate stack, `siglongjmp` back into the interrupted chunk on a Boost stack: R1's end) | run | run | run, 3 of 3 | **OFFSTACK 2 of 3** |
| `ljback_own` (the same, the handler on the Boost stack) | STANDING, 3 of 3 | STANDING | STANDING | STANDING |
| `swback_own` (the handler switches by `jump_fcontext` into its coroutine and back, then returns) | run | **FIBER 3 of 3** | run | FIBER 2 of 3 |
| `swback_alt` (the same, alternate stack) | run | run 2, FIBER 1 | run | run |
| `swback_alt_lj` (the same, the coroutine's C recovering by a local `sigsetjmp`/`siglongjmp`) | run | **ALLOC 3 of 3** | **R-d 3 of 3** | **R-d 3 of 3** |
| `swback_carve_lj` (own stack, the coroutine carved from the runner's frame, the same recovery) | run | run 2, FIBER 1 | **R-d 3 of 3** | **R-d 3 of 3** |

| shape (2919 over the library, item 2) | today, plain and sanitized | R-d'' with (a4), plain and sanitized |
|---|---|---|
| `s_k_runner_alt` (the handler's point saved by `jump_fcontext`, K `siglongjmp`s to the runner, which calls `answer`) | **runs, `cb(8) gave 80 while the handler waited`**, exit 0, 6 of 6 | R-d **after** `cb(8) gave 80`, 6 of 6 |
| `s_k_co_alt` (K `siglongjmp`s into a Boost coroutine, which calls `answer`) | **runs, `cb(7) gave 70 while the handler waited`**, 6 of 6 | R-d **after** `cb(7) gave 70`, 6 of 6 |
| `s_sched_alt` (the handler switches to the scheduler, which recovers by a local jump, calls `answer`) | **runs**, 6 of 6 | R-d after the scheduler's call, 6 of 6 (the program's order: only the switch after that call returns brings the handler back; this shape prints no line of its own there) |
| `s_sched_alt_nolj`, `s_sched_own` (no jump seen; or the handler on the Boost stack) | STANDING before, 6 of 6 each | STANDING before, 6 of 6 each |

**What it says.** (1) **R-d'' with (a4) refuses two correct programs over the real library on every build, 12 of 12
runs**: a handler that switches by Boost's own `jump_fcontext` into a coroutine of its own, whose C keeps a local
error recovery (`sigsetjmp` then `siglongjmp` within one C routine, as libpng's, libjpeg's or Lua's errors do), and
switches back before returning. **No function of the program runs while the handler is away**, and no jump leaves
the handler; yet R-d's words say *"this runtime had judged it left by a jump out of it"* and *"a function of the
program may have run"*: neither is true. Cause, read from the code at `90682b99d` and the route, and confirmed by (e) (§ 6), which changes only these two tests and runs both programs: the local jump is
made on the coroutine's stack, and `hero_rebind_prune_to` (Linux: `hero_sig_prune_to`) drops a handler on the
alternate stack at **any** jump whose target lies off that stack (`left_alt` asks the target, never where the jump is
made), and drops one on the thread's own stack at any jump landing above it on that stack (`above`, the carved
coroutine); today the handler then returns with nothing said (unless the alarm had landed in this runtime's
allocator, § 5), and R-d'' turns that return into an abort.
(2) **On the 2919 shapes over the library, R-d'' with (a4) refuses only after the function ran**, 18 of 18 runs: the
jump out is made by K or the scheduler on another stack than the handler's, so (a4)'s park, which asks for a jump made
inside the handler's frames (`here` between `alt_lo` and `at`), never fires, and R-d at the handler's return is the
only refusal. The compiler-engineer's *"refuses every callback shape before the function wherever the runtime can
tell"* (§ 11, § 18) does not hold for the library's switch. (3) Today's runtime lets all three run, the function
called while the handler waits in Boost's save (the 2919 hole over a real library).

**The jump back into the interrupted call, refused** (`mac-wd2.txt`, 23:51 to 23:58, 10 runs a cell): `ljback_alt`
under R-d'' with (a4) sanitized **10 of 10 refused in OFFSTACK's words**; today's runtime sanitized 10 of 10 run;
R-d'' with (a4) plain 10 of 10 run. A probe in a scratch copy of the route (`rt-a4dx-dbg`, one `write` where
`hero_rebind_parked_off_alt` parks, never in my tree) read, at the refusal: the handler's interrupted stack pointer
`0x104d2af60` **inside the alternate stack** `[0x104cec000, 0x104d2c000)`, just above the handler's own entry
(`at 0x104d2aaf0`), one entry standing, the landing on the coroutine's stack. That is a **second tick delivered while
the first handler's `siglongjmp` was still on the alternate stack**: the first jump had dropped its handler (back
into the interrupted call), the second handler interrupted that jump, and jumped to the same chunk; (a4)'s rule
*"back into a call an older standing handler's signal interrupted"* cannot see the first handler, whose entry the
jump in flight had already dropped, so the landing reads as *not back into* and parks. The library-free watchdog
`wd_main_alt` (the thread's own loop, the same handler, its chunk 400,000 steps long) ran 40 of 40 under both routes,
plain and sanitized, at **118 to 767 cuts a run**, as many as `ljback_alt`'s 213 to 794 where its line was printed
(corrected at 23:59: first written here as *2 to 96* and *26 to 281*, a misreading of the counts). So on this Mac the
refusal needs the landing on the library's stack, or something beside it these runs do not separate; § 4 asks Linux.
(Answered there and in § 6: in Linux arm64 the route refuses the watchdog with no library at all.)

## 4. Items 1 to 3 in Linux arm64, five routes, over the transcribed library (`lx-shapes.txt`, 22:53 to 22:59 UTC)

The same program and shapes, 3 runs a cell, bounded at 60 s and 64 KiB, `nice -n 19` inside the container
(`runall-lx.sh`), under `90682b99d` (today), (a), R-d' with (a4), R-d'' with (a4) and (e) (§ 6), plain, and today,
R-d'' with (a4) and (e) under `--sanitize -O0`. (e) here is its first build, before the exception for an entry a
landing pushed (`unsure` 2), which none of my shapes makes (read, not run); this Mac's (e) in § 5 and Linux's (e)
with (f) are the refined one. The rows that differ between routes (`lx-shapes-summary.txt`; every
other shape reads alike under all five: `ret`, `ret_alt`, `swback_own`, `swback_alt` run; `ljback_own`,
`s_sched_alt_nolj`, `s_sched_own`, `q_alt_nolj` STANDING before any call):

| plain, 3 runs | today | (a) | R-d' with (a4) | R-d'' with (a4) | (e) |
|---|---|---|---|---|---|
| `ljback_alt` (R1's end) | run 3 | **OFFSTACK 3** | run 2, OFFSTACK 1 | **OFFSTACK 2**, run 1 | run 2, OFFSTACK 1 |
| `swback_alt_lj` (correct) | **ALLOC 3** | **ALLOC 3** | **ALLOC 3** | **R-d 3** | **run 3** |
| `swback_carve_lj` (correct) | run 3 | run 3 | run 3 | **R-d 3** | run 3 |
| `s_k_runner_alt`, `s_k_co_alt` (2919) | **run, cb ran**, 6 | **run, cb ran**, 6 | R-d after cb, 6 | R-d after cb, 6 | **STANDING before**, 6 |
| `s_sched_alt` (2919) | **run** 3 | **run** 3 | R-d 3 | R-d 3 | **STANDING before** 3 |
| `q_alt_lj` (Q3, the library half) | **SIGSEGV 1, glibc *"corrupted size vs. prev_size"* 1**, ALLOC 1 | **SIGSEGV 1**, ALLOC 2 | R-d 3 | ALLOC 1, R-d 2 | **STANDING before** 3 |

Sanitized (`--sanitize -O0`, 3 runs): `ljback_alt` today run 3, R-d'' with (a4) **OFFSTACK 3**, (e) OFFSTACK 3;
`wd_main_alt`, **the watchdog with no library at all**, today run 3, R-d'' with (a4) run 3, (e) **OFFSTACK 1** (and 2
of 3 more in `lx-e1-more.txt`); the four `swback_*` shapes **FIBER** under every route, today's included (ASan's own
*"starting fiber switch while in fiber switch"*, exit 1: the handler's annotated switch landing inside the runtime's
own annotated switch at the callback's door, the class of `d-lane-sig4-2`, Q6's known red; a binding cannot see the
runtime's switch, so under the sanitizer a handler that switches stacks is not safe to annotate: said, not a route's).

**The probe in Linux** (`rt-a4dx-dbg`'s `hero_sig_parked_off_alt`, plain, `ljback_alt`, 4 runs: 2 refused): at each
refusal the interrupted stack pointer lies **inside the alternate stack above the handler's own entry** (`int_sp
0xffff90f8db80`, `at 0xffff90f8c910`, alternate stack `[0xffff90f4f000, 0xffff90f8f000)`, one entry standing), as on
this Mac; and one of the two was the **scheduler's chunk on the thread's own stack** (the landing `0xffffed646800`
there), no library stack involved. So the jump back refused is R1's end whatever stack it returns to, the second
tick having landed inside the first handler's jump: a race of (a4)'s park, present in every route built on it, and
absent from today's runtime (3 of 3 plain, 3 of 3 sanitized, both platforms, run).

**Q3's library half, answered for Linux arm64: yes, today's runtime lets the 2919 shape over the library crash and
corrupt** (`q_alt_lj` plain: a SIGSEGV with nothing said, a glibc abort on a corrupted heap, in 3 runs; (a) the
same SIGSEGV). Where the alarm landed, the program's own count, read where a run lived to print it: today's runtime on
this Mac, `q_alt_lj` plain runs 2 and 3, **1,855 and 1,799 ticks, 5 and 6 in `malloc`/`free`, 0 inside
`jump_fcontext`, 1,836 and 1,790 in the program's `answer`**, and 1,851 and 1,796 preemptions, each a call of
`answer` by the scheduler while a handler waited in Boost's save (run 2 then ended *"panic: 72 heap blocks still live
at exit (a missing decref) — this is a compiler bug"*: a false message after the harm; run 1 ended in panel 258's
stop). The alarm inside the library's own switch is measured on the other shapes: `ljback_alt` today in Linux plain,
**6, 4 and 7 ticks inside `jump_fcontext`'s 28 instructions** (the address range read from the library, § 1), each
handler returning there as the program's guard says, every run exit 0 with its checks true.

## 5. This Mac, the other routes, and today's and the recommended route again (`mac-shapes2.txt`, 23:58 to 00:02)

The header now reading the context by `memcpy` (§ 1); 3 runs a cell, plain unless said; the rows that differ (every
route ran `ret`, `ret_alt`, `swback_own`, `swback_alt`, `wd_main_alt`, `wd_main_own`, and refused `ljback_own`,
`s_sched_alt_nolj`, `s_sched_own`, `q_alt_nolj` in STANDING's words before any call):

| plain, 3 runs | today | (a) | R-d' with (a4) | R-d'' with (a4) | (e) | (e), sanitized |
|---|---|---|---|---|---|---|
| `ljback_alt` (R1's end) | run 3 | **OFFSTACK 3** | run 3 | run 3 | run 3 | run 2, **OFFSTACK 1** |
| `swback_alt_lj` (correct) | **ALLOC 2**, run 1 | **ALLOC 2**, run 1 | **ALLOC 3** | **R-d 3** | run 3 | run 2, FIBER 1 |
| `swback_carve_lj` (correct) | run 3 | run 3 | run 3 | **R-d 3** | run 3 | run 3 |
| `s_k_runner_alt`, `s_k_co_alt` (2919) | run, cb ran, 6 | run, cb ran, 6 | R-d after cb, 6 | R-d after cb, 6 | **STANDING before**, 6 | STANDING before, 6 |
| `s_sched_alt` (2919) | run 3 | run 3 | R-d 3 | R-d 3 | **STANDING before** 3 | STANDING before 3 |
| `q_alt_lj` (Q3) | ALLOC 3 | ALLOC 3 | R-d 3 | R-d 3 | **STANDING before** 3 | STANDING before 3 |

**Today's runtime refuses `swback_alt_lj` too**, in panel 258's words, on this Mac plain (2 of 3 here, 0 of 3 in the
first batch), sanitized (3 of 3) and in Linux plain (3 of 3): the coroutine's local recovery jump, made off the
alternate stack, is read as the handler's own jump out of the code it interrupted, and where the alarm had landed in
this runtime's allocator the stop fires, *"a signal handler jumped out of the code it interrupted while that code was
inside this runtime's allocator"*: no handler jumped out of anything. It is the same misreading as R-d'''s (§ 3), told
earlier: `left_alt` asks where the jump lands, never where it is made. **(a) and R-d' with (a4) inherit it; R-d''
with (a4) turns its every occurrence into R-d's abort; only (e) runs it**, 3 of 3 plain on each platform.

**The long watchdog with no library** (Linux plain, `BK_ITERS=4000000`, 4,385 to 4,754 cuts a run, 5 runs a cell,
`lx-wdlong.txt`): today 5 of 5 run, R-d'' with (a4) 5 of 5 run, (e) **1 of 5 OFFSTACK**: (a4)'s race (§ 4), which (e)
carries unchanged, reached with no library and no coroutine, a program whose only handler jumps back into its own
loop. Its rate here is about one refusal in 20,000 jumps; R-d'' with (a4) shows none in those 5 runs and the race in
`ljback_alt` (§§ 3, 4), so the race is the route's, at a rate these runs bound only loosely.

## 6. Two routes nobody listed, built on the recommended one: (e) and (f)

**What would have to be true** for a route to run every correct program above and refuse every 2919 shape over the
library **before** the function: that the runtime stop reading a jump made somewhere else as the handler's own jump.
At `90682b99d` `hero_sig_prune_to` and `hero_rebind_prune_to` drop an entry at a jump on two tests that never ask
where the jump is made (`here`, the jumping frame, which the function already reads): `left_alt` (an entry on the
alternate stack, the target off it) and `above` (an entry on a range, the target above it on that range). After an
unseen switch (Boost's `jump_fcontext`, any library's own assembly) the thread runs elsewhere while the handler's
frames wait, and **any** jump then made, a C library's local error recovery or a scheduler's, satisfies them.

- **(e)** (`264-reports/ffi-pragmatist-e.diff`, 46 lines, one hunk in each of `sigentries.c` and
  `rebind_entries.c`, each replacing two lines of code by four and a comment of seven, over R-d'' with (a4)): `left_alt` holds only where the jump is made **on** that alternate
  stack, and `above` not where it is made **at or above** the entry on the entry's own range (an entry a landing
  pushed, `unsure` 2, excepted: its handler runs on above its landing). Where either fails the entry stands, as
  `sigentries.c`'s own rule says of what it cannot judge (*"a jump or an entry this file cannot judge keeps every
  entry: a miss is a told refusal"*), and the next callback is refused in STANDING's words. Why no seen event is
  lost: a seen jump made inside the handler is made on its stack, below its entry; a seen swap or `setcontext` pins
  or holds the entry (rules 5, 6) before any later jump; an entry a seen jump parked stays parked instead of being
  dropped by a later unrelated jump (at `90682b99d` and under R-d'' with (a4) a parked entry on the alternate stack is
  dropped by the next jump made anywhere off it: read from the code, not run). 0 warnings, `clang -std=gnu11 -Wall -Wextra -fsyntax-only` plain and ASan, both platforms.
- **(f)** (`264-reports/ffi-pragmatist-f.diff`, 34 lines, 1 line of code in each `back3_one`, over (e)): where a
  handler's interrupted stack pointer lies on the alternate stack **above its own entry**, its signal interrupted an
  older handler there, standing or being left by a jump still in flight (§ 4's probe), and (a4)'s answer is *cannot
  tell* (-1) instead of *not back into* (0): today's rule then stands for that jump, with R-d behind it. It answers
  the race of §§ 3 to 5 and nothing else.

Neither touches `selfhost/`, a header a binding compiles against, or the C a binding writes. Cost per handler with no
jump: (e) adds two compares to a loop that runs only at a jump, (f) one compare inside `back3_one`, which runs only
at a jump; neither runs on a handler's entry or return, so the compiler-engineer's counts (§§ 7, 17: 189 on this Mac,
216 in Linux arm64, R-d'' with (a4)) stand for them. **Read, not counted**: I ran no lldb count.

**(e) with (f) on the compiler-engineer's own shapes** (`mac-ce.txt`, 00:02 to 00:05): their 21 programs (`as0` to
`as8`, `c2705`, `ck`, `b2918`, `r2918`, `c2918`, `un0`, `un1`, `wd0`, `wd1`, `h1`, `n2745`, `q4`), **copied** into
`264-ffi-pragmatist-scratch/ce-shapes/` and built by my stage 2, `-O0`, 2 runs each, under R-d'' with (a4) and under
(e) with (f): the outputs, exits and first words of each, addresses masked, `diff` **empty**, 84 lines each. Under both:
every 2919 shape and `c2918` refused before `answer` (ONSTACK or OFFSTACK); `wd0`, `wd1`, `un1`, `b2918`, `h1`, `n2745`
run; `ck`, `c2705`, `q4` refused; `as6` and `as8` ended by R-d. So on those shapes (e) and (f) take nothing from the
recommended route, and give it what §§ 3 to 5 measure.

## 7. The brief's three items, answered

**Item 1, the correct programs over the library** (a coroutine scheduler over `jump_fcontext` whose code a timer
interrupts; the handler returning, `ret`/`ret_alt`; `siglongjmp`ing back into the interrupted call, `ljback_alt` and
`ljback_own`; switching by `jump_fcontext` and coming back before returning, `swback_*`). Every route runs `ret`,
`ret_alt`, `swback_own`, `swback_alt` (plain, both platforms). Every route **and today's runtime** refuse
`ljback_own` in STANDING's words (the handler on a stack the runtime was never handed jumps back into its own call:
`un_0`'s class, R1's *"unless this runtime cannot tell"*; a binding avoids it only by `sigaltstack`). The routes
differ on three: **`ljback_alt`** refused by (a) always and by every (a4) route intermittently (the race, §§ 3 to 5),
run by today's runtime and by (e) with (f); **`swback_alt_lj`** refused by today's runtime, (a) and R-d' with (a4)
in panel 258's words where the alarm had landed in the allocator, by R-d'' with (a4) always, run by (e) alone;
**`swback_carve_lj`** refused by R-d'' with (a4) alone, always. Sanitized, the four `swback_*` shapes die of ASan's
own fiber check under every route in Linux arm64 and now and then on this Mac (§ 4): no route's, said.

**Item 2, the 2919 shape over the library**: the handler's point saved by `jump_fcontext`, the jump out by
`siglongjmp` made by K, or by the scheduler on its own stack, the program's function called, the save bringing the
handler back. **Today's runtime and (a) run the function while the handler waits** (`cb(8) gave 80 while the handler
waited`, 6 of 6 per shape and platform). **R-d' and R-d'' with (a4) end the program after it ran** (R-d at the
handler's return, every run). **(e) refuses before it runs**, in STANDING's words, every run on both platforms, plain
and sanitized, since the jump out is not made on the handler's stack and no longer reads as leaving it.

**Item 3, Q3's library half**: yes. Today's runtime lets the preempting scheduler run `answer` about 1,800 times a
run while handlers wait in Boost's save (this Mac), and the runs end in a SIGSEGV with nothing said and a glibc abort
on a corrupted heap (Linux arm64 plain, 2 of 3), in *"72 heap blocks still live at exit (a missing decref) — this is
a compiler bug"*, a false message after the harm (this Mac, 1 of 3), or in panel 258's stop where the alarm had
landed in this runtime's allocator. (a) crashes the same way (SIGSEGV, Linux, 1 of 3). The (a4) routes end it at the
first handler's return, after one call. (e) refuses before the first call, 6 of 6 per platform, plain and sanitized,
and nothing crashed. N is 3 a cell; every run bounded at 60 s and 64 KiB of output; no run hit the time bound.

**Q5 (with the compiler-engineer): does R-d hold on a Boost.Context switch?** It fires, but late, and also where it
must not: after the function on every 2919 shape over the library, and on two correct programs where no function
ran. Linux arm64 read only against the transcription (§ 2).

**(e) with (f), the race** (`mac-ef-lj.txt`, 00:04 to 00:09): `ljback_alt` on this Mac, sanitized **10 of 10 run**
(R-d'' with (a4), the same build otherwise: 10 of 10 refused, § 3), plain 10 of 10 run, 87 to 1,242 cuts a run. In
Linux arm64 (`lx-ef.txt`, 3 runs a cell first): every shape as (e) alone, `ljback_alt` 3 of 3 run plain and 3 of 3
run sanitized where R-d'' with (a4) and (e) refused it 3 of 3 sanitized (§ 4); the 10-run comparisons follow below.

**R-d alone, this Mac** (`rt-d`, the compiler-engineer's `-d.diff` applied, `diff -rq` against that seat's folder
identical; plain, 3 runs, `mac-d.txt`): `swback_alt_lj` **R-d 3 of 3**, `swback_carve_lj` **R-d 3 of 3**,
`s_k_runner_alt` R-d after `cb(8)` 3 of 3, `ljback_alt` run 3 of 3. So the refusal of the two correct programs is
R-d's own, in every route that carries it unchanged; (e) is what removes it, by leaving the entry standing.

**Linux arm64, 10 runs a cell after the first 3** (`lx-ef.txt`, 23:04 to 23:17 UTC, the machine loaded by another
session's full net beside my own family run, § 8):

| 10 runs | today, sanitized | R-d'' with (a4), plain | R-d'' with (a4), sanitized | (e) with (f), plain | (e) with (f), sanitized |
|---|---|---|---|---|---|
| `ljback_alt` (the library's stack) | run 10 | **OFFSTACK 2**, run 8 | **OFFSTACK 10** | run 10 | run 10 |
| `wd_main_alt` (**no library**: the thread's own loop) | run 10 | run 10 | **OFFSTACK 10** | run 10 | run 10 |

So **R-d'' with (a4) refuses R1's own end with no library at all**: a handler on an alternate stack that `siglongjmp`s
back into the loop it interrupted, under an interval timer, 10 of 10 sanitized runs in Linux arm64 here (0 of 3 in
the first batch, at a lighter load: a race's rate moves with the machine); today's runtime runs it 10 of 10, (e)
with (f) 13 of 13 plain and 13 of 13 sanitized.

## 8. (e) with (f) in the run form: the signal family, this Mac (`fam-mac-ef.txt`, from 00:02)

The harness built once by my stage 2 with my tree's own runtime (`264-ffi-pragmatist-scratch/harness-bin`), the route
named to the compiler by `HEROES_RUNTIME` (`rt-a4dxef`), the compiler-engineer's ten filters, 215 cases, each at the
four builds the form judges (`family.sh`, my own copy of that seat's method); the machine at a load of 10 to 49 (an
other session's full net), so no duration is read. The comparison is the compiler-engineer's R-d'' with (a4) on this
Mac (`264-compiler-engineer-scratch/fam-mac-a4dx.txt`): **200 passed, 15 failed**, every failure a jump R1 classes
*may*.

| filter | R-d'' with (a4) (that seat's run) | (e) with (f) (mine) |
|---|---|---|
| `fixedbugs-27` (95) | 93 passed, 2 failed | 93 passed, 2 failed: `fixedbugs-2702-a-handler-jumps-into-a-coroutine-on-the-own-stack-which-calls-the-function-runs`, `fixedbugs-2705-a-siglongjmp-out-of-a-handler-into-a-live-coroutine-runs`, both at `-O0`, the same two |
| `fixedbugs-28` (49) | 38 passed, 11 failed | 38 passed, 11 failed, **the same 11 names** (`diff` of the two `FAIL` lists empty): 2848's two, 2850's four, 2851's two, 2868's one, 2872's two, each at `-O0` |
| `fixedbugs-29` (12) | 12 passed | 12 passed |
| `fixedbugs-2522` (25) | 25 passed | 25 passed |
| `fixedbugs-2494` (15) | 15 passed | 15 passed |
| `unwind` (9) | 9 passed | 9 passed |
| `a-watchdog` (2) | 2 passed | 2 passed |
| `a-coroutine-that-yields` (2) | 0 passed, 2 failed | 0 passed, 2 failed, the same two |
| `handlers-left-by-a-jump-on-two-stacks` (2) | 2 passed | 2 passed |
| `coroutines-on-carved-stacks-made-by-a-makecontext-dlsym` (4) | 4 passed | 4 passed |
| **all 215** | **200 passed, 15 failed** | **200 passed, 15 failed**, `diff` of the two sorted `FAIL` lists over all ten logs **empty** |

Ended 00:31. R-d's words in none of my ten logs (`grep -c`, 0). So on this Mac, in the run form, **(e) and (f) flip
no golden the recommended route does not**: its whole cost in the family is the compiler-engineer's 15, every one a
jump R1 classes *may*. The logs are copied to `programs/ffi-pragmatist/runs/fam/`. **Linux arm64's run form under (e)
with (f) is unrun**: I removed my container at 00:19, idle, with the machine at a load of 49 from another session's
net, rather than start a second heavy run beside it; the Linux half of both diffs (`sigentries.c`) is judged there by
my 17 shapes alone.

**And (e) with (f), every shape on this Mac, plain** (`mac-ef-all.txt`, 00:32 to 00:33, 3 runs a cell): `ret`,
`ret_alt`, `ljback_alt`, `swback_own`, `swback_alt`, **`swback_alt_lj`, `swback_carve_lj`**, `wd_main_alt`,
`wd_main_own` run, 3 of 3 each, every `checks` line `true` (21 of 21); `ljback_own`, **`s_k_runner_alt`, `s_k_co_alt`,
`s_sched_alt`, `q_alt_lj`**, `s_sched_alt_nolj`, `s_sched_own`, `q_alt_nolj` refused in STANDING's words before any
call, 3 of 3 each. Cell for cell as Linux arm64's (e) with (f) (`lx-ef.txt`).

## 9. The verdict

- `verdict`: **veto** on R-d'' with (a4), the compiler-engineer's recommended route; **veto** on (a) as lane sig4
  stated it and the sitting adopted it provisionally; **veto** on R-d alone and on R-d' with (a4); **object** to
  today's runtime (it crashes and corrupts, § 7, and refuses `swback_alt_lj`, § 5); **approve** R-d'' with (a4)
  **with (e) and (f)** (`ffi-pragmatist-e.diff`, `ffi-pragmatist-f.diff`), the one route my runs admit that refuses
  none of my correct programs and refuses every 2919 shape over the library before the function, and in the run
  form on this Mac reads 200 and 15, the recommended route's own 15 (§ 8); provisional on Linux arm64's run form,
  unrun. Each veto is a correct program refused at the C boundary, by run:
  - **R-d'' with (a4)**: `swback_alt_lj` and `swback_carve_lj`, R-d's abort in **13 of 13** runs each that ASan's
    fiber check did not end first (this Mac plain 6, sanitized 3; Linux arm64 plain 3, sanitized 1), in words that
    claim a jump out and a function run, neither true; `ljback_alt` (R1's end) OFFSTACK in **12 of 13** sanitized
    runs here, **4 of 13** plain and **13 of 13** sanitized in Linux; `wd_main_alt`, **with no library at all**,
    OFFSTACK in **10 of 13** sanitized runs in Linux.
  - **(a)**: `ljback_alt` OFFSTACK **3 of 3** plain on each platform; `swback_alt_lj` ALLOC 2 of 3 here and 3 of 3 in
    Linux (inherited from today, not its own); and on the library it closes nothing: the function runs in every 2919 shape (`cb ran`, 6 of 6 a platform)
    and `q_alt_lj` died of a SIGSEGV in Linux (1 of 3).
  - **R-d alone**: `swback_alt_lj`, `swback_carve_lj` R-d **3 of 3** each (this Mac, plain).
  - **R-d' with (a4)**: `ljback_alt` OFFSTACK 1 of 3 (Linux plain), (a4)'s race, its own; `swback_alt_lj` ALLOC 3 of 3
    on each platform (inherited from today); the 2919 shapes over the library ended only after the function ran.
- `section`: design.md §1.12 (*"any C library must be bindable"*; *"where two admissible forms disagree and one of
  them can be made to crash, the other wins"*; and its own falsifier, *"an abort that stops a program at a place that
  tells the reader nothing"*, which R-d's words on `swback_*_lj` are, naming a jump and a call that never happened);
  §1.11 and §4.19 (the FFI is every package's door to the platform, and a coroutine library is such a door). The
  document does not cover a library whose context switch the runtime cannot see: no section says what a binding of
  one may expect, which is why the routes can disagree on it.
- `experiment`: `bkdoor.h`, 88 lines of C besides comments, binding Boost.Context 1.92.0's three C++-mangled
  `fcontext` functions by `__asm__` label with `transfer_t`, a guarded stack and ASan's fiber brackets; **clang
  accepted it**, and so did the Heroes build once a narrowing Darwin's `suseconds_t` refuses was cast.
  `bkdoor_check.cpp` against the real `fcontext.hpp`: **clang++ accepted it and refused both wrong doors** (a field's
  type, a parameter's width). `bkshapes.h` and `bk.hero`, 17 shapes, run against the installed dylib on this Mac and
  against a transcription of its code in Linux arm64 (identical in the 55 instruction words of its two switches),
  under seven runtimes.
- `argument`: Boost.Context's switch is a save the runtime never sees; a C library's local error recovery
  is a jump it does see. At `90682b99d`, `left_alt` and `above` read any jump made after such a switch as the
  handler's exit. R-d'' with (a4) builds on that: it aborts two correct Boost programs every run, naming a jump and a
  call that never happened; refuses the 2919 shapes over Boost only after the function ran; and its park refuses
  R1's own end, with no library at all, when a second tick lands inside the first jump. (e) asks where the jump is
  made, (f) answers the race: every correct program runs, every library shape is refused before.
- `prediction`: at M-rebel-library's close, `programs/ffi-pragmatist/bk.hero` built over Boost.Context 1.92.0
  (Homebrew's dylib, Darwin arm64) with `BK_SHAPE=swback_alt_lj` aborts in R-d's words at its first handler's return
  in every plain run under R-d'' with (a4), and exits 0 with `checks true` in every plain run under R-d'' with (a4),
  (e) and (f); and with `BK_SHAPE=s_k_runner_alt` it prints `cb(8) gave 80 while the handler waited` before R-d's
  abort under the former, and never under the latter.
- `condition`: the vetoes lift if the sitting adopts (e) and (f) with R-d'' with (a4), or any route under which
  `swback_alt_lj`, `swback_carve_lj`, `ljback_alt` and `wd_main_alt` run in every plain and sanitized run on both
  arm64 platforms (FIBER excepted, `d-lane-sig4-2`'s class) and the 2919 shapes over the library are refused before
  the function. My approval of (e) with (f) turns to an objection on a family golden it flips that R-d'' with (a4)
  does not, on one of the compiler-engineer's R1 ends it refuses, or on the Linux family run, which I did not run.

**Two costs that stay under every route, (e) and (f) included, said so they are not read as solved.** `as6` (the
compiler-engineer's: a handler saved by the program's own assembly, a jump into a coroutine that calls nothing of
the program, the handler brought back) is still ended by R-d, a correct program by today's words; it is that seat's
known cost, which R-d' would spare at the price of `as8`, and which needs words of its own (the spec-warden's); I
object to it and do not veto it, since no library's binding reaches it in my runs (Boost's save switches at once, so
its handler never jumps out of its own frames in my programs). And `ljback_own` (the handler on a stack the runtime was never
handed, jumping back into its own call) is refused by every route and by today's runtime, a told refusal R1's
*"unless this runtime cannot tell"* covers; a binding avoids it only with `sigaltstack`. **A route nobody listed for
it**, unrun: a call by which a binding's door lends the runtime a stack it made (`bk_stack_new` would make it), so
that a library's stacks become known ranges as `makecontext`'s are; it would be a new interface of the runtime, so
a sitting's, not this one's.

## What I ran, and what I did not

**Ran** (every log under `264-ffi-pragmatist-scratch/` and copied to `programs/ffi-pragmatist/runs/`): my worktree at
`90682b99d`, the seed's compiler and stage 2 here and in the container (`sources 02bfc8a6246bf181` both); the door's
C++ check against Boost's real header with two wrong-door controls; the plain-C control of every shape against the
real dylib; `bk.hero` under seven runtimes on this Mac (`90682b99d`, (a), R-d, R-d' with (a4), R-d'' with (a4),
(e), (e) with (f)) and six in Linux arm64, plain and `--sanitize -O0`, 3 to 13 runs a cell, every run bounded at
60 s and 64 KiB, none reaching either bound; a park probe in a scratch copy of the route on both platforms; the
compiler-engineer's 21 shapes, copied and built by my compiler, under R-d'' with (a4) and (e) with (f), this Mac;
the run form over the signal family's 215 cases under (e) with (f), this Mac. Everything under `nice -n 19`; no
timing claimed.

**Not run**: the run form under (e) with (f) in Linux arm64 (the Linux half of both diffs, `sigentries.c`, is judged
by my 17 shapes alone there); the compiler-engineer's shapes in Linux under my routes; Boost's own ELF build (a
transcription of its Darwin code instead, said wherever Linux is read); Boost.Context's upper layers
(`continuation`, `fiber`), minicoro, libco or libaco; Darwin and Linux x86-64 (no Rosetta here, F12); Windows; R-c;
an lldb count of (e) and (f); the lending interface above; the ASan fiber check's own cause (named, not opened); the
llm-ergonomist's reading (not convened). I committed, pushed, filed and merged nothing. Outside the repository:
the container `264-ffi-pragmatist` (removed at 00:19, its disk 84 % used then, 9.3 GB free; no image built), and **220
crash reports** macOS's reporter wrote itself in `~/Library/Logs/DiagnosticReports/` for my programs' aborts
(`bk-*-plain`, `bk-*-san`, `bin-a4dx-*`, `bin-a4dxef-*`, `bk-dbg-san`, dated 2026-11-28 23:xx and 2026-11-29 00:xx,
counted by `ls`), read by none of my claims and left in place: deleting them is the author's to ask.

**Left for the coordinator**: `.claude/worktrees/264-ffi-pragmatist` (clean, `git status` empty; its compilers and
`build/` removed at 00:34) and `264-ffi-pragmatist-scratch/` (55 MB: the route copies `rt-*`, the logs, the copied
shapes' sources; every binary and build cache removed); my programs, the two diffs and every cited log under
`docs/panel/264-reports/programs/ffi-pragmatist/` and beside this file; no container (`docker ps -a --filter
name=264-ffi` lists none).

Ended 00:34 (`date`).
