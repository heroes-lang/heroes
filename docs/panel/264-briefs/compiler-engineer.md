# Panel 264, the compiler-engineer's brief

Read `00-shared.md` beside this file first, whole, then `docs/panel/264-reports/critic-briefs.md` whole; both bind you.
Your seat's charter: `.claude/agents/compiler-engineer.md`. Repaired 2026-11-28 from 18:51 on the critic's first reading.

**Build each route in your copy of `90682b99d` and run it**: (a), R-d, and R-d with (a) (the critic's probe for R-d is in
`.claude/worktrees/264-critic-scratch/`: read it, copy what you take, never run in that folder). What each means in code is
yours to write and to say; each build's diff saved beside your report as `compiler-engineer-<route>.diff`. Then:

1. **The 2919 shapes**: the three that run at `90682b99d` (the alternate-stack one is refused already, F8) and `as_4`,
   which you write; plain at `-O0` and `-O2`, this Mac and Linux arm64; for each route, refused or not, and **when**:
   before the Heroes function runs, or after it (R-d's cost).
2. **What each route refuses that runs today**: the 26 `-runs` goldens of F4's command and the signal family's run forms
   (`unwind`, `fixedbugs-287`, `-2522`, `-27`, `-285`, `-2848`, `-2494`, `coroutine`, `fixedbugs-2913`), each route against
   `90682b99d` unchanged, both platforms, plain and `--sanitize -O0`. List each case that flips, by name, with the words it
   prints. `d-lane-sig4-2` and `-3` are known reds of the column (Q6).
3. **Q2**: (a) across a door (the watchdog whose alarm lands in a callback and jumps back into C's loop, single-shot, own
   and alternate stack), on a stack the runtime was never handed, where `int_sp` reads 0 (a build with `hero_stack_regs`'s
   arms removed), and on route A's simulation (`HERO_JMP_NO_DECODE` with `HERO_JMP_MAKE_IN_C`, as `d-lane-sig4-1` used).
4. **Q3, the run that decides by robustness**: can today's runtime, route (b), be made to crash or corrupt? The critic's
   shape: a held 2919 shape driven by an interval timer, the alarm landing in C's `malloc`, in the runtime's allocator
   (does panel 258's stop fire at the seen jump?) and in Heroes code mid-loop, the function allocating, the handler then
   brought back and returning into the interrupted code; plain and `--sanitize -O0`, N runs each with both bounds (time and
   bytes, `.claude/rules/verification.md` § A run that may not end), this Mac and Linux arm64. Say what N found.
5. **Q4**: under each route that refuses, the thread refused at the next callback only or at every later one, and whether
   the words claim a save the program never made.
6. **Q5**: R-d in Linux arm64, on `as_4`, and on a Boost.Context switch (`/opt/homebrew`, the ffi-pragmatist binds it too).
7. **Cost**: instructions on a plain `-O2` build of a handler entry and exit with no jump, before and after each route
   (the count by lldb as panel 263's `count.py` takes it: F13 names where it is).

Write `docs/panel/264-reports/compiler-engineer.md` as you go.
