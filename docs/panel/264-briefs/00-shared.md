# Panel 264, shared brief: a handler a jump leaves for another stack, whose way back the runtime never saw

Written 2026-11-28 from 18:01 (`date`) by the coordinator, and **repaired from 18:51 on the completeness critic's first
reading** (`docs/panel/264-reports/critic-briefs.md`, findings F1 to F13 and questions Q1 to Q6), which found the first
version's central framing fact false: it said § 13 holds panel 262's R1, and `main` holds panel 257's sentence. Read the
critic's report whole after this brief; where the two differ, the report's commands settle it.

Convened on **the author's answer 6a, given in conversation on 2026-11-28 at about 17:50** to `/decide`'s question on
defect 2919, meant as: *convene now a sitting amending panel 262, with lane sig4's route (a) adopted provisionally as the
most robust, the ratification queued*. That answer named (a) on the coordinator's framing, which the critic falsified in
part (F1 to F4, F6): **the sitting adopts the most robust route its runs admit**, and its synthesis says how that route
stands to (a). Panel 262 is ratified (2026-11-27) and a record is not rewritten, so this is a sitting of its own number.
**Seats**: the compiler-engineer, the ffi-pragmatist, the spec-warden, the historian, and the completeness critic twice
(the briefs, done; the reports). **Not convened, said**: the llm-ergonomist's blind reading, a paid run the author has not
authorised for this sitting; the coordinator offers it with the synthesis, and the spec-warden judges the words meanwhile.

## The defect, in the finder's words

Issue 2919 (`gh issue view 2919 --repo heroes-lang/heroes`, a read; `blocking`): a signal handler of C's saves its own point
by code the runtime never sees (the program's own assembly, or a library's: Boost.Context's `jump_fcontext` is that class,
F11), jumps off its stack by `siglongjmp` into a coroutine or to the runner, the program's Heroes function is called there,
and the save then brings the handler back. The runtime judges the handler left, because the save points it counts are the
ones it sees; so a Heroes function runs while a handler is parked. Lane sig4's account and routes:
`.claude/worktrees/rebel-scratch/coord/closing/2919.md`; its four cases and its withdrawn witness:
`.claude/worktrees/lane-sig4-scratch/held-2919/` (read only; copy to run). **Their `.expected` files print the withdrawn
witness's words, which no runtime prints (F9): never judge a route by them. One of the four, the alternate-stack shape,
is refused already at `90682b99d` (F8). `as_4` (the save in a `malloc`'d buffer) is not among them: write it.**

## Which text, and what is at stake (F1 to F3)

- **`main`'s § 13 holds panel 257's sentence** (the paragraph opening *A callback is a **parameter***: *A callback called
  after C left a handler of C's by a jump no function of the C library makes (written in assembly, say), by a
  `swapcontext` away from it, by a jump or a `setcontext` onto a stack once given to `makecontext`, or by a jump that
  lands within it, may abort ...*). Under it, `as_0` and defect 2705's case (one program in two goldens, F10) are named
  already, its coroutine coming from `makecontext`; only `ck` is not.
- **Panel 262's R1 is ratified and not yet on any branch**: its adopted text is
  `docs/panel/262-reports/synthesis/spec-adopted.txt`, landing held in lane-land262's uncommitted step 215a until lane
  bpp-land lands. Under R1 all three shapes are covered (F2). **So the question is robustness, not a missing word**: does
  the runtime refuse a program that runs a Heroes function while a handler is parked, or let it run, and can letting it
  run crash or corrupt (Q3)?

## The routes, every one to be admitted or refused by a run

- **(a)**, lane sig4's: park every handler a jump made inside its frames leaves for another stack, anywhere but back into
  the call the signal interrupted, whatever save was seen. **Its cost is not three programs**: the `-runs` goldens of the
  defects whose shapes it reaches are 26 by name (F4's command), and **"back into the interrupted call" is judged today
  on one stack while at `90682b99d` a call spans two** (route (b'')'s runtime stack and C's): unless (a) follows the
  door's record across them, it parks shapes R1 calls an end (F6: a watchdog whose alarm lands in a callback and jumps
  back into C's loop; a jump back into a stack the runtime was never handed, such as Boost.Context's; any jump where
  `int_sp` reads 0).
- **(b)**: the runtime unchanged; the text names a save no function of the C library makes beside the jump it names.
- **R-d**, the critic's: **refuse at the return the runtime does see**. Every handler the runtime wraps returns through its
  wrapper, so a handler judged left that comes back by an unseen save returns there with its entry gone, and aborts. The
  critic's probe in a scratch runtime (`264-critic-scratch/`, `critic-briefs.md` § 3 and § 6): fired 3 of 3 on each of the
  three 2919 shapes that run, 0 of 9 on `ck`, `as_0` and 2918's jump back, 0 failed over 185 family cases at four builds on
  this Mac with a live control. Its cost: the abort comes **after** the Heroes function ran. Linux arm64, `as_4` and a
  Boost.Context switch unrun. **R-d with (a)**, (a) where the landing can be judged and R-d where it cannot, is a route too.
- **R-c**: key the park on what the signal interrupted, not on where the jump lands. Unrun.

**Ask, every seat: what would have to be true for a route nobody listed to exist** (CLAUDE.md § RUN IT).

## The questions the sitting answers (the critic's, assigned)

- **Q1** (the spec-warden): which text does 264 amend, R1 or 257's sentence, and in which order do 215a and the route
  land? Does any word of R1 move under each route?
- **Q2** (the compiler-engineer): does (a) keep R1's end-clause true across a door, on a stack the runtime never handed,
  where `int_sp` is 0, and on route A's simulation?
- **Q3** (the compiler-engineer, with the ffi-pragmatist on a real library): **can (b), today's runtime, be made to crash or
  corrupt?** A held shape driven by an interval timer, its alarm landing in C's `malloc`, in the runtime's allocator and in
  Heroes code mid-loop, the function allocating, the handler then brought back; plain and `--sanitize -O0`, N runs each,
  bounded in time and bytes. Robustness (design.md §1.12) decides between the routes only on this run.
- **Q4** (the compiler-engineer): under each route that refuses, is the thread refused at the next callback only or at
  every later one, and do the words claim a save the program never made (defects 2705 and 2872 were that)?
- **Q5** (the compiler-engineer and the ffi-pragmatist): does R-d hold in Linux arm64, on `as_4`, and on a Boost.Context
  switch?
- **Q6**: the comparison columns carry two open defects of `90682b99d`, drafted and not yet filed: `d-lane-sig4-2` (under
  `--sanitize`, `fixedbugs-2873-*` dies *starting fiber switch while in fiber switch*, 66 of 400 in Linux arm64; lane
  sigdoor repairs it) and `d-lane-sig4-3` (a `sigaction` watchdog jumping out of callbacks refused as a handler not seen
  to end, 20 of 20 in Linux arm64; lane sig5 repairs it), both in `.claude/worktrees/rebel-scratch/coord/issues/`. **Read
  them as known reds of the column**, never as a route's effect.

## The ground

- **The runtime the sitting judges is lane sig4's, `90682b99d`** (branch `lane-sig4`, unmerged): lane bpp-land's route
  (b'') for panel 263 merged at `cb269568a`, and sig4's repairs of defects 2896, 2918 and 2924. `main` (`795e472b8` or
  later) is the second column, the runtime a program gets today.
- **The sittings read**, by grep and never from memory: 255 (its R3 leaves a save the runtime never sees by design),
  257, 258, 262 (and its adopted text above), 263 (route (b''), unratified).
- **The code**: `runtime/parts/sigentries.c` (`hero_sig_back_into`, `hero_signal_mark_from`), `rebind_entries.c`,
  `siginstall.c`, `sigjump.c`'s module doc, `hero_stack_regs`'s arms, at `90682b99d`.
- **Tools on this machine**: Boost 1.92.0's Boost.Context is installed (`/opt/homebrew/include/boost/context`,
  `/opt/homebrew/lib/libboost_context.dylib`); Darwin x86-64 cannot run here (no Rosetta, F12).

## How every seat works

- **Your own copy**: `git worktree add --detach .claude/worktrees/264-<seat> 90682b99d` (and one at `main` if you need the
  second column), scratch `.claude/worktrees/264-<seat>-scratch/`; your own compiler built there from the seed, `clang -I
  runtime seed/heroes.c runtime/runtime.c -o heroes` then `./heroes build selfhost/main.hero -o heroes-next`; never the
  trunk's `./heroes`, never another seat's folder. Linux arm64 in `heroes-linux-arm64:latest`, one container named
  `264-<seat>`, removed when idle.
- **Write your report as you go**, `docs/panel/264-reports/<seat>.md`, ending with your verdict (`veto` with the run that
  makes it a refusal, or `no veto`), what you ran, and what you did not.
- **Every number and every negative sentence comes from a command you ran**, and says which; what you did not run is said
  unrun, in those words.
- **The machine is shared** with a full net gate (until about 21:00), lanes bpp-win, emitci, sigdoor and sig5 (8 CPUs):
  one heavy run at a time, every loop of many runs under `nice -n 19` (inside a container, `docker exec <name> nice -n 19
  ...`), no timing claimed as a measurement unless the machine was still.
- **Never**: a sub-agent; a paid run (a `claude -p` session, an API call but `heroes measure --refresh`'s count, a cloud
  run); a credential printed; a commit, push, merge or GitHub write; a download, `docker pull` or installation; a file
  outside the repository's root (no `/tmp`); `pkill` in any form; a wait loop that greps for its own command line; the
  Windows box; another lane's worktree. Remove your builds and container when done.
