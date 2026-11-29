*Rewritten on 2026-11-29 by the critic from its own context, after the repository's sweep hook removed the original
(`.claude/worktrees/263-critic5-scratch/critic-win.md`) with its whole scratch folder before the coordinator had copied
it; the text below is the original's, its paths under that scratch now gone (listed at the end).*

# Panel 263, the completeness critic's fifth reading: route (b'') on lane bpp-win's runs (steps 221q to 221v)

Written as it went, 2026-11-28 from 19:23 (`date`), a fresh agent, in the detached worktree
`.claude/worktrees/263-critic5` (`git worktree add --detach .claude/worktrees/263-critic5 aa97c6b3b`, step 221v),
scratch `.claude/worktrees/263-critic5-scratch/`. Brief: `.claude/worktrees/rebel-scratch/coord/panel263-critic5-brief.md`.
Read whole first: my fourth reading (`docs/panel/263-reports/critic-land.md`), lane bpp-win's report
(`.claude/worktrees/lane-bpp-land-scratch/report-win.md`), the sitting's amendment (R11 to R13) and the author's word on
the cost, the drafts `coord/issues/d-lane-bpp-win-2.md` and `d-lane-sig4-2.md`, and lane bpp-win's box files
(`lane-bpp-land-scratch/win/out/`, read only). No sub-agent, no paid run, no commit, push, merge or GitHub write, no
credential printed, no download or `docker pull`, nothing outside the repository's root, no `pkill`, nothing built or
run in another lane's worktree, not the Windows box. The push's full-net gate and five lanes share the machine (load
37 to 51 on 8 cores at 19:23 to 19:28, `uptime`): every heavy command under `nice -n 19`, one at a time, **and no
duration below is a measurement**; a cost is instructions retired. **Ran** and **read** are kept apart; I give no
verdict on any route.

## 0. The ground (ran)

- **The lane's compiler** (this Mac, my copy at `aa97c6b3b`): the seed's compiler, then stage 2, **`sources
  6db4796626c578a5`**, the key lane bpp-win's gate names (`out/build2.txt`).
- **The base**: `main` at **`798281fc8`** (`git archive 798281fc8 seed runtime selfhost vendor` into `base/`). `main`
  moved since my fourth reading's base (`4c0ba27a0`) by Windows' replace, disk and TLS files alone: `git diff --stat
  4c0ba27a0 798281fc8 -- runtime/parts/callback.c runtime/parts/thread.c runtime/parts/cbstack.c` prints nothing.
- **The base's compiler**: the seed's compiler of `798281fc8`, then its stage 2, **`sources 4d1480f26a99eb0f`**
  (`out/build2.txt`).
- Every program built by `heroes build` with `HEROES_RUNTIME` naming its compiler's own `runtime/` (`bin/b4.sh`, the
  run form's four builds), from copies in `p/`: the fourth reading's programs (`evidence-fourth.tar.xz`, unpacked here),
  and mine, each named where it is used. The band by the critic's `bin/depth.sh` and `bin/leave.sh`, unchanged.

## 1. Windows: what lane bpp-win's files say (read; the box is not mine)

Read from `lane-bpp-land-scratch/win/out/` (`band-before.txt`, `band-before-san.txt`, `band-after.txt`,
`band-after2.txt`, `after3.txt`, `after5.txt`, `final.txt`), each line the lane's `walt` model (`wcanary.h`: kind 4 a
256 KiB `malloc`'d block with the model's own switch, kind 7 a `CreateFiberEx` fibre), base `main` at `3dd4206de` (the
box's pre-route compiler):

| build | deepest kind 4, route / base | deepest kind 7, route / base | room `n` 0, route / base | room `n` 1, route / base |
|---|---|---|---|---|
| `-O2` | 2,729 / 2,728 | 2,543 to 2,552 / 2,554 | 17 / 32 | 80 / 128 |
| `-O0` | 1,169 / 743 | 1,088 to 1,094 / 692 | 17 / 176 | 208 / 528 |
| `--sanitize -O2` | 2,338 / 2,333 | 2,182 to 2,186 / 2,182 | 288 / 576 | 288 / 672 |
| `--sanitize -O0` | 909 / 627 | 848 to 851 / 588 | 288 / 736 | 352 / 1,152 |

The route's ranges are its five runs' files (`band-after2`, `after3`, `after5`, `final`, and `band-after` for the
first three columns' unsanitized cells); the base's one run each (`band-before.txt`, `band-before-san.txt`). **Kind 4
is no shallower and no room larger at any build. Kind 7 at `-O2` reads 2 to 11 levels under the base's one run**, in a
fibre whose edge moves run to run on both sides by the lane's own count (*"right 10 of 10 at 2,530, partly up to 2,556
for each"*), so the files cannot tell a fibre deficit from that motion; a fibre's edge is told by Windows' own guard on
both sides (*"panic: stack exhausted"* one past, base and route). Before (221p): 909 / 629 deep and room `n` 1 320.

**One past the deepest, kind 4** (the same files): `-O2` refused in words, *"walt.step called C with 16 bytes left
... less than the 56"*; `-O0` *"C called back walt.step below the lowest byte ... C's own frames had already run past
it"*; `--sanitize -O0` refused in words (64 bytes left); **`--sanitize -O2`: *"canary: 17 bytes below the stack were
written before the stop"*, in each of the four files after `band-after.txt`** (`band-after2`, `after3`, `after5`,
`final`; `after5.txt` written at 17:56, after 221u's commit; the earliest, `band-after.txt` at 16:11, read it refused
in words, 32 bytes left). The base one past: `-O2` *"right: true, below: 16"*, `-O0` *"right: true, below: 57"* (it
returned having written below), both sanitized builds printing nothing. The lane reads the 17 as C's own bytes and
nothing of a thunk's; the files hold the count and not the writer, so who wrote them is the lane's reading, unrun by me.

**The room's twins** (`after3`, `after5`, `final`): the four `-on-windows` twins read their pins at `-O0` and `-O2`
(1919, 903, 1791, 1919) in every file but one: `final.txt` reads the nested twin red at `-O2` once, the draft
`d-lane-bpp-win-2`'s *one in thirty*. The run form: 72 pass, 12 fail, 224 skipped (`after3`, `after5`; `final`, the
flake, 71 and 13); the 12 are six cases at two levels, each in `platform_skips.windows()` (`grep -n` of each name in
`tests/harness/platform_skips.hero` at `aa97c6b3b`: lines 181 and 200 to 204), so the box judged no case the harness
asks of Windows red but the flake.

## 2. D: `helper.hero`'s silent end at x86-64 `-O2` (ran, the amd64 image)

Lane bpp-win's 40-line program, `lane-bpp-land-scratch/win/lx/g/g.c` (read whole, copied to `g/g.c` unchanged): a
recursion run on a 256 KiB `mmap`'d stack with 64 KiB of no access below it, a `SIGSEGV` handler on an alternate stack
that prints and exits 7; no Heroes runtime. Built in `c5` for `x86_64-linux-gnu` against the sysroot I cloned from
lane bpp-x64's (`cp -c -R`, 184 MiB) with the lane's own flags (`g/run.sh`'s head, `-fno-optimize-sibling-calls
-fno-omit-frame-pointer -fstack-clash-protection`), and run in `ubuntu:24.04 --platform linux/amd64 --pull never`
(`out/g-amd64.txt`), three runs each:

| | n 1,000 | n 100,000 |
|---|---|---|
| `-O0` | `returned 253577`, exit 0 | `handler: sig 11 addr 0x7fffff52cff8`, exit 7 |
| `-O2` | `returned 253577`, exit 0 | **exit 139, nothing said**, 3 of 3 |

**The lane's finding reproduces: a plain C program with no runtime of ours dies silent at `-O2` in this image where
its handler runs at `-O0`.** Beside it, mine (`g/gw.c`): the guard's first write made by one instruction at the
stack's lowest byte, a `push`, a `mov` below the stack pointer, or a `call`, on the same `mmap`'d stack: **the handler
runs, exit 7, for all three at both levels** (`out/g-amd64.txt`). `g-O2`'s `walk` (`llvm-objdump -d` in `c5`) is a
32-byte frame of four pushes (the call's, `rbp`, `rbx`, `rax`), so the faulting write is a `push` in both programs;
one `push` into the guard is delivered and a recursion of them is not. **The image's emulator is Rosetta**
(`/proc/cpuinfo`: `VirtualApple`; `/proc/1/maps`: `/run/rosetta/rosetta`), not QEMU. So D is the emulator's on every
run I can make: the same silence with no route and no runtime, the route's `helper` being the same recursion run off
the same kind of guarded `mmap`'d stack. Why Rosetta loses this one fault is unread (an inference: its translation of
the pushes run together). **What it does not settle**: that the route's `helper` tells at `-O2` on a native x86-64
machine; that is the CI's Linux x86-64 leg after the push, or a native machine under a debugger, still owed, as lane
bpp-win's report says.

## 3. The ffi-pragmatist's class on POSIX after 221s and 221t (ran, this Mac; Linux arm64 in § 6)

### 3.1 `csh` and `cshv` (`out/csh-xr-mac.txt`, three runs a build)

| | `-O0` | `-O2` | `--sanitize -O2` | `--sanitize -O0` |
|---|---|---|---|---|
| `csh` base / **lane** | `both: 10022002` 3 of 3 / **the same** | the same / **the same** | ASan `stack-buffer-underflow`, 134, 3 of 3 / **the same** | the same / **the same** |
| `cshv` base / **lane** | the same / **the same** | the same / **the same** | the same / **the same** | the same / **the same** |

This Mac reads as my fourth reading did: the lane is the base at every build, the sanitized ends the model's own
`memcpy` underflow on both sides (Darwin's ASan keeps use-after-return detection off by default). Linux arm64, where
the veto stood, is § 6.

### 3.2 E: a callback resumed on another thread (`out/csh-xr-mac.txt`, `out/xr2-lldb.txt`)

| | base, every build, 3 of 3 | lane, every build, 3 of 3 |
|---|---|---|
| `xr` (resumed on a thread of C's own) | `answer: 15`, exit 0, the sanitized builds silent | *"panic: xr.body, which C called back on one thread and suspended inside a call it made, was resumed by C on another thread ..."*, 134 |
| `xr2` (the same, values made before and after the move, two rounds) | `answer: 32`, `again: 32`, exit 0, silent | the same refusal, 134 |
| **`xe`, mine** (`p/xe/`: the same thread of C's own *entering* a callback) | *"panic: xe.body ran on a thread this program did not start: C called it back from a thread of its own, where this runtime's values are not safe ..."*, 134 | **the same words, 134** |

And `main`'s state after `xr2`, again on today's base: **lldb stopped `xr2-base-O0` at `hero_runtime_check_leaks` and
read `hero_callback_counts[0]` = 2, `[1]` = 0, `hero_live_blocks` = 0** (`lldb --batch -o "breakpoint set -n
hero_runtime_check_leaks" -o run -o "expr hero_callback_counts[0]" ...`), my fourth reading's reading on `4c0ba27a0`
reproduced: the two callbacks that returned on C's thread are counted as never left.

**Plainly, by the spec's words and these runs: not a correct program refused in the seat's class.** What the runs
show: `main` runs the program's Heroes code on a thread the program did not start (the return of the C call and the
callback's own return run on C's `pthread`), its answer right and its bookkeeping wrong by one a round; the lane
refuses it in words before anything is touched. What decides it:

- **The runtime's own rule on `main`**, refused in `xe` at every build on both sides: a Heroes function on a thread the
  program did not start is refused by name (`runtime/parts/thread.c`, `hero_thread_guard`), panel 114's R4
  (*"`runtime/parts/thread.c`'s guard refuses a Heroes function on any thread the program did not start"*,
  `docs/panel/114-*.md:213-215`), and defect 2492 (closed) classed it *"the refusal itself is right, panel 114's
  R4"*. `xr` is that thread running that function, reached by a resumption `main`'s guard does not see; the lane's
  refusal is the same rule where it can see it.
- **The spec's words** (`spec/heroes-spec.md:393`): *"Every value crosses a thread whole, as a copy, through `spawn`,
  `wait` and a mailbox, so threads share nothing but a mailbox"*. `xr2`'s callback holds values made on the main thread
  and goes on with them on C's: a crossing by none of the three. The spec has no sentence for either shape at run time:
  `grep -n "did not start" spec/heroes-spec.md` prints nothing, at `aa97c6b3b` as on `main`; the entry's refusal,
  which `main` has made since panel 114, is unwritten there too.
- **So the base's right answer is the runtime not seeing the move**, and its false count (2 at exit, measured) is what
  the leak gate and the room's abort then trust (`base/runtime/parts/callback.c`'s head, read in my fourth reading).

**What the second amendment must rule**: that R13 item 12's *"right or told"* is met by *told*, the resumption refused
by the rule that refuses the entry (panel 114's R4), and not a new refusal of the route's; and, for the warden, that
the spec states neither refusal today, so whether § 11 or § 13 owes one sentence for both (*a function of the program
C calls back, or resumes, on a thread the program did not start aborts, saying so*) is a text to count for real, the
route's or not. A reading that holds `xr` correct must hold `xe` correct too, and then `main`'s refusal since panel
114 is the seat's class as much as the lane's.

### 3.3 The held stacks after 221t, and a shape beside it nobody had run (`out/hm-csy-mac.txt`)

`hm`, `hj` at `HM_N` 128, 200 and 20,000, every build: **right on both sides at every count** (`left 20000`): 221t's
repair holds here, where my fourth reading's lane was told at the 129th.

**Mine, beside it** (CLAUDE.md § RUN IT: *one field, none, nested*): **`hmc`** (`p/hmc/`), `hm`'s shape on a
coroutine's own stack: one coroutine (`makecontext`, a `malloc`'d stack of `HMC_KB` KiB, 256 by default) saves a
context with `getcontext`, calls the program's callback, which calls C, which `setcontext`s back to the context saved
above the callback **on the same coroutine stack**, and calls the next; correct C, as `hm`'s is on the thread's own
stack. Its `longjmp` twin **`hjc`** (`p/hjc/`). And **`csy`** (`p/csy/`): two coroutines whose callbacks yield by
`getcontext` and `setcontext` to the scheduler on the thread's own stack and are resumed later by `swapcontext`,
1,000 rounds, so that 221t's new hook meets a `setcontext` that suspends rather than abandons.

| | base, every build | **lane**, every build |
|---|---|---|
| `hmc` `HM_N` 128 / 200 | right / right | right / right |
| **`hmc` `HM_N` 20,000** | **`left 20000`, exit 0** | ***"panic: stack exhausted: the room ... is full, 1 GiB for the whole program, while 3855 callbacks C called have not returned, 3855 stacks this runtime gave callbacks holding 1073725440 bytes of it"*, 134, at the four builds** |
| `hjc` 128 / 200 / 20,000 | right | **right** (`left 20000`) |
| `csy` `CSY_N` 1,000 | `wrong: 0` | **`wrong: 0`**: nothing a suspended callback holds was given back by the new hook |

The bound moves with the coroutine's stack, R11's sizing (`-O2`, `HMC_KB`): **13,107 at 64 KiB, 3,855 at 256 KiB,
1,008 at 1 MiB**, the base `left 20000` at each; `HM_N` 3,855 right and 3,856 told. **So 221t closed `hm` and left its
shape one stack over**: its hook asks `hero_cb_jumped` only for a target on no coroutine's stack (`if
(!hero_rebind_known_range(t, ...))`, `runtime/parts/rebind_jump.c:273`, `sigjump_save.c:161`), on the reading
*"a target on a coroutine's stack leaves its callbacks suspended, to be resumed"*; a `setcontext` back above the
callbacks on their own coroutine's stack abandons them as surely as `hjc`'s `longjmp` does, and `hjc` gives them back.
`hero_cb_jumped` judges the stack itself (it acts only where the target lies inside the range of the stack the
reached door's C call stands on, above that door), which is why `csy`'s `setcontext` to another stack released nothing.

## 4. The compiler-engineer's class: C, what a lane building it on POSIX must hold (read)

Lane bpp-win's report: *"C: done on Windows alone. On AArch64 and System V, a thunk with no frame needs the stubs to
take C's return address and stack pointer in place of the thunk's frame record, which also touches CFI, R2's crossings
and the abort's walk. Not built."* Read at `aa97c6b3b`, every place the thunk's frame record is what the route stands
on outside Windows (`grep -n "HERO_CB_FRAME\|HERO_CB_UP\|e->frame\|thunk's frame record"` over `runtime/`), so the list
a lane building C there must hold, each with what judges it:

1. **What C is handed**: `HERO_CB_HANDED` (`heroes_runtime.h:239-243`) names the trampoline on Windows x64 alone and
   the thunk elsewhere; C there means the trampoline on AArch64 and System V too, the thunk kept for its type check as
   on Windows. On AArch64 C's `bl` leaves nothing on C's stack (the return address in `x30`), so C's stack holds no
   byte of the callback's; on System V C's `call` leaves its return address, 8 bytes, as on Windows.
2. **The stubs read C's return address and stack pointer, not a frame record**: `HERO_CB_FRAME`, `HERO_CB_RET` and
   `HERO_CB_UP` (`heroes_runtime.h:244-262`), the stub's `stp x29, x30` naming the thunk's record
   (`cbstack.c:1660-1700`, the AArch64 stub), and the decision's range question asked at the thunk's frame top
   (`hero_cb_decide`: `hero_cb_c_range((uintptr_t)frame + 2 * sizeof(uintptr_t), ...)`). The arguments C passed on its
   stack are then at C's stack pointer (AArch64) or above its return address (System V), not in the thunk's outgoing
   area the stub copies today (`copied`, `HeroCbDesc.hero_args`).
3. **CFI**: the stub's record (`HERO_CB_RECORD_CFI`) describes the return into C through the thunk's record; it must
   describe C's own return address and stack pointer, so the unwinder walks from the runtime stack straight into C's
   frame. Judged by lldb's backtrace from C called two doors deep, every build, both arm64 platforms (my fourth
   reading's `out/cfi-lx.txt` method), and System V's by `llvm-dwarfdump` and R2's forced unwind.
4. **R2's crossings**: `hero_cb_keep_crossings` keeps `entry_frame = e->frame`, the thunk's record, and
   `hero_cb_crosses` crosses at `fp == entry_rec && next == entry_frame` (`cbstack.c:2405-2450`); with no thunk the
   entry's record links to C's own record, so the crossing names C's `x29`/`rbp` at the call. Judged by `uwx` kinds 0
   to 2 at the four builds, live count at exit.
5. **The abort's walk**: `hero_cb_entry_crossing` (`cbstack.c:2461-2463`, the same test), read by `parts/calls.c` at an
   abort. Judged by an abort's calls across a door and an entry (the room's and `abort-calls-through-a-callback-from-c`).
6. **The nesting question**: `hero_cb_reached_in` climbs frame records from the thunk's (`cbstack.c:988-1010`). The
   thunk's record's first link is C's `x29`/`rbp` at the call, so a climb started at C's own register reads the same
   chain one step shorter (read): C moves where the climb starts, not what it answers. What the climb rests on either
   way, C's frames between a door and the callback keeping the door's `x29`/`rbp` reachable, is the function's own
   comment on AArch64 (*"the switch hands C x29 naming it"*); on System V with C that uses `rbp` as a general register,
   unread by anyone and unrun (the critic's `co.h` is built by the compiler's own words, `-fno-omit-frame-pointer`).
   Judged by the room's nested cases (`fixedbugs-2752-nested-*`) and the alternation's band, whose deep levels nest.
7. **What the thunk does before the stub**: the refusal on a thread this program did not start (*"The thunk C is handed
   asks for this refusal itself on such a thread before any thread-local of this runtime is touched there"*,
   `thread.c`'s head), and the signal-return check on C's return address (`hero_signal_returns`, `hero_cb_decide`'s
   head): the stub must make both, in place, before its first read of a thread-local.
8. **The cost**: +289 instructions a callback on this Mac under the author's +300; the lane building C measures it
   again (`bin/costrun.sh`, lldb's count by function), since the stub's work moves.

**What lifts the class there, and the run**: one past the alternation's deepest at the eight POSIX builds (this Mac and
Linux arm64, four each), told every time, **with nothing of the route's or the thunk's below the stack**, each word below
named by its writer by a hardware watchpoint a word (`bin/lx-49.sh`'s method, my fourth reading's § 3.4). **Not *"0
bytes"***: R13 item 11 asks *"told with 0 bytes one past"*, and C's own frame is written before C calls the callback
that is told: at Linux `--sanitize -O0` K 40 to 64 of the 49 were `c_again_`'s own frame, and on Windows, where C is
built, `--sanitize -O2` still reads 17 bytes below at the stop, which the lane names C's own (§ 1). No route can tell a
callback before C's call into it has written C's frame; the second amendment must restate item 11 as *nothing below
but C's own frames*, or it stays unmet on every platform, Windows included.

**A prototype, a measurement and never code to copy** (`out/rt-proto.diff`, the copy itself removed at the end): the
lane's runtime with the two hooks asking `hero_cb_jumped` for every `setcontext` target, the `known_range` condition
taken out, nothing else moved; the lane's compiler, `-O2` and `--sanitize -O0`, this Mac (`out/proto-mac.txt`):
**`hmc` `left 20000` at 64, 256 and 1,024 KiB**, `hm` and `hj` `left 20000`, **`csy` `wrong: 0`** (no suspended
callback given back), `csh` and `cshv` as the lane (`both: 10022002` at `-O2`, the model's underflow at `--sanitize
-O0`), `uwx` 0 / 11,000 / 11,000. And in Linux arm64 (`out/lx-proto.txt`, `sigjump_save.c`'s hook): `hmc` `left 20000`
at 64, 256 and 1,024 KiB and `csy` `wrong: 0`, at `-O2` and `--sanitize -O0`. Unrun with it: the 187 signal-guard
cases, whose rule 6 shares the hook, and the other two builds. So the shape is closable by the hook 221t already wrote,
as far as these runs reach; whether the condition guarded something these programs do not reach is the landing's to
show on the signal family.

## 5. Windows, beside the band (read, and one object compiled here)

### 5.1 Panel 258's R2 on Windows: is a skip what that sitting asks?

Read in `docs/panel/258-*.md`: R2 is *"the hook, where no signal handler stands, runs `_Unwind_ForcedUnwind` ... Where
unwind information is missing it degrades to today's leak"* (§ The resolution adopted); the Windows arm appears only
under § What is open and unrun (*"(d)'s Windows arm is a `__try/__finally`"*, the ffi-pragmatist's UCRT run, *"no Heroes
program ran on Windows"*); and the ratification of 2026-11-27 ratifies *"R2 as this sitting wrote it"*. **So the sitting
asks R2 where its hook exists and today's leak where it does not**, and on Windows, where it names no hook, the leak is
what its text gives; the skip's reason (`R2_ON_WINDOWS`, `platform_skips.hero:86-87`) says that, and that what the
callbacks held stays held and counted, spec § 13's sentence (`spec/heroes-spec.md:438`). It is not a regression of
the route's: `main` on the box read *"collected: false"* too (my fourth reading, lane bpp-x64's
`win-cases-route5.txt`, read). **What the case's skip gives up, said**: the Windows arm is an open item of panel 258's,
never landed and never scheduled by an issue I can name (unsearched on GitHub by me; `gh` reads are allowed and I did
not run one for it); the compiler-engineer's condition (2) on panel 263 is *"R2 taught to cross (b'')'s stacks"*, and
on Windows there is no R2 to cross. Its other half, the C jump crossing the route's doors, ran on the box: `uwx`'s
1,000 jumps at exit 0 at `-O0` and `-O2` (`after3`, `after5`, `final`), `RtlUnwindEx` crossing the doors by their
machine frames (step 221q's body, read).

### 5.2 `d-lane-bpp-win-2`: a nested callback taking a second stack in one run of thirty (read; the POSIX twin ran, § 6)

The draft (read whole): the nested twin of 2752 at `-O2` on the box, 29 of 30 *"1919 ... 1 stack"*, 1 of 30 *"1791 ...
2 stacks"*; 26 / 4 at 221q, 30 / 0 at 221p, `-O0` 30 / 0. Its cause as read: `hero_cb_decide` continues a nested
callback on its caller's runtime stack only where `below - stack.lo >= here - lo` (`cbstack.c:1460-1462`), and with
the runtime stack sized as C's whole range (64 MiB on Windows) the two sides are within the motion of C's starting
stack pointer in its reservation, unread why it moves. **The program is right either way; its told end moves**, so it
is no correct program refused and no byte written; it is a pinned count read by chance, which the CI's Windows leg
reads red about once in thirty. The draft's question, R11 sized as *C's room at the entry* (`here - lo`) rather than
the whole range, makes both sides the program's own frames (the runtime's frames above the door against C's frames
between the outer entry and the nested one), so the choice would be the same in every run: **by my reading it refuses
nothing the base ran** (the base's callback had exactly `here - lo` below it, and R11's 64 KiB floor stays), and it
moves every count of the room, POSIX's too, since a held stack would hold less. Whether POSIX's own twin moves from run
to run is § 6's run.

### 5.3 The cost on Windows, from the disassembly (compiled here; nothing run on Windows)

Lane bpp-win's instruction count on the box did not run: its `win/before/steps-route.txt` and `steps-base.txt` are
lldb's crash before its first step (*"could not load 'python3.dll'"*, exception `0xC06D007E`). So no count of
instructions retired a callback exists for Windows. What I can read: both runtimes compiled for `x86_64-windows-gnu`
by `zig cc` 0.15.2 at `-O2` (`winobj/rt-{lane,base}-O2.o`, exit 0, nothing said) and disassembled by `llvm-objdump` in
`c5` (`winobj/dis-*.txt`). The route's functions on that path, by their whole length in instructions (a function's
size, not the path one callback takes): the stub `hero_cb_enter_s` 56 and its body `hero_cb_enter_body` 117,
`hero_cb_decide` 359, `hero_cb_left` 49, the door's `hero_cb_door_open` 49, `hero_cb_door_switch` 78 and
`hero_cb_door_close` 87; the base has none of them. **The stub's straight line before its body is 54 instructions**
(all of `hero_cb_enter_s` but its two `nop`s, one branch to the bare path), of which 10 save `xmm6` to `xmm15` and 6
read and write the thread block's stack fields, work AArch64's stub does not do (its 75 a callback by lldb, my fourth
reading). So Windows' stub path is longer than AArch64's by reading, and the author's +300 is this Mac's number; **the
cost a callback on Windows is unmeasured**, and the instrument is a count of instructions retired on the box (lldb with
its Python, or a hardware counter), not this object.

## 6. POSIX after 221q to 221v: the band, one past, R2, the room (ran, this Mac and Linux arm64)

Linux arm64: both compilers built in `heroes-linux-arm64:latest` (one container, `c5`, `--pull never`) from `git
archive` of the two commits (`bin/lx-build5.sh`, `out/lx-build.txt`): the lane **`sources 6db4796626c578a5`**, the
base **`sources 4d1480f26a99eb0f`**, this Mac's two. Every program built there by `heroes build` (`bin/lx-prog5.sh`).

### 6.1 The band (`out/band-mac.txt`, `out/lx-band.txt`; the critic's `depth.sh` and `leave.sh`)

| build | this Mac: deepest, base / **lane** | room `n` 0 | room `n` 1 | Linux arm64: deepest | room `n` 0 | room `n` 1 |
|---|---|---|---|---|---|---|
| `-O2` | 3,274 / **4,094** | 183 / **16 or under** | 199 / **71** | 3,275 / **4,095** | 1,047 / **16 or under** | 1,047 / **39** |
| `-O0` | 778 / **1,259** | 519 / **55** | 855 / **263** | 817 / **1,364** | 1,255 / **55** | 1,255 / **247** |
| `--sanitize -O2` | 2,044 / **3,275** | 503 / **151** | 631 / **215** | 2,337 / **3,275** | 1,175 / **119** | 1,175 / **151** |
| `--sanitize -O0` | 677 / **962** | 1,815 / **279** | 2,199 / **535** | 707 / **1,023** | 2,183 / **263** | 2,183 / **487** |

**No build shallower and no room larger than `main`'s, on either platform, as at my fourth reading**; the plain cells
are my fourth reading's to the level, and **the sanitized ones moved toward the lane since 221p**: deepest 3,275
where it was 2,729 at `--sanitize -O2` on both platforms, 962 and 1,023 where it was 818 and 861 at `--sanitize -O0`,
and the room `n` 1 535 and 487 where it was 599 and 519 (221s's empty `__asm__` takes the door's C side off ASan's
fake stack, by its commit body; the cause of the move unbisected by me). So **the lane is now deeper than my third
reading's older base (3,270) at `--sanitize -O2` too**, the one cell where my fourth reading found it shallower.
Under the rooms, as before: `--sanitize -O2` `n` 0 at 143 (this Mac) and 111 (Linux), and `--sanitize -O0` `n` 0 at
255 (Linux), return with 32 bytes below; `--sanitize -O0` `n` 1 at 527 (this Mac) is told with 8 below at the stop;
each under the room the base needs at that build, so no program the base runs right meets them.

### 6.2 One past the deepest (`out/onepast-mac.txt`, `out/onepast-lx.txt`; `n` deepest + 1, + 51, 10,000, 100,000)

Told every run at every build on both platforms. Bytes below at the stop, the lowest in brackets:

| | `-O2` | `-O0` | `--sanitize -O2` | `--sanitize -O0` |
|---|---|---|---|---|
| this Mac | **0** (refused in words, 0 bytes left) | 24 (40) | **0** (refused in words, 32 left) | 24 (40), 23 once |
| Linux arm64 | 33 (48) | 24 or 25 (40) | 16 (16) | **0** (refused in words, 32 left) |

Three of eight builds at 0 where my fourth reading read two; `--sanitize -O0` went from 81 here and 49 in Linux to 24
and 0. **Who writes the 33 at Linux `-O2`** (`bin/lx-w5.sh O2 10000 8 ... 56`, `out/lx-w5-O2.txt`; a break at
`co_entry`, a write watchpoint a word at `co_block + 262144 - K`, the first hit after the canary's fill): **K 8 to 24
`c_again_` (`co.h:82`), C's own frame, under the door's C side `hero_ccr_h_alt_c_again`; K 40 and 48
`h_0cb_alt_step` (`alt.c:248`), the thunk, called by `c_again_`**; K 32 and 56 unchanged by the program. My fourth
reading's shape at `--sanitize -O0`, now at `-O2`: C's frame and the thunk's, nothing of the runtime's. C on POSIX
(§ 4) takes the thunk's 16 away and leaves C's.

### 6.3 Panel 258's R2 across the stacks (`out/uwx-mac.txt`, `out/lx-uwx-room.txt`)

`uwx` kinds 0 / 1 / 2 on this Mac and in Linux arm64, every build, base and lane alike: **0 / 11,000 / 11,000**, every
run *"C jumped over the callbacks 1000 times"*. Unmoved since my fourth reading.

### 6.4 The room's nested case, POSIX's twin of `d-lane-bpp-win-2` (`out/room-mac.txt`, `out/lx-uwx-room.txt`)

`run/fixedbugs-2752-nested-callbacks-holding-room-jumped-to-either-level-give-it-back.hero` (copied, `p/room/`), 30
runs at `-O2` and 30 at `-O0`, each side, on both platforms: **base 30 of 30 *"while 2047 callbacks"*; lane 30 of 30
*"while 2031 callbacks ..., 1 stack"*, every run, both levels, both platforms.** The nested choice does not move from
run to run on POSIX in 240 runs; the motion the draft names is Windows' alone so far.

### 6.5 Linux arm64: `csh`, `cshv`, `xr`, the held stacks (`out/lx-csh.txt`, `out/lx-xr-hm.txt`)

| | `-O0` | `-O2` | `--sanitize -O2` | `--sanitize -O0` |
|---|---|---|---|---|
| `csh` base / **lane**, 3 runs each | `both: 10022002` / **the same** | the same / **the same** | **`both: 10022002` 3 of 3 / the same 3 of 3** | `task stack overflow`, 134, 3 of 3 / **the same** |
| `cshv` base / **lane** | the same / **the same** | the same / **the same** | **right 3 of 3 / right 3 of 3** | 134 / **134** |

**Item A is closed at the one build where my fourth reading found the seat's ground standing**: Linux `--sanitize
-O2`, `csh` and `cshv` right on both sides. `llvm-objdump -d` of `csh-lane-sO2`'s `hero_ccr_h_csh_csh_needstack` (85
lines) holds no `__asan_stack_malloc`, where my fourth reading's disassembly of the same function called
`__asan_stack_malloc_0` at its entry. **At `--sanitize -O0` both sides stop `task stack overflow`, 3 of 3: the base's
own behaviour, run** (the brief's question); there the door's C side does not inline `needstack` (24 lines, no call
into it written inline), so `needstack`'s own frame takes ASan's fake stack on both sides alike; with
`ASAN_OPTIONS=detect_stack_use_after_return=0` both sides pass `needstack` and end in the model's own `memcpy` underflow
at both sanitized builds, exit 1, as on this Mac.

`xr`, `xr2`, `xe`: this Mac's outcomes at the four builds (base right, lane refused in words; `xe` refused on both
sides). `hm`, `hj`, `hjc` right at 128, 200 and 20,000 on both sides at every build; **`hmc` told at the 4,033rd under
the lane at the four builds** (*"while 4032 callbacks C called have not returned"*, a 4 KiB page here), the base
`left 20000`; `csy` `wrong: 0` on both sides.

## 7. Beside the vetoes, and inside the ffi-pragmatist's class: the watchdog (ran, both platforms)

The brief names `d-lane-sig4-2` (the sanitizer's switch left open by a handler's jump) as what lane sigdoor repairs.
I ran it on this reading's tree, and **the shape beside it, lane sig4's own never-allocating watchdog**, which its
draft `d-lane-sig4-3` (read whole) names, on `main` beside the lane, since neither draft measures `main`. Copies:
`p/w2873/` (`run/fixedbugs-2873-a-watchdog-jumping-out-of-the-allocator-is-stopped-in-words-naming-the-jump.hero`
and its headers, which `main` holds too) and `p/wcb/` (lane sig4's
`newcase/fixedbugs-a-watchdog-jumping-out-of-callbacks-under-the-sanitizer-never-leaves-a-switch-of-stacks-open.hero`
and its header, read whole: an alarm every 100 microseconds `siglongjmp`s back to the head of a C loop calling back a
Heroes function that never allocates, 20,000 jumps, the handler installed by `sigaction` and then raw). Each run
bounded by GNU `timeout`, four at a time (`bin/lx-sig5.sh`, `bin/mac-sig5.sh`; `out/lx-sig.txt`, `out/lx-wcb.txt`,
`out/mac-wcb.txt`, `out/lx-wcb-base-sO0.txt`):

| | base (`main`) | **lane** |
|---|---|---|
| `w2873` `--sanitize -O0`, Linux arm64, 100 runs | 100 stopped at the allocator, the case's words | **83 stopped, 17 *"starting fiber switch while in fiber switch"*** |
| `w2873` `--sanitize -O0`, this Mac, 40 runs | 40 stopped | **39 stopped, 1 open switch** |
| **`wcb` `-O0` and `-O2`, both platforms, 20 runs each** | **20 of 20 both halves, `... jumped out of callbacks 20000 times`, exit 0** | ***"panic: wcb.next was called while a signal handler of C's that this runtime saw begin had not been seen to end ..."*, 20 of 20 at each** |
| **`wcb` `--sanitize -O0`, Linux arm64** | 18 of 20 both halves within 60 s, 2 printing one half (their end not kept); 12 of 12 within 120 s, exit 0 | **20 of 20 ASan *stack-overflow*** |
| **`wcb` `--sanitize -O0`, this Mac, 20 runs** | 20 of 20 both halves | **10 refused as above, 8 ASan *stack-overflow*, 1 open switch, 1 exit 132 with nothing said** |

**So a correct program `main` runs at every build on both platforms is refused by the route in words at both plain
builds and killed at `--sanitize -O0`, every run.** It is correct by the spec's words: § 13's *"may abort"* list
(`spec/heroes-spec.md:438`) names a jump *no function of the C library makes*, a `swapcontext` away, a jump or
`setcontext` onto a stack once given to `makecontext`, and a jump that lands within the handler; `wcb`'s handler
leaves by the C library's `siglongjmp` to a loop's head on the thread's own stack, none of the four, and its callback
is called by the loop, not by the handler. Lane sig4's own header calls it *"Correct C"* and its draft classes the
refusal *"a correct program refused, every run, plain"*, `blocking`. **That is the ffi-pragmatist's class, in its own
words, at every build on both platforms**, measured against `main` here for the first time; the draft measured the
route (`aabd61009`) and lane sig4's merge, never `main`. Its cause is unread by me; the draft's reading names the
entries' book of handlers left by a jump (`hero_sig_relived`, `hero_rebind_relived`) against callbacks on runtime
stacks, a question. **What lifts it, and the run**: `wcb` both halves, 20 of 20, at the four builds on both
platforms, on the landing's tree, beside `w2873` stopped at the allocator 400 of 400 in Linux arm64 and 200 of 200 here
at `--sanitize -O0` (`d-lane-sig4-2`'s numbers), and the 187 signal-guard cases unmoved.

## 8. The spec-warden: c1's ground with Windows handing C the trampoline, and `spec-w1` (read and ran where it says)

c1: *"running out of stack aborts, and C that a callback calls runs on the stack C called the callback on, where
running out is C's."*

- **On Windows, does *"C that a callback calls runs on the stack C called the callback on"* stay true?** By reading,
  yes, and more exactly than before: since 221q the door's C side *"is entered where that return address stands, its
  frame the one C's own call into the callback would have made"*, with every register C keeps as C held it there
  (`cbstack.c`'s head, § WINDOWS, BESIDE THE FOUR RULES; step 221q's body), where at 221p the door's frame (144 bytes)
  stood on C's stack between. The box's `uwx` (1,000 C jumps over callbacks through the doors, exit 0) and the
  alternation's one-past (told, nothing of a thunk's by the lane's reading) are the runs that rest on it; **the probe
  that reads the ground itself, `td.hero` (how far below C's stack pointer anything reaches before the callback's
  first frame), has not run on Windows**: on POSIX it reads its floor of 256 bytes at every build (my fourth reading),
  and on the box the smallest room `n` 0 reads 17 at `-O2` but **288 at both sanitized builds** (§ 1), a number the
  files hold without its writer. Whether those 288 are C's (the model's own ASan frame) or the route's is the run that
  settles c1's P4 clause on Windows: `td` and the canary's count under the room, at the four builds on the box.
- **On POSIX**: the door's C side off ASan's fake stack (221s, § 6.5) makes *"runs on the stack C called the callback
  on"* true at Linux `--sanitize -O2` for C inlined into the door, the one build where my fourth reading found it false;
  at `--sanitize -O0` C's own non-inlined function takes ASan's fake frame on both sides alike, which is the sanitizer's
  and not the route's. *"Running out of stack aborts"*: told every run one past the deepest on eight builds (§ 6.2),
  and `helper` at x86-64 `-O2` is the emulator's by every run I can make (§ 2), native unrun. *"Where running out is
  C's"*: the bytes below at the stop are C's own frame and the thunk's (§ 6.2's watchpoint), so the thunk's 16 bytes
  are c1's to call C's or C's to remove (§ 4).
- **`spec-w1`** (`docs/panel/263-reports/spec-w1.txt`, read): *"... a stack this runtime gave them stay held until the
  program ends, counted with the live ones against 1 GiB ..."*. Its condition, *"the seats' count of suspended
  callbacks a correct program reaches below 1 GiB ÷ S, or w1b instead"*: `hm` (my fourth reading's case) no longer
  meets it, 221t giving those stacks back; **`hmc` meets it on both platforms, 3,855 here and 4,032 in Linux at 256 KiB
  at every build, 13,107 at 64 KiB and 1,008 at 1 MiB at this Mac's `-O2`, where `main` runs 20,000** (§ 3.3, § 6.5).
  w1's words cover `hmc`'s told end (*"left without their returning (by a jump ...)"*), so the spec would say what the
  route does; the prototype says the route need not do it (§ 3.3). `held.hero` (callbacks suspended for good) is w1's
  own price, which the amendment took.
- **The counts**: the spec is the same bytes at `aa97c6b3b` as at `4c0ba27a0` (`git diff --stat 4c0ba27a0 aa97c6b3b
  -- spec` prints nothing), so my fourth reading's offline counts stand for it: c1 +23, w1 +6, both +29 vendored
  (10,455 / 10,644); **real unmeasured, not spent by me**, one `heroes measure spec/heroes-spec.md --refresh` with both
  applied, against `main`'s real 13,924.

## 9. What waits, each as a condition with the run that lifts it

1. **`d-lane-sig4-2`, lane sigdoor's repair** (the open switch): on the landing's tree, `w2873` at `--sanitize -O0`
   stopped at the allocator in the case's words **400 of 400 in Linux arm64 and 200 of 200 on this Mac**, no
   *"starting fiber switch while in fiber switch"* (today 83 of 100 and 39 of 40, `main` 100 of 100 and 40 of 40), with
   `wcb`'s sanitized runs free of it too; and the 187 signal-guard cases unmoved. Its stubs are this lane's
   (`cbstack.c`), so it lands on this route's tree, not beside it.
2. **`d-lane-sig4-3`** (named by no brief I read; its draft is lane sig4's): **`wcb` both halves, 20 of 20, at the four
   builds on both platforms** (`bin/lx-sig5.sh`, `bin/mac-sig5.sh`), as `main` runs it today (§ 7).
3. **C on POSIX** (§ 4), after lane sigdoor since they share `cbstack.c`'s stubs: one past the alternation's deepest at
   the eight POSIX builds, told every run, **every word below named by its writer and none of them the thunk's or the
   runtime's** (`bin/lx-w5.sh`'s watchpoint a word, and its lldb twin on this Mac), with § 4's items 1 to 8 each judged
   as listed there, and the cost re-measured under the author's +300.
4. **A `setcontext` back above callbacks on their own coroutine's stack** (`hmc`, § 3.3), unless the amendment takes it
   under w1: `hmc` `left 20000` at 64, 256 and 1,024 KiB at the four builds on both platforms, `csy` `wrong: 0`, and the
   187 signal-guard cases unmoved (the prototype's line, `out/rt-proto.diff`, ran at two builds on each).
5. **Windows, on the box**: `td` and the canary's count under the room at the four builds (the 288 bytes of § 1 and
   § 8); the fibre's `-O2` edge read as a distribution, 30 runs each side at 2,540 to 2,556; a count of instructions
   retired a callback (§ 5.3); and `d-lane-bpp-win-2`'s nested twin 30 of 30 at `-O2` once R11's sizing is ruled.
6. **Native x86-64**: `helper.hero` at `-O2`, `CO_N` 9,000 to 100,000, told in the runtime's words (the CI's Linux
   x86-64 leg after the push, or a native machine under a debugger).

## What the synthesis's second amendment must settle

Each seat's veto, held to these runs: *lifted*, *lifted once a named condition stands* (with the run), or
*standing*, with the command that settled it. Paths are under `.claude/worktrees/263-critic5-scratch/`.

### The ffi-pragmatist (its veto of (b) on `csh.hero`; its class, a correct program refused)

1. **`csh` and `cshv`: lifted on both arm64 platforms at the four builds**, the lane the base at every build; Linux
   `--sanitize -O2` right 3 of 3 on both sides (item A closed by 221s), `--sanitize -O0` `task stack overflow` 3 of 3 on
   both, the base's own behaviour. Settled by `docker exec c5 /s/bin/lx-run5.sh csh cshuar` (`out/lx-csh.txt`),
   `bin/mac-run5.sh csh` (`out/csh-xr-mac.txt`), and `llvm-objdump -d csh-lane-sO2` (no `__asan_stack_malloc` in
   `hero_ccr_h_csh_csh_needstack`). x86-64's plain levels are my fourth reading's, not re-run.
2. **The band: lifted on both arm64 platforms at the four builds**, deeper at the sanitized ones than at 221p (3,275
   against `main`'s 2,044 / 2,337; 962 / 1,023 against 677 / 707) (`bin/mac-run5.sh band`, `out/band-mac.txt`;
   `lx-run5.sh band`, `out/lx-band.txt`). **Windows: lifted for the `malloc`'d block at the four builds by lane
   bpp-win's files** (read, § 1); **the fibre's `-O2` edge lifted once a distribution says the route's 2,543 to 2,552
   against the base's one 2,554 is the edge's own motion** (§ 9 item 5), unrun by anyone.
3. **E, the callback resumed on another thread: not a correct program refused** by the runtime's own rule and the
   spec's words (§ 3.2): `main` refuses the same thread entering the callback (`xe`, both sides, every build, both
   platforms), panel 114's R4 and defect 2492's *"the refusal itself is right"*; `main` runs `xr` only by not seeing
   the move, its callback count false by one a round (lldb, `out/xr2-lldb.txt`). **The amendment must rule that R13
   item 12's *"right or told"* is met by *told*, the entry's rule applied to the resumption, and say, for the warden,
   whether one sentence states both refusals, which the spec states neither of today.** A reading that holds `xr`
   correct holds `xe` correct, and then the refusal is `main`'s since panel 114, not the route's.
4. **The held stacks: `hm` lifted (221t; `left 20000` at four builds, both platforms); `hmc` STANDING**: a
   `setcontext` back above callbacks on their own coroutine's stack is told at the 3,856th (this Mac) and 4,033rd
   (Linux) at 256 KiB at every build, the 13,108th at 64 KiB and the 1,009th at 1 MiB at this Mac's `-O2`, where `main`
   runs 20,000 and the `longjmp` twin `hjc` runs 20,000 under the lane (`bin/mac-run5.sh hm`, `out/hm-csy-mac.txt`;
   `lx-run5.sh hm`, `out/lx-xr-hm.txt`). Lifted once § 9 item 4 stands; the prototype closes it at two builds on both
   platforms with nothing suspended given back (`out/proto-mac.txt`, `out/lx-proto.txt`). Or the amendment keeps it
   under w1 and answers the warden's w1-or-w1b (below).
5. **`wcb`, the never-allocating watchdog: STANDING at every build on both platforms** (§ 7): `main` 20 of 20 at `-O0`
   and `-O2`, 20 of 20 at `--sanitize -O0` here, and in Linux 18 of 20 within 60 s and 12 of 12 within 120 s; the lane
   refused in words 20 of 20 at each plain build and killed at `--sanitize -O0` (ASan stack-overflow 20 of 20 in Linux;
   10 refused, 8 overflows, 1 open switch, 1 exit 132 here). Settled by `bin/lx-sig5.sh
   /s/ox/wcb/wcb-{base,lane}-<lv> 20` (`out/lx-wcb.txt`, `out/lx-sig.txt`) and `bin/mac-sig5.sh` (`out/mac-wcb.txt`).
   Lifted once § 9 item 2 stands.
6. **`d-lane-bpp-win-2`: outside the class** (the program is right either way, its told count moves); a pinned case
   red by chance on Windows, **its POSIX twin steady in 240 runs** (`bin/mac-run5.sh room`, `lx-run5.sh room`). The
   amendment must rule R11's sizing (*C's room at the entry* or the whole range), which moves every room count on every
   platform and refuses nothing the base ran, by my reading.

### The compiler-engineer (its veto of (c1), untouched; its class, bytes below a stack; its conditions on (b''))

7. **One past the deepest (C): standing in R13 item 11's letter at five of the eight POSIX builds** (24, 24, 33, 25,
   16 bytes; 0 at this Mac's `-O2` and `--sanitize -O2` and Linux `--sanitize -O0`), told every run; at Linux `-O2`
   **C's own frame (K 8 to 24) and the thunk's (K 40, 48), nothing of the runtime's** (`bin/lx-w5.sh O2 10000 8 ...
   56`, `out/lx-w5-O2.txt`; `out/onepast-{mac,lx}.txt`). **Lifted on POSIX once § 9 item 3 stands**; on Windows the
   lane reads `--sanitize -O2`'s 17 bytes as C's own (read). **The amendment must restate item 11 as *nothing below but
   C's own frames***: C's frame is written before the callback that is told is called, so *"0 bytes one past"* is
   unmet by every route on every platform, Windows' built C included.
8. **R2 across the stacks: lifted on POSIX** (`uwx` 0 / 11,000 / 11,000 at four builds on both arm64 platforms, base and
   lane alike; `out/uwx-mac.txt`, `out/lx-uwx-room.txt`). **On Windows the skip is what panel 258's sitting gives**: R2
   where its hook exists and today's leak where it does not, its Windows arm left open there and ratified *"as this
   sitting wrote it"*, `main` reading *"collected: false"* too; so condition (2) has nothing to cross there, the C jump
   crossing the doors at exit 0 on the box (read). Its Windows arm is panel 258's open item, owed by an issue (I did not
   search GitHub for one).
9. **D: the emulator's, by every run I can make**: lane bpp-win's plain C program with no runtime dies silent at `-O2`
   under Rosetta 3 of 3 and runs its handler at `-O0`; one `push`, `mov` or `call` into the guard is delivered at both
   levels (`docker run --platform linux/amd64 ... /s/g/run.sh`, `out/g-amd64.txt`). **Lifted on x86-64 once the native
   leg tells `helper` at `-O2`** (§ 9 item 6).
10. **The cost: lifted on this Mac by the author's word**, **+289.2** a callback (`bin/costrun.sh out/cost5
    o/cost_cb-{base,lane}-O2`: 4,208,482,795 against 9,992,971,463 for 20,000,000), under +300, unmoved by 221q to
    221v. **Windows: unmeasured** (the lane's lldb crashed on the box); its stub is 54 instructions straight before its
    body, 10 of them `xmm6` to `xmm15`, by `llvm-objdump` of the runtime `zig cc` built for `x86_64-windows-gnu`
    (`winobj/`). **The amendment must say whether the author's +300 binds Windows**, and if it does, have it counted
    on the box (§ 9 item 5).
11. **`d-lane-sig4-2`: a false end, not a refusal**: the 2873 case, which must stop in the runtime's words, dies of
    ASan's open switch in 17 of 100 runs in Linux and 1 of 40 here at `--sanitize -O0`, `main` 0 of 140
    (`out/lx-sig.txt`, `out/mac-wcb.txt`). Lifted once § 9 item 1 stands.

### The spec-warden (its veto: any route leaving a callback's stack unguarded with § 9 unmoved)

12. **Standing as built**: c1 and w1 are not in the lane's spec (`grep -c "runs on the stack C called"
    spec/heroes-spec.md` reads 0 at `aa97c6b3b`; R13 item 9 not built). **Its letter is answered once c1 lands; its
    ground, on these runs**: on POSIX met at every build run, Linux `--sanitize -O2` now included (221s); on Windows
    true by reading for the door (221q), **`td` unrun on the box, and the smallest room's 288 bytes at both sanitized
    builds unexplained**, the run that settles c1's P4 clause there (§ 9 item 5); x86-64 `-O2`'s silent end the
    emulator's by every run I can make, native owed; the thunk's 16 bytes below at the told stop c1's to call C's, or
    C's to remove (item 7). Counts: c1 +23, w1 +6, both +29 vendored, the spec's bytes unchanged since my fourth
    reading; **real unmeasured**, one `--refresh` against `main`'s real 13,924.
13. **w1's condition is met again, by another shape**: `hm` no longer (221t), **`hmc` on both platforms at every build**
    (item 4). The amendment must say w1 or w1b for it, or make the route release what a `setcontext` above the callbacks
    abandons on their own coroutine's stack, as the prototype does.

### Said once

Nothing of this reading ran on Windows: every Windows fact above is lane bpp-win's files, read, or an object compiled
here and read. Not re-run by me at `aa97c6b3b`: the canaries and `helper` on POSIX, `held.hero`, `td`, the 187
signal-guard cases, x86-64 beyond D, and the CFI walk; lane bpp-win's gate (2,700 emissions, the compiler's 2,382 tests,
the net's 705) is its report's, read.

At 20:13 (`date`) the container `c5` was removed (`docker rm -f c5`), every build with it (`o/`, `ox/`, `lx/`, `base/`,
the cloned sysroot, the prototype's runtime copy, the Windows objects, each program's `build/`), and the worktree
`263-critic5` (`git worktree remove`, after its compilers and `build/`); kept here: this report, `out/`, `bin/`, the
programs' sources in `p/`, `g/`'s two C files, and `winobj/`'s two disassemblies.

## Gone with the scratch folder (added 2026-11-29)

Every path above under `.claude/worktrees/263-critic5-scratch/` was removed by the sweep hook with the original of this
report; what the report cites that is now gone:

- **Run files** (`out/`): `build2.txt`, `lx-build.txt`, `g-amd64.txt`, `csh-xr-mac.txt`, `xr2-lldb.txt`,
  `hm-csy-mac.txt`, `rt-proto.diff`, `proto-mac.txt`, `lx-proto.txt`, `band-mac.txt`, `lx-band.txt`,
  `onepast-mac.txt`, `onepast-lx.txt`, `lx-w5-O2.txt`, `uwx-mac.txt`, `lx-uwx-room.txt`, `room-mac.txt`,
  `lx-csh.txt`, `lx-xr-hm.txt`, `lx-sig.txt`, `lx-wcb.txt`, `mac-wcb.txt`, `lx-wcb-base-sO0.txt`, `cost5` and
  `cost5.raw`.
- **Scripts** (`bin/`): `b4.sh`, `depth.sh`, `leave.sh` and `costrun.sh` (copies of the fourth reading's, which stand
  in `docs/panel/263-reports/programs/critic/fourth/bin/`), and mine, `build2.sh`, `mac-build5.sh`, `mac-run5.sh`,
  `lx-build5.sh`, `lx-prog5.sh`, `lx-run5.sh`, `lx-w5.sh`, `lx-sig5.sh` and `mac-sig5.sh`. (`bin/lx-49.sh`, cited as
  the method, is the fourth reading's and stands there.)
- **Programs** (`p/`): mine, `xe/` (`xe.h`, `xe.hero`), `hmc/` (`hmc.h`, `hmc.hero`), `hjc/` (`hjc.h`, `hjc.hero`) and
  `csy/` (`csy.h`, `csy.hero`); the copies `room/` (2752's nested case and `fixedbugs-2752-levels.h`), `w2873/` (2873's
  case, its header and `fixedbugs-2522-a-raw-install.h`) and `wcb/` (lane sig4's watchdog case, its header and the raw
  install header); and the fourth reading's programs unpacked there, which stand in `evidence-fourth.tar.xz`.
- **D's files** (`g/`): `g.c` (lane bpp-win's, copied), `gw.c` (mine) and `run.sh`.
- **The Windows disassemblies** (`winobj/`): `dis-lane.txt` and `dis-base.txt`, with the two compile logs.
