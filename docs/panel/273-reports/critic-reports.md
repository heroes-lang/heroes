# Panel 273, completeness critic, SECOND PASS (the two seats' reports, before the synthesis)

Begun 2026-12-20 at 22:53 CET (`date`: `Sun Dec 20 22:53:22 CET 2026`), in the sitting's worktree
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-273` (HEAD `4ff91abde`). Read: the skill's step 3b;
`00-shared.md`, `compiler-engineer.md`, `ffi-pragmatist.md`; the first pass `critic-briefs.md`; the two reports
(`compiler-engineer.md`, 581 lines; `ffi-pragmatist.md`, 437 lines, `wc -l`); the four patches; the seats' files under
`.claude/worktrees/273-compiler-engineer/build/p273-ce/` and `.claude/worktrees/273-ffi-pragmatist/build/p273-ffi/`.
Reads and cheap re-runs only: no build, no container, no timing, no GitHub write, no paid run (the Mac on battery, 16% at
22:52 by the coordinator's reading). Written as I go; section 0 last.

Verdicts on a seat's number: **VERIFIED** (the command I ran and what it printed), **FALSE** (the same), **UNVERIFIABLE**
(why). Line numbers `ce:NN` are `compiler-engineer.md`'s, `ffi:NN` `ffi-pragmatist.md`'s; `stack.c:NN` is the tree's
(`4ff91abde`) unless it says *patched*.

## 0. What the synthesis must decide or say, most consequential first

(Written last, from 23:12, `date`.)

1. **(e) has met no adversary, so it cannot be adopted as the most robust route on the shapes its author chose** (§ 1,
   § 2). Its stale-word evidence is `stale.c`'s separate prototype, not `prologue.c`; `prologue.c` never ran on a shape
   whose stale words name another Heroes function (the compiler-engineer's `s-stale` exists and was not run under it);
   `c-nocfi` and `k-keepfp` cannot tell an exact row from a wrong one; `i-indirect`'s wrong row was most likely saved
   by a zero word, not by the call check. **Decide**: the compiler-engineer attacks `ffi-pragmatist-route.patch` with
   § 1's shapes 6, 1, 2, 3 and 4 on Linux arm64 before the synthesis (mains power needed), or the synthesis adopts
   without (e) and says (e) is unattacked.
2. **A wrong row from (e) can lose the whole report** (§ 1, shape 1): the slot is read in `[lo - 1 MiB, hi - 8]`, which
   holds the guard, before the call check and before `panic: stack exhausted` is written; SIGSEGV is blocked in the
   handler, so a fault there ends the process by its signal, exit 139, nothing said. That is worse than today and than
   (c), on the ffi seat's own veto ground (*"read memory it cannot bound"*) and design.md §1.12. Read in the code,
   unbuilt; a short shape (a jump into a second sized routine with the first one's frame in place, as a `.cold` part is).
3. **Say in words which route is "most robust"** (§ 2). (c) cannot add a name, verified by reading its patch; (e) adds
   names that rest on the decoder alone, its backstop a proof for direct calls only, and it takes precedence over the
   frame-record walk in every function of the executable with no table. Under CLAUDE.md § Precedence (rank 3, the
   author's amendment of 2026-11-22) the case for (e) is unmeasured; the one not adopted is recorded as § 4 asks.
4. **The two patches conflict and neither contains the other** (§ 3): two comment hunks collide; each patch's case is
   red under the other's runtime on Linux; the ffi seat's lacks its three blessed emissions (`emission` red at the
   gate), `!panic line:`, a Darwin case of the defect's shape and a Windows run, and writes the rule in seven places
   where the compiler-engineer's writes it once. **Decide the mechanism apart from (e)**: the walk's one rule in
   `hero_stack_blame_in`, or seven filters. Landing (c) now and (e) later costs one case's Linux expectation and throws
   nothing away; if (e) is deferred, the Linux no-name residue is filed as its own item, or the `adjacent` it is ages
   unwatched.
5. **Rule whether `in heroes_c` is false** (§ 7.1). `ce:504-506` calls it a true name that (c) drops, against its own
   patch's doc and the defect's `blocking` class; the ffi seat reads it false by the sentence. It decides whether (c')
   is a candidate and what R1 says.
6. **Panel 156's R1 and R2**: R1 amended by one sentence (the ffi seat) or not at all (the compiler-engineer); the
   synthesis writes the sentence or says none is needed, for the author's reading. Both seats satisfy R2 by correcting
   the code to the comment, and the record should say so in those words.
7. **The unfiled findings** (§ 4): the `co-two` misattribution, `adjacent` with one question that would make it
   `blocking`; the **plain** `-O2` silent exit 139 on defect 3244's callback case under emulated x86-64 (new: the known
   reds were `--sanitize` and msan; the tree's runtime 20 of 40, arm64 0 of 30; one native CI pass at `4ff91abde` does
   not settle it), `blocking` if a native run reproduces it; `stack.c:1807-1808`'s stale comment, repaired inline in the
   landing commit; Linux x86-64's `k-keepfp` at `-O0`, `adjacent`; Darwin's `strip -x` names, inside 3324's item.
8. **Two report sentences to correct before they are quoted, one omission to state** (§ 5, § 2): `ffi:356-358`'s
   *"refuses a CFA outside [lo, hi)"* is false (the bound is `[lo - 1 MiB, hi]`, `stack.c:897`); `ce:440-441`'s line
   numbers are the patched copy's (the tree's are `stack.c:2218` and `603-1060`); and (e) moves a neighbour that keeps a
   frame record (x86-64 `k-keepfp`, `-O0`, `in main.down` to `in main.leaf, inside the recursion of main.down`),
   which `ffi:262` does not say.
9. **Say unrun** (§ 6): Windows for both routes (and its leg red today on defect 3319's class, run 50470416629),
   native x86-64, five of (c)'s six x86-64 gates, (e) version 2's x86-64 cases, `emission` under (e), the watchdog cases
   under (c) and on x86-64, the self-build clock, and either seat's cases run against the tree's runtime through the
   harness.
10. **The floor no route raises** (§ 2): Darwin's nearest preceding `h_` symbol, and a C function whose name is led by
    `h_`, each named as the program's under every route; both unrun questions.
11. **What the soundness lane gave up** (§ 6, last bullet): the blind reading of the three messages, the
    compiler-engineer's (c') and the ffi seat's Go-like wording, each a new message for the spec-warden and the
    llm-ergonomist.

## 1. Question 1: (e) was judged by one seat. The shapes that would make its reading accept a slot that is not the live return address

What (e) is, read in `ffi-pragmatist-route.patch` (applies to `4ff91abde`: `git apply --check` in `panel-273`
silent, 23:00): where no table row covers the pc, `hero_prologue_row` reads the instructions from the first byte of the
one `STT_FUNC` covering the pc to the pc, through a closed set (x86-64: `endbr64`, `push`, `xor r32,r32`, `48 89 /r`,
`sub $imm,%rsp`; AArch64: `paciasp`, `nop`, `bti`, `stp`/`str` to `[sp]`, `sub sp`, `add x29,sp`, `mov xN,xzr`),
refuses a direct branch from `[pc, end)` back into `[start, pc]`, and after the first step asks
`hero_prologue_called`: the word before the return address is a direct call **of the function's first byte** or
**any call through a register** (x86-64 two bytes `ff d0..d7`, AArch64 any `blr`). If the return address's symbol is
`h_`-led the walk answers it (`hero_stack_up_through_c`, FOUND). The patch's own doc names what stays assumed: *no
indirect jump lands in the straight line*.

**Three facts that bound how much the seat's runs prove** (each read, not inferred):

- **The stale-word measurement is not of the patch.** `ffi:84-86`'s PRO column is `build/p273-ffi/stale/stale.c`'s
  `prologue_ra_slot` (:120-169), a separate prototype of about 40 lines: no call check, no re-entry search, the
  function's start known to the test program, x86-64 `sub $imm8` taken for any byte. `prologue.c` was never run on a
  shape whose stale words name **another** Heroes function: the compiler-engineer's `s-stale` (in
  `273-compiler-engineer/build/p273-ce/rv/shapes/s-stale/`) was not run under (e), nor `co-two`, `j-jump`, `t-spawn`.
- **In `c-nocfi` and `k-keepfp` a wrong row would print the same name.** The words the earlier depths left are
  `leaf`'s and `down`'s, and `leaf`'s return addresses follow a direct `bl`/`call` of the routine's first byte, which
  `hero_prologue_called` accepts; so these shapes cannot tell an exact reading from one off by a slot. The first
  pass's repair 16 said this of route (b) (`00-shared.md:240-247`); it holds of (e) word for word.
- **Both premise-breaking shapes the seat built were saved by what lay in the slot, not by the reading.** `ffi:219-222`:
  in `i-indirect` the reading *"accepts and gives a row one pass deep"*. Read from the shape (`shapes/i-indirect/shape.h`):
  each 16-byte block stores `n` at `+0` and never writes `+8`; the row's slot is `sp+24`, an unwritten word of a region
  the recursion reaches for the first time, so most likely zero, refused by `if (ra == 0) return 0;`
  (`stack.c:907`) before the call check is asked. *"The call check (or the step's bounds)"* is the seat's own hedge; that
  the call check was exercised is an inference, unrun. Its condition 2 (a committed `i-indirect` case as *"a test that
  fires"* for the call check) would then test the zero word, not the check.

**The shapes neither seat built**, most dangerous first. *Short* means a header of 10 to 40 lines over the review's
`main.hero` and `build.sh`, run in the arm64 container (native) as the seats ran theirs.

| # | shape | what (e) does with it, read in the patch | outcome to expect | build |
|---|---|---|---|---|
| 1 | **An entry by jump with the caller's frame in place** (a `.cold` part, a shared tail: `heroes_big: push %rbp; xor; sub $3072,%rsp; jmp heroes_tail` and a sized `heroes_tail: push %rbx; ...`) | reads from `heroes_tail`'s first byte, so the row under-counts by the 3 KiB `heroes_big` took; the slot it names lies within a few words of the faulting `sp`, which can stand in the guard (`hero_stack_ran_out`'s `sp_low` admits `sp` from `lo - 1 MiB`, `stack.c:1758`). `hero_stack_c_word` admits any word in `[lo - 1 MiB, hi - 8]` (`stack.c:859`), and the guard sits just below `lo` (`stack.c:616-617`); the read comes **before** the call check, inside `hero_stack_blame_in`, before `panic: stack exhausted` is written (`stack.c:1788-1790`) | **a fault inside the handler**: SIGSEGV is blocked there (`sa_flags = SA_SIGINFO \| SA_ONSTACK`, `stack.c:1287`, no `SA_NODEFER`), so the kernel ends the process by the signal: exit 139, **nothing said**. Worse than today (the C name) and than (c) (no name): a robustness regression, design.md §1.12. Read in the code; the kernel's rule for a blocked synchronous signal is an inference, unrun | short, both architectures |
| 2 | **An entry that is not the symbol's first byte** (`heroes_outer: push %rbx` falling into a global label `heroes_inner` with no `.type`/`.size`, or a `.size` written past the next routine; C calls `heroes_inner`) | the reading counts a push that never ran: the slot is 8 bytes above the live return address, the caller's lowest word (at `-O0` likely `leaf`'s alignment slot, unread) | refused where that word is zero or follows a direct call of another function; **a dead name** where it is a stale return address after an indirect call into a Heroes function (shape 5) | short |
| 3 | **AArch64: a store of another register over the saved `x29`/`x30` slot** (`stp x29,x30,[sp,#-16]!; ...; str x1,[sp,#8]`) | `hero_prologue_saved` records the first save and nothing asks whether a later `stp`/`str` of another register overwrote it; both are in the accepted set | the slot holds `x1`; a dead name if `x1` holds a return address that passes the call check | short (3 instructions added to `c-nocfi`) |
| 4 | **`i-indirect` over a dirtied region**: before `leaf` runs the loop, a Heroes `ghost` recursion near the stack's bottom calls the routine in a mode that returns its own `x30`/return address, and C smears that value over the bottom 64 KiB | the row is one pass deep (the seat's own reading); the slot now holds `ghost`'s return address after `bl heroes_c`, **a direct call of the function's first byte** | **a dead name**, `main.ghost`: the seat's own `callv` (the proof "the instruction before is a call to the faulting function" passed a dead word 20/20) applied to (e) behind its one admitted premise. The seat's veto condition (`ffi:421-422`) would then veto its own route | short to medium |
| 5 | **The call check's breadth** | it accepts any word after `call *%reg`/`blr`, whatever the target, and on x86-64 reads two bytes with no instruction boundary (`b[-2] == 0xff && (b[-1] & 0xf8) == 0xd0`), so a word after `ff d0` inside a longer instruction passes; a Heroes call through a function value (`compiler/emit/ops.hero:172-174`) leaves such return addresses | the check is a proof for direct calls only; it is the backstop of shapes 2 to 4 | the stale word of 2 to 4 |
| 6 | **The compiler-engineer's existing shapes under (e)**: `s-stale`, `co-two`, `j-jump`, `t-spawn` | `s-stale`'s stale words are `ghost`'s after direct self-calls (refused by the check); `co-two` faults 0x50160 bytes below `lo`, inside the window | expected live or no name; **cheap: the shapes and scripts exist** | minutes |
| 7 | **PAC without a table** (`paciasp` before `c-nocfi`'s `stp`) | accepted, signature stripped by `hero_stack_unsigned`; `pacibsp` and `blraa` refused | a confirmation, not a falsifier; the image has `paca` (`00-shared.md:392`) | short |
| 8 | **A fault inside the prologue itself** (`push %rbp` or `stp ...!` faulting) | the faulting instruction is not read, the return address taken at `sp` or from `lr`: right by construction | confirmation; the guard's position decides where the fault lands, so it is hard to pin | hard to pin |
| 9 | **A signal frame**: a C handler with no table, on the thread's stack, whose frame runs out | the return address is the C library's sigreturn trampoline, outside the executable, so `hero_own_readable_code` refuses | no name; whether `heroes` ever links statically (the trampoline then inside the executable) is unrun | medium |
| 10 | **JIT, `mprotect`ed or unmapped text** | outside the executable's symbols: refused. But `hero_own_readable_code` asks the FILE's `PF_R`/`PF_X`, not the live mapping: text a program remapped execute-only or unmapped is read in the handler (shape 1's outcome) | a fault inside the handler, nothing said | medium |
| 11 | **`-fomit-frame-pointer` leaves with a red zone** | `sp` unmoved; a `mov` into the red zone before the pc refuses; at `pc == start` the slot is `sp`, right | low risk | short |
| 12 | **The PART path**: the routine's return address lands in another C function with no table | after (e)'s first step the frame-record walk starts from the slot's saved frame register instead of the fault's; today's admitted stale-record risk (`stack.c:124-127`) from a new starting point | `r-nocfirec` (frame register zeroed) named nothing; a caller keeping a stack address in `rbp` as a general register is unbuilt | medium |

**Two premises the patch's doc does not list as assumed**, which shapes 1 to 3 attack: that the function was
**entered at its symbol's first byte** with the stack as a call leaves it (v2's search sees only branches inside the
function, and the call check is asked of the slot the row names, which is not the return address when the row is
wrong), and on AArch64 that **no store overwrites a saved slot**.

**Should the compiler-engineer attack (e)'s patch before the synthesis?** Yes, and it is the one step that can change
the resolution: shapes 6 (minutes, the files exist), 1, 2, 3 and 4, on Linux arm64 native, with `ffi-pragmatist-route.patch`
applied in its own copy (it applies to `4ff91abde`) and its runtime passed to `build.sh` as the seat passed its own.
That seat never saw (e) (`grep -c -i prologue compiler-engineer.md` reads 0), and its
veto ground (`compiler-engineer.md` brief, :10-12: *"read in the handler a word or a record it cannot bound"*) reaches
shape 1 directly. Its ceiling read of a 315-line two-ISA decoder in the signal handler (design.md §1.1, §1.7, *fits one
person*) is also owed and absent. **What stands in the way**: the Mac at 16% on battery (22:52); the attack needs mains
power. If the synthesis cannot wait, it adopts without (e) and says (e) is unattacked (§ 3 prices that).

## 2. Question 2: the robustness ranking

**(c) cannot add a name, by construction, and that is VERIFIED by reading its patch**: after
`compiler-engineer-route.patch`, every `return` of `hero_stack_blame_in` is a symbol `hero_stack_is_heroes` accepted
or `NULL` (the first line returns `first` only when it is `h_`-led; FOUND only when `hero_stack_symbol(pc - 1)` is;
the link register and the frame records only under `hero_stack_is_heroes`; `return first;` becomes `return NULL;`),
and its six callers (`grep -n 'hero_stack_blame_in(\|hero_stack_blame('`: `stack.c:1580`, `:1789`, `:2050`, `:2063`,
`stack_check.c:87`, `os.c:598`) print only that. It removes names; every name it leaves is one today's walk already
gave. Its code is six lines (VERIFIED, § 5).

**(e)+(c)'s claim, *"no dead frame in any shape built"* (`ffi:410`), rests on the shapes its author chose.** The
shapes that could tell an exact row from a wrong one are those whose stale words name another Heroes function, and
none of those was run under `prologue.c` (§ 1, the three facts). The one shape that broke the admitted premise gave a
wrong row, saved by the slot's contents. The backstop is a proof for direct calls only (§ 1, shape 5), and the seat's
own `callv` shows that even a direct-call proof passes a dead word from an earlier call of the same function. And (e)
**takes precedence over the frame-record walk** for every function with no table, not only those that keep no record:
`k-keepfp` on Linux x86-64 at `-O0` read `in main.down` under the tree's runtime and `in main.leaf, inside the
recursion of main.down` under (e) (`amd64/control-shapes.txt` against `amd64/route-shapes.txt`, both read 23:00). The
change there is toward the exact name; it also means a wrong row would replace a walk's true name with a decoded one in
every such function of the executable. `ffi:262` (*"Every cell as arm64's above but two"*) does not say that this
neighbour moved.

**So, against design.md §1.12 (a false message `blocking`, a missing one `adjacent`) and CLAUDE.md § Precedence (rank
3; the author's amendment of 2026-11-22, *the most robust solution now always wins*)**: the claim is **not measured
over enough shapes to adopt (e)+(c) as the most robust route**. (c) is the route that cannot lie; (e) is the more
exact one, whose robustness has not met an adversary, and shape 1 gives a concrete way it could lose the whole report.
The synthesis owes the sentence that says which it calls *most robust* and why, and records the other as CLAUDE.md § 4
asks (*"records what conservative would have been, so the author can choose it"*), here with the roles reversed: the
complete route is the one held back.

**One floor neither route raises, said so the ranking is not read as "(c) is complete"**: on Darwin, `dladdr` answers
the nearest exported symbol before a pc it cannot name (the compiler-engineer measured `in hero_lock_drop` and `in main`
after `strip -x`, `ce:82-95`), and where that symbol is an `h_` function the first line of `hero_stack_blame_in` returns
it at once as the fault's own: a false name under (c), under (e) (Darwin runs (c) alone there) and today. Two tries to
place one failed (`ce:93-95`): unrun, a question. Likewise `hero_stack_is_heroes` is *"a symbol led by `h_`"*
(`stack.c:491-495`), so a C function named `h_...` is named as the program's under every route: unrun.

## 3. Question 3: the two patches

**Do they conflict?** Textually, in two hunks, read from the hunk headers (not applied together): both rewrite the
comment at `stack.c:2032` (`@@ -2032,7` in each) and `cfi.c`'s WHERE IT DOES NOT ANSWER (`@@ -77,7` in each), with
different words. Semantically, in their cases: the compiler-engineer's case
(`fixedbugs-3324-a-stack-run-out-inside-c-no-table-describes-and-keeping-no-frame-record-names-no-function`) pins
`!panic line: stack exhausted`, no name, for the defect's shape on Linux and Darwin; the ffi seat's first case pins
`in <case>.leaf, inside the recursion of <case>.down` (`-O0`) and `.down` (`-O2`) for the same shape on Linux. **Each
patch's case is red under the other's runtime on Linux** (read from the `.expected` files and the seats' shape runs).

**Does (e)'s patch contain (c)'s change?** Its output, not its mechanism:

| (c)'s part (`compiler-engineer-route.patch`) | in (e)'s patch? |
|---|---|
| `hero_stack_blame_in` answers a Heroes function or NULL, one rule in one function, with its doc | **no**: `return first;` stays; three filters `if (who != NULL && !hero_stack_is_heroes(who)) who = NULL;` are added at the three printing sites, so the rule stands in seven places (four old, three new) and a future caller of the walk prints `first` unless it remembers |
| the three old filters removed (`stack.c:1581`, `os.c:603`, `stack_check.c:89`) and `os.c`'s comment rewritten | no (they stay) |
| `stack.c:2031-2035`'s comment made true, dated | yes, other words |
| `cfi.c`'s WHERE IT DOES NOT ANSWER | yes, other words |
| the harness's `!panic line:` (`tests/harness/expectation.hero`, +36, with its test) | **no**; the seat says a form that says where the message ends is needed and not written (`ffi:416-418`) |
| the case's blessed emission (`tests/emission/run-fixedbugs-3324-...-names-no-function.c`, 367 lines) | **no emission for any of its three cases**: `ls 273-ffi-pragmatist/tests/emission \| grep -c 3324` printed 0; `suite_emission.hero:850-859` tells a program with nothing blessed *"nothing blessed at ... a new program's emission is blessed on purpose"* as a failure, so `emission` is red at the landing gate until three files are blessed. `ffi:148-151`'s *"the blessed emissions do not move"* is true of the existing ones only |
| Windows: the case runs there (plain C arm) | no: three rows in `platform_skips.hero` skip its cases on Windows |
| Darwin: the case's header is the no-record shape, so it pins (c)'s no name on Darwin | no: its Darwin header *"keeps a frame record"*, so on Darwin its cases test the frame-record walk, not the defect's shape or (c) |

**What landing (c) now and (e) later would cost**, read from the two patches: nothing of (c) is thrown away, since (e)
sits inside `hero_stack_up_through_c` and composes with the walk's NULL contract (its three filters become redundant
and need not land). The later change is `prologue.c`, `symbols.c`'s two functions, `runtime.c`'s include,
`hero_stack_up_through_c`'s eight lines, its cases with their emissions; and the compiler-engineer's case's Linux
expectation rewritten to (e)'s names (or the case narrowed to Darwin), with (e)'s refusal residue (`v-dynframe`,
`l-loopback`, `i-indirect`) pinned through `!panic line:`. No emitted C moves either way (both are the runtime's), so
nothing is re-blessed for the runtime. **What it gains**: the false message closes with no new-name risk while (e) is
attacked. **What it leaves**: the defect's shape names nothing on Linux until (e), which the classes read as `adjacent`
(defect 3323's § Class); if the synthesis defers (e), that residue is filed as its own item, or it is lost
(`.claude/rules/verification.md` § Bounded discovery: an `adjacent` ages to `blocking` after two tags).

**The mechanism question stands even if (e) is adopted**: one rule in `hero_stack_blame_in` (compiler-engineer) or seven
filters (ffi). The robust form is the one a new caller cannot forget; the synthesis should say which it takes.

## 4. Question 4: the findings the seats left unfiled, and their classes

| finding | evidence (read) | class I would put to the coordinator | why |
|---|---|---|---|
| **The coroutine misattribution** (`co-two`): a fault on a second C coroutine's stack, made by C running on a first coroutine, is attributed to the first coroutine's range when it lies within `HERO_STACK_WINDOW` (1 MiB, `stack.c:681`) below it (`hero_stack_coroutine_ran_out`, `stack.c:1874`) | `ce:211-222`; the outputs VERIFIED (`arm64/shapes-robust-3.txt`, `shapes-route-a.txt`); the debug numbers are arithmetic-consistent (`lo - sp` = 0x50160, the record 256 bytes under `hi`, the range 256 KiB) but **kept in no file** (`grep -rl 'rec=0x' build/p273-ce` found none) | **`adjacent`**, with one question that would make it `blocking` | today's message is true (`in heroes_rec`, or nothing under (c)); the walk is bounded by the wrong stack's range, and any record-keeping route turns it into a false name (route (a) did, `main.inner` 5/5). The question: does any variant name a frame of the first coroutine today (a frame record on the second stack chaining into the first)? Unrun |
| **Plain `-O2` silent exit 139 on defect 3244's callback case, Linux x86-64 emulated** | VERIFIED: `amd64/case3244.txt` and `amd64/alt3244.txt`, the tree's runtime 3/10 and 17/30, version 1 4/10 and 16/30, version 2 7/10 and 19/30; `case3244.sh` builds `plain`; arm64 30/30 named each (`arm64/alt3244.txt`); the harness's own red is `at -O2` (`amd64/route-harness/run-fixedbugs-3244.txt`) | **`blocking` if a native x86-64 run reproduces it; else recorded, unfiled** (`.claude/rules/platforms.md`: a platform fact is run on the platform) | it is new: `619479345`'s body names this case's 139 under `--sanitize -O2` and msan, never plain (`git log -1 --format=%B 619479345`, :63-65, :71-75). **The CI's native leg**: run 50470416629 at `4ff91abde` read `Linux x86-64, the net 1..6 of 10 (run k/6, ...)` `success` (`gh run view`, 23:03), one run, which a flake of about one in two passes half the time, so it does not settle it. Cheapest settling: that one `-O2` binary run 30 times on a native x86-64 machine |
| **`stack.c:1807-1808`'s stale comment** (*"a callback run in place (a spawned thread's body, or one entered where no switch is written, x86-64 and Windows)"*) | VERIFIED against `thread.c:163-168` (*"Corrected 2026-11-29 (panel 263's R23 item 11): until then this note named x86-64 and Windows as targets with no switch"*) | **repaired inline by the landing commit** (both patches touch `stack.c`; § Bounded discovery allows an inline repair in the round's files), else `improvement` | a comment no user reads; the project's rule that code is written to be read, and panel 156's R2 precedent of a comment ordered true |
| **Linux x86-64, a routine with no table that keeps its frame record, `-O0`: `in main.down`, no recursion clause, where `main.leaf` called it** | VERIFIED (`amd64/control-shapes.txt`, `k-keepfp -O0`, 5/5) | **`adjacent`** | true (`down` is live) and less exact; the 3321 cases pin `.leaf` at `-O0` elsewhere. Its cause is not 3324's (the walk starts from the routine's live `rbp` and skips `leaf`, `ffi:61-64`). (e) repairs it; (c) does not |
| **Darwin after `strip -x`: `in hero_lock_drop`, `in main`** | `ce:82-95`, files `build/p273-ce/mac-shapes-tree.txt` and `mac-shapes-c.txt` (read, not re-run) | **inside 3324's item** (same cause, `return first;`; depth one) | measured false names today; both routes repair them; neither patch pins one (no case strips a binary) |
| **The brief's container line** (`docker run --platform linux/amd64 heroes-linux:latest`) | refused today by both seats, with two different error texts (`ce:29-33`, `ffi:13-18`) | not a defect; a correction for the next briefs | the seats ran without the flag or by the image's id |

## 5. Question 5: the numbers, re-checked by reading the seats' files

| claim | where | verdict, with the command |
|---|---|---|
| arm64 `c-nocfi` tree `in heroes_c` 5/5 each level, (c) `panic: stack exhausted` 5/5; every neighbour unchanged | `ce:52-67` | **VERIFIED**, `grep -E '^==\|exit=' arm64/shapes-control-and-c.txt` |
| `s-stale`: b1 and b2 `main.leaf` at `-O0`, `main.ghost` at `-O2`, 5/5 | `ce:137-142` | **VERIFIED**, `arm64/shapes-robust-1.txt` (and `j-jump` b1/b2 `main.main` in `shapes-robust-2.txt`; robust-1's `j-jump` lines read `BUILD FAILED`, superseded by robust-2) |
| `co-two` under (a) `main.inner` 5/5 at both levels; `t-spawn`, `s-stale` `main.leaf` | `ce:201-209` | **VERIFIED**, `arm64/shapes-route-a.txt` |
| the debug reading `sp`/`lo`/`hi`/`rec` | `ce:211-214`, `:251-253` | arithmetic **VERIFIED** (0x50160; 256 bytes; 256 KiB; for `j-jump` the record 726 MiB below `lo`); the reading itself **UNVERIFIABLE**, no file holds it |
| the compiler's own C 45,787,347 bytes, 45,822,394 under (a); `hero_c_returned(&hero_here` 166 occurrences | `ce:414-416` | **VERIFIED** (`ls -l`; `grep -o ... self-tree.c \| wc -l` 166, `grep -c` 165 lines); the bracket `hero_c_place = &hero_here` 161 occurrences in `self-a.c`, the seat's 160 *"outside string constants"* consistent with one in the emitter's own literal (not checked which) |
| (c) leaves the compiler's C the same bytes but the key line | `ce:328-333` | **VERIFIED**, `cmp` of `self-c.c` and `self-tree.c` with `hero_program_sources(void) {` taken out printed nothing |
| (c)'s runtime code is six lines of 32 added and 11 removed | `ce:390-393` | **VERIFIED**, the seat's own filter over the patch's `runtime/` hunks printed six lines, `+32 -11` |
| (c)'s gates: Mac `run fixedbugs-332` 12/0, `-3244` 7/0, `emission` 36/0 and 21/0, `runtime` 22/0, net's own 843 all passed; arm64 the same with `runtime` 20/2 (control 20/2), msan 12/0; amd64 `run-332` 12/0, the rest unrun | `ce:315-375` | **VERIFIED**, every count line in `build/p273-ce/{mac,arm64,amd64}/gates/`; `amd64/gates/run-3244.txt` is empty, as the seat says |
| patch stats: (c) 9 files, 510 +, 11 −; (e) 13 files, 602 +, 4 −, `prologue.c` 315 lines | `ce:572`, `ffi:152-153` | **VERIFIED**, `git apply --stat` from `panel-273`'s root; both `git apply --check` silent |
| **the tree's line numbers in `ce:438-442`**: *"`stack.c:2238`"*, *"`stack.c:603-1078` is `#if !defined(_WIN32)`"* | `ce:440-441` | **FALSE for the tree, true of the seat's patched copy**: at `4ff91abde` the Windows handler's line is `stack.c:2218` and the block is `603-1060` (an `awk` depth count over the preprocessor lines, both copies, 23:01); the substance (Windows compiles none of (c)) holds |
| `stale.c`: SCAN dead 5/5 in `smear` and `callv`, CALL dead 5/5 in `callv`, PRO live or refused, both levels and architectures | `ffi:82-91` | **VERIFIED**, `stale/arm64/result.txt`, `stale/amd64-result.txt` (and § 1: PRO is not `prologue.c`) |
| x86-64 control `k-keepfp` `in main.down` 5/5 at `-O0` and `-O2` | `ffi:57` | **VERIFIED**, `amd64/control-shapes.txt` |
| x86-64 `t-calltable -O2`: v1 no name 2/5 and `main.down` 3/5; control `heroes_c` 4/5, `heroes_tab` 1/5; v2 no name 4/5, `main.down` 1/5; `l-loopback`, `i-indirect` no name 5/5, controls `in heroes_c` | `ffi:264-273` | **VERIFIED**, `amd64/route-shapes.txt`, `amd64/route2-shapes.txt` |
| 3244 at `-O2`, x86-64: 3/10, 17/30; 4/10, 16/30; 7/10, 19/30; arm64 30/30 each | `ffi:296-299` | **VERIFIED** (52 `Segmentation fault` lines in `alt3244.txt` = 17 + 16 + 19) |
| callgrind marginals: today 43.0 and 7.0, bracket 56.0 and 10.0, the route's runtime the same | `ffi:324-329` | **VERIFIED**, `price/arm64-rtbase.txt`, `price/arm64-route.txt` |
| watchdog under (e), arm64: run 14/0, msan 14/0, 2 skipped, v1 and v2 | `ffi:347-354` | **VERIFIED**, `arm64/route-watchdog/`, `arm64/route2-watchdog/` |
| net's own tests under `heroes-next`: 842, all passed | `ffi:42-43` | **VERIFIED**, `mac-v2/net-own.txt` (842 + the compiler-engineer's one new test = 843, consistent) |
| Darwin: both `__unwind_info` and `__eh_frame`, `_heroes_c` a local `t` at `0x4e230` | `ffi:101-103` | **VERIFIED**, `otool -l` and `nm -n` on `mac/m-nocfi-O0`; the 5/5 counts **UNVERIFIABLE** (each `.err` holds one run's stderr) |
| x86-64 msan under (e) *"0 told apart"* | `ffi:287-291` | **VERIFIED with a gap**: `amd64/route-harness/msan-*.txt` read 7, 9, 1, 1, 3 passed, 0 failed; the table omits the pass counts |
| *"`hero_stack_c_step` refuses a CFA outside them [`[lo, hi)`], so a reading can never name a frame on another stack (by the code)"* | `ffi:356-358` | **FALSE as stated**: the bound is `cfa < lo - HERO_STACK_WINDOW \|\| cfa > hi` (`stack.c:897`), and `hero_stack_c_word` reads in `[lo - 1 MiB, hi - 8]` (`stack.c:859`); the compiler-engineer measured a fault 0x50160 below `lo` inside that window (`co-two`). For an exact row the slot is near `sp`, on the stack that ran out, so the consequence is narrower than the sentence: shape 1 of § 1 |

None of the five-plus numbers checked is false; two citations are (the compiler-engineer's patched-copy line numbers, the
ffi seat's `[lo, hi)`), and one sentence leaves out a movement (`k-keepfp` on x86-64 under (e), § 2).

## 6. Question 6: what the synthesis must say is unrun

- **Windows, both routes**: the box was not started by either seat. Read in the code: the vectored handler writes
  `panic: stack exhausted\n` alone (`stack.c:2214-2219`), and neither route compiles there (`stack.c:1160`'s `#elif
  !defined(_WIN32)` holds the POSIX guard). The compiler-engineer's case **runs on Windows** (a plain-C arm) and was
  never run there; the ffi seat's three are skipped. And the Windows leg at `4ff91abde` is red today on defect 3319's
  class: run 50470416629, job `Windows x86-64, the net 10 of 22`, *"FAIL
  run/fixedbugs-3252-c-recursing-past-a-stack-c-made-under-a-callback-ends-as-a-panic at -O0"* (`gh run view --job
  155730113311 --log-failed`, 23:04), so a Windows red on the new case must be read against 3319 before it is called the
  route's.
- **Native Linux x86-64**: every x86-64 reading of both seats is Rosetta's (`ffi:293`, *"VirtualApple @ 2.50GHz"*). The
  CI's leg after the push is the platform.
- **(c) on x86-64**: only `run fixedbugs-332` (12/0); `run fixedbugs-3244`, both `emission`s, `runtime` and msan unrun
  (stopped at 22:52 on battery, `ce:359-362`).
- **(e) version 2's cases on x86-64**: judged under version 1 only (`ffi:307-308`); `emission` under (e) unrun, and
  its three emissions not blessed (§ 3).
- **The watchdog cases**: under (c) nowhere; under (e) Linux arm64 only (14 of 16, the two Boost cases skipped for
  `-lboost_context`); x86-64 under neither.
- **The self-build clock**: not taken by either seat. The compiler-engineer measured that (c) leaves the compiler's C
  the same bytes but the key; the ffi seat calls the clock *"not owed"*. That a runtime change running only after a fault
  leaves the self-build's speed unchanged is an inference, unrun; the milestone close's `latency record` measures it.
- **(e)'s attack shapes** (§ 1), the three cases of either seat run against the tree's runtime through the harness
  (both rely on the shapes' control runs), the Darwin preceding-`h_` shape, an `h_`-led C function, a `dlopen`ed
  object under (c), a thread C starts that calls back (both seats), the outer C after a callback returned
  (compiler-engineer).
- **What the soundness lane gave up**, both seats agreeing no spec sentence moves: the blind reading of the three
  messages (`in heroes_c`, no name, `in main.leaf`), the compiler-engineer's unlisted (c') (*the C function named as
  C's, where its symbol is proven*, `ce:529-533`) and the ffi seat's Go-like wording (`ffi:390-392`), each a new message
  the spec-warden and the llm-ergonomist would price.

## 7. Contradictions between the seats, and which are checkable

1. **Is `in heroes_c` false?** The compiler-engineer: *"on Linux the fault's own symbol is proven ... so `in heroes_c`
   is true there and route (c) drops a true name"* (`ce:504-506`), while its own patch's doc says *"a name the program
   did not write is a false message (defect 3324's, blocking)"*, and the defect is classed `blocking`. The ffi seat: true
   of the pc, false as the sentence `in <function>` reads (`ffi:382-384`). **Checkable by reading**, and decisive for
   whether (c') is a candidate and for R1's wording: the synthesis rules it.
2. **Panel 156's R1**: no amendment (`ce:485-487`) against *"one sentence amended"* (`ffi:393-396`). A ratified
   resolution's text; the synthesis states the sentence or that none is needed, for the author's reading.
3. **Darwin's preceding symbol**: *"unrun"* (`ffi:111-113`) against measured yes after `strip -x` (`ce:88-92`).
   Settled by the compiler-engineer's run; the ffi seat's run did not strip.
4. **Darwin's unwind entry**: *"so the assembler writes no compact unwind entry"* (`ce:78`, an inference) against an
   entry of encoding 0 read with `objdump --unwind-info` (`ffi:102-104`). The ffi seat's is measured; low consequence.
5. **Route (a)'s price**: *"19 to 43 instructions at `-O2`"* (`ce:417-421`, a static count of `h_main_leaf` on Darwin
   with a four-statement bracket and two TLV calls) against *"+3.0 at `-O2`"* (`ffi:327`, executed marginal per call on
   Linux arm64 with a three-statement bracket, initial-exec TLS). Different measures of different brackets; neither is
   *the* price. Both seats refuse (a), so it binds nothing, but the synthesis should not quote one as the other.
6. **Bars**: the compiler-engineer adds a third bar the brief did not state (*names only a frame on the stack that ran
   out*, `ce:514-515`) and vetoes (a) under it; the ffi seat objects to (a) without a veto. Consistent in outcome.
