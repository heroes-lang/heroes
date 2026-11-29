# Panel 264, the completeness critic's first reading: the briefs

Written 2026-11-28 from 18:02 (`date`) to the time at the end, on the briefs as they stood at 18:02
(`docs/panel/264-briefs/`, untracked: `git status --short` prints `?? docs/panel/264-briefs/`). Read whole: the six
briefs, issue 2919 (`gh issue view 2919`), `lane-sig4-scratch/2919-body.txt`, `rebel-scratch/coord/closing/2919.md`
and `2918.md`, `held-2919/` (the header, four cases, four `.expected`), panel 262's sitting and its adopted text, panel
255's R3 and R4, panel 257's clause table, design.md §1.12, spec § 13 on `main` and at `90682b99d`, and at
`90682b99d` `runtime/parts/sigentries.c` (the off-stack, back-into, alternate-stack and prune rules),
`rebind_entries.c` (Darwin's twin, the trampoline), `siginstall.c` (Linux's wrapper), `sigguard.c`
(`hero_signal_mark_from`), `stack.c` (`hero_stack_regs`), `cbstack.c`'s module doc and `sigjump.c`'s module doc.
The coordinator's ledger, `rebel-scratch/coord/agents-live.md`, and lane sig4's three defect drafts,
`rebel-scratch/coord/issues/d-lane-sig4-{1,2,3}.md`, read for what the briefs assert about the order of landings.

**My own ground**: `.claude/worktrees/264-critic` at `90682b99d`, the seed's compiler (`clang`, `real 22.08 user
21.72`) and stage 2 (`heroes-next`, **`sources 02bfc8a6246bf181`**, the key lane sig4's gate names in `2918.md`;
`real 272.13 user 206.54` at a load of 9 to 15, not a duration). Scratch `.claude/worktrees/264-critic-scratch/`.
Everything run is this Mac (arm64, Darwin), plain, unless said. Linux arm64: one `docker run --rm --name 264-critic
heroes-linux-arm64:latest` reading the image's libraries, nothing built there.

I give no verdict on any route.

## 1. Framing facts that are not as the briefs state them

**F1. § 13 does not hold panel 262's R1.** `00-shared.md` § The ground: *"panel 262 (ratified 2026-11-27, its R1 the
sentence § 13 holds today)"*. Run: `grep -c 'for the callbacks of its thread' spec/heroes-spec.md` on `main`
(`6c89f82f7`) prints 0; `git show 90682b99d:spec/heroes-spec.md | grep -c ...` prints 0; the same over every local
branch's spec prints nothing; the only copy that holds R1 is **lane-land262's working tree, uncommitted**
(`.claude/worktrees/lane-land262/spec/heroes-spec.md`, modified 2026-11-27 09:25; `git log main..lane-land262` empty).
The coordinator's ledger says why (`agents-live.md:549`, `:589`, `:602`, `:613`): land262's step 215a, the sentence,
is held for panel 263 and lane bpp-land's malloc goldens. **§ 13 on `main` and at `90682b99d` holds panel 257's
sentence**, which the brief then quotes correctly (*"A callback called after C left a handler of C's by a jump no
function of the C library makes ..."*). The quote is right; the sitting it names is wrong.

**F2. Under R1, both routes already stand, and neither needs a word.** R1 (`262-reports/synthesis/spec-adopted.txt`,
`shasum -a 256` prints `20ae64da...6e6e`, the digest the sitting gives): a handler ends at its return or at a
`longjmp`-family jump *"back into a call the signal interrupted"*; a callback before then, *"after C left it any other
way (by a jump no function of the C library makes, a `setcontext`, a `swapcontext`, or a jump into a coroutine the
signal did not interrupt, say), may abort"*. R1's own truth table (panel 262, the rows for `h8`, `h12`, 2705, the
own-stack coroutine, and for `ck`) classes exactly (a)'s refusals as *may*: *"a jump into a coroutine the signal did
not interrupt: may"*, *"not back into the interrupted call: may"*. Issue 2919's own **Class** paragraph says the same:
*"Panel 262's R1 lets either answer stand for these jumps ..., so the question is robustness, not the sentence."* The
brief's (a), *"§ 13 is amended to name them"*, and (b), *"§ 13 names ... a save no function of the C library makes"*,
are both amendments of panel 257's sentence, which R1 replaces; the spec-warden's item 1 (*"as a diff of
`spec/heroes-spec.md` at `main`"*) drafts against the text that is leaving.

**F3. Under panel 257's sentence (`main`), two of the brief's three are named already.** *"(`ck`'s jump to the runner,
`as_0`, defect 2705's), which § 13's list of *may abort* does not name today"*:

- **`as_0` and defect 2705's are one program**, in two goldens: `fixedbugs-2705-a-siglongjmp-out-of-a-handler-into-a-live-coroutine-runs`
  and `fixedbugs-2702-a-handler-jumps-into-a-coroutine-on-the-own-stack-which-calls-the-function-runs` both call
  `nr_asecond(save: 0, ...)` of `fixedbugs-2702-contexts-and-saves-a-handler-switches.h` and both expect `as_0: 510`
  (`git show 90682b99d:<each>`).
- **It is named by `main`'s sentence**: its coroutine is a `makecontext` one (`nr_asecond`, that header's line 398,
  `makecontext(as_co, as_body, 0)`, the handler's `siglongjmp` at line 378), and the sentence says *"by a jump or a `setcontext` onto a stack once given to
  `makecontext`"*. Panel 257's own clause table classes `as_0` there (`docs/panel/257-reports/ce-clauses.md:25`, A7).
- **`ck` alone is unnamed** by `main`'s sentence (a `siglongjmp` onto the runner's stack, the thread's own: none of the
  four clauses), and by the L reading panel 262 measured (*the list is exhaustive*) `main`'s sentence promises it;
  defect 2848's title calls refusing such a jump *"a jump spec § 13 promises"*. Under R1 it is named (its change 5).

**F4. (a)'s list is not three programs, by the tree's names.** Lane sig4's own witness refused 11 cases at
`--sanitize -O0` (`2919.md`), and the `-runs` goldens of the defects whose shapes (a) reaches are 26 by name
(`ls tests/golden/run | grep -E 'runs\.hero$' | grep -E 'fixedbugs-(2702|2705|2850|2851|2868|2872)|a-coroutine-that-yields'`
at `90682b99d`), among them five of 2850, three of 2851, three of 2868, two of 2872, `a-handler-left-by-setcontext-to-the-runner-runs`
(`ck`'s `setcontext` twin; `sigentries.c`'s doc: *"any other `setcontext` is a jump"*). Which of the 26 flip is the
compiler-engineer's run, not this reading; the spec-warden's fallback, *"until it names them, draft from sig4's
three"*, starts from a count the names already exceed. Several are the correct shapes beside defects **2850, 2851 and
2868, filed for the opposite failure** (the function run inside the signal): (a) reverses guarantees those repairs
pinned as goldens, which the author should read as such.

**F5. The record of where the signal interrupted is every entry's, read by one arm.** *"step 224c gave the
alternate-stack arm one"*: `hero_signal_mark_from` sets `int_sp` in both wrappers for every entry
(`git grep -n 'hero_signal_mark_from\|int_sp' 90682b99d -- runtime`: `siginstall.c:177`, `rebind_entries.c:709`,
`sigguard.c:794`); only `hero_sig_parked_off_alt` and its Darwin twin read it, through `hero_sig_back_into`. What
matters for (a) is how `back_into` decides, F6.

**F6. "Back into the call the signal interrupted" is judged on one stack, and at `90682b99d` a call spans two.**
`hero_sig_back_into` (`sigentries.c:643` at `90682b99d`, its Darwin twin `hero_rebind_back_into`) answers true only where
the landing lies at or above `int_sp` **on the stack that holds `int_sp`**, and false where that stack is not known.
At `90682b99d` every callback's Heroes frames run on a stack of the runtime's own (`cbstack.c`'s rule 1, panel 263's
route (b''), merged at `cb269568a`). So three shapes R1 calls an **end** read as *not back into* to that function:

- **a watchdog whose alarm lands in a Heroes callback** (on a runtime stack) and `siglongjmp`s back into C's loop on
  C's stack, the handler on the interrupted stack or on an alternate one: the commonest handler of all (a time limit on
  a computation), and panel 262's R5 watchdog's shape. Today `hero_sig_off_stack`'s runtime-stack branch leaves it
  where nothing was saved (step 221m); (a)'s *"whatever save it saw"* parks it unless (a)'s back-into follows the
  door's record across the two stacks;
- **a jump back into a call on a stack the runtime was never handed**, a coroutine switched by its library's own
  assembly (Boost.Context's `fcontext`, minicoro, libco, libaco: none calls `makecontext`), where
  `hero_sig_target_range` and `hero_cb_bounds_of` both answer false;
- **a platform where `int_sp` is 0**: `hero_stack_regs` (`stack.c:537`) reads the four Darwin and Linux arms and gives
  0 elsewhere (riscv64, loongarch64, 32-bit arm, FreeBSD), where `back_into` is false for every landing, so (a) parks
  even 2522's alternate-stack `siglongjmp` back to the caller's save (`h1`), the case every reader expects to run.

R1 survives each only through *"unless this runtime cannot tell that the jump left it (on a system whose C library it
cannot read, say)"*, whose example names none of the three. The compiler-engineer's item 3 asks *"a handler that jumps
back into its own interrupted call (must still run)"*, **but not across a door, onto a stack the runtime was never
handed, or where `int_sp` is 0**; no other brief asks for any of the three.

**F7. The comparison columns carry open defects the briefs do not name.** Lane sig4's two unfiled drafts, both
measured at `90682b99d`: **`d-lane-sig4-3`**, a `sigaction` watchdog that `siglongjmp`s again and again out of a Heroes
function C called back is refused as a handler not seen to end, **20 of 20 plain in Linux arm64 at `-O0` and `-O2`,
154 of 156 on this Mac**, cause open; and **`d-lane-sig4-2`**, `fixedbugs-2873-...` at `--sanitize -O0` dies of the
sanitizer's open fibre switch in **66 of 400** runs in Linux arm64 (4 of 200 here). The compiler-engineer's item 2
runs `fixedbugs-287` at `--sanitize -O0` in Linux arm64 on both builds: a red there is `d-lane-sig4-2`'s until shown
otherwise, and the watchdog of F6 cannot be read against `90682b99d` repeated, only single-shot.

**F8. One of the four held shapes is refused already here.** Run (§ 2): at `90682b99d` on this Mac,
`fixedbugs-2919-a-handler-on-the-alternate-stack-...` is refused, 3 of 3, exit 134, in INSIDE's words (*"was called
from inside a signal handler: C called it while handling a signal"*), before `answer` prints; the other three run at
exit 0, 3 of 3. `2919.md` measured the four running with **`main`'s** runtime; the brief's *"each refused before the
Heroes function runs"* is already true of one of them here, so the compiler-engineer's before-and-after must use
`90682b99d`, as the brief says, and say which words each shape changes from.

**F9. `held-2919/` is a record of the withdrawn witness, not of (a).** Each case's `Fix:` comment describes the witness
lane sig4 took out, and each `.expected` holds the witness's words (*"or a stack pointer of theirs kept in the program's
memory, as a save written in assembly keeps it"*), which no runtime prints: `git grep -c "kept in the program's memory"
90682b99d -- runtime` prints nothing. A seat holding (a)'s output to those files reads a red that is no defect. And the
header has shapes 0 to 3 only (`as_kept[as_shape & 3]`; `as_buf` is a static or the runner's frame): **`as_4`, the save
in a `malloc`'d buffer, is not in `held-2919/`** and the compiler-engineer writes it.

**F10. `as_0` names two programs.** Panel 257's `as_0` (the brief's (a)-cost list: a handler that saved nothing,
correct) and the `as_0:` that `held-2919/`'s shape 0 prints (a handler that saved by its own assembly, to be refused).
A seat writing *"`as_0` refused"* says nothing a reader can place.

**F11. The seats' tools.** The ffi-pragmatist has `Read, Write, Bash` (`.claude/agents/ffi-pragmatist.md`), no web:
*"write each shape yourself from its published design (say which you followed)"* is written from memory. The historian
has `Read, Write, WebSearch, WebFetch`, no shell: the shared brief's *"Your own copy ... your own compiler ... a
container"* cannot bind it. What the ffi-pragmatist can bind without a download: **Boost 1.92.0 is installed on this
Mac** (`/opt/homebrew/Cellar/boost/1.92.0_1`, `/opt/homebrew/lib/libboost_context.dylib`, headers under
`/opt/homebrew/include/boost/context/`), its `jump_fcontext`, `make_fcontext` and `ontop_fcontext` exported
C++-mangled in `boost::context::detail` (`nm -gU`), so a binding names them by an `__asm__` label; the Linux image
holds no Boost.Context (`ls /usr/lib/aarch64-linux-gnu | grep -c boost_context` prints 0) but holds the Boehm
collector's `libgc.so.1.5.4` (no headers) and `libunwind.so.1`, glibc 2.41.

**F12. Darwin x86-64 cannot run here.** `/usr/bin/arch -x86_64 /usr/bin/true` prints *"Bad CPU type in executable"*:
no Rosetta. (a) changes the x86-64 paths too (`hero_stack_regs` has the Darwin and Linux x86-64 arms, the held header
an x86-64 `as_save`), and no brief says x86-64 is unrun until the CI's legs.

**F13. Smaller.** *"lldb's count, as lane bpp-land counted the door"*: the counting script in the tree is panel 263's
critic's, `docs/panel/263-reports/programs/critic/fourth/bin/count.py` (`critic-bpp.md:295`, `:401`). The author's
answer *6a* is recorded in the coordinator's ledger (`agents-live.md:711` to `:717`), in the coordinator's words; no
decision issue holds it yet. *"The milestone's panel gate was asked once"*: unverified; `grep -i 'panel gate\|asked
once'` of the ledger finds only the push exceptions (`:420`, `:687`), a negative resting on those words. The disk had **52 GiB free, 95% used** (`df -h`) at 18:10 with four seats' worktrees and
builds to come (panel 262's copies were about 8 GB, `agents-live.md:561`).

## 2. What this reading ran

**The four held shapes and four beside them, at `90682b99d`**, built by my stage 2, this Mac, plain, 3 runs each
(`264-critic-scratch/names.txt`, `out-base-*`):

| case | result, 3 of 3 |
|---|---|
| held shape 0, own stack, assembly save, jump into a coroutine (`as_0:` of 2919) | `answer ran for 7`, `as_0: 70`, exit 0 |
| held shape 1, coroutine stack, save in a static, jump to the runner | `answer ran for 8`, `as_1: 80`, exit 0 |
| held shape 2, as 1, save on the runner's frame | `answer ran for 8`, `as_2: 80`, exit 0 |
| held shape 3, alternate stack, assembly save, jump onto a coroutine | refused, INSIDE's words, exit 134 |
| `fixedbugs-2705-...-runs` (panel 257's `as_0`) | `as_0: 510`, exit 0 |
| `fixedbugs-2872-a-handler-on-a-coroutines-stack-left-by-a-jump-runs` (`ck`) | runs, exit 0 |
| `fixedbugs-2918-...-jumped-back-into-the-call-the-signal-interrupted-runs` | `al_1 (50 is right): 50`, exit 0 |
| `fixedbugs-2918-...-jumped-into-a-coroutine-is-refused` | refused, exit 134 |

**A probe for a route nobody listed (§ 3, R-d)**, in a copy of `90682b99d`'s runtime in my scratch only
(`264-critic-scratch/probe.diff`, 24 lines, named by `HEROES_RUNTIME`; `strings` finds its words in the probed
binaries and not in the others): at the return of each handler wrapper, after the program's handler returns,
`hero_rebind_tramp` (Darwin) and `hero_sig_wrapper` (Linux), it writes one line where no live entry carries the
handler's own serial, that is where the runtime had judged the handler left before it returned. Same eight cases,
3 runs each:

- **fires 3 of 3 on held shapes 0, 1 and 2**, the three that run, after `answer ran for N` and before the shape's
  result line;
- **fires on none of `as_0`/2705, `ck` and 2918's back-into** (0 of 9), the correct programs (a) or the witness
  refused or must keep; shape 3 and 2918's refusal end before the wrapper returns.

**The probe across the signal family's run forms**: § 6, 185 cases at four builds, 0 failed, and a positive control.

## 3. Routes nobody listed

Each with what would have to be true, and the command that admits or refuses it. None is recommended here.

- **R-d, refuse at the return the runtime does see.** Every handler the runtime wraps returns through its wrapper
  (`rebind_entries.c:711-722`, `siginstall.c:180-192` at `90682b99d`), so a handler judged left that comes back by a
  save the runtime never saw, whatever memory kept the save (a static, the runner's frame, `as_4`'s heap), returns
  there with its entry gone. What would have to be true: no correct program returns through its wrapper after its
  entry was dropped (§ 2's eight say so; the family, § 6); and an abort **after** the function ran is acceptable, which
  is the cost: the compiler-engineer's criterion *"refused before the Heroes function runs"* refuses R-d by its
  premise, and that premise is itself a question for § 5's Q3. R-d keeps `ck` and `as_0` running. Command: the probe
  above turned into an abort, the four held shapes, `as_4`, the family, both platforms, plain and `--sanitize -O0`.
- **R-d with (a) or with today's rule**: (a)'s refusal where the runtime can judge the landing, R-d's where it cannot
  (F6's three shapes), so a correct jump back into an unknown stack runs and a save brought back is still caught.
- **R-c, key the park on what the signal interrupted, not on where the jump lands.** The entry already reads the
  interrupted `pc` and `sp` (`hero_signal_mark_from`). What would have to be true: that the harm of a function run while
  a handler is parked is confined to a signal that interrupted Heroes code, the runtime's or a C call the program made,
  which is Q3's run; if so, a park keyed there refuses 2919's shapes where they can harm and keeps `ck` where its signal
  interrupted C alone.
- **R-lib, the real library instead of a shape from memory**: the installed Boost.Context 1.92.0 (F11), a coroutine
  switched by `jump_fcontext` whose code a signal interrupts, its handler `siglongjmp`ing out; the save then is the
  library's own assembly, the class 2919 names, in a library's documented use.

What would have to be true for a fifth: that the runtime can see the save itself. Lane sig4's witness (`2919.md`) is
that route's measured refusal (stale stack addresses in memory, 11 then 5 correct programs refused); a route that
watches the handler's stack range for a write of its stack pointer (a hardware watchpoint) was ruled out by count in
panel 263 (`263-reports/compiler-engineer.md:295`, four watchpoints on this Mac), for another purpose; unrun here.

## 4. Negative sentences written without their search

- *"which § 13's list of *may abort* does not name today"* (`00-shared.md`, `2919.md`): false for `as_0` and 2705's
  under `main`'s sentence and for all three under R1 (F2, F3); the search is the `grep` of F1 and the clause table of
  F3.
- *"§ 13 is amended to name them"*: presupposes a gap R1 does not have (F2).
- *"(a) ... adopted provisionally ... by robustness's rank"*: rank 3 (design.md §1.12) decides where *"one of them can
  be made to crash"*; no brief asks for the run that makes (b) crash or corrupt (compiler-engineer item 5: *"Route (b),
  read"*). §1.12's second half, *"any C library must be bindable"*, is the ffi-pragmatist's veto class and pulls the
  other way. Until Q3 runs, the rank is asserted.
- Issue 2919: *"reached only by a save written in assembly or found by hand"*: a library's own assembly reaches it
  too (Boost.Context, F11); the shared brief's *"the program's own assembly"* is narrower than the class.
- `held-2919/`'s cases: *"Fix: ... it reads the memory a save is kept in"*: no runtime does (F9).

## 5. Questions the sitting should ask and does not

- **Q1. Which text does panel 264 amend?** R1 (ratified, held uncommitted in lane-land262's 215a) or panel 257's
  sentence (`main`)? And in which order do 215a and (a) land, both waiting on lane bpp-land? If R1: does any word of R1
  move under (a), under (b)? Settles it: the spec-warden drafting against `262-reports/synthesis/spec-adopted.txt`
  and holding every case the compiler-engineer lists to R1's words; `diff <(git show main:spec/heroes-spec.md)
  .claude/worktrees/lane-land262/spec/heroes-spec.md` (read only) for the ground.
- **Q2. Does (a) keep R1's end-clause true** across a door (F6's watchdog, single-shot, own and alternate stack), on a
  stack the runtime was never handed (Boost.Context, or the held header's `as_save` used as the switch), where `int_sp`
  is 0 (a build with `hero_stack_regs`'s arms removed), and on route A (the `HERO_JMP_NO_DECODE` with
  `HERO_JMP_MAKE_IN_C` simulation `d-lane-sig4-1` used)? Settles it: the compiler-engineer's (a) build, each shape
  plain and `--sanitize -O0`, both arm64 platforms.
- **Q3. Can (b) be made to crash or corrupt?** A held shape driven by an interval timer instead of `raise`, its alarm
  landing in C's `malloc`, in the runtime's allocator (where panel 258's stop should fire at the seen jump: does it?),
  and in Heroes code mid-loop, the function allocating, the handler then brought back and returning into the
  interrupted code; `--sanitize -O0` and plain, N runs each with both bounds (time and bytes) per
  `.claude/rules/verification.md` § A run that may not end. Without it, §1.12 does not decide between (a) and (b).
- **Q4. Once or for good, and in which words?** Under (a), is `ck`'s or `as_0`'s thread refused at the next callback
  only, or at every later one (a scheduler cannot go on)? And do (a)'s words claim *"a save point made inside them"*
  of a program that made none? Defects 2705 and 2872 were filed for words naming causes the program does not have;
  PARKED's words today say a save was made (the held `.expected`s). Settles it: item 2's list with every later
  callback counted.
- **Q5. Does R-d survive the family?** On this Mac, yes (§ 6: 185 cases, four builds, 0 failed); Linux arm64,
  `as_4` and a Boost.Context switch are unrun, and whether an abort after the function ran is acceptable is Q3's.
- **Q6. What do `d-lane-sig4-2` and `-3` do to the columns?** Unfiled; filed before the seats read them, or named in
  the briefs as known reds of `90682b99d`.

## 6. The probe across the family

The `run` form over the probed runtime (`HEROES_RUNTIME` naming the copy; my tree's `runtime/` untouched), this Mac,
plain, the harness's own command, one filter at a time (`264-critic-scratch/fam-*.log`). **What it can see**: a case
expected to exit 0 must write nothing on stderr (`tests/harness/expectation.hero:234`), so the probe's line turns every
correct program it fires on red; a case expected to abort is judged by `contains` (`:242`), so a line there is unseen,
and those programs are refused anyway.

| filter | result |
|---|---|
| `fixedbugs-28` (2848, 2850, 2851, 2868, 2870 to 2873: 49 cases) | **49 passed, 0 failed** |
| `fixedbugs-29` (2913, 2918, 2924 and the rest of 29xx: 12 cases) | **12 passed, 0 failed** |
| `a-coroutine-that-yields` (2 cases) | **2 passed, 0 failed** |
| `a-watchdog` (2 cases, both refusals) | **2 passed, 0 failed** |
| `fixedbugs-2522` (25 cases, 12 of them a jump out of a handler then a callback that runs) | **25 passed, 0 failed** |
| `fixedbugs-27` (2702, 2705, 2706, 2707, 2745 and the rest of 27xx: 95 cases) | **95 passed, 0 failed** |

**185 cases, each at the four builds the form judges** (`-O0`, `-O2`, `--sanitize`, `--sanitize -O0`:
`tests/harness/suite_run.hero:239`, `:246`, `:256`), 18:19 to 18:47, 0 failed: the probe fired on no correct program
of the family on this Mac. **The positive control** (the probe is live inside the harness): held shape 1 copied into
my tree's `tests/golden/run/` as `zz-control-264` with an `.expected` of its correct output, run by the same command
with the probe, read `FAIL run/zz-control-264 at -O0 ... must exit 0 with nothing on stderr, and wrote: PROBE264: ...`
(`control-probe.log`); then removed (`git status --short` empty).

**Found by the control, beside**: without the probe, the same case passes `-O0` and fails at `--sanitize`, ASan
writing *"WARNING: ASan is ignoring requested __asan_handle_no_return ... False positive error reports may follow"*
(`control-base.log`, 1 run): the assembly restore is a switch the sanitizer is never told of (defect 2896's class).
So under (b) and under R-d a held shape's `--sanitize` build is not clean either way; under (a) it is refused before
the restore. The compiler-engineer's `--sanitize` columns should expect it.

**What this does and does not say about R-d**: it fires on the three held shapes that run (§ 2) and on no correct
program of 185 at four builds here; Linux arm64 (where `hero_sig_wrapper` returns, not `hero_rebind_tramp`) is unrun;
`as_4` is unrun; and it is a witness, not a refusal: the abort it would become comes after the function ran.

## What I ran and what I did not

Ran: the reads and `grep`s above, each named where it is used; `gh issue view` of 2919 and of 2705, 2850, 2851, 2868,
2872, 2702, 2918, 2896, 2924, 2755, 2848, 2901 (titles and states); `gh issue list` searches (open issues naming panel
262; none tracks R1's landing by the words `§ 13`, `handler sentence`, `R1`, `262` in M-rebel-library's titles, a
negative resting on those words); my worktree, the seed's compiler and stage 2; § 2's 48 runs (plain); § 6's 185
cases at four builds through the run form with the probe, and its control with and without it; the image's library
listing. Not run: anything in Linux arm64 but `ls`; § 2's eight at `-O2` or `--sanitize` outside the control; route
(a) itself; Q2 to Q4; x86-64 (no Rosetta here, F12). **Left for the second reading**: `.claude/worktrees/264-critic`
(clean, `heroes-next` at `sources 02bfc8a6246bf181`, its `build/` removed) and `264-critic-scratch/` (the probe's
runtime copy, `probe.diff`, the logs); no container (`docker ps -a --filter name=264-critic` empty).

Ended 18:50 (`date`).
