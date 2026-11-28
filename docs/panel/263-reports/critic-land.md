# Panel 263, the completeness critic's fourth reading: route (b'') as the landing lanes built it (R13)

Written as it went, 2026-11-28 from 15:22 (`date`), a fresh agent, in the detached worktree
`.claude/worktrees/263-critic4` (`git worktree add --detach .claude/worktrees/263-critic4 aabd61009`, step 221p), scratch
`.claude/worktrees/263-critic4-scratch/`. Brief: `.claude/worktrees/rebel-scratch/coord/panel263-critic4-brief.md`. Read
whole first: the sitting, its amendment and the author's word on the cost (`main` at `4c0ba27a0`); my second and third
readings (`critic-reports.md`, `critic-bpp.md`); the four seats' reports; lane bpp-land's report
(`lane-bpp-land-scratch/report.md`). No sub-agent, no paid run, no commit, push, merge or GitHub write, no credential
printed, no download or `docker pull`, nothing outside the repository's root, no `pkill`, nothing built or run in another
lane's worktree, not the Windows box. **Ran** and **read** are kept apart; I give no verdict on any route.

**Lane bpp-x64's report is not where the brief names it**: `ls .claude/worktrees/lane-bpp-land-scratch/report-x64.md`
reads *No such file or directory* (15:23), and `find .claude/worktrees -maxdepth 3 -name 'report*.md'` finds only
lane bpp-land's `report.md`. What I read of lane bpp-x64 instead: step 221p's commit body (`git show aabd61009`), its
two drafts `coord/issues/d-lane-bpp-x64-1.md` and `-2.md`, the coordinator's log (`coord/agents-live.md`, 15:22 entry),
and its run files under `lane-bpp-land-scratch/x64/out/` (read only).

## 0. The ground (ran)

- **The lane's compiler** (this Mac, in my copy at `aabd61009`): `clang -I runtime seed/heroes.c runtime/runtime.c -o
  heroes` (`real 12.06`), then `./heroes build selfhost/main.hero -o heroes-next` (`real 148.35 user 109.05`),
  **`sources 7951e23b642d4aef`**, the stage 2 step 221p's body names (`out/build2.txt`).
- **The base's compiler**: `git archive 4c0ba27a0 seed runtime selfhost vendor` into `263-critic4-scratch/base/`
  (`main` today, the author's word on the cost its tip), the seed's compiler (`real 12.69`) and its stage 2 (`real
  165.03`), **`sources 36134d8432f88a51`**. `main` moved past the lane's last merge of it (`f1fa9ef9b`, merged as
  `c45c375f9`): `git diff --stat f1fa9ef9b main -- runtime selfhost/emit selfhost/cli/flags.hero seed` reads one file,
  `runtime/parts/replace.c` (+28 −3, Windows' replace), so the base differs from the lane's own base by nothing a
  program of this reading reaches on POSIX.
- Every program built by `heroes build` with `HEROES_RUNTIME` naming its compiler's own `runtime/` (`bin/b4.sh`, the
  critic's, the run form's four builds), from copies of the lane's programs (`lane-bpp-land-scratch/p/`, copied into
  `263-critic4-scratch/p/`, nothing run there). The band by `bin/depth.sh` and `bin/leave.sh`, **the critic's own from
  `docs/panel/263-reports/programs/critic/third/`, unchanged**; `bin/r1.sh` the critic's with four more answer words (`again`, `held`, `left`, `wrong`) and its panic line cut at 320 characters.
  `leave.sh` resolves to 8 bytes and never tries its floor of 16: where it reads *"about 23"* and the run at 16 returns
  with 0 bytes below, the room is written *16 or under*. Mine, beside the lane's programs: `xr2`, `hm`, `hj`, `cshd`
  (`p/`), each named where it is used.
- Load 3 to 4 on 8 cores at 15:23 (`uptime`), Amphetamine holding the machine awake (`pmset -g assertions`). No
  duration below is judged; a cost is instructions retired.

## 1. The ffi-pragmatist's class: a correct program refused

### 1.1 `csh.hero` and its shapes beside (ran, this Mac; R13 item 12)

`csh.hero` (the seat's own) and `cshv.hero` (lane bpp-land's: the same library with `needstack` and both yields
reached through function values), three runs each at the four builds, base and lane (`out/csh-mac.txt`):

| | `-O0` | `-O2` | `--sanitize -O2` | `--sanitize -O0` |
|---|---|---|---|---|
| `csh` base / **lane** | `both: 10022002` 3 of 3 / **the same** | the same / **the same** | ASan `stack-buffer-underflow` in the model's `memcpy`, 134, 3 of 3 / **the same** | the same / **the same** |
| `cshv` base / **lane** | the same / **the same** | the same / **the same** | the same / **the same** | the same / **the same** |

The route is exercised, not bypassed: lldb's auto-continuing breakpoints on the lane's `-O2` builds count **2**
entries through `hero_cb_enter_s` and **6** through `hero_cb_door_switch` in `csh` and in `cshv` alike, exit 0, the
answer right: the function-value yields go through their doors. **The veto's ground (`csh`) and its shape through a
function value do not stand on this Mac at any build**; the sanitized ends are the model's own and the base's.

### 1.2 A callback resumed on another thread: refused under the lane, an answer on `main` (ran, this Mac)

`xr.hero` (lane bpp-land's: a coroutine entered from the main thread, its callback yielding back, a thread of C's own
switching to the coroutine again) and **`xr2.hero`, mine** (`p/xr2/`: the same with values allocated before the move
and after it, two rounds), three runs each at the four builds (`out/xr-mac.txt`, `out/xr2-mac.txt`):

| | base (`main`), every build, 3 of 3 | lane, every build, 3 of 3 |
|---|---|---|
| `xr` | `answer: 15`, exit 0, **`--sanitize -O2` and `-O0` included: no report** | `panic: xr.body, which C called back on one thread and suspended inside a call it made, was resumed by C on another thread: ...`, 134 |
| `xr2` | `answer: 32`, `again: 32` (the right sums), exit 0, sanitized included, no report | the same refusal, 134, at the first round |

**So under `--sanitize` on `main` the shape is silent and its answer right.** That settles what ASan sees, not
whether the answer is the runtime's. What else `main` does, ran: **lldb stopped `xr2-base-O0` at
`hero_runtime_check_leaks` (the exit audit) and read `hero_callback_counts[0]` = 2, `[1]` = 0,
`hero_live_blocks` = 0**: two callbacks that did return are counted, on the main thread, as entered and never left.
Read in `base/runtime/parts/callback.c:100-132`: the count is stepped by the thread that enters and by the thread that
leaves, through a thread-local pointer that is NULL on a thread the program did not start, so the leave on C's thread
is a no-op. What that count governs, read in the same file's head: *"at the end of the program a count above zero
says some callback's frame never finished"*, and the leak gate then *"does not read the heap-block balance as a
missing decref"*; and the room's abort tells it (*"while K callbacks C called have not returned"*). And the code that
ran after the move is Heroes code on a thread the program did not start, which `main`'s own guard refuses at a
callback's entry with *"where this runtime's values are not safe"* (`base/runtime/parts/thread.c:133-140`), the
resumption being no entry and asking no guard. **So the base's answer is right and its state is not**: a count the
runtime trusts at exit and at the room's abort is false after every such round, by one, measured; nothing in these
runs turned that into a wrong output. Whether that makes the refusal *"a correct program refused"* (the seat's class)
or the refusal of a program the base ran on luck is the synthesis's reading and the seat's; **what the runs say**: the
program is right C, ASan is silent on it, `main` prints the right answer and leaves its own bookkeeping false, and the
spec says nothing of it today (`grep -n "thread" spec/heroes-spec.md`: no sentence on a callback C calls or resumes
on a thread of its own; panel 262's thread clause is the held R1, not on `main`).

### 1.3 The band, this Mac (ran; `out/band-mac.txt`, 15:31 to 15:33)

The alternation (`alt.hero`, the critic's) on a 256 KiB `malloc`'d coroutine stack, the deepest `n` right with 0
bytes below (`depth.sh`), and a single callback's smallest room right with 0 bytes below, with no C call (`n` 0) and
one (`n` 1) (`leave.sh`); `main` today against the lane at `aabd61009`:

| build | deepest, base / **lane** | room `n` 0, base / **lane** | room `n` 1, base / **lane** | what refuses or writes just under the lane's room |
|---|---|---|---|---|
| `-O2` | 3,274 / **4,094** | 183 / **16 or under** (the instrument's floor: at 16 it returns with 0 bytes below) | 199 / **71** | `n` 1 at 63: refused in words, 0 bytes |
| `-O0` | 778 / **1,259** | 519 / **55** | 855 / **263** | refused in words, 0 bytes |
| `--sanitize -O2` | 2,044 / **2,729** | 503 / **151** | 631 / **215** | `n` 0 at 143: returned, 32 bytes below; `n` 1 at 207: told, 16 bytes below at the stop |
| `--sanitize -O0` | 677 / **818** | 1,815 / **279** | 2,199 / **599** | refused in words, 0 bytes |

**Lane bpp-land's table of this Mac (its report's, read) reproduced to the level and the byte at every one of the 24
cells**, within `leave.sh`'s 8 bytes. No build is shallower than `main`'s, no room larger: **the band closes on this Mac at
the four builds, the sanitized ones included**, which is the amendment's registered prediction (*"P4 at the
sanitized levels ... no shallower than the base's"*). Two things the table owes beside it:

- **The base moved under the band.** My third reading's base (`8e818cf9c`) read 4,093 / 908 / 3,270 / 774 deep and 103
  / 471 rooms; `main` today reads 3,274 / 778 / 2,044 / 677 and 183 / 519 (lane bpp-land: *"214a to 214d's mark in the
  thunk moved it"*, read, not bisected by me). Against today's `main` the lane is deeper at every build; **against the
  older base it is deeper everywhere but `--sanitize -O2`, 2,729 against 3,270**. The class is judged against the base
  a program meets, `main` as it stands, so this is no refusal of the route's; it is 214a to 214d's price, which no
  reading of panel 258's has written as a depth, and it is said here so the synthesis does not read *"the band
  closed"* as *"the route costs nothing in depth"*.
- **Under the sanitizer the lane's smallest room leaves bytes below at the rooms under it**: 32 at return
  (`--sanitize -O2`, `n` 0, room 143) and 16 at the stop (`n` 1, room 207). Lane bpp-land's watchpoint names the
  first: `__asan_alloca_poison` under the header's `co_entry`, the C that burns the room, not the route. Unread by me
  for the second; both are under the room the base needs at that build (503, 631), so no program the base runs right
  meets them.

## 2. The compiler-engineer's class, and its conditions

### 2.1 The cost, held to the author's +300 on this Mac (ran; `out/cost1`, `out/count-mac.txt`)

`bin/costrun.sh` (the critic's: six rounds alternated, the first discarded, the best of five instructions retired by
`/usr/bin/time -l`), `-O2`, base `main` against the lane:

| program | base | lane | per unit |
|---|---|---|---|
| `cost_cb`, 20,000,000 callbacks | 4,202,460,054 | 9,982,832,143 | **+289.0 a callback** |
| `ccost`, 20,000,000 C calls inside one callback | 2,941,015,834 | 5,399,729,465 | **+122.9 a C call** |
| `ccout`, 20,000,000 C calls outside every callback | 2,879,221,619 | 2,939,249,801 | +3.0 a call |
| `cost_rec`, panel 104's recursion | 122,420,374 | 122,457,311 | +0.03% |

lldb's count of the 1,000th callback from the thunk's first instruction to its return, by function (lane bpp-land's
`count.py`, unchanged but its module's name): **base 197, lane 490** (+293): `hero_cb_decide` 96, `hero_cb_enter_s`
75, `_tlv_get_addr` 72 (the base's 32), `hero_callback_asked` 32, the runner 30, `hero_unwind_handed` 23, `hero_cb_left`
22, and the rest under 17 each. **+289 a callback is under the author's +300**, lane bpp-land's 221m figure to the
instruction, and the coordinator's *"AArch64 lldb 490 unchanged"* after 221p reads 490 here too. **A C call made inside
a callback now costs +123** (lane bpp-land's 221f read +109; the amendment's item 7 asked it *"measured again"*): the
author's word names a callback's cost and not this one, which no seat's veto names either; it is written so the
synthesis can see it moved by 14 since the number it cites.

### 2.2 Bytes below a stack in the shapes the route claims (ran, this Mac; `out/canary-mac.txt`)

The counting canary (kinds 4, `malloc`, and 6, a static array) at `CO_N` 1,500, 2,000, 9,000, 10,000 and 100,000, and
`helper.hero` at 10,000 and 30,000, every build, one run each, the count taken where the run ends:

- **lane: 0 bytes in every one of its 48 runs, every one counted**: told *"stack exhausted in <m.f>"* (plain), ASan's `stack-overflow`
  with the header's *"at the stop 0"* (sanitized), or right where the stack holds it (`-O2` and `--sanitize -O2` at
  1,500 and 2,000).
- **base: a nonzero count in 29 of its 48, and 11 ending with no count**, up to the whole 256 KiB read: at exit 0 (`-O2` n 9,000: 25,989; n 10,000:
  57,985; `--sanitize -O0` n 1,500: 129,614; `helper --sanitize -O2` n 30,000: 262,080 at exit 0), then the false
  thread message (*"canary4.deep ran on a thread this program did not start"*), a false null read *"called from
  hero_callback_step"* (`helper -O0`), hangs (124), 132 and 137, or ASan's SEGV and BUS.
- **Shape D** (`dshape`, C's own recursion under a callback): `-O0` n 4,000 81,431 (base) / 81,408 (lane) at exit 0,
  `--sanitize -O0` 152,297 on both: the base's writes, C's own, which c1 assigns to C.
- One change the table shows that is the route's sizing and not a refusal: at `-O0` n 1,500 and 2,000 the lane is told
  where the base returned having written 24,069 and 112,556 bytes below: the runtime stack holds the 256 KiB C's
  range had (R11), and `-O0`'s frames need more; the base ran them only by writing below.

### 2.3 Panel 258's R2 across the route's stacks (ran, this Mac; `out/uwx-mac.txt`)

`uwx.hero` (1,000 rounds, `hero_runtime_live()` after the exit audit), `UW_KIND` 0 (the thread's own stack), 1 (a
static array), 2 (a `malloc`'d block):

| | `-O0` | `-O2` | `--sanitize -O2` | `--sanitize -O0` |
|---|---|---|---|---|
| base | 0 / 11,000 / 11,000 | the same | the same | the same |
| **lane** | **0** / 11,000 / 11,000 | **0** / 11,000 / 11,000 | **0** / 11,000 / 11,000 | **0** / 11,000 / 11,000 |

Every run *"C jumped over the callbacks 1000 times"*, exit 0. **The amendment's prediction (*"`uwx` reads 0 live
blocks at exit on the thread's own stack with the switch"*) holds at the four builds here**, where my third reading's
merge read 11,000; on a static array and a `malloc`'d block the lane reads what `main`'s 214d alone reads, 214d's own
one-stack rule, which the case's header is owed by R13 item 4.

### 2.4 What the route holds, and the bound (ran, this Mac; `out/held-td-wide-mac.txt`, `out/hm-mac.txt`, `out/hj-mac.txt`)

- **`held.hero`** (64 KiB coroutines, callbacks suspended for good): base runs `HELD_N` 9,000, 20,000 and 100,000;
  **lane right at 9,000, and at 20,000 and 100,000 told at 13,107** (*"... while 13107 callbacks C called have not
  returned, 13107 stacks this runtime gave callbacks holding 1073725440 bytes of it"*), both levels: R11's arithmetic,
  lane bpp-land's number, the amendment's prediction (at least the base's 9,000) held.
- **A shape beside it nobody ran, mine** (`p/hm/`): callbacks entered **from the main thread's own stack** and left
  for good by C's `setcontext` back to a context it saved above them, the next one called on the same stack (correct
  C: the saving frame is live, as a `longjmp`'s is). **Base: right at `HM_N` 128, 200 and 20,000, every build. Lane:
  right at 128, and at 200 and 20,000 told at every build**, *"... while 128 callbacks C called have not returned, 128
  stacks this runtime gave callbacks ..."*: R11 sizes each held stack as the thread's own, 8 MiB, so 1 GiB holds 128.
  **Its `longjmp` twin** (`p/hj/`, the same with `setjmp`/`longjmp`): **right at 20,000 on both sides, every build**:
  the jump gives back what it abandons (`hero_cb_jumped`) and the `setcontext` does not. So the bound a correct
  program meets is not one number: 13,107 for a 64 KiB coroutine's callbacks, **128 for callbacks C abandons by
  `setcontext` on the thread's own stack**, and, by lane bpp-x64's draft (`d-lane-bpp-x64-2`, read, not run by me),
  about 15 on Windows, whose main thread reserves 64 MiB. **That is the warden's w1 condition, measured**: its *"would
  change my mind: ... a correct program's count of suspended callbacks passing 1 GiB ÷ S, which makes w1b ... the
  text"*; here S is 8 MiB, 1 GiB ÷ S is 128, and a correct program passes it 20,000 times on `main`.
- **`td.hero`** (how far below C's `sp` a trivial callback reaches, 256 bytes the probe's floor), two runs each: base
  256 / 596 / 416 / 1,592 (`-O2` / `-O0` / `--sanitize -O2` / `--sanitize -O0`), **lane 256 at every build**: the
  runtime's frames before the switch are off C's stack at the four builds (P4), as far as this probe can see.
- **`wide.hero`** (ten integers, two doubles, a 24-byte record each way): `wrong: 0` at the four builds, both sides.

## 3. Linux arm64 (ran in `heroes-linux-arm64:latest`, one container `c4`, `--pull never`)

Both compilers built in the image from `git archive` of the two commits (`bin/lx-build.sh`, `out/lx-build.txt`): the
lane's stage 2 `real 2m52`, **`sources 7951e23b642d4aef`**, the base's `real 2m44`, **`sources 36134d8432f88a51`**,
the Mac's two. Every program built there by `heroes build` (`bin/lx-run.sh`, `out/lx-run.txt`).

### 3.1 The band (ran)

| build | deepest, base / **lane** | room `n` 0, base / **lane** | room `n` 1, base / **lane** |
|---|---|---|---|
| `-O2` | 3,275 / **4,095** | 1,047 / **16 or under** (the floor) | 1,047 / **39** |
| `-O0` | 817 / **1,364** | 1,255 / **55** | 1,255 / **247** |
| `--sanitize -O2` | 2,337 / **2,729** | 1,175 / **119** | 1,175 / **151** |
| `--sanitize -O0` | 707 / **861** | 2,183 / **263** | 2,183 / **519** |

**Lane bpp-land's Linux table reproduced at every cell; no build shallower, no room larger: the band closes in Linux
arm64 at the four builds.** Beside it, read and unexplained by me: **`main`'s own single-callback room in Linux is
1,047 at `-O2` with or without a C call** (`n` 0 and `n` 1 the same at every build), where my third reading's base
(`8e818cf9c`) read 23 or under; something `main` gained since needs about a kilobyte below C's `sp` before or around a
callback's first frame there, the same at every `n`. Not the route's (the lane needs 23), so no veto reads on it; a
question for whoever owns 214a to 214d and steps 199s to 199t, unbisected.

### 3.2 `csh.hero` and `cshv.hero`: **the seat's ground stands at one build** (ran)

| | `-O0` | `-O2` | `--sanitize -O2` | `--sanitize -O0` |
|---|---|---|---|---|
| `csh` base | `both: 10022002` 3 of 3 | the same | **`both: 10022002` 3 of 3** | `task stack overflow`, 134, 3 of 3 |
| **`csh` lane** | **the same** | **the same** | **`task stack overflow`, 134, 3 of 3** | the same |
| `cshv` base / **lane** | right / **right** | right / **right** | **right 3 of 3 / `task stack overflow` 3 of 3** | 134 / 134 |

**At Linux arm64 `--sanitize -O2` the seat's own program is right on `main` and ends `task stack overflow` under the
lane, 3 of 3, and so does its function-value shape.** My third reading at `2dd6d086f` read both sides right there
(lane bpp's 217e had failed it, *"gone since 217f"*); lane bpp-land's case for the shape passes at the four builds in
Linux by its report, but its header is not `csh.h`. The mechanism, ran:

- With `ASAN_OPTIONS=detect_stack_use_after_return=0`, **both sides pass `needstack`** and end in the model's own
  `memcpy` underflow (`stack-buffer-underflow`), as both do on this Mac, where the option is off by default.
- **A copy of `csh.h` printing `needstack`'s local** (`p/cshd/`, mine): at `-O2` the local lies 262,015 bytes above
  the block on both sides; at `--sanitize -O2` it lies at `0xfbff…`, **ASan's fake stack**, 4 TiB below the block, on
  both sides once the print makes the local escape.
- **The disassembly** (lldb in the image): the lane's door C side for the call, `hero_ccr_h_csh_csh_needstack`, calls
  **`__asan_stack_malloc_0`** at its entry, so the frame `needstack` is inlined into is taken from ASan's heap; the
  base's `h_csh_body`, into which the same call is inlined beside the yields' `swapcontext`, calls no
  `__asan_stack_malloc`. **So under Linux's default use-after-return detection, the door's own C function puts C's
  measuring local on ASan's heap, and a library that measures its stack from a local's address reads a heap
  address.** Read, not run: a function calling a `returns_twice` function (glibc declares `swapcontext` so, as I
  recall it, unread here) is given no fake frame, which would be why the base's body keeps it on the stack.

What the synthesis must weigh: the program is right on `main` at that build and refused under the route, 3 of 3,
which is the seat's veto in its own words; and its rightness on `main` rests on the same instrument's choice of which
frame to move to its heap, the model's `needstack` being inlined C in a header, where libtask's is compiled into the
library (recalled). A door's C side kept off ASan's fake stack (`__attribute__((no_sanitize("address")))` on the
function, or the use-after-return part alone) is the build that would settle it, unbuilt.

### 3.3 The rest (ran)

- **`xr`, `xr2`**: base right at the four builds, `--sanitize` included, no report; lane refused in words, 3 of 3 each:
  this Mac's outcomes.
- **`held`**: base runs 9,000, 20,000 and 100,000; lane right at 9,000 and told past at both levels, *"while 15420 callbacks C called have not
  returned"*. **`hm`**: base right at 128, 200 and 20,000, every build; **lane told at 128 at `-O0`, `-O2` and
  `--sanitize -O0`, *"while 127 callbacks ..."* (a 4 KiB page here), and at 200 at `--sanitize -O2`**. **`hj`** (the `longjmp` twin): right at 20,000 on both sides, every
  build.
- **`uwx`**: base 0 / 11,000 / 11,000 and **lane 0 / 11,000 / 11,000 at the four builds**: R2 crosses the route's
  stacks in Linux too, the run lane bpp-land's report had for kind 0 and my third reading had not.
- **`td`**: base 1,104 / 1,248 / 1,152 / 2,016 bytes at the first call (`-O2` / `-O0` / `--sanitize -O2` / `-O0`),
  **lane 256 (the floor) at every build and call**. **`wide`**: `wrong: 0` everywhere.
- **The canaries and `helper`**: lane 0 bytes, told or right, in all 28 of its counted runs; **the other 20, at the sanitized builds, ASan's
  own `stack-overflow`, exit 1, uncounted** (ASan's report reaches neither `raise` nor `abort` in Linux, as the
  compiler-engineer's (b) runs read): told, and no count says how many bytes. Base: a nonzero count in 25 of its 48
  runs and 15 ending with no count, at exit 0 among them (`-O2` n 9,000 19,453; n 10,000 43,449), `exit 139` with nothing said (`canary6 -O0`).
- **Shape D**: base 41,972 / lane 41,956 at `-O0` n 4,000, exit 0; C's writes.

### 3.4 The 49 bytes at `--sanitize -O0`, and the bytes past the deepest everywhere (ran)

`alt-lane-sO0` past its deepest (`n` 862, 1,000, 2,000, 3,000, 100,000): **told** *"C called back alt.step below the
lowest byte of the stack C was running on ...: C's own frames had already run past it"*, **49 bytes below, the
lowest 120**, every `n` (`out/lx-49.txt`); the base at 862 and 1,000: exit 0, 56,382 and 107,146 bytes below.
**Who writes them**, by a hardware watchpoint a word (`bin/lx-49.sh`, the third reading's method: lldb in the image, a
break at the header's `co_entry`, `watchpoint set expression -w write -s 8 -- (char *)co_block + 262144 - K` for K 8
to 120 in steps of 8, one session each; `out/lx-49-watch.txt`): the words at K 40 to 64 are first changed by
**`c_again_` (`co.h:82`), C's own frame**, under the door's C side `hero_ccr_h_alt_c_again`; the words at K 104 to
120 by **`h_0cb_alt_step` (`alt.c:245-246`), the thunk**, C's callee, its frame record and argument (`0x8a`, 138);
K 8 to 32 and 72 to 96 unchanged. **So the 49 bytes are C's own frame and the thunk's frame, written by C's call made
with C's stack pointer already past the lowest byte; nothing of the runtime's writes there**, as lane bpp-land read
it. **The same shape at the other builds** (`out/onepast-mac.txt`, `out/onepast-lx.txt`): one past the lane's deepest
and on to 100,000, told every run, **with 0 bytes below at this Mac's `-O2` and `--sanitize -O2` only**; 24 (`-O0`)
and 81 (`--sanitize -O0`) here; 33, 25, 16 and 49 in Linux. R13's item 11 asks *"told with 0 bytes one past"*: met at
two of the eight; at the other six the bytes are C's frame and the thunk's, which a frameless thunk would halve (lane
bpp-land's reading, unbuilt).

## 4. Linux x86-64 (ran, emulated: compiled in `c4` for `x86_64-linux-gnu`, run in a local amd64 image)

**How, said whole, because it is a shortcut**: each program emitted by the image's own stage 2 of each side
(`--emit-c`), then compiled by the image's clang 22.1.8 with `--target=x86_64-linux-gnu --sysroot=<lane bpp-x64's
sysroot>` (184 MiB, copied with `cp -c` from `lane-bpp-land-scratch/x64/sysroot`, an amd64 image's glibc 2.39, nothing
pulled), the side's own runtime compiled the same way, the compiler's own words for Linux from lane bpp-x64's
`lx-cross.sh` plus `-ldl` (`bin/lx64-cross.sh`); then run in `ubuntu:24.04` with `--platform linux/amd64 --pull
never` (`uname -m`: `x86_64`, emulated; `ldd`: glibc 2.39) by `bin/x64-run.sh`. **Not the compiler's own build**: no
`heroes build` ran on x86-64, `-Werror=` words the compiler adds are missing, and **only `-O0` and `-O2`**: the image
holds no x86-64 sanitizer runtime of clang's (`ls /usr/lib/llvm-*/lib/clang/*/lib/linux/`: aarch64 alone), so the
sanitized builds are unrun on x86-64. `csh.h`, `cshv`'s copy and `td.h` read the stack pointer by an AArch64 `mov`;
I gave each an `#if defined(__x86_64__)` twin (`mov %%rsp`), and put `csh_call_on`'s AArch64 assembly, used only under
`CSH_B`, under `#if defined(__aarch64__)`: nothing an arm64 build compiles moved.

| | base `-O2` / **lane** | base `-O0` / **lane** |
|---|---|---|
| the alternation's deepest | 3,274 / **4,094** | 817 / **1,364** |
| room `n` 0 | 1,671 / **16 or under** | 1,879 / **39** |
| room `n` 1 | 1,671 / **55** | 1,879 / **231** |
| `csh`, `cshv` | `both: 10022002` 3 of 3 each / **the same** | the same / **the same** |
| `xr`, `xr2` | right 3 of 3 / **refused in words** | the same / **the same** |
| `held` 9,000 / 20,000 | right, right / **right, told** | the same / **the same** |
| `hm` 128 / 200 / 20,000 | right everywhere / **told from 128** | the same / **the same** |
| `hj` 128 / 200 / 20,000 | right / **right** | right / **right** |
| `uwx` kinds 0 / 1 / 2 | 0 / 11,000 / 11,000 / **0 / 11,000 / 11,000** | the same / **the same** |
| `td` (first call) | 1,736 / **256** | 1,912 / **256** |
| `wide` | `wrong: 0` / **the same** | the same / **the same** |

**So the band closes on x86-64 at both plain levels, `csh` and its function-value shape are right, and R2 crosses
the System V stub** (the forced unwind releases all on the thread's own stack, which it can only do through the
switches' CFI). **The canaries** (`out/x64-run.txt`): lane 0 bytes, told or right, in every counted run; base a
nonzero count in 16 of 24 runs (`-O2` n 10,000: 57,961 at exit 0) and 4 ending `exit 139` with nothing said.

**And one silent end, the lane's, nobody had run**: **`helper.hero` at `-O2`, lane, `CO_N` 9,000, 10,000, 30,000 and
100,000: `exit 139`, `Segmentation fault`, nothing said, 2 of 2 at each** (`out/x64-helper.txt`); right with 0 bytes at
1,000, 5,000 and 8,000; **at `-O0` told** *"stack exhausted in helper.walk"*, and `canary4`/`canary6`'s own recursion
told at both levels. The base at `-O2` n 10,000 returns having written 57,953 bytes below; my Mac and Linux arm64 runs
of the lane tell the same program *"stack exhausted in helper.walk"* at every build. The shape is a recursion in a
helper the callback calls (its address never taken), running off the runtime stack's guard. **Whether it is the
route's or the emulator's is unrun**: the emulator delivered the runtime's own guard signal and its told end for
`canary.deep` in these same runs, which makes the emulator less likely and proves nothing; a native x86-64 run (the
CI's leg, or a `-g` build under a debugger there) settles it. No count is printed at a 139, so whether anything was
written below C's stack in it is unread (the recursion is on the runtime stack, so C's block is not its path).

## 5. CFI on every switch (ran, arm64; read, x86-64)

lldb's backtrace from `c_again_`, C called through a door two levels deep in the alternation (`CO_N` 3, a breakpoint
with an ignore count of 1): **this Mac `-O0` and `-O2`, and Linux arm64 at the four builds** (`out/cfi-lx.txt`), the
unwinder walks C's frame, the door's C side, `hero_cb_door_switch`, the door's Heroes side, the program's function, the
runner, `hero_cb_enter_s`, the thunk, then C again, through a second door and entry, to `co_entry` and the coroutine's
trampoline: **both switches crossed at every level, every build run**. On the thread's own stack (`cost_cb-lane-O2`,
this Mac) the walk reaches `main` and `dyld`'s `start`. **x86-64, read**: lane bpp-x64's `llvm-dwarfdump` of the
System V stub (`x64/out/cfi-x86.txt`) holds the three `DW_CFA` expressions over `rbp` the compiler-engineer named; ran
only through R2's forced unwind above (`uwx` kind 0 releasing all), no debugger in the emulated image. **Windows,
read**: lane bpp-x64's `.pdata`/`.xdata` for the stub and the door (step 221p's body), run on the box by that lane
(`uwx` right there, by its log), not by me.

## 6. Windows x64: read only (lane bpp-x64's runs on the box; the box is not mine)

From `lane-bpp-land-scratch/x64/out/` (read 15:50): the band, `win-band-base.txt` (`main` at `3dd4206de`, the box's
pre-route compiler) against `win-band-route4.txt`, a model with its own switch naming itself in the thread information
block (`wcanary.h`) and a `CreateFiberEx` fibre (kind 7):

| | deepest `-O2`, base / route | deepest `-O0` | room `n` 0 `-O2` | room `n` 1 `-O2` | room `n` 1 `-O0` |
|---|---|---|---|---|---|
| kind 4 (a `malloc`'d block) | 2,728 / **909** | 743 / **629** | 32 / 32 | 128 / **320** | 528 / 448 |
| kind 7 (a fibre) | 2,552 / **849** | 694 / **588** | | | |

**The band does not close on Windows**: a third of the base's depth at `-O2`, and a single callback calling C needing
320 bytes where the base needs 128 (`d-lane-bpp-x64-1`, `blocking`: the door's frame on C's stack, 144 bytes, and the
32 bytes of home space every call takes there; its own arithmetic says the three savings it names leave about 120
bytes a level against the base's 96, *"the band would narrow and ... still not close"*, unbuilt). The models' canary
(`win-cases-route5.txt`): kinds 4, 6 and 7 right with 0 below at 1,000 and told `stack exhausted` at 10,000,000,
`-O0` and `-O2`; `wcsh` right; **`uwx` *"every value they held collected: false"***, R2 being POSIX's alone, as on
`main` (`d-lane-bpp-x64-2`). Sanitized builds on the box: none in these files. **Lane bpp-win is repairing both
drafts now; its numbers had not reached me when this was written (no commit past `aabd61009` on `lane-bpp-land`, no
`report-win.md`, 15:53).**

## 7. The spec-warden's veto: c1's ground (ran where it says; the real count not spent)

c1, as the amendment adopts it for § 9's last bullet: *"running out of stack aborts, and C that a callback calls runs
on the stack C called the callback on, where running out is C's."* Its ground, clause by clause, on these runs:

- **The runtime's frames before the switch** (P4): `td` reaches only the probe's 256-byte floor below C's `sp` under
  the lane at the four builds on this Mac and in Linux arm64, and at both plain levels on x86-64, where `main` reaches
  596 to 2,016. **Met as far as the probe sees**, on three of the four platforms; Windows unrun by me (its door frame of
  144 bytes is C's-stack frame of the route's, by lane bpp-x64's reading).
- **The door on a call through a function value** (R13 item 12): `cshv` right at the plain levels on all three
  platforms run, its yields through function values crossing six doors (lldb, this Mac). **Met**, with the one
  exception of § 3.2: at Linux `--sanitize -O2` the door's own C function is moved to ASan's heap and a C library
  measuring its stack there reads a heap address (`csh` and `cshv` alike), so *"runs on the stack C called the
  callback on"* is false at that build for C inlined into the door: its frame is ASan's.
- **"Running out of stack aborts"** for every frame the program makes: told with 0 bytes in every counted canary,
  `helper` and alternation run on this Mac, Linux arm64 and x86-64, **but `helper.hero` at x86-64 `-O2` dies `exit
  139` with nothing said** (§ 4), which falsifies *"aborts"* there if the route and not the emulator is its cause; and
  at the sanitized Linux builds the end is ASan's report at exit 1, not the runtime's words, as on `main`.
- **"Where running out is C's"**: shape D writes the base's bytes on every platform (81,408 / 41,956 / 41,957 at `-O0`
  n 4,000 on this Mac, Linux arm64, x86-64); one past the alternation's deepest the told stop leaves C's frame and
  **the thunk's frame** below the stack at six of eight builds (§ 3.4): the thunk is the program's own emitted function
  C called, so whether its 16 to 32 bytes are *"C's"* is c1's reading to settle, or a frameless thunk's to remove.
- **Every platform § 9 speaks for**: x86-64 switches since 221p, and **Windows' band is open** (§ 6). The amendment
  wrote *"c1 lands only with items 2, 12, 14 and 15"*: 14 ran here at the plain levels, 15 ran on the box with its
  band refused.

**The counts, offline** (ran: `heroes-next measure`, the lane's stage 2, from my worktree's root, no request; each text
applied to `main`'s spec today, `deca4f570f4bd3bd`, which holds R1's *"may abort"* since lane r1-263, by the
amendment's own anchors, each asserted to match once; `spec/`):

| text | claude-legacy | cl100k_base |
|---|---|---|
| `main` today | 10,426 | 10,615 |
| c1 | 10,449 (+23) | 10,638 (+23) |
| w1 | 10,432 (+6) | 10,621 (+6) |
| **c1 with w1** | **10,455 (+29)** | **10,644 (+29)** |

**The real count is unmeasured and I did not spend it**: it is `heroes measure spec/heroes-spec.md --refresh` in a
worktree whose spec holds c1 and w1, `.env`'s key loaded in a subshell (its length printed, never its value), one
request to the count endpoint, the spec restored and `shasum` read after, the warden's own procedure of 2026-11-27
(`spec-warden.md`, its ran list); the pin it is held to is `main`'s real 13,924 (the coordinator's log of lane
r1-263: R1 *"+75 real (13,849 -> 13,924)"*, read, not re-counted by me).

**And w1's own condition, measured** (§ 2.4): *"the seats' count of suspended callbacks a correct program reaches below
1 GiB ÷ S, or w1b instead"*: `hm.hero`, a correct program the base runs 20,000 times, passes 1 GiB ÷ 8 MiB at the 129th
callback C abandons by `setcontext` on the thread's own stack, on all three platforms run, while its `longjmp` twin
runs; and on Windows the same bound is about 15 by lane bpp-x64's arithmetic. That is the run the warden named as
what would turn its text from w1 to w1b, or the route's holding from `setcontext` to release as a jump does.

## 8. The census: the bless of 1,307 emissions, the ten Linux files, and #2925 (ran)

- **221p's bless is the key line alone**: `git diff --numstat aabd61009^ aabd61009 -- tests/emission` reads 1,307
  files, each `+1 −1`, and `git diff -U0` of them holds **0** changed lines that are not `hero_program_sources`. The
  tree holds 1,324 emissions and its README; the 17 not moved are the `ir-*` ones (`out/unmoved221p.txt`).
- **The keys are this tree's**: `examples/collatz/main.hero --emit-c` by my stage 2 writes `28c87b1633d2082e`, the
  blessed line's.
- **The ten Linux-bytes files read red on this Mac at the lane, 8 of them compared here** (`heroes-next run
  tests/harness/main.hero -- heroes-next emission <name>`, my copy, `out/emission-*-mac.txt`): `sqlite` 4 and 2,
  `ledger` 2 and 1, `ffi-missing-link` 2 and 1, `ffi-out-parameter-guard` 2 and 1, `fixedbugs-2291` 6 and 3,
  `fixedbugs-568` 8 and 1: **8 red, each *"no longer emits what it was blessed to emit"*, the first difference
  `#ifdef MAC_OS_VERSION_11_0` where Linux's bytes hold `#include "heroes_standard.h"`**. #2925 is this, on the lane's
  tree as on `main`'s; the route did not make it and does not mend it.
- **What a merge moves** (ran on one program, the rest an inference from the key's rule): `main` holds
  `runtime/parts/replace.c` +28 −3 since the lane's last merge of it (`git diff --stat f1fa9ef9b main -- runtime`), and
  every program's key carries the runtime's (`emit/provenance.hero:13-14`, *"every file `runtime.c` includes, keyed by
  its bytes"*): **collatz's key under the lane's runtime with `main`'s `replace.c` reads `1fee34941a2ff3ce`, not the
  blessed `28c87b1633d2082e`**. So after the merge every one of the 1,307 key lines moves once more.
- **`main`'s own `tests/emission` holds 1,166 files to the lane's 1,325** (`git ls-tree`): the lane's 221n bless
  carries `main`'s 149 unblessed programs and the 1,163 moved by defect 2874 (`bool` against `_Bool`, open); the merge
  brings them.

**What the trunk's bless must do after the merge, then**: on the merged tree's stage 2 on this Mac, bless the
emissions again and hold the result to the key line alone outside the programs the merge's other side moved (`git
diff -U0 -- tests/emission | grep -E '^[-+][^-+]' | grep -vc hero_program_sources` reading 0, as 221p's did); give the
ten Linux-bytes files their new key line in Linux's bytes (the key is the same on both, being file digests; or bless
them in the image as 221o did); and **decide #2925 before the merge's gate**, since on this Mac `emission` reads those
8 red whatever is blessed: a Darwin twin for them in `tests/harness/platform_skips.hero`, or the guard's saves made
independent of the platform's headers. Defect 2874's symptom closes with the merge's bless; its cause (`bool`
written `_Bool`) is the compiler's and stays its own question.

## 9. Beside the vetoes (ran, or read where it says)

- **The defect's reproducers** (`p/repro/`, this Mac, `-O0` and `-O2`, one run each; `out/repro-mac.txt`): lane told
  *"stack exhausted in <m>.deep"* for `malloc`, `static`, `guarded`, `bare` and `thread` at both levels; base hangs
  (`malloc -O2`, `static` both, 124). **The route's own cases**: `heroes-next run tests/harness/main.hero --
  heroes-next run fixedbugs-2913` in my copy: **9 passed, 0 failed** (`out/run-2913-mac.txt`).
- **`main`'s own room for a single callback moved under everyone**: 183 here (103 at `8e818cf9c`), 1,047 in Linux
  arm64 (23 or under then), 1,671 on x86-64, the same with a C call or without. Not the route's, which needs 23 to 55;
  unbisected, and a question for 214a to 214d's and 199s to 199t's owners.
- **Not run by me**: the spawn doors' nesting floor (condition (1); lane bpp-land's emission census and the compiler's
  own tests read it, not a `check` of a 13,000-term sum); the 187 signal-guard cases (lane bpp-land's `run` whole,
  1,234 and 0 on this Mac); OpenSSL's fibre (`ofib`); x86-64 under the sanitizer; anything on Windows; a real copy-stack
  library and a conservative collector; the compiler's speed (item 8, still the coordinator's still hour).
- **The historian** (advisory) is unmoved: (b'') is the shape it verified for OCaml 5.

## What the synthesis's second amendment must settle

Each seat's veto, held to these runs; *lifted*, *lifted only once lane bpp-win's repair stands*, or *standing*, with
the command that settled it. Every path is under `263-critic4-scratch/`.

### The ffi-pragmatist (its veto of (b) as stated on `csh.hero`; its class, a correct program refused)

1. **`csh.hero` and its function-value shape: lifted at the plain levels on this Mac, Linux arm64 and x86-64, and
   on this Mac's sanitized builds (the model's own end on both sides); STANDING at Linux arm64 `--sanitize -O2`**:
   `main` right 3 of 3, the lane `task stack overflow` 3 of 3, `csh` and `cshv` alike. The door's C function takes an
   ASan fake frame (`__asan_stack_malloc_0` at its entry), so the inlined `needstack` reads ASan's heap; with
   `detect_stack_use_after_return=0` both sides pass it. Settled by `docker exec c4 /s/bin/r1.sh
   /s/ox/csh/csh-{base,lane}-sO2` (`out/lx-run.txt`), the same under `ASAN_OPTIONS=detect_stack_use_after_return=0`,
   `p/cshd/`'s print, and `lldb --batch -o "disassemble -n hero_ccr_h_csh_csh_needstack"`. **The second amendment
   must say whether a program whose rightness on `main` rests on ASan's choice of frames is in the seat's class**; the
   build that would answer it either way: the door's C side kept off ASan's fake stack, unbuilt.
2. **The band: lifted on this Mac (four builds), Linux arm64 (four builds) and Linux x86-64 (`-O0`, `-O2`; the
   sanitized builds unrun there, no x86-64 sanitizer runtime in the image); lifted only once lane bpp-win's repair
   stands on Windows**, where it is open (909 against 2,728 at `-O2`, room 320 against 128; `d-lane-bpp-x64-1`, whose
   own arithmetic says the three savings it names would narrow and not close it). Settled by `bin/mac-band.sh`
   (`out/band-mac.txt`), `bin/lx-run.sh`'s band (`out/lx-run.txt`), `bin/x64-run.sh` (`out/x64-run.txt`); Windows by
   lane bpp-win's numbers on the box, which had not reached me. Beside it: **the base moved** (214a to 214d), so the
   lane is shallower than my third reading's base at `--sanitize -O2` here (2,729 against 3,270) though deeper than
   `main`'s (2,044); the amendment's *"no shallower than the base's"* is held against `main` as it stands.
3. **A callback resumed on another thread (R13 item 12): the synthesis's reading, on a run**: `main` gives `answer:
   15` and `32`/`32` at the four builds on three platforms, `--sanitize` silent, **and counts every such callback as
   never left** (`hero_callback_counts[0]` = 2 at the exit audit after two rounds, lldb), which the leak gate and the
   room's abort then trust; its Heroes code runs on a thread `main`'s own guard calls not safe. The lane refuses it in
   words at every build. Settled by `bin/r1.sh o/xr{,2}-{base,lane}-<lv>` and the lldb line in § 1.2. No veto is
   lifted or cast by it until the synthesis says which reading holds; the spec says nothing of it today.
4. **The held stacks' bound (R11): standing in its class for one shape nobody had run, unless w1's price covers it**:
   `hm.hero` (callbacks C abandons by `setcontext` on the thread's own stack) runs 20,000 on `main` and is told at the
   128th or 129th under the lane on all three platforms, its `longjmp` twin running 20,000; `held.hero` (64 KiB
   coroutines) told at 13,107 here and 15,420 in Linux, as R11 predicted; Windows about 15 (`d-lane-bpp-x64-2`'s
   arithmetic, read). Settled by `bin/r1.sh o/hm-{base,lane}-<lv> HM_N=20000` and `o/hj-…` (`out/hm-mac.txt`,
   `out/hj-mac.txt`, `out/lx-run.txt`, `out/x64-run.txt`). The amendment must say whether a `setcontext` back above a
   callback on the same stack is released as a jump is, or held under w1 (and then whether w1 or w1b, below).

### The compiler-engineer (its veto of (c1), untouched; its class, bytes below a stack in a shape the route claims; its seven conditions on (b), held to (b''))

5. **Bytes the runtime writes below a stack: lifted on this Mac, Linux arm64 and x86-64**: 0 in every counted canary,
   `helper` and reproducer run (48 of 48 here, 28 counted of 48 in Linux, the other 20 ASan's own uncounted end at the
   sanitized builds; every counted run on x86-64), the 368 bytes gone. Settled by `out/canary-mac.txt`,
   `out/lx-run.txt`, `out/x64-run.txt`, `out/repro-mac.txt`, `out/run-2913-mac.txt`.
6. **One past the alternation's deepest: standing in its letter at six of eight builds**, told every run, with 16 to
   81 bytes below (`out/onepast-mac.txt`, `out/onepast-lx.txt`); at Linux `--sanitize -O0` the 49 are **C's own frame
   (`c_again_`, K 40 to 64) and the thunk's (`h_0cb_alt_step`, K 104 to 120)**, nothing of the runtime's (`bin/lx-49.sh`,
   `out/lx-49-watch.txt`). R13 item 11 asked *"told with 0 bytes one past"*: met at this Mac's `-O2` and `--sanitize
   -O2` only. **The amendment must say whether the thunk's frame, the program's emitted function on C's stack written
   by C's call, is *"C's"* under c1**, or owe the frameless thunk lane bpp-land named (unbuilt).
7. **x86-64: `helper.hero` at `-O2` dies `exit 139`, nothing said, at every `CO_N` from 9,000 to 100,000, 2 of 2**,
   where Mac and Linux arm64 tell it and x86-64 `-O0` tells it (`out/x64-helper.txt`): **standing until a native
   x86-64 run says whether it is the route's or the emulator's** (the CI's leg, or a debugger on a real machine).
8. **Panel 258's R2 across the stacks: lifted on POSIX** (`uwx` kind 0 reads 0 at the four builds here and in Linux and
   at both plain builds on x86-64, `out/uwx-mac.txt`, `out/lx-run.txt`, `out/x64-run.txt`); **on Windows lifted only
   once lane bpp-win's repair stands** (R2 is POSIX's alone, `uwx` *"collected: false"* there, `d-lane-bpp-x64-2`,
   read). **CFI on every switch: lifted on both arm64 platforms** (lldb crosses both switches at every level, this Mac
   `-O0`/`-O2`, Linux the four builds, `out/cfi-lx.txt`); x86-64 by its forced unwind and lane bpp-x64's
   `llvm-dwarfdump` (read); Windows read.
9. **The cost: lifted on this Mac by the author's word**: +289.0 instructions a callback (`bin/costrun.sh`,
   `out/cost1`), lldb 197 against 490 (`out/count-mac.txt`), under +300. **A C call inside a callback now +122.9**, up
   from the +109 the amendment cites: under no seat's veto and no word of the author's, written so it is seen.
   **x86-64 and Windows: unmeasured**; lane bpp-x64's report, which the brief says holds its table, does not exist
   (§ head), and the coordinator's log carries its summary: the stub's path 22 instructions longer on System V and 15
   on Windows than AArch64's 72 (read; across instruction sets a count is no comparison, and the author's ceiling is
   this Mac's).

### The spec-warden (its veto: any route leaving a callback's stack unguarded with § 9 unmoved)

10. **Standing as built**: c1 and w1 are not in the lane's spec (item 9 not built; the amendment's own rule, *"c1 lands
    only with items 2, 12, 14 and 15"*). **Its letter is answered once c1 lands; its ground, on these runs**: the
    runtime's frames before the switch off C's stack on three platforms (`td`, the probe's floor, every build run);
    the door on a function value's call right except at Linux `--sanitize -O2` (item 1); *"running out of stack
    aborts"* false at x86-64 `-O2` for `helper` if item 7 is the route's; the thunk's frame below at the told stop
    (item 6); Windows switching and its band open (item 2). **What waits on lane bpp-win**: the Windows half of this
    ground. Counted offline against `main`'s spec today: **c1 +23, w1 +6, both +29** vendored (10,455 / 10,644,
    `spec/`); **real unmeasured**, to be measured by one `heroes measure spec/heroes-spec.md --refresh` with both
    applied, against `main`'s real 13,924.
11. **w1's condition is now measured, and it is the one the warden named as moving it to w1b**: a correct program
    (`hm`) passing 1 GiB ÷ S at S = 8 MiB on three platforms (item 4). The amendment must say w1 or w1b, or make the
    route release what a `setcontext` above the callback abandons.

### The census

12. **221p's bless is the key line alone** (1,307 files, 0 other lines), the keys are this tree's; **after the merge
    every key line moves again** (`main`'s `replace.c` moves the runtime's key: collatz `28c87b1633d2082e` →
    `1fee34941a2ff3ce`, one program run, the rest by the key's rule); the trunk's bless re-blesses them on the merged
    tree's stage 2, holds the diff to the key line, gives the ten Linux files theirs, and **must decide #2925 before
    the merge's gate**: 8 of the ten read red on this Mac at the lane as on `main` (`out/emission-*-mac.txt`), whatever
    is blessed.

### What waits on lane bpp-win, said once

The Windows band (item 2), R2 and the room's counts on Windows (item 8, `d-lane-bpp-x64-2`), R11's 64 MiB sizing there
(items 4 and 11), and the Windows half of c1's ground (item 10). Its numbers had not reached me by 15:53; when they
come, items 2, 4, 8 and 10 are read again on them and nothing else here moves.

*Added by the coordinator, 2026-11-28 at 17:20*: this reading's scratch folders `bin/`, `spec/`, `out/`, `o/` and
`ox/` are kept under `programs/critic/fourth/` beside this report, and its programs folder `p/` in
`evidence-fourth.tar.xz` (`evidence.md`'s last section says how to unpack it); a path above written under
`.claude/worktrees/263-critic4-scratch/` reads there.
