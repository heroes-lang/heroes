# Panel 273: a stack run out in C that no walk climbs names no function, and the walk answers a Heroes function or nothing

**Status: provisional, author ratification pending.** Convened by the coordinator of M-delivered-toolchain on defect
3324 (`blocking`, `area:runtime`). **Soundness lane**: the compiler-engineer and the ffi-pragmatist, and the
completeness critic twice, on the briefs (`273-reports/critic-briefs.md`) and on the reports
(`273-reports/critic-reports.md`). The shared brief was written on 2026-12-19 from 15:44 and repaired from 16:16 on
the critic's first pass (`273-reports/briefs-repairs.md`, sixteen of seventeen repairs applied); the seats began at
16:31, stopped with the coordinator's session at about 16:36 and 16:43, and resumed on 2026-12-20 at 20:41 and 20:42;
the ffi-pragmatist closed at 22:38, the compiler-engineer at 22:52 (its x86-64 gates stopped by PID, the Mac on battery
at 16%), the critic's second pass ran from 22:53 and wrote its § 0 from 23:12; this synthesis was written by a
subagent of the coordinator from 23:14 (`date` at each, the times the files themselves give). The sitting's tree is
`4ff91abde`; its branch was fast-forwarded to `main`'s `ffb661b84` before this file was written, which moves
`CLAUDE.md` and the `/p` skill alone (`git diff --stat 4ff91abde HEAD -- runtime compiler tests spec` printed nothing).
Briefs: `docs/panel/273-briefs/`; reports and the two route patches: `docs/panel/273-reports/`; evidence:
`273-reports/evidence.tar.xz` and `evidence.md`. **No duration below is a measurement**: no seat took the clock.

**The lane, and what it gave up.** The critic's first pass recommended the full panel (its repair 2: every route
changes a runtime message a person reads, and the question may amend panel 156's R1); the author's instruction of
2026-12-19, relayed at 16:26, cut the work to fit two days and kept the soundness lane. Given up, said once: **the
blind reading, by a reader of the spec alone, of the three messages the routes print** (`stack exhausted in
heroes_c`, `stack exhausted` with no name, `in main.leaf`), and **the spec-warden's price** of any sentence a route
would need, and with them the price of two new messages the seats named and nobody priced, the compiler-engineer's
(c') and the ffi-pragmatist's Go-like wording (below). The spec holds no sentence on the message:
`grep -c 'stack exhausted' spec/heroes-spec.md` prints 0 (the brief's reading at 16:26, and again for this file on
the sitting's branch). The historian did not sit, so the decision carries no `## Prior art`.

## The proposal, as put to the seats

From `273-briefs/00-shared.md` § The question, in ten lines, verbatim:

> When a stack runs out inside a function of C that has **no call frame information** (no FDE in `.eh_frame`) and
> **keeps no frame record** (its frame register and, on AArch64, its link register hold no caller), what does the
> report name, and by what mechanism? Today, on Linux, `panic: stack exhausted in heroes_c`, the C function's own
> symbol, where the program's `main.leaf` (at `-O0`; `main.down` at `-O2`, `leaf` inlined) called it. The walk cannot
> step out of such a frame: no table describes it and no record names its caller. The sitting rules which mechanism
> establishes the caller, or that none is named, on Linux x86-64 and Linux arm64, and says what the same shape reads
> on macOS and Windows under each route. A route that names a function whose frame is not live is a false message, the
> class defects 3321 to 3324 are `blocking` for.

With the routes known before the sitting, stated neutrally: **(a)** a bracket around every call from a Heroes function
into C recording the caller where the handler can read it; **(b)** a scan of the stack above the fault for a return
address into a Heroes function; **(c)** `panic: stack exhausted` with no name where no Heroes function is
established; and routes nobody listed (question 5), with seventeen questions.

## How it sat

- **The critic read the briefs first** and the coordinator repaired them before any seat started; repair 2 (the full
  panel) was declined by the author's instruction above.
- **The compiler-engineer** built route (c) as a patch and a compiler (`sources 0c1bdcc21d6dbf14` on this Mac, Linux
  arm64 and Linux x86-64), its case, a harness ending `!panic line:` and the case's blessed emission, and ran its gates;
  it built routes (a) (`sources 272d102444d7c4ba`) and (b) (`b1`, `b2`) as prototypes **never for landing**
  (`compiler-engineer-route-a.patch`, `-route-b.patch`), and the shapes `s-stale`, `j-jump`, `t-spawn`, `cb-nest`,
  `co-one`, `co-two`, `e-null-nocfi` and three Darwin forms with their stripped variants.
- **The ffi-pragmatist** built a route nobody listed, **(e)+(c)**: the first frame read from the faulting function's
  own instructions where no table describes it, else no name (`ffi-pragmatist-route.patch`, version 2, `sources
  7b0dc3ce41279867`); measured route (b)'s stale word in C (`stale.c`), route (a)'s thread-local access and its price
  per call (callgrind), and ran the 16 watchdog cases under (e) on Linux arm64.
- **The critic's second pass** read both reports, the four patches and the seats' files, re-checked their numbers
  (§ 5: none false, two citations false, one omission), and ran nothing that builds. Its question 1, whether the
  compiler-engineer should attack (e)'s patch before the synthesis, was answered no by the coordinator: the Mac stood
  at 16% on battery at 22:52 and the attack needs mains power. **(e) therefore met no adversary**: the compiler-engineer
  never saw it (`grep -c -i prologue docs/panel/273-reports/compiler-engineer.md` prints 0).
- **Faults of the sitting, recorded.** The brief's container line, `docker run --platform linux/amd64
  heroes-linux:latest`, was refused to both seats with two different texts; each ran the image by its id or without the
  flag. The compiler-engineer wrote route (c) into its copy's `runtime/` at about 16:38 on 2026-12-19 while stages
  built from that copy, restored it at 16:38:41, and showed by the keys that no judging compiler read it (its § 0.1).
  Two report sentences are false as cited and are corrected here before anyone quotes them (§ Disagreements, 8).

## The verdicts

| seat | verdict | section | cost or delta | prediction | condition |
|---|---|---|---|---|---|
| compiler-engineer | **(c): approve, adopt.** **(b): veto** on soundness. **(a): veto as it stands** on soundness, held to *names only a frame on the stack that ran out*, and an objection on the ceiling. (c'): named, not built, not adopted | §1.12, §4.17, §1.1, §1.7; CLAUDE.md § 4 | (c): runtime code **six lines** of 32 added and 11 removed (the rest its doc and three comments made true), **zero lines of `compiler/`**, the compiler's own C the same bytes but the key; patch 9 files, 510 +, 11 − (367 of them the blessed emission) | at the round that lands 3324, exactly one file added under `tests/emission/` and none modified, and `emission` and `run` whole at 0 failed on this Mac | 1 `!panic line:` lands with the case; 2 the landing round's whole `run`, `emission` and `runtime`, and Windows' leg runs the case; 3 the comments at `stack.c:2031-2035` and `cfi.c`'s WHERE IT DOES NOT ANSWER in the same commit; 4 the record says panel 156's R2 was satisfied by correcting the code to the comment |
| ffi-pragmatist | **(b): veto** on soundness. **(a): object** (no ABI veto: same symbol, size, alignment). **(c): approve, as the floor.** **(e)+(c): approve with conditions** | §1.11, §4.19, §1.12; `stack.c:2031-2035` | (e)+(c): 13 files, 602 +, 4 −, `prologue.c` 315 lines; no emitted C moves, nothing per call into C | at the push that lands (e)+(c), the three `fixedbugs-3324` cases pass at both levels on the CI's Linux x86-64 and arm64 legs and on Darwin, and no shape built during M-delivered-toolchain makes the route name a function not on the stack | 1 `runtime`, `emission` and `run` whole and the CI's four legs, 3244's `-O2` read case by case on native x86-64; 2 the premise *no indirect jump lands inside the straight line* written as falsifiable, with `i-indirect` a committed case pinning no name; 3 the residue said as no name, never a C name. It would veto its own route on one shape where the reading and the call check accept a slot that is not the live return address |
| completeness critic | no verdict; § 0's eleven items, every one answered below | | | | (e) attacked before it is adopted, or adopted without it and said unattacked |

## What was measured

- **Today, the defect's shape** (`c-nocfi`, compiler at the tree's key `7054be7c6f54261f`): `panic: stack exhausted
  in heroes_c`, exit 134, 5 of 5 at `-O0` and `-O2` on Linux arm64 and on Linux x86-64 (emulated under Rosetta), both
  seats; and on this Mac in Darwin forms of each seat's own (`m-nocfi-*`, `m-nocfi`). **Darwin after `strip -x`**:
  `in hero_lock_drop` (the private and local forms) and `in main` (`m-strip-two`), 5 of 5, names of functions that
  never ran out of anything (`compiler-engineer.md` § 1.1). **Windows: unrun**, the box not started; read in the code,
  its vectored handler writes `panic: stack exhausted\n` alone (`stack.c:2214-2219`).
- **Route (c)**: `panic: stack exhausted` with no name for `c-nocfi`, `t-spawn`, `co-two`, `j-jump`, `s-stale` on Linux
  arm64 and x86-64 and for the Darwin forms, stripped ones included; `e-null-nocfi`'s `called from heroes_c` (a fault
  inside `heroes_c` told as if `heroes_c` were its caller) becomes `a null pointer was read through, at offset 0x10`;
  **every neighbour with a table unchanged** (`a-a64-lr`, `a-a64-pac`, `a-x86-leaf`, `b-deep`, `d-fnmatch`, `e-null`).
- **Route (b)**: on `s-stale`, a shape built to leave stale return addresses of a dead `main.ghost` below the live
  `main.leaf`, the scan names **the dead `main.ghost` 5 of 5** at `-O2` on arm64 and at both levels on x86-64, **with
  both of question 3's proofs** (`b2`), which refuse nothing by construction. In C (`stale.c`): a scan named a dead
  frame 20 of 20 under `smear` and 20 of 20 under `callv`, and the *instruction before is a call to the faulting
  function* proof 20 of 20 under `callv`.
- **Route (a)**: names the call's source function, `main.leaf`, at both levels, where the walk names the machine
  frame `main.down` at `-O2`; on **`co-two`** (a coroutine's `inner` calls C that switches to a second coroutine whose
  C runs out) it names **`main.inner` 5 of 5, live but on another stack**, because the runtime attributes the fault to
  the first coroutine's range within its 1 MiB window (a debug runtime's reading, kept in no file). Its price, **two
  measures of two brackets, neither the price**: the compiler-engineer's static count of `h_main_leaf` on Darwin, a
  four-statement bracket with two TLV calls, 26 to 56 instructions at `-O0` and 19 to 43 at `-O2`; the ffi-pragmatist's
  executed marginal per call on Linux arm64 under callgrind, a three-statement bracket, +13.0 at `-O0` and +3.0 at
  `-O2`. At least 1,084 blessed emissions would move.
- **Route (e)+(c)**: on Linux, `c-nocfi` reads `in main.leaf, inside the recursion of main.down` at `-O0` and
  `in main.down` at `-O2`, what defect 3321's cases pin per level, on arm64 and x86-64; `x-nullnocfi` reads `called
  from main.leaf` and `main.main`; `v-dynframe`, `r-nocfirec`, `l-loopback`, `i-indirect`, `n-notype` and
  `s-sharednocfi` read no name; `t-calltable` no name on arm64 and, at `-O2` on x86-64, no name 4 of 5 and the live
  `main.down` 1 of 5; on Darwin it is (c) alone. The watchdog cases under it on Linux arm64: `run` 14 passed, msan 14
  passed, the two Boost cases skipped. It also moves a neighbour that keeps a frame record: `k-keepfp` on x86-64 at
  `-O0`, `in main.down` today, `in main.leaf, inside the recursion of main.down` under (e), toward the exact name.
- **(c)'s gates**, the route's compiler judging itself: this Mac, `run fixedbugs-332` (3321's nine, 3322, 3323, 3324)
  12 passed, `run fixedbugs-3244` 7, `emission` narrowed 36 and 21, `runtime` 22, the net's own tests 843 all passed,
  `determinism`, `lines`, `warnings` narrowed 1 each, `canonical` 2 and `records` 37 whole, every one 0 failed; Linux
  arm64 the same narrowed counts, msan 12 passed, `runtime` 20 passed and 2 failed, the two `runtime/slots` reds
  (`sql.h`, `libsecret-1`) the container's, as the tree's own compiler reads them; Linux x86-64 `run fixedbugs-332` 12
  passed, its other five gates unrun. The critic re-read every count line (its § 5).

## Disagreements, stated plainly

1. **Which route is the most robust.** The ffi-pragmatist approves (e)+(c) as the more exact route that named no dead
   frame in any shape it built; the compiler-engineer adopts (c) and never saw (e); the critic says (c) cannot add a
   name, verified by reading its patch, and (e)'s robustness has not met an adversary. **Settled for (c)**, R1 below.
2. **Is `in heroes_c` a false message?** The compiler-engineer: on Linux the fault's own symbol is proven
   (`hero_own_symbol` answers only an `STT_FUNC` of nonzero size covering the pc), so *"`in heroes_c` is true there and
   route (c) drops a true name"* (`compiler-engineer.md:504-506`), against its own patch's doc, *a name the program did
   not write is a false message (defect 3324's, blocking)*. The ffi-pragmatist: true of the pc, false as the sentence
   `in <function>` reads. **Ruled false**, R2 below.
3. **Panel 156's R1**: no amendment (the compiler-engineer: R1's *best effort* permits *a Heroes name or none*) against
   one sentence amended (the ffi-pragmatist). **R3 writes the sentence**, for the author's reading.
4. **Panel 156's R2**: both seats satisfy it **by correcting the code to the comment**, not the comment to the code as
   R2 ordered; the record says so in those words (R1).
5. **The mechanism**: one rule in `hero_stack_blame_in` (the compiler-engineer's, `return first;` becoming `return
   NULL;`, three old filters removed) against seven filters at the printing sites (the ffi-pragmatist's, `return
   first;` kept, three filters added beside four old ones). **The one rule is taken** (R4).
6. **Darwin's preceding symbol**: *unrun* (`ffi-pragmatist.md:111-113`) against measured yes after `strip -x`
   (`compiler-engineer.md` § 1.1). Settled by the compiler-engineer's run; the ffi-pragmatist's binaries were not
   stripped. **Darwin's unwind entry**: an inference that none is written (`compiler-engineer.md:78`) against an entry
   of compact encoding 0 read with `objdump --unwind-info` (`ffi-pragmatist.md:101-104`); the measured one stands.
7. **Bars**: the compiler-engineer adds a bar the brief did not state, *names only a frame on the stack that ran out*,
   and vetoes (a) under it; the ffi-pragmatist objects to (a) without a veto. Consistent in outcome.
8. **Two sentences corrected before they are quoted** (the critic's § 5): `ffi-pragmatist.md:356-358`'s *refuses a CFA
   outside [lo, hi)* is false; the bound is `cfa < lo - HERO_STACK_WINDOW || cfa > hi` (`stack.c:897`) and a word is read
   in `[lo - 1 MiB, hi - 8]` (`stack.c:859`), both read again for this file. `compiler-engineer.md:440-441`'s
   `stack.c:2238` and `603-1078` are its patched copy's lines; the tree's are `stack.c:2218` and `603-1060`, and the
   substance, that Windows compiles none of (c), holds. And `ffi-pragmatist.md:262`'s *every cell as arm64's above but
   two* leaves out that (e) moved `k-keepfp` on x86-64 (§ What was measured).

## The resolution (provisional, author ratification pending)

### R1. Route (c), the compiler-engineer's patch, lands

`compiler-engineer-route.patch` as written: **where no walk reaches a Heroes function the report says `panic: stack
exhausted` with no name**, and `hero_stack_blame_in` answers a Heroes function or NULL, every `return` of it a symbol
`hero_stack_is_heroes` accepts or nothing; its six callers already print a name only under `who != NULL`, so the seven
reports that name a function answer one rule (stack exhausted, a fault passed on, a dead handle, a null pointer, the
crash handler, the stack protector; `frame.c`'s room bound already asks `hero_stack_is_heroes` and stands). The case
`fixedbugs-3324-a-stack-run-out-inside-c-no-table-describes-and-keeping-no-frame-record-names-no-function` with its
header per platform (Linux's ELF assembly, Darwin's own form, Windows plain C) and its blessed emission; the harness's
`!panic line:` ending (`tests/harness/expectation.hero`, with its test), since `!panic:` is a containment check that
today's `in heroes_c` meets; `stack.c:2031-2035`'s comment made true under its date; `cfi.c`'s WHERE IT DOES NOT ANSWER
saying the report names no function.

**Why it is the most robust**, in words (CLAUDE.md § Precedence, rank 3, and its amendment of 2026-11-22, *the most
robust solution now always wins*; design.md §1.12, where a false message is `blocking` and a missing one `adjacent`):
(c) **cannot add a false name by construction**: it removes names and every name it leaves is one today's walk already
gave, which the critic confirmed by reading every `return` of the patched function (its § 2). **It moves no emitted
byte**: the compiler's own C is the same bytes but the key (`cmp` with the line `hero_program_sources(void) {` taken out
printed nothing), and no blessed emission moves but the new case's own. (e) is more exact and was never attacked; one
shape read from its code could cost the whole report (§ Not adopted). Where the exact route and the route that cannot
lie disagree, this sitting takes the one that cannot lie and records the other for the author.

**What it owes at the landing** (the compiler-engineer's conditions, every one taken): the landing round's whole `run`,
`emission` and `runtime` judge it, and the CI's Windows leg runs the case (a plain-C arm, never run there; the Windows
leg at `4ff91abde` is red today on defect 3319's class, run 50470416629, so a Windows red on this case is read against
3319 before it is called the route's); the two comments move in the same commit; the landing commit's body says **panel
156's R2 was satisfied by correcting the code to the comment, not the comment to the code**; and the stale comment at
`stack.c:1807-1808` is repaired inline in the same commit, closing defect 3328 (R5), the file being one the patch already touches.

### R2. `in heroes_c` is a false message where the program's function ran out

The report's sentence, `panic: stack exhausted in <function>`, is read as the function whose running out the program
must fix. In the defect's shape that is the program's recursion (`main.down`, through `main.leaf`), and `heroes_c` is
where the pc happened to stand when the guard was touched. **The defect's own class rules it**: 3324 is `blocking` for
exactly this output, a function the program's report names where the program's own function ran out, while defect 3323
was classed `adjacent` for a report that names no function (its § Class). The compiler-engineer's sentence reads *true*
as *the pc lies inside that symbol*, which is a fact about the address and not about what the sentence tells a reader;
and on Darwin the same `first` returns names that do not even cover the pc (`hero_lock_drop`, C's `main`), so *proven*
is a platform's property, not the report's. So that sentence is not followed, and its consequence, *(c) drops a true
name*, is read as *(c) drops a name that is true of the pc and false as the report says it*.

**(c'), the C function named as C's only where its symbol is proven to cover the pc**, is recorded unbuilt: on Linux
`heroes_c` in words of its own (the way `signest.c` writes a C handler in backticks), never as if it were a Heroes
function, and nothing on Darwin, where `dladdr` gives no size. It is a new message and a platform-split answer, which
the lane did not price. **The compiler-engineer's condition for it**: a measured program whose reader needs the C
function's name to act and has no other way to get it; none was measured.

### R3. Panel 156's R1 is narrowed by one sentence, not repealed

R1, *No symbol is pinned. The contract is the sentence and the offset; `called from ...` is best effort*, stands for
WHICH frame is named (it moves with `-O`, `.leaf` at `-O0` and `.down` at `-O2`, and (c) keeps that). **The sentence
this sitting adds, for the author's reading**: *best effort names only a function of the program; where no walk
establishes one, the report names none.* Four reports obeyed it before this sitting and (c) makes the other three. When
it is ratified, a dated line under panel 156's R1 points here (a record is never rewritten; the line is appended).

### R4. The rule is written once, in the walk

`hero_stack_blame_in` answers a Heroes function or NULL, and the three filters a caller once needed (`stack.c:1581`,
`os.c:603`, `stack_check.c:89`) go, `os.c`'s comment rewritten to say why it once needed one. The ffi-pragmatist's seven
filters are not taken: a future caller of the walk would print `first` unless it remembered, and the robust form is the
one a new caller cannot forget (the critic's § 3).

### R5. What the sitting found beside the defect, filed by class

| defect | class | what |
|---|---|---|
| 3327 | adjacent | a fault on a second C coroutine's stack, made by C running on a first coroutine, is attributed to the first coroutine's range within `HERO_STACK_WINDOW` |
| 3328 | improvement | `stack.c:1807-1808` names x86-64 and Windows as targets where a callback runs in place, which `thread.c:163-168` corrected on 2026-11-29 |
| 3329 | adjacent | a routine with no table that keeps the caller's frame register is told `in main.down` at `-O0`, no recursion clause, where `main.leaf` called it |
| 3330 | adjacent | on Linux the defect's shape names no function once (c) lands, where `main.leaf` (`main.down` at `-O2`) called it; (e) is its candidate |

Filed by this synthesis on 2026-12-20 between 23:23 and 23:24 (`date` after the last), from drafts read first with `draft`: https://github.com/heroes-lang/heroes/issues/3327, https://github.com/heroes-lang/heroes/issues/3328, https://github.com/heroes-lang/heroes/issues/3329 and https://github.com/heroes-lang/heroes/issues/3330, milestone M-delivered-toolchain. **Why each class**: defect 3327's (`co-two`'s) message is true today (C's own symbol,
or nothing under (c)), but the walk is bounded by the wrong stack's range and any record-keeping route turns it into a
false name, as (a) did; it becomes `blocking` if a variant is shown naming a frame of the first coroutine today (a frame
record on the second stack chaining into the first), unrun. The comment moves no program's behaviour or message: a
reader of the runtime is misled, nobody running a program is; it is repaired inline by R1's landing commit, which
closes it. `k-keepfp`'s message is true (`down` is live) and less exact, defect 3323's class, with a cause that is not
3324's (the walk starts from the caller's live frame register and skips `leaf`). The residue is the same class, the
critic's item 4: with (e) deferred, the no-name it leaves would otherwise age unwatched.

**Not filed, and why**: the **plain `-O2` silent exit 139** of defect 3244's callback case
(`fixedbugs-3244-a-callback-into-a-packages-function-exhausting-the-stack-is-named-whole`) under emulated x86-64, the
tree's runtime 3 of 10 and 17 of 30, either route's about the same, arm64 30 of 30 named (`ffi-pragmatist.md`, its §
The defects' cases): new beside the known `--sanitize` and msan reds of `619479345`'s body, and `blocking` only if a
native x86-64 run reproduces it (`.claude/rules/platforms.md`: a platform fact is run on the platform); the critic read
run 50470416629's native x86-64 shards green at `4ff91abde`, one run, which a flake of one in two passes half the time.
**Its settling**: that one `-O2` binary run 30 times on a native x86-64 machine. **Darwin's stripped names**
(`in hero_lock_drop`, `in main`): inside 3324's item, same cause (`return first;`), repaired by R1 by the same line
(`m-nocfi-local` under (c) after `strip -x`, no name 5 of 5 at each level), unpinned by any case. **Two floors no route
raises**, both unrun questions: a Darwin pc whose nearest preceding exported symbol is an `h_` function, returned at once
as the fault's own; and a C function whose name is led by `h_`, named as the program's under every route.

## Not adopted

- **(e)+(c), the ffi-pragmatist's prologue reading, is the richer alternative the author may choose**, and it is not
  adopted because **it met no adversary**. Its evidence of no false name rests on the shapes its author chose, and
  partly on a prototype that is not the patch: the stale-word measurement is `stale.c`'s `prologue_ra_slot`, about 40
  lines with no call check and no re-entry search, never `prologue.c`, which ran on no shape whose stale words name
  another Heroes function (the compiler-engineer's `s-stale`, `co-two`, `j-jump` and `t-spawn` exist and were not run
  under it); in `c-nocfi` and `k-keepfp` an exact row and one off by a slot print the same name; and `i-indirect`, the
  shape that broke its admitted premise, gave a wrong row most likely saved by a zero word, not by the call check. **The
  critic names a shape that would make it lose the whole report**, read from the code and unbuilt: an entry by jump
  with the caller's frame in place (a `.cold` part, a shared tail) makes the row under-count, and the slot it names can
  stand in the guard region, which `hero_stack_c_word` admits (`[lo - 1 MiB, hi - 8]`); the read comes before the call
  check and before `panic: stack exhausted` is written, SIGSEGV is blocked inside the handler (`sa_flags = SA_SIGINFO |
  SA_ONSTACK`, `stack.c:1287`), so the process ends by the signal, **exit 139, nothing printed**: worse than today and
  than (c), on the ffi-pragmatist's own veto ground. And its patch lacks its three cases' blessed emissions (`emission`
  red at the gate until they are blessed), the harness ending that pins a report naming nothing, a Darwin case of the
  defect's shape and a Windows run, and writes the rule in seven places.
  **What adopting it later owes**: the compiler-engineer's attack on `ffi-pragmatist-route.patch` with the critic's
  shapes 6 (its own `s-stale`, `co-two`, `j-jump`, `t-spawn`, minutes, the files exist) and 1 to 4 (the entry by jump,
  an entry not at the symbol's first byte, an AArch64 store over the saved slot, `i-indirect` over a region dirtied
  with a live-looking return address), on native Linux arm64; the ceiling read of a 315-line two-ISA decoder in the
  signal handler (design.md §1.1, §1.7), owed and absent; its emissions blessed; its residue pinned through `!panic
  line:`. **What landing (e) after (c) costs**, the critic's reading of the two patches: nothing of (c) is thrown away,
  (e) sitting inside `hero_stack_up_through_c` and composing with the walk's NULL contract, its three filters redundant;
  the later change is `prologue.c`, `symbols.c`'s two functions, `runtime.c`'s include, `hero_stack_up_through_c`'s
  eight lines and its cases with their emissions, and the (c) case's Linux expectation rewritten to (e)'s names (or the
  case narrowed to Darwin). Defect 3330, the residue of R5, is where it would land.
  **2026-12-25, the adversary came, and (e) names functions that have returned.** The critic's shape 2, an entry not at
  the symbol's first byte: a routine of assembly with a second entry past its saves has pushed less than the reading
  sums, so the word taken for the return address is one its caller never wrote, and an earlier, direct call of the same
  routine had left its own return address there. Every check passes. The patch, on the runtime of
  32d9766dfc06c087b701f89d0127e1a2a50aa82b, said `stack exhausted in main.quiet` and `called from main.quiet` at `-O0`,
  5 runs of 5 each on Linux arm64, with `quiet` returned. That is the shape § What a veto would compel says the
  ffi-pragmatist vetoes its own route on. The two shapes are cases now,
  `tests/golden/run/c-entered-past-its-saves-*`, red with the route and green without it. **Refused for good by the
  author that day** (§ Author's verdict), so (e) is no longer defect 3330's candidate, here nor in the table above.
- **(b), the scan: vetoed by both seats**, a dead frame named 40 of 40 runs with stale words in C and 5 of 5 on
  `s-stale` with both proofs.
- **(a), the bracket: vetoed by the compiler-engineer** on soundness (`co-two`, a live frame on another coroutine's
  stack) **and objected to on cost by both**, with the instruction counts each measured (§ What was measured), the
  `-O2` name diverging from the walk's, the recursion clause never said, and question 2's other doors unbracketed.
- **(c')**: recorded unbuilt (R2).
- **A door around every extern call** (panel 263's (b'') made universal: the one route whose record is provably the
  stack's) and **a bracket only where the target lacks an FDE** (an extern's target in a shared object is resolved at
  load): the compiler-engineer's, the first not built, its price a stack switch per call into C, the second rejected on
  that reading.
- **The ffi-pragmatist's Go-like wording**, *inside the C function `heroes_c`, called from `main.leaf`*: a new message,
  the spec-warden's and the llm-ergonomist's to price, which the lane did not convene.

## What a veto would compel

The compiler-engineer's veto of (b): no scan lands in any form short of a proof a handler can ask that a word below the
fault belongs to a live frame. Its veto of (a): no bracket lands until `co-two` names nothing under it, the runtime's
attribution of a fault to a coroutine's stack repaired (defect 3327), with a per-call cost measured acceptable by
`compare`. The ffi-pragmatist's veto of (b) compels the same. **The ffi-pragmatist's own condition on (e)**: one shape,
any platform, where the reading and the call check accept a slot that is not the live return address, and it vetoes its
own route; the critic's shapes 1 to 4 are candidates, unbuilt. No veto touches (c).

## The alternative recorded, so the author can choose it

CLAUDE.md § 4 records what conservative would have been; here the roles are reversed: **the adopted route is the one
that cannot lie, and the complete route is the one held back.** Choosing (e)+(c) now means landing an unattacked
two-ISA decoder in the signal handler, with the attack and the ceiling read above owed first, so that the defect's shape
names `main.leaf` on Linux instead of nothing; choosing (c), the recommended answer, closes the false message today and
leaves the exact name to the residue defect, where (e) lands once it has survived an adversary.

## What is open and unrun

- **Windows**, both routes: the box was not started; (c) compiles nothing there by the code, and its case's plain-C arm
  was never run there.
- **Native Linux x86-64 for the route**: every x86-64 reading of both seats is Rosetta's; the critic read CI run
  50470416629's native x86-64 shards green at `4ff91abde`, which is the tree, not the route. The CI's leg after the
  push is the platform. Five of (c)'s six x86-64 gates are unrun (the compiler-engineer stopped them on battery).
- **The self-build clock**: taken by neither seat. (c) moves no emitted byte but the key, so that the compiler builds
  at the same speed is an inference; the milestone close's `latency record` measures it.
- **The watchdog cases under the route**: under (c) nowhere; under (e) Linux arm64 only; x86-64 under neither.
- **(e)'s attack shapes**; the three cases of either seat run against the tree's runtime through the harness (both rely
  on the shapes' control runs); a `dlopen`ed object under (c); a thread C starts that calls back; the outer C after a
  callback returned; the two floors of R5.

## Predictions to score

- **compiler-engineer**, registered as written: *with route (c) as in `compiler-engineer-route.patch`, the round's
  closing commit adds exactly one file under `tests/emission/` and modifies none (`git diff --stat <base> <head> --
  tests/emission`), and its gate reads `emission` and `run` whole at 0 failed on this Mac. A moved emission or a red
  `run` case outside 3324's falsifies it.* Checkable at the round that lands defect 3324, inside M-delivered-toolchain.
- **ffi-pragmatist**, registered as written: *at the push that lands (e)+(c), the three `fixedbugs-3324` cases pass at
  both levels on the CI's Linux x86-64 and arm64 legs and on Darwin (Windows skipped by name), and no shape built during
  M-delivered-toolchain makes the route name a function that is not on the stack. Falsified by one such shape, or by a
  CI Linux leg red on a 3324 case.* Its first half becomes checkable only at a push that lands (e)+(c), so it waits on
  the author's answer or on the residue defect; its second half is checkable at M-delivered-toolchain's close, against
  the route that has landed by then.

## The decision

Filed by this synthesis at 23:24 on 2026-12-20 (`date` read 23:24:38 as `file` returned), open, its first field
`**panel 273**`, kind `decision`, area `runtime`, milestone M-delivered-toolchain, as decision 3331:
https://github.com/heroes-lang/heroes/issues/3331. Its recommendation is R1 to R5; its *What the author may turn* is
§ Not adopted's (e)+(c) with what it owes, (c'), R3's sentence and the classes of R5.

## Author's verdict

**Pending.** A yes ratifies R1 to R5: route (c) lands as R1 writes it, with its conditions; `in heroes_c` is a false
message where the program's function ran out (R2); panel 156's R1 takes R3's sentence; the rule is written once in the
walk (R4); the filings stand by the classes R5 gives. What the author may turn: **(e)+(c) in place of (c)**, with what
§ Not adopted says it owes before it lands; (c') in place of the no-name answer on Linux; R3's sentence left unwritten;
and any class of R5.

**Ratified by the author's reading, 2026-12-21 at about 00:34** (the coordinator's `date` read 00:34:16 as the
answer was applied), to the coordinator's `/decide` batch on decision 3331, in the author's words: *1a 2a 3a*. So
R1 to R5 are adopted as § The resolution writes them: route (c) lands as R1 writes it, with every condition R1 lists,
as the repair of defect 3324; (e)+(c) and (c') are not taken, (e) staying the candidate of defect 3330 once it has met
the attack § Not adopted says it owes; R3's sentence is appended under panel 156's R1 by the commit that records this
reading; and the classes of R5 stand. A reading, not by delegation. Decision 3331 is closed on this reading.

**And on route (e), 2026-12-25 between 23:17 and 23:19**, as the coordinator recorded it: once the route had met its
adversary (§ Not adopted, the dated lines), the author answered yes to the recommendation put with the table of runs, no
name rather than a false one. So (e) is refused for good, the sentence above that leaves it *the candidate of defect
3330* ends here, and 3330 closes with its report naming no function.
