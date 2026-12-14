# Panel 263: no route stops a callback overrunning a stack C allocated without a seat's veto standing, so none is adopted and the candidates go to the author; and a signal handler's switch inside the switch its signal interrupted aborts, said in § 13 once the stop's gap is repaired

**Resolution adopted: provisional — author ratification pending.** On the main question **no route is adopted**: no
route the sitting built or read lifts every seat's veto, and that is the sitting's finding (§ The sitting's finding),
with every candidate set out for the author, measured, and one ranked first. On the secondary question, step 199j's
stop, **R1 adopts the spec-warden's `spec-w5`**, landing once the stop's gap is repaired. Full panel: the
compiler-engineer, the ffi-pragmatist, the spec-warden, the historian, the completeness critic twice (on the briefs,
`critic-briefs.md`, then on the reports, `critic-reports.md`); the llm-ergonomist's blind reading registered only, its
paid run the author's to authorise (§ The blind reading). **Convened by the author** on 2026-11-27 at about 10:01, the
answer *1*, meant as: *a sitting of the soundness lane now, before the tag* (`00-shared.md`, its third paragraph), on the
defect lane sig-family-2 drafted beside step 199i (`.claude/worktrees/rebel-scratch/coord/issues/d-lane-sig-family-2-1.md`,
`blocking`, unfiled); **widened by the coordinator at about 10:33** to four seats and the critic, and the secondary
question added at about 10:45. Briefs: `docs/panel/263-briefs/` (written at `a246032bf`, repaired from the critic's first
reading 10:58 to 11:15 and re-based on `f9f42fcc4`); reports: `docs/panel/263-reports/`, each seat's programs under
`programs/<seat>/`, the critic's second reading's under `programs/critic/second/`.

**The ground.** The four seats wrote on `f9f42fcc4` (the building seats' stage 2 `sources 50e8403d5a885325`, the
warden's the same). The critic's second reading ran on `main` at **`de57f9129`**, which held **step 214a** (lane
unwinder, panel 258's R2; its stage 2 `sources 269336480bd6aa5e`), and on that tree with 214a reversed by hand (`sources
1985db22174b7688`). **`main` is now `1b7b73a0b`** (`git rev-parse main`, 17:21; committed 17:13:23), and **214a was taken
back out of it at `e0328b090`** (17:03:24, *"panel 258's R2 unwind made memory faults, its repair is not whole"*): `git
diff --stat de57f9129 1b7b73a0b -- runtime selfhost seed spec tests/harness` reads 24 files, +16 −1,169, the mirror of
214a's own `git diff --stat fc19e694c^ fc19e694c` (+1,169 −16), and `runtime/parts/unwind.c` is gone (`ls`). **So the
critic's *"214a reversed"* column is today's `main` under those paths**, and its `main` column is a tree that no longer
stands; where the two differ below, the reversed one is the one that holds. From the seats' base, `git diff --stat
f9f42fcc4 1b7b73a0b -- runtime selfhost spec tests/harness seed`: 16 files, +374 −13 (steps 199p, 212g, 212h and their
merges). **The spec did not move**: `git show 1b7b73a0b:spec/heroes-spec.md | shasum -a 256` reads `736b534c…efd3`, the
base's. **The synthesis ran nothing heavy**: the seed's compiler built from `1b7b73a0b`'s seed in
`.claude/worktrees/panel263-scratch/synth/` (`git archive 1b7b73a0b` of `seed`, `runtime`, `selfhost`, `tests/harness`,
`.github`, `spec`, `vendor`, `ROADMAP.md`, `CLAUDE.md` and `docs/roadmap`; `clang -I runtime seed/heroes.c
runtime/runtime.c -o heroes`, `real 15.12 user 14.78`, load about 6, `heroes 0.6.0`, `sources 1e1eb23a1927d35b`), used for
`heroes measure` of one text (R1) and for `issues.hero draft` of the drafts. **Every program outcome below is a seat's or
the critic's, cited, never the synthesis's.** One command of the synthesis wrote a `git diff`'s output to `/tmp/x`,
outside the repository's root, against its brief; it was removed at once (`rm -f /tmp/x`, then `ls`: no such file). No duration below is judged: the seats ran at loads of 29 to 93 on 8 cores,
and every cost is instructions retired on this Mac or a program's own clock in the container, as each seat says.

## The proposal, as put to the seats

`00-shared.md` § 1: a C library runs a coroutine on a stack it took from `malloc` and handed to `makecontext`, nothing of
no access below it; a Heroes function C calls back on it recurses past the stack's lowest byte; nothing faults there, and
the recursion writes on through whatever lies below as far as memory stays mapped, this thread's thread-local block first
on this Mac (the runtime's own words among them), then the allocator's region. Spec § 9 says *"running out of stack
aborts"* (panel 232's R4) and design.md §1.12 says a program *"must not corrupt memory"*: both false here. **Which
mechanism stops the recursion before the first byte below the stack, on every stack a callback can run on, at what cost
per callback and per call, and with what to lane unwinder's R2 and the signal guard of steps 199a to 199o?** Routes (a)
to (q) (`00-shared.md` § 4), each a question; and, added at about 10:45, **does step 199j's stop (`hero_signal_switch_begin`,
`sigguard.c:600-622`, issue 2871) owe a sentence of the spec?**

## What the sitting found before judging, and beside it

- **The defect at its widest is a right answer at exit 0.** `malloc.hero` at `-O0` returns the answer `thread.hero`
  gives at every `CO_N` from 1,600 to 30,000, having written about 44 KiB to **5.24 MiB** below its stack (the repair's
  sweep, `ground/f9f42fcc4/sweep-mac.txt`, the critic's first reading); at `-O2` 9,600 the same. At the default `n` the
  end is a fact of the build and the run: a hang, the false *"ran on a thread this program did not start"*, exit 138 with
  nothing said, or `stack exhausted` after the writes (`00-shared.md` § 2.1). Linux arm64 tells `malloc.hero` only
  because glibc gave the 256 KiB block a mapping of its own with nothing below it in those runs; one more mapping lands
  directly below (the ffi-pragmatist, 3 of 3, its § 16), and a 64 KiB block from the heap is written through the heap's
  earlier chunks, 23,484 bytes at exit 0 (the compiler-engineer, § 9).
- **`--sanitize` is no instrument of these writes**: exit 0 and the right answer where the canary counts up to 232,195
  bytes below (`00-shared.md` § 2.2). Every *0 bytes* below is a count: the compiler-engineer's counting canary, which
  also counts at the runtime's `raise` and `abort` (its § 1.1; the clerk's canary could not count a run a route stops).
- **The defect is C's own before it is Heroes'.** OpenSSL's default ASYNC fibre is **32,768 bytes from `malloc` with
  writable memory below it** on libcrypto 3.5.9 and 4.1.0 on this Mac, and a heap chunk on 3.5.7 in the image, read from
  the run (the ffi-pragmatist, § 1; the historian verified the source at the `openssl-4.1.0` tag, its § 7.1). A job in C
  alone recursing 1,000 deep returns right at exit 0 having changed 33,343 bytes below the fibre (4.1.0); a Heroes job
  at `-O2` `CO_N` 20,000 returns right at exit 0 having changed **243,318** (§ 3); on Linux the same job a few KiB past
  dies **exit 135, nothing said** (§ 16). CPython 3.13 to 3.15, embedded on a 256 KiB `malloc`'d coroutine, dies 139 or
  138 with nothing said (§ 5).
- **A stack in the image's own data** (shape A) hangs this Mac and dies 139 on Linux, nothing said; below it lie the
  process-wide words, the handlers the guard chains to (`hero_stack_prev_bus`, `_segv`, 4,272 and 4,288 bytes below)
  and the stop's latch `hero_signal_stopping` (220,528 below) (`00-shared.md` § 2.5).
- **The false thread message is the guard reading its own return address** (the compiler-engineer, § 4 (i), lldb
  watchpoints): `hero_thread_is_home`, 49,111 bytes below `lo`, is first written by `hero_thread_guard`'s own prologue
  (`stp x29, x30`), its byte being byte 1 of the saved return address, `0x23`; the guard then compares it with 1 and
  refuses. **The hang is two signals in the runtime's trampoline**: the run-out's `SIGBUS` enters `hero_rebind_tramp`
  for `hero_stack_handler`, `hero_rebind_relived` (`rebind_entries.c:722`) faults on the overwritten record, and the
  `SIGSEGV` enters the trampoline nested (`-O0`, `lldb/tramp-static-O0.txt`); at `-O2` lldb's `continue` never returned.
  Both are drafted apart (§ Found beside).
- **Under this defect step 199j's stop neither fires nor holds**: with the record `hero_signal_stack` written and the
  guard's word not (`CO_N` 9,680 to 9,720 at `-O2`), a handler's switch hangs (124, 3 runs) or dies 138 (3 runs), nothing
  said (the compiler-engineer, § 5): **the stop's honesty rests on words this defect writes.**
- **The compiler hands C a function** (`hero_thread_spawn_sized`, `selfhost/main.hero:88`), so it opens the callback
  question, `callback_guard.hero:28-30`'s *"the compiler itself ... guards nobody"* is stale, and eleven examples declare
  `hero_thread_spawn` (the compiler-engineer, §§ 7, 10). **A switching route's spawn doors must not switch, and that is a
  spec fact** (the critic, § 2): the compiler with its four thunks switched refuses `check` of a one-line sum of 600
  terms, where it checks 13,000 unswitched, so § 9's *"A source nested up to 2,000 deep compiles on every platform"*
  (`:340-341`) is false of it; a spawned body 1,000,000 deep is refused on both platforms switched and runs exempt.
- **Panel 262's verdict says *"`so` by step 199i"*, and that is true of half of `so`** (the spec-warden, its first
  finding): 262's `so` was a 256 KiB stack *"from `malloc` or `mmap` with a guard page"*; 199i's four goldens are all on
  the guarded `mmap` header, and the `malloc` half is this defect, open. 262's R2(a) and the compiler-engineer's 262 veto
  name `so` (§ For the coordinator).
- **214a's walk and stop compare addresses by order** (`unwind.c:342-361`, `:398`, read by the critic at `de57f9129`)
  though its head says a frame is told by its own pointer (`:60-61`); across a switch where C's stack lies below the
  runtime's, its stop releases nothing (§ The candidates, (b')). 214a has since left `main`.
- **(i) is not a route, (p) and (d) are none, (j) is unavailable**: the page below a `malloc`'d block was never free on
  this Mac, 30 of 30 at every size from 16 KiB to 8 MiB, and readable on Linux 30 of 30 (the ffi-pragmatist, §§ 7, 16);
  lldb sets four 8-byte write watchpoints on this Mac and refuses the fifth (the compiler-engineer, § 8); no arrangement
  of `sigaltstack` raises a signal at an ordinary store (the ffi-pragmatist, § 9, read); both arm64 clangs emit no
  `__morestack` (`00-shared.md` § 3.8; GCC's page says x86 GNU/Linux only, the historian § 4.1).
- **Panel 104's ground for refusing a check per call has nothing to forbid today**: the base keeps `down` a call at
  `-O2` (`bl _h_costrec_down`, held by the overflow check after it and `-fno-optimize-sibling-calls`); what a check does
  instead is **double a small function's frame on both platforms** (16 to 32 bytes; the compiler-engineer, §§ 3, 11).
- **The precedents the historian verified** (each with its URL and day in `historian.md`): **cgo** runs the callback's Go
  code on a goroutine stack the runtime owns and a Go call into C on the system stack, `g0`; its thunk's frames stay on
  the C stack under a bound of their own, an assumed 32 KiB below `SP` (§§ 1.1, 1.6); caching a C thread's stack bounds
  broke on a C coroutine library in Go 1.21 (issue 62440), and refreshing them at every callback cost up to 96 µs a
  callback until CL 600296 (issue 68587). **OCaml 5** runs callbacks on a heap fibre checked at each function's entry,
  every external call on the system stack, and later callbacks on the current fibre (§ 6.7). **CPython 3.14** checks
  nothing off its known stack (§ 6.4); **HotSpot** places its guard zones inside an attached native thread's stack (§ 6.5).
  No precedent was found of (f), of (h), or of a runtime wrapping a foreign library's `free` (§ 10). **The historian's
  fetch tool cached the arXiv PDF of the OCaml paper outside the repository's root** (its report's head; it read the HTML
  instead): the author is owed that sentence (CLAUDE.md § Hard stops), and the file is the coordinator's to remove.
- **Step 199j's stop as it stands**: its seven cases pass at four builds each on both platforms (the compiler-engineer and
  the ffi-pragmatist at `f9f42fcc4`; the critic on this Mac at `de57f9129`); the four Linux switch-family cases its commit
  body calls red on its base **are not red in `fixedbugs-27` and `fixedbugs-28` at `f9f42fcc4`** (134 passed, 0 failed,
  the compiler-engineer, § 9), so they stay unnamed, and the ffi-pragmatist did not run them (its § 10).

## Verdicts

| judge | verdict | section | cost named | prediction | condition |
|---|---|---|---|---|---|
| compiler-engineer | **veto (c1)** on soundness (`helper.hero`: 57,921 bytes below at exit 0 on this Mac at `-O2`, 43,441 on Linux); **object** to (c2) (*"sound for Heroes frames; not the most robust route"*), (c3), (e), (n); **approve (b) with seven conditions**; (p), (k), (m) ruled out; (l) and (q) owed beside (c2), not beside (b); **199j's stop approved as it stands, a sentence of § 13 owed** | design.md §1.12, §4.17 | (c2): `selfhost` +93 −16, runtime +81, +17 instructions a callback (+10.1%), +5 to +20 a call (+41% to +161%); (b): runtime 98 lines, the thunk about 30, +284 a callback (+168%), 0 a call | (c1): a nonzero count on `helper.hero` at `-O2` n 10,000 on both platforms; (c2): `dshape.hero` at `-O0` n 4,000 above 40,000 bytes on both; (b): 0 bytes everywhere at its landing; 2871: 7 passed | (b)'s seven, each a run at the landing, any one red turning it to (c2) with (l) and (q) |
| ffi-pragmatist | **veto (a1) to (a4), (f), (g), (h)**, and **(b) as stated** (`csh.hero`: right today, `task stack overflow` 134 under (b)); **approve (c2) with (n), conditioned**; **(o) approved as a binding's practice**, not the runtime's route; (i) not a route; (d) none; **199j's stop: a sentence owed** | design.md §1.12 (*"any C library must be bindable"*), §1.11, §4.19 | (b): +4.4 to +8.2 ns a callback against today's 12; (g)'s probe 1.5 to 2.9 µs a callback | libco in shared-stack mode, its coroutine yielding inside a callback, right today and aborting or crashing under (b); under (c2) `csh.hero` right and `ofib.hero` `CO_N` 20,000 told with 0 bytes below | **(b) rebuilt with every C call from a callback made on the C stack it was entered on, run on `csh.hero` and the unbounded alternation**; (c2)'s three: a two-sided check, a reserve holding the deepest C between two entries (16 KiB here, 20 KiB on Linux), a stack no wrapper saw stated in § 9 |
| spec-warden | **approve (b) with `spec-w1`**; object to (a), (a4), (c), (e), (n), (h) alone (each needs w2, (h) w6), to (l), (q), (m) alone (only w3 is true), to (f) (w4); **veto any route that leaves a callback's stack unguarded with § 9 unmoved**; **no sentence for 199j's stop** | design.md §1.6, §1.2, §1.12; `spec-shape.md` § Where a rule lives | w1 **+10 real** (13,849 → 13,859, counted 2026-11-27), +6 vendored; every other text a lower bound, vendored only (w1b +20, w2 +25, w3 +33, w7 +34, w4 +39, w6 +48, w5 +52) | w1 lands at +10 ± 4 real; with (b), `malloc.hero` and the canary 0 bytes on both platforms | (b)'s thunk writing only a bounded frame before its switch; shape C broken by (b) turns its approval into an objection unless w7 lands or the route leaves such stacks alone; a correct program 199j's stop refuses makes w5 owed |
| historian (advisory) | **approve (b) with (c) together** as the route history took where a runtime is entered from C; object to (k) and (j) as the whole of any resolution | precedent | none | none | a runtime that stops such a recursion on a C library's `malloc`'d stack with no stack of its own and no protection in C's memory; HotSpot's or Rust's guard shown breaking on memory C later freed; a shipped precedent of (h) or (a4) |

The completeness critic gives no verdict. Its second reading built the route the coordinator asked of it, **(b')** (the
callback's frames on a runtime stack, every bound call it makes back on C's stack), ran it with (e) at the thunk, ran the
spawn doors, the unwinder across a switch and step 199j's stop on both platforms, and held the four reports against each
other (`critic-reports.md`, its ten items under *What the synthesis must settle*).

## The sitting's finding: no route lifts every veto

**Three ways exist to stop a write before the first byte below a stack C allocated with nothing of no access below it,
and each one is a seat's veto, measured.**

1. **A page of no access inside memory C owns**, (a1) to (a4): correct C faults in it, on both platforms, whenever C
   goes on owning its block after the coroutine ends (`pool`, `paint`, `carved`, `static` fault, `read` gets `EFAULT` on
   this Mac and a short read of 4,080 of 262,144 bytes on Linux, (a4) repairing only the three that pass through the
   allocator; `ra.c`, the ffi-pragmatist's § 2); in the runtime on Linux, 4 of the tree's correct `run` goldens go from
   exit 0 to 139 and 3 told ends go silent (`a1-count-linux.txt`); a page is 16 KiB here, half of OpenSSL's 32 KiB
   fibre, and a correct job using 15 to 26 KiB of it faults under (a2), 3 of 3 on both releases (§ 6). **The
   ffi-pragmatist's veto.**
2. **Every frame a callback makes moved off C's stack, its C calls included**, (b): 0 bytes below C's stack in every
   shape anyone ran; but **C that measures or copies its own stack from the stack pointer then runs on a stack that is
   not its block**: `csh.hero` (a shared-stack coroutine library modelled on libco's shared mode, and libtask's
   `needstack`) is right 3 of 3 at both levels today and ends `task stack overflow`, 134, 3 of 3 under (b), on both
   platforms (the ffi-pragmatist, §§ 5, 16; re-run by the critic, its § 1.1); in C alone the copy computes a 500 GB
   (this Mac) or 263 KB (Linux) stack and dies 139 or 138. **The ffi-pragmatist's veto**, on §1.12's *"any C library
   must be bindable"*.
3. **C's calls left on C's stack**, every other route: C's stack has no guard, so the frames on it can cross its bottom.
   **Shape D**, C's own recursion under a callback, writes 81,424 bytes below at exit 0 on the base, 81,432 under (c2),
   81,530 under (b') at `-O0` n 4,000 on this Mac (42,056 on Linux): the same writes whatever the route. **The
   alternation**, Heroes → C → Heroes …, is where the route itself counts: (b') puts the runtime's frames on C's stack
   at each level, **about 274 bytes a level against the base's 64** at `-O2`, and writes **258,243 bytes below at exit 0
   at `-O2` n 2,000 where the base writes 0**, both platforms (the critic, § 1.4 A). The only stop short of 1 or 2 is a
   **check with a reserve**, which refuses what fits in the reserve: (b')+(e) refuses the alternation at `-O2` n 1,000 to
   3,000, which the base runs right with 0 bytes below (§ 1.4 B); the check (c2) puts at each entry refuses a 16 KiB
   stack's last 4 KiB and a 256 KiB `-O0` recursion of 1,200 whose frames it grew (run under (c1)'s set, the same check)
   and, under (c2) itself, **a correct recursion 300,000 deep on `main`'s own stack**, by the frame's doubling (the
   compiler-engineer, §§ 1.2, 3.1). And nothing at all stops C's own recursion
   (shape D) but 1 or 2. **§ 9 then says either what is false (the spec-warden's veto) or that a program may write over
   memory it does not own, which design.md §1.12 refuses** (the warden's objection to w2 and w3).

So **each candidate's failure is the price of the horn it took, and every horn holds a seat's veto or the class a veto
names**: the critic's *"No route measured here is 0 bytes in all four of the canary, shape D, the alternation and `csh`
without refusing a program the base runs"* (its § 8), held to every run above. **No route is adopted.** The defect stays
what its draft says, `blocking`, and by `.claude/rules/verification.md` § Bounded discovery the milestone's tag waits for
it: this sitting answers the author's *before the tag* with the choice, not with a route.

**Each seat's veto against each candidate**, as cast and as its class reads on the runs (a veto cast by a seat is
**bold**; a class held to a run the seat did not see is marked so):

| candidate | ffi-pragmatist | compiler-engineer | spec-warden |
|---|---|---|---|
| (b) | **stands** (`csh.hero`) | approves, seven conditions owed | approved with w1; `csh` is the shape C its condition named, which turns its approval into an objection unless w7 lands |
| (b') | its ground gone (`csh` right); its own condition's second half, the alternation, **fails**, in its class (bytes below a stack in a binding the route claims) | its veto's class: bytes below a stack in a shape the route claims (the alternation, worse than the base) | its veto's class: a callback's stack unguarded with § 9 unmoved; its approval of (b) rested on C's frames on the runtime's stack, which (b') reverses |
| (b')+(e) | its class: a correct program refused (the alternation at n 1,000 to 3,000), a run the seat did not see | shape D left; a false message at D's n 6,000 (§4.17) | § 9 needs w2 for a stack no wrapper saw |
| (c2) | approves; its condition (2), a reserve of 16 KiB here and 20 KiB on Linux, on OpenSSL's 32 KiB fibre refuses a job using more than 12 to 16 KiB, the ground of its own (a2) veto (an inference from `cdepth.c`'s and `ofib`'s sizes, unrun as a (c2) run); and the 300,000-deep refusal, a run its C model could not see | objects: not the most robust (shape D, a stack no wrapper saw, the frame's doubling) | **veto with § 9 unmoved**; with w2 and a word for C called from a callback, an objection (§1.12) |

## The candidates, for the author (measured; *unrun* where it is)

Each row: what it closes, what it leaves, what it refuses, what it costs, and what it owes, with whether anybody ran it.
Costs are against the base the seat measured (`f9f42fcc4`'s, or the critic's `main` with 214a, whose per-callback base
was 9 instructions, 5.4%, above today's; § The ground).

**(b), every frame of a callback on a stack the runtime owns, its C calls included** (the compiler-engineer's prototype,
`rt-b/parts/cbstack.c`; the critic's re-build on `main`).
- *Closes*: the canary (kinds 4 and 6, 16 KiB to 1 MiB, `CO_N` to 10,000,000), `helper.hero`, the heap stack, shape A,
  **shape D** and **the alternation**, both platforms, both levels, plain and `--sanitize`: **0 bytes below, every
  counted run** (the compiler-engineer, §§ 2, 6, 9: 35 counted runs on Linux; the critic, §§ 1.2, 1.4; the
  ffi-pragmatist's `cbs.c`, § 4); a recursion that fits 8 MiB now **returns the right answer** where the base wrote
  (`-O2` n 9,000 to 100,000). A stack no wrapper saw is closed by construction (read: (b) needs to have seen no stack;
  unrun on a real one, boost.context or libco's own switch).
- *Leaves*: the thunk's question and its own frames on C's stack, at most 768 bytes (this Mac) and 512 (Linux), measured.
- *Refuses*: **C that measures or copies its own stack from the stack pointer inside a callback** (`csh.hero`, both
  platforms; the veto); a conservative collector scanning its thread's stack from a callback would scan the wrong range:
  **an inference, unrun**; a layout where the runtime's stack lies just below C's block would make a copy-stack
  library's extent plausible and its restore a write over what lies between: **an inference, unrun** (every measured
  run was loud: the library's own abort, or a crash).
- *Costs*: **+133 (the critic, `main`) to +284 (the compiler-engineer) instructions a callback**, +75% to +168%
  `cost_cb -O2`, +68% to +151% `qsort`; Linux +5.6 ns a callback (the critic's prototype), +194% to +206% `cost_cb`
  (the compiler-engineer's, its scan of 16 slots), +4.4 ns (the ffi-pragmatist's C model); **0 a call** (+0.06%); runtime 98 lines and a thunk of about 30, the x86-64 trampoline about 25 more (unwritten).
- *Holds*: one runtime stack per callback suspended or abandoned (100 held for 100 paused, 0 once resumed; 100 on a jump
  the hook is not told of, 0 when it is; the ffi-pragmatist, § 4); Linux's `vm.max_map_count` 262,144 in the image
  bounds them near 131,000 (the compiler-engineer). **`spec-w1` is owed** (+10 real, measured), and w7 if `csh`'s class
  is to be said (+34 vendored, a lower bound).
- *Owes* (the compiler-engineer's seven conditions; whether run): (1) **the spawn doors do not switch**: run by the critic
  (§ 2): switched, the compiler refuses a 600-term sum and § 9's 2,000 is false; exempt, it runs; (2) **CFI on every
  switch and R2's stop by the frame's identity**: run in `fu.c` (3 of 3 slots only with both, 0 of 3 by address where
  C's stack lies below the runtime's, both platforms); 214a as landed stopped by address and has left `main`, and lane
  unwinder's 214b and 214c (`git log lane-unwinder`, subjects only) are unread by the synthesis; (3) **`fixedbugs-26`,
  `-27`, `-28` (175 cases) on (b)'s runtime at four levels, both platforms: unrun by anyone** (it needs a compiler
  emitting (b)'s thunks); (4) a jump out releases its stack: run (the ffi-pragmatist's hook, 0 held); (5) **ASan's fibre
  annotations**: run: no false report unannotated but on a jump out (this Mac `CHECK failed`, 134), and annotated, a
  false `stack-buffer-overflow` on that jump (this Mac), so the jump hook owes the annotation's end; unwritten; (6) the
  bound on held stacks and its sentence: w1 priced, the count of suspended callbacks a correct program reaches unrun; (7)
  the per-callback cost brought under the prototype's: two prototypes, +133 and +284; a landing's unbuilt. **Windows**:
  a trampoline whose unwind data (`.pdata`/`.xdata`) describes the switch and the thread information block's stack
  limits moved at it, **recalled, not read** (the historian verifies `CreateFiber`'s stack and `PAGE_GUARD`, not
  `__chkstk` or SEH's unwind data; the critic, § 5).

**(b'), the callback's frames on a runtime stack, every bound call it makes back on C's stack** (the critic's,
`cbstack2.c`, `bprime.py`).
- *Closes*: **`csh.hero` right**, 3 of 3 each level, both platforms, with and without 214a (§ 1.1); the canary kinds 4
  and 6 and `helper.hero`, 0 bytes, both platforms (§ 1.2).
- *Leaves*: **shape D, the base's** (81,530 bytes at exit 0 here at `-O0` n 4,000, 81,522 with 214a reversed; 42,056 on
  Linux); **the alternation worse than the base**: this Mac `-O2` n 1,000 10,043 and n 2,000 **258,243 bytes below at
  exit 0** (base 0 and 0; with 214a reversed 10,043 and 258,242), `-O0` n 1,000 195,623 (base 61,920); Linux `-O2` n 1,000
  23,324 (base 0) and n 2,000 to 10,000 **139, nothing said**; its told ends the false handler messages of an overwritten
  record. About three quarters of its 274 bytes a level are the runtime's own frames (the thunk, the question,
  `hero_callback_run`, two switch records, the call's wrapper).
- *Refuses*: one runtime stack per nested level: the prototype's cap of 65,536 hit at the alternation's n 100,000 on
  Linux; **under w1's bound by mapped bytes, 128 levels of 8 MiB**, where the base runs the alternation to 3,000.
- *Costs*: +133 instructions a callback (+75.1%), and **+106 a C call made inside a callback (+71.5% `ccost -O2`), +40 for
  every bound call outside one** (the door alone +27.3%); Linux +6.9 ns a callback, +7.4 ns a C call, +2.8 ns the door.
- *Owes*: (b)'s (1), (2), (3), (5); and across a switch, with C's stack below the runtime's (a static array), **214a's
  unwind released nothing, 11,000 blocks live at exit on both platforms** (the critic, § 3; drafted, § Found beside).

**(b')+(e), the same with a probe at the thunk against a reserve on a known range** (the critic's `rt/main-bpe`).
- *Closes*: the alternation, **0 bytes, told** (*"stack exhausted: C called back a function of this program with less
  than its reserve left on C's stack"*), both platforms; `csh.hero` right.
- *Leaves*: shape D at n 4,000, 81,555 bytes at exit 0; at n 6,000 **a false message**, *"a null pointer was read
  through, at offset 0x4e6, called from `hero_callback_step`"*, after 112,298 and 114,639 bytes (this Mac), 90,048 (Linux).
- *Refuses*: **the alternation at `-O2` n 1,000 to 3,000, which the base runs right with 0 bytes below**, because (b')
  takes four times the base's C stack a level; what a landing's thunk can shrink to is unbuilt.

**(c2), a check of the stack pointer at each entry of every function a callback reaches, against a window kept per
thread** (the compiler-engineer's, built in the compiler: `heroes-c2`, `sources 3b93a6590f98b9d9`; `selfhost-c2.diff`).
- *Closes*: every shape whose writers are the program's own frames, on every stack the runtime saw made: `malloc`,
  `guarded`, `bare`, `thread`, **shape A**, the canary kinds 4 and 6 at 16 KiB to 1 MiB, `helper.hero`'s helper, by `CO_N`,
  both levels, plain and `--sanitize`, **both platforms: 0 bytes, told** (§§ 1.2, 1.5, 9); a 64 KiB heap stack on Linux
  (§ 9). Nothing C sees moves (the ffi-pragmatist's `cbs.c deepc`, a model).
- *Leaves*: **shape D, the base's** (81,432 bytes here, 41,957 on Linux); **every stack no wrapper saw** (the window
  goes wide there: the defect whole on boost.context's `fcontext`, libco's `coctx_swap`, hand assembly; read); the window
  word is a `_Thread_local`, in the block C's frames reach in shape D, so a later check may pass falsely (**an
  inference, unrun**); the alternation under (c2): **unrun** (its entries are checked, so told is the prediction).
- *Refuses*: **correct programs the base runs**: a recursion 300,000 to 500,000 deep on `main`'s own stack (this Mac,
  `-O2`: the check doubles `down`'s frame, 16 to 32 bytes; Linux's frame grows the same, read in the disassembly, its
  refusal unrun); a 16 KiB stack's last quarter (`-O2` n 500); `-O0` recursions whose frame the check grows (192 to 224
  bytes); on OpenSSL's fibre, the reserve condition (2) above (an inference).
- *Costs*: **+17 instructions a callback (+10.1% `cost_cb`, +9.0% `qsort`), +5 a call of a small function (+41%), +20 a
  call of panel 104's recursion (+161%)**; Linux +6.2% and +4.9% a callback, per call within the clock's noise; the
  parallel examples +3.2% (`nqueens`) and +13.2% (`mandelbrot`); **the compiler's own C moves** (7,782 functions checked,
  its binary +9.4%), and it is not slowed: `check selfhost/main.hero` 13% and the warm build 16% fewer instructions
  retired, a side effect of how clang lays out a large `-O0` frame (§§ 12, 13); 44 examples byte-identical but the
  `hero_program_sources` line, 12 programs moved (the compiler and the 11 that declare `hero_thread_spawn`).
- *Owes*: (l) and (q), the runtime's words out of the recursion's reach, for the honesty of what C's frames still write
  (read, not built: 225 `_Thread_local` words in 49 files); a § 9 sentence for C's frames and for a stack no wrapper saw
  (w2 with a word for C called from a callback: unwritten, uncounted; w2 alone +25 vendored); the switch wrappers' reset
  of a wide window (about 4 lines, unwritten).

**Routes no seat would adopt alone**: (c1) (vetoed), (c3) (nothing (c2) does not), (e) and (n) alone ((c)'s holes),
(f) (26 of the 55 `run` goldens that run today red, carved stacks among them; vetoed), (g) ((b) on (f)'s set, and its
probe 1.5 to 2.9 µs a callback, 0.6 to 1.3 on Linux; vetoed), (h) (`csh` and `needstack` break for every coroutine;
vetoed), (i), (j), (k), (m), (p), (d) (above), (l) and (q) alone (they change the words, never the writes).

**(o), the runtime's guarded allocator handed through a library's own door**, is **approved as a binding's practice,
not as the runtime's route** (the ffi-pragmatist): OpenSSL's `ASYNC_set_mem_functions` with 256 KiB `mmap`ed over a page
of no access turns the job's exit 0 with 243,318 bytes below into `panic: stack exhausted` at every size, every build,
both platforms (§§ 3, 16). No binding of Rebel's library calls `ASYNC_start_job` or `ASYNC_set_mem_functions` today
(`grep -rln` over `rebel/library`, empty), so it binds nothing yet; it is recorded for the binding that will.

**The route nobody built, and what would have to be true for it to lift every veto, (b'')**: the program's frames on a
guarded runtime stack (b), every C call on the C stack the callback was entered on (b'), **the switch made before the
thunk's question and a nested entry continuing on the runtime stack it came from**, as OCaml 5's verified fibre does, so
the runtime's frames on C's stack a level fall towards the base's, and (e) on a known range with a reserve that holds
those frames alone. **It is unbuilt**, and the critic names its hard case: `csh.hero`'s two coroutines share one C
block and their callbacks interleave on the runtime's side, so one runtime stack a thread corrupts the one suspended
below; a runtime stack a C context the wrappers saw, falling back to one a level on a switch they did not see, is the
shape that would have to hold. What it would leave: shape D, C's own frames on C's own stack, the writes C alone makes,
which § 9 would have to say are C's (the warden's own reading under (b): *"What C's own frames do on a stack of C's is
C's, as any C overrun is"*); what it would refuse: what fits in its reserve, the class (b')+(e) met, narrowed by as much
as its frames shrink. **Whether it lifts every veto is a question for its build**, not a premise.

### The route ranked first, and why

**(b) is ranked first, and it is not adopted: the ffi-pragmatist's veto stands.** The reason is rank 3 of CLAUDE.md
§ Precedence read on the runs: (b) is the only candidate measured at **0 bytes below every stack in every shape anyone
ran**, shape D and the alternation included, both platforms, both levels, plain and sanitized; it makes § 9's
*"running out of stack aborts"* true for every frame the program makes with no sentence telling a reader a program may
write over memory it does not own (w1 alone, +10 real, measured); its per-call cost is 0; and **every failure measured
under it is loud** (a library's own abort, or a crash), where (b') writes at exit 0 where the base did not and (c2)
leaves the defect whole on every stack no wrapper saw. **The strongest case against the ranking is history's**: both
verified precedents of a runtime entered from C, cgo and OCaml 5, run C's calls on the system stack, which is (b')'s
shape, and (b)'s veto is §1.12's own second clause, *"any C library must be bindable"*. **The recommendation is
therefore a build, not a ratification**: before any route is chosen, build (b'') and run it on the critic's four shapes
(the canary, shape D, the alternation, `csh.hero`) and on the 175 cases of (b)'s condition (3), on both platforms; if
it holds `csh` right and the alternation no worse than the base, it lifts the veto (b) cannot, and it ranks above (b);
if it does not, the author chooses between (b) with its veto standing and the conservative resolution below.
Second: (c2) with (l), (q) and its § 9 sentence (it breaks no program C sees and writes nothing the base did not, and
leaves the defect on every unseen stack). Last: (b') (silent writes the base does not make).

## The secondary question: step 199j's stop

**R1, the sentence** (`spec-w5.txt`, the spec-warden's), in § 13 after the handler sentence on `main` (`:438`), or after
panel 258's stop clause in panel 262's adopted text once lane land262 lands it:

> Where a signal handler of C's interrupted a `swapcontext` or `setcontext` before it loaded its target, a switch the
> handler makes naming either context of that one aborts the program before it switches, saying so, where this runtime
> saw both.

**Why a sentence, against the warden's *none*.** By the letter the warden is right: no sentence is falsified, and no
section lists every abort (`spec-shape.md` § Where a rule lives). **By a reader, the trigger, the moment and the words are
each predicted wrong without it** (the critic, its § 4 and item 6): the four refused 2871 cases end 134 inside the
handler's switch **before any callback**, printing no `answer ran for` and neither set of words § 13's handler sentence
names; and **`gt.hero` mode 0 has no callback at all** (the ffi-pragmatist's preemptive scheduler, a handler switching
threads by `swapcontext`): Heroes ends 134 in the stop's words 10 of 10 at each level on this Mac and at `-O2` on Linux,
where C alone dies 133, 138, 139 or hangs, and a reader who finds *"No function of the program is a signal handler"*
predicts it dies as C does. **The warden's own registered row says so** (*"≤ 2 name a switch inside a switch as the cause
(no sentence states it)"*). The compiler-engineer and the ffi-pragmatist each found a sentence owed. The warden reads
panel 258's stop, the shape R1 takes, as the contrast (it guards the runtime's state, this one C's own race, which C
alone dies of); the synthesis reads the reader's prediction as what decides, and without a sentence the reader predicts
this abort wrong, whoever's race it guards.
**It refuses no correct program measured**: the critic's mode 4 (each thread's first context made with `SIGALRM`
blocked, and unblocked once it runs) switches from the handler about 39,400 to 39,980 times in 2 s on this Mac and
about 39,900 on Linux, 0 checks failed, 10 of 10 at each level, Heroes and C alone; **the ffi-pragmatist's mode 3 never
preempted** (*"switched from the handler 0"*, every run), so its *"40 of 40"* is not that evidence. The windows the
compiler-engineer read lie inside the program's own call of `swapcontext` or `setcontext`, none of which is on Linux's
async-signal-safe list (the historian, § 8.2, verified for `signal-safety(7)`; POSIX 2008's own page unread).

**Corrected 2026-12-11** (task 3018, by the author's answer *5a* of that day, with no sitting): *it refuses no
correct program measured* counted the critic's mode 4 as a correct program. This sitting's blind reading found it
ending at `gt_run`'s return in about one run in four on push 6's tree (`624d49c24`, at `-O0` 8 of 33 runs aborted:
the task's count, not re-run here), its handlers leaving by `swapcontext` and two of them never resumed, the abort
saying the handler *had not been seen to switch back or to end*. Spec § 13 (line 438 of `spec/heroes-spec.md` at
`559637217`, its words quoted below entered at `ec8af32bf`, 2026-11-29, by `git log -S`, an ancestor of `624d49c24`
and changed by no commit since) lets a handler of C's end only by returning or by a
`longjmp`, `siglongjmp` or `_longjmp` back into the call its signal interrupted; one C leaves by a `swapcontext` has
not ended, *"and so may a call of C's returning into the program on that thread before the handler ends, as it
returns"* abort, saying so. **So mode 4 is no program § 13 promises**, its aborts are the stop § 13 names, and it is
evidence neither for nor against R1: the sentence above holds of the correct programs measured, mode 4 not being one
of them. Unrun, by the same answer: the rate per build on `de57f9129` and today's tree, the bisect between them, and
runs keeping the output of step 199j's two sanitised stops.

**R2, the sentence lands once its gap is repaired.** *"aborts ... saying so"* is a promise, and **on Linux arm64 at
`-O0` one run of `gt.hero` mode 0 in ten ended `exit 135` (Bus error) with nothing said** (the critic, `linux2-runs.txt`,
on `de57f9129`, which held 214a: whether it happens on today's `main` is unrun, and where the signal landed in that run
is unread). So R1 lands only at a commit where that gap is repaired and `gt.hero` mode 0 re-runs in the stop's words at
each level on both arm64 platforms at a rate that would show one in ten (`d-p263-switch-stop-gap`, § Found beside). If
its repair is refused as a cost of what the runtime can see (a window inside libc's own switch, say: an inference), the
sentence lands with *"may abort"* for *"aborts"*, by a decision the author reads, as panel 262's R2 withdrew a clause.

**R3, its price and instrument.** **+52 and +52 vendored** (claude-legacy 10,374 to 10,426, cl100k_base 10,563 to
10,615), the warden's, **re-run by the synthesis on `main`'s spec** (`736b534c…`; `spec-w5.diff` applied to a copy in
`synth/m/`, `heroes measure` of both: the same four numbers), a lower bound; real unmeasured (the warden's one request
priced w1 alone, its answer here being *none*), re-counted at the landing, after land262's R1 on the same line 438. **Its
instrument** (the warden, item 4): none reads these words today (`spec_refusals.hero` reads `hero_signal_refuse`'s arms,
and the stop is no arm of it); the landing owes a check pairing the sentence's *"before it switches"* with the stop's
*"so the program stops here, before the switch"* (`sigguard.c:615`), as `spec_refusals.hero` pairs `CLAIMS` with the
arms, and the four refused 2871 goldens stand as its cases; then the `spec` suite, the net's own tests, the four pins
and the ledger's row, and **the site's build: `spec/heroes-spec.md` is in `deploy-site.yml`'s `paths:`, so the push that
carries R1 publishes the site and is asked of the author** (CLAUDE.md § Hard stops). **PARKED** is panel 262's R1's
first sentence's, not this sitting's (`00-shared.md` § 3.9).

## The resolution, item by item

- **R1 to R3**: step 199j's sentence, above.
- **R4, no route for the main question** (§ The sitting's finding); the defect `d-lane-sig-family-2-1` stays `blocking`,
  its draft to be filed by the coordinator as it stands, this sitting's file cited in its next comment.
- **R5, what any route owes, whichever the author chooses**: the counting canary's count, never `--sanitize`'s silence,
  as the golden's judge (`run` goldens `fixedbugs-<n>-*` per claimed shape, annotated in their sources, `malloc.hero`
  sized to return among them); the emitted C of a program with no callback `extern` byte-identical but its sources line
  (under (c2) the compiler and 11 examples move: measured); **the spawn doors exempt** under any switching route (the
  critic's run); CFI on the switch and R2's stop by identity under any switching route (`fu.c`); the 175 signal-guard
  cases on the route's runtime (unrun); both arm64 platforms at the gate and the CI's legs after the push; `stack.c`'s
  note of step 199i (`:1061` on) and `thread.c`'s guard rewritten to say what the route reaches; and design.md's
  Coroutines row (`:3642`) given the warden's dated line wherever a route that switches to a stack of the runtime's lands.
- **R6, the found-beside defects are drafted** (§ Found beside), four, each passing `issues.hero draft`.
- **R7, the blind reading is registered, nothing paid** (§ The blind reading).
- **R8, the record**: panel 262's verdict's *"`so` by step 199i"* is corrected underneath, with its date, by whoever
  next writes to that file (records are append-only; § For the coordinator); panel 104's refusal of a check per call is
  answered by the runs, not withdrawn: its *"counter forbids the recursion-to-loop transformation"* forbids nothing
  today, and what a check costs is the frame's doubling (the compiler-engineer).

## Not adopted

- **(b)**, ranked first: the ffi-pragmatist's veto stands (`csh.hero`).
- **(b')**: the alternation's writes at exit 0 where the base wrote none, both platforms; a runtime stack a nested level.
- **(b')+(e)**: correct alternations refused at n 1,000 to 3,000; a false message in shape D.
- **(c2)**, the conservative resolution below: it leaves the defect whole on every stack no wrapper saw, and refuses
  correct deep programs by the frame's doubling; it is the compromise CLAUDE.md § 4 forbids adopting in the robust
  route's place, and a veto's class stands on it besides.
- **(c1)**: vetoed by the compiler-engineer (`helper.hero`). **(c3)**: nothing (c2) does not do. **(a1) to (a4), (f),
  (g), (h)**: vetoed by the ffi-pragmatist. **(e), (n)** alone: (c)'s holes. **(i), (j), (k), (m), (p), (d)**: none
  exists or none closes anything. **(l), (q)** alone: they change the words, never the writes.
- **`spec-w1`** (+10 real): owed under (b) or (b'), and no route is adopted; **w1b, w2, w3, w4, w6, w7**: each the text of a
  route not adopted. **The warden's *"no sentence"* for 199j's stop**: R1 instead.
- **199j's sentence as a *may* now**: the promise is the more robust text, and its one falsifier is a defect to repair,
  as panel 262's R2 held its sentence for its falsifiers.

## Disagreements, stated plainly

1. **(b) or (c2)**: the compiler-engineer approves (b) and objects to (c2); the ffi-pragmatist vetoes (b) and approves
   (c2). **Checkable, and checked by the critic**: neither seat built (b'); (b') lifts the ffi-pragmatist's ground and
   gives back the compiler-engineer's (shape D, the alternation). Both seats are right about the route they refuse.
2. **On which stack C runs when a callback calls it** (the critic's question nobody put): (b) answers the runtime's and
   breaks C that reads its own stack; (b') answers C's and gives back C's overrun; (c2) leaves every frame on C's. The
   verified precedents answer C's (cgo, OCaml 5). The ranking goes against them on the runs and says so.
3. **199j's sentence**: the warden *none*, by the letter; the other two seats and the critic *owed*, by a reader. R1
   takes the reader's side, the warden's own registered row predicting the misreading.
4. **The ffi-pragmatist's (c2) *"Nothing C sees moves"*** is true of C and silent on Heroes programs: its model has no
   thread-local read, so it could not see the frame's doubling the compiler-engineer measured on the compiler's own
   emission. One side ran the compiler, the other a model.
5. **The ffi-pragmatist's *"40 of 40"* under the stop** tested no switch from a handler (mode 3 never preempts); the
   critic's mode 4 is the run that does.
6. **Costs**: (b) +284 (the compiler-engineer) against +133 (the critic) instructions a callback, two prototypes, two
   bases; neither is a landing's.
7. **The warden's w1 price** counts callbacks suspended; under (b') nested ones count too (128 levels at 8 MiB).

## What a veto would compel

**The compiler-engineer's veto of (c1)** compels a set wider than the address-taken one, which (c2) is. **The
ffi-pragmatist's vetoes** compel no protection inside C's memory, no refusal at the thunk by *readable below*, no swapped
stack at `makecontext`, and **no C call of a callback made on a stack that is not C's**; its condition names the build
that could lift its veto of (b), which is (b'), run, and failing on the alternation. **The spec-warden's veto** compels
§ 9 to move under any route but (b). **Together they compel what this synthesis does**: no route adopted, and the build
of (b'') put to the author as the one experiment that could reconcile them.

## The conservative resolution

**(c2) with (l) and (q), and a § 9 sentence saying that C's frames under a callback, and a callback on a stack this
runtime did not see C make, may write over what lies below that stack** (w2 widened: unwritten, uncounted; w2 alone +25
vendored): built in the compiler at +93 −16 lines, measured on both platforms, the compiler not slowed; it closes the
defect's own program, shape A and OpenSSL's default fibre on every stack the runtime saw made, breaks nothing C sees,
and refuses correct deep programs by the frame's doubling. **Robustness does not take it**: it leaves the defect whole
on every stack no wrapper saw and writes into the spec that a program may corrupt memory, which §1.12 refuses; it stands
here so the author can choose it.

## The critic's list of what must be settled, held line by line

From `critic-reports.md` § *What the synthesis must settle*, items 1 to 10:

1. **Which stack C runs on when a callback calls it**: settled as the finding's third horn and disagreement 2; (b') keeps
   `csh` right and gives back shape D and the alternation, (b) the reverse; no route adopted, (b'') the build owed.
2. **Whether (b') carries (e)**: it closes the alternation and refuses correct ones at n 1,000 to 3,000; not adopted;
   what a landing's thunk shrinks to is (b'')'s question.
3. **The spawn doors**: a condition of every switching route, R5, the critic's run its evidence; a spec fact (§ 9's 2,000).
4. **214a's walk and stop by address order**: drafted for lane unwinder (`d-p263-unwind-address-order`); **214a's own
   regression on `main`** (land262's `mac3-judge.txt`, read by the critic, run by nobody here) was the coordinator's,
   sent to lane unwinder, and 214a has since left `main` (`e0328b090`): not drafted again here.
5. **A runtime stack per nested level under (b')**: in the candidates; nesting on one stack is (b'')'s, unbuilt.
6. **199j's sentence**: R1, against the warden's reading, by the reader's prediction.
7. **The stop's honesty and its gaps**: the Linux `-O0` gap drafted and R2's condition; the loop-or-die under this defect
   drafted with the hang's cause (`d-p263-static-hang`) and the false message's (`d-p263-guard-return-address`), both
   (l)'s and (q)'s to answer whatever route lands; mode 4, not mode 3, is the correct scheduler's evidence.
8. **Costs on `main`**: the per-callback base moved +9 instructions with 214a and moved back without it; every percentage
   above is against its seat's base; a still machine never ran any of them.
9. **The precedents**: cgo and OCaml 5 verified, (b')'s shape; libtask's `needstack`, libaco, glibc's mask order,
   `__chkstk`, a fibre's guard page, Darwin's `thread_set_state` and the OOM killer **recalled**, and nothing here rests
   on them as facts (each is named as recalled where it appears).
10. **The spec**: no route moves § 9 or § 13 now; R1 moves § 13 for 199j's stop; the blind reading stays registered.

**And what this synthesis itself does not assert**: a real count of any text; a run of any route on `main` at
`1b7b73a0b` (every route run is a seat's at `f9f42fcc4` or the critic's at `de57f9129` and with 214a reversed); (b) on the
175 signal-guard cases; (b'') at all; the 199j gap on today's `main`; a run on Windows, Linux x86-64, an Intel Mac or musl;
OpenSSL 4.1.0's `_mmap` and `_mprotect` imports' origin (unverified by the historian, and the run shows the fibre
unguarded whatever they do).

## Found beside, for the coordinator

Four drafts in `.claude/worktrees/rebel-scratch/coord/issues/`, each `github: none`, each passing `heroes run
tests/harness/issues.hero -- draft <file>` with the synthesis's compiler (§ The ground), exit 0, its rendering in
`.claude/worktrees/panel263-scratch/synth/draft-*.txt`:

| draft | the defect | found by | class |
|---|---|---|---|
| `d-p263-switch-stop-gap` | step 199j's stop lets `gt.hero` mode 0 die `exit 135` with nothing said, one run in ten, Linux arm64 `-O0` (on `de57f9129`, with 214a; today's `main` unrun) | the critic (second reading, § 4) | `blocking` |
| `d-p263-guard-return-address` | the false thread message: `hero_thread_guard` tests a thread-local its own prologue's saved return address overwrote | the compiler-engineer (§ 4 (i)) | `blocking` |
| `d-p263-static-hang` | a callback overrunning a stack in the image's data hangs this Mac: `SIGBUS`, then `SIGSEGV` nested in the runtime's trampoline on the overwritten record; 139 on Linux | the compiler-engineer (§ 4 (ii)); the shape the critic's first reading | `blocking` |
| `d-p263-unwind-address-order` | 214a's unwind walks and stops by address order, so across a switch with C's stack below the runtime's it releases nothing (11,000 blocks live), for lane unwinder | the compiler-engineer (§ 2, `fu.c`) and the critic (§ 3, `uwx`) | `adjacent` (no program on `main` fails by it; the first item of any switching route's landing) |

The second and third are this sitting's measured causes of two outcomes the defect's own draft names or meets (the
false message, the hang); they are drafted apart because they stand under every route that leaves any writer below a
stack, C's own frames included, and their answers are (l) and (q), which no route here adopts; the coordinator may file
them as comments on the defect's issue instead, and the drafts say so. Beside them:

- **Panel 262's verdict** (`docs/panel/262-*.md:588-589`) reads *"`so` by step 199i (`94c2266a4`)"*: true of the guarded
  `mmap` half; the `malloc` half is this defect, open. 262's R2(a) and the compiler-engineer's 262 veto both name `so`, so
  whether R1 of panel 262 waits for this defect is the author's to read; the correction under the verdict is owed with its
  date (the warden, its first finding and item 5). Not the synthesis's to edit.
- **The historian's fetch tool saved a PDF outside the repository** (`historian.md`'s head): the author is owed it, the
  file the coordinator's to remove.
- **`callback_guard.hero:28-30`** (*"A program that binds no callback guards nobody — the compiler itself and all 45
  corpus programs"*) is stale: the compiler and 11 examples hand C a function (the compiler-engineer, § 10).
- **`parts/drop.c`'s *"`==` and `hash` still recurse"*** is stale for `==` on a 100,000-deep chain (the
  compiler-engineer, § 1.4; `hash` not run).
- **`frame.c`'s room words** (*"the room large values take off the stack is full, 1 GiB for the whole program"*, `:130`,
  `:138` at `main`) would name no stack under w1 (the warden, its third finding): owed by w1's landing, whenever a
  switching route brings it.
- **Line 438 holds panel 259's held-memory sentence, panel 257's handler sentence and, once land262 lands, panel 262's
  R1**: R1 here and any w1 later apply by anchor, never by a merge's hand resolution (the warden, its fourth finding).
- **The four Linux switch-family reds of 199j's commit body** stay unnamed: not red at `f9f42fcc4` in the 134 cases of
  `fixedbugs-27` and `-28` (the compiler-engineer); `fixedbugs-26`'s 41 and the commit's *"ten sets"* unrun.

## The blind reading, registered (nothing paid)

**A sentence of § 13 moves (R1), so the llm-ergonomist's blind reading is registered for the author to authorise.** It
would compare **`now`**, `main`'s spec at the landing (`736b534c…` today, or panel 262's R1 applied once land262 lands),
against **`adopted`**, `now` with R1, and, if the author wants R2's fallback read, **`rival`**, `now` with R1's *"may
abort"* for *"aborts"*; on the seven 2871 cases, `gt.hero` modes 0 and 4 (the critic's `gt.h`), and two controls of a
handler switching outside any switch; five readers an arm and a verdict session, panel 262's runner and labels. **Its
size, an inference from panel 262's measured run** (11.66 USD for 31 sessions, 0.376 a session): about 21 sessions and
8 USD for two arms, about 31 and 12 USD for three; nothing run, nothing paid. If the author chooses a route that moves
§ 9 or § 13 (w1, w7, or a § 9 sentence for C's frames), its text joins the arms and the warden's registered predictions
(`spec-warden.md` § Predictions registered before the blind run, standing whole, the critic's reading) are read for it.

## What is open and unrun

- **(b'')**, the build ranked as the next step; **(b) on the 175 signal-guard cases**; (b)'s Windows and x86-64 halves.
- **Any route on today's `main`** (`1b7b73a0b`): the critic's 214a-reversed column is its nearest run.
- **The 199j gap on today's `main`**, and where its signal lands.
- **The count of suspended callbacks a correct program reaches** (w1's bound, 1 GiB ÷ S).
- **The alternation under (c2)**; (c2)'s frame growth refusing on Linux; (c2) on OpenSSL's fibre with the ffi-pragmatist's
  reserve.
- **A real copy-stack library** (libco in shared-stack mode) and a conservative collector under (b): the seat's
  prediction and the synthesis's inference, unrun.
- **Windows, Linux x86-64, an Intel Mac, musl**: unrun by every seat and by the synthesis.

## Predictions to score

The seats' (the verdicts' table), each at the landing that checks it. **The synthesis's own, registered before any
build or blind session**:

- **(b'') built** as described: `csh.hero` right 3 of 3 at each level on both platforms, and the alternation's C stack a
  level at `-O2` within twice the base's 64 bytes; if either fails, (b) stays first and its veto stands.
- **(b) on the 175 cases** (condition 3): at least one red on its first run, a rule of steps 199a to 199o that asks
  which stack a frame is on (`00-shared.md` § 3.7) meeting the runtime's stack.
- **R1, under `adopted`**: at least 8 of 10 readers predict the four refused 2871 cases and `gt.hero` mode 0 *abort*
  naming a switch inside a switch; under `now`, at most 2 (the warden's own row); `gt.hero` mode 4 *runs* for at least 7
  of 10 under both.
- **R2**: the gap reproduces on today's `main` (one in ten or rarer at Linux `-O0`), and is repaired before R1 lands.

## Author's verdict

**Pending.** The decision's draft is `docs/panel/263-reports/decision-draft.md`, filed with this sitting as `panel 263`
(`issues.hero draft`: exit 0, run with the synthesis's compiler from this sitting's worktree, where its `## Prior art`
check finds the sitting's file; from the scratch, which git does not list, the same check refuses it as a file the tree
does not hold). Its `## Prior art` names the two precedents the ranking and (b'') rest on, cgo and OCaml 5, as the
historian verified them; nobody has re-read their pages since, so the session that files the decision re-reads them
first (`.claude/rules/records.md` § And the record says whose idea it was).

**The author's reading, 2026-11-27, at about 18:35**, in conversation (the answer *1a* to the coordinator's three
routes, meant as: *build (b'') and measure it, then the critic and the synthesis judge it*; the coordinator's
recommendation, and the synthesis's). **What it decides**: no route is adopted yet; (b''), C's calls on the stack C
entered the callback on and nested callbacks sharing one runtime stack, as OCaml 5 does, is built in a lane of its own
and run on the canary, shape D, the alternation, `csh.hero`, the static array and the signal guard's cases on both
arm64 platforms, with every condition the seats named (the spawn doors that must not switch, ASan's fibre
annotations, CFI on the switch and panel 258's R2 stopping by frame, a bound on held stacks); then the completeness
critic and the synthesis judge it against every seat's veto, and the author ratifies the route. The secondary
question's R1 (step 199j's sentence, `spec-w5`) stands provisional, as written. The decision issue opens with this
reading.

## Amendment of 2026-11-28: route (b'') as built and measured

**Resolution adopted: provisional — author ratification pending.** **On the main question no route is adopted, again,
and the reason is now a list of builds rather than a finding against every route.** Route (b''), built by lane bpp (steps
217a to 217g on `lane-bpp`, `c1abdf30a` to `2dd6d086f`, unmerged) on the author's *1a* of 2026-11-27, **lifts the
ffi-pragmatist's veto on its own ground as built** (`csh.hero` right on both arm64 platforms at both plain levels), and
**every other veto, and that one's class, only with conditions**: two the completeness critic prototyped and measured,
**P1** (the thunk's arguments and result in registers) and **P4** (the switch made before the decision), at the two plain
levels only; the rest unbuilt (§ Each seat's veto, held to (b'')). CLAUDE.md § 4 and § Precedence bind this amendment as
they bound the sitting: what lifts every seat's veto is adopted, or nothing is, and a veto lifted by a condition is lifted
only with that condition built. **(b'') does not lift every veto today, so it is not adopted.** **It is ranked first**,
above (b), carrying P1, P4, the § 9 sentence c1 and `spec-w1` (R10 to R12), and **R13 is the list a landing lane builds
from**; when that lane's runs stand, the critic and the synthesis read every veto again on them, and the route goes to
the author then. **The author's word of 2026-11-27 at about 23:50, given before this amendment existed and
meant as: *yes to the ratification*, which the coordinator recorded as advance consent applied only if this amendment
adopted a route lifting every seat's veto, is not applied**: nothing here is ratified by it. On the secondary question, **R1 now lands as *"may
abort"***, the sitting's own fallback in R2, on a run that shows a window no runtime can see (§ Step 199j's sentence).

Drafted 2026-11-28 from about 00:00 by the synthesis's drafter, from the coordinator's brief
(`.claude/worktrees/rebel-scratch/coord/panel263-amend-brief.md`), having read whole the sitting above, lane bpp's report
(`263-reports/bpp-build.md`, written by the coordinator from the lane's final message), the critic's third reading
(`263-reports/critic-bpp.md`), the four seats' reports and the critic's second reading (`critic-reports.md`). No
sub-agent, no paid run, no commit, push, merge or GitHub write, no credential printed, no download, nothing outside the
repository's root, no `pkill`; no report, brief or the sitting's file was edited.

### The ground

- **What this amendment ran, and nothing else.** The seed's compiler of **`main` at `64d962bd7`** (`git archive main seed
  runtime selfhost spec vendor tests/harness ROADMAP.md CLAUDE.md docs/measurements/010-spec-budget-ledger.md` into
  `.claude/worktrees/panel263-scratch/amend/tree/`; `clang -I runtime seed/heroes.c runtime/runtime.c -o heroes`, `real
  18.42 user 17.57`, `heroes 0.6.0`, **`sources 1e1eb23a1927d35b`**), then `heroes measure` of seven texts applied to
  `main`'s spec by `amend/apply.py`, each anchor asserted to match exactly once, offline, no request (`amend/measure-*.txt`).
  The copies `base`, `c1`, `c1-w1` and `c2` are byte-identical to the critic's (`shasum -a 256`: `736b534c…`,
  `33e93c72…`, `d3910f88…`, `3b66e374…` on both sides). Load 9 to 12 on 8 cores (`uptime`, 00:04 and 00:09); nothing is
  timed. **Every program outcome below is lane bpp's or the critic's, cited, never this amendment's.**
- **`main` moved under both.** Lane bpp branched at `8e818cf9c`; `main` is now `64d962bd7` and holds **panel 258's R2
  whole, steps 214a to 214d** (`eba5b297d`, merged at about 23:28 by the coordinator's log), and steps 199q and 199r;
  `lane-bpp` has merged none of it. `git merge-base --is-ancestor` reads 214d (`64e15c644`) on `main`, and step 199t
  (`551520f8c`, lane sig-family-3) not on it. **The spec did not move**: `main:spec/heroes-spec.md` is `736b534c…efd3`.
  The critic built (b'')'s stage 2 at `2dd6d086f` (**`sources 185600f90a609b3c`**) and the base's at `8e818cf9c`
  (**`692ac54673e38215`**), the same two in Linux arm64, and ran panel 258's R2 against (b'') on a tree merging `lane-bpp`
  and `lane-unwinder` in its scratch (`sources 3e2c574b2046b392`), whose 214d is the one `main` now holds.
- **What (b'') is, as built** (`runtime/parts/cbstack.c`'s head at `2dd6d086f`, read; its first words, *"A PROTOTYPE FOR
  A JUDGMENT, NOT A LANDING"*): a callback's Heroes frames on a runtime stack with 64 KiB of no access below it and, since
  217g, above it; every bound C call made from there through a door per extern, back on the stack C entered the callback
  on; a nested callback continuing on its caller's runtime stack where that stack has C's room left, *nested* told by
  frame records reaching an open door's switch record, never by an order of addresses; the spawn doors running in place;
  a reserve on C's known range of 1 KiB, 4 KiB under the sanitizer. **AArch64 alone switches**: *"every other target runs
  as before this route, the x86-64 and Windows switches unwritten"* (`#if defined(__aarch64__) && !defined(_WIN32)`). The
  same head names two shapes it does not reach, read here and run by nobody: *"a call through a Heroes function value
  whose target is a C function runs where its caller stands"*, and *"a callback suspended on one thread and resumed on
  another is unsupported"*.

### The sitting's predictions, scored on (b'')

- **The synthesis's own** (*"`csh.hero` right 3 of 3 at each level on both platforms, and the alternation's C stack a
  level at `-O2` within twice the base's 64 bytes; if either fails, (b) stays first and its veto stands"*): **held on
  both counts.** `csh.hero` prints `both: 10022002` 3 of 3 at `-O0` and `-O2` on both platforms, its sanitized ends the
  base's (lane bpp; the critic, §§ 1, 8); a level takes **80 bytes** at `-O2` (the thunk 32, the door's runner 16, C's
  `c_again_` 32, by `otool -tV`; the critic, § 2). **It was too weak a test**: within *"twice"*, (b'') refuses correct
  alternations the base runs (the band, below). So (b'') ranks above (b), and the band is what that rank still owes.
- **(b) on the signal guard's cases, *"at least one red on its first run"***: (b) was never run on them; read on (b'')
  instead, **4 red of 187 on each platform** (lane bpp: 187 distinct cases, not 175), **as many as predicted and not for
  the cause predicted**: no rule of steps 199a to 199o asking which stack a frame is on, but the room's count of
  callbacks not returned, which held runtime stacks now share (the critic, § 4).
- **R2's, *"the gap reproduces on today's `main` ... and is repaired before R1 lands"***: **reproduced** (step 199t's
  body: `gt.hero` mode 0 on `beecb6c30`, Linux arm64 `-O0`, 100 runs, 93 in the stop's words, 3 a null read inside the
  runtime, 3 `exit 135` and 1 `exit 139` with nothing said), **repaired where a runtime can see it** (99 of 100 after
  199t) **and not where none can** (§ Step 199j's sentence).

### Each seat's veto, held to (b'')

| seat, and the veto as cast | as built (217g) | with P1 and P4, the critic's prototypes | with a condition nobody has built | what stands |
|---|---|---|---|---|
| **ffi-pragmatist**: (b) as stated, on `csh.hero`; its class, a correct program refused; its condition, `csh.hero` and the unbounded alternation | **its ground lifted**: `csh.hero` right, both platforms, both plain levels; `hq`, `gt` unmoved; OpenSSL's default fibre better than the base (here 0 bytes, told past, where the base changed 276,369 at exit 0; in Linux right at n 200 and 1,200 where the base died 139 and 135 with nothing said) | **the band closed at `-O0` and `-O2`, both platforms**: the alternation's deepest right n **4,094 / 4,095** against the base's 4,093 / 4,094 at `-O2`, **1,259 / 1,364** against 908 / 961 at `-O0`; a single callback's smallest room **23 or under** against 103 / 23 or under (`-O2`, n 0) | P4 at the sanitized levels (**unrun on either platform**); P1 and P4 as a landing builds them | **its class, as built at every level** (3,262 against 4,093 at `-O2`; a callback with 1,047 bytes of a known range left refused where the base runs on 103), **and at the sanitized levels until P4 runs there** (2,014 / 2,302 against 3,270 / 3,272 at `--sanitize -O2`; 700 / 732 against 774 / 813 at `--sanitize -O0`) |
| **compiler-engineer**: (c1), on `helper.hero`; its class, bytes below a stack in a shape the route claims; its approval of (b) on seven conditions, *"any one red turns me to (c2)"* | (c1)'s veto untouched (no checked set in (b'')); **the class lifted for bytes in every count but one build** (`helper.hero`, the canary's kinds 4 and 6, the alternation at n 1,000 to 100,000, the reproducers: 0 bytes, told); conditions (1), (4), (5), (6) built; (3) 183 of 187 | P4 takes the reserve's refusal off C's stack (unrun under the sanitizer); (7) met in prototype: **+243** with the page size read once, **+237** with P1 too, +255 with P4, under (b)'s +284 | the refusal making no call on C's stack; **(2) in purpose: panel 258's R2 taught to cross (b'')'s stacks**, judged by `uwx`'s live count; (3)'s four: the room's words and the cases re-pinned; (7) in the route | **Linux arm64 `--sanitize -O0`: 368 bytes below** at every n of the alternation (the critic, § 5); **(2)**: 11,000 blocks live at exit where 214d alone leaves 0 (this Mac; Linux unrun); **(7)**: +310 |
| **spec-warden**: any route leaving a callback's stack unguarded with § 9 unmoved | **stands**: § 9 unmoved; shape D writes the base's bytes; on a stack no wrapper saw the entry checks no reserve, and the thunk with the decision puts 440 (`-O2`, warm) to 4,480 bytes (`--sanitize -O0`, first call) of the runtime's frames on C's block unchecked (`td`; the critic, §§ 1, 3) | **its letter answered by c1** (§ 9 moved); its condition on (b), *"the thunk ... write[s] on C's stack nothing but a bounded frame before the switch"*, met by P4 alone, which leaves the thunk's own frame and nothing of the runtime's | c1 written into § 9 and counted for real; **the x86-64 switches, Linux and Windows**, since § 9 names no platform; the door on a call through a function value; `frame.c`'s words naming the stacks (its third finding); the count of suspended callbacks a correct program reaches (its w1 condition) | **as built, everywhere**; with c1 and P4, on x86-64 and on a C call through a function value until those are built |
| historian (advisory) | no veto; (b'') is the shape it verified for OCaml 5: C on the system stack, later callbacks on the current fibre (its § 6.7) | | | |

**So every veto lifts, where it lifts, only with a condition, and at least one condition of each is unbuilt**: the band
and the 368 bytes at the sanitized levels, where P4 has never run; the warden's ground on x86-64 and wherever the
runtime's frames still stand before the switch. **No run here shows a veto that no named build could lift**, which the
sitting found of every route before (b''); that is what changed, and it is why the answer is a landing list.

**The ffi-pragmatist.** Its veto of (b) as stated named one program, `csh.hero`, and one condition, *"(b) rebuilt with
every C call from a callback made on the C stack it was entered on, run on `csh.hero` and the unbounded alternation"*.
(b'') is that build, and lldb counts it exercised: 2 entries through `hero_cb_switch` and 6 through
`hero_cb_door_switch` in one right run (the critic, § 1). The alternation writes nothing below C's stack at any n, both
platforms; **what stands is the seat's class**: as built, (b'') refuses, with 0 bytes and in words, correct programs the
base runs, in two shapes the critic measured: the alternation between 3,263 and 4,093 levels at `-O2` here, and **any
single callback entered with about a kilobyte or less of a known range left** (`CO_LEAVE` 103 to 1,047 here at `-O2`,
23 or under to 1,095 in Linux), which nobody had measured before. **The cause is the decision run on C's stack before
the switch, and the 1 KiB reserve that holds it**: the critic's `td.hero` reads (b'')'s entry 440 bytes below C's `sp`
at `-O2` warm, where the base's whole callback reaches 256 or less, the probe's floor. P1 brings a level to 64 bytes
(4,078 here); a smaller reserve cannot close the band while the decision stays on C's stack (256 bytes writes 40 below
at the refusal); **P4 moves the
decision off C's stack and closes both shapes at both plain levels on both platforms**, the reserve at 16 bytes. Under
the sanitizer the band is widest and P4 is unrun; the runner's frame there is 48 bytes because it brackets the C call
with the fibre annotations (the critic, § 2). Beside its class, four things the seat would want read, none a veto it
cast: **the held-stack bound** refuses a correct program the base runs (lane bpp's `held.hero`: the 7,282nd suspended
callback here, the 7,944th in Linux, where the base ran 9,000; 7,282 stacks of 144 KiB, a 64 KiB stack with one guard
and a page, fill 1 GiB, so the run predates 217g's second guard, by arithmetic), the price w1 states and the seat
accepted under w1 (its § 17); **a C function reached through a function value from a callback** runs on the runtime's
stack (`cbstack.c`'s head, read), so `csh.hero`'s class has a shape nobody ran;
**a conservative collector** scanning its thread's stack from a callback would not see the callback's Heroes frames, an
inference, unrun, as the sitting said of (b); and **a callback resumed on another thread** is unsupported, its end
unread.

**The compiler-engineer.** Its one veto is of (c1), which (b'') does not touch. Its class, held to (b''), is lifted for
bytes in every count but **one build: Linux arm64 `--sanitize -O0`, where the reserve's own stop writes 368 bytes below
the stack** at every n of the alternation (lane bpp; the critic reproduced it at `2dd6d086f`). The critic found the
writer with a hardware watchpoint: `hero_cb_reserve_refused` (`cbstack.c:535`), whose own head says it *"needs no call
that could take C's stack"*, asks `sigaltstack(NULL, &alt)`, which ASan intercepts in Linux, and the interceptor's callee
lands its frame record exactly at `lo − 1072`; Darwin does not intercept `sigaltstack`, and the same build here writes
nothing. Of its seven conditions on (b): (1) the spawn doors run in place (the critic's `check` of a 13,000-term sum and
a 14,000-term one: 0 and 134, as the base); (2) CFI on both switches is built (the unwinder crosses both to `main`, both
platforms), **and panel 258's R2 does not cross them**: with `lane-bpp` and `lane-unwinder` merged, `uwx.hero`'s 1,000
jumps over callbacks on the thread's own stack leave **11,000 blocks live at exit with (b'')'s switch and 0 with it
off**, because 214d's three one-stack checks (`rebind_jump.c:326-337`, `unwind.c:742-758`, `unwind.c:509-531`, read by
the critic at `eba5b297d`) answer *no unwind*, or stop, at a frame record outside the thread's own stack, which a
runtime stack's records are, by the critic's reading, and the run agrees; no fault, and 214a's golden cannot see it (the
critic, § 7.1). **That is a regression against `main` as it now stands**, met in its letter (CFI, a stop by
identity) and not in its purpose; (3) 183 of 187 green, the four being the room's count (below); (4) and (5) built,
the fibre annotations with 217e's unpoisoning on a jump; (6) the bound built, its words owed; (7) **+310 instructions a
callback as built, over (b)'s +284**, and +243 / +237 with the critic's two savings. **And shape D**, the run its
approval of (b) *"turns on"*: (b'') gives it back to (c2)'s count, the base's to the byte (81,424 here, 41,957 in Linux
at `-O0` n 4,000, exit 0; the critic, § 3). That is no veto; it was the seat's ground for calling (c2) *"not the most
robust route"*, and under c1 those writes are C's, as the warden read them under (b). Its false messages at larger n are
the base's (the lend-record message here at `-O0` n 6,000, both sides), and stay the drafts `d-p263-guard-return-address`
and `d-p263-static-hang`, with (l) and (q), whatever lands (the critic, § 3).

**The spec-warden.** Its veto as cast: *"any route that leaves a callback's stack unguarded while § 9 stays unmoved"*.
As built, § 9 is unmoved and shape D writes below at exit 0: it stands. **By its letter, c1 answers it**: § 9 moves.
**By its ground**, *"the sentence promises what the defect's own program falsifies"*, c1 is true only where three things
are built, and none is: **P4**, so that before the switch nothing of the runtime's stands on C's block (as built, on a
stack no wrapper saw, `known` false in `hero_cb_enter`, 440 to 4,480 bytes of the runtime's frames stand there unchecked:
bounded, which its condition on (b) asked, but the runtime's and not C's, and *"running out of stack aborts"* is false
for them); **the door on every call whose target is C**, a function value's included, since c1 says *"C that a callback
calls runs on the stack C called the callback on"*; and **the switch on every platform § 9 speaks for**, where (b'')
compiles to the base on Linux x86-64 and Windows. The seat has not sat again and has not read c1; its acceptance is its
own, and this amendment reads its letter and its ground, not its mind. Its own sentence under (b) is c1's content
(*"What C's own frames do on a stack of C's is C's, as any C overrun is: § 13 promises an abort of C's reach only past a
lend (`counted_by`)"*). Its w1 stands as priced (+6 vendored, **+10 real** counted on 2026-11-27), its condition on w1
unmet: *"the seats' count of suspended callbacks a correct program reaches below 1 GiB ÷ S, or w1b instead"* (`held.hero`
is the nearest run, above). Its third finding is now measured: the room's abort words name no stack while held stacks
are 43.8% of the room in one signal case (below). **CLAUDE.md § Precedence, as the author amended it on 2026-11-22**,
makes the warden's vetoes yield to the most robust route at the cost of the spec's size; this veto is on the spec's
truth, not its size, so it binds, and c1's price decides nothing.

### What this amendment adopts, and what it does not

- **R9, no route for the main question, again**: (b'') does not lift every veto as built, and its prototypes lift what
  they lift at the plain levels only. The defect `d-lane-sig-family-2-1` stays `blocking`, and by
  `.claude/rules/verification.md` § Bounded discovery the milestone's tag waits for it.
- **R10, (b'') ranked first**, with **P1**, **P4**, the § 9 sentence **c1** and **`spec-w1`**, **above (b)**, whose
  veto stands on `csh.hero`, and whose 0 bytes below C's stack (b'') matches in every counted shape but shape D, which c1
  assigns to C, and one build's 368 bytes, which R13's item 3 owes; then (c2) with (l), (q) and its sentence, the
  conservative resolution, as the sitting set it out; (b') last. **Recommended to the author: a landing lane, a build
  and not a ratification**, building R13 whole on `main` as it stands; at its gate the critic and
  the synthesis read every veto on its runs, and the route is put for ratification only if every one lifts there.
- **R11, the stack a callback is given, as built and now stated.** A runtime stack holds the room C's stack gave the
  callback: **the thread's own stack's size** where C called from the thread's own stack; **the size of the range
  `makecontext` was handed** where C called from one, **never under 64 KiB**; **8 MiB where no range is known**; with 64
  KiB of no access below and above it and its record's page. **Why**: no callback has less room than the base gave it and
  none more, so (b'') refuses no recursion the base ran within C's stack, and tells, with 0 bytes below, the ones the
  base ran by writing below it; the canary at `-O2` n 9,000 to 100,000, which (b) and (b') returned right on 8 MiB, is
  told, and OpenSSL's 32 KiB fibre gets 64 KiB (the critic, item 7); a stack of 8 MiB everywhere was refused at the
  127th callback left suspended (lane bpp). **Counted against the room**: a held stack and a live one alike, as built
  (w1's *"counted with the live ones"*), at the stack's usable size and its record's page; **the guards not**, this
  amendment's choice: they are address space with no memory behind them; counted, they refused the 7,282nd suspended
  callback here where the base ran 9,000 (`held.hero`, one guard a stack then); uncounted, 1 GiB holds about 13,107
  stacks of the floor's size here and 15,420 in Linux (arithmetic, unrun), each a few mappings (its layout unread), far
  under Linux's `vm.max_map_count` of 262,144 (arithmetic). The landing measures `held.hero` both ways, and each
  golden's header states the rule.
- **R12, the § 9 sentence the route carries: c1** (§ The § 9 sentence), and **c2 registered as the rival** for the
  blind reading.
- **R1 amended: *"may abort"***, R2 discharged by its own fallback, R3's price re-run (§ Step 199j's sentence).
- **R13, what the landing owes** (§ What the landing owes).
- **R4 to R8 stand**, R5's items folded into R13 where (b'') reaches them.

### The § 9 sentence

**c1**, the critic's, in § 9's last bullet (`spec/heroes-spec.md:340-341`), the warden's w2 family's place:

> A source nested up to 2,000 deep compiles on every platform, and none is refused for its depth; running out of stack
> aborts, and C that a callback calls runs on the stack C called the callback on, where running out is C's.

**Counted** (ran: the seed's compiler of `64d962bd7`, `sources 1e1eb23a1927d35b`, offline, each text applied to `main`'s
spec `736b534c…efd3`):

| text | claude-legacy | cl100k_base | the critic's (`heroes-next`, `185600f90a609b3c`) |
|---|---|---|---|
| the base | 10,374 | 10,563 | the same |
| **c1** | **10,397 (+23)** | **10,586 (+23)** | the same |
| **c1 with `spec-w1`** | **10,403 (+29)** | **10,592 (+29)** | the same |
| c2 | 10,411 (+37) | 10,600 (+37) | the same |
| R1 with *"may abort"* (below) | 10,426 (+52) | 10,615 (+52) | not counted there |
| **c1, `spec-w1` and R1 with *"may abort"*, the three texts a landing carries** | **10,455 (+81)** | **10,644 (+81)** | not counted there |

**Real tokens: unmeasured** (one request, a landing's `--refresh`, not this amendment's); the vendored counts are a lower
bound by the warden's own reading, w1's +6 vendored having been +10 real. The ceiling stands at 16,384 against a real
13,849 (the pin of 2026-11-26) and 13,859 with w1 (counted 2026-11-27); every count here is re-taken at the landing,
after panel 262's R1 on the same line 438 if it lands first.

**Whether it answers the warden's veto by its letter**: yes. The letter is *"any route that leaves a callback's stack
unguarded while § 9 stays unmoved"*, and c1 moves § 9. Whether it is true is the ground, and § Each seat's veto says
where it is not yet (the runtime's pre-switch frames, a function value's call of C, x86-64).

**Why c1 and not c2.** c2 (*"..., where C's own frames may run past it and write over what lies below, as C alone
would"*) tells a reader shape D's run more exactly, and it writes into the spec that the program may write over memory
it does not own: the sentence the sitting refused for every route (*"§ 9 then says either what is false ... or that a
program may write over memory it does not own, which design.md §1.12 refuses"*), and the one the warden called *"a
confession of §1.12"* in w3. c1 says of C what § 13 already says of it, that the runtime promises an abort of C's reach
only past a lend, and under c1 a reader of shape D predicts no told end and no promise, which is the run (81,424 bytes
below at exit 0, the base's to the byte, and the ffi-pragmatist's C-alone OpenSSL job the same in kind). Price is no part
of the reason. **c2 joins the blind reading as the rival arm**, so a reader's prediction can overturn the choice.

### Step 199j's sentence: R1 lands as *"may abort"*

**R2's fallback applies, on a run.** The sitting's R2: *"If its repair is refused as a cost of what the runtime can see
(a window inside libc's own switch, say: an inference), the sentence lands with "may abort" for "aborts", by a decision
the author reads."* Step 199t (`551520f8c`, lane sig-family-3, not on `main`) notes a switch as its wrapper's first act,
and took Linux arm64 from 92 to 99 of 100 runs in the stop's words at `-O0`, and from 46 to 50 of 50 at `-O2` and under
`--sanitize` (this Mac: 300 of 300 before and after). Its body names two windows no runtime reaches, and they bear on
R1 differently:

- **Inside R1's letter**: *"a delivery before the note, in the wrapper's first instructions and the call that finds the
  thread's record"*. The wrapper is the program's `swapcontext` as C sees it, so a handler's switch there is one R1
  promises to abort in words, and the runtime has noted nothing to stop it by. **After 199t, 1 run of 100 at Linux
  `-O0` still ended `exit 139` with nothing said**; where its signal landed is unread, so whether it is this window is a
  question, and the window itself is 199t's own reading of its code.
- **Outside R1's letter, inside a reader's prediction**: *"a delivery after the program chose the context it will switch
  to and before it calls `swapcontext` at all"*, in the program's own code. With that window in `gt.h` widened by a loop
  of 2,000 (lane sig-family-3's `gtw/gt.h`), Linux arm64 `-O0`, 20 runs each: **199t's runtime 20 `exit 139` with
  nothing said** (*"step 199s's 19 and 1, the prototype of this step 18 and 2"*, the body's words). No handler there
  interrupted a switch, so no *"aborts"* of R1's letter is falsified; but R1 was adopted on what a reader predicts of
  `gt.hero` mode 0 (§ The secondary question), and under *"aborts"* that reader predicts the stop's words every time,
  where the run dies silent as C alone does.

So *"aborts ... saying so"* is a promise one window inside its letter may break and no runtime can mend, and a reader
reads it wider than its letter: R2's fallback holds on both counts, the second measured. **The text R1 lands**:

> Where a signal handler of C's interrupted a `swapcontext` or `setcontext` before it loaded its target, a switch the
> handler makes naming either context of that one may abort the program before it switches, saying so, where this
> runtime saw both.

**Its price, re-run**: **+52 / +52 vendored** (10,426 / 10,615), the same as *"aborts"* in both tables, a lower bound,
real unmeasured. **It lands once 199t is on `main`**, on its own clock, owing nothing to the main question; R3's
instrument stands (a check pairing *"before it switches"* with `sigguard.c`'s *"so the program stops here, before the
switch"*, the four refused 2871 goldens its cases), and so does R3's note that the push carrying it publishes the site.
The warden's *"no sentence"* stays registered against it, as before.

### What the landing owes (R13)

Each item names what judges it; every one is run on Darwin arm64 and Linux arm64 at the run form's four builds unless it
says otherwise, and the vetoes are read again on these runs and no others.

**The route's two changes, as a landing builds them**

1. **P1 for every signature**: no record on C's stack; the arguments in the registers the C ABI gives them (eight
   integer, eight floating), a pointer to those C passed on its stack, the result back by its C type's own convention (a
   register pair, a floating register, the memory `x8` names). Judged by the alternation's level (64 bytes at `-O2`, the
   prototype's) and by the ffi-pragmatist's `cbs.c` `wide` signature (10 integers, 2 doubles, a 24-byte record each way).
2. **P4 as a landing builds it**: a decision stack per thread, read from the thread pointer without a call
   (`TPIDRRO_EL0` here, `TPIDR_EL0` in Linux), CFI on the stub's two switches, ASan's fibre annotations on them, a nested
   decision (a handler's callback while one is being decided) made in place, the reserve at 16 bytes. **Judged by the
   critic's `depth.sh` and `leave.sh` at all four builds on both platforms**, the alternation no shallower and a single
   callback's smallest room no larger than the base's at the same build: **the sanitized levels measured under P4 for
   the first time, which is the ffi-pragmatist's class's condition.** The runner's tail branch (P1c: 48 bytes a level,
   5,438 here, 5,437 in Linux) is not needed to close the band and is the landing's to take or leave, measured.
3. **The 368 bytes**: the reserve's refusal makes no call on C's stack before its switch (P4's refusal on the decision
   stack, or the alternate stack's bounds read once a thread); judged by the critic's watchpoint command
   (`out/lx-368-watch.txt`) and the alternation's count at Linux `--sanitize -O0`, n 1,000 to 100,000: 0 bytes.

**Panel 258's R2 across the switch**

4. **`main` merged first** (214a to 214d; the critic's three conflicts, `callback_thunk.hero`, `ctype.hero`,
   `guarded_names.hero`, resolved by the lane, never copied from the critic's scratch; and the switch wrappers'
   `rebind_jump.c` and `sigjump_save.c`, which 199s and 199t touch, if lane sig-family-3 lands first). **214d's three
   one-stack checks taught (b'')'s stacks**: crossing a door's switch record and an entry's by their identity
   (`HeroCbDoor.rec_at`, the entry's record), each frame bounded by the stack it stands on (`hero_cb_bounds_of`), never by
   an order of addresses, the walk's `sp > walk->target` among them; the thunk's mark where that walk reads it. **Judged
   by `uwx.hero`'s live count at exit, never by 214a's golden alone**: 0 on the thread's own stack with (b'')'s switch, as
   214d alone reads, both platforms (Linux unrun so far), and what it reads on a static array's and a `malloc`'d block's
   said in the case's header (11,000 under 214d alone, by its one-stack rule). Its price measured with the route's (214d's
   own +43 instructions a callback over no R2, by its commit body, read).

**The room, its words, its count**

5. **`frame.c`'s abort words name the stacks** wherever any is counted (as built they say *"the room large values take
   off the stack is full"* while stacks hold 0.8%, 0.1% and **43.8%** of the room in the four cases; `cbstack.c`'s own
   words name them only where a stack's own mapping overflows): the warden's third finding, a §4.17 false cause,
   `blocking` if it landed as built.
6. **The four signal cases re-pinned under w1's rule**, the rule written in each header (here: 2,047 → 2,031, 963 → 956,
   2,047 → 2,045, 2,046 → 1,149 at 217g with the guards counted; re-read under R11's rule), and **R11's rule stated in
   `cbstack.c` and measured**: `held.hero` with the guards counted and uncounted, both platforms, at the landing's stack
   layout; **the count of suspended callbacks a correct program reaches**, the warden's w1 condition, run or answered by
   w1b.

**The cost**

7. **Toward (b')'s +133 a callback, or the measured reason it cannot get there.** As built +310 at `-O2` here (Linux +277
   by lldb's count, +15.8 ns by its clock); the page size read once (`hero_cb_size_wanted` asks `sysconf` at every
   callback: +243), P1 (+237), P4 (+255); **by arithmetic, unrun**: one decision for the entry and the question, and one
   thread-local carried in the entry, about +130 to +150; the floor no prototype went under is `hero_cb_switch`'s 12
   instructions and P4's stub's 27. If the landing stays above +150, lldb's count by function (`lldbp/count.py`) says
   what stands. **Per C call**, +109 inside a callback and +9.7 outside every one, untouched by any prototype, measured
   again. Panel 104's recursion at 0.0%, held.
8. **The compiler is not slowed, measured**: it hands C a function (`hero_thread_spawn_sized`, the sitting's finding),
   so under `callback_door.hero` every bound call of its own goes through a door (read; its emission under (b'') unread):
   `tests/harness/latency.hero compare` of the compiler before and after (CLAUDE.md § Verification), and the eleven
   examples that declare `hero_thread_spawn` timed beside it.

**The spec and the records**

9. **c1 and `spec-w1` in the spec**, with R1's *"may abort"* if it has not landed first: each applied by its anchor, line
   438 holding panel 259's, panel 257's and, later, panel 262's R1; one `--refresh` for the real count of what lands (+81
   vendored for the three); the four pins and the ledger's row; the `spec` suite, the net's own tests; **c1 lands only
   with items 2, 12, 14 and 15**, since without them it is false for the runtime's frames before the switch, for a
   function value's call of C, and on x86-64; the site's build, and the push asked of the author
   (`spec/heroes-spec.md` is in `deploy-site.yml`'s `paths:`).
10. **The stale notes R5 named**, rewritten to say what the route reaches: `callback_guard.hero:28-30` (the compiler and
    eleven examples hand C a function), `stack.c`'s note of step 199i, `thread.c`'s guard; `cbstack.c`'s head, which
    calls itself a prototype; design.md's Coroutines row (`:3642`) given the warden's dated line.

**The goldens per shape**, `run` goldens `fixedbugs-<n>-*` annotated in their sources, judged by the counting canary's
count, never by `--sanitize`'s silence

11. **The canary**, kinds 4 (`malloc`) and 6 (a static array), the critic's sizes and levels: 0 bytes, told. **Shape
    D**, as c1 states it: the bytes below compared, inside the program, with those the same C recursion writes when C
    calls it directly, equal, and the program's answer right (its counts differ by platform: 81,424 here, 41,957 in
    Linux). **The alternation and the band**: right with 0 bytes at the base's deepest n at each build, told with 0
    bytes one past; a single callback entered with the base's smallest room, right. **`csh.hero`**: `both: 10022002` at
    the plain levels, the sanitized ends the base's. **The static array**, told (the base dies 139 or 135 in Linux with
    nothing said, and hangs here). **The defect's reproducers**, `malloc.hero` sized to return among them (R5), and
    `guarded`, `bare`, `thread`. **`uwx`** (item 4). **`held.hero`**, told in the stacks' words.
12. **The shapes beside them** (CLAUDE.md § RUN IT: a repair is attacked at the shapes next to the one that provoked it):
    **`csh.hero` with `needstack` and the yield reached through a function value**, right with the door applied there or
    refused in words; **a callback suspended on one thread and resumed on another**, right or told; each a golden.
13. **The 187 signal-guard cases** (or their number at the landing) at the four builds, both platforms, on the landing's
    runtime: 2871's seven among them, the four of item 6 re-pinned, none else moved. Lane bpp ran them at 217f here and
    with 217g's runtime copied mid-run in Linux: neither is a run of one tree.

**The platforms**

14. **Linux x86-64**: the SysV switch and door switch (the same three `DW_CFA` expressions over `rbp`; the
    compiler-engineer's estimate, about 25 lines), run in the emulated container or the CI's leg, every item above that
    is a run. (b'') compiles to the base there today, and so does the defect.
15. **Windows x86-64 owes the arm, not a qualifier.** The box answers `ssh` from this Mac again since about 00:00 (the
    coordinator's log: Tailscale on, the box's timer to about 04:00, the box given to lane ci-windows), so a Windows
    fact is runnable now and stays an inference until it is run. By reading, (b'') compiles to the base there, so the defect stands on
    Windows wherever C switches by hand onto a block with nothing of no access below (a fibre from `CreateFiber` gets a
    stack the system assigns, the historian's verified § 6.9; a guard below a fibre's stack: recalled). Windows owes: an
    x86-64 switch and door switch for PE/COFF whose unwind data (`.pdata`/`.xdata`) describes them, so the system's
    unwinder and a C jump over callbacks cross them; the thread information block's stack base and limit moved at each
    switch and back at each door, so `__chkstk`'s probes and the system's overflow handling judge the stack the frames
    stand on (recalled, not read: `__chkstk`, SEH's unwind data, whether the CRT's `longjmp` unwinds on x64; the
    ffi-pragmatist's § 14, the compiler-engineer's § 16); the runtime stack's guards made by `VirtualAlloc` or
    `VirtualProtect`, its run-out told by the runtime's guard there (how that guard finds a range: unread); a known range
    read from the thread information block where a fibre's bounds stand in it. **Run on the box**: a hand-switched heap
    block's canary (Windows has no `makecontext`: a model with its own switch, and a `CreateFiber` fibre beside it),
    `csh.hero`'s model on that switch, the alternation and its band, `uwx`'s jump; then the CI's Windows leg after the
    push. A § 9 qualifier instead would say a program may write over memory it does not own on one platform, which the
    sitting refused under §1.12 on every platform.
16. **The CI's four legs after the push**, and the census of emissions: a program that hands C no function emits the
    same C but its sources line (`callback_door.hero`'s head says so; the critic's `gt.hero` read it so), the compiler
    and the eleven spawn examples moving, named in the closing commit.

**What waits on the landing, and what does not**

17. **Panel 262's held sentence** (its R1, lane land262's step 215a, held at the coordinator's word of 15:47 for this
    sitting's repair): it lands after this route's `malloc` goldens are judged by the canary's count, which is 262's
    R2(a) for `so`'s `malloc` half; both texts on line 438 by anchor, never by a merge's hand; or R8's correction under
    262's verdict, read by the author.
18. **Panel 263's R1, *"may abort"***: after step 199t is on `main`, waiting for nothing else (§ Step 199j's sentence).
19. **Decision 2902's `## Prior art`**: cgo and OCaml 5 as the historian verified them, written when a route is
    ratified, after their pages are re-read (`.claude/rules/records.md` § And the record says whose idea it was); OCaml
    5 is (b'')'s own shape (C on the system stack, later callbacks on the current fibre).

### The blind reading, registered (nothing paid)

§ 9 and § 13 now both move in the texts a landing carries, so the llm-ergonomist's blind reading stays registered for
the author to authorise, with these arms: **`now`**, `main`'s spec at the landing; **`adopted`**, `now` with c1, w1 and
R1's *"may abort"*; **`rival`**, `adopted` with c2 for c1. Programs: the sitting's (the seven 2871 cases, `gt.hero`
modes 0 and 4, two controls), and shape D, the alternation, `csh.hero`, the canary and `held.hero` (w1's own row); five
readers an arm and a verdict session, panel 262's runner and labels. **Its size, an inference from panel 262's run**
(0.376 USD a session): about 31 sessions and 12 USD for three arms. The warden's registered predictions stand whole;
its row *"w1's own row"* reads the same under (b'').

### Predictions registered before the landing

- **P4 at the sanitized levels**: the alternation's deepest right n no shallower than the base's at `--sanitize -O2`
  and `--sanitize -O0` on both platforms (here 3,270 and 774; Linux 3,272 and 813), and a single callback's smallest
  room no larger than the base's. If either fails at any build, the ffi-pragmatist's class stands there and the route
  is not put for ratification.
- **The 368 bytes**: 0 at every n under P4 at Linux `--sanitize -O0`.
- **R2 across (b'')**: `uwx` reads 0 live blocks at exit on the thread's own stack with the switch, both platforms.
- **The cost**: under +160 instructions a callback at `-O2` here with the merged decision; if not, lldb's count names
  the function that holds the rest.
- **`held.hero` with the guards uncounted**: at least the base's 9,000 suspended callbacks held before the told abort,
  both platforms.
- **The blind reading, if run**: under `adopted`, at least 7 of 10 readers predict shape D runs on without a told end;
  under `rival`, at least 7 of 10 predict it may write below and run on; under `now`, at most 3 of 10 predict either.

### What is open and unrun

- **P4 at the sanitized levels**, and P1 and P4 beyond one integer argument, one decision stack and Darwin's and ELF's
  syntax; the 368 bytes under P4; R2 across (b'')'s stacks, and its Linux run at all.
- **Linux x86-64 and Windows**: unbuilt and unrun by everyone; an Intel Mac and musl, the same.
- **The four signal cases as one tree in Linux**; `gt.hero` under (b'') in Linux; the 187 cases after P1 and P4.
- **A real copy-stack library** (libco in shared-stack mode) and **a conservative collector** under (b''); **a C
  function reached through a function value**; **a callback resumed on another thread**.
- **The count of suspended callbacks a correct program reaches**; `held.hero` at 217g and with the guards uncounted.
- **The compiler's speed under (b'')**, the eleven spawn examples' cost, and the cost with the merged decision.
- **c1's, w1's and R1's real count**; the blind reading.

### For the coordinator

- **The advance consent is not applied**: no route is adopted; the author is owed the result in ten lines, and R1's
  *"may abort"* is the one text this amendment adopts for them to read.
- **Step 199t before R1**: R1 lands on `main` once lane sig-family-3's 199s and 199t are merged and judged.
- **The landing lane, if the author asks for it**, starts from `main` and takes `lane-bpp`'s seven commits by merge, not
  from the critic's merged scratch; the critic's prototypes are in `programs/critic/third/` (`alt-p1.c`, `alt-p4.c`,
  `cb-p4.c`, `rt-p-cbstack.diff`) as measurements to reproduce, never as code to copy.
- **`d-p263-unwind-address-order`** reads against `main` now: 214d stops by the frame's identity (*"Never `CFA >=
  target`"*, `unwind.c:643-651`, the critic's reading), while its walk still reads `sp > walk->target` as passed (the
  critic, § 7); the draft's stop half is answered, its walk half stands, and item 4 is where it is closed for (b'').
- **Nothing of this amendment ran a program**: its one build is the seed's compiler, and its one instrument
  `heroes measure`; the files are `.claude/worktrees/panel263-scratch/amend/` (`apply.py`, the seven `spec-*.md`,
  `measure-variants.txt`, `seed-build.txt`).

### The author's word on the cost, 2026-11-28 at about 13:25

Given in the conversation after lane bpp-land measured route (b'') with P1 and P4 at **+289 instructions a callback** at `-O2` on this Mac (step 221f, re-measured after 221m), against (b)'s +284, the ceiling the compiler-engineer's condition (7) on (b) named, and the amendment's registered prediction of under +160. The author's words, meant as: *between 284 and 289 there are 5 instructions, which seems negligible to me; we can widen the ceiling to 300: little changes, and the solution stays robust.* So **the cost a callback may take under the route is +300 instructions at `-O2` on this Mac**, by the author's decision, in place of (b)'s +284; the prediction of under +160 stays registered and is scored as failed (+289), and R13's item 7 owes no further saving. CLAUDE.md § Precedence (the author's amendment of 2026-11-22: the most robust solution always wins) is what this applies: the cost is no seat's soundness veto, and the critic and the synthesis read every other veto again on the lanes' runs as R13 says.

## Amendment of 2026-11-29: every veto read again on what the landing built

**Resolution adopted: provisional — author ratification pending.** **On the main question no route is adopted, a third
time; and every veto that still stands now stands on a named defect or a named text, each with the run that would lift
it, none on a finding against the route.** Read on the lanes' runs since the first amendment (lanes bpp-win,
bpp-winedge, winfibre, bpp-hmc, sigdoor, sig5, route-sig, cposix, r264, as8 and costcut, and the completeness critic's
fourth and fifth readings), route (b'') **lifts the ffi-pragmatist's veto on `csh.hero` at every build run, its class in
the band on three platforms, in the stacks C leaves by a jump or a `setcontext` the runtime sees, and in the
never-allocating watchdog (`d-lane-sig4-3`); the compiler-engineer's class for bytes below a stack at the eight arm64
builds, with R13 item 11 restated (R15); and the spec-warden's ground wherever it was run.** What stands, on `main` at
**`a1d66991d`**, the integrated tree: **the spec-warden's veto by its letter** (neither c1 nor `spec-w1` is in the spec:
R13 item 9 unbuilt); **the ffi-pragmatist's class at two open `blocking` drafts the lanes found and `main` does not
repair** (`d-lane-cposix-2`, a correct program refused in Linux arm64 under `--sanitize`; `d-lane-route-sig-1`, a
correct program refused, killed or hung on this Mac at every form, repaired on lane route-sig2's branch and not on
`main`); and **the compiler-engineer's class on native x86-64** (D: no case of `main` holds `helper.hero`'s shape,
so the CI's leg cannot judge it). Beside the vetoes, E is ruled told (R16), its golden owed. CLAUDE.md § 4 and
§ Precedence bind this amendment as they bound the sitting and its first amendment: what lifts every seat's veto is
adopted, or nothing is, and a veto lifted by a condition is lifted only with that condition built. **(b'') does not lift every veto on `main` today, so it is not adopted** (R14). It stays ranked
first, R23 is what remains of R13, and when R23 stands the critic and the synthesis read the vetoes once more and the
route goes to the author. Eight questions left open by the first amendment and the critic's fifth reading are settled
here (R15 to R22), and **the integrated tree's verdict** is the CI run 46309685007, whose cases are listed per veto
below for the coordinator to read when it ends.

Drafted 2026-11-29 from about 22:20 (`date`: 22:28 at the first write) by the synthesis's clerk, from the coordinator's
brief (`.claude/worktrees/rebel-scratch/coord/panel263-amend2-brief.md`), having read whole the sitting's first amendment
(R9 to R13 and the author's word on the cost), the critic's fourth and fifth readings (`263-reports/critic-land.md`,
`critic-win.md`), the reports `bpp-win.md`, `bpp-winedge.md` and `winfibre.md`, the closings and drafts the brief names
(`coord/closing/`, `coord/issues/`), and the coordinator's log (`coord/agents-live.md`) from the line *263 critic's FIFTH
reading* on. **What it ran, and nothing else**: `git` reads (`log`, `show`, `ls-tree`, `grep`, `merge-base
--is-ancestor`) on this checkout, two `gh issue view` reads (defect 2913 and decision 2902, both `OPEN`), `grep` and
`shasum` over files, and arithmetic over lane costcut's run files. No
sub-agent, no paid run, no build or run of any program, no commit, push, merge or GitHub write, and nothing outside the
repository's root but three temporary copies, removed (§ For the coordinator). **Every program outcome below is a lane's or the critic's, cited, never this amendment's**; a fact no
report holds is written *unmeasured*.

### The ground: which tree each run stands on

The vetoes are read on lanes' trees, each named; **a lane's tree is not `main`**, and the integrated tree is judged
only by the CI run named last. In the order things happened (`coord/agents-live.md`, lines 727 to 813):

- **The critic's fifth reading** (2026-11-28 from 19:23): lane bpp-land at **`aa97c6b3b`** (step 221v, lane bpp-win's
  tip, stage 2 `sources 6db4796626c578a5`) against `main` at **`798281fc8`** (`sources 4d1480f26a99eb0f`), this Mac and
  Linux arm64; Windows read from lane bpp-win's box files, against `main` at `3dd4206de`.
- **Lane bpp-winedge** (the box, 2026-11-28): route `aa97c6b3b` against `main` `798281fc8` and the old `3dd4206de`.
  **Lane winfibre** (the box, 2026-11-29 to 00:34): `main`'s own commits from `3a4e73863` to `798281fc8`.
- **Lane bpp-hmc**: steps 221w (`ee679061a`), 221x (`f2571500e`), 221y (`32a4143bf`) on lane bpp-land; its gate on
  `32a4143bf`, `sources 204566bc0ca80dac`, both arm64 platforms.
- **Lane sigdoor**: step 228a (`d900308ee`) on lane sig4 (`90682b99d`) with lane bpp-land `aa97c6b3b` merged. **Lane
  sig5**: step 229a (`d48c81c23`) on lane sig4.
- **Lane route-int** (2026-11-29, 00:57): lane-route at `43ab59458`, lane bpp-land `32a4143bf` with lanes sig4, sigdoor,
  sig5 and `main` `829f2f85d` merged. **Lane route-sig**: steps 232a (`b20551ad4`), 232b (`e2a6cf950`), 232c
  (`672535d9a`), 232d (`da4c63aa2`) on lane-route.
- **Lane cposix**: step 234a (`df52c4bc0`) with lane-route `da4c63aa2` merged, gate on **`5a8fb141c`**, tip
  **`b5149f883`**, `sources 5ce639341163089b`; its *before* is lane-route at `672535d9a`.
- **Lane r264** (panel 264's R1 and R5): steps 233a to 233i over lane-route with lane cposix merged, gate on
  **`7e7aded97`**, `sources 3713fab2660b6bb8`. **Lane as8** (panel 264's R3): steps 235a to 235f, tip `f404a4b51`.
- **Lane costcut**: steps 238a to 238g, lane-route `b5149f883` merged at **`00d608c30`** (stage 2 `sources
  6aa856792bb55c3e`), its counts against `main` `991f06a12`.
- **The integration** (21:41 to 21:48 by the log): lane-route took lanes r264, as8, spec (236a to 236c), `main`'s
  `8cb5608ad` (lanes emitstamp, winshadow) and costcut (`390425812`), then step 241a; **pushed as `main` `a1d66991d`
  at 22:00**, runs heroes 46309685007, Deploy site 46309684992, CodeQL 46309685197. `git merge-base --is-ancestor` reads
  every commit named above on `main` (run here before 22:28), **but lane route-sig2's six** (240a `cdc4a29f1` to 240f
  `649b1addb`), which stand on `lane-route-sig2` alone.
- **What nobody has run on `a1d66991d`**: any program of the vetoes. Its verdict is the CI run's (§ The integrated tree's
  verdict), and its callback cost is unmeasured by the author's choice of about 22:04 (`coord/before-tag.md`: asked again
  just before the tag).

### The first amendment's predictions, scored

- **P4 at the sanitized levels, no shallower than the base, no room larger**: **held**, on both arm64 platforms at the
  four builds (the critic's fourth reading at `aabd61009`, its fifth at `aa97c6b3b`), and now against the older base too:
  3,275 at `--sanitize -O2` where `8e818cf9c` read 3,270 (`critic-win.md` § 6.1); deeper again on lane cposix's tree.
- **The 368 bytes: 0 under P4**: **held**, 0 in every counted canary, `helper` and reproducer run on this Mac (48 of 48)
  and in Linux arm64 (28 counted; the other 20 ASan's own end, uncounted) (`critic-land.md` §§ 2.2, 3.3).
- **R2 across (b''): `uwx` 0 live blocks at exit on the thread's own stack, both platforms**: **held** at the four builds
  on both (fourth and fifth readings), and again after lane cposix found its own change reading 11,000 and repaired it
  (`hero_cb_door_frame`, its closing).
- **The cost, under +160 instructions a callback at `-O2` here**: **failed**, scored once already by the author's word
  (+289); by lane wincost's one definition it is +244 here on lane costcut's tree (R18).
- **`held.hero` with the guards uncounted: at least the base's 9,000**: **held**, told at 13,107 here and 15,420 in
  Linux arm64 (`critic-land.md` §§ 2.4, 3.3), where the base runs 100,000 (R22).
- **The blind reading**: unrun; the author has not been asked for it since (none of the log's lines from 727 on names
  it for panel 263).

### Each seat's veto, held to what the lanes built

**The ffi-pragmatist.** Its veto of (b) as stated, on `csh.hero`; its class, a correct program refused.

| what | the runs, and the tree each stands on | verdict |
|---|---|---|
| **`csh.hero` and `cshv.hero`** (its veto's own ground, and the yield through a function value) | the fifth reading, lane bpp-land `aa97c6b3b` against `main` `798281fc8`: the lane the base at every build on both arm64 platforms; Linux `--sanitize -O2` right 3 of 3 on both sides since step 221s (`a518bc1a9`, the door's C side kept off ASan's fake stack), `--sanitize -O0` `task stack overflow` 3 of 3 on both, the base's own; x86-64 `-O0` and `-O2` right, emulated (the fourth reading at `aabd61009`; lane cposix at `b5149f883`); Windows' model `wcsh` right on the box (lane bpp-x64, read in `critic-land.md` § 6) | **lifted**, with 221s built; x86-64's sanitized builds unrun anywhere (no x86-64 sanitizer runtime in the image), the CI's Linux x86-64 leg the first |
| **the band**: the alternation's deepest and a single callback's smallest room | `aa97c6b3b`: no build shallower and no room larger on both arm64 platforms, the sanitized builds deeper than `main` (`critic-win.md` § 6.1); lane cposix `b5149f883` deeper still at the eight (this Mac 5,460 / 1,488 / 4,094 / 1,091, Linux 5,460 / 1,637 / 4,094 / 1,169 at `-O2` / `-O0` / `--sanitize -O2` / `--sanitize -O0`), rooms the same or smaller; x86-64 `-O2` and `-O0` 5,460 and 1,637, emulated; **Windows**: kind 4 no shallower and no room larger at the four builds (lane bpp-win, `aa97c6b3b`); the fibre's `-O2` edge the edge's own motion, route against the old base indistinguishable over 30 rounds (Mann-Whitney U 533.5 of 900, p 0.21) and far deeper than `main`'s tip at `798281fc8` (1,694), lane bpp-winedge | **lifted**, with P1 and P4 (221a on), 221q and 221u (Windows) and 234a (C on POSIX) built |
| **`main`'s own fibre loss on Windows** (`d-lane-winfibre-1`, `blocking`) | 2,546 to 2,548 deep at `3dd4206de`, 1,695 to 1,700 at `798281fc8`, three commits of the trunk each adding 16 bytes to the thunk for a mechanism that does nothing on Windows (lane winfibre, the box); the route's tree `aa97c6b3b` reads 2,543 to 2,552 and 1,092 to 1,093 at `-O0` | **not the route's**, and lifted on the route's tree; **the trunk's reading after the landing is owed**: the draft's reproducer on `a1d66991d` on the box, no shallower than 2,546 at `-O2` and 692 at `-O0` (R23) |
| **E**, a callback resumed on another thread | `xr`, `xr2`: `main` right only by not seeing the move, its callback count false by one a round; `xe`, the same thread *entering*, refused on both sides at every build (fifth reading, § 3.2) | **told, not a correct program refused** (R16); its golden is owed |
| **the held stacks** | `hm` released by 221t (`a4ee5f078`); `hmc` by 221w (`ee679061a`); two callbacks nested on a coroutine's own stack by 221x (`f2571500e`): `left 20000` at 64, 256 and 1,024 KiB, the four builds, both platforms (lane bpp-hmc, gate on `32a4143bf`); **still held, as w1 says**: `held.hero` (coroutines C never resumes) told at 13,107 / 15,420 where `main` runs 100,000, and a `swapcontext` whose saved context is never resumed, told at 3,855 / 4,032 at 256 KiB (lane bpp-hmc: *"`main` unrun on it"*) | **lifted where C leaves the callbacks by a jump or `setcontext` the runtime sees**; for callbacks suspended for good, **lifted only with w1 in § 13**, the price the seat accepted under w1 (the first amendment; its § 17: (b) *"needs § 13's held-memory sentence to name it"*), and w1 is not on `main` (R22, R23) |
| **the never-allocating watchdog** (`d-lane-sig4-3`, the fifth reading's `wcb`) | repaired at `d48c81c23` (229a), its sanitized half by `d900308ee` (228a) and `b20551ad4` (232a) | **lifted, its condition built** (R19) |
| **`d-lane-cposix-2`** (`blocking`, open): the third shape of `fixedbugs-a-jump-out-of-a-handler-interrupting-a-callback-gives-its-records-back`, an alarm inside a `SA_NODEFER` handler a jump leaves, refused in a handler's words | Linux arm64 `--sanitize` (`-O2`), 10 runs each: lane-route `672535d9a` 5 refused, lane cposix (234a) 2; plain and `--sanitize -O0` unrun by that lane; lane r264's gate (`7e7aded97`) read `callback` 71 and 0 on both platforms, one run a build, which a refusal in two runs of ten need not meet; `main` before the route unrun on it | **STANDING**: a correct program by panel 262's R1 refused in false words, the shape's records the route's own; lifted once repaired, or shown `main`'s before the route, by ten runs or more a build at both sanitized builds in Linux arm64 on `main` |
| **`d-lane-route-sig-1`** (`blocking`): a watchdog on `main`'s thread beside a second thread | **at every form on this Mac, not under `--sanitize` alone** (step 240a's body: 0 of 48 runs right over its shapes on lane-route's runtime `da4c63aa2`, 58 of 58 after); its cause Darwin's `longjmp`, which gives the saved mask to every thread by `sigprocmask`; repaired at `cdc4a29f1` (240a) **on `lane-route-sig2`, not on `main`**; the draft: the same on `43ab59458` (lane route-int's tree); `main` before the route unrun on it | **STANDING on `main`**; lifted once lane route-sig2 lands with its gate (R21) |
| **panel 264's R3's known cost** (a coroutine abandoned for good while a handler on it is away; defect 2522's correct inline jump, refused one step sooner) | lane as8, `6f5419690` and on (R20) | **not this sitting's veto**: no seat of panel 263 cast one on a handler's state, and the route does not make it (a callback +0 by lane as8's count); put to the author (R20) |

**The compiler-engineer.** Its one veto is of (c1), which nothing here touches: **untouched**. Its class, bytes below a
stack in a shape the route claims, and its seven conditions on (b), held to (b''):

| what | the runs, and the tree | verdict |
|---|---|---|
| **bytes the runtime writes below a stack** (the canary's kinds 4 and 6, `helper.hero`, the defect's reproducers) | 0 in every counted run on this Mac (48 of 48) and Linux arm64 (28 counted), every counted run on x86-64, emulated (the fourth reading, `aabd61009`); the 368 bytes gone | **lifted on both arm64 platforms** |
| **D: `helper.hero` at x86-64 `-O2`** | silent `exit 139` under Rosetta at `aabd61009`; a C program with no runtime dies the same way there, and one `push`, `mov` or `call` into the guard is delivered (fifth reading, § 2); after lane cposix's change the emulator tells it (its closing, one run a side); **no native x86-64 run, and no case of `main` holds `helper`'s shape** (`git ls-tree` of `main`'s run cases: no name of the route's with *helper*), so the CI's leg cannot judge it | **STANDING on native x86-64**, the emulator's by every run that exists; lifted once a run golden of `helper`'s shape (a recursion in a function the callback calls, its address never taken, on a coroutine's stack as `helper.hero` makes it, `CO_N` 9,000 to 100,000) is told on the CI's native Linux x86-64 leg at `-O2` |
| **one past the alternation's deepest** (R13 item 11) | lane cposix, watchpoint a word, the eight arm64 builds | **lifted at the eight arm64 builds under the item as restated** (R15); x86-64 and Windows owe the writers named, and a callback with an argument in memory owes its run (R15) |
| **(1) the spawn doors run in place** | built by lane bpp; every lane gate's fixpoint since (lane cposix: stage 2 and stage 3 42,520,265 bytes equal; lane bpp-hmc 42,271,608) | **lifted** |
| **(2) CFI on every switch, and panel 258's R2 across the stacks** | CFI: lldb crosses both switches to the coroutine's entry at the four builds on both arm64 platforms, before and after C on POSIX (lane cposix), the stub then returning straight into C; R2: `uwx` 0 / 11,000 / 11,000 at the four builds on both arm64 platforms (`aa97c6b3b`; and `b5149f883` after lane cposix's own repair), and at x86-64's plain levels, emulated; **Windows**: R2 is POSIX's, panel 258's Windows arm open, ratified *"as this sitting wrote it"* (fifth reading, § 5.1); C's jump crosses the doors at exit 0 on the box (lane bpp-win); `uwx`'s case and defect 2924's skipped there for `R2_ON_WINDOWS` (221r; 241a, `a1d66991d`, after `d-lane-costcut-1` read 12 and 23 blocks live there) | **lifted on POSIX**; on Windows nothing to cross, as panel 258's text gives; its Windows arm is panel 258's open item, owed by an issue (not searched on GitHub here) |
| **(3) the signal-guard cases** | the family's run forms 0 failed on both arm64 platforms in every lane gate since: lane sig5; lane route-sig (`da4c63aa2`); lane r264 (`7e7aded97`, at the four builds and under Guard Malloc on this Mac: `unwind` 9, `fixedbugs-287` 19, `-2522` 25, `-27` 95, `-285` 16, `-2848` 6, `-2494` 15, `coroutine` 155 / 143, `fixedbugs-2913` 10, `-2918` 3, `-2919` 44 / 27, `callback` 71) | **lifted on the lanes' trees**; the integrated tree is the CI's |
| **(4), (5) the sanitizer's fibre annotations** | built; lane sigdoor's 228a holds every signal but a fault's across each switch under the sanitizer: defect 2873's open switch 76 of 400 to 0 of 400 at Linux `-O0`, 116 to 0 at `-O2`, 2 to 0 and 3 to 0 here, 200 runs | **lifted** |
| **(6) a bound on held stacks, its words** | built; the told end names the stacks (*"... while 3855 callbacks C called have not returned, 3855 stacks this runtime gave callbacks holding 1073725440 bytes of it"*, fifth reading § 3.3) | **lifted**; its rule is R22's |
| **(7) the cost** | R18 | **met at +300 on the three platforms counted, on lane costcut's tree**; no soundness veto, by the author's word |

**The spec-warden.** Its veto as cast: *"any route that leaves a callback's stack unguarded while § 9 stays unmoved"*.

| what | the runs, and the tree | verdict |
|---|---|---|
| **its letter** | `grep -c 'runs on the stack C called'` over `main`'s spec at `a1d66991d` reads 0 (run here); w1's *"and a stack this runtime gave them"* is not in line 438 (read) | **STANDING**: R13 item 9 unbuilt |
| **its ground, P4's clause** (nothing of the runtime's on C's block before the switch) | `td` at the probe's 256-byte floor at the four builds on both arm64 platforms (`aabd61009`) and on x86-64 emulated (`b5149f883`); **Windows**: 256 at the four builds, exactly 16 bytes below C's stack pointer, C's own return address and the stub's saved `rbp` (lane bpp-winedge, `aa97c6b3b`): a bounded frame of the runtime's, 8 bytes, which is its own condition on (b), *"nothing but a bounded frame before the switch"* | **met** |
| **c1's *"C that a callback calls runs on the stack C called the callback on"*** | `tdc` on the box, the thread's own stack and a `CreateFiberEx` fibre, four builds, both sides, 3 of 3: inside the stack C called on, the system's bounds naming it (lane bpp-winedge); Linux `--sanitize -O2` true since 221s; a function value's call through its door (`cshv`) | **met where run** |
| ***"running out of stack aborts"*** | told every run one past the deepest at the eight arm64 builds (fifth reading; lane cposix); x86-64 D (above) | **met on arm64**; native x86-64 owed |
| ***"where running out is C's"*** | R15: nothing below but C's own frames at the eight arm64 builds; Windows' 288 bytes at the sanitized smallest room are C's, ASan's poisoning `memset` in the model's own `_alloca`, the route's frames 128 bytes and more above (lane bpp-winedge's trace) | **met on arm64**; x86-64 and Windows as R15 says |
| **its third finding**, the room's words naming no stack | built (compiler-engineer (6), above) | **lifted** |
| **w1's condition** | R22 | settled there |
| **the counts** | c1 +23, w1 +6, both +29 vendored on the spec at `deca4f570f4bd3bd` (the fourth reading); `main`'s spec has moved since by lane spec's 236a to 236c (13,924 to 14,312 real by the coordinator's log of that lane); **re-counted vendored and real: unmeasured**, one `--refresh` with c1, w1 and R16's text applied together (R23) | owed |

**The historian** (advisory): unmoved; (b'') is the shape it verified for OCaml 5, C on the system stack and later
callbacks on the current fibre.

**So, per seat, on `main` at `a1d66991d`**: the ffi-pragmatist's veto on `csh.hero` lifted, its class standing at
`d-lane-cposix-2` and `d-lane-route-sig-1`, and lifted for callbacks suspended for good only with w1 landed; the
compiler-engineer's (c1) veto untouched, its class standing on native x86-64 (D); the spec-warden's veto standing by its
letter, its ground met wherever it was run. **No run shows a veto no named build could lift**, as the first amendment
found; what changed since is that every item but those marked STANDING above has its build and its runs.

### What this amendment adopts, and what it does not

- **R14, no route for the main question, a third time**: (b'') does not lift every veto on `main` at `a1d66991d`. The
  defect 2913 stays open and `blocking` (`gh issue view 2913`, read: `OPEN`), and by `.claude/rules/verification.md` § Bounded discovery the milestone's tag waits on
  it and on the `blocking` drafts above. **(b'') stays ranked first**, above (b), (c2) and (b') as the first amendment set
  them; **recommended to the author: no ratification yet, R23 built first**, its runs on `main`, then the critic's and
  the synthesis's reading of every veto once more, then the route put to the author.
- **R15 to R22**, the eight questions settled below, each in its own paragraph.
- **R23, what the landing still owes**: R13's items not lifted above, and what R15 to R22 add.
- **R10 to R13 stand**, as amended by R15 to R22; R1 to R8 as the first amendment left them.

### R15: R13 item 11 restated, *nothing below the stack but C's own frames*

**The item now reads**: *one past the alternation's deepest, at every build, told every run, with nothing below the
stack but C's own frames, each word below named by its writer.* **Why**: C's call into the callback writes C's own frame
before any code of the route runs, so no route can tell a callback before that frame exists (the critic's fifth reading,
§ 4); *"told with 0 bytes one past"*, as the first amendment wrote it, is unmet by every route on every platform, and
held to its letter it would rank nothing. What c1 promises is that what lies below is C's, which is what this asks.

**Measured, lane cposix** (`b5149f883`, against lane-route at `672535d9a`; `alt.hero` on a 256 KiB `malloc`'d
coroutine, `n` the deepest plus 1 and 51, 10,000 and 100,000; each word named by a hardware watchpoint a word, one lldb
session a word, the critic's `lx-49.sh` method), bytes below at the stop, after: **this Mac** `-O2` 17 (`c_again_` at K
8, 16 and 24), `-O0` 0, `--sanitize -O2` 0, `--sanitize -O0` 57 (`c_again_` at K 8 to 24 and 88 to 120, K 32 to 80
unchanged); **Linux arm64** `-O2` 1 (`c_again_` at K 8), `-O0` 1 (the same), `--sanitize -O2` 0, `--sanitize -O0` 33
(`c_again_` at K 8 and 72 to 96). Before it the thunk's frame stood below at five of the eight. **So the restated item is
met at the eight arm64 builds**, on lane cposix's tree; told every run, and nothing of the thunk's or the runtime's below.

**Where it is not yet met**: **x86-64**, told at both plain levels under Rosetta (one past, `-O2` 25 bytes, the lowest at
40; `-O0` 9, the lowest at 24; lane cposix), its words unnamed, the image having no debugger: owed on a native machine,
one word a session. **Windows**, told every run with C's own bytes below by lane bpp-win's reading (17 at `--sanitize
-O2`), the files holding the count and not the writer (fifth reading, § 1): owed, a watchpoint a word on the box (the
lane's own single-step tracer, `p/wtrace.c` of lane bpp-winedge, is one route; unrun for this). **And a shape beside it
nobody ran**: lane cposix hands C the trampoline only where every argument travels in a register, and *"a callback C
may pass an argument in memory ... keeps its thunk, whose frame bounds the copy"*; for such a callback one past the
deepest is unrun, and if the thunk's frame stands below there, the restated item is unmet for that signature and the
direct path for it (the stub reading the arguments at C's stack pointer on AArch64, above C's return address on System
V, the fifth reading's § 4 item 2) is owed. The run: the alternation with `wide`'s signature (ten integers, two doubles,
a 24-byte record) one past its deepest at the eight arm64 builds, a watchpoint a word.

### R16: E, a callback resumed on another thread, is told

**Ruled: R13 item 12's *"right or told"* is met by *told*.** A callback C suspends inside a call it made and resumes on
another thread is no correct program the route refuses: `main` refuses the same foreign thread *entering* a callback
(`xe`, both sides, every build, both platforms; panel 114's R4, defect 2492's *"the refusal itself is right"*), and runs
`xr` only by not seeing the move, its count of callbacks not returned false by one a round (lldb at the exit audit,
fifth reading § 3.2), the count the leak gate and the room's abort then trust. And the spec's own words: values cross a
thread only through `spawn`, `wait` and a mailbox. **A reading that held `xr` correct would hold `xe` correct**, and then
the refusal is `main`'s since panel 114, not the route's.

**The words, and where**, read on `main` at `a1d66991d` (`runtime/parts/cbstack.c`, `hero_cb_moved`, under its head *"A
CALLBACK RESUMED ON ANOTHER THREAD, TOLD (panel 263's R13 item 12)"*): *"panic: <the function>, which C called back on
one thread and suspended inside a call it made, was resumed by C on another thread: this runtime keeps a callback's
stacks with the thread that entered it, and cannot run it on another"*, through `hero_signal_stop`; asked at the first
act on the other thread, the return of the C call the callback was suspended in (`hero_cb_door_close`: `d->thread !=
&hero_cb_thread`) or its own return, **before anything is touched**. Its test is *any other thread*, one the program
started included, which the spec's same sentence covers: a callback's values moving to a thread the program started is
a crossing by none of the three.

**The spec**: since lane spec's 236a (`aca29b961`, on `main`), § 13 says the entry: *"a callback C calls on a thread
of its own aborts, saying it ran on a thread this program did not start"* (line 438, read). **The resumption it does
not say** (`grep -c -i resume` over `main`'s spec reads 1, the line's *"a coroutine it never resumes"*). **The text adopted**,
provisional, by that anchor, to land with c1 and w1: *"... saying it ran on a thread this program did not start**, and
one C suspends inside a call it made and resumes on another thread aborts there, saying so**."* Its count, vendored and
real: unmeasured, taken with c1's and w1's in one `--refresh` (R23). The critic's own wording (*"a function of the
program C calls back, or resumes, on a thread the program did not start aborts, saying so"*) is registered as the rival:
it says less than the runtime does, a resumption on a thread the program started being refused too.

**What item 12 still owes**: **its golden**. `git grep` of the refusal's words over `main`'s `tests/golden/` finds them
only in a comment of another case's source (`fixedbugs-a-raw-installed-watchdog-...`), so no case holds the told end.
Owed: `xr` and `xr2` (the critic's fourth reading's programs, `263-reports/evidence-fourth.tar.xz`) as run goldens,
annotated in their sources, refused in these words at the four builds on both arm64 platforms and skipped by name on
Windows (`makecontext`).

### R17: R11 sized as C's room at the entry (`d-lane-bpp-win-2`)

**Adopted, as a build to make and measure**: a runtime stack holds **the room C's stack had left at the entry**,
`here − lo` (C's stack pointer at the entry less the known range's lowest byte), never under 64 KiB, 8 MiB where no
range is known; its guards and its record's page as before. **Why**: it is what R11 already says in its own words, *"the
room C's stack gave the callback ... no callback has less room than the base gave it and none more"*, which the stack as
built does not do: sized as the known range's whole size, a callback entered deep in C's stack gets more than the base
gave it. And it is what makes the nested choice the same in every run: `hero_cb_decide` continues a nested callback on
its caller's runtime stack only where the room left below the door is at least C's room at the nested entry
(`cbstack.c`, read by the draft and the critic), and with the whole range on one side of that comparison the two sides
come within the motion of C's starting stack pointer in its reservation on Windows (the draft's question: unread why it
moves), so the room's nested twin reads *1919 ... 1 stack* in 29 runs of 30 at `-O2` on the box and *1791 ... 2 stacks*
in the thirtieth (lane bpp-win; 26 and 4 before 221u). With C's room at the entry on both sides, both are the program's
own frames (the critic's reading, unrun). **By the critic's reading it refuses nothing the base ran** (the base's
callback had exactly `here − lo` below it, and the 64 KiB floor stays): an inference, which the band's run settles. **Its
price**: every count of the room moves, on every platform (a held stack holds less), so every case pinned to one is
re-pinned: the 2752 and 2854 cases and their Windows twins, the loop of `longjmp`s that ends at the room's bound, and
the four signal cases R13 item 6 re-pinned. **The runs that lift `d-lane-bpp-win-2`**: the room's nested twin 30 of 30
at `-O2` on the box with one count; its POSIX twin's 240 runs steady as now (fifth reading § 6.4); the band at the eight
arm64 builds and the box's four, no shallower and no room larger than `main`'s; `held.hero` and the `hmc` sizes; the
re-pinned cases at the four builds on three platforms.

**The conservative resolution, recorded**: R11 as built, the Windows twin's pin taking either count. Not adopted: a pin
that accepts two told ends hides a choice resting on where the system put C's stack pointer, so the program's told end
would depend on the run; robustness ranks first. **A third route nobody listed** (CLAUDE.md § RUN IT, the option set):
the nested comparison asked against the stack's own floor rather than C's room, the stacks' sizing left alone; unbuilt
and unmeasured, for the landing to measure beside R17 if R17's band moves.

### R18: the bound of +300 instructions binds every platform the route switches on

**Ruled**: the author's +300 a callback at `-O2` binds **Darwin arm64, Linux arm64, Linux x86-64 and Windows x86-64**,
each counted by one definition against `main`'s own count on that platform at the same base: **lane wincost's**,
instructions the thread executes per callback between `wcost.hero`'s markers at `-O2`, `(pair 2 − pair 1) / 100`,
lldb's count on arm64 (`mcount.py`), the box's single-step tracer on Windows (`wtrace.c`), each tool calibrated (3, and
40 for ten calls of a four-instruction function). **Why**: the author's word was given on this Mac's number because it
was the only one counted (*"we can widen the ceiling to 300: little changes"*); the compiler-engineer's condition (7)
names a callback's cost, not a machine's; the route runs on four platforms, and Windows' stub does work AArch64's does
not (`xmm6` to `xmm15`, the thread block's stack fields: fifth reading § 5.3), so a ceiling held on one machine says
nothing of the program on another. **The conservative reading, recorded**: the author's letter, this Mac alone, at +289
by `/usr/bin/time -l` over 20,000,000 callbacks. Both are the author's to choose; the count below meets either.

**Measured, lane costcut**, on its merge `00d608c30` (lane-route `b5149f883` with steps 238a to 238g; stage 2 `sources
6aa856792bb55c3e`), against `main` `991f06a12` (lane wincost's base: Darwin 209, Linux 220, Windows 91); by this
amendment's arithmetic over the lane's files, which agrees with its log line of 21:44: **Darwin arm64 453, +244**
(`out/mac-after2.txt`: 45,301 and 90,600); **Linux arm64 447, +227** (`out/lx-after2.txt`: 44,701 and 89,400);
**Windows x86-64 370, +279** (`out/box-final2.txt`, after: 37,002 and 74,002; before, lane-route's runtime under the same
stage 2, 45,302 and 90,602, **+362**). **Under +300 on the three counted**, and on Windows only because of lane
costcut's cuts. **Unmeasured**: Linux x86-64, and an Intel Mac's (lane cposix's x86-64 runs were under Rosetta, whose
instructions are its translation's; the instrument is a native machine); and **the integrated tree `a1d66991d`**, by the
author's choice of about 22:04, asked again just before the tag (`coord/before-tag.md`). What moved on a callback's path
since `00d608c30`, by the lanes' own words: lane as8, *"a callback +0"* (502 here and 458 in Linux arm64 before and after
its step, on lane r264's tip with lane cposix, another base); panel 264's R1, *"0 per callback"* by its
compiler-engineer's estimate as the log records it. So the integrated cost near lane costcut's is an inference, not a
count. **Beside it**: a C call made inside a callback costs **+132.9 / +133.1** (lane cposix, `/usr/bin/time -l`, this
Mac; +109 when the first amendment cited it), under no seat's veto and no word of the author's, written so it is seen;
and a jump out of a handler costs +27 more under lane route-sig2's bounded walks (R21).

### R19: `d-lane-sig4-3` is a condition of the ffi-pragmatist's class, and it is built

**Ruled**: the never-allocating watchdog (a C loop calling back a Heroes function that never allocates, an alarm every
100 microseconds `siglongjmp`ing back to the loop's head, 20,000 times) is a correct program by § 13 as `main` holds it
and by panel 262's R1, which `main` before the route ran at every build on both platforms and the route refused in words
at the plain builds and killed under `--sanitize -O0` (fifth reading § 7): **the seat's class in its own words**, so a
condition of the route, not a defect beside it. **Built**: `d48c81c23` (229a: a handler whose signal lands while a
callback is decided is judged on the thread's decision stack, which `off_stack` now knows; no scan of the runtime
stacks' registry for a handler on the thread's own stack; the decision stack sized as the thread's own), its sanitized
half by `d900308ee` (228a, the switch's signals held) and `b20551ad4` (232a: under the sanitizer a jump onto another
stack the runtime knows is made from that stack, the C library giving the mask back before it moves the stack pointer).
**The runs**: the watchdog, 20 runs each, Linux arm64 `-O0` and `-O2` and this Mac `-O0`, 20 refused before and 20 right
after (lane sig5, its tree); the shapes beside it, 10 runs each on this Mac (`SA_NODEFER`, `signal`, `longjmp`,
`_longjmp`, `SA_ONSTACK`, an allocating callback, two threads, the raw install), right, or stopped at the jump in panel
258's words where the callback allocates; under `--sanitize`, the case (`run/fixedbugs-a-watchdog-jumping-out-of-callbacks-as-they-are-decided`)
clean 2 to 10 of 10 here and 0 to 10 of 10 in Linux arm64 (lane route-sig, 232a, on lane-route); and the run form at the
four builds on both platforms green in lanes route-sig's, cposix's and r264's gates, but once on this Mac at `--sanitize`
in lane cposix's, the case's own count printing 20,001 for 20,000, a race in its header's C (`d-lane-cposix-1`,
`adjacent`; 52 runs apart read 20,000 on each side). **So lifted, its condition built.** The critic's own count, 20 of
20 at the four builds on both platforms on one tree, has not run as one: owed on `main` (R23), cheap beside the rest.

### R20: panel 264's R3's known cost, a correct program refused

Lane as8 built R3 (steps 235a to 235f, on `main`): after every call of an `extern` function the emitted C asks whether a
signal handler of C's on the thread stands, and stops the program before its next line where one does
(`selfhost/emit/c_returned.hero`, `hero_c_returned` in `runtime/parts/sigguard.c`). **What it buys, measured**: `q8d`
(a handler's jump out of C's `malloc`), which corrupted glibc's heap 20 runs of 20 on the runtime before it, refused 26
of 26 in Linux arm64 and 16 of 16 here; `q8s`, its seen-save twin, which R1 alone let corrupt the heap 4 of 4, the same.
**What it costs**: **a correct program refused**, pinned as
`run/fixedbugs-c-returning-into-the-program-while-a-handler-left-for-good-on-an-abandoned-coroutine-stands-is-refused`
(its header, read on `main`: the handler's coroutine abandoned for good, its signal having interrupted `raise`, *"so the
program is correct by POSIX's letter"*; *"MUST BE REFUSED at `cr_run`'s return, a known cost of a correct program"*),
because at the return the runtime holds the same state for it as for a program an unseen save brings back; and defect
2522's correct inline jump, refused since the author's ruling B of 2026-11-20, now refused one step sooner, before
`escaped` is printed. Its instructions: 2 a return where no handler of C's has run, 36 here and 52 in Linux arm64 once
one has, +3 a handler's delivery, +0 a callback. Its residue: `q8o` (a handler judged ended whose signal interrupted C's
`malloc`), POSIX's undefined behaviour, unrefused.

**Ruled**: **not a veto of this sitting's seats**: no seat of panel 263 cast one on a handler's state, and the route does
not make the refusal (*"a callback +0"*). **Kept**, by CLAUDE.md § Precedence: robustness ranks first, and the runtime
cannot tell this program from one whose heap the next line corrupts, which is measured; a told end over a corrupted heap.
**Put to the author with this amendment**, because the author's reading of panel 264 (02:23) came before the cost was
measured (21:20): the recommendation is to keep it, its reason the 20 of 20 above. **What it owes the spec**: § 13 says
no return from C may abort (`grep -c 'returning into the program'` over `main`'s spec reads 0), so on `main` today a
correct program is refused in words no sentence of the spec announces; lane as8's two sentences
(`coord/as8-spec-draft.md`, A1 and A2) are lane spec2's to land by anchor, counted for real, before the tag.

### R21: what lane route-sig2 still owes

Lane route-sig2's six commits stand on `lane-route-sig2` alone, **none on `main`** (`git log main..lane-route-sig2`,
read): **240a** (`cdc4a29f1`, `d-lane-route-sig-1`'s repair: on Darwin a jump gives its buffer's mask to the jumping
thread alone, and an image's `sigprocmask` is the calling thread's; 0 of 48 right to 58 of 58 over its shapes, this Mac,
every form, lane-route's runtime `da4c63aa2` against its own); **240b** (`0430606db`: a jump or `setcontext` landing on
another claimed thread's own stack refused before it is made; before, a second thread ran `main`'s code on `main`'s stack
and the runtime said the false *"1 thread(s) never waited for"*); **240c** (`20c18cdc5`, **the bounded walks**: the
eight walks of route (b'')'s lists that had no bound, enumerated from `cbstack.c`'s 31 loops, each counted against what
the records can hold, past it a stop naming the walk; proven live by a tests' hook, `HERO_CB_TEST_HOOKS`, defined only in
the copy of the runtime the `special` suite's new check builds, so no program's runtime carries it: before, 4 of 4 deaf
to `SIGTERM` and killed at 65 s; after, 4 of 4 at exit 134 within a second; **+27 instructions a jump out of a handler**,
1,327 to 1,354, 2.0%, lldb, this Mac, `-O2`); **240d and 240e** (`8b8e0fc58`, `0d128d44a`: the decision stack's key
`hero_cb_dkey`, which the stub reads by name on Darwin, kept as an object, so a runtime compiled at `-O3` links;
`d-lane-route-sig2-1`, `blocking`); **240f** (`649b1addb`: the new watchdog case's `setjmp` round installs its handler
`SA_NODEFER`, glibc's `longjmp` giving back no mask).

**What it still owes, before `d-lane-route-sig-1` lifts on `main`**: its gate's Linux arm64 runs (240f's body:
*"Linux arm64 is the lane's next run"*), the rest of its gate as its brief sets it, its closings in `coord/closing/`
(none there when this amendment listed the folder, before 22:28), its drafts in closed form (`d-lane-route-sig-1`,
`d-lane-route-sig2-1`, and `d-lane-route-sig2-2`, `adjacent`), and the merge into `main`. **What it leaves unreached, said by its own bodies**: on
Darwin the mask a `setcontext` or `swapcontext` loads (by `sigprocmask` inside the shared cache, unexported); a
`swapcontext` landing on another thread's stack, and a landing on another thread's alternate or decision stack; and
whether `nest-CA`'s 7 h 37 min was such a cycle, unrun. **On `main` meanwhile**: `hero_cb_dkey` is declared at
`runtime/parts/cbstack.c:1511` without `used` (read), the line 240d repairs, so `special`'s `-O3` check is to be
expected red on the CI's Darwin leg, an inference from lane route-sig2's run on lane-route's runtime (unrun on `main`).

### R22: w1 stays the text, though the warden's own condition for w1b is met

**The warden's condition**, in its words: *"the seats' measured S and a correct program's count of suspended callbacks
passing 1 GiB ÷ S, which makes w1b (+20, a lower bound) the text"*. **Measured**: since 221t, 221w and 221x the route
gives back the callbacks C leaves by a jump or a `setcontext` in every shape run (`hm`, `hj`, `hjc`, `hmc`, two
nested, `left 20000`, R13 item 6's shapes); what it still holds is **callbacks suspended for good**, the case w1 names (*"a coroutine it
never resumes"*): `held.hero` (64 KiB coroutines), told at the 13,107th here and the 15,420th in Linux arm64 where `main`
runs 100,000 (`critic-land.md` §§ 2.4, 3.3), and a `swapcontext` whose saved context is never resumed, told at 3,855
here and 4,032 in Linux arm64 at 256 KiB (lane bpp-hmc). **So a correct program's count passes 1 GiB ÷ S, and by the
warden's own words w1b is the text.**

**Adopted nonetheless: w1**, counted against the room with the live stacks, its told abort at 1 GiB. **Why**, by
CLAUDE.md § Precedence as the author amended it on 2026-11-22 (*the most robust solution always wins ... the
spec-warden's vetoes yield to it*): w1b bounds held stacks by nothing but the system's refusal to map one, which with a
lazily committed `mmap` *"may never meet before an untold kill (Linux's OOM killer, as recalled, a question)"*, the
warden's own reading, *"less robust, so second"*; and panel 259's amendment made the abort ending a loop of abandonment
the told one whatever was abandoned. A told abort at a bound the spec states, over an end nobody tells. **What w1 costs,
said**: `held.hero` and the never-resumed `swapcontext`, correct programs `main` runs, refused at the bound in words;
the ffi-pragmatist accepted that price under w1 (the first amendment), so it is lifted only with w1 in § 13 (R23).
Beside it, an inference unrun: `held.hero`'s own C keeps a 64 KiB coroutine stack of its own for each callback it
leaves suspended (where it takes them from, unread here), so at the bound the program already holds about as much.
**w1b is recorded as the text the warden's condition gives**, for the author to choose; it is not this amendment's.

### R23: what the landing still owes, on `main`

Each item names what judges it; every run is on `main` (or a lane merged into it before the run), at the run form's four
builds on both arm64 platforms unless it says otherwise. **When every item stands, the critic and the synthesis read
every veto once more on these runs and no others, and the route goes to the author.**

**The spec-warden's letter, and the texts the route carries**

1. **c1 in § 9's last bullet** (`spec/heroes-spec.md:340-341` on `main`), **`spec-w1` and R16's sentence in § 13's
   line 438**, each by its anchor over `main`'s spec as it stands then (lane spec2's § 13 work, as8's A1 and A2 among
   it, landing on the same line); one `heroes measure spec/heroes-spec.md --refresh` for the real count of what lands;
   the pins and the ledger's row; the `spec` suite and the net's own tests; the site's build, and the push that
   publishes it (`spec/heroes-spec.md` is in `deploy-site.yml`'s `paths:`). **c1 lands only with items 2, 5, 8 and 9 below
   and the CI's native x86-64 verdict**, R13 item 9's rule (*"only with items 2, 12, 14 and 15"*) as it now reads.

**The ffi-pragmatist's class**

2. **E's golden** (R16): `xr` and `xr2` refused in `hero_cb_moved`'s words at the four builds on both arm64 platforms,
   skipped by name on Windows.
3. **`d-lane-cposix-2`**: repaired, or shown `main`'s before the route; judged by ten runs or more a build of the case's
   third shape at `--sanitize` and `--sanitize -O0` in Linux arm64, every one right.
4. **Lane route-sig2 merged with its gate** (R21): `d-lane-route-sig-1` and `d-lane-route-sig2-1` closed; its cases at
   the four builds on both platforms; the `special` suite's walks check and `-O3` check green on this Mac.
5. **`d-lane-winfibre-1`'s reproducer on `main`**, the box: no shallower than 2,546 at `-O2` and 692 at `-O0`.
6. **R19's count**: the watchdog, 20 runs a build at the four builds on both arm64 platforms, every one right.
7. **R17 built and measured**, the runs R17 names; `d-lane-bpp-win-2` closed by the box's 30 of 30.

**The compiler-engineer's class**

8. **D**: a run golden of `helper.hero`'s shape, told on the CI's native Linux x86-64 leg at `-O2`.
9. **R15's owed runs**: x86-64's words one past named on a native machine; Windows' named on the box; the alternation
   with `wide`'s signature one past its deepest at the eight arm64 builds, and the direct path for it if the thunk's
   frame stands below.

**The rest of R13**

10. **R13 item 8, the compiler not slowed**: `tests/harness/latency.hero compare` of the compiler before the route and
    after it, the machine still, and the eleven examples that declare `hero_thread_spawn` timed beside it. **No report
    read here names such a run** (searched: the coordinator's log from line 727 on, and every closing the brief names,
    for `latency` and `compare`), so it is owed, unrun.
11. **R13 item 10's two unread notes**: `selfhost/emit/callback_guard.hero:28-30` and `runtime/parts/thread.c`'s guard,
    read and rewritten where stale. Read here and lifted: `cbstack.c`'s head no longer calls itself a prototype
    (*"Built to the amendment's list and put to the critic"*); design.md's Coroutines row (`:3642`) carries its dated
    line; `runtime/parts/stack.c` holds no `199i` (`grep`).
12. **R13 item 11's `held.hero`, told in the stacks' words**: no run case of `main` is named for it (`grep` of the run
    cases' names for *held* and *suspend*: none of the route's), so its golden is owed beside `hmc`'s.
13. **R18's counts**: the integrated tree's, if the author asks for it before the tag (`coord/before-tag.md`); Linux
    x86-64's on a native machine.
14. **R13 item 19**: decision 2902's `## Prior art` (cgo and OCaml 5, as the historian verified them), written when the
    route is ratified, after their pages are re-read.
15. **The integrated tree's verdict**: the CI run 46309685007, read per veto as the next section lists.

### The integrated tree's verdict: the cases of run 46309685007 that judge each veto

The run is the heroes workflow on `main` at `a1d66991d` (the log, 22:00); the coordinator fills in each line when it
ends. Names are run cases under `tests/golden/run/` on `main` (`git ls-tree`, read here), or a prefix ending `-`; *skipped
on Windows* means named in `main`'s `tests/harness/platform_skips.hero` (read here). **A green line proves a case's one
run a build; a draft whose failure comes two runs in ten is judged by its own count (R23), not by this run.**

**The ffi-pragmatist**

- *`csh.hero` and its function-value shape*:
  `fixedbugs-2913-shared-stack-coroutines-measuring-and-copying-their-stack-inside-a-callback-run-right`,
  `fixedbugs-2913-shared-stack-coroutines-reached-through-function-values-inside-a-callback-run-right`. Verdict: ____
- *the band and a single callback's room*:
  `fixedbugs-2913-a-c-and-heroes-alternation-and-a-callback-with-little-room-run-right-as-deep-as-the-base-ran-them`,
  `fixedbugs-2913-a-callback-c-calls-with-sixteen-bytes-of-a-coroutines-stack-left-writes-nothing-below-it`,
  `fixedbugs-2913-a-callback-of-ten-integers-two-doubles-and-a-record-each-way-is-handed-them-as-c-passed-them`.
  Verdict: ____
- *the held stacks*: `fixedbugs-callbacks-c-leaves-by-setcontext-on-the-threads-own-stack-give-their-stacks-back`,
  `fixedbugs-callbacks-c-leaves-by-setcontext-on-a-coroutines-own-stack-give-their-stacks-back`,
  `fixedbugs-nested-callbacks-c-leaves-by-setcontext-on-a-coroutines-own-stack-give-both-stacks-back` (the three
  skipped on Windows); `fixedbugs-2752-` (six; the POSIX two skipped on Windows, their `-on-windows` twins judged there),
  `fixedbugs-2854-` (two, the same), `fixedbugs-a-loop-of-longjmps-` (three, the same),
  `fixedbugs-coroutines-holding-large-values-resumed-in-either-order-each-give-their-own-room-back`,
  `fixedbugs-three-coroutines-holding-large-values-resumed-in-every-order-each-give-their-own-room-back`. Verdict: ____
- *E*: the entry's refusal, `fixedbugs-2492-a-heroes-function-c-calls-on-a-thread-of-its-own-is-refused-naming-what-to-do`,
  `a-callback-a-librarys-own-worker-thread-calls-is-refused`,
  `fixedbugs-2494-a-heroes-function-a-c-handler-calls-on-a-thread-c-made-is-refused`; **the resumption: no case** (R16).
  Verdict: ____
- *the watchdog* (R19): `fixedbugs-a-watchdog-jumping-out-of-callbacks-as-they-are-decided`,
  `fixedbugs-a-raw-installed-watchdog-jumping-out-of-callbacks-that-call-c-runs-on-either-stack`,
  `fixedbugs-a-watchdog-jumping-off-a-callbacks-stack-lands-where-the-sanitizer-was-told`,
  `a-watchdog-jumping-out-of-the-allocator-is-stopped-at-the-jump` and
  `fixedbugs-2873-a-watchdog-jumping-out-of-the-allocator-is-stopped-in-words-naming-the-jump` (both skipped on Windows).
  Verdict: ____
- *`d-lane-cposix-2`*: `fixedbugs-a-jump-out-of-a-handler-interrupting-a-callback-gives-its-records-back`, the Linux
  arm64 leg's `--sanitize` builds (a red confirms the draft; a green does not lift it). Verdict: ____
- *`d-lane-route-sig-1`*: **no case on `main`** (its cases are lane route-sig2's); not judged by this run.
- *panel 264's R1 and R3, beside the vetoes* (R20): `fixedbugs-c-returning-` (seven, skipped on Windows),
  `fixedbugs-2522-a-correct-inline-jump-out-of-a-handler-is-refused-in-words-never-false`, `fixedbugs-2919-`,
  `fixedbugs-2918-`. Verdict: ____

**The compiler-engineer**

- *bytes the runtime writes below a stack* (and, on the Linux x86-64 leg, their first native runs):
  `fixedbugs-2913-a-callback-recursing-past-a-coroutines-malloc-stack-is-told-with-nothing-written-below`,
  `fixedbugs-2913-a-callback-recursing-past-a-coroutines-stack-in-a-static-array-is-told-with-nothing-written-below`,
  `fixedbugs-2913-a-callback-recursing-within-a-coroutines-malloc-stack-returns-right-with-nothing-written-below`,
  `fixedbugs-2870-a-callback-recursing-past-a-coroutines-stack-on-a-spawned-thread-aborts`. Verdict: ____
- *one past, R15*: `fixedbugs-2913-a-callback-c-calls-with-sixteen-bytes-of-a-coroutines-stack-left-writes-nothing-below-it`
  (its count says *0 below*; the words' writers are no run's of the CI). Verdict: ____
- *D*: **no case on `main`**; not judged by this run.
- *(2) R2 and CFI across the stacks*: `unwind-` (nine; `unwind-a-c-jump-over-callbacks-on-a-stack-of-the-runtimes-own-gives-back-what-their-frames-held`,
  the `uwx` case, skipped on Windows), `fixedbugs-2924-a-c-jump-over-callbacks-gives-back-what-their-frames-held-each-time-the-call-in-main-returns`
  (skipped on Windows since 241a), `fixedbugs-2752-a-c-longjmp-over-a-callback-holding-large-values-gives-their-room-back`,
  `abort-calls-` (seven; `abort-calls-through-a-callback-from-c` the abort's walk across a door and an entry). Verdict: ____
- *(3) the signal family*: the run form's cases matching `unwind`, `fixedbugs-287`, `fixedbugs-2522`, `fixedbugs-27`,
  `fixedbugs-285`, `fixedbugs-2848`, `fixedbugs-2494`, `coroutine`, `fixedbugs-2913`, `fixedbugs-2918`, `fixedbugs-2919`,
  `callback`, the lanes' narrowing words. Verdict: ____
- *(1) the spawn doors, and the census of emissions*: the two-stage build of each leg, and the suites `emission`,
  `emit`, `determinism`, `wholes` and `descriptors`. Verdict: ____
- *(7) the cost*: no case; R18.

**The spec-warden**

- *its letter*: no case can lift it until c1 lands; the `spec` suite judges `main`'s spec as it stands (panel 262's R1
  and this sitting's R1, landed). Verdict: ____
- *its ground*: shape D, `fixedbugs-2913-c-recursing-under-a-callback-writes-what-c-alone-writes` (c1's *"where running
  out is C's"*); the function value's door, `fixedbugs-2913-shared-stack-coroutines-reached-through-function-values-inside-a-callback-run-right`;
  *"running out of stack aborts"* on native x86-64, the bytes-below cases above on the Linux x86-64 leg. Verdict: ____

**Beside the vetoes, for the coordinator to read in the same run**: the Darwin leg's `special` suite (`-O3` check; R21
expects it red, an inference unrun on `main`); and how the Windows leg treats the nine `fixedbugs-2913-` cases, whose
header includes `ucontext.h` (`fixedbugs-2913-counting-canary.h:25`, read) and none of which `git grep` finds named in
`main`'s `platform_skips.hero`: a question, the run's to answer; a red there is a skip owed, not a veto.

### The blind reading, registered (nothing paid)

Its arms grow by R16's sentence: **`now`**, `main`'s spec at the landing; **`adopted`**, `now` with c1, w1 and R16's
sentence; **`rival`**, `adopted` with c2 for c1 and the critic's sentence for R16's. Programs: the first amendment's, and
`xr` with `xe` beside it. Still the author's to authorise; its size by the first amendment's inference, about 12 USD for
three arms, unmeasured.

### What is open and unrun

- **On `main` at `a1d66991d`, every program of the vetoes**: the CI run is the first.
- **Native x86-64**: D, the words one past, the sanitized builds, the cost.
- **Windows**: the words one past; R17's nested twin; `main`'s fibre after the landing; R2's Windows arm (panel 258's).
- **A callback with an argument in memory, one past its deepest** (R15).
- **R17's band, held stacks and re-pinned counts on three platforms**; the third route beside it.
- **`d-lane-cposix-2` on `main`, and on `main` before the route**; **`d-lane-route-sig-1` before the route**.
- **The compiler's speed under the route**; the eleven spawn examples' cost; the integrated tree's callback cost.
- **c1's, w1's and R16's counts**, vendored and real, on `main`'s spec as it now stands; the blind reading.

### For the coordinator

- **No route is put for ratification**: the author is owed the result in ten lines, and four of this amendment's rulings
  are the author's to turn: R16's sentence (and its rival), R17 (and the conservative pin), R18's reach (and the letter,
  this Mac alone), R22's w1 (and w1b, the warden's own condition's text); and R20, panel 264's R3's known cost, measured
  after the author read that sitting.
- **The order R23 suggests**: lane route-sig2's gate and merge first (it holds a `blocking` repair and the `-O3` link);
  then the drafts `d-lane-cposix-2` and R17 in lanes of their own (both in `cbstack.c`, so one after the other, or one
  lane); the goldens of items 2, 8 and 12 beside them; the spec's texts last, with lane spec2's § 13 work, by anchor.
- **Read beside the run**: `special` on the Darwin leg (R21), and the nine `fixedbugs-2913-` cases on the Windows leg.
- **Nothing of this amendment ran a program**; its files are this one, under `.claude/worktrees/panel263-amend2-scratch/`.
  **One breach of a hard stop, said**: three read-only copies of `main`'s files (the run cases' names, the spec, the
  skip list) were written to the session's scratchpad under `/private/tmp/` from about 22:21, outside the repository's
  root, against CLAUDE.md § Hard stops; removed at 22:35, nothing else written there.

**Added 2026-11-30 by the coordinator:** the draft was written at 22:38 on 2026-11-29 into
`.claude/worktrees/panel263-amend2-scratch/amendment-2.md`, which the sweep removed at about 08:25 on 2026-11-30 (six
hours idle, no tracked file naming it); the clerk rewrote it from its own context, word for word by its account, into
`.claude/worktrees/rebel-scratch/coord/263-amendment-2.md`, and this file is that rewrite. It is the clerk's draft, not
yet beneath the sitting: push 2 (`b6e6d241e`) and the lanes after it have built several of its R23 items since.

## Amendment of 2026-11-30: R23 as built, every veto read once more

**Resolution adopted: provisional — author ratification pending.** **Route (b'') is adopted for the main question (R24),
on the tree push 4 carries: on `lane-push4` at `8530af2de` every seat's veto is lifted, each with what stays unmeasured
said, and no row stands on a finding against the route.** Read on R23's fifteen items as the lanes built them since the
second amendment's draft (lanes r23-goldens, spec2, route-sig2's landing, fakestack, ci13win, winsan, sighold, sigjudge,
push2, push3, twofibres, winemit, r23measure, statics, pin2870, note2242 and widedirect) and on the CI's runs of push 2
(`b6e6d241e`, run 46373339147) and push 3 (`452ff4766`, run 46476903666). **On `main` as it stands (`02accc86d`: push
3's `452ff4766`, which is `origin/main`, and three local commits, SITE's 270c and two records) one row does not hold**:
lane r23measure found the thunk's frame below the stack, one past the alternation's deepest, for a callback whose C type
passes arguments in memory, at 5 of the 8 arm64 builds (R23 item 9), the compiler-engineer's class, the last clause of
c1 as § 9 has stated it since push 3, and the runtime's own words at those builds; lane widedirect's `aaed22e19` repairs
it, on its lane and `lane-push4`, not on `main`. **So, as the sitting's second amendment read a repair that had not
landed (R21, lane route-sig2's), R24 takes effect on `main` when push 4's merge of lane widedirect, `96946a249`, is an
ancestor of `origin/main`**, its CI the verdict listed below; until then R14 stands on `main`. Beside the vetoes this
reading finds: **c1 landed in § 9 at push 3 before two of the four items R23 item 1 made its condition** (R27); the
thunk kept where a callback's stacked bytes cannot be counted, R15 unmeasured there (R26); R17's property held by no
case since its pins dropped the count (R28); and three Darwin jobs of push 3's CI that never ran (no runner). CLAUDE.md
§ 4 and § Precedence bind this amendment as they bound the sitting and its two amendments: what lifts every seat's veto
is adopted, or nothing is, and a veto lifted by a condition is lifted only with that condition built.

Drafted 2026-11-30 from 22:59 (`date`: 23:09 at the first write) by the critic and the synthesis's clerk, from the
coordinator's brief (`.claude/worktrees/rebel-scratch/coord/amend3-brief.md`), having read whole the second amendment's
draft (`docs/panel/263-reports/synthesis-amendment-2-draft.md`, R14 to R23) and lane r23measure's report
(`docs/panel/263-reports/r23-runs.md`); every closing of `coord/closing/` written since 2026-11-29 22:00 (`ls -lt`:
`widedirect`, `d-lane-statics-1` and `-2`, `d-lane-closeprep-1`, `d-lane-ci14-triage-1` to `-3`, `d-lane-cposix-1`,
`d-lane-fakestack-1` to `-3`, `d-lane-spec2-1`, `d-lane-sigjudge-1` and `-2`, `d-lane-sighold-1` and `-2`, `cposix2`,
`bppwin2`, `fakestack`, `d-lane-ci13-triage-1` to `-3`, `d-lane-route-sig2-1`, `route-sig2-walks`,
`d-lane-route-sig-1`); the open drafts `d-lane-statics-3`, `d-lane-route-sig2-2` and the closed-form
`d-lane-r23-goldens-1` (`coord/issues/`); the bodies of steps 242a, 245a, 245b, 243c and 253a and `git log -p` of
`spec/heroes-spec.md`; lane widedirect's notes and cost files (`.claude/worktrees/lane-widedirect-scratch/`); the
comment over `HERO_CB_FOLD` in push 4's `runtime/heroes_runtime.h`; the coordinator's log (`coord/agents-live.md`) from
2026-11-29 17:49 on; `coord/before-tag.md`, `coord/before-push2.md` and `coord/close/close-issues.md`; and the CI's logs
under `.claude/worktrees/rebel-scratch/logs/ci14/` (push 2) and `ci15/` (push 3). Lane r23-goldens' scratch no longer
stands; its items are read from the commits 245a to 245c on `main`. **What it ran, and nothing else**: `git` reads
(`log`, `show`, `diff --stat`, `ls-tree`, `merge-base --is-ancestor`) on this checkout; `gh issue view` of decision 2902
and defect 2913 (both `OPEN`, read at 23:06); `gh run view` of runs 46373339147, 46476903666, 46373339121 and
46476903584 (their conclusions) and of 46476903666's jobs; `grep`, `sed` and `awk` over files and logs; `date`. No
sub-agent, no build or run of any program, no paid run, no commit, push or GitHub write. **Every program outcome below
is a lane's, the CI's or an earlier reading's, cited**; a fact no document holds is written *unmeasured*. **Said,
against CLAUDE.md § Hard stops**: one listing of `.claude/worktrees/` (32 KB) was saved by the session's harness, not by
a command of this clerk, at
`/Users/joseph/.claude/projects/-Users-joseph-Temp-heroes-heroes-lang/9d1670cb-db5d-4975-9d5b-1db104217e45/tool-results/bww6m8n0z.txt`,
outside the repository's root; left where the harness put it, nothing else written there.

### The ground: which tree each reading stands on

- **Push 2**, `main` `b6e6d241e` (pushed 08:24): lanes r23-goldens (245a to 245c), spec2 (242a, 242b; c1 out again at
  248a), route-sig2 (240a to 240g: `60344f5f1` is an ancestor of `b6e6d241e` and not of `a1d66991d`), fakestack's 243a,
  ci13win, winsan, sighold. **Its CI, run 46373339147, `failure`**: every red named in its logs (38 `FAIL` lines, 32
  distinct, in fourteen of the fifteen failed jobs' logs, read here; the fifteenth, Windows' `emission 1/2`, holds a
  failed fetch, not its log) is one lane ci14-triage assigned, and each was repaired in push 3 (the room's counts by
  243c, the watchdogs by 249a, 249f and 251b, the transcribed 2919 twin by 250a, the two fibres by 251a, Windows'
  handler case skipped by 252b, Windows' emissions by 252a). Deploy site 46373339121 `success`.
- **Push 3**, `main` `452ff4766` (pushed 18:46): fakestack's 243b and 243c, sigjudge (249a to 249f), push3 (250a to
  250d; **253a, c1 back in § 9**; 253b), twofibres (251a, 251b), winemit (252a to 252c). **Its CI, run 46476903666,
  `failure`**: 41 green, 9 red, 3 never run; the reds four kinds, the skip count (254b), `runtime/threads` (254a), the
  raw-installed watchdog hung at `--sanitize` in both Linux legs (254c), the mutual recursion's pin at Linux x86-64
  `-O0` (256a); **the three never acquired a runner** (`gh run view --json jobs`, read here): `Darwin arm64` (the build
  job, whose twins on the other legs ran the net's own tests, red there on 254b's count), `the net 3 of 9 (run 3/4,
  probe)` and `the net 6 of 9 (determinism 2/2, corpus)`, so a quarter of the `run` cases has no Darwin verdict on push
  3's tree. Deploy site 46476903584 `success`: § 9's c1 is published.
- **Lane r23measure's trees**, `98566c1ff` and `cc85d151e`, both ancestors of `main` (push 3's).
- **Push 4**, `lane-push4` at **`8530af2de`**, not pushed (the log, 22:59: waiting on SITE's head, site paths alone):
  statics (254a to 254c, merge `255d96263`), pin2870 (256a, merge `9343cfe81`; 257a), note2242 (258a), widedirect (255a
  `aaed22e19`, 255b `5b6cbffe5`, merge `96946a249`, re-blessed at 257b). `git diff --stat main lane-push4 -- spec
  runtime selfhost/emit` (run here): `spec/` unmoved; the runtime's moves `cbstack.c`, `heroes_runtime.h`, the two guard
  headers, `unwind.c` and `rebind_decode.c`. Lane widedirect's gate was cut by the author's word of 21:52 to the
  fixpoint, its own tests, its cases, R15's watch after the repair and the bless: in Linux arm64 it ran `fixedbugs-2913`
  (15 passed) and the watch, not the callback family's other forms, which push 4's CI is the first to run there on its
  stub.

### R23, item by item

| item | what stands, the commit and the runs | verdict |
|---|---|---|
| **1. c1 in § 9, `spec-w1` and R16's sentence in § 13** | w1 (*"and a stack this runtime gave them"*) and R16's sentence (*"and one C suspends inside a call it made and resumes on another thread aborts there, saying so"*) in line 438 since 242a `ec8af32bf` (push 2); c1 out at 248a, **back at 253a `98566c1ff`** (push 3), line 341 (all three read here on `main`); real 14,489 to 14,517 (+28), vendored 11,018 to 11,041, the ledger's row 11041, `spec` 38/0 and `records` 32/0 (253a's body); the site published by Deploy site 46476903584. **Its condition**, *"c1 lands only with items 2, 5, 8 and 9 below and the CI's native x86-64 verdict"* (restated in `coord/before-push2.md`): 253a's body names item 8 alone; items 5 and 9 were read by lane r23measure at 19:47, an hour after push 3, and item 9 read **unmet** | **stands as text; landed out of its order** (R27) |
| **2. E's golden** | 245a `648026bd5`: `fixedbugs-2913-a-callback-c-suspends-on-one-thread-and-resumes-on-another-is-refused` and `...-a-callback-holding-values-c-suspends-...-is-refused`, `hero_cb_moved`'s words, exit 134, the four builds on both arm64 platforms (14 of 14 `run fixedbugs-2913`); skipped on Windows by name (245a, 245c); in no `FAIL` line of push 2's or push 3's CI (`grep` of the failed jobs' logs; a green job prints none), the skip list naming them for Windows alone | **stands** |
| **3. `d-lane-cposix-2`** | repaired at 243b `e37801bd0` (`cposix2.md`): a jump leaving the innermost handler the record holds leaves the handlers nested past it too; the cause measured first (`depth 0 lost 29`); the draft's third shape at both sanitized builds in Linux arm64, 2 of 60 refused before, **60 of 60 right after**, and 10 of 10 each again at 243c's tree; new case `fixedbugs-a-jump-out-of-handlers-nested-past-the-record-ends-them-all` (12 of 12 at the four builds, before refused 12 of 12); on `main` since push 3, its two cases in no `FAIL` line of push 3's CI (one run a build). The ten-run count is the lane's tree's, before push 3's later runtime steps (249a to 251b) | **stands** |
| **4. lane route-sig2 merged with its gate** | 240a to 240g on `main` since push 2; `d-lane-route-sig-1` (240a `cdc4a29f1`: 0 of 48 right before, 58 of 58 after, this Mac, every form) and `d-lane-route-sig2-1` (240d, 240e: the `-O3` link) in closed form, unfiled; its cases at the four builds: the four threads' `--sanitize` SEGV in Linux arm64 (`d-lane-route-sig2-3`) repaired by 243a `820d6eb2c` (10 of 10 at both sanitized builds, `fakestack.md`), the Guard Malloc refusals on Darwin (`d-lane-fakestack-2`) by 249a `8b602fbb5` (30 of 30), the Windows header case skipped by 252b; `special` 16/0 on this Mac at the lane's gate and on push 3's CI in the Darwin, Linux arm64 and Linux x86-64 logs (read here: the `-O3` check and the walks' check among the 16) | **stands** |
| **5. `d-lane-winfibre-1`'s reproducer on the box** | lane r23measure, clang 20.1.8: `-O0` 1,089 (`98566c1ff`) and 1,092 (`cc85d151e`) by median against **692**; `-O2` **2,543.5** and **2,549.5** by median over 20 rounds a tip, the trunk at `3dd4206de` beside it in the same rounds 2,547 and 2,545.5, not told apart (Mann-Whitney p 0.24 and 0.09); `n` 2,000 and 640 right at every binary | **stands by R25's reading**; by the letter's bare 2,546, `-O2` falls 2.5 short in one session of two |
| **6. R19's count** | lane r23measure at `cc85d151e`: this Mac, the 14 `watchdog` cases 20 of 20 at the four builds and under Guard Malloc; Linux arm64, the 12 that run there 20 of 20 at the four builds, the two Boost cases skipped (no `boost_context` in the image) and judged by their transcribed twins; at `98566c1ff` R19's own case read 18 of 20 at Linux `--sanitize -O0`, the case header's race, repaired by 251b `9fc660c96` (`d-lane-cposix-1`) | **stands** at `cc85d151e`; push 4's runtime moves (254a, 255a) unmeasured on the count, one run a build on push 4's CI |
| **7. R17 built and measured** | 243c `6a3c2eed6` (`bppwin2.md`): a runtime stack holds `here − lo` to the byte, never under 64 KiB; **the box's nested twin 30 of 30 at `-O2` with one count** (1,791 callbacks, 2 stacks; before R17 30 of 30 at 1,919, 1 stack, the draft's 1 in 30 not met in that sample), **under clang 23.1.1, the CI's 20.1.8 unrun for it**; in Linux arm64 the nested case takes its own stack at `-O0` and `-O2` under 8 and 16 MiB; the room's form 22 of 22 under both limits there, 22 here, the box's four builds right. **The band after R17**, read off lane r23measure's control on push 3 (`alt`): this Mac 5,460 / 1,488 / 4,094 / 1,076, Linux arm64 5,460 / 1,637 / 4,094 / 1,169, against the base's 3,274 / 778 / 2,044 / 677 and 3,275 / 817 / 2,337 / 707 (`critic-win.md` § 6.1); the box's `walt` 2,729 / 1,169 / 2,338 / 909, lane bpp-win's route to the level, the base 2,728 / 743 / 2,333 / 627: **no build shallower than the base**. **Unmeasured since R17**: the smallest rooms (`n` 0, `n` 1), `held.hero`'s and `hmc`'s sizes, the POSIX twin's 240 runs. The room's cases pinned by the abort's words without the count (R28) | **stands, with what stays unmeasured said**; `d-lane-bpp-win-2` closed form |
| **8. D on the CI's native Linux x86-64 at `-O2`** | 245a's case `fixedbugs-2913-a-callback-calling-a-helper-that-recurses-past-a-coroutines-malloc-stack-is-told-with-nothing-written-below` (n 100,000; `stack exhausted in <case>.walk` plain, ASan's `stack-overflow` sanitized, 0 bytes below); push 2's three Linux x86-64 run shards, **1,287 passed and 7 failed, D in no `FAIL` line and in no `SKIP` line** (433+2, 426+1, 428+4, `grep` of jobs 141695159957, 141695160334, 141695159831, Ubuntu clang 21.1.8, `ubuntu-26.04`), at the four builds the leg runs (its `FAIL` lines name `-O0` and `--sanitize`); push 3's shard 1 red on 2870 and the raw-installed watchdog alone, shards 2 and 3 green | **stands** |
| **9. R15's owed runs** | **Windows x86-64**: met at the four builds, lane r23measure on the box, `walt` one past told every run, every word below C's own, each named by the lane's own watchpoint debugger (`wwatch.c`), and the wide signature (`waltw`, an aligned block) the same; **the wide signature on arm64**: on push 3's tree the thunk's frame below at **5 of 8** (this Mac `-O0`, `--sanitize -O2`, `--sanitize -O0`; Linux `-O2`, `--sanitize -O2`), the lowest word the thunk's at four of them; **after lane widedirect** (255a, its tree from `452ff4766`): nothing below but C's own frames at the eight builds, each word named, deeper at each (this Mac 1,022 / 527 / 480 / 226 to 1,488 / 818 / 545 / 272, Linux 1,023 / 542 / 743 / 258 to 1,488 / 853 / 908 / 320); Linux `--sanitize -O2` one past (`n` 909) right, exit 0, with C's own 8 bytes below under its sanitizer, untold, and told from `n` 959 (R25); the `--sanitize -O0` ends ASan's report (R25); **native x86-64**: the words one past **unrun** (no machine; the CI's leg names no word); System V's direct path built and read by its disassembly only (`leaq hero_cbd(%rip), %r11; jmp hero_cb_enter_s`), first run natively by push 4's CI | **stands on push 4's tree for every shape the fold counts; on `main` it does not** (5 of 8); native x86-64 unrun; the kept shapes unmeasured (R26) |
| **10. R13 item 8, the compiler not slowed** | **no report names such a run** (searched: the log from 2026-11-29 17:49 on, and every closing above, for `latency` and `compare`); the close's `compare --clock all` against `m-package-manager`'s compiler (`/step` § 5; `coord/close/close-issues.md`'s item 6) will judge the milestone whole, not the route apart; the eleven examples declaring `hero_thread_spawn`: untimed | **unrun** |
| **11. R13 item 10's notes** | 245b `720653723`: `runtime/parts/thread.c`'s note stale and rewritten (x86-64 and Windows switch since 221p), `callback_guard.hero:28-30` and its correction said underneath, the heads of `callback_door.hero` and `thunk_text.hero` no longer a prototype's; comments only | **stands** |
| **12. `held.hero`'s golden** | 245a: `fixedbugs-2913-coroutines-c-never-resumes-each-holding-a-suspended-callback-end-at-the-rooms-bound-naming-the-stacks`, 300 coroutines of 4 MiB each, `.expected` read here: *"... while 255 callbacks C called have not returned, 255 stacks this runtime gave callbacks holding"*, at the four builds; skipped on Windows; in no `FAIL` line of push 2's or push 3's CI | **stands** |
| **13. R18's counts** | **the integrated tree's is the author's question before the tag** (`coord/before-tag.md`). Beside it, held by lane widedirect's files and by nobody's report till now (`.claude/worktrees/lane-widedirect-scratch/ox/cost/`, `notes.md` at 22:36): lane wincost's instrument (`mcount.py`, lldb) over `wcost.hero` at `-O2` on this Mac, **481 on push 3's tree** (48,101 and 96,200) **and 486 on lane widedirect's** (48,601 and 97,200); the wide signature 732 (the thunk) and 700 (the trampoline). Against lane wincost's base of 209 on `main` `991f06a12` (the second amendment's R18) that would read **+272 and +277**, an inference across two lanes' runs, the base not run again beside them; lane costcut's 453 on `00d608c30` is 28 under push 3's 481. Linux arm64, Windows and Linux x86-64 on the integrated tree: **unmeasured** | **open, the author's** |
| **14. decision 2902's `## Prior art`** | written when the route is ratified, the historian's pages re-read then (`.claude/rules/records.md` § And the record says whose idea it was) | **owed then** |
| **15. the integrated tree's verdict** | run 46309685007 read by lane ci13-triage; push 2's and push 3's runs above, every red assigned and repaired by push 4 at the latest; **push 4's run: pending**, the cases it reads per veto listed at the end | **pending** |

### Each seat's veto, read once more

**The ffi-pragmatist.** Its veto of (b) as stated, on `csh.hero`; its class, a correct program refused.

| what | the runs, and the tree | verdict |
|---|---|---|
| **`csh.hero` and `cshv.hero`** | lifted at the second amendment on both arm64 platforms and x86-64's plain levels, emulated; **x86-64's sanitized builds, then *"unrun anywhere"***, now run natively: the two `fixedbugs-2913-shared-stack-coroutines-...` cases in no `FAIL` line of push 2's or push 3's Linux x86-64 run shards, whose `FAIL` lines name `--sanitize` builds of other cases | **lifted** |
| **the band and a single callback's room** | item 7: no build shallower than the base at the eight arm64 builds and the box's four on push 3's tree, R17 in it; this Mac's `--sanitize -O0` reads 1,076 where lane cposix's tree read 1,091, deeper than the base's 677, its end moved to ASan's report (R25); the rooms since R17 unmeasured | **lifted**; the rooms owed (R29) |
| **`main`'s own fibre loss on Windows** (`d-lane-winfibre-1`) | item 5 | **lifted, by R25's reading** |
| **E, a callback resumed on another thread** | told (R16); the sentence in § 13 (item 1) and its golden (item 2) | **lifted** |
| **the held stacks** | callbacks C leaves by a jump or `setcontext` given back (221t, 221w, 221x, the second amendment); callbacks suspended for good told at the room's bound in the stacks' words, w1 in § 13 (item 1) and `held.hero`'s golden (item 12): the price the seat accepted under w1 | **lifted, its condition built** |
| **the never-allocating watchdog** (R19) | item 6 | **lifted** |
| **`d-lane-cposix-2`** | item 3 | **lifted** |
| **`d-lane-route-sig-1`** | item 4 | **lifted** |
| **found since: the watchdogs under Linux's sanitizer** (`d-lane-statics-2`, `-3`) | push 3's CI hung the raw-installed watchdog at `--sanitize` on both Linux legs; lane statics measured a livelock, a jump off the alternate stack 63 µs a jump against C alone's 48 under the same sanitizer, 33 µs on the thread's own stack against C's 0.8; 254c gives the case's alarm 1 ms under Linux's sanitizer, as its two siblings'; the runtime's share drafted apart, `adjacent` | **not the seat's class** (R28); the base's own edge unmeasured |
| **panel 264's R3's known cost** | R20, unchanged | **not this sitting's veto**; the author's |

**The compiler-engineer.** Its one veto is of (c1), the route, which nothing here touches: **untouched**. Its class,
bytes below a stack in a shape the route claims, and its seven conditions on (b), held to (b''):

| what | the runs, and the tree | verdict |
|---|---|---|
| **bytes the runtime writes below a stack** | lifted on both arm64 platforms (the second amendment); **Linux x86-64, native**: the four bytes-below cases (`fixedbugs-2913-a-callback-recursing-past-a-coroutines-malloc-stack-...`, `...-in-a-static-array-...`, `...-within-a-coroutines-malloc-stack-returns-right-...`, `fixedbugs-2870-...-on-a-spawned-thread-aborts`, the second amendment's list) in no `FAIL` line of push 2's or push 3's run shards at the leg's four builds; **Windows**: the canary skipped (245c), the box's `walt` and `waltw` nothing of the runtime's below at the four builds (item 9) | **lifted on the four platforms** |
| **D** | item 8 | **lifted** |
| **one past the alternation's deepest, R15** | item 9: a callback whose arguments all travel in registers met at the eight arm64 builds since 234a, again on push 3 (`alt`: 0 or C's `c_again_` below, the `--sanitize -O0` end ASan's); **a callback C passes arguments in memory**: met at the eight on push 4's tree, **unmet on `main`** (5 of 8); Windows met; native x86-64 unrun; the shapes whose stacked bytes cannot be counted keep the thunk, unmeasured (R26) | **lifted on push 4's tree; STANDING on `main` until push 4 lands** |
| **(1) the spawn doors run in place** | every gate's fixpoint since; lane widedirect's: stage 2 and stage 3, selfhost's C 42,609,016 bytes equal by `cmp`, `sources 22b32eb555af6278` | **lifted** |
| **(2) CFI on every switch, and panel 258's R2 across the stacks** | POSIX as the second amendment read it; on Windows lane winsan's 246a (a C jump over a nested callback clears its frames on the caller's runtime stack for the sanitizer) and 246b (the abort's walk crosses the stub and a door's return, frame by frame), each with new cases; panel 258's Windows arm still its open item | **lifted on POSIX**; on Windows as panel 258's text gives |
| **(3) the signal-guard cases** | every red of the family on push 2's and push 3's CI is named above and repaired by push 4 at the latest; the lanes' gates passed the family's forms narrowed (fakestack, sigjudge, push3 515/0 here and 484/0 in Linux arm64, twofibres, statics, widedirect here) | **lifted on the lanes' trees; push 4's CI the integrated verdict** |
| **(4), (5) the sanitizer's fibre annotations** | 243a gives a jump's landing stack its own fake stack back and destroys the abandoned (the CI's `0x59` SEGV gone: 10 of 10 at both sanitized builds in Linux arm64); 249d copies the move's record before the mask is given back (4 of 30 SEGV to 30 of 30) | **lifted** |
| **(6) a bound on held stacks, its words** | built; `held.hero`'s golden names the stacks (item 12) | **lifted** |
| **(7) the cost** | R18; item 13 | **the author's**, by the author's word no soundness veto |

**The spec-warden.** Its veto as cast: *"any route that leaves a callback's stack unguarded while § 9 stays unmoved"*.

| what | the runs, and the tree | verdict |
|---|---|---|
| **its letter** | c1 in § 9 (line 341), w1 and R16's sentence in § 13 (line 438), read here on `main` | **lifted**, c1 landed out of its order (R27) |
| **its ground, P4's clause** | unchanged since the second amendment | **met** |
| **c1's *"C that a callback calls runs on the stack C called the callback on"*** | unchanged; and for a callback with arguments in memory the stub now copies them from C's stack pointer (255a) | **met where run** |
| ***"running out of stack aborts"*** | arm64 as before; native Linux x86-64 by D and the bytes-below cases on the CI (items 8, 9); Windows on the box | **met on the four platforms** |
| ***"where running out is C's"*** | on push 4's tree at the eight arm64 builds for every shape the fold counts, and on Windows; **on `main` false for a callback with arguments in memory at 5 of the 8 arm64 builds**, where the lowest words below were the thunk's while the runtime said *"C's own frames had already run past it"* (lane r23measure: this Mac `-O0`, the words at K 8 to 144 the thunk's); x86-64 unnamed; the kept shapes unmeasured (R26) | **met on push 4's tree where counted**; on `main` not |
| **the counts** | real 14,517, vendored 11,041, measured at 253a by `heroes measure --refresh` (its body) | **lifted** |

**The historian** (advisory): unmoved.

**So, per seat.** On push 4's tree: the ffi-pragmatist's veto and class lifted; the compiler-engineer's (c1) veto
untouched and its class lifted, the kept shapes and native x86-64's words unmeasured; the spec-warden's veto lifted by
its letter and its ground met where run. On `main` as it stands: one row of the compiler-engineer's class, and with it
c1's last clause, does not hold, and push 4 is what lifts it. **No row stands on a finding no named build lifts.**

### What this amendment adopts

- **R24**, the route adopted, on push 4's tree; its effect on `main` at push 4.
- **R25** to **R28**, the readings and rulings below, each in its own paragraph.
- **R29**, what is owed before the tag.
- **R10 to R13 stand** as R15 to R22 amended them, and R1 to R8 as the first amendment left them; **R14 is superseded by
  R24** from the moment R24 takes effect on `main`.

### R24: route (b'') adopted for the main question

**Adopted, provisional**: for decision 2902's question (a callback C calls on a stack C allocated, recursing past it),
**route (b'')** as push 4 lands it: a callback C calls runs on a stack of the runtime's own, sized as the room C's stack
had left at the entry (R17), C's own calls from it run on the stack C called it on (c1), entered through the trampoline
wherever the callback's C type lets its stacked bytes be counted (234a, 255a) and through the thunk elsewhere (R26); the
held stacks counted against the room, told at 1 GiB (w1); a callback resumed on another thread told (R16); every walk of
its lists bounded (240c). **Why**: every seat's veto is lifted on that tree, each by the commit and the runs named
above, and nothing still open is a finding against the route: what is not lifted by a run is unmeasured, said, and R29
owes it before the tag, whose clean list (CLAUDE.md § Verification) holds any `blocking` defect those runs file.

**When it takes effect on `main`**: when `96946a249`, push 4's merge of lane widedirect, is an ancestor of
`origin/main`. Until then R14 stands on `main`, as the sitting's R21 held `d-lane-route-sig-1` standing on `main` while
its repair stood on a lane. **If push 4's run reads red on a case listed below under a seat**, that seat's row reopens
and R24 is suspended for it, until the red is repaired or shown not the route's by its own count, as R14 read the CI's
run; **if push 4 lands without lane widedirect**, R27's rule holds and R24 waits.

**What the author ratifies, a reading** (CLAUDE.md § 4):

1. **The route**, R1 to R13 as R15 to R22 amended them, and R24 to R29.
2. **Its three texts, on `main` since push 2 and push 3**, each beside its rival: c1 (the rival c2, the first
   amendment's); w1 (the rival w1b, the warden's own condition's text, R22); R16's sentence (the rival the critic's *"a
   function of the program C calls back, or resumes, on a thread the program did not start aborts, saying so"*).
3. **The rulings the second amendment left to the author**: R17 (its conservative pin, and 243c's pin without the count,
   which is neither: R28); R18's reach, four platforms (the letter: this Mac alone); R20, panel 264's R3's known cost,
   kept (the recommendation and its reason unchanged); R22, w1 over w1b.
4. **This amendment's own**: R25's three readings, R26's account of the kept shapes, R27's account of c1's landing,
   R28's classes.

**The costs a robust reading accepts, said each once**:

- **The thunk, kept where a callback's stacked bytes cannot be counted** (R26): R15 unmeasured there, by inference unmet
  at some builds; and c1's last clause unmeasured with it.
- **The `--sanitize -O0` ends told by AddressSanitizer's own words**: one past the deepest, ASan's report of a stack
  overflow on a stack of the runtime's, nothing below C's stack, the runtime's words not said (this Mac's `alt` on push
  3, *"in `hero_cb_held_open`"* at `98566c1ff`, then *"in `hero_fiber_finish`"* at `cc85d151e`; Linux arm64's `altw`,
  *"in `hero_fiber_finish`"* then *"in `hero_cb_door_open`"* before lane widedirect, *"in `hero_cb_door_open`"* after
  it) (R25).
- **C's own overrun past the deepest, untold**: Linux arm64 `--sanitize -O2`, the wide alternation at `n` 909 right with
  8 bytes below the stack by C's own instrumented frame, no callback called past the end (R25).
- **Native x86-64's words one past, unmeasured**: no native machine; the CI's leg judges the bytes counted and the told
  ends, never the writers.
- **Item 10, the compiler's latency: unrun until the close's `compare`**, which judges the milestone whole; the eleven
  spawn examples untimed.
- **Item 13, the integrated callback cost**: this Mac +272 to +277 by an inference across two lanes' runs, the other
  three platforms unmeasured; the author's question before the tag.
- **Item 15, push 4's CI: pending**; push 3's three Darwin jobs never ran, so push 4's run is the first Darwin verdict
  on the build, a quarter of the `run` cases and half of `determinism` since push 2.
- **R17's property pinned by no case** (R28), the box's 30 of 30 under clang 23.1.1 its one measure.
- **`d-lane-statics-3`**, `adjacent`, and lane twofibres' named residues (R28).

**Recommended to the author**: ratify R24 once push 4 is on `main` and its run's listed cases read right, R29's runs
owed before the tag. **Its reason, measured**: on that tree every veto row has the commit and the runs that lift it, and
the rows the second amendment found standing (the spec-warden's letter and w1, two texts then unbuilt; `d-lane-cposix-2`
and `d-lane-route-sig-1`, repaired on lanes alone; D, which no case could judge) each stand on `main` with their runs;
what is left is unmeasured, not found against the route. **The rival, recorded** (CLAUDE.md § 4): adopt nothing until
R26's run and push 4's run have both read, since c1 states the kept shapes and the only two runs of their mechanism read
it unmet; not adopted, because an adoption here moves no program (the route is on `main` since `a1d66991d`), the
ratification is the author's reading in any case, and the tag, which is where a wrong claim would be sealed, waits on
R26's run by R29.

### R25: three readings of R23's letter

**(a) Item 5's *"no shallower than 2,546 at `-O2`"* is read as *no shallower than the trunk before the three commits, in
the same session's rounds*.** The 2,546 was lane winfibre's median of three bisections, inside the fibre's own motion of
about 13 levels a side (lane bpp-winedge read 2,536 to 2,551 over 30 rounds for `3dd4206de`), and lane r23measure's
same-session baseline moved 1.5 levels between two sessions of twenty rounds; what the number stood for is the trunk's
edge, which two sessions do not tell from push 3's (p 0.24, 0.09). **The rival**: the bare number, which push 3's median
misses by 2.5 in one session of two and meets in the other.

**(b) R15's *"told every run"* admits, under `--sanitize`, AddressSanitizer's own report.** The runtime installs no
fault handler under the sanitizer by design (`runtime/parts/stack.c`'s head, *"NOTHING UNDER THE SANITIZER. ASan
installs its own SIGSEGV/SIGBUS handler ... ours would replace a richer report with a poorer one"*), and where the stack
that runs out is one of the runtime's own (by its address; which one, unread by lane r23measure), ASan's
*stack-overflow* is the told end, nothing below C's stack. **What it costs**: the runtime's words, which name the
callback and C's stack, are not said at the `--sanitize -O0` one past of this Mac's `alt`, where lane cposix's tree said
them (57 bytes below, C's), nor of Linux arm64's `altw`, first run on push 3's tree (Linux's `alt` there is still told
in the runtime's words): the end moved between lane cposix's tree and push 3's, unbisected (R17's 64 KiB floor under
`-O0`'s large frames is a question rather than a premise). **The rival**: the runtime's own words at every build, which
would hold R15 unmet at `--sanitize -O0` on both arm64 platforms.

**(c) R15's *"told"* binds a run in which the callback is called past the stack's end; C's own overrun before any is
C's, untold, as c1 says.** At Linux arm64 `--sanitize -O2` the wide alternation one past its deepest returned right with
8 bytes below the stack, written for C's `cw_level` under its sanitizer (`__asan::PoisonShadow` under
`__asan_stack_malloc_2`), no callback entered below the stack, and from `n` 959 it is told with only C's words below
(lane widedirect). R15's own reason extends to it: no route can tell what runs before any of its code does.

### R26: the thunk kept where the stacked bytes cannot be counted

**The shapes**, from the comment over `HERO_CB_FOLD` in push 4's `runtime/heroes_runtime.h` and lane widedirect's
closing: a callback one of whose parameters is **a record by value none of whose named fields is an integer, a `bool` or
a pointer** (a record of two doubles; a program record of two mailboxes, the one record of the blessed corpus left so,
by the closing), **a record aligned past 8 bytes, a union, a scalar wider than 8 bytes**, and **on System V a record of
16 bytes or less**, or there **a result of a type the fold does not count** (`HERO_CB_FOLD_IN`); and every callback
where no switch is written. On Windows x64 C is handed the trampoline for every signature (item 9). The thunk is the
callback's whole entry wherever one parameter is such, whether or not anything travels in memory.

**R15 there: unmeasured.** No run of any kept shape one past its deepest exists. **The inference**, said as one: the
thunk's frame is pushed by C's call before any code of the runtime's runs, and the only two runs of that frame one past
the deepest found it below the stack at 5 of the 8 arm64 builds each (lane cposix's `alt` before 234a, whose arguments
all travel in registers; lane r23measure's `altw` before 255a), with the runtime's words then naming C for what was the
thunk's. **Owed before the tag** (R29): the alternation with a kept shape (a record of two doubles each way) one past
its deepest at the eight arm64 builds, a watchpoint a word, as lane r23measure ran `altw`. **If it reads the thunk
below**, it is a `blocking` defect of the compiler-engineer's class and a false message (`.claude/rules/verification.md`
§ Bounded discovery), and c1's last clause is false for those shapes; the routes then, none built: the shapes counted
after all (the fold asking clang more than `__builtin_classify_type` answers); a thunk that takes no frame before the
stub decides; or c1 saying the thunk's frame, with its count. **Refusing such a callback type at compile time is not one
of them**: a correct binding refused, the ffi-pragmatist's class.

### R27: c1 landed before its condition, said

**What happened, read**: R23 item 1 let c1 land *"only with items 2, 5, 8 and 9 below and the CI's native x86-64
verdict"*, and `coord/before-push2.md` restated it; step 253a (`98566c1ff`, 14:26) put c1 back in § 9 on item 8 alone
(its body: *"its condition met by the CI's native x86-64 verdict on D's case"*); lane r23measure, opened at 14:37, read
items 5 and 9 at 19:47; push 3, pushed at 18:46, published c1 (Deploy site 46476903584). **What it cost**: from push 3
until push 4 lands, § 9 says *"where running out is C's"* of every callback, false at 5 of the 8 arm64 builds for a
callback C passes arguments in memory, and the runtime's words there name C's frames for the thunk's. **Ruled**: not
undone, since push 4 makes the clause true for every shape the fold counts, and push 4 is built and waits on site paths
alone; **if push 4 lands without lane widedirect, c1 comes out of § 9 in it, under one real count, as 248a did for push
2**. The kept shapes are R26's. 253a's commit body stands as written; this paragraph is its correction.

### R28: beside the vetoes

- **`d-lane-statics-3`**, `adjacent` as drafted: under the sanitizer a jump out of a callback clears the shadow of the
  callback's whole stack, 16 MiB of room under the CI's limit (R17 sizes it so), and makes and destroys a fake stack
  (243a), 33 µs a jump on the thread's own stack against C's 0.8, 63 off the alternate stack against C's 48, so a
  watchdog at 60 µs spins where C alone runs; on push 3's CI the raw-installed watchdog's 100 µs hung both Linux legs at
  `--sanitize`, and 254c gave the case 1 ms there, as its two siblings had. **Ruled not the ffi-pragmatist's class**: no
  implementation ends a watchdog whose period is shorter than its jump takes (C alone dies at 45 µs), the route moves
  where that edge lies under the sanitizer and nowhere else (0.9 µs a jump against C's 0.2 without it), and the base's
  own edge under the sanitizer is unmeasured. **The rival**: the class read as *a program that ends under C alone hangs
  under the route*, which makes it `blocking` and its repair (clearing from the lowest frame the abandoned callback
  reached) a condition before the tag. Filed `adjacent` either way; its repair recommended beside the close, unrun.
- **Lane twofibres' residues** (251a, `d-lane-ci14-triage-3`'s closing, *"What it does not reach, said"*): more than 64
  stacks parked on one thread (the oldest forgotten), a first switch into a carved fibre the runtime never saw, a parked
  stack whose frame record holds the same two words again; each *"read as before"*, which before 251a gave a runtime
  stack to the spares while its frames stood, and whether a spare given so is then taken at the same room is the
  closing's own *"question rather than a premise"*. **A question in the compiler-engineer's class, unrun**; its run owed
  (R29).
- **R17's property, pinned by no case**: 243c pins the room's five cases by the abort's words without the count, since
  the count moves with a thread's own stack (the nested case 2,015 under Linux's 8 MiB, 1,983 under 16 MiB, 1,791 on the
  box, `bppwin2.md`); the nested case's `.expected` (read here) ends at *"while"*, and the stacks' count, 2 in all three
  readings, is left out with the callbacks', so no case would see the nested choice move from run to run again, which is
  what `d-lane-bpp-win-2` was. Neither R17 as adopted nor its recorded conservative pin. **An instrument owed** (R29):
  whether the run form can pin the words around a count it leaves out is unread here.
- **Darwin x86-64**: 250b's load gives a context's mask to the loading thread alone on Darwin arm64; on x86-64 the
  contexts stay the C library's (`d-lane-fakestack-1`'s closing: compiled, never run), so `d-lane-route-sig-1`'s class
  stands on an Intel Mac, no leg of the CI's; and 250b's decoding of `setcontext` before `main` has an unmeasured cost.

### R29: what is owed before the tag

1. **Push 4 on `main`**, lane widedirect in it, and its run read per veto (the list below).
2. **R26's run**: a kept shape's alternation one past its deepest at the eight arm64 builds, each word named.
3. **Lane twofibres' residue**: 65 fibres parked by C on one thread at the same room, a callback jumped out of the
   first, plain and under Guard Malloc and `--sanitize`, whether a stack given back is taken while its frames stand.
4. **R17's rooms** (`n` 0 and `n` 1) and `hmc`'s sizes at the eight arm64 builds; **R17's instrument** (R28).
5. **Item 10**: the close's `compare`, and the eleven spawn examples timed beside it.
6. **Item 13**: the author's question (`coord/before-tag.md`).
7. **Item 14**: decision 2902's `## Prior art` at ratification.
8. **Native x86-64's words one past** and **Linux x86-64's cost**: no machine here; registered unrun at the tag if none
   is found.
9. **The blind reading** of the first and second amendments: unrun, the author's to authorise.

### The lines decision 2902 and defect 2913 need

- **Decision 2902** (`OPEN`, read 23:06; its title opens *"Panel 263: No route stops a callback overrunning a stack C
  allocated without a seat's veto standing, so none is adopted ..."*). **Now**, a `comment` through
  `tests/harness/issues.hero` once this amendment is committed beneath the sitting: *"Panel 263's third amendment
  (2026-11-30), provisional, author ratification pending: route (b'') is adopted (R24) on the tree push 4 carries, every
  seat's veto lifted there, each with what stays unmeasured said; it takes effect on `main` when push 4's merge
  `96946a249` lands. The author's reading ratifies it."* **At the author's reading**, `edit` (the issue is open) its
  title to say the route adopted (proposed: *"Panel 263: route (b''), a callback C calls run on a stack of the runtime's
  own and C's calls from it on the stack C called it on, is adopted with every seat's veto lifted; step 199j's stop is
  said in § 13 once its gap is repaired"*, the last clause kept as it stands, whether that gap is repaired being unread
  here), and its body's `## Prior art` (R29 item 7); then `close 2902` with `## What was done`: the route, its texts
  (242a `ec8af32bf`, 253a `98566c1ff`), the author's reading and its day, ending with the hash of the commit that
  records the ratification.
- **Defect 2913** (`OPEN`, `blocking`). **What closes it if the route is adopted**: (1) push 4 on `main`; (2) push 4's
  run reading its fourteen `fixedbugs-2913-*` run cases (`git ls-tree` of `lane-push4`; thirteen on `main`, lane
  widedirect's `...-callbacks-c-passes-arguments-in-memory-are-handed-them-as-c-passed-them` the fourteenth) right on
  every leg that runs them, Windows skipping by name; (3) the author's reading of R24. Then `close 2913` with `## The
  repair`: route (b''), a callback C calls run on a stack of the runtime's own, nothing of the runtime's written below a
  stack C allocated; its commits named by step (lane bpp's 217a to 217g and lane bpp-land's 221a to 221y; 228a, 229a and
  232a to 232d, the signal lanes'; 234a `df52c4bc0`, C handed the trampoline; 238a to 238g, the cost; 240a to 240g, lane
  route-sig2; 243a to 243c, lane fakestack; 245a to 245c; 255a, lane widedirect; the list read again from `git log` when
  the text is written); what stays unmeasured (R24's list); and that from push 3 to push 4 a callback with arguments in
  memory left the thunk's frame below at 5 of 8 arm64 builds, said in the runtime's words as C's (R27); ending with
  `aaed22e19981c9c8f91c7153bdd04088c67c7860`. **If R26's run then reads the thunk below**, it files a new `blocking`
  defect naming 2913, as `.claude/rules/verification.md` § The optimistic chain item 5 has a red on a closed defect's
  case do.
- **The cards of the sitting's family** (`coord/issues/`, unfiled): `d-lane-winfibre-1`, open and `blocking`, closable
  by R25(a) with lane r23measure's item 5 as its text and the route's landing as its repair; `d-lane-bpp-win-2`,
  `d-lane-cposix-2`, `d-lane-route-sig-1`, `d-lane-route-sig2-1` and `d-lane-route-sig2-3` in closed form with their
  closings (`bppwin2.md`, `cposix2.md`, `d-lane-route-sig-1.md`, `d-lane-route-sig2-1.md`, `fakestack.md`). Defects
  2870, 2914, 2915 and 2916, which `coord/close/close-issues.md` has waiting on panel 263: the adoption is what they
  waited on; their own closings are not read by this amendment.

### Push 4's run: the cases that judge each veto

Names are run cases under `tests/golden/run/` on `lane-push4` (`git ls-tree`, read here). **A green line proves a case's
one run a build**; a count of runs is a lane's.

- **The ffi-pragmatist**: `fixedbugs-2913-shared-stack-coroutines-` (two); the band's three
  (`fixedbugs-2913-a-c-and-heroes-alternation-...`, `...-with-sixteen-bytes-...`, `...-of-ten-integers-two-doubles-...`)
  and `fixedbugs-2913-callbacks-c-passes-arguments-in-memory-are-handed-them-as-c-passed-them` (System V's first native
  run of the fold); the held stacks (`fixedbugs-callbacks-c-leaves-by-setcontext-` two,
  `fixedbugs-nested-callbacks-c-leaves-by-setcontext-...`, `fixedbugs-2752-` four, their Windows twins merged into them
  by 243c, `fixedbugs-2854-...`, `fixedbugs-a-loop-of-longjmps-` two, `fixedbugs-2913-coroutines-c-never-resumes-...`);
  E (`fixedbugs-2913-a-callback-c-suspends-...`, `...-holding-values-...`, `fixedbugs-2492-...`,
  `a-callback-a-librarys-own-worker-thread-calls-is-refused`, `fixedbugs-2494-...-on-a-thread-c-made-is-refused`); the
  watchdogs (the fourteen `watchdog` cases, the raw-installed one with its alarm at 1 ms under Linux's sanitizer since
  254c); `d-lane-cposix-2` (`fixedbugs-a-jump-out-of-a-handler-interrupting-a-callback-gives-its-records-back`,
  `fixedbugs-a-jump-out-of-handlers-nested-past-the-record-ends-them-all`); `d-lane-route-sig-1`
  (`fixedbugs-a-watchdog-on-main-beside-two-threads-...`, `fixedbugs-a-watchdog-on-each-of-four-threads-...`,
  `fixedbugs-a-handler-jumping-to-a-buffer-another-thread-saved-is-refused`, skipped on Windows,
  `fixedbugs-a-setcontext-or-swapcontext-on-one-thread-leaves-every-other-threads-mask-as-it-was`); the fake stacks and
  the fibres (`fixedbugs-jumps-out-of-callbacks-give-each-thread-its-own-fake-stack-back-and-leave-none-mapped`,
  `fixedbugs-two-fibres-...`, `fixedbugs-a-fibre-yielding-...`, `fixedbugs-tasks-parked-...`). Verdict: ____
- **The compiler-engineer**: the bytes-below cases (`fixedbugs-2913-a-callback-recursing-` three,
  `fixedbugs-2870-a-callback-recursing-past-a-coroutines-stack-on-a-spawned-thread-aborts`); D
  (`fixedbugs-2913-a-callback-calling-a-helper-...`); R2 and CFI (`unwind-` ten, `abort-calls-` nine,
  `fixedbugs-2752-a-c-longjmp-over-a-callback-holding-large-values-gives-their-room-back`, one of the four above); the
  signal family's run forms as the lanes narrowed them; the spawn doors (each leg's two-stage build, `emission`, `emit`,
  `determinism`, `wholes`, `descriptors`); `runtime` (254a's `runtime/threads`). Verdict: ____
- **The spec-warden**: `spec`; `fixedbugs-2913-c-recursing-under-a-callback-writes-what-c-alone-writes`. Verdict: ____
- **Beside them**: Darwin's build job and its `run 3/4` and `determinism 2/2`, unrun on push 3; the net's own tests
  (254b's count). Verdict: ____

### For the coordinator

- **The route goes to the author once push 4 is on `main`**, in ten lines, with R24's list of what the reading ratifies;
  R26's run and lane twofibres' residue are the two runs before the tag that could reopen a row.
- **Nothing of this amendment ran a program**; its one file is this one. The harness's file outside the root is said
  above.

### The author's reading of the third amendment, 2026-12-01 at about 18:14

The two amendments above stand here as their critic-clerk wrote them in `263-reports/`
(`synthesis-amendment-2-draft.md` and `-3-draft.md`), committed beneath the sitting the day the third was read. The
coordinator put the third to the author at about 18:07 with its recommendation, *ratify, effective when push 6's CI
reads green*, beside what push 6 repaired of R29's list (R26's kept shapes, steps 259a, 259c and 263a; lane twofibres'
residue, step 260a; the stale stack ranges found beside them, steps 261a to 261d; the signal holds of steps 265a to
265d) and what stays unmeasured, said (native x86-64's words one past, Linux x86-64's cost, Windows x64's R26 reading
with the box off since about 12:32, the x86-64 sanitized builds). The author's answer, meant as: *I accept every
recommended answer*. So **the third amendment is ratified, by the author's reading, effective when push 6's CI reads
green**, and R24's route (b'') is adopted. The second amendment, whose R23 the third reads as built, was put to the
author through the third alone.

The same answer settled R29's items 6 and 9. **Item 6 (R23's item 13), the cost on the integrated tree**: measured
before the tag against the author's ceiling of +300 instructions (lane intcost2, opened at about 18:16). **Item 9, the
blind reading**: authorised; the size the coordinator first gave the author (two sessions, at most 6 USD) was wrong,
and the registered size was put to them at about 18:15 (about 31 sessions and 12 USD for the three arms above, an
inference from panel 262's 0.376 USD a session), its budget the author's answer. **Item 7, decision 2902's `## Prior
art`**, is written when 2902 closes, the historian's pages read again that day.

### The author's word on the cost, again, 2026-12-02 at about 07:50

R29's item 6, measured as the author's reading of the third amendment asked (lane intcost2, 2026-12-02 00:58,
instructions per callback between `wcost.hero`'s markers at `-O2`, lldb's count, three runs byte-identical): **Darwin
arm64 +306.00** (208.99 on `991f06a12` by its own stage 2, 514.99 on `ecd8e3af4`), **Linux arm64 +283.99** (220.00 to
503.99), **Windows x86-64 unrun** (the box never answered). Costcut's `00d608c30` rebuilt reads its +244 and +227
exactly; `main` at `6bfb753b8`, push 6's base, reads +298.00 and +271.99, so push 6 added +8 on Darwin (step 261b's
range question on every callback) and +12 on Linux. Of Darwin's +62 since costcut, `hero_cb_decide` +46, `hero_cb_give`
outlined +18 with `hero_cb_left` −9 (net +9), `hero_cb_enter_s` +7 (step 259c's bounded copy). The coordinator's
recommendation: widen the ceiling to +310, the reasoning of 2026-11-28 (six instructions, about 1 % of the 515 a
callback runs), and a task after the tag to recover the nine `hero_cb_give`'s outlining costs. The author's answer,
meant as: *I accept all your recommendations*. So **a callback under route (b'') may take +310 instructions at `-O2`**,
by the author's decision; the recovery is a task, never a condition of the tag. The `HERO_CB_DIRECT 2` road (a callback
whose stacked bytes its C type does not count) and Windows x86-64 stay unmeasured, said.

### The condition read, 2026-12-02

The third amendment was ratified *effective when push 6's CI reads green*. Push 6's run 46813044611, on `624d49c24`,
ended with 49 jobs green, 4 red and 2 skipped, the reds cases on their first native runs, repaired by steps 266a to
266d (lane ci18, merged at `2a99e9651`) and carried by push 7, `8165021f3`, whose run 46893944772 read 39 jobs success
and 0 failure before push 8's arrival cancelled it. Push 8's run 46914684356, on `90b6dfc02`, read 53 of its 55 jobs
success and 0 failure on 2026-12-02 at 20:05 CET, the net on all four platforms among them. **The coordinator's
reading**: push 8's green stands for push 6's, push 8 being push 6 with the repairs of its reds and texts alone, told to
the author at about 11:31 with no objection, the author answering at about 11:32 (meant as: *we will wait for push 8's
green anyway*). So R24's route (b'') is adopted from that green, and decision 2902 closed on it at about 21:51.
**Unread, a question rather than a premise**: whether one of push 6's four reds was a case § Push 4's run names for a
seat's veto, which would have suspended R24 for that seat until its repair; no job of push 8's run is red, its net
run on all four platforms with each platform's own skips.

**Ratified by the author's reading, 2026-12-01 at about 18:14**, the third amendment's, as § The author's reading of the
third amendment above records it in its own words (*the third amendment is ratified, by the author's reading*), R24's
route (b'') adopted from push 8's green as § The condition read says. Written beneath on 2026-12-07 in the form
`records/verdicts` reads, whose reader took neither that heading nor those words as an answer (defect 3185); nothing
above it changes.

### The author's word on the cost, a third time, 2026-12-11 at about 17:44

Task 3004's count, as lane r-runtime of round 274 read it that day at `dbc306cc1` (instructions per callback
between `wcost.hero`'s markers at `-O2`, lldb's count, three runs each, the instrument calibrated at three `nop`s
reading 3 and ten calls of a four-instruction function reading 40): **Darwin arm64** 209.00 on `991f06a12`, 535.00
on the round's tree, 528.00 with `hero_cb_give` made `always_inline`, **+319**; **Linux arm64** 220.00, 534.00,
525.00, +305. Of Darwin's rise since push 6, 19 a callback are `-fstack-protector-strong`'s (defect 3188,
`a340a9139`), the same tree built with that flag taken out reading 516.00. The coordinator's recommendation: widen
the ceiling to +320, the excess over +310 being the stack protector's, bought by robustness (CLAUDE.md
§ Precedence, rank 3 over rank 5). The author's answer, meant as: *5a, but I wonder whether a more binary number,
such as 512, would be better*. So **a callback under route (b'') may take +320 instructions at `-O2`**, by the
author's decision. The coordinator answered the question in the same exchange: a ceiling is the measured figure
plus room, never a round figure (CLAUDE.md, CL-069), and +512 would let about 190 instructions a callback of growth
pass unseen; read as a total, 512 is already below the 528 a callback runs. An answer of the author's choosing 512
after that is written beneath. The lane's control counts were still running at the decision, and Linux x86-64 and
Windows x86-64 stay unmeasured, owed by task 3004.

### The author's word on the cost, a fourth time, 2026-12-14, between 01:19 and 01:22

Task 3004's own counting step (`.github/workflows/owed-runs.yml`, `task=3004`, merged on round 274 at `cb163069d`),
run on this Mac on 2026-12-13 between 17:38 and 17:43 over `wcost.hero` at `d9833ce31` under Apple's lldb: **Darwin
arm64 566.00** a callback in one run, against the 528.00 of the reading of 2026-12-11 above; over that reading's base
of 209.00 on `991f06a12`, not counted again, **+357**, past the +320. Three rounds of the instrument on this Mac read
the runtime from before defect 3259's repair at 528 and the round's at 566, the same numbers in each round. The 38 by
function: `hero_rebind_ranges_seen` +26, `hero_rebind_live_range` +8 (new), `hero_rebind_range_life` +6 (new),
`hero_cb_decide` +6, `hero_cb_c_range_in` −5, and three others −1 each. That is defect 3259's repair: the runtime
learned whether a coroutine's stack is still alive, so it no longer takes dead memory for a live stack, robustness
bought at rank 3 over rank 5 (CLAUDE.md § Precedence). A count over the ceiling goes to the author (the decision of
2026-12-02): (a) raise Darwin's ceiling to +360, naming defect 3259 as its cause, and slim `hero_rebind_ranges_seen`
as work apart; or (b) keep +320 and rewrite `hero_rebind_ranges_seen` before the tag. The coordinator recommended (a).
The author's answer, in their words: *3004 a*. So **on Darwin arm64 a callback under route (b'') may take +360
instructions at `-O2`**, by the author's decision, its cause defect 3259's repair; slimming `hero_rebind_ranges_seen`
is task 3296, on M-promised-surface, never a condition of the tag. Linux x86-64 stays judged at +320 by task 3004's
job after the push. Linux arm64 and Windows x86-64 have not been counted since defect 3259's repair, so whether the
same repair carries them past +320 is unread, a question rather than a premise; a count past +320 on either goes to
the author by the same decision.

### The author's word on the cost, a fifth time, 2026-12-14, between 16:36 and 16:37

Task 3004's job (`.github/workflows/owed-runs.yml`, `task=3004`), dispatched by the author after round 274's push
and run on the hosted `ubuntu-26.04` leg over `1b861804b` (run 49300666826, job 151691807645, Ubuntu clang 21.1.8):
three interleaved rounds, the base `991f06a12` **223.01** a callback in each, today **600.00** in each, and the
`HERO_CB_DIRECT 2` road 710.00; today over the base, its greatest run against the base's least, **+376.99 on Linux
x86-64**, past the +320 by 56.99. A count over the ceiling goes to the author (the decision of 2026-12-02). Its cause
on this platform is an inference, not a measurement: Darwin arm64's 38 more since defect 3259's repair are counted
function by function above, and Linux x86-64 had never been counted before that repair, so how much of the +376.99 is
that repair's is unread. The coordinator recommended the ceiling of Linux x86-64 raised to +380 as Darwin's was to
+360, naming defect 3259's repair as its cause there by inference, the slimming staying task 3296; the other routes
put were a repair before the tag, or a count of the runtime from before defect 3259's repair first, each a run of the
job, about three to six hours by the owed runs of 2026-12-13. The author chose the first. So **on Linux x86-64 a
callback under route (b'') may take +380 instructions at `-O2`**, by the author's decision; the job holds today to
+380 since this commit, and task 3004 closes on its table. Linux arm64 and Windows x86-64 stay uncounted since defect
3259's repair, a question rather than a premise, a count past +320 on either going to the author by the same decision.
