# Lane bpp-win's report (steps 221q to 221v), as its final message gave it

Written down by the coordinator on 2026-11-28 at 19:22, word for word in substance from lane bpp-win's final message
(agent of `coord/bpp-win-brief.md`), since the lane said the harness refused report files from it. Its run files are
`lane-bpp-land-scratch/win/out/` (the box) and `lane-bpp-land-scratch/win/mac/` (the gate). Branch `lane-bpp-land`, tip
`aa97c6b3b`, tree clean.

## d-lane-bpp-x64-1 (the band on Windows), repaired at 221q and 221u

- **Cause, by frame (box, `-O2`)**: the base spends 96 bytes of C's stack per level, C's `wc_again_` (48) plus the thunk
  (48); the route spent 288: `wc_again_` (48), the thunk calling the trampoline (48), the door's frame on C's stack (144)
  and the door's C side (48). At `--sanitize -O2`, UBSan's checks on the door's record pushed two more registers, the
  door's C side taking 64 where the base's thunk took 48.
- **Repair**: C is handed the trampoline itself (`HERO_CB_HANDED`), so a callback leaves only C's return address on C's
  stack (a thunk that jumps cannot be written safely for every signature: `musttail` passed the address of a copy in a dead
  frame, and a `naked` thunk crashed Apple clang 21 at `-O0`); the door's C side runs where that return address stands, its
  frame the one C's own call would have made, with every register C keeps loaded as C held them (the stub saves xmm6 to
  xmm15 too); a machine frame in the callback's home space describes the door's return, so `RtlUnwindEx` finds it on C's
  stack (a first version naming the runtime stack made every C `longjmp` over a callback die with STATUS_BAD_STACK); the
  stub names the decision stack in the thread block before its first call there (before it, `__chkstk` probed against C's
  stack and every coroutine callback faulted under `--sanitize`); the door's C side takes no UBSan check of its own
  record; the runtime's own registers are kept in the door's record rather than below the door's call (221u).

**The band on the box, route / base** (smallest room: the least stack left at which a callback still runs right, with no C
call, n0, and with one, n1; lower is better):

| | depth, 256 KiB `malloc`'d stack | depth, fibre | smallest room n0 | smallest room n1 |
|---|---|---|---|---|
| `-O2` | 2,729 / 2,728 | 2,552 / 2,554 | 17 / 32 | 80 / 128 |
| `-O0` | 1,169 / 743 | 1,088 / 692 | 17 / 176 | 208 / 528 |
| `--sanitize -O2` | 2,338 / 2,333 | 2,182 / 2,182 | 288 / 576 | 288 / 672 |
| `--sanitize -O0` | 909 / 627 | 851 / 588 | 288 / 736 | 352 / 1,152 |

The fibre's limit varies from run to run on both sides (right 10 of 10 at 2,530, partly up to 2,556 for each). Before
(221p): 909 and 629 deep, n1 room 320, and every coroutine callback faulted at both sanitised builds. One past the deepest
is told every time, with only C's own bytes below and nothing of the thunk's (the critic's item C, on Windows). The
sanitised band needed the test model's exception handler kept out of ASan; instrumented, it recursed on ASan's own shadow
faults.

## d-lane-bpp-x64-2 (five cases pinned to POSIX's numbers), repaired at 221r

The four counts are each platform's truth: R11 counts a stack at its usable size, and a Windows thread's own stack is
64 MiB; counting only what Windows has committed would move as the stack grows and bound nothing, so that option was
refused. Four `-on-windows` twins pin 1919, 903, 1791 and 1919, judged on Windows alone, the POSIX originals skipped there
with their reason. The `uwx` case is skipped on Windows: panel 258's sitting left R2's Windows arm (a `__try/__finally`)
open and unrun; its 1,000 jumps still cross the doors at exit 0. On the box, the committed tree: the twins read their pins
at `-O0` and `-O2`; the run form, 72 cases pass, the 12 that fail all skipped on Windows, the 38 build refusals (19 cases)
all on the unbuildable list, the set lane bpp-x64 saw.

## The completeness critic's items A to E (its fourth reading, `docs/panel/263-reports/critic-land.md`)

- **A (221s)**: the door's C side holds an empty `__asm__`, which keeps ASan from giving its frame a fake-stack slot. `csh`
  and `cshv` right 3 of 3 at `-O0`, `-O2` and `--sanitize -O2` in Linux arm64; at `--sanitize -O0` they stop with `task
  stack overflow`, as `main` does there.
- **B (221t)**: a `setcontext` to a target on no coroutine's stack gives back what it abandons, as a jump does (one call
  each in `rebind_jump.c` and `sigjump_save.c`). `hm` runs 20,000 at all four builds on this Mac and in Linux arm64, with a
  new golden case; the amd64 image unrun for it.
- **C**: done on Windows alone. On AArch64 and System V, a thunk with no frame needs the stubs to take C's return address
  and stack pointer in place of the thunk's frame record, which also touches CFI, R2's crossings and the abort's walk. Not
  built.
- **D: the emulator's.** A marked runtime shows the fault handler never entered at `-O2` n 10,000, the alternate signal
  stack set and SIGSEGV not blocked; a 40-line plain C program with the same mmap'd stack and guard does the same in that
  image (silent exit 139 at `-O2`, the handler running at `-O0`); `main` tells n 30,000 there only because its fault lands
  elsewhere. The CI's native x86-64 leg is still owed.
- **E (measured, no repair)**: `main`'s `xr` and `xr2` right 20 of 20 with no report at both sanitised builds, in Linux
  arm64 and on this Mac. ThreadSanitizer unmeasured: in Linux the link fails, TSan and the runtime both defining
  `setjmp`/`_setjmp`/`__sigsetjmp`; on this Mac TSan prints nothing under the session's sandbox.

## The gate on this Mac (`aa97c6b3b`)

Stage 2 and 3 `sources 6db4796626c578a5`, the fixpoint equal (42,271,608 bytes); the compiler's own tests 2382 passed; the
net's own tests 705 passed; `emission` whole (the bless) 2700 passed and 0 failed; `emission` narrowed (callback, coroutine,
unwind, 2913) 206, 348, 27 and 27, 0 failed; `run` narrowed 63, 116, 9 and 9, 0 failed; `runtime` 10 passed; `layout` 6
passed. Floors outgrown (emission's 1,329 blessed against a floor of 752), left for a batch's close.

## New drafts

- `d-lane-bpp-win-1`: on Windows, `--sanitize` built from the program's own folder is refused with a false
  `shadowed_header` naming clang's `asan_ignorelist.txt`.
- `d-lane-bpp-win-2`: a nested callback still takes a second stack in 1 of 30 `-O2` runs of the room's nested twin (4 of
  30 before 221u), so that twin reads red about one run in thirty on the CI's Windows leg; the likely answer, sizing R11 as
  C's room at entry, is the amendment's call.

## Commits

`cef3c9b81` 221q, `fada6d975` 221r, `a518bc1a9` 221s, `a4ee5f078` 221t, `9dea260c5` 221u, `aa97c6b3b` 221v (the bless).
Build folders removed here and on the box; the box neither stopped nor restarted. The lane wrote a stray `/tmp/x` by
mistake and removed it at once.
