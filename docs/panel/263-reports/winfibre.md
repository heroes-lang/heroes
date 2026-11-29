# Lane winfibre's report: why `main` reaches about 850 fewer levels on a Windows fibre

Written into the record by the coordinator on 2026-11-29 at 02:39 from lane winfibre's final message of 2026-11-29 (the
agent of `.claude/worktrees/rebel-scratch/coord/winfibre-brief.md`), since the harness refused the lane's `report.md`.
Scripts and raw readings: `.claude/worktrees/lane-winfibre-scratch/bin/` and `out/` (`edge-*.txt`, `dis-*.txt`); the box
folder `C:/w/lane-winfibre` kept with the binaries and scripts for a re-run (22 MB). The defect is drafted as
`.claude/worktrees/rebel-scratch/coord/issues/d-lane-winfibre-1.md` (`blocking`); nothing was committed.

**Bisection** on the box with lane bpp-winedge's `walt` (kind 7), five bisections a build, a build's own readings varying
by at most 14 levels against shifts of 210 to 364, each commit against its parent:

| commit | `-O2` edge | `-O0` edge | thunk frame at `-O2` |
|---|---|---|---|
| `3dd4206de` (old) and `3a4e73863` | 2,542–2,554 | 692–696 | 48 bytes (`pushq %rsi; subq $0x20`) |
| **`7a8b9b0a0`** (lane b35-signals, defect 2494, panel 247's R1; on `main` at `f7e1fb442`) | 2,179–2,187 | unmoved | 64 |
| `8b49cbdcc`, `40b4da869`, `9f5c59e6b` | 2,175–2,189 | unmoved | 64 |
| **`fc19e694c`** (step 214a, panel 258's R2; on `main` at `b2dc2daa5`, reverted, back at `e28da5dfc`) | 1,903–1,912 | 610–612 | 80 |
| **`64e15c644`** (step 214d), and `798281fc8` | 1,693–1,704 | 585–587 | 96 |

**Cause, by frame.** At `-O2` the program's function is inlined into the thunk, so one level on the fibre is the thunk plus
C's `wc_again_` (48 bytes): 96 → 112 → 128 → 144 bytes. The edge times the bytes a level stays at about 244.5 KB at all
four steps, so the three changes are the whole drop. `7a8b9b0a0`: the thunk passes `__builtin_frame_address(0)` and the
return address to `hero_callback_entered`, adding pushes of `rbp` and `rdi`; on Windows that function ignores both.
`fc19e694c`: R2's mark with its `__cleanup__`, the unit built `-fexceptions` (in its build words and not its parent's),
and `hero_unwind_returned` after each extern call. `64e15c644`: the mark a `uint64_t` handed its own address and the frame.
At `-O0` the thunk went 64 → 96 → 112 bytes and the program's function 128 → 144, for 304 → 352 → 368 bytes a level.

**A defect**: a C library running a callback on its own fibre, at `n` 2000 (`-O2`), prints `right: true` built by the old
compiler and exits 127 `panic: stack exhausted` built at `798281fc8`; at `-O0` the same at `n` 640. By reading, unrun: on
Windows the R2 unwind and the frame argument do nothing (the code raising `hero_unwind_running` sits inside `#if
!defined(_WIN32) && …` in `runtime/parts/unwind.c`), so the frames cost depth and buy nothing there. Whether the same
frames cost depth on POSIX coroutines: unrun.

**Proposed repair**: route (b'')'s landing; bpp-winedge's binaries from `aa97c6b3b` read 2,543–2,552 at `-O2` and
1,092–1,093 at `-O0`, at or above the old trunk; the trunk's own reading after the landing is owed, the reproducer in the
landing's Windows gate. Failing that, a Windows-only trim (no frame or return address passed, no mark, no `-fexceptions`,
no `hero_unwind_returned` there), by `3a4e73863`'s frame back to 48 bytes: unbuilt and unmeasured.
