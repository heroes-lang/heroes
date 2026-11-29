# Panel 264, the ffi-pragmatist's brief

Read `00-shared.md` beside this file first, whole, then `docs/panel/264-reports/critic-briefs.md` whole; both bind you.
Your seat's charter: `.claude/agents/ffi-pragmatist.md`. Your veto class is a correct program refused at the C boundary,
and design.md §1.12's *any C library must be bindable* (by grep) is the half of robustness you hold. Repaired 2026-11-28
from 18:51 on the critic's first reading.

**Since the briefs were written** (the coordinator, 2026-11-28 at 23:28): the compiler-engineer's report
(`docs/panel/264-reports/compiler-engineer.md`) is done. Its Q3 run makes today's runtime crash and corrupt memory (`q3c`),
and it recommends a route nobody listed, **R-d'' with (a4)** (`compiler-engineer-a4dx.diff`), which refuses 15 goldens
R1 classes *may abort* and inherits R-d's refusal of `as_6`. **Hold that route first** to your class: every correct
program below run under it, as under `90682b99d`.

**Bind a real library where the routes bite, and run it** (R-lib): Boost 1.92.0's Boost.Context is installed on this
machine (`/opt/homebrew/include/boost/context`, `/opt/homebrew/lib/libboost_context.dylib`; in Linux arm64 only if the
image holds it: say which). Its `jump_fcontext` switches by the library's own assembly, the save class 2919 names, in a
library's documented use. Write the C a Heroes program binds over it (a door, since `fcontext` is C++'s ABI wrapped by a C
symbol: say what you bind and why), and with compilers built from `90682b99d` and, once the compiler-engineer's route builds
exist in its report's diffs, from your own copies of them (never in its folder):

1. **The correct programs**: a coroutine scheduler over `jump_fcontext` whose code a signal interrupts, the handler
   returning; the handler `siglongjmp`ing back into the interrupted call; a handler that switches by `jump_fcontext` and
   comes back before returning; each plain and `--sanitize -O0`, this Mac and Linux arm64. A route that refuses one of
   these is your veto's evidence, with the run.
2. **The 2919 shape over the real library**: the save by `jump_fcontext`, the jump out by `siglongjmp`, a Heroes function
   called, the save bringing the handler back: what each route does, and when (before or after the function ran).
3. **Q3's library half**: whether today's runtime lets that shape crash or corrupt, the alarm landing in the library's
   switch and in `malloc`; bounded runs, N each, said.

Write `docs/panel/264-reports/ffi-pragmatist.md` as you go; your headers and programs beside it under
`docs/panel/264-reports/programs/ffi-pragmatist/` (the coordinator archives the `.hero` ones).
