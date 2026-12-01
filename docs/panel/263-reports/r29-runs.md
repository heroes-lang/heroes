# Panel 263's R29 items 2, 3 and 4, run on push 4's tree (lane r29measure, 2026-11-30)

Lane r29measure, for the coordinator (brief `.claude/worktrees/rebel-scratch/coord/r29measure-brief.md`): the runs the
third amendment's draft (`docs/panel/263-reports/synthesis-amendment-3-draft.md`, R26, R28, R29) owes before the tag,
on **push 4's tree**, branch `lane-push4` at `8530af2de`, in the detached worktree `.claude/worktrees/lane-r29measure`.
Measurement only: nothing repaired, nothing committed by the lane. Scripts, programs and raw outputs:
`.claude/worktrees/lane-r29measure-scratch/` (`bin/`, `p/`, `ox/mac/`, `ox/lx/`). Written as the runs went; every number
below is the command's named beside it, every time read off `date`.

## The compilers

- **This Mac** (Darwin arm64, Apple clang): `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes` (`sources
  1e1eb23a1927d35b`), then stage 2 `./heroes build selfhost/main.hero -o heroes-next`, **`sources 1fa337f53e630686`**
  (`stage2-mac.txt`).
- **Linux arm64**, the container `r29` of `heroes-linux-arm64:latest` (`--pull never`, the scratch mounted at `/s`,
  `ulimit -s` 8192): `git archive 8530af2de seed runtime selfhost vendor tests` into `/w`, Debian clang 22.1.8, the
  seed's compiler (18 s) and stage 2 (151 s), **`sources 1fa337f53e630686`**, the Mac's key (`lx-build.txt`).

## Item 1 (R29 item 2, R26's run): the alternation with a kept shape, one past its deepest

**The programs** (`p/altd/`, `p/alta/`, `p/altu/`): lane r23measure's `altw.hero` and `cow.h` (the counting canary:
kind 4, a 256 KiB `malloc`'d coroutine stack, the 256 KiB below it 0xA5, counted when the coroutine returns and at the
runtime's stop, `raise` and `abort`; `CO_WORDS` lists each word below by `K`, its distance below the lowest byte), with
the callback C calls given a kept shape of R26's list, by value each way, C checking every answer (`cw_bad`):

- **`altd`, R26's own**: `D2`, a record of two doubles (an HFA; no named field an integer). Level `k` hands `{k, k/2}`.
- **`alta`, beside it**: `A16`, two `int64_t` in a `_Alignas(16)` record. Level `k` hands `{k, 2k}`.
- **`altu`, beside it**: `U8`, a union of an `int64_t` and a `double`, bound as a group's record naming both
  (spec § 13). Level `k` hands the integer `k`.

`step` calls C's `cw_again`, a `noinline` C function with 64 bytes of locals, which calls the callback one level
shallower through `cw_level`. **Each keeps the thunk**: the emitted C (`ox/mac/altd-mac.c`) hands C
`HERO_CB_HANDED(hero_cbt_h_0cb_altd_step, h_0cb_altd_step, hero_cbd_h_0cb_altd_step)` with the fold
`HERO_CB_FOLD(hero_cbk_h_0cb_altd_step_0, struct D2, 0)`, unknown on AArch64 (`HERO_CB_BY_VALUE` asks a named integer,
`hero_int` 0), so `hero_direct` 0 and C gets the thunk `h_0cb_altd_step`.

**Scripts** (`bin/`): `build4.sh`, `band.sh` (lane r23measure's, unchanged: the deepest `n` printing exactly `depth
reached: n, wrong: 0` with 0 bytes below at the return, bisected between 1 and 20,000; then `n` deepest + 1, + 51,
10,000 and 100,000), `alt.sh` (both, then `CO_WORDS` one past), `watchall.sh` (each word below one past watched for
writes by lldb: a break at `co_entry`, a hardware write watchpoint at `co_block + 262144 - K`; this Mac four a session,
`watch4.sh` and `wsum4.py`, then every word left unread watched alone, `watchrest.sh` and `wsum.py`, joined in `.all`;
Linux one a session, `watch.sh` and `wsum3.py`, since lldb there reports some hits as a `trace` stop), and
`faultcount.sh` (a sanitized run on this Mac that ends in ASan's own report never reaches the header's `abort`, so its
count is not printed: lldb stops it at the fault, before ASan's handler, and saves the 256 KiB below the stack).

### `D2` (R26's run)

| build | deepest | one past (`n` +1, +51, 10,000, 100,000): every run | below (lowest) | each word's writer, by K |
|---|---|---|---|---|
| Mac `-O2` | 2,729 | exit 134, *"C called back altd.step below the lowest byte of the stack C was running on (a coroutine's stack, `makecontext`'s): C's own frames had already run past it"* | 32 (32) | K 8, 16 `cw_level` (`cod.h:31`, the record `{1.0, 0.5}`); **K 24, 32 the thunk `h_0cb_altd_step`, its prologue (`altd.c:333`): a frame record, fp and lr** |
| Mac `-O0` | 909 | exit 134, the same words | 72 (128) | K 24 to 56 `cw_level`; **K 88, 96, 120, 128 the thunk (`altd.c:333`, its prologue, and `:334`, its call), under `cw_level(k=0)`** |
| Mac `--sanitize -O2` | 2,339 | exit 134, ASan's `stack-overflow` in `hero_cb_told` (`snprintf`, under `hero_cb_door_open`) on a stack of the runtime's (sp `0x12cac7ac0`, C's block at `0x103040800`) | **0**, read at the fault by `faultcount.sh` (`n` 2,340 and 10,000) | none |
| Mac `--sanitize -O0` | 454 | exit 134, the words above | 249 (496) | K 8 to 112 `cw_again_`; K 152 to 448 `cw_level`; **K 456, 464, 488, 496 the thunk (`altd.c:333`)** |
| Linux `-O2` | 2,729 | exit 134, the words above | 16 (16) | **K 8, 16 the thunk `h_0cb_altd_step`, its prologue (`altd.c:333`)** |
| Linux `-O0` | 963 | exit 134, *"altd.step called C with 16 bytes left of the stack C called it back on ..., less than the 48 ..."* | 0 | none |
| Linux `--sanitize -O2` | 2,729 | exit 134, *"... with 48 bytes left ..., less than the 64 ..."* | 0 | none |
| Linux `--sanitize -O0` | 537 | exit 1, ASan's `stack-overflow` in `hero_sig_own` (`sigentries.c:79`, under `hero_fiber_start`, `hero_cb_asan_to`, `hero_cb_door_open`) at `0xfbff5084ef50`, a stack of the runtime's (C's `[0xffff9b3ad800, 0xffff9b3ed800)`) | **0**, counted with `ASAN_OPTIONS=abort_on_error=1` | none |

**The thunk's frame stands below C's stack at four of the eight arm64 builds** (this Mac `-O2`, `-O0`, `--sanitize -O0`;
Linux `-O2`), **the lowest word the thunk's at each**, and every one of those runs tells it in the runtime's words *"C's
own frames had already run past it"*: **R26's inference holds as run, R15 is unmet for this kept shape, and the message
is false**, a `blocking` defect by R26's own words, drafted as
`.claude/worktrees/rebel-scratch/coord/issues/d-lane-r29measure-1.md` (checked by `issues.hero -- draft`, exit 0). At
the other four builds nothing is below C's stack: told in the runtime's words (Linux `-O0`, `--sanitize -O2`), or by
ASan's report of a stack overflow on a stack of the runtime's (this Mac `--sanitize -O2`, Linux `--sanitize -O0`),
R25(b)'s class. Sent to the coordinator at about 23:23, before this write-up; lane thunkfree (step 259a) repairs it.

### The shapes beside it: `A16` and `U8`

The same method, the same builds (`ox/mac/band-alta-mac.txt`, `band-altu-mac.txt`, `ox/lx/band-alt[au]-lx.txt`, the
watches' `.all` and `.sum` files beside them). Every run one past at every build told (four `n` a build); "the words
above" are *"C called back <name> below the lowest byte ...: C's own frames had already run past it"*.

| build | `A16` deepest | `A16` one past: below (lowest), the writers | `U8` deepest | `U8` one past: below (lowest), the writers |
|---|---|---|---|---|
| Mac `-O2` | 2,729 | the words above; 32 (32): K 8, 16 `cw_level`; **K 24, 32 the thunk `h_0cb_alta_step` (`alta.c:310`)** | 2,729 | the words above; 32 (32): K 8, 16 `cw_level`; **K 24, 32 the thunk `h_0cb_altu_step` (`altu.c:310`)** |
| Mac `-O0` | 909 | the words above; 72 (128): K 24 to 64 `cw_level`; **K 88, 96, 120, 128 the thunk** | 1,023 | the words above; 65 (160): K 56, 64 `cw_again_`, K 88 to 112 `cw_level`; **K 136, 144, 160 the thunk** |
| Mac `--sanitize -O2` | 2,339 | *"alta.step called C with 16 bytes left ..."*; 0 | 2,339 | *"altu.step called C with 16 bytes left ..."*; 0 |
| Mac `--sanitize -O0` | 425 | ASan's `stack-overflow` in `hero_fiber_finish` (`sigfiber.c:479`) on a stack of the runtime's; **0**, read at the fault by lldb (`n` 426 and 10,000) | 818 | the words above; 113 (256): K 8 to 128 `cw_again` and `cw_again_`, K 168 to 192 `cw_level`; **K 232, 240, 256 the thunk** |
| Linux `-O2` | 2,729 | the words above; 16 (16): **K 8, 16 the thunk** | 2,729 | the words above; 16 (16): **K 8, 16 the thunk** |
| Linux `-O0` | 963 | *"... with 16 bytes left ..., less than the 48 ..."*; 0 | 1,091 | the words above; 57 (96): K 8 `cw_again_`, K 24 to 48 `cw_level`; **K 72, 80, 96 the thunk** |
| Linux `--sanitize -O2` | 2,339 | *"... with 48 bytes left ..., less than the 64 ..."*; 0 | 2,339 | *"... with 48 bytes left ..."*; 0 |
| Linux `--sanitize -O0` | 480 | the words above; 72 (80): every word first written by ASan's fake stack for `cw_level` (`__asan_stack_malloc_0`, `PoisonShadow`, `GetFakeStack`, `GetCurrentThread`); every hit to the stop read (`watchn.sh`, `wsumn.py`, 24 continues a word): **K 16's last writer the thunk `h_0cb_alta_step`**, the lowest word K 80's ASan's for `cw_level`; K 8, 24, 40 and 56 still being written by the sanitizer when the 24 continues ran out | 818 | the words above; 81 (224): K 8 to 88 `cw_again_`, K 136 to 160 `cw_level`; **K 200, 208, 224 the thunk** |

**The thunk's frame below C's stack, the lowest word the thunk's, told in the runtime's words naming C**: `D2` at 4 of
the 8 arm64 builds, **`A16` at 4** (Mac `-O2`, `-O0`; Linux `-O2`; Linux `--sanitize -O0`, where the thunk's word is K 16 and the lowest
word C's sanitizer's), **`U8` at 6** (all but the two `--sanitize -O2`). The same defect, the same draft.

## Item 2 (R29 item 3): lane twofibres' residue, 65 fibres parked on one thread

**The program** (`p/fib65/fib65.hero`, `fib65.h`; lane fib65 copies it, read only here): lane twofibres' tasks-parked
header (`tests/golden/run/fixedbugs-tasks-parked-by-c-between-steps.h`) with `FIB_N` tasks (65 by default) on fibres of
64 KiB carved from an array in `fm_host`'s frame (81 × 64 KiB, so the tasks' rooms are fixed whatever `FIB_N`), started
by the header's own assembly and switched by `_setjmp`/`_longjmp`. `body`, which `fm_host` calls back, holds two values
on its own frames (`a`, `b`), starts every task once (C calls `step` back on the task's fibre, `step` returns, the task
parks in C by a `_longjmp` back into `fm_step`, body's door's C call), so 65 parks forget the first
(`HERO_CB_PARKED` 64, `runtime/parts/cbstack.c`); then a step of task 0, switched back into. Two variants of that step:
`FIB_PLAIN=1`, task 0's C calls `step` again (the residue alone); else task 0's C burns its fibre down to `FIB_ABOVE`
bytes above the array's lowest byte and calls `low`, whose C call (`fm_jump`) `longjmp`s out of it to task 0's C, so the
callback is jumped out of (the brief's *"a callback jumped out of the first"*), at about the room `body` was entered at.
Then `body` prints what it holds. **The control**: `p/fib65c/fib65c.c`, the header's C with the three functions written
in C and no Heroes runtime, at `-O2` and `-O0`: right at every variant (`FIB_N` 2, 65; `FIB_ABOVE` 512, 16,384; the
plain step), so the header's C is correct.

**What the runtime does with the stacks**, read by an instrumented copy of push 4's runtime (`runtime-say/`: one line on
stderr for each stack given to the spares, taken from them or mapped, each entry's place and each entry abandoned, under
`R29_SAY`; built by `HEROES_RUNTIME`, this Mac `-O2`, `ox/mac/fib65-plain-O2.err`): with 65 tasks and the plain step,
**`abandon entry` of `body`'s entry, then `give` of `body`'s stack, while `body` stands inside `fm_step`**; the spares
full (`HERO_CB_SPARES`, 4), the stack goes to the retired list, which the next entry unmaps (the step on task 0
`take`s another spare and enters); task 0 parks, `body` resumes on a stack given back, and the run ends SIGSEGV or
hangs. With 64 tasks nothing is abandoned and the run is right. With the burnt step at 65 tasks: `body` abandoned and
given back, then a fresh `map` at the very addresses of `body`'s stack, `low`'s entry 768 bytes above `body`'s on them,
so `low`'s frames over `body`'s: **a stack given back while its frames stand, its addresses taken again by the next
callback at the same room**. And beside it, a shape the 64 does not explain: with 2 tasks, nothing forgotten, the burnt
step to 16,384 or 512 bytes above the array's bottom ends *"panic: a null function pointer was called ..."* (lldb: `pc`
0, `lr` 0, `fp` 0), while 32,768 bytes above is right; the instrumented copy shows only `low`'s entry abandoned and given
back, as its jump asks.

**At the eight arm64 builds** (3 runs a cell under `timeout -k 5 10`, `bin/fibrun.sh`; `ox/fib/run-mac-plain.txt`,
`ox/fiblx/run-lx.txt`), **and under Guard Malloc** (this Mac, `DYLD_INSERT_LIBRARIES=/usr/lib/libgmalloc.dylib`,
`-O2` and `-O0`, 2 runs a cell, `ox/fib/run-mac-gmalloc.txt`), the real runtime of push 4's tree:

| variant | Mac `-O2` / `-O0` | Mac Guard Malloc `-O2` / `-O0` | Mac `--sanitize` / `-O0` | Linux `-O2` / `-O0` | Linux `--sanitize` / `-O0` |
|---|---|---|---|---|---|
| 64 tasks, plain step | right / right | right / right | right / right | right / right | right / right |
| **65 tasks, plain step** | **124 (hang) / 124**, 3 of 3 | **124 / 124** | 134, ASan *SEGV* at `pc` 0x4000 / 134, UBSan at `fib65.h:102` then ASan *BUS* in `fm_step` | **139 / 139**, nothing said | 1, ASan *SEGV*, `sp` on the thread's stack / the same |
| 64 tasks, burnt 32 KiB, `low` jumped out of | right / right | not run | right / right | right / right | right / right |
| **65 tasks, burnt 32 KiB, `low` jumped out of** | **124 / one *"null function pointer"*, two 124** | not run | 134 / 134 | **139 / 139** | 1, ASan *stack-overflow* on a stack of the runtime's / 1, ASan *SEGV* at `pc` 0 |
| **2 tasks, burnt 16 KiB, `low` jumped out of** | **134 *"a null function pointer was called"* / the same** | **134 / 134** | 134 ASan *SEGV* at 0x4000 / UBSan then *BUS* | right / right | right / right |
| **2 tasks, burnt 512 B, `low` jumped out of** | **134, the same words / the same** | not run | the same as 16 KiB | **134, the same words / the same** | 1, ASan *SEGV* at `pc` 0 / 1, *BUS* at `pc` 0x21 |

Linux `-O2` at 2 tasks: 1, 2, 4 and 8 KiB above end in the same words, 16 KiB is right; this Mac 16 KiB ends so, 32 KiB is
right. **Two defects, both `blocking`**, drafted apart (`coord/issues/`, each checked by `issues.hero -- draft`, exit 0):

- **`d-lane-r29measure-2`**: the 65th park forgets the first, the switch back into it gives `body`'s runtime stack back
  while `body` stands (the instrumented copy's `abandon entry` and `give`), retired and unmapped at the next entry, and a
  correct program hangs or faults at every build of both platforms, nothing said; where the next callback is entered at
  `body`'s room, a fresh mapping at `body`'s very addresses holds that callback's frames over `body`'s. **So R28's
  question is answered: a stack given back while its frames stand is unmapped, and its addresses taken again, here.**
- **`d-lane-r29measure-3`**: not the bound of 64: with 2 tasks, a callback C calls low on a carved fibre and then jumps
  out of ends the program in *"a null function pointer was called"* (or the sanitizers' SEGV, BUS), where its C alone
  runs right; its cause unread (the frame record of zeros the fault returns through is not yet named).

Sent to the coordinator at about 23:47; lane fib65 (step 260a) repairs both.

## Item 3 (R29 item 4): R17's rooms, `hmc`'s sizes, and R17's instrument

**The programs**: the critic's `alt` (panel 263's fourth reading, `p/alt/`, from `evidence-fourth.tar.xz`, unchanged:
`co.h`'s alternation on a 256 KiB `malloc`'d coroutine stack, `CO_LEAVE` burning it to that many bytes above its lowest
before the first call) and `hmc` (the fifth reading's, `p/hmc/` from `evidence-fifth.tar.xz`, unchanged: callbacks left
for good by C's `setcontext` back above them on a coroutine's own stack of `HMC_KB` KiB). The critic's own scripts,
`depth.sh` and `leave.sh`, unchanged (`bin/`); `bin/rooms.sh` drives them (`ox/rooms/rooms-mac.txt`, `rooms-lx.txt`,
`hmc-mac.txt`, `hmc-lx.txt`). A room is the least `CO_LEAVE` at which the run is right with 0 bytes below, bisected to
8 bytes (`leave.sh`): *about N* means right at N, wrong or refused at N − 8.

| build | this Mac: band, `n` 0, `n` 1 | Linux arm64: band, `n` 0, `n` 1 | the base (`main` before the route, `critic-win.md` § 6.1): Mac / Linux `n` 0, `n` 1 |
|---|---|---|---|
| `-O2` | 5,460; **23**; **39** | 5,460; **23**; **23** | 183, 199 / 1,047, 1,047 |
| `-O0` | 1,488; **23**; **199** | 1,637; **23**; **183** | 519, 855 / 1,255, 1,255 |
| `--sanitize -O2` | 4,094; **151**; **183** | 4,094; **119**; **119** | 503, 631 / 1,175, 1,175 |
| `--sanitize -O0` | 1,075; **279**; **471** | 1,169; **263**; **423** | 1,815, 2,199 / 2,183, 2,183 |

**No room larger than the base's at any of the eight builds**, and the band item 7 read on push 3 (Mac 5,460 / 1,488 /
4,094 / 1,076, Linux 5,460 / 1,637 / 4,094 / 1,169) met again but for this Mac's `--sanitize -O0`, 1,075 (one level, a
single bisection). Against the lane's own fourth-reading rooms before R17 (`critic-win.md` § 6.1, *lane* column: Mac
16 or under / 71, 55 / 263, 151 / 215, 279 / 535): every room the same or smaller but `-O2` `n` 0, which is now refused
at 16 and right at 23. **At the edge under the sanitizer** (Mac `--sanitize -O2` `n` 0 at 143, `--sanitize -O0` `n` 0
at 271; Linux at 111 and 255) the run returns `depth reached: 0` at exit 0 with **32 bytes below C's stack**: the four
words watched (`watch4.sh`, then `watch.sh` alone for the two left unread; `ox/rooms/watch-edge*-mac-*.txt`) are written
by `__asan_alloca_poison`, the sanitizer's own code for the program's C `alloca` (`co.h`'s burn): **C's own**, before
any callback, R25(c)'s class, as the critic recorded at its fifth reading.

**`hmc`**: `left 20000` at `HMC_KB` 64, 256 and 1,024, at the four builds on both platforms (24 runs), and `left 200000`
at this Mac `-O2` at 64 and 1,024 KiB: **no told end**, where the fifth reading's lane was told at 13,107 / 3,855 / 1,008
(`critic-win.md` § 3.3): the stacks left by `setcontext` are given back on push 4's tree (the bound w1 counts never
reached by this shape).

**R17's instrument.** R28: the room's cases pin the abort's words without the count, *"so no case would see the nested
choice move from run to run again"*, and whether the run form *"can pin the words around a count it leaves out is
unread"*. **Read**: the run form judges a `!panic:` line as a substring of stderr (`tests/harness/expectation.hero`, the
`.panics` arm, `strings.contains`), so one line can pin the words from after the callbacks' count to before the bytes,
the stacks' count among them. **The proposed case** (`.claude/worktrees/lane-r29measure-scratch/instrument/`,
`fixedbugs-r29-a-nested-callback-entered-where-its-caller-was-takes-a-stack-of-its-own.hero` and `.expected`): the
2752 nested case's program unchanged under a header saying why, its expectation the one line
`!panic: callbacks C called have not returned, 2 stacks this runtime gave callbacks holding`. **Run before and after**,
the case copied into this lane's tree only for the run and removed after (`git status` shows the report alone), the run
form narrowed to it (`./heroes-next run tests/harness/main.hero -- ./heroes-next run <name>`): with push 4's runtime,
**1 passed, 0 failed** on this Mac and in Linux arm64 under `ulimit -s` 8192 and 16384; with **R17 undone** in a copy of
the runtime (`runtime-undone/`, three hunks of `runtime/parts/cbstack.c`: the size wanted the known range's whole size,
`hi - lo`; a spare taken when it is at least that size; the entry at the stack's top, not where the room ends; built
through `HEROES_RUNTIME`), **0 passed, 1 failed** on both platforms and both limits, at `-O0` first: *"... while 2031
callbacks C called have not returned, 1 stack this runtime gave callbacks holding 8388608 bytes of it"* (2,015 under
Linux's 16 MiB). **The case in the tree today, the 2752 nested one, passes with R17 undone** (`run` narrowed to it under
`runtime-undone`, this Mac: 1 passed, 0 failed): it is blind to R17, as R28 said. So the instrument is the proposed
line, and it sees R17 undone where the tree's case does not; landing it is a run case's change, the repairing lane's or
the integration's to bless.

**The rooms with R17 undone** (this Mac, the same programs built through `runtime-undone/` from copies in `pu/`,
`ox/rooms-undone/`): every room the same as with R17 (23 / 39, 23 / 199, 151 / 183, 279 / 471), the band the same but
`--sanitize -O0`, **1,091** where R17 reads 1,075 (one bisection each; 1,091 is what lane cposix's tree read and item 7
called deeper than push 3's 1,076), and `hmc` `left 20000` at every size and build. So the rooms and `hmc` do not see
R17 (a room is C's room at the entry, which both sizings give the callback), and the one reading that moved is the
sanitized band, by 16 levels: the stacks sized as C's room hold less than the range's whole size. The nested choice is
R17's own observable, and the proposed line above is the instrument that sees it.

## What stayed unrun

- Native x86-64 and Windows for all three items (no machine here; Windows hands every callback the trampoline, R26).
- `D2`, `A16` and `U8` at Linux arm64 `--sanitize -O0`: K 8, 24, 40 and 56 of `A16` still written by the sanitizer
  when `watchn.sh`'s 24 continues ran out, so their last writer is unread; every other word below is named above.
- `d-lane-r29measure-3`'s cause: the frame record of zeros its fault returns through is not named; the edge (8 to 16 KiB
  in Linux, 16 to 32 KiB on this Mac) unbisected.
- The proposed instrument on Windows and on x86-64 (read below from the runtime's path; unrun).

## Item 3, continued (2026-12-01, from 00:00; the session stopped by the 5-hour limit at about 00:02, resumed 02:32)

**The instrument at each of the four builds, with R17 and with R17 undone** (`bin/instr4.sh`: the proposed case built
at the four builds with each runtime, each binary run once, judged as the run form's `.panics` arm judges, the pinned
words a substring of stderr and an exit other than 0; `ox/rooms/instr4-mac.txt`, `instr4-lx.txt`):

| | `-O2` | `-O0` | `--sanitize -O2` | `--sanitize -O0` |
|---|---|---|---|---|
| this Mac, R17 | met (2,015, 2 stacks) | met | met | met |
| this Mac, R17 undone | **unmet** (2,031, 1 stack) | **unmet** | **unmet** | **unmet** |
| Linux arm64 8 MiB, R17 | met (2,015, 2 stacks) | met | met | met |
| Linux arm64 8 MiB, undone | **unmet** (2,031, 1 stack) | **unmet** | **unmet** | **unmet** |
| Linux arm64 16 MiB, R17 | met (1,983, 2 stacks) | met | met | met |
| Linux arm64 16 MiB, undone | **unmet** (2,015, 1 stack) | **unmet** | **unmet** | **unmet** |

The bytes moved by build where the stacks' count did not (Linux 8 MiB with R17: 16,785,408 at `-O2` and the sanitized
builds, 16,777,216 at `-O0`), so the line leaves them out, as it leaves out the callbacks' count.

**Windows, read from the runtime's path (unrun).** The nested choice is one line common to every platform,
`runtime/parts/cbstack.c` (`hero_cb_decide`): `if (under != NULL && below - under->owner->stack->lo < here - lo) under
= NULL;`, only `below` read differently (`under->r_back` on Windows, the door's record less `HERO_CB_DOOR_BELOW`
elsewhere), and R17's sizing (`hero_cb_size_wanted`, `hero_cb_take`, the entry where the room ends) is the same code.
The 2752 nested case has no row in `tests/harness/platform_skips.hero` (`grep`: the one line naming 2752 is a comment
about eight other coroutine cases); since 243c it is judged on Windows, and the box read it at `-O2` 30 runs of 30 with
*"1791 callbacks, 2 stacks"* (243c's body, clang 23.1.1). The proposed case is that program and header unchanged, so it
needs no skip either; its count at the box's other three builds and on x86-64 (System V) is unread.

**Whether "2 stacks" can move by platform or level** (2870's lesson): **yes, it can**. Under R17 a nested callback
takes a stack of its own exactly when the outer callback's own frames between its entry and its door (`H`, on the
runtime stack) are more than C's frames between the outer entry and the nested one (`C`, on C's stack): the comparison
above with both sides C's room. Measured by the instrumented copy (`runtime-say/` printing both sides at the
choice; the same case built through it in `instr-say/` and `instr-say-lx/`): the margin `H − C` is **320, 464, 560 and 784 bytes** on this Mac
(`-O2`, `-O0`, `--sanitize -O2`, `--sanitize -O0`) and **304, 464, 272 and 496** in Linux arm64, the same under 8 and
16 MiB. So "2 stacks" holds at the eight arm64 builds by a few hundred bytes of frames, which another ABI (Windows x64's
shadow space and its door's machine frame, System V's), another compiler or another level can move, as 2870's pin
moved with the frame sizes of two functions. And with R17 undone the stack holds also the C frames above the outer
entry (`M`, about 7.8 KiB on this Mac at `-O2`, read by the same copy in the variant below), which is why it reads 1 stack: the case sees R17 only
while `0 < H − C ≤ M`.

**A variant meant to make both sides certain, built and NOT working** (`instrument2/`, kept as found): `outer` goes
200 calls of its own deep before its C call (to widen `H − C` by construction), and C takes 1 MiB of its own stack
(`__builtin_alloca`) before calling `outer` back (to widen `M` past it). With R17 it read 2 stacks; **with R17 undone it
read 2 stacks too**: the instrumented copy shows `outer` entered 7.8 KiB below the range's top, not 1 MiB, so the
alloca did not move where the runtime reads C's stack pointer at the entry (why is unread), and 200 calls deep put `H`
past `M`. So the line is not yet true everywhere by construction.

**What is pinned only where it is true, then**: the line as proposed is met at the eight arm64 builds under both
limits and red with R17 undone at all of them; its truth on Windows rests on the box's one `-O2` reading and on
x86-64 on none. **Recommended**: land it in push 5 with its header saying the margin it rests on (the numbers above)
and naming the readings owed, the box's four builds and the CI's x86-64 legs; a red there is the comparison moving
(the case then pins the wrong thing on that platform, not R17 undone), and its repair is the margin widened by
construction, `H` raised by a known number of the program's own frames and `M` by a C burn that the entry does see,
both unbuilt.
