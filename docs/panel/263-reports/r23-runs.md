# Panel 263's R23 items 5, 6 and 9, run on push 3's tree (lane r23measure, 2026-11-30)

Lane r23measure, for the coordinator (brief `.claude/worktrees/rebel-scratch/coord/r23measure-brief.md`): the runs
the second amendment's draft (`docs/panel/263-reports/synthesis-amendment-2-draft.md`, R15, R19, R23) still owes, on
**push 3's tree**, branch `lane-push3` at `98566c1ff`, in the detached worktree `.claude/worktrees/lane-r23measure`.
Measurement only: nothing repaired, nothing committed by the lane. Scripts and raw outputs:
`.claude/worktrees/lane-r23measure-scratch/` (this Mac), `/c/w/lane-r23measure/` (the box). Written as the runs went;
every number below is the command's that is named beside it.

## Against R23, in short

Run first on `98566c1ff` (the brief's), then again on **`cc85d151e`**, the branch's tip from 16:30 (lane twofibres merged:
`runtime/parts/cbstack.c` +214 lines, and the decided watchdog's header repaired); the last section has the second.

- **Item 5** (`d-lane-winfibre-1` on the box, *no shallower than 2,546 at `-O2` and 692 at `-O0`*): **`-O0` met**,
  1,089 to 1,092 by median at both tips and both clangs, about 400 levels deeper than 692. **`-O2`: median 2,543.5 at
  `98566c1ff` and 2,549.5 at `cc85d151e`** (20 rounds each, clang 20.1.8), the trunk at `3dd4206de` beside it 2,547 and
  2,545.5 in the same rounds, not told apart either time (p 0.24 and 0.09): no shallower than the trunk before the three
  commits; against the bare number 2,546, under it in one session and over it in the other, inside the edge's own
  motion. `n` 2,000 and 640 right at every binary.
- **Item 6** (R19's count, the 14 `watchdog` cases): this Mac **20 of 20 for every case at every build at both tips**
  (and under Guard Malloc). Linux arm64 at `98566c1ff`: **R19's own case 18 of 20 at `--sanitize -O0`** (20,001 for
  20,000 twice, `d-lane-cposix-1`'s race, whose repair `9fc660c96` that tree lacks), every other case 20 of 20, the two
  Boost cases skipped (no `boost_context` in the image) and judged by their twins; at `cc85d151e`: **20 of 20 for every case that runs there at every build, R19's own included**; so item 6
  stands at `cc85d151e`.
- **Item 9** (R15): **Windows x86-64 on the box: met** at the four builds, `walt` one past told every run, every word
  below the stack C's own, each named (by the lane's own watchpoint debugger, the box having none that runs), both
  tips. **Native Linux x86-64: unrun** (no such machine; the CI's alone). **The alternation with `wide`'s signature: the
  thunk's frame stands below the stack at five of the eight arm64 builds** (this Mac `-O0`, `--sanitize -O2`,
  `--sanitize -O0`; Linux `-O2`, `--sanitize -O2`), both tips: **the restated item is unmet for that signature, and the
  direct path R15 names for it is owed**, unbuilt here. On Windows the same signature meets it.

## The compilers

- **This Mac** (Darwin arm64, Apple clang): `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes` (`sources
  1e1eb23a1927d35b`), then stage 2 `./heroes build selfhost/main.hero -o heroes-next`, **`sources 254fece37a6bdc50`**.
  Every Mac run below is built by that stage 2.
- **Linux arm64**, the container `r23m` of `heroes-linux-arm64:latest` (`--pull never`, the lane's scratch mounted at
  `/s`): `git archive 98566c1ff seed runtime selfhost vendor tests` into `/w`, Debian clang 22.1.8, the seed's compiler
  (`sources 1e1eb23a1927d35b`, 28 s) and stage 2 (238 s), **`sources 254fece37a6bdc50`**.
- **The box** (`ssh win`, Windows 10.0.26100, x86-64): `git archive 98566c1ff seed runtime selfhost vendor` into
  `/c/w/lane-r23measure/c`, built with **the CI's clang 20.1.8** (`/c/w/llvm-20.1.8/bin` first on `PATH`):
  `clang -I runtime seed/heroes.c runtime/runtime.c -Wl,/STACK:67108864 -o heroes-from-seed.exe` (seed/README.md's
  Windows line, 81 s), then stage 2 (797 s, beside lane winemit's run on the box), **`sources 254fece37a6bdc50`**, the
  Mac's key; `heroes-next.exe doctor` read `clang version 20.1.8`, `archiver C:\w\llvm-20.1.8\bin\llvm-ar.exe`.
  The box's own `clang` on its `PATH` is 23.1.1 (`/c/Program Files/LLVM/bin`); which one built each program is said
  where it is used (a program's build drives the `clang` first on `PATH`).

## Item 5: `d-lane-winfibre-1`'s reproducer on the box

**Run** (`.claude/worktrees/lane-r23measure-scratch/box/fibre.sh`, output `box/box-run1.txt`, 2026-11-30 15:01 to
15:02 box time): the draft's reproducer `fibre.hero` with `wfibre.h` (lane winfibre's `p/fibre`, copied unchanged: a C
library running the callback on a 256 KiB `CreateFiberEx` fibre of its own, C and the program alternating `n` deep),
built by **push 3's compiler** and, as a same-session baseline, by **the trunk at `3dd4206de`** (`/c/w/heroes/heroes-next.exe`,
the box's own checkout, run read-only, its build directory this lane's), each with **clang 20.1.8 (the CI's)** and with
**clang 23.1.1 (the box's own)**, at `-O2` and `-O0`: eight binaries, all built (exit 0). Each one's deepest `n` printing
`right: true` by lane winfibre's bisection (0 to 32,768, one run a probe), **five rounds, the eight alternated within a
round**; then each at `n` 2,000 (`-O2`) and 640 (`-O0`).

| binary | the five rounds | median | range |
|---|---|---|---|
| push 3, clang 20.1.8, `-O2` | 2,552, 2,540, 2,552, 2,543, 2,541 | **2,543** | 2,540 to 2,552 |
| `3dd4206de`, clang 20.1.8, `-O2` | 2,545, 2,543, 2,542, 2,552, 2,541 | 2,543 | 2,541 to 2,552 |
| push 3, clang 23.1.1, `-O2` | 2,543, 2,552, 2,545, 2,544, 2,544 | **2,544** | 2,543 to 2,552 |
| `3dd4206de`, clang 23.1.1, `-O2` | 2,541, 2,547, 2,551, 2,545, 2,539 | 2,545 | 2,539 to 2,551 |
| push 3, clang 20.1.8, `-O0` | 1,088, 1,089, 1,089, 1,093, 1,093 | **1,089** | 1,088 to 1,093 |
| `3dd4206de`, clang 20.1.8, `-O0` | 696, 695, 691, 696, 694 | 695 | 691 to 696 |
| push 3, clang 23.1.1, `-O0` | 1,096, 1,092, 1,090, 1,091, 1,087 | **1,091** | 1,087 to 1,096 |
| `3dd4206de`, clang 23.1.1, `-O0` | 693, 691, 695, 691, 694 | 693 | 691 to 695 |

`n` 2,000 at `-O2` and 640 at `-O0`: **exit 0 `right: true` at all eight**, where the draft read exit 127 `panic: stack
exhausted` for `798281fc8`'s.

**Against R23's letter**: at `-O0`, 1,089 (clang 20.1.8) and 1,091 (23.1.1) against **692**: met, about 400 levels
deeper. At `-O2` the medians, 2,543 and 2,544, read 2 and 3 levels under the letter's **2,546**, and 2 of 5 rounds at
clang 20.1.8 read 2,552, above it; **the trunk at `3dd4206de` beside it in the same rounds reads 2,543 and 2,545**, its
own rounds 2,539 to 2,552. So push 3 is no shallower than the trunk before the three commits, on the same box, clang and
rounds; the letter's 2,546 (lane winfibre's median of three bisections) lies inside the edge's own motion of about 13
levels a side here (lane bpp-winedge read 2,536 to 2,551 over 30 rounds for `3dd4206de`). Read as *no shallower than the
trunk's own reading*, item 5 stands at both levels; read as the number 2,546 for a median, `-O2` falls 3 short, a
difference the same session's baseline shows too.

**Fifteen more rounds at `-O2`, clang 20.1.8** (`box/fibre2.sh`, `box/box-run2.txt`, 15:04 to 15:05 box time, the two
binaries alternated, the order swapped every round), twenty rounds a side in all: **push 3 median 2,543.5** (2,539 to
2,552; 6 of 20 rounds at or above 2,546), **`3dd4206de` median 2,547** (2,539 to 2,556; 11 of 20). A rank test of the
two sets of twenty (Mann-Whitney, ties corrected, computed here by hand in Python): U 157 of 400, z -1.17, two-sided p
0.24: **not told apart**. So at `-O2` push 3 reads the trunk's edge before the three commits within the fibre's own
motion; its median sits 2.5 under the letter's 2,546 and 3.5 under the baseline's own twenty-round median, which this
many rounds cannot separate from noise. At `-O0` nothing is close: 1,089 against 692.

## Item 6 (R19's count): the watchdog cases, 20 runs a build

**Command**, twenty times one after another, `nice -n 10`, the tree's own judge (`wd-mac/loop.sh`, each run's whole
output kept, `wd-mac/r00.txt` to `r19.txt`): `./heroes-next run tests/harness/main.hero -- ./heroes-next run watchdog`.
The narrowing selects **14 cases** (every `tests/golden/run/*watchdog*.hero` of push 3's tree), and the run form builds
and runs each at `-O0`, `-O2`, `--sanitize` and `--sanitize -O0`, and on Darwin the `-O0` binary again under Guard
Malloc; a case passes a run only where every one of its builds does, and a failure, a skip or a floor would print its
own `FAIL`, `SKIP` or `FLOOR` line naming the case and the build.

**This Mac** (Darwin arm64, push 3's stage 2, 14:43 to 15:31): **20 runs of 20 read `14 passed, 0 failed`**, and no
`FAIL`, `SKIP` or `FLOOR` line in any of the twenty outputs (`grep`, counted). So **each of the 14 cases, 20 of 20 at
each of the four builds (and 20 of 20 under Guard Malloc)**:

1. `a-watchdog-jumping-out-of-the-allocator-is-stopped-at-the-jump`
2. `fixedbugs-2873-a-watchdog-jumping-out-of-the-allocator-is-stopped-in-words-naming-the-jump`
3. `fixedbugs-2919-a-watchdog-jumping-back-into-the-threads-own-loop-beside-boost-runs`
4. `fixedbugs-2919-a-watchdog-jumping-back-into-the-threads-own-loop-beside-transcribed-boost-runs`
5. `fixedbugs-2919-a-watchdog-on-the-alternate-stack-jumping-back-into-the-loop-that-saved-its-point-runs`
6. `fixedbugs-2919-a-watchdog-on-the-alternate-stack-jumping-back-into-the-threads-own-loop-beside-boost-runs`
7. `fixedbugs-2919-a-watchdog-on-the-alternate-stack-jumping-back-into-the-threads-own-loop-beside-transcribed-boost-runs`
8. `fixedbugs-425-a-program-ended-by-its-watchdog-ends-the-one-it-runs`
9. `fixedbugs-a-handler-returning-inside-a-watchdogs-jump-off-the-alternate-stack-resumes-the-jump-whole`
10. `fixedbugs-a-raw-installed-watchdog-jumping-out-of-callbacks-that-call-c-runs-on-either-stack`
11. `fixedbugs-a-watchdog-jumping-off-a-callbacks-stack-lands-where-the-sanitizer-was-told`
12. **`fixedbugs-a-watchdog-jumping-out-of-callbacks-as-they-are-decided`** (R19's own; the case whose header's race,
    `d-lane-cposix-1`, printed 20,001 once in lane cposix's gate: not seen in these 20 runs a build)
13. `fixedbugs-a-watchdog-on-each-of-four-threads-jumps-back-into-its-own-loop`
14. `fixedbugs-a-watchdog-on-main-beside-two-threads-holding-its-alarm-takes-every-alarm-itself`

**Linux arm64** (container `r23m`, push 3's stage 2 built there, `bin/lx-wd.sh`, `wd-lx/r00.txt` to `r19.txt`, 15:39
to 16:30, the lane's one heavy run on this Mac then): **18 runs of 20 read `12 passed, 0 failed`, and r11 and r15 read `11 passed, 1
failed`**, both times **`FAIL run/fixedbugs-a-watchdog-jumping-out-of-callbacks-as-they-are-decided at --sanitize -O0`**:
*"a watchdog jumped out of callbacks 20001 times"* where the expectation says 20000, exit 0, stderr empty. The narrowing
selects 12 cases there, not 14: the two `fixedbugs-2919-...-beside-boost-runs` are told `SKIP` every run (40 lines),
`boost_context` not in the image, judged by their twins over the program's own header (cases 4 and 7 above), which ran
and passed. No `FLOOR` line. So, per case at `-O0` / `-O2` / `--sanitize` / `--sanitize -O0`:

- **R19's own case, `fixedbugs-a-watchdog-jumping-out-of-callbacks-as-they-are-decided`: 20 / 20 / 20 / 18 of 20.**
- The other 11 cases that run there: 20 of 20 at each of the four builds.
- The two Boost cases: skipped, 0 runs; their twins 20 of 20.

**The two reds are `d-lane-cposix-1`'s shape** (the header's own race: an alarm landing after the count passed `want`
and before the timer is stopped), **repaired after this lane started**: `9fc660c96` (lane twofibres, step 251b, the
case's header holding its alarm from each landing to the next call back) is no ancestor of `98566c1ff` and reached
`lane-push3` with the merge `12b67262f` (read with `git merge-base --is-ancestor` and `git log`; the branch's tip was
`cc85d151e` at 16:30). So at `98566c1ff` item 6 is **not met in Linux arm64 at `--sanitize -O0` for R19's own case (18
of 20)**, by a race the newer tip repairs; **the count on `cc85d151e` follows below**, since that tip also moves
`runtime/parts/cbstack.c` (+214 lines, step 251a) under every case here.

## Item 9 (R15): the alternation with `wide`'s signature, one past its deepest

**The program** (new, the shape R15 names and nobody had run): `altw.hero` with `cow.h` and `cowrec.h`
(`.claude/worktrees/lane-r23measure-scratch/p/altw/`), the critic's `alt.hero` and its counting `co.h` (fourth reading)
with the callback C calls given `wide`'s signature (ten integers, two doubles, the 24-byte record `W24` each way): level
`k` hands the callback `k .. k + 9`, `0.5`, `0.25` and `{k, 2k, 3k}`; `step` calls C's `cw_again(n)`, a `noinline` C
function with 64 bytes of locals, which calls the callback one level shallower through `cw_level`; C checks every
field each level gives back (`wrong:`). On a 256 KiB `malloc`'d coroutine stack (kind 4), the 256 KiB below it 0xA5 and
counted when the coroutine returns and at the runtime's stop (`raise`, `abort`), by a count compiled with no sanitizer
(`no_sanitize("address")`: the first `--sanitize -O0` run read a `stack-buffer-underflow` from the count itself, the
redzones of frames that ran below the stack poisoned in the block), and `CO_WORDS` lists every word below the stack by
`K`. Two headers, since push 3's compiler refused one (`ffi_defined_twice`: a record's header is compiled into the
`library` unit too, and `raise` and `abort` would be defined twice). **Its callback keeps the thunk**: the emitted C
hands C `HERO_CB_HANDED(hero_cbt_h_0cb_altw_step, h_0cb_altw_step, ...)`, and `HERO_CB_DIRECT` is 0 on AArch64 for a
parameter of record class (`runtime/heroes_runtime.h`, `HERO_CB_KIND`'s `1 << 40`).

**Scripts** (`.claude/worktrees/lane-r23measure-scratch/bin/`): `build4.sh` (the critic's `b4.sh`), `band.sh` (the
deepest `n` printing exactly `depth reached: n, wrong: 0` with 0 bytes below at the return, by bisection between 1 and
20,000; then `n` deepest + 1, + 51, 10,000 and 100,000), `watch.sh` (the critic's `lx-49.sh` and `lx-w5.sh`: one lldb
session a word, a break at `co_entry`, a write watchpoint at `co_block + 262144 - K`, the first two hits' frames) and
`wsum.py`, `wsum2.py`, `wsum3.py` (one line a word from those sessions; the second and third below).

### This Mac, push 3's stage 2 (`sources 254fece37a6bdc50`), Apple clang 21.0.0

Outputs `ox/altw/band-mac.txt`, `words-mac.txt`, `watch-mac-*.txt` and `.sum`.

| build | deepest right, 0 below | one past (`n` +1, +51, 10,000, 100,000): every run | bytes below at the stop (the lowest) | each word's first writer |
|---|---|---|---|---|
| `-O2` | 1,022 | exit 134, *"C called back altw.step with 0 bytes left of the stack C was running on ..., less than the 16 this runtime keeps there for the call"* | **0** (0) | none written |
| `-O0` | 527 | exit 134, *"C called back altw.step below the lowest byte of the stack C was running on ...: C's own frames had already run past it"* | 136 (144) | **K 8 to 112 and 128 to 144 the thunk `h_0cb_altw_step`** (its parameters spilled, then its call's arguments: the words read `2` to `9`, `0.5`, `0.25`, the record's `0, 0, 0`, and `9`, `8` at K 136 and 144), its caller `cw_level`; K 120 unchanged |
| `--sanitize -O2` | 480 | exit 134, the same words as `-O0` | 88 (112) | K 16 to 32 C's `cw_level` (its outgoing `9`, `8` and the record's address); **K 40 and 48 the thunk's prologue, K 64 to 112 the thunk's call** (lldb: `altw.c` lines 343 and 344 of the unit); K 8, 56, 88 and 120 unchanged |
| `--sanitize -O0` | 226 | exit 134, the same words | 248 (496) | K 176 to 192 `_platform_memmove` under `__asan_memcpy` under `cw_level` (C copying the record), K 272 to 288 `cw_level`, K 296 to 368 `__asan_memcpy` (C's); **K 376 to 496 the thunk `h_0cb_altw_step`**; K 200 to 264, 472 and 504 unchanged |

Told every run at the four builds (16 runs, each of the four `n` once a build). **The thunk's frame stands below the
stack at three of the four builds** (`-O0`, `--sanitize -O2`, `--sanitize -O0`), the lowest word each time the
thunk's; at `-O2` nothing is written below. **So R15's restated item is unmet for this signature on this Mac, and the
direct path R15 names for it (the stub reading the arguments at C's stack pointer on AArch64) is owed**; not built here
(measurement only).

### Linux arm64, container `r23m` (`heroes-linux-arm64:latest`, `--pull never`), Debian clang 22.1.8

Push 3's tree by `git archive 98566c1ff seed runtime selfhost vendor tests` into `/w`: the seed's compiler (28 s), stage
2 (238 s), **`sources 254fece37a6bdc50`**, the Mac's key. The same programs and scripts (`bin/lx-altw.sh`); outputs
`ox/altw/band-lx.txt`, `words-lx.txt`, `watch-lx-*.txt`, `sO0-259.txt`, `sO0-10000.txt`. **lldb on Linux arm64 reports
some hardware watchpoint hits as a `trace` stop with no value lines** (read in these sessions: K 8 at `-O2` stops,
*"stop reason = trace"*, at `cw_again_`'s first line), so the summaries read a `trace` stop as a hit (`bin/wsum2.py`,
`wsum3.py`; the Mac's three summaries read the same through either), and each session's second hit is read too.

| build | deepest | one past (`n` +1, +51, 10,000, 100,000): every run | below (the lowest) | the writers |
|---|---|---|---|---|
| `-O2` | 1,023 | exit 134, *"C called back altw.step below the lowest byte ...: C's own frames had already run past it"* | 169 (240) | K 8 to 24 `cw_again_`; K 40 to 160 `cw_level`; **K 168 to 240 the thunk `h_0cb_altw_step`** (its prologue at `altw.c:343`, its call at `:344`, the words `9`, `8` at K 232 and 240); K 32, 56, 88 to 104, 136, 184, 216, 248 unchanged |
| `-O0` | 542 | exit 134, **`panic: stack exhausted in altw.step`** (the runtime's stack guard, counted *"at the abort"*) | 0 (0) | none |
| `--sanitize -O2` | 743 | exit 134, the `-O2` words | 112 (112) | K 8 to 112 first by the sanitizer's fake stack for C's `cw_level` (`__asan_stack_malloc_2`, `GetFakeStack`, `PoisonShadow`, under `cw_level`); **then K 96 and 104 by the thunk `h_0cb_altw_step`** (`altw.c:344`, the word `9` at K 104); K 120 unchanged |
| `--sanitize -O0` | 258 | **exit 1, ASan's `stack-overflow` in `hero_fiber_finish`** (`runtime/parts/sigfiber.c:479`), under `__wrap___sanitizer_finish_switch_fiber`, `hero_cb_asan_to`, `hero_cb_door_open`, the door's C side, `h_altw_step`, the runner, `hero_cb_enter_s`, the thunk, `cw_level`; on a stack that is not C's (`0xfbff66461f20` against the coroutine's `[0xffff8b75f800, 0xffff8b79f800)`) | 0 (0), counted with `ASAN_OPTIONS=abort_on_error=1`, which sends the report's end through the header's `abort` (without it the count is not printed) | none |

**The thunk's frame stands below the stack at two of the four Linux builds** (`-O2`, `--sanitize -O2`), and at three of
this Mac's: **five of the eight arm64 builds** for this signature; the lowest word is the thunk's at four of those five,
and at Linux `--sanitize -O2` the lowest word's two writes caught are the sanitizer's for C, its value at the stop `8`,
what C hands the thunk as its ninth argument and the thunk hands on, its last writer not caught. Where nothing is below (Mac `-O2`, Linux `-O0`, Linux `--sanitize -O0`) the end is
told: in the runtime's words at the first two, by the sanitizer's report of a stack overflow on a stack of the
runtime's at the third. **R15's restated item: unmet for `wide`'s signature at the eight arm64 builds; the direct path
for it is owed** (the stub reading the arguments at C's stack pointer, R15 and the fifth reading's § 4 item 2), unbuilt
here.

### A control not asked: the critic's own `alt`, this Mac and Linux arm64

The fourth reading's `p/alt/alt.hero` and `co.h`, unchanged: a callback whose every argument travels in a register, so
C is handed the trampoline; built by push 3's stage 2 on this Mac (`ox/alt/band-mac.txt`, `watch-mac-O2.txt`, `sO0-1077.txt`):

| build | deepest | one past (`n` +1, +51, 10,000, 100,000) | bytes below (the lowest) | writers |
|---|---|---|---|---|
| `-O2` | 5,460 | exit 134, *"C called back alt.step below the lowest byte ...: C's own frames had already run past it"* | 17 (17) | K 8, 16, 24 `c_again_` (`co.h:82`, C's own); K 32 unchanged |
| `-O0` | 1,488 | exit 134, *"... with 0 bytes left ..., less than the 16 this runtime keeps there for the call"* | 0 (0) | none |
| `--sanitize -O2` | 4,094 | exit 134, *"alt.step called C with 32 bytes left ..., less than the 64 this runtime's frame for that call takes there"* | 0 (0) | none |
| `--sanitize -O0` | 1,076 | exit 134, **ASan's `stack-overflow` in `hero_cb_held_open` (`cbstack.c:281`)**, under `hero_cb_hold_slot`, `hero_cb_door_open`, the door's C side, `h_alt_step`, the runner and `hero_cb_enter_s` called by `c_again_`; the faulting address `0x00011c33ffc0` outside the coroutine's stack `[0x104ab0800, 0x104af0800)` (`CO_SAY`) | 0 (0) | none |

**And in Linux arm64** (`ox/alt/band-lx.txt`): deepest 5,460 / 1,637 / 4,094 / 1,169 at `-O2` / `-O0` /
`--sanitize -O2` / `--sanitize -O0`; one past told in the runtime's words at all four, every `n`, with 1 (4), 1 (8),
0 (0) and 33 (96) bytes below: lane cposix's Linux readings after (1 at K 8, 1, 0, 33 at K 8 and 72 to 96), the words
not named again here.

On this Mac lane cposix's readings at its tree are met again on push 3 at `-O2`, `-O0` and `--sanitize -O2` (17 at K 8 to 24 by
`c_again_`, 0, 0). **At `--sanitize -O0` the end moved**: lane cposix read 57 bytes (120) told in the runtime's words;
push 3 stops one past with **nothing below C's stack**, told by the sanitizer's own report of a stack overflow on a stack
that is not C's (by its address, a runtime stack; which one, unread), the runtime's words not said. Under `--sanitize`
the runtime installs no fault handler of its own and the sanitizer's report is the designed end (`runtime/parts/stack.c`,
its head, *"NOTHING UNDER THE SANITIZER"*), so this reads as told; whether R15's *"told every run"* admits the
sanitizer's words for the runtime's is the synthesis's question, not settled here.

### Windows x86-64, the box: one past the deepest, each word named (R15's *"Windows' named on the box"*)

**No debugger runs on the box** (read 2026-11-30: `/c/w/llvm-20.1.8/bin/lldb.exe --version` exits 127, no
`python3.dll`; `/c/Program Files/LLVM/bin/lldb.exe` 23.1.1 dies with exception `0xC06D007E`; no `gdb`), so the
watchpoints are the lane's own **`wwatch.c`** (`.claude/worktrees/lane-r23measure-scratch/box/wwatch.c`, built on the
box with clang 20.1.8 `-O1 -g -ldbghelp`): the Win32 debugging interface runs the program; at its first `int3` (lane
bpp-winedge's marked model `waltm`, `WC_MARK=1`, the stack's lowest byte handed in `rax`) it sets the debug registers
DR0 to DR3, write-only, eight bytes, on four words at `lo - K`, and prints each one's first hit: the instruction after
the write, its function by dbghelp over the program's PDB, and the word's new value, named where it is code (a `call`
that pushed the word stops at its target's first byte). It also counts the canary itself, the 256 KiB below `lo` read
whole at the process's entry into `ntdll!NtTerminateProcess` (a breakpoint planted at the loader's), so the count does
not depend on the program surviving its stop: walt's own count runs only where the run returns or faults, and a told
stop ends through the C library's `abort` (exit 3 here). Every other exception goes to the program's handlers.
`_NO_DEBUG_HEAP=1` keeps the heap the program has without a debugger.

**Program**: `waltm` (lane bpp-winedge's `p/waltm`, copied unchanged), kind 4: the model's own switch onto a 256 KiB
`malloc`'d stack, 0xA5 below it; built by push 3's compiler with clang 20.1.8 from the folder above the program's
(d-lane-bpp-win-1), at the four builds. **Scripts** `box/onepast.sh` (deepest by lane bpp-win's bisection, then each `n`
alone and under `wwatch` counting) and `box/words.sh` (four words a session); outputs `box/box-run1.txt`,
`box/box-run2.txt`.

| build | deepest right, 0 below | one past (`n` +1, +51, 10,000, 100,000), each run alone and under `wwatch` | bytes below at the end (the lowest) | each word's first writer (at `n` +1 and 10,000, the same) |
|---|---|---|---|---|
| `-O2` | 2,729 | exit 3, *"walt.step called C with 16 bytes left of the stack C called it back on ..., less than the 56 this runtime's frame for that call takes there"* | 0 (0) | K 8 to 32 unchanged |
| `-O0` | 1,169 | exit 3, *"C called back walt.step below the lowest byte of the stack C was running on ...: C's own frames had already run past it"* | 25 (120) | K 8 `wc_again`'s `call wc_again_` (its return address); K 16 `wc_again_+0x9` (`n - 1`, its argument stored); K 80 `wc_again_+0xe` (`pad[0] = 1`, one byte); **K 120 `wc_again_`'s call into what C was handed, `hero_cbt_h_0cb_walt_step`, its return address**; K 24, 72, 88, 128 unchanged |
| `--sanitize -O2` | 2,338 | exit 3, the `-O0` words | 17 (56) | K 8 `wc_again_+0x2` (its prologue's push, 0); K 16 `wc_again_+0xe` (`pad[0]`); **K 56 `wc_again_`'s call into `hero_cbt_h_0cb_walt_step`**; K 24, 48, 64 unchanged |
| `--sanitize -O0` | 909 | exit 3, *"walt.step called C with 64 bytes left ..., less than the 136 this runtime's frame for that call takes there"* | 0 (0) | K 8 to 32 unchanged |

**Told every run** (32 runs: four `n` at four builds, alone and under the debugger; the same words alone, the same exit
3 under it). **Every word below the stack is C's own**: `wc_again` and `wc_again_`'s frames and the return address of
C's own call into the trampoline it was handed, written by C's `call` before any instruction of the runtime's ran (the
hit stops at the trampoline's first byte); nothing of the runtime's, and no thunk (on Windows C is handed the trampoline
for every signature, `HERO_CB_DIRECT` 1 under `_WIN32`). The 17 at `--sanitize -O2` are lane bpp-win's 17, now named.
**So R15's restated item is met on Windows x86-64 at the four builds**, on the box, native.

**Beside it on the box, a shape not asked: the wide alternation on Windows** (`waltw`, this lane's: `waltm` with
`wide`'s signature on the callback, `wrec.h` the record alone, `wc_level` C's `noinline` function handing the thirteen
arguments, C checking every field; `box/p/waltw/`, `box/onepastw.sh`, `box/wordsw.sh`; outputs `box/box-run3.txt` to
`box-run5.txt`). On Windows C is handed the trampoline for this signature too (the stub copies the arguments past the
fourth; the hit at K 376 below stops at `hero_cbt_h_0cb_waltw_step`'s first byte, the trampoline).

**A finding of the model's, first**: with walt's block from `malloc` (its lowest byte at `...1800`, not a page
boundary, and the model's switch writes it into the thread block's StackLimit), the first run at `--sanitize -O2` one
past its deepest (408) **ended exit 1 with nothing but ASan's warning that it ignores a requested `__asan_handle_no_return` (*"stack type:
default top: 0x0099e1200000; bottom 0x0260812bf000; size: 0xfffffe395ff41000"*) and *"False positive error reports may
follow"*, every `n`**,
and under the debugger a second-chance guard-page fault in `__chkstk` with **a zero byte written every 4 KiB from the
stack's lowest byte down 401,408 bytes** (`box/s2-409-x-unaligned.txt`). The walk at the fault: `__chkstk` under
`wc_level+0x61`, under `wc_again_`, the door's C side `hero_ccr_h_waltw_wc_again`, `hero_cb_door_back`, and the
alternation's levels above. Disassembled on the box (`llvm-objdump` at the PDB's addresses): `wc_level` under ASan takes
its frame by `mov $0xa0, %eax; call __chkstk; sub %rax, %rsp`, and MSVC's `__chkstk` steps down from StackLimit a page at
a time (`lea -0x1000(%r11), %r11; movb $0, (%r11); cmp %r11, %r10; jne`) until it meets the new stack pointer rounded
to a page (`and $0xf000, %r10w`), which from an unaligned StackLimit it never meets. **C's own frame and C's own
`__chkstk`, on bounds the model's C wrote, before any instruction of the runtime's ran**: the model's defect, not the
runtime's, and nothing the runtime is entered to tell. The model was rerun with the block from `_aligned_malloc(...,
4096)` (its header says why), and these are the readings:

| build | deepest | one past (`n` +1, +51, 10,000, 100,000) | below (the lowest) | each word's first writer |
|---|---|---|---|---|
| `-O2` | 818 | exit 3, *"waltw.step called C with 16 bytes left ..., less than the 56 ..."* | 0 (0) | none |
| `-O0` | 545 | exit 3, *"C called back waltw.step below the lowest byte ...: C's own frames had already run past it"* | 215 (376) | K 8 `wc_again`'s call; K 16, 80 `wc_again_`; K 120 `wc_again_`'s call into `wc_level`; K 128 to 168 `wc_level`'s pushes; K 176 to 248 and 264 to 336 `wc_level` (its locals and the arguments it hands, the words reading `3` to `9`, `0.5`, `0.25`, an address and zeros); **K 376 `wc_level`'s call into the trampoline**: C's, every word |
| `--sanitize -O2` | 408 | exit 3, the `-O0` words | 194 (4,096) | the written words among K 8 to 72 and 144 to 336 `wc_level`; K 104 to 120 `wc_level`'s call into `__chkstk` and `__chkstk`'s saves; K 4,096 `__chkstk`'s probe (`movb $0`); **K 376 `wc_level`'s call into the trampoline**: C's, every word |
| `--sanitize -O0` | 231 (`n` 232 runs right, exit 0, with 8 bytes below at K 952) | exit 3, *"waltw.step called C with 48 bytes left ..., less than the 136 ..."* | 16 (2,072) | K 952 and 2,072 the call `__asan_memcpy` makes (its return address, the instruction after the write in a module dbghelp did not name): the sanitizer's copy for C's `wc_level`, C's |

So on Windows the wide signature meets the restated item at the four builds: told every run in the runtime's words, and
below the stack only C's own frames, the last word C's own call into the trampoline; no thunk.

**Native Linux x86-64**: no such machine here; the CI's Linux x86-64 leg is the only native one. **Unrun here**: the
words one past on System V are not named by this lane (lane cposix's Rosetta reading stands as it was, unnamed).

## The runs again on push 3's newer tip, `cc85d151e`

`lane-push3` moved while the lane ran: at 16:30 its tip was **`cc85d151e`**, seven commits past `98566c1ff`, among them
lane twofibres (`c8c13f25b`, step 251a, `runtime/parts/cbstack.c` +214 lines; `9fc660c96`, step 251b, the decided
watchdog's header) and a merge of `origin/main`; `seed/`, `selfhost/` and `vendor/` unmoved (`git diff --stat`). So the
three items were run again there: the worktree moved to it (`git checkout --detach cc85d151e`, the report the only
untracked file), the Mac's compiler rebuilt (the seed's `sources 1e1eb23a1927d35b` again, **stage 2 `sources
334e48752a61a4ed`**), the box's and the container's likewise.

**Item 9 on this Mac at `cc85d151e`** (`oxb/altw/band-mac.txt`, `oxb/alt/band-mac.txt`): `altw` reads what it read at
`98566c1ff` at the four builds, the same deepest (1,022, 527, 480, 226), the same words, the same bytes below (0; 136, the
lowest 144; 88, the lowest 112; 248, the lowest 496): the thunk's frame below at the same three builds; `CO_WORDS` one past lists the same words K by K at the four builds, their
values the same but for two stack addresses (`oxb/altw/words-mac.txt` against `ox/altw/words-mac.txt`, `diff`), and the
sessions naming them were not run again: the thunk and C's frames are the compiler's emission and the header's, and
neither `selfhost/` nor `runtime/heroes_runtime.h` moved (`runtime/parts/cbstack.c` alone did). `alt` the same at `-O2`, `-O0` and `--sanitize
-O2` (17 at the stop, 0, 0); at `--sanitize -O0` deepest 1,075 (1,076 before) and one past **ASan's `stack-overflow` now in
`hero_fiber_finish`** (`sigfiber.c:479`, under `hero_cb_asan_to`, `hero_cb_door_open`, the door's C side, `h_alt_step`,
the runner, `hero_cb_enter_s`, `c_again_`), the shape Linux's `altw` showed; the program's own count is no longer
printed there, so the canary was read by lldb at the fault (`-k` commands, `memory read --binary` of the 256 KiB below
the stack): **0 bytes written** at `n` 1,076 and 10,000 (and 0 at `98566c1ff`'s 1,077, read the same way). At the fault (`n` 1,076,
lldb `memory region $sp`) the stack pointer stands just under a writable mapping `[0x11c2b4000, 0x11c2c8000)` with
64 KiB inaccessible below it, and the frames above it are the deepest levels' `h_alt_step`, the runner and the doors;
C's stack that run was `[0x1051c0800, 0x105200800)`. Which of the runtime's stacks that mapping is, unread.

**Item 9 in Linux arm64 at `cc85d151e`** (`/w2` in the container, the seed's compiler 16 s and stage 2 145 s, **`sources
334e48752a61a4ed`**; `bin/lx-altw2.sh`, `oxb/altw/band-lx.txt`, `words-lx.txt`, `oxb/alt/band-lx.txt`): `altw` the
same deepest at the four builds (1,023, 542, 743, 258), the same ends and the same words below K by K (`diff`, the
values aside); at `--sanitize -O0` the sanitizer's `stack-overflow` is now reported in `hero_cb_door_open`
(`cbstack.c:3276`) where it was `hero_fiber_finish`, 0 bytes below C's stack (`ASAN_OPTIONS=abort_on_error=1`, `n`
259). `alt`'s band the same as at `98566c1ff`, line for line (`diff`, addresses and process numbers aside). So **the
thunk's frame stands below at the same five of the eight arm64 builds at `cc85d151e`**.

**Item 5 on the box at `cc85d151e`** (`box/build2.sh`, then `fibre.sh` and `fibre2.sh` unchanged, `box/box-run6.txt`,
16:34 to 16:48 box time; stage 2 469 s, **`sources 334e48752a61a4ed`**, the Mac's key; `3dd4206de` beside it again):

| binary | rounds | median | range | at or above 2,546 |
|---|---|---|---|---|
| `cc85d151e`, clang 20.1.8, `-O2` | 20 | **2,549.5** | 2,539 to 2,553 | 15 of 20 |
| `3dd4206de`, clang 20.1.8, `-O2` | 20 | 2,545.5 | 2,539 to 2,553 | 10 of 20 |
| `cc85d151e`, clang 23.1.1, `-O2` | 5 | 2,542 | 2,542 to 2,549 | 2 of 5 |
| `3dd4206de`, clang 23.1.1, `-O2` | 5 | 2,543 | 2,540 to 2,556 | 2 of 5 |
| `cc85d151e`, clang 20.1.8, `-O0` | 5 | **1,092** | 1,089 to 1,096 | |
| `3dd4206de`, clang 20.1.8, `-O0` | 5 | 695 | 691 to 696 | |
| `cc85d151e`, clang 23.1.1, `-O0` | 5 | 1,091 | 1,087 to 1,095 | |
| `3dd4206de`, clang 23.1.1, `-O0` | 5 | 694 | 693 to 695 | |

The rank test at `-O2`, clang 20.1.8, twenty a side: U 262 of 400, z 1.69, p 0.09, not told apart (the newer tip the
deeper of the two this time). `n` 2,000 and 640 right at all eight. With the first session's: **at `-O2` push 3 reads
the trunk's edge before the three commits in both sessions, its median 2,543.5 in one and 2,549.5 in the other while
the baseline's moved from 2,547 to 2,545.5**: neither session tells push 3 from the trunk before the three commits,
and which session's median is push 3's is not settled by forty rounds; at `-O0` about 400 levels deeper than 692.

**Item 9 on the box at `cc85d151e`** (`onepast.sh`, `onepastw.sh`, the same file): `walt` and the aligned `waltw` read
what they read at `98566c1ff`, the same deepest at the four builds (2,729, 1,169, 2,338, 909; 818, 545, 408, 231), every
one past told in the same words at exit 3, and the same words below, K by K (the values the same but for the image's
base, whose low sixteen bits agree); `waltw`'s `-O0` count reads 217 where it read 215: in `box-run4.txt` the return addresses at K 120 and 376
(`...8ea510fb`, `...8ea51067`) each hold a byte `0xA5`, which the count, of bytes not `0xA5`, does not see (the image's
base moves run to run). The sessions naming them were not run again, the code below unchanged as
on the Mac.

**Item 6 on this Mac at `cc85d151e`** (`wd-mac-b/loop.sh`, `wd-mac-b/r00.txt` to `r19.txt`, 16:37 to 18:46, stage 2
`sources 334e48752a61a4ed`): **20 runs of 20 read `14 passed, 0 failed`**, no `FAIL`, `SKIP` or `FLOOR` line in any
(`grep`, counted): **each of the 14 cases 20 of 20 at each of the four builds and under Guard Malloc**, R19's own case
among them. One run, r15, straddled the Mac's sleep (`pmset -g log`: from 17:16:43, the display's assertion released,
to the lid's opening at 18:36:54, maintenance dark wakes between), 4,911 s of wall against 128 to 209 for the others;
it passed, and it is counted as it ran.

**Item 6 in Linux arm64 at `cc85d151e`** (`bin/lx-wd2.sh`, `wd-lx-b/r00.txt` to `r19.txt`, 18:50 to 19:45, stage 2
`sources 334e48752a61a4ed`): **20 runs of 20 read `12 passed, 0 failed`**, no `FAIL` or `FLOOR` line; the two
`fixedbugs-2919-...-beside-boost-runs` told `SKIP` every run as before (`boost_context` not in the image), each judged by
its twin over the program's own header, which ran and passed every run. So **at `cc85d151e` every case that runs in
Linux arm64 is right 20 of 20 at each of the four builds, R19's own case at `--sanitize -O0` included** (18 of 20 at
`98566c1ff`, the race `9fc660c96` repairs), and on this Mac every one of the 14, 20 of 20 at the four builds and under
Guard Malloc. **Item 6 stands at `cc85d151e`**, the two Boost cases judged in Linux by their twins alone.

## What stayed unrun, and why

- **Native Linux x86-64** (R15's *"x86-64's words one past named on a native machine"* for System V): no such machine
  here; the CI's Linux x86-64 leg is the only native one, and it names no word. Windows x86-64 is named above, native,
  on the box.
- **The direct path for `wide`'s signature** (R15): owed by the readings above, not built (this lane measures).
- **`wide`'s alternation on Windows at `--sanitize -O2` with the model's own unaligned block**: read once and explained
  by the disassembly (C's `__chkstk` on the model's bounds); not run further, the aligned model being the reading.
- **Which runtime stack overflows** at Mac `alt` and Linux `altw` `--sanitize -O0` one past: by address not C's; which
  of the runtime's (the door's decision stack, the callback's) unread.
- **The watchpoint sessions at `cc85d151e`**: not run again on any platform, the words below matching `98566c1ff`'s K
  by K and the code that writes them (the emission, the headers, `heroes_runtime.h`) unmoved.
- **Whether R15's *"told every run"* admits the sanitizer's own stack-overflow report** where the runtime's words are
  not said (Mac `alt` and Linux `altw` at `--sanitize -O0`): a question for the synthesis, recorded, not settled.
- No paid run, no push, no GitHub write; nothing committed by the lane; no defect drafted (the thunk below the stack is
  R15's own condition, already R23 item 9's; the Windows `__chkstk` run is the model's).

## Left behind

- The worktree `.claude/worktrees/lane-r23measure`, detached at `cc85d151e`, this report its one untracked file, its
  `build/` removed (710 MB); the compilers `heroes` and `heroes-next` (ignored) are `cc85d151e`'s.
- `.claude/worktrees/lane-r23measure-scratch/` (72 MB): the programs, scripts, binaries and every run's output named
  above; `p/*/build` removed.
- The box's `/c/w/lane-r23measure` (309 MB, its `build/` folders removed): `cc85d151e`'s compiler in `c/`, the programs,
  `wwatch.c` and its `.exe`, the binaries of the last runs, for a re-run. The box read 7 h 29 min to its auto shutdown
  at 15:06 (`power-on.py --dry-run`), not lengthened.
- The container `r23m` removed; `docker system df` after: images 21.01 GB and build cache 6.567 GB as before, one
  container (another lane's) as before.

