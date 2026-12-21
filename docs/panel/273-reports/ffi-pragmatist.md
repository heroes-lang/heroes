# Panel 273, ffi-pragmatist's report (defect 3324), written as it goes

Seat: ffi-pragmatist, SOUNDNESS lane. Begun 16:31:05 CET 2026-12-19 (`date`).
Copy: `.claude/worktrees/273-ffi-pragmatist/`, detached at `4ff91abde` (`git -C <copy> log -1 --format=%h` read
`4ff91abde`, `git status --short` empty, 16:31:14). Scratch: `<copy>/build/p273-ffi/`, `TMPDIR` there on this Mac.
The review's shapes and scripts copied from `panel-273/build/p273-prep/review-r3321/` (`shapes/`, `build.sh`,
`runn.sh`, `shapes-run.sh`) into `<copy>/build/p273-ffi/review/` at 16:32.

## Status (updated as it goes)

- 16:31 copy made, three-stage build from the seed started.

- 2026-12-19 16:32: containers made. **A framing fact corrected**: `docker run --platform linux/amd64 ... heroes-linux:latest`
  refused, *"Unable to find image 'heroes-linux:latest' locally ... pull access denied"*, while `docker image inspect
  heroes-linux:latest --format '{{.Architecture}}'` read `amd64`; run without `--platform` it starts (a warning that the
  platform differs from the host's) and `uname -m` reads `x86_64`. So `273-ffi-pragmatist-amd64` is `heroes-linux` with no
  platform flag. Each container works in a copy of its own, `/w`, made from the mounted copy `/c` by
  `build/p273-ffi/sync.sh` (`build/`, root `heroes*` and `.git` left out), so the two never meet in one harness folder.
  The containers' clocks are UTC (one hour behind CET).
- 2026-12-19 about 16:36: this seat stopped with the coordinator's session. Resumed 2026-12-20 20:42 (`date`), on the
  coordinator's message: Docker restarted, the clock `273-clock` held by the coordinator until about 20:55, the Mac on
  battery (46%, discharging, at 20:41 by the coordinator's `pmset -g batt`).
- What survived (read 20:42): this Mac's `heroes-from-seed` and `heroes-s2` (stage 3 had not been written; built again
  from the surviving stage 2 at 20:42); in both containers all three stages, finished on 2026-12-19 after the stop:
  `--version` second line, arm64 and amd64 alike, seed `sources 6a6f271f7d98b0d9`, stage 2 `sources 66d3f5af643abfd2`,
  **stage 3 `sources 7054be7c6f54261f`, the tree's key**; so the containers judge with `heroes-s3-linux-<arch>`.
- 21:22 the route's version 2 (below) written; patch rewritten, `git apply --stat` 13 files, 602 insertions, 4 deletions.
  21:24 this Mac's stage built from the route's tree, `heroes-next`, `--version` `sources 7b0dc3ce41279867`, the route
  tree's own key by the hook's mirror (`provenance.tree_sources`, same reading). The Mac went from battery (42%,
  discharging) to **charging** between 21:22 and 21:23 (`pmset -g batt`); no reading of this report is a clock
  (Q14's are instruction counts), so nothing straddles.
- 21:26 **a red to read**: Linux x86-64 (emulated), version 1, `fixedbugs-3244-...-named-whole` at `-O2` exited 139
  with nothing said (below, being rerun against the control).
- 21:37 read: the tree's own runtime does the same on that leg (17/30), so it is not the route's (§ The defects' cases).
- 22:34 both containers stopped (`docker stop`, `Exited (137)`), left in place; their removal is the author's to ask.
- 22:36 patch written again, unchanged since 21:22 by `cmp`; `git apply --stat` 13 files, 602 insertions, 4
  deletions; `git apply --check` against the main checkout (`ffb661b84`) silent. This Mac at 24%, discharging.
- **At hand-back (22:37) the net's own tests under `heroes-next` were still running** (started about 21:38, no `FAIL`
  line among the lines printed so far, `build/p273-ffi/mac-v2/net-own.txt`); their count is **unread**, and the 58
  `not_this_tree` failures of the earlier run, made by a stage-3 compiler older than the route's tree, are not a reading
  of the route.
- **Corrected 22:38**: they ended: **`842 tests, all passed`** under `heroes-next` (`sources 7b0dc3ce41279867`),
  `build/p273-ffi/mac-v2/net-own.txt`, the three new Windows skips and the count 52 among them.
  The Mac back on battery since about 22:16 (35%, discharging, `pmset -g batt` at 22:16:24); nothing timed.

## Q1: the report today, Linux (control at `4ff91abde`, stage 3 `sources 7054be7c6f54261f`)

Run 2026-12-20 20:42 to 20:45 by `build/p273-ffi/shrun.sh` (the review's `build.sh` and `runn.sh`, the tree's runtime
`/w/runtime`, plain, 5 runs per level), outputs `build/p273-ffi/{arm64,amd64}/control-shapes.txt` in my copy. Three
shapes, each `main.hero` the review's `c-nocfi` byte for byte, `shape.h` under `build/p273-ffi/shapes/`:
`c-nocfi` (the review's, copied), `k-keepfp` (the same routine keeping the caller's frame register and, on AArch64, the
link register: no `xorl %ebp,%ebp`, no `mov x29/x30, xzr`), `n-notype` (`c-nocfi` with no `.type` and no `.size`).

| shape | arm64 -O0 | arm64 -O2 | x86-64 -O0 | x86-64 -O2 |
|---|---|---|---|---|
| `c-nocfi` | `in heroes_c` 5/5 | `in heroes_c` 5/5 | `in heroes_c` 5/5 | `in heroes_c` 5/5 |
| `k-keepfp` | `in main.leaf, inside the recursion of main.down` 5/5 | `in main.down` 5/5 | **`in main.down` 5/5** | `in main.down` 5/5 |
| `n-notype` | no name 5/5 | no name 5/5 | no name 5/5 | no name 5/5 |

Every run exit 134. The defect reproduces at this tree on both architectures, as the brief inferred from the code.
**A neighbour the defect does not name**: `k-keepfp` on x86-64 at `-O0` says `main.down` with no recursion clause where
`main.leaf` called the routine (the frame-record walk starts from `leaf`'s own `rbp` and so reads `leaf`'s return
address into `down`, skipping `leaf`); AArch64 names `leaf` because its link register still holds the return address.
`down`'s frame is live, so this is not the dead-frame class, but it is not the name 3321's cases pin at `-O0` (`.leaf`).
`n-notype` confirms the brief's reading of `symbols.c:205-206`: with no `STT_FUNC` covering the pc the report names
nothing, which is route (c)'s output, today, on both.

## Q3: route (b)'s stale word, measured in C

`build/p273-ffi/stale/stale.c` (Linux only), built by `stale/run.sh` with clang 22.1.8 `-O0`/`-O2 -g
-fno-omit-frame-pointer -fno-optimize-sibling-calls` (the program's own level words' two that bear on frames). Stand-ins
for the program's functions live in a section `hsec`; a SIGSEGV handler on a 256 KiB alternate stack answers three ways:
SCAN (route (b): the first word above the fault that points into `hsec`, read from the page above the faulting address,
since the page the fault touched is unmapped), CALL (route (b) with a proof: the first such word whose preceding
instruction is a direct `call`/`bl` to the function the pc stands in), PRO (route (e) below: the faulting function's
own instructions read from its start to the pc). Modes: `fresh` (no stale words), `smear` (each depth first calls
`other`, whose callee leaves 2 KiB of words into `other` below the live frames, then `leaf` calls defect 3324's
routine), `callv` (one routine `heroes_v(n, bytes)` with no table and a frame of `bytes`, called with 64 from `otherv`,
whose own frame is 512 bytes, then with 3,072 from `leafv`: the dead return address follows a real call to the very
function that faults). 5 runs each, 2026-12-20 20:43 to 20:45, `stale/arm64/result.txt` and `stale/amd64-result.txt`:

| mode | arch | level | SCAN | CALL | PRO |
|---|---|---|---|---|---|
| fresh | both | both | `leaf` 5/5 | `leaf` 5/5 | `leaf` 5/5 (slot sp+0xc08) |
| smear | both | both | **`other` 5/5, dead** | `leaf` 5/5 | `leaf` 5/5 |
| callv | both | both | **`otherv` 5/5, dead** | **`otherv` 5/5, dead** | REFUSED 5/5 (`sub %rsi,%rsp` / `sub sp,sp,x1` unknown) |

So a scan names a dead frame every time stale words lie below the live one, and the "instruction before is a call to
the faulting function" proof does not refuse it once the dead word came from a real earlier call of the same function:
SCAN named a dead frame in 20 runs of 20 under `smear` and 20 of 20 under `callv` (5 runs, 2 levels, 2 architectures
each), CALL in 20 of 20 under `callv`. A frame record chaining to the stack's top proves nothing either: the dead record of a callee
that returned points into its caller's live record (by construction, unrun as a separate check). **Route (b) is unsound
in each form measured here.**

## Q1 and Q11: this Mac and Windows, today

**This Mac** (Darwin arm64, stage 3 `sources 7054be7c6f54261f`, `heroes build <shape> -O0|-O2`, the binary run 5 times
under `timeout 30`, stderr cut at 4,000 bytes, 2026-12-20 20:46, `build/p273-ffi/mac/`). The Mach-O form I wrote,
`build/p273-ffi/shapes/m-nocfi/shape.h`: `_heroes_c`, `.private_extern` for ELF's `.hidden`, no `.type` and no `.size`
(Mach-O has neither), the same instructions (3,072-byte frame, `x29` and `x30` zeroed), no `.cfi_*`. Darwin's assembler
took it. **Its unwind entry**: `otool -l` lists both `__unwind_info` and `__eh_frame` sections in the binary;
`objdump --unwind-info` gives `_heroes_c` (at `0x4e230` by `nm -n`, a local `t` symbol after the link) the second-level
entry `function offset=0x0004e230, encoding[7]=0x00000000`, compact encoding 0, *no unwind information*, so the
function has an entry that describes nothing. Results:

| shape | -O0 | -O2 |
|---|---|---|
| `m-nocfi` | `panic: stack exhausted in heroes_c` 5/5 | `in heroes_c` 5/5 |
| `m-keepfp` (x29, x30 kept) | `in main.leaf, inside the recursion of main.down` 5/5 | `in main.down` 5/5 |

So **the defect is not Linux's alone**: Darwin says the C name too, through `dladdr` (`stack.c:802-810`), which answered
for a local, non-exported symbol of the executable. The brief's question whether `dladdr` answers a nearer preceding
symbol for a pc it cannot name is not settled by this run (it named the right one); unrun.

**Windows**: unrun; the box was not started (this seat's routes do not touch the Windows arm, below). What the code says
at this tree: the vectored handler writes `panic: stack exhausted\n` and nothing else on `EXCEPTION_STACK_OVERFLOW`
(`stack.c:2214-2219`, read 20:46), enters no walk (its comment :2205-2208, defect 3252), so the shape would read no
name there under every route; defect 3319 stays open beside it.

## The route this seat builds: (e) + (c), "the first frame read from the function's own instructions, else no name"

**A route nobody listed (Q5).** What has to be true for a route that needs no record and no scan: that the faulting
frame can be described at the pc from something known before the fault. The FDE is one such thing; **the function's own
bytes are another**. A stack runs out at the first touch of a frame, in a prologue or at the first store below the room a
prologue made, so the instructions from the function's first byte (its `STT_FUNC` symbol, exact on Linux) to the pc are,
in the usual shape, a prologue: `push`, `sub $imm`, `stp x29,x30,[sp,#-N]!`, `sub sp,sp,#imm`, a zeroing. Reading them
straight, refusing any branch, any unknown instruction, any `sub` of a register, any return address lost before saved,
gives exactly the row a table would have written: CFA = sp + what the prologue moved, return address where the call or
the `stp` put it, the caller's frame register where it was saved. This is what a debugger does with a function that has
no table (instruction emulation of the prologue), restricted to the straight-line case so that it is a proof rather than
a guess. Measured in C first (`stale.c`'s PRO column above): the live slot 20/20 in `fresh` and `smear`, REFUSED 20/20 in
`callv`, never a dead frame.

**The patch** (`ffi-pragmatist-route.patch`, `git apply --stat`: 5 files, 270 insertions, 3 deletions, read 20:56):
- `runtime/parts/prologue.c` (new, 217 lines with its module doc): `hero_prologue_row(pc, &row)`, compiled only under
  `HERO_CFI` (Linux x86-64 and AArch64); at most `HERO_PROLOGUE_STEPS` 64 instructions; reads bytes only inside
  `[function start, pc)`, each instruction's whole length checked before its bytes are read.
- `runtime/parts/symbols.c`: `hero_own_function_start`, the start of the `STT_FUNC` of nonzero size covering the pc, only
  in a `PT_LOAD` segment that is both `PF_X` and `PF_R` (an execute-only text is never read in the handler).
- `runtime/parts/stack.c`: `hero_stack_up_through_c` takes the prologue's row where `hero_own_cfi_row` has none, for
  the first frame only; every later frame is the table's as before, and `hero_stack_c_step` checks the synthetic row as
  it checks a table's (CFA strictly above, on a word, inside `[lo - window, hi)`). Route (c) in three reports: stack
  exhausted, a dead handle, a null pointer drop a `who` that is not a Heroes function, as the other four reports already
  do (`stack.c:1581`, `os.c:603`, `stack_check.c:89`, `frame.c:227`), so **the seven reports answer one rule**; and the
  comment `stack.c:2031-2035` is made true by correcting the code to it, under its date (panel 156's R2 had asked the
  opposite direction; this is the place a reader must check).
- `runtime/runtime.c`: the include, after `cfi.c`. `runtime/parts/cfi.c`: its WHERE IT DOES NOT ANSWER updated.
- Nothing under `compiler/`, nothing in `heroes_runtime.h`, **no emitted C moves**: a program pays nothing per call into
  C, at any level, on any platform (Q14 for this route: zero statements, zero instructions; the blessed emissions do not
  move, since the runtime's `.c` is not part of an emission; unrun: the `emission` suite under the route, owed by the
  landing lane).
- **Read again for version 2 (below), 21:22**: `git apply --stat` 13 files, 602 insertions, 4 deletions:
  `prologue.c` 315 lines, `symbols.c` +45, `stack.c` +21, `runtime.c` +6, `cfi.c` 4 changed, the three cases and their
  header (+195: 72 + 12 + 111), `platform_skips.hero` +20. The stage built from it: `sources 7b0dc3ce41279867` on this Mac
  (`heroes-next`) and in Linux arm64 (`heroes-r-linux-arm64`, 21:37), the route tree's key.

### Q1 and Q15 under the route, Linux arm64 (2026-12-20 20:54 to 20:56, stage 3 `sources 7054be7c6f54261f` with the
route's runtime `/w/runtime` handed to `build.sh`; control = the tree's runtime kept as `/w/rt-base`)

Four more shapes beside the three above, each `build/p273-ffi/shapes/<name>/shape.h`: `v-dynframe` (the frame sized by a
register, `sub %rax,%rsp` / `sub sp,sp,x9`), `r-nocfirec` (the routine calling itself, no base case, under one Heroes
call), `t-calltable` (the routine, 16-byte frame, no table, calling `heroes_tab`, C with a table and a 3,072-byte frame,
which runs out), `x-nullnocfi` (a null read right after the routine's prologue; `leaf` called once from `main`).
5 runs per cell, every one exit 134; `build/p273-ffi/arm64/route-shapes.txt`:

| shape | control -O0 | control -O2 | route -O0 | route -O2 |
|---|---|---|---|---|
| `c-nocfi` (the defect) | `in heroes_c` | `in heroes_c` | **`in main.leaf, inside the recursion of main.down`** | **`in main.down`** |
| `k-keepfp` | `in main.leaf, inside the recursion of main.down` | `in main.down` | same | same |
| `n-notype` | no name | no name | no name | no name |
| `v-dynframe` | `in heroes_c` | `in heroes_c` | no name (refused) | no name |
| `r-nocfirec` | `in heroes_c` | `in heroes_c` | no name | no name |
| `t-calltable` | `in heroes_tab` | `in heroes_tab` | no name | no name |
| `x-nullnocfi` | `..., called from heroes_c` | `..., called from heroes_c` | **`..., called from main.leaf`** | **`..., called from main.main`** |

The defect's shape now reads exactly what defect 3321's cases pin per level (`.leaf` at `-O0`, `.down` at `-O2`, the
machine's frame, spelled by the same speller as every other report), **and the recursion clause is found** (Q12):
`hero_stack_names` climbs through the same `hero_stack_up_through_c`, whose step hands back the caller's frame register
from the slot the prologue saved it in. Every shape the reading refuses falls to no name rather than the C name. At
`-O2` the null read names `main.main`, `leaf` inlined into it: the live frame that called.

### This Mac under the route (20:57, same build and run as above, `build/p273-ffi/mac-route/`)

| shape | -O0 | -O2 |
|---|---|---|
| `m-nocfi` | **no name** 5/5 (was `in heroes_c`) | **no name** 5/5 |
| `m-keepfp` | `in main.leaf, inside the recursion of main.down` 5/5 (unchanged) | `in main.down` 5/5 |

The prologue reading is compiled only under `HERO_CFI` (Linux), so on Darwin the route is (c) alone: the C name gives
way to no name, never to a guess. Darwin's ABI keeps a frame record in every function, so a Darwin routine that zeroes
`x29` is outside that ABI; reading Darwin prologues would need `dladdr`'s `dli_saddr` as the start, whose answer for a
non-exported symbol is a question (it named a local `t` symbol right here), so it is not proposed.

### Version 2 of the route (21:15 to 21:22): the premise the straight reading rested on, given a test

Version 1 rested on a premise about the world, not the value: *the pc is reached only by the straight line from the
symbol's first byte*. A loop whose back edge lands inside that line has moved the stack pointer once per pass, and one
pass of the prologue then says less than the stack holds. Shape `l-loopback` (`push`/`stp`, the frame registers zeroed,
then `1: sub 16; store; b 1b`) is the falsifier; its control reads `in heroes_c` 5/5 at both levels on arm64. Three
changes, each a refusal (`.claude/rules/module-shape.md` § A narrowing asks the value):
- `hero_own_function_bounds` (`symbols.c`, replacing `hero_own_function_start`): answers only where **exactly one**
  `STT_FUNC` of nonzero size covers the pc (aliases at one first byte counted once) and its **whole extent** lies in one
  `PT_LOAD` that is `PF_X` and `PF_R`; a function longer than 64 KiB (`HERO_PROLOGUE_SPAN`) is refused.
- `hero_prologue_reentered`: the rest of the function, pc to end, searched for a direct branch or call whose target
  lies in `[start, pc]`; AArch64 every word as `b`/`bl`/`b.cond`/`cbz`/`cbnz`/`tbz`/`tbnz`; x86-64 **every byte
  offset** as `EB`/`7x`/`E0-E3`/`E8`/`E9`/`0F 8x`, since the reader cannot find the boundaries of instructions it does
  not know, so a byte run that only looks like a branch refuses too, the safe way.
- `hero_prologue_called` (`stack.c:991`, after the first step): the instruction before the return address the row
  yields must be a direct call of the function's first byte or a call through a register (x86-64 `E8`, `FF D0-D7`,
  `41 FF D0-D7`; AArch64 `bl`, `blr`), each read only after `hero_own_readable_code`. An entry jumping in from another
  routine, which a search of this one cannot see, is refused where it was reached by a direct call.
What stays assumed, said once: **no indirect jump lands inside the straight line**.

Linux arm64, version 2, stage 3 `sources 7054be7c6f54261f` with `/w/runtime` = version 2 (21:17 to 21:19,
`build/p273-ffi/arm64/route2-shapes.txt`), 5 runs per cell, every one exit 134: every cell of the table above unchanged,
and `l-loopback` **no name** at both levels (control `in heroes_c` 5/5 at both). Linux x86-64 version 2: below, the same.
**The premise left assumed, broken on purpose** (22:16 by the file's time, `build/p273-ffi/arm64/i-indirect.txt`): `i-indirect` is
`l-loopback` with its back edge an indirect jump (`adr x9, 1b; br x9`; x86-64 `lea 1b(%rip),%rax; jmp *%rax`), which
the search cannot see, so the straight reading accepts and gives a row one pass deep. **No name 5/5 at both levels**
(control `in heroes_c` 5/5 at both): the slot that row names holds a stored `n` or a word never written, which no
call precedes, so the call check (or the step's bounds) refuses. The premise's death costs a name, not a false one, in
this shape; a loop that stores a real return address into that very slot is the falsifier left (not built).

A neighbour at depth one, `s-sharednocfi` (21:28 by the file's time, `build/p273-ffi/arm64/so-shape.txt`): the defect's routine exported
from `libnocfi.so` built with `-fno-asynchronous-unwind-tables -fno-unwind-tables`, linked by hand. **No name 5/5 at both
levels under the route and under the control alike**: the executable's own symbol reader is the only one the handler
asks, so a shared object's routine had no name to print before the route and has none after. The route reaches the
executable's own text alone (its module doc says so); naming the Heroes caller of a no-table routine in a `.so` would
need a symbol reader for shared objects safe in a handler, which no route on the table offers.

## Q9: route (a)'s state read from the handler, disassembled (this seat does not build (a); it prices it)

A binding's C, `build/p273-ffi/tls/binding.c`, includes `heroes_runtime.h` and does what route (a) would: the bracket
`was = hero_entered; hero_entered = here; c_callee(); hero_entered = was;` and a handler's `return hero_entered;`.
Built at `-O0` and `-O2` against today's header and against a copy whose line 1144 reads `extern _Thread_local const
HeroPlace *_Atomic hero_entered;` (`tls/atomic/`). **clang accepted all eight builds on each platform with `-Wall
-Wextra`, no warning** (Mac 20:54, both containers 20:55). Access sequences, read from `otool -tV` and `objdump -dr`:

| platform | today's header (plain pointer) | `_Atomic` header |
|---|---|---|
| Linux x86-64 (PIE, the image's default) | initial-exec: `mov hero_entered@GOTTPOFF(%rip),%rax; mov %fs:(%rax),%rax`, no call | load `mov %fs:`, **store `xchg %rdi,%fs:(%rbx)`** (seq_cst, a locked instruction) twice per bracket |
| Linux arm64 | initial-exec: `adrp/ldr` of `GOTTPREL`, `mrs tpidr_el0`, `ldr [x9,x8]`, no call | `ldar` and `stlr` |
| Linux arm64, `-fsanitize=memory` | the same IE sequence plus MSan's shadow check of the loaded value (`eor` with `0xb00000000000`, `cbnz` to `__msan_warning_with_origin_noreturn`) | (not built) |
| Darwin arm64 | **a call per access**: `adrp/ldr` of the TLV descriptor, `ldr x9,[x0]`, `blr x9` (`_tlv_get_addr`) | the same call, then `ldar`/`stlr` |

- **Allocation, lock, fault.** On Linux the executable's thread-locals are static TLS, laid out in every thread's block
  when the thread is made, `pthread_create` by C included: an IE or LE read is a load at a fixed offset from the thread
  pointer, no allocation, no lock, no fault on a thread that never touched it. On Darwin the read goes through
  `_tlv_get_addr`, whose first call on a thread for an image allocates that thread's block (an inference from dyld's
  design, unrun here); the handler already reads `hero_stack_lo`/`hi` the same way, so a new read of the same image is
  **the same kind, not another**: no new hazard class, and the existing one (a C thread with its own `sigaltstack`
  that never entered the runtime) is shared. Windows: implicit TLS through `_tls_index`, allocated at thread creation
  for the executable, read in the code (`cbstack.c:2344-2352`), unrun on the box.
- **C's letter (7.14.1.1p5).** Reading a plain `_Thread_local` pointer from a handler is undefined by the letter; an
  `_Atomic` pointer is lock-free on all three (`_Static_assert(ATOMIC_POINTER_LOCK_FREE == 2)` compiled on the Mac and
  both containers, 21:00). **The ABI does not move**: same symbol (`nm` shows `U _hero_entered` either way), same size
  and alignment; a binding compiled against today's header links against an `_Atomic` definition. **The price moves**:
  every plain `=` a program's or a binding's C writes becomes seq_cst, two `xchg` per bracket on x86-64. A defined read
  that costs nothing would need `atomic_store_explicit(..., memory_order_relaxed)` in the emitted bracket (plain `mov`
  on both architectures; unrun here) or a `volatile sig_atomic_t`-sized slot, which a pointer is not.

### Linux x86-64 (emulated) under the route (20:54 to 21:01, `build/p273-ffi/amd64/route-shapes.txt`)

Every cell as arm64's above but two: `t-calltable` at `-O2` read **no name 2/5 and `in main.down` 3/5** under the route,
and **`in heroes_c` 4/5 and `in heroes_tab` 1/5** under the control. The fault lands in one of two functions by where the
guard falls (x86-64's `call heroes_tab` pushes a return address inside `heroes_c`, which AArch64's `bl` does not): in
`heroes_c`'s prologue or its `call`, the prologue reading proves `down`'s frame (leaf inlined); in `heroes_tab`, the
table steps out to `heroes_c` at a return address, the reading is for the first frame only, and nothing is named.
Each message is true of its run; the control's two names were each the C function.

**Version 2 on Linux x86-64** (synced 22:18, ended 22:30, `build/p273-ffi/amd64/route2-shapes.txt`), 5 runs per cell,
every one exit 134: every shape as version 1, `t-calltable` at `-O2` no name 4/5 and `in main.down` 1/5 (the live
frame, as above); **`l-loopback` and `i-indirect` no name 5/5 at both levels**, their controls `in heroes_c` 5/5 at
both. So version 2 reads the same on both architectures, and no cell of either names a function that is not on the
stack.

### The defects' cases under the route (stage 3 `sources 7054be7c6f54261f`, the route's runtime)

Three cases added (`tests/golden/run/fixedbugs-3324-*`, header `fixedbugs-3324-no-frame-description.h`: Linux the
defect's top-level assembly with no `.cfi_*`; Darwin a frame record, its ABI's; Windows plain C and skipped by
`tests/harness/platform_skips.hero`, three rows and the net's own test's count 49 to 52), each `-O0` line pinning
`.leaf` (the stack ones with the recursion clause, `inside the recursion of <case>.down`) and its `!panic at -O2:` line
the frame the machine has, `.down` or, for the null read, `.main`. Count lines, `harness: N passed, 0 failed` each:

| narrowed to | this Mac (21:04) | Linux arm64 run (21:08) | Linux arm64 msan (21:08) | Linux x86-64 run | Linux x86-64 msan |
|---|---|---|---|---|---|
| `fixedbugs-3324` | 3, 0 | 3, 0 | 3, 0 | 3, 0 | 0 told apart |
| `fixedbugs-3321` | 9, 0 | 9, 0 | 9, 0 | 9, 0 | 0 told apart |
| `fixedbugs-3322` | 1, 0 | 1, 0 | 1, 0 | 1, 0 | 0 told apart |
| `fixedbugs-3323` | 1, 0 | 1, 0 | 1, 0 | 1, 0 | 0 told apart |
| `fixedbugs-3244` | 7, 0 | 7, 0 | 7, 0 (3 readings told apart, each `heroes run`'s `!called:` lines at -O2, which the leg says are expected) | **6, 1** (below) | 3 told apart, as arm64's |

The x86-64 columns are version 1 (ended 22:14:49 by its `date`, emulated: `/proc/cpuinfo` reads `VirtualApple @ 2.50GHz`, Rosetta).
**Its one red is not the route's.** `fixedbugs-3244-a-callback-into-a-packages-function-exhausting-the-stack-is-named-whole`
at `-O2` *exited 139 saying* nothing. Built by `build.sh` against the tree's runtime (`/w/rt-base`), version 1 and version
2 (`build/p273-ffi/case3244.sh`, `alt3244.sh`), run 10 times each and then 30 times each interleaved (21:30 to 21:37 by the files' times,
`build/p273-ffi/amd64/{case3244,alt3244}.txt`): exit 139 with nothing said **control 3/10 and 17/30, version 1 4/10 and
16/30, version 2 7/10 and 19/30**, every other run `stack exhausted in slot.go_deep`; `-O0` 10/10 named for all three.
On Linux arm64 the same three binaries read **30/30 named each, no 139** (`arm64/alt3244.txt`). So the tree's own
runtime dies silently on this case under emulated x86-64 in about half the runs; 26/40 against 20/40 for version 2 is
not a difference a sign test resolves (unrun as a test; said as a question). Whether the CI's native x86-64 leg sees it
is unrun; nothing filed (the brief forbids a GitHub write); **the coordinator is told it here**.
**Version 2, judged by the stage built from the route's own tree** (`sources 7b0dc3ce41279867`; this Mac
`heroes-next`, 21:26 to 21:38 by the files' times, `build/p273-ffi/mac-v2/`; Linux arm64 `heroes-r-linux-arm64`, 21:51 to 22:24,
`build/p273-ffi/arm64/route2-harness/`): `fixedbugs-3324` 3, 0; `-3321` 9, 0; `-3322` 1, 0; `-3323` 1, 0; `-3244` 7, 0,
on this Mac and in the arm64 run form alike; the arm64 msan leg 0, 0, 0, 0 and 3 readings told apart (3244's, as
version 1's); this Mac's `runtime` suite **22 passed, 0 failed**. Linux x86-64 under version 2: the shapes below; its
cases were judged under version 1 only.

Outputs: `build/p273-ffi/mac-harness/`, `build/p273-ffi/{arm64,amd64}/route-harness/`. The three new cases were
written after the route and judged only with it; that they fail without it is shown by the shapes' control runs above
(the same instructions), not by a harness run of the cases against the tree's runtime (unrun).

## Q14: the price per call into C, counted (Linux arm64, callgrind 3.24.0 installed by `apt-get`, 21:07 to 21:08)

`build/p273-ffi/price/`: a loop calling one `noinline` trivial extern (`heroes_trivial(n) = n + 1`) 1,000 and 2,000
times, its C emitted by stage 3 and built with the compiler's own level words (read from a build's `link-words.rsp`,
as the review's `build.sh` does); "bracket" is the same C with route (a)'s bracket written by hand around the call
(`const HeroPlace *hero_was = hero_entered; hero_entered = &hero_here; <call>; hero_entered = hero_was;`, panel 271's
`around`, three statements added to the block today's `extern_call.hero` writes: `{ static const HeroPlace hero_here =
{...}; t7 = heroes_trivial(t6); if (hero_c_watched != 0) hero_c_returned(&hero_here, "heroes_trivial"); }`). Marginal
= (Ir at 2,000 - Ir at 1,000) / 1,000, one iteration being the loop, the call and the trivial body:

| emitted C | -O0 per call | -O2 per call |
|---|---|---|
| today (and **this route**: the emitted C is today's byte for byte) | 43.0 | 7.0 |
| route (a)'s bracket | 56.0 (**+13.0, +30%**) | 10.0 (**+3.0, +43%**) |

The same loop linked with this route's runtime read the same marginals, 43.0 and 7.0 (`price/arm64-route.txt`); its
totals at `-O2` differ by a constant 6,727 instructions at 1,000 and at 2,000 alike, which `callgrind_annotate` puts in
`__vfscanf_internal`, `strtoul` and `getdelim` (the start's read of `/proc/self/maps`, whose text moves with the
addresses), not in the loop. **This route adds nothing to any call into C; route (a) adds 3 instructions to the cheapest
call at -O2 and 13 at -O0**, to every extern call of every program, for a report written once in a process's life.

## Q2 and Q6 to Q8, Q10, Q13: reach and state, under each route

**What enters C, and what each route must reach to answer it.** Route (a) answers only for an entry it brackets, so its
reach is a list to keep complete: an `extern` call (`extern_call.hero`), a call through a function value
(`ops.hero:172-174`), a library function's own externs (whose `hero_here` is **a stack copy, `= *hero_caller;`**,
`stop_place.hero:100-103`: a bracket pointing `hero_entered` at it leaves a pointer into a dead block after a jump that
skips the restore, so (a) would have to record `hero_caller` there instead), the platform layer's doors (externs of
`hero_os.h`), the runtime's own calls of the C library on the program's behalf (no emitted call site at all), and a
callback's return into C. **This route reads no record**: the first frame is read from the faulting function, however C
was entered, so there is no list of entries to keep complete and nothing a door can forget (by construction; the
entries above were read in the code, not each run).

**Q6, a jump over the bracket**: this route keeps no state a jump can leave stale. The 16 watchdog cases under the route,
Linux arm64 (21:12, `build/p273-ffi/arm64/route-watchdog/`): run form **14 passed, 0 failed**, msan **14 passed, 0
failed**, the two `fixedbugs-2919-...-beside-boost-runs` skipped (*"cannot find -lboost_context"*, the image lacks it).
Defect 3325's case (`fixedbugs-a-raw-installed-watchdog-jumping-out-of-callbacks-that-call-c-runs-on-either-stack`)
is among the 14 passed in both legs; its CI flake is not reproduced here (one reading, nothing filed).
Version 2 with the route's own stage `heroes-r-linux-arm64` (`sources 7b0dc3ce41279867`, ended 22:34,
`build/p273-ffi/arm64/route2-watchdog/`): run form **14 passed, 0 failed**, msan 0 readings told apart, the same two
Boost cases skipped.

**Q7 and Q8, threads, stacks and callbacks**: nothing is per thread. The bounds the synthetic row is checked against are
the guard's own, `[lo, hi)` of the stack that ran out (thread, callback's carved stack, coroutine's), and
`hero_stack_c_step` refuses a CFA outside them, so a reading can never name a frame on another stack (by the code; the
stale shapes above run on the thread's stack only). **A coroutine shape I built does not reach the question**:
`build/p273-ffi/shapes/co-nocfi/` (defect 2870's `gs_run`, a callback recursing and calling the routine) names
`main.leaf, inside the recursion of main.down` with **both** runtimes, 5/5 at each level; a copy of the tree's runtime
instrumented to print the fault's pc (`build/p273-ffi/dbg-edit.py`) shows why: the fault is in the runtime's own
callback door, `hero_cb_door_open` at `-O0` and `hero_sig_ranges_seen` at `-O2`, which have tables (C a callback calls
runs on the stack C called the callback on, spec :341). A shape whose no-table routine faults on a coroutine's stack is
**unrun**; so are the `pthread_create` thread calling back and the nested callback (Q7, Q8).

**Q10, shared objects**: a routine with no table in a shared object, found at start or `dlopen`ed later, reads **no name
under every route but (a)**, today included: `hero_own_symbol` and `hero_own_function_start` read the executable's
symbols alone (a loader's lock forbids `dladdr` in the handler on Linux), so `first` is NULL and the prologue reading
refuses (by the code; the `n-notype` runs above exercise the same `first == NULL` path, a `.so` shape itself is unrun).
**Corrected 22:18**: the `.so` shape is run since, `s-sharednocfi` (§ Version 2 above): no name 5/5 at both levels,
route and control alike, on Linux arm64; `hero_own_function_start` is `hero_own_function_bounds` in version 2.

**Q13, the other reports**: the route changes the climb every walk shares, so `stack.c:1580` (a fault passed on),
`:2050` (dead handle), `:2063` (null), and `os.c:598` (the crash handler) gain the prologue reading wherever a fault's
`sp` is given; `stack_check.c:87` passes `sp = 0` and is unchanged; `frame.c:225-229` walks nothing and is unchanged.
Measured: the null arm, `x-nullnocfi`, `called from heroes_c` to `called from main.leaf` (`-O0`) and `main.main`
(`-O2`) on both Linux architectures; and the three arms that printed a C name now drop it as the other four do.

## Q4, Q16, Q17

- **Q4**: today two of the three printing reports say something false of a C name: `called from heroes_c` for a fault
  *inside* `heroes_c`, which called nothing; `in heroes_c` is true of the pc but stands where the sentence names the
  program's function, which the classes call `blocking` (3324) where they call no name `adjacent` (3323). **The rule is
  `:2034`'s, made true**, and the seven reports answer it. Under this route (c) is paid only where no proof exists: in my
  runs, the register-sized frame, the recursion of no-table routines, a no-table caller of a tabled callee, a function
  with no `.type`/`.size`, Darwin's no-record routine.
- **Q16**: no sentence of the spec moves (`grep -c 'stack exhausted' spec/heroes-spec.md` 0 at this tree, per the brief;
  :202's *"saying why"* still holds of `panic: stack exhausted`). No diagnostic class. What the lane gave up that would
  have mattered here: a blind reader's judgement of no name against `in heroes_c` for the residue (c) keeps, and the
  price of a Go-like wording that names both (*"inside the C function `heroes_c`, called from `main.leaf`"*), which is
  a new message and the spec-warden's and the llm-ergonomist's to price, not this lane's.
- **Q17**: R1's *"called from ... is best effort"* stands for *which* frame (it moves with `-O`, and the route keeps
  that: `.leaf` at `-O0`, `.down` at `-O2`). It needs one sentence amended: best effort names **only a function of the
  program**, and where none is established it names none; four reports already obey that and this route makes the other
  three. Not a repeal.


## Verdicts (written 22:17)

Standing ground: design.md §1.11 and §4.19 (every package reaches the platform through the FFI, so a report about a
fault inside C is a report about every binding), §1.12 (robustness: a false message is the `blocking` class, a missing
one `adjacent`), and the runtime's own rule at `stack.c:2031-2035`, which the code broke.

| route | verdict | why, in one line |
|---|---|---|
| (b) scan for a return address | **veto, on soundness** | named a dead frame in 40/40 runs with stale words; the call proof still 20/20 dead (`callv`); a false name is the defect's own class |
| (a) per-call bracket on `hero_entered` | **object** (no ABI veto: same symbol, size, alignment; `_Atomic` links against today's bindings) | +3 instructions per call into C at `-O2`, +13 at `-O0`, on every call of every program, for a report written once; a TLV call per access on Darwin; the library's `hero_here` is a stack copy a jump leaves dangling; C11's letter needs `_Atomic`, whose plain stores are `xchg` on x86-64 |
| (c) name only a program's function, else none | **approve, as the floor** | the seven reports answer one rule; four already did |
| (e) + (c), this seat's route | **approve with conditions** | the first frame proven from the function's own bytes; emitted C byte-identical, zero per call; no dead frame in any shape built |

**Conditions on (e) + (c)**: (1) the landing lane runs `runtime`, `emission` and `run` whole on this Mac and the CI's
four legs judge it, the native x86-64 leg read case by case on 3244's `-O2` (above); (2) the premise left assumed,
*no indirect jump lands inside the straight line*, stays written as a falsifiable claim in `prologue.c`'s doc (it is)
and gains the `i-indirect` shape as a committed case pinning *no name*, so the call check's backstop has a test that
fires. Not done in my patch: `!panic:` is a substring (`tests/harness/expectation.hero:15`), so `stack exhausted` passes
`stack exhausted in heroes_c` too, and pinning a report that names nothing needs a form of the harness that says where
the message ends, which the landing lane prices; (3) the residue is said where (c) answers it: a `.so`'s routine, a register-sized frame, a routine that calls
before its frame is made, Darwin's no-record routine, all read *no name*, defect 3323's class, never a C name.

**Would change my verdict**: on (e), one shape, any platform, where the reading plus the call check accepts a slot
that is not the live return address (it then names a frame that may be dead: I would veto my own route); on (a), a
measurement that its bracket costs nothing at `-O2` with relaxed stores *and* a design that keeps the library's place
out of the stack copy, and a panel ruling that the residue above is worth a per-call price (then approve with
conditions, consulted only after (e) refuses).

**Prediction to score**: at the push that lands (e) + (c), the three `fixedbugs-3324` cases pass at both levels on the
CI's Linux x86-64 and arm64 legs and on Darwin (Windows skipped by name), and no shape built during M-delivered-toolchain
makes the route name a function that is not on the stack. Falsified by one such shape, or by a CI Linux leg red on a
3324 case.

**Answered by measurement**: Q1 (Linux both, this Mac), Q3, Q9, Q14, Q15, Q6 (watchdog, arm64), Q10 (a `.so` shape),
Q12 (the recursion clause), Q13 (the null arm). **By reading the code, not run**: Q2's entry list, Q7 and Q8 (threads,
carved stacks), Q11 (Windows: the box was not started; this route compiles nothing there). **Left unrun**: a no-table
routine faulting on a coroutine's stack (my shape faulted in the runtime's own door); the `emission` suite; the
self-build timing (item 5), not owed since the compiler's emitted C does not move, so there is nothing for a clock to
compare; the CI's native x86-64.
