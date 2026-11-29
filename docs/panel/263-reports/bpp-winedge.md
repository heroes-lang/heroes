# Lane bpp-winedge's report: the four Windows measurements route (b'') owed panel 263

Written into the record by the coordinator on 2026-11-29 at 02:39 from lane bpp-winedge's final message of 2026-11-28
(the agent of `.claude/worktrees/rebel-scratch/coord/bpp-winedge-brief.md`), since the harness refused the lane's
`report.md`. Its scripts, programs and run files are `.claude/worktrees/lane-bpp-winedge-scratch/` (`bin/`, `p/`, `out/`,
`box/`); the box folder `C:/w/lane-bpp-winedge` was kept for a re-run. Nothing was committed by the lane.

**Setup on the box.** Route `aa97c6b3b` built to stage 2, `sources 6db4796626c578a5`; base `main` `798281fc8`,
`sources 4d1480f26a99eb0f` (`bin/setup.sh`). Lane bpp-win's band had been read against an older `main`, `3dd4206de`
(at `/c/w/heroes` on the box), measured as well and called *old* below.

## 1. The fibre's edge: the edge's motion

`bin/edge.sh` with `LVL=-O2` and `LVL=-O0`: 30 rounds, every depth in each side's window per round, summarised by
`bin/edge_sum.py`.

| `-O2` | right 30 of 30 up to | right in some run up to | half the runs right until | per-round edge, median (range) |
|---|---|---|---|---|
| route | 2,537 | 2,558 | 2,550 | 2,541 (2,537–2,546) |
| old (`3dd4206de`) | 2,536 | 2,556 | 2,549 | 2,540 (2,536–2,551) |
| base (`main`'s tip) | 1,690 | 1,703 | 1,697 | 1,694 |

Route against old: indistinguishable (Mann–Whitney U 533.5 of 900, p 0.21); the critic's *2,543 to 2,552 against one run of
2,554* sits inside a motion of about 20 levels both sides share, and in 29 or 30 of the 30 rounds a deeper depth was right
again after the first failure. Route against `main`'s tip: `main` is about 850 levels shallower than old on the fibre, so
the route is far deeper (p 2.6e-11); the cause was found the same night by lane winfibre (`winfibre.md` beside this file).
`-O0` per-round edges: route 1,087–1,092 (median 1,090), base 585–589 (587), old 691–696 (693). All 5,940 runs were right
or told `panic: stack exhausted` (exit 127); none ended silently.

## 2. `td` on the box: c1 true there by the run

`bin/td.sh`, all 24 runs exit 0. The critic's `td.h` needed the stack's pages committed first to run on Windows (its first
write landed in reserved pages never committed); a byte-exact reading was added beside its 256-byte floor. **`td`**: the
route reads 256 (the floor) at all four builds; exactly, it reaches 16 bytes below C's stack pointer, C's own return
address and the stub's saved rbp. The base reaches 264 / 112 / 368 / 152 (`-O0` / `-O2` / `--sanitize -O0` /
`--sanitize -O2`). **c1 itself** (`p/tdc/`, a new probe: the callback calls C, and that C reports where it runs): on the
thread's own stack and on a `CreateFiberEx` fibre, at all four builds, both sides, 3 of 3, it ran inside the stack C called
on, and the system's stack bounds there named that stack. The route runs it 112 / 192 / 224 / 320 bytes below C's stack
pointer (`-O2` / `-O0` / `--sanitize -O2` / `--sanitize -O0`), the base 160 / 336 / 320 / 448.

## 3. The 288 bytes: C's, ASan's instrumentation of the model's own `_alloca`

`bin/trace.sh`, a marked copy of the model (`p/waltm/`) whose rooms equal lane bpp-win's model at every cell. At
`--sanitize -O2` (n0 and n1) and `--sanitize -O0` (n0) the limit is set before the callback runs: ASan's
`__asan_alloca_poison` and the `memset` it calls reach 16 and 8 bytes above the stack's lowest byte at 288 bytes of room.
One byte under, `_alloca`'s 32-byte alignment drops C's call site by 32, and the only word then written below the stack is
that `memset` call's return address, `__asan_alloca_poison+0xa8` (named with `p/wsym.c`). The route's own frames at the
room stand clear: n0, the return address at S−40 and the stub's saved rbp at S−48 (S C's stack pointer at the call), 240
bytes above the lowest byte; n1 at `--sanitize -O2`, the door's C side at S−80, `wc_again_` at S−144, the nested entry down
to S−160, at least 128 above. The one exception: `--sanitize -O0` n1's room of 352 is the route's own 16-byte reserve at the
nested entry; at 351 bytes the run is refused in words. **Lane bpp-win's model dies silently under the room** at both
sanitised builds (exit 0xC0000005, nothing said): its exception handler, registered first, catches ASan's on-demand shadow
faults, finds the canary the `_alloca` above wrote, and its own report (an instrumented `snprintf`) faults recursively
until the stack is gone (`out/probe-fault3.txt`); with that handler passing those faults on, the same runs are right with
bytes below, or told in words (`out/probe-waltm-route.txt`). The model is not committed, so no defect was drafted.

## 4. The cost on Windows: +353.0 instructions a callback

`bin/cost.sh`, the lane's own single-stepping tracer `p/wtrace.c` (the trap flag through the Win32 debug interface): the
box's lldb dies loading `python3.dll`, there is no cdb, windbg or gdb, and a hardware counter on the rented machine would
need a driver installed. Checked on known code: three `nop`s read 3, ten calls of a four-instruction function read 40.
`wcost.hero` at `-O2` (the critic's callback loop): route 444.0, base 91.0, the same in three alternated runs each. Where
the route's 444 goes: `hero_cb_decide` 164, the stub 116 (`hero_cb_enter_body` 60, `hero_cb_enter_s` 56), the callback's
own runner 41, `memcpy` 38, `hero_cb_left` 33, `hero_unwind_handed` 19, three small hooks at 8 each, and 3 more. **Not like
for like with the Mac's +289.2**, which another instrument took; counting the Mac by this method was unrun (lane wincost's
question).

## Left behind

The box was neither stopped nor its timer changed by the lane; `p/build` removed; `C:/w/lane-bpp-winedge` kept (610 MB:
both compilers, both trees, the binaries). The `-O0` and `-O2` sweeps ran beside each other and beside the trace and cost
runs: what they read are depths and instruction counts, not times. A first sweep with windows that did not fit the base
was stopped and kept as `out/edge-first-windows-wrong.txt`.
