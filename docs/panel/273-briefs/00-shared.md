# Panel 273: shared brief (prepared 2026-12-19, written from 15:44 CET by `date`, for the coordinator of M-delivered-toolchain)

**Repaired from 16:16 CET (`date`) after the completeness critic's first pass** (`docs/panel/273-reports/critic-briefs.md`
§ 0, repairs 1 to 17); each repair's line, applied or declined, is `docs/panel/273-reports/briefs-repairs.md`.

Every seat reads this first, then its own brief. **The lane is SOUNDNESS**: two seats, `compiler-engineer` and
`ffi-pragmatist` (`.claude/skills/panel/SKILL.md` § Two lanes), by the author's instruction of 2026-12-19, relayed by
the coordinator at 16:26, to cut the work to fit two days. The completeness critic's first pass recommended the full
panel (its repair 2: every route changes a runtime message a person reads, question 17 may amend panel 156's R1, and
panels 156 and 271 each sat with five seats, `ls docs/panel/156-briefs/` and `ls docs/panel/271-briefs/`); that
repair is declined by the same instruction. **What the lane gives up**, for the synthesis to say: the blind reading,
by a reader of the spec alone, of the three messages the routes would print (the C name, no name, another name), and
the spec-warden's price of any sentence a route would need; question 16 asks the two seats to say where either would
have mattered.

| seat | brief | its copy | its report | its route's patch |
|---|---|---|---|---|
| `compiler-engineer` | `compiler-engineer.md` | `.claude/worktrees/273-compiler-engineer/` | `docs/panel/273-reports/compiler-engineer.md` | `docs/panel/273-reports/compiler-engineer-route.patch` |
| `ffi-pragmatist` | `ffi-pragmatist.md` | `.claude/worktrees/273-ffi-pragmatist/` | `docs/panel/273-reports/ffi-pragmatist.md` | `docs/panel/273-reports/ffi-pragmatist-route.patch` |

Copies and reports are under `/Users/joseph/Temp/heroes/heroes-lang/`.

**The sitting's tree is `4ff91abde`** (`git rev-parse HEAD` in
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-273`: `4ff91abdef186118057ed1846bcd3943ddb06d81`, the
trunk's `main`, `git status --short` empty when the worktree was made at 15:39:45), frozen from the moment the briefs
go out until the synthesis. It holds the repairs of defects 3321 (`619479345`), 3322 (`04d9909f8`) and 3323
(`cb7c6cc8a`). Every number below carries the command that produced it, run while this brief was written; a fact not
run here says so, and a negative sentence that was not run goes out as a question. Paths are from the repository's
root. Line numbers are this tree's, read with `grep -n` and `sed -n`.

## The question, in ten lines

When a stack runs out inside a function of C that has **no call frame information** (no FDE in `.eh_frame`) and
**keeps no frame record** (its frame register and, on AArch64, its link register hold no caller), what does the
report name, and by what mechanism? Today, on Linux, `panic: stack exhausted in heroes_c`, the C function's own
symbol, where the program's `main.leaf` (at `-O0`; `main.down` at `-O2`, `leaf` inlined) called it. The walk cannot
step out of such a frame: no table describes it and no record names its caller. The sitting rules which mechanism
establishes the caller, or that none is named, on Linux x86-64 and Linux arm64, and says what the same shape reads
on macOS and Windows under each route. A route that names a function whose frame is not live is a false message, the
class defects 3321 to 3324 are `blocking` for.

## Where it comes from

- **Defect 3324** (`timeout 60 gh issue view 3324 --repo heroes-lang/heroes --json ...`, read 15:37:28, kept as
  `panel-273/build/p273-prep/issue-3324.json`): open, `kind:defect`, `class:blocking`, `area:runtime`, milestone
  M-delivered-toolchain, filed 2026-12-17, no comment. Its reading: 5 runs of 5 at `-O0` and at `-O2`, on Linux
  x86-64 and Linux arm64, *with the runtimes of dc5d1f4b1 and 619479345 alike*. Its *Where to look* cites
  `runtime/parts/cfi.c:424-459`; since `cb7c6cc8a` that function, `hero_own_cfi_row`, stands at **:574-596**.
- **Its origin**, the review of `619479345`, item M5, **read from the sitting's copy**
  `panel-273/build/p273-prep/review-r3321/` (`findings.md`, written 2026-12-17 06:52 by its own head line). The
  original, `.claude/worktrees/r-3321-scratch/review/`, stands in a folder that is no worktree and that
  `.claude/hooks/sweep.py` may remove once nothing in it has changed for six hours (the critic's repair 1); the copy
  is byte-identical (`diff -rq` of the two printed nothing at 16:15:33, 458 files on each side by `find -type f | wc
  -l`), and so are the 86 text files of `r-3321-scratch/fix/` copied to `panel-273/build/p273-prep/fix-r3321/` (`cmp`
  of each, 16:15:33). **Every path below into the review or the lane's report is the copy's.** The shape is
  `shapes/c-nocfi/` (`main.hero`, 17 lines; `shape.h`, 14 lines, `wc -l`): `heroes_c` is a top-level `__asm__` block
  with no `.cfi_*` directive, ELF's `.type` and `.size`,
  `.hidden`, a 3,072-byte frame, the frame register zeroed and on AArch64 the link register too. Built by `build.sh`
  (35 lines: the compiler's level words read from a build's `link-words.rsp`, the case's `--emit-c`, the chosen
  runtime compiled with the same words) and run by `runn.sh` (10 lines: `timeout 30`, stderr cut at 4,000 bytes).
  Both scripts write under `/tmp` (`mktemp -d /tmp/rvb.XXXXXX`, `/tmp/rvn.err`), and `shapes-run.sh` names `/rv/`:
  they ran inside the review's containers, with the folder mounted at `/rv`.
- **What the review read** (`e5-shapes-amd64.txt`, 48 lines; `e5-shapes-arm64.txt`, 60 lines): `c-nocfi` says `panic:
  stack exhausted in heroes_c`, exit 134, 5 of 5 at each of `-O0` and `-O2`, with `dc5d1f4b1`'s runtime and with
  `619479345`'s, on both. Beside it in the same files: `a-x86-leaf`, `a-a64-lr`, `a-a64-pac` (functions of the
  same shape WITH `.cfi_*` directives: `grep -c cfi` 4 and 6 in the two arm64 headers, 0 in `c-nocfi`'s) name
  `main.leaf, inside the recursion of main.down` at `-O0` and `main.down` at `-O2` with the new runtime;
  `d-fnmatch` (glibc's `fnmatch`) says `panic: stack exhausted` with **no name** on x86-64 with both runtimes, the
  shape `cb7c6cc8a` later repaired (its body: the review's `d-fnmatch` names `main.leaf` and `main.down` with that
  commit, 5 of 5 at each level).
- **Not read at this tree**: `c-nocfi` against `4ff91abde`'s runtime, which `04d9909f8` and `cb7c6cc8a` changed after
  the defect's reading. By reading the code (an inference, unrun): `hero_own_cfi_row` finds no row for an address no
  FDE covers, `hero_stack_up_through_c` returns NONE, the link register is zero, the frame-record walk climbs
  nothing, and `hero_stack_blame_in` returns `first`, the C symbol (`stack.c:1053`). The seats' control runs it.
- **The lane that found it stopped at the filing.** Its report, `panel-273/build/p273-prep/fix-r3321/report.md:80-84`:
  *"The only routes are a stack-scan heuristic, which can name a dead frame, or dropping the C name, which changes a
  deliberate rule of `hero_stack_say_heroes_name`"*. **That is a claim about the option set**, carried from a lane, not
  a search this brief ran: the coordinator adds route (a) below, and question 5 asks for the rest.
- **Open beside it** (`gh issue list --state open --search 'stack exhausted in:title,body'`, 15:42:29): defects 3324,
  **3319** (*On Windows at -O0, defect 3252's case dies saying nothing where it must abort with `stack exhausted`*) and,
  by `gh issue view 3325`, **3325**, filed 2026-12-19: the raw-installed watchdog case
  (`run/fixedbugs-a-raw-installed-watchdog-jumping-out-of-callbacks-that-call-c-runs-on-either-stack`) died `panic: a
  null pointer was used, at offset 0x1` once in the CI's MemorySanitizer leg at `4ff91abde` (run 50470416629), green
  15 of 15 in the emulated container at both compilers. **3325 is the coordinator's**, in its container `r3321-amd64`;
  a seat's reading of that case is welcome in its report, and nothing else of 3325 is a seat's.
- **Earlier sittings**: 16 files directly in `docs/panel/` name *stack exhausted* (`ls docs/panel/*.md | xargs grep -l
  -i 'stack exhausted' | wc -l`). Two bear directly: **panel 104** (`104-deep-recursion-stops-with-a-word.md`), the
  guard's origin, which `stack.c`'s module doc cites; and **panel 156**
  (`156-the-blame-line-was-never-a-platform-fact.md`), whose **R1** (:126-131) reads *"No symbol is pinned. The
  contract is the sentence and the offset; `called from ...` is best effort"*, on the ffi seat's measurement that the
  name moves with `-O`, and on its historian's finding that Go's cgo blames its own caller of the C call and gives the
  foreign side as hex (carried from that sitting, not re-verified here). Ratified 2026-09-16 **by delegation, not by
  reading** (its § Author's verdict, :244-253). Question 17 asks how R1 stands beside defects 3321 to 3324, each
  classed `blocking` as a false message.

## What the tree holds today (read at `4ff91abde`)

- **`runtime/parts/cfi.c`** (665 lines, `wc -l`): the module doc :10-86. **WHERE IT DOES NOT ANSWER** (:74-86) names
  *"a function no frame description covers, as a routine of assembly written without `.cfi_*` directives may be, whose
  report still names the function of C (defect 3324)"* (:78-80). The whole file is compiled only where `__linux__`
  with x86-64 or AArch64, little-endian (:88-91, `HERO_CFI`); Darwin and Windows have no arm. The shared objects found
  as the program began (defect 3323): at most 64 (`HERO_CFI_OBJECTS`, :503), found by `hero_cfi_objects_take` (:545)
  before the program's first line, each kept mapped by a `dlopen(RTLD_NOLOAD)` never given back. `hero_own_cfi_row`
  (:574-596) answers 1 only where the executable's or a found object's table holds a row; `hero_cfi_row_in` (:599-663)
  returns 0 where the index's nearest entry does not cover the address (:649).
- **`runtime/parts/stack.c`** (2,388 lines): `hero_stack_is_heroes` :492-496 (a symbol led by `h_`, past Mach-O's
  underscore); `hero_stack_say_heroes_name` :547-594, whose doc ends *"A symbol that is not a Heroes function is
  written as it is"* (:550) and whose last line is `hero_stack_say(sym)` (:593); `hero_stack_symbol` :802-810 (Linux:
  the executable's own table, `hero_own_symbol`; elsewhere `dladdr`); `HERO_STACK_WALK_CEILING` :827 (2^24, a guard
  since defect 3322); `hero_stack_c_step` :893-922; `hero_stack_up_through_c` :969-1010 (NONE, PART, FOUND, doc
  :951-968); **`hero_stack_blame_in` :1021-1054**: the pc's own symbol if it is a Heroes function, else the climb out
  of C, else the link register once (:1035-1038, only where the climb answered NONE), else the frame records, else
  **`return first;` (:1053)**, the fault's own symbol; `hero_stack_tell_exhausted` :1786-1798 writes `panic: stack
  exhausted`, then ` in <name>` and the recursion clause (`hero_stack_say_recursion` :1695, over `hero_stack_names`
  :1653) only where `who != NULL`. **The walk's callers** (`grep -n 'hero_stack_blame_in(\|hero_stack_blame('`):
  `stack.c:1580` (a fault passed on), `:1789` (stack exhausted), `:2050` (a dead C handle), `:2063` (a null pointer),
  `os.c:598` (the crash handler), and `stack_check.c:87` (the stack protector, which passes `sp = 0`).
- **A comment against its code**: `stack.c:2031-2035`, above the dead-handle and null arms, says *"Nothing is printed
  when the walk finds no Heroes name, which is a fault raised entirely inside C"*; both arms print `who` whenever it is
  not NULL (:2047-2059, :2060-2076), and `first` is the C symbol, which the review's `e-null` read as `called from
  heroes_c` with `dc5d1f4b1`'s runtime. **It is the same comment panel 156 read, moved, never corrected**: that
  sitting quoted it at `stack.c:450-457` (its file :77-78) and its R2 ordered *"The 'nothing is printed' comment is
  corrected to what the code does, under its own date"* (:138-139); `git log --oneline -S 'Nothing is printed when the
  walk' -- runtime/` lists one commit, `271669cf4` (2026-09-15 by `git log -1 --format=%ad --date=short`), the day
  before that ratification, and none since.
- **Four of the seven reports that name a function already drop a name that is not a Heroes function; three print
  it** (read with `sed -n`): dropped by `if (who != NULL && !hero_stack_is_heroes(who)) who = NULL;` or by printing
  only under `hero_stack_is_heroes(who)`: `stack.c:1581` (a fault passed on), `os.c:603` (the crash handler, whose
  comment :599-602 says why: the symbol the signal arrived in would present `kill` as the program's function),
  `stack_check.c:89` (the stack protector), `frame.c:227` (the room's bound, which also writes `panic: stack
  exhausted`); printed whenever `who != NULL`: `stack.c:1791-1793` (stack exhausted, this defect), `:2053-2055` (a
  dead handle), `:2069-2071` (a null pointer).
- **The class rule already reads both outputs**: defect 3323, `CLOSED`, `class:adjacent` (`timeout 60 gh issue view
  3323 --repo heroes-lang/heroes --json state,labels`, 16:16:53), its § Class: *"**adjacent**, 2026-12-17, a true
  message less exact than it could be: the stack did run out, and the report names no function rather than a wrong
  one"*; defect 3324 is `blocking` for the C name. So route (c)'s output is what the classes have called adjacent,
  and today's what they have called blocking.
- **Windows' guard names no function**: its vectored handler writes `panic: stack exhausted\n` alone
  (`stack.c:2215-2219`), and four constants of `tests/harness/platform_skips.hero` skip the cases pinning a name
  there (`grep -o 'why: [A-Z_]*NAMED_ON_WINDOWS' tests/harness/platform_skips.hero | sort | uniq -c`, 16:17:26):
  `FRAME_NAMED_ON_WINDOWS` 17 rows (its text :119-120), `CALLER_` 3, `CALLBACK_` 2, `INSTANCE_` 2. Read in the code;
  the box was not started for this brief.
- **What a handler already reads from a thread-local** (`grep -n _Thread_local runtime/parts/stack.c`):
  `hero_stack_telling` :451, `hero_stack_lo` and `hero_stack_hi` :631-632, `hero_stack_walk_lo` and `_hi` :641-642
  (under the sanitizer), `hero_stack_alt` and `_size` :1168-1169.
- **The mechanism route (a) would widen, panel 271's R2, route (T)**, ratified by the author's reading 2026-12-11 at
  about 17:44 (`docs/panel/271-*.md` § Author's verdict, :515-519), landed in `6db3fcf61`:
  - `runtime/parts/alloc.c:167`: `_Thread_local const HeroPlace *hero_entered = NULL;`, declared at
    `runtime/heroes_runtime.h:1144` (its doc from :1134). An acquisition keeps it (`alloc.c:1454`, `:1640`, `:1657`),
    and the gate at exit names it beneath a package's line.
  - `runtime/parts/spawn.c`: the spawner's place is copied into the slot (:631) and set as the new thread's first act
    (:508; the field's doc :244-248).
  - `compiler/emit/entered.hero` (214 lines): `held` :84 (a compilation that reaches a package; with none, *"the C of
    a program that names no package ... is what it was, byte for byte, and pays nothing"*, its head :29-35);
    `brackets` :90 (the program's own modules, never the library's or a package's); `opened` :108, `CLOSED` :113,
    `around` :117: `{ static const HeroPlace hero_entry = {...}; const HeroPlace *hero_was = hero_entered;
    hero_entered = &hero_entry; <call> hero_entered = hero_was; }`; `spawned` :122. Its callers:
    `emit/heroes_call.hero:70-83` (a package's function, a library function handed a value), `emit/ops.hero:172-174`
    (a call through a function value), `emit/threads.hero:123` (a `spawn`).
  - **A C jump over it**: `emit/unwind_scope.hero` (374 lines) `before_call` :264 and `after_call` :272 save and put
    back the place around every call of a C library's group *in a program that unwinds* and only where `held`.
  - **Its measured price at that sitting, carried and not re-run**: per loop iteration of a package call, +9.0
    instructions (+0.7%) at `-O2` and +49.0 (+2.4%) at `-O0`, callgrind in Linux arm64 (`docs/panel/271-*.md:295`).
- **What every call into C already writes** (`compiler/emit/extern_call.hero`, 198 lines): a block opened with the
  call's place (:50, `stop_place.declared`: `static const HeroPlace hero_here = {file, function, line, column}` in the
  program's modules, but **a copy on the stack, `= *hero_caller;`, in the library's**, `emit/stop_place.hero:100-103`);
  the call; then `if (hero_c_watched != 0) hero_c_returned(&hero_here, "<name>");` (`emit/c_returned.hero:45`, one
  atomic load where no handler of C's has run; :162 of `extern_call.hero`, between `unwind_scope.before_call` :161 and
  `after_call` :165).
- **Counts of that site**: `seed/heroes.c` (the compiler's own C at its refresh `604f28486`, 2026-12-06, not this
  tree's emission) holds **149** lines with `hero_c_returned(&hero_here` (`grep -c`) and **150** occurrences (`grep -o
  'hero_c_returned(&hero_here' seed/heroes.c | wc -l`, 16:17; two stand on one line), **6** of them library blocks whose
  `hero_here` is `*hero_caller` (`grep -c '= \*hero_caller;'`), and **0** `hero_entered` (`grep -c`). Of the **1,614**
  `.c` files of `tests/emission/`, **1,132** hold at least one `hero_c_returned(&hero_here` and **28** a
  `hero_entered` (`grep -rl ... | wc -l`; `panel-273/build/p273-prep/emission-counts.txt`).
- **The cases the route must keep**, `tests/golden/run/` (`ls | grep -cE '^fixedbugs-<n>-.*\.hero$'`): **9** of defect
  3321, **1** of 3322, **1** of 3323; and defect 3244's **7** `.case` folders (`ls -d tests/golden/run/fixedbugs-3244-*`,
  each holding `heroes.packages`, `heroes.toml`, `main.hero` and `main.expected`), which 3321's gates ran beside them. They
  pin the name per level where it differs: 3323's case expects `.leaf` and, `!panic at -O2:`, `.down`. Of the 16
  `.hero` cases whose name holds `watchdog` (`ls | grep -cE 'watchdog.*\.hero$'`), one is defect 3325's.
- **What the goldens pin of the name**: 64 files under `tests/golden/` with a `.expected` or `.case` hold *stack
  exhausted* (`grep -rl --include='*.expected' --include='*.case' | wc -l`). After `stack exhausted in `, the grep
  `grep -rhoE 'stack exhausted in [^ ,]+' ... | awk '{print $4}' | grep -v '\.'` printed **no name without a dot**;
  after `called from ` the words without a dot were prose (`Heroes` 10, `inside` 6, `a` 4, `one` 4). So no golden
  this regex reaches pins a C function's name in these two reports; a spelling it does not reach is a question.
- **The spec**: `grep -c 'stack exhausted' spec/heroes-spec.md` prints **0**. `spec/heroes-spec.md:341` says *"running
  out of stack aborts, and C that a callback calls runs on the stack C called the callback on, where running out is
  C's"*; § 6's :202, *"An abort ends the program at once, saying why; no `T?` carries one"*, which panel 156's R6 read
  as already covering that sitting's repair, *"No spec sentence is bought"* (its file :172-181); and § 11's :393
  promises a name in one
  other abort, a handle reached on a thread that does not hold it *"aborts, naming the call"* (`grep -n -i -E
  'stack|abort|panic|called from|runs out|running out' spec/heroes-spec.md` and `grep -n -o -i 'naming ...'`, 16:26).
  Its count, measured at 16:26:13 by `build/p273-prep/compiler/heroes-s3 measure spec/heroes-spec.md` (that compiler's
  `--version`: `sources 7054be7c6f54261f`, the tree's key): **real 14739** (`claude-opus-5`, the record of
  2026-12-12, whose digest matches the file, so the row is printed and not withheld), vendored maximum 11206,
  *"Headroom: 1645 against the 16384 ceiling"*, 14799 with the FFI floor's 60 (design.md §1.6, :255-257). The
  message's words are the runtime's; whether a route moves any sentence of the spec is question 16.
- **design.md** (`grep -n` of each heading): §1.1 :176, §1.7 :427, §1.11 :484, **§1.12 :671** (robustness),
  **§4.17 :2446** (errors written to be read by a model), **§4.19 :2723** (FFI), Part 5 :3651.

## The routes known before the sitting, stated neutrally (no order is a preference)

- **(a) A bracket around every call from a Heroes function into C**: an extern of the FFI, and whatever else the seats
  find enters C, recording the calling Heroes function where the stack-exhaustion handler can read it when no walk
  reaches a Heroes frame. Either panel 271's `hero_entered` widened (it is also what an acquisition keeps and a leak
  report names: question 2), or a thread-local of its own. The call's `hero_here` record already stands in every
  extern call's block (above).
- **(b) A scan of the stack above the fault** for a word that is a return address into a Heroes function. The defect's
  notes name its risk: a stale word left by an earlier call, naming a function whose frame is dead.
- **(c) `panic: stack exhausted` with no name** where no Heroes function is established, as Windows' guard says it
  and as the report says today where the fault's own symbol is unknown (`d-fnmatch` above). The defect's notes name
  what it changes: what the report says of every frame no walk climbs, a rule `hero_stack_say_heroes_name` holds
  today on purpose (:550).
- **Routes nobody listed, and combinations**: question 5.

## The questions the sitting must answer

1. **Today, per platform, for the defect's shape at `4ff91abde`**: Linux x86-64 (emulated on this Mac), Linux arm64,
   this Mac, Windows. `shape.h` writes ELF's `.type`, `.size` and `.hidden`; whether Darwin's assembler takes them is
   unrun, so the Mac may need a form of its own (a function with no frame record and no unwind entry; say what you
   wrote). Windows: measured on the box, or marked unrun with what the code says (above).
2. **Route (a)'s reach and its record.** Which calls enter C (an extern; a call through a `ptr` or a C function
   pointer; the runtime's own calls of the C library on the program's behalf; the platform layer's doors; a
   `heroes_standard.h` function; a callback's return)? What does the bracket record: the source function at the call
   site (the `hero_here` record, a constant written per call site, which would name `leaf` at `-O2` too: an inference,
   unrun) or the machine frame the walk would find (`down` at `-O2`), and how is the report kept consistent with
   the 3321 to 3323 cases' per-level expectations? **Does a bracketed report spell a name as the walk spells it**
   (the critic's repair 10)? The walk names a generic function's instance
   (`run/fixedbugs-2371-a-generic-instance-that-recurses-for-ever-is-named`), a package's function whole (defect 3244's
   seven `.case` folders), and a callback's thunk without its compiler marker (`stack.c:561-567`, defect 2277), while a
   `HeroPlace` holds the source function as `stop_place.literals` writes it (`compiler/emit/stop_place.hero:46`, its
   test :226: `"main.hero", "main.main", 1, 1`). Widened, `hero_entered` changes what an acquisition keeps in a
   program that names no package: what would its leak report then say, and does that break panel 271's R2 or its
   *byte for byte* clause (`entered.hero:29-35`)?
3. **Route (b)'s soundness.** How often does a scan name a dead frame, on a shape built to leave a stale return
   address below a live one? Can anything the handler may read prove a candidate word live (a frame record chaining
   from it to the stack's top, the word's position against a recorded stack pointer, the instruction before it being
   a call to the faulting function)? A scan reads every word between the fault and the top: bounded how, in time
   and in the handler's own stack (the alternate stack is `256 * 1024` bytes, `stack.c:2114`)? **The defect's own
   shape cannot answer this** (the critic's repair 16): `shape.h` saves the caller's frame register and return
   address before it zeroes them (`pushq %rbp` then `xorl %ebp, %ebp`; `stp x29, x30, [sp, #-16]!` then `mov x29, xzr`
   and `mov x30, xzr`, read with `cat` in `review-r3321/shapes/c-nocfi/shape.h`), so the live return address into
   `leaf` lies just above the 3,072-byte frame; and the words the earlier depths' calls left name the same functions
   (`review-r3321/shapes/c-nocfi/main.hero`: `down` calls `leaf`, the one caller of `heroes_c`, then recurses), so a
   scan that takes a stale word and one that proves its word live may print the same name (the critic's inference
   from the shape, unrun). Only a shape built for it, a stale return address naming another function below a live
   one, tells them apart.
4. **Route (c)'s cost in truth.** What does each report say today of a frame no walk climbs (stack exhausted, null,
   dead handle, refused read, the crash handler, the stack protector, the room's bound), and which of `stack.c:550`
   and `:2034` is the rule? Three answers the project already holds, above, start the question rather than end it:
   defect 3323's `adjacent` reading of a report that names no function; panel 156's R2, which ordered `:2034`'s comment
   corrected, never done; and the four reports of seven that drop a non-Heroes name today against the three that
   print it. Is no name a less exact true message or a regression from a name that is sometimes right, and should the
   seven reports answer one rule?
5. **What would have to be true for a route nobody listed to exist?** The dimensions are what is recorded (the
   caller, the stack pointer at the call, both), where (a thread-local, a register, a slot on the stack), when it is
   read, and how its freshness is proven; and what is known before any fault (whether each function the program links
   has an FDE, read at build or at start). Name every combination you built or rejected, with the run that decided it.
6. **A jump out of C over the bracket**: `siglongjmp` from a handler of C's, the 16 watchdog cases, defect 3325's case
   among them. After the jump, what does each route name if the stack then runs out inside C with no table, and is
   any pointer it reads freed or a stack copy (`stop_place.hero:100-103`, the library's)?
7. **Threads, `spawn` and the other stacks of one thread**: a thread `spawn` starts (`spawn.c:508` hands it the
   spawner's place), a thread C starts that calls back into the program, and a stack running out in C with no table
   on each. What does each route name? **And the stacks are three, the state per thread** (the critic's repair 7): the
   handler tells exhaustion on the thread's stack (`stack.c:1910-1911`), on a callback's carved stack (:1914) and on a
   C coroutine's (:1915-1917). A record kept per thread may name a call made on another stack of the same thread (a
   coroutine's Heroes function calls C that switches to a second coroutine, whose C runs out): live, but not on the
   stack that ran out. What proves the record belongs to the stack that ran out (for one, a stack pointer recorded at
   the call and found inside that stack's `[lo, hi)`)? Four of the 16 watchdog cases run beside Boost.Context (`grep
   -l -i boost tests/golden/run/*watchdog*`, 16:17: the four `fixedbugs-2919-...-beside-boost-runs` and
   `...-beside-transcribed-boost-runs`).
8. **A callback from C back into Heroes inside the bracket**, which calls C again, the stack running out in the inner
   C, in the callback's Heroes frames, and in the outer C after the callback returned: what is named at each?
9. **Reading the route's state from the signal handler on the alternate stack**: how each platform's C reaches a
   `_Thread_local` (the instructions in the handler's object), and whether that access can allocate, take a lock or
   fault on a thread that never touched it, under `--sanitize` and under MemorySanitizer included. Three facts beside
   it (the critic's repair 6). **C's rule**: C11's 7.14.1.1p5 makes a handler of a signal not raised by `abort` or
   `raise` undefined where *"the signal handler refers to any object with static or thread storage duration that is
   not a lock-free atomic object"*, *"other than by assigning a value to an object declared as volatile sig_atomic_t"*
   (N1570, the committee's last draft of C11, read at `port70.net/~nsz/c/c11/n1570.html` at 16:19); `hero_entered`
   is a plain pointer (`extern _Thread_local const HeroPlace *hero_entered;`, `runtime/heroes_runtime.h:1144`), so
   making its read defined by that letter moves a declaration of the runtime's header, the ffi seat's ground, while
   the handler already reads plain thread-locals (`static _Thread_local uintptr_t hero_stack_lo` and `_hi`,
   `stack.c:631-632`). **The project's prior art**: panel 263's P4 chose a per-thread slot a stub reads with no call,
   per platform (`runtime/parts/cbstack.c:2316-2328`: on Darwin a key's slot of the thread's own array through
   `TPIDRRO_EL0`, in Linux a local-exec `_Thread_local` through `TPIDR_EL0`, declared :2364-2366; on Windows a
   `_Thread_local` read through `_tls_index` by the sequence clang writes, :2344-2352; Darwin's key :2354-2362); and
   `alloc.c:1767-1775` records a Darwin `_Thread_local` reading 0 inside a
   key's destructor (panel 111). **Which handler runs**: on POSIX under `--sanitize` the guard yields to
   AddressSanitizer (`HERO_STACK_GUARD_YIELDS_TO_ASAN`, `stack.c:111-118`, the yielding arm from :1062), so the handler
   that would read the state runs in plain and MemorySanitizer builds; on Windows the ASan build's handler writes
   `panic: stack exhausted\n` and names nothing (`stack.c:1120-1124`).
10. **A shared library's code**: the same function in a shared object the program links, found at start
    (`cfi.c:545`), and in one `dlopen`ed after the start, which `cfi.c:74-77` says it does not read. And whether
    Heroes code ever runs inside a shared object: `grep -n '"-shared"' compiler/cli/*.hero` finds
    `produce.hero:352` alone, inside the test at :315 that builds a C library; a question, not a premise.
11. **macOS and Windows under each route**: what each platform's report says for the same shape, today and after,
    measured or marked unrun. Windows' guard names no function today and defect 3319 is open there.
12. **The recursion clause** (`hero_stack_say_recursion`, :1695): today `main.leaf, inside the recursion of
    main.down` where the walk climbs. Under each route, is the recursion still found and said, and from what?
13. **The other reports that call the walk or name a function** (`stack.c:1580`, `:2050`, `:2063`, `os.c:598`,
    `stack_check.c:87`, which passes `sp = 0`, and `frame.c:225-229`, the room's bound, which names through
    `hero_stack_symbol` with no walk): which does the route reach, and what moves in each? The review's `e-null` shape
    is one (null read inside an asm function).
14. **The price**, per route: what a program pays per call into C, counted in the emitted C (statements written,
    instructions at `-O0` and `-O2`), and the compiler's own self-build before and after (each seat's brief says how);
    which blessed emissions move (`tests/emission/`, 1,132 of 1,614 files hold an extern call); whether a program with
    no `extern` pays anything.
15. **Shapes beside the defect, attacked as CLAUDE.md § RUN IT says** (one field, none, padded, nested, tagged,
    generic, empty): a recursion of such functions under one Heroes call; such a function calling another with a
    table; one keeping a frame record but no table; one leaf that moves no `sp`; one in a callback; one at the
    program's start before `main`'s first line; and, added on the critic's first pass: **the generic, tagged and
    packaged names** (one shape each: a generic function's instance, a package's function, a callback's thunk at `-O2`,
    as question 2 lists, repair 10); **the coroutine** (such a function running out on a C coroutine's stack, and on a
    second coroutine switched to from C that a first coroutine's Heroes function called, repair 7); **the fault's own
    symbol** (repair 14): on Linux `hero_own_symbol` answers only an `STT_FUNC` of nonzero size covering the address
    (`runtime/parts/symbols.c:205-206`), so the same routine with no `.type` or `.size` is told with no name today
    (read in the code, unrun); on Darwin `dladdr` answers (`stack.c:802-810`), and for a pc inside a function whose
    symbol `dladdr` does not read (unexported, stripped), whether it answers a nearer preceding symbol, possibly an `h_`
    function that `hero_stack_blame_in` returns at once as the fault's own (`stack.c:1024-1025`), is a question, unrun.
    Name the shape where your route's answer differs from its neighbour's.
16. **What the soundness lane gives up, per route**: does any route move a sentence of the spec, a diagnostic class
    or a message a reader of the spec could get wrong? Say which, with the spec's lines (§ What the tree holds, *The
    spec*), so the synthesis can say what the lane gave up (the top of this file): the full panel was recommended by
    the critic and declined by the author's instruction of 2026-12-19.
17. **Panel 156's R1 against today's classes**: R1 made the name best effort and pinned no symbol; defects 3321 to
    3324 are `blocking` for a name the program did not write. Which binds what this report owes, and does your route
    need R1 amended?

## Rules for every seat

- **Your copy**: `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/273-<seat>/`, a detached worktree of
  `4ff91abde`, **not made** when these briefs were written. Make it, `git -C /Users/joseph/Temp/heroes/heroes-lang worktree add --detach
  .claude/worktrees/273-<seat> 4ff91abde`, and read `git -C <copy> log -1 --format=%h` and `git -C <copy> status
  --short` before anything else. Build and run only there; never in another seat's folder, never in the sitting's
  worktree `panel-273` but your report, never in `panel-273/build/p273-prep/` (the review's copy `review-r3321/` and the
  lane's `fix-r3321/` are read there and copied into your copy, which you say), and never in
  `.claude/worktrees/r-3321-scratch/`, which is the copies' original.
- **Your compiler, built from the seed in your copy**: `clang -I runtime seed/heroes.c runtime/runtime.c -o
  heroes-from-seed && ./heroes-from-seed build compiler/main.hero -o heroes-s2 && ./heroes-s2 build compiler/main.hero
  -o heroes`, then `./heroes --version`, whose second line must read **`sources 7054be7c6f54261f`**, the tree's key
  (`python3 -I -c "import sys; sys.path.insert(0, '.claude/hooks'); import provenance;
  print(provenance.tree_sources('.'))"` in `panel-273`, 15:39:45 and again 16:15:15; `python3 -I
  .claude/hooks/provenance.py` alone stops on `No module named 'trees'`, since `-I` keeps the script's folder off the
  path). `compiler/library_source.hero` moved after the seed's refresh `604f28486` (`git log --oneline
  604f28486..HEAD -- compiler/library_source.hero`: 2 commits), so the seed's compiler and stage 2 carry other keys
  (`.claude/rules/verification.md` § The compiler that judges, corrected 2026-12-10): judge with the first stage whose
  `--version` names the tree's key, and say which it was. Read for this brief from 16:15:26 to 16:21:40 in
  `panel-273/build/p273-prep/compiler/` (`build.log` there): the seed's compiler `sources 6a6f271f7d98b0d9`, stage 2
  `sources 66d3f5af643abfd2`, stage 3 **`sources 7054be7c6f54261f`**, the tree's key. That folder is the briefs'
  preparer's, built to measure the spec (§ What the tree holds, *The spec*); **no seat uses it**, each builds its
  own. No other compiler at that key stood on this Mac at 15:48 (searched:
  the main checkout's `./heroes`, `sources 4bc342e20d1198df`; and every executable named `heroes`, `heroes-s*`,
  `heroes-next` or `heroes-from-seed` within three levels of `.claude/worktrees/`, `find -maxdepth 3`: three, all in
  `r-3321-scratch/gate/`, at `594008d12a2f6146` and `4fbf40041f15faf9`; asked again at 16:15:15, each binary's
  `--version`, the same three). A route you build is compiled the same way to its own stage, and its key is written
  beside every run it judges.
- **In a container, never the Mac's binary names** (the critic's repair 4). Your copy is mounted into both of your
  containers, and an ELF build written as `heroes`, `heroes-s2` or `heroes-from-seed` at the copy's root overwrites the
  Mac's Mach-O compiler and the other architecture's ELF, so a later `./heroes run tests/harness/main.hero -- ./heroes`
  judges with whichever wrote last. Inside a container build to names of the architecture,
  `heroes-from-seed-linux-<arch>`, `heroes-s2-linux-<arch>`, `heroes-s3-linux-<arch>` (`<arch>` `arm64` or `amd64`),
  and name that binary twice on every harness line (`./heroes-s3-linux-arm64 run tests/harness/main.hero --
  ./heroes-s3-linux-arm64 run fixedbugs-3321`); whether its key equals this Mac's is unrun here, so write each one's
  `--version`. **And never two harness runs in the mounted copy from two containers at once**: the harness's scratch is
  `build/harness-<pid>` (`tests/harness/main.hero:154-157` and :242), and two containers number their processes from 1
  each, so two runs can meet in one folder (an inference from the code, unrun). Where both architectures must run at
  once, run them in a copy inside the container instead, as lane r-3321 did (`r-3321-scratch/amd64-run-gates.sh:4`,
  `cd /w2`, read 16:18), made from the mounted copy with `build/` and every `heroes*` binary left out, the results
  written back alone into `<your copy>/build/p273-<seat>/<arch>/`. The `build/` cache's keys name the compiler's
  identity and the target (`compiler/cli/toolchain.hero:98-112`), so its sharing between platforms is likely harmless:
  an inference, unrun.
- **Your report**, written as you go and not only at the end:
  `/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/panel-273/docs/panel/273-reports/<seat>.md`, and **your
  route's patch** beside it, `<seat>-route.patch` (your brief says how); nothing else written in `panel-273`.
- **No file outside the repository's root**: `TMPDIR` set to a folder of your copy for every command on this Mac; the
  review's `build.sh` and `runn.sh` write under `/tmp`, so run them only inside a container or edit your copies'
  paths into your copy. **Never print a credential** (`gh auth status`, never `gh auth token`). **No paid run** but
  what your brief names, with its size (no `claude -p`, API call or cloud run of your own): one worth running goes in
  your report with its size, for the coordinator. **No GitHub write**, no commit, no issue filed or
  commented on. **Stop a process by its PID only.** Never read `tests/thesis/held-out`.
- **What no seat touches** (the coordinator's, each in use for defect 3325): the container `r3321-amd64`, and the
  worktrees `.claude/worktrees/wd-msan-4ff91abde` and `.claude/worktrees/wd-msan-dc5d1f4b1` (`git worktree list`,
  16:17:26: both detached, at `4ff91abde` and `dc5d1f4b1`); and any container or folder not named for you.
- **A program that may not end** (the defect's shape recurses until the stack runs out) is built and its binary run
  under `timeout`, its output bounded (`head -c`), never `timeout heroes run`; after a timeout, `pgrep -f` for the
  binary and stop it (`.claude/rules/verification.md` § A run that may not end).
- **Containers**: images standing at 15:39:10 (`docker images`): `heroes-linux:latest` (**amd64**, emulated on this
  Mac, under Rosetta by commit `619479345`'s body :8, *"amd64 under Rosetta on this Mac"*; run it with `--platform
  linux/amd64`) and `heroes-linux-arm64:latest` (arm64), both Debian clang 22.1.8, glibc 2.41, `ulimit -s` 8192
  (`docker run --rm <image> sh -c 'clang --version; ldd --version; ulimit -s'`, 15:39); in the arm64 image `valgrind`
  and `gdb` are absent and `lldb`, `readelf` and `objdump` present (`command -v`), and `/proc/cpuinfo` names `paca` on
  8 lines (`grep -c paca`). `apt-get` inside your own container is free. **Your containers are named `273-<seat>-amd64`
  and `273-<seat>-arm64`**, your copy mounted; one per architecture at a time; stopped when done, and their removal is
  the author's to ask, so say in your report which you left. Docker's machine holds **8 CPUs and 8,215,052,288 bytes
  (7.65 GiB)** (`docker info --format '{{.NCPU}} CPUs, {{.MemTotal}} bytes'`, 16:17:26) for the four seat containers
  and `r3321-amd64` together (`docker ps -a` at 16:17:26: `r3321-amd64` up 2 days; three others exited days ago): an
  exit 137 is the machine's memory, not a route's, until shown otherwise.
- **The amd64 container's known reds, before any route** (the critic's repair 12; commit `619479345`'s body, read with
  `git log -1 --format=%B 619479345`): *"Not settled: a silent exit 139 in the x86-64 container, under msan up to 22
  runs of 40 at -O2 (its SIGSEGV seen never to reach the runtime's handler) and under ASan at -O2 20 of 20, with both
  runtimes; the CI's real x86-64 legs at dc5d1f4b1 passed every `run` shard and failed no msan case by it, so it reads
  as Rosetta's, a question unrun on real hardware"* (:71-75); and `run` narrowed to `fixedbugs-3244` read *"6 passed, 1
  failed, the callback case at --sanitize -O2, a silent exit 139, which the old runtime gives too, 20 of 20 runs"*
  (:63-65). Run your control at `4ff91abde` first: a silent 139 there before your route is the container's, and one
  your route adds is yours only where the control did not give it.
- **The Windows box** is off unless someone started it; a seat that needs it starts it itself, `python3 -I
  docs/platforms/windows/power-on.py` (`.claude/rules/platforms.md` § The Windows box: never another way, never a
  stop), and says in its report when its timer ends. Otherwise Windows is marked unrun, with what the code says.
- **A clock** (`/usr/bin/time -p`, or `heroes run tests/harness/latency.hero -- compare`): the machine stays still
  while it runs, and the two building seats share one clock (the critic's repair 5):
  - **Taking it**: `mkdir /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/273-clock` (it fails while the other
    seat holds it: wait and retry), then write into `273-clock/holder` your seat, the `date` you took it at and **the
    time you expect to end**. Before the first timed run, wait until the machine is still and write what showed it:
    `docker stats --no-stream` with every container near 0% CPU, and `ps -Ao pid,pcpu,etime,command | sort -k2 -nr |
    head` with no build, suite or container job of either seat running (a job the other seat started before you took
    the clock runs through it otherwise). Remove the folder when the clock ends.
  - **While it stands**: the other seat starts no build, no container command and no suite, and has none running;
    it only reads and writes. The coordinator holds still too, its container `r3321-amd64` and its `wd-msan-*`
    worktrees included, and no seat asks another session for anything that would run. A holder that stops mid-clock
    (a limit, the watchdog) leaves the folder: past the `holder`'s expected end, **the coordinator** clears it, never
    the other seat.
  - **Beside every reading**: `uptime`; the power source, the charge and the thermal state (`pmset -g batt` and
    `pmset -g therm`, the coordinator's decision 3), and **a timing taken on battery says so**; best of N stated runs
    with the first discarded, a noise floor measured first; and a run whose `real` stands well above `user` plus
    `sys` discarded, saying why. **A comparison is read on one power source**: a `compare` whose pairs straddle a
    change of source is discarded and run again. At 15:58 (the critic, `pmset -g batt`) and at 16:15:06 (`pmset -g
    batt`: *"Now drawing from 'Battery Power' ... 100%; discharging; 8:52 remaining"*; `pmset -g therm`: *"No thermal
    warning level has been recorded"*) this Mac ran on battery; the coordinator has asked the author for mains power.
    It is a fanless MacBook Air (`sysctl -n hw.model`: `Mac15,13`; `hw.perflevel0.physicalcpu` 4,
    `hw.perflevel1.physicalcpu` 4), whose slowing under heat the ratio of `real` to `user` plus `sys` cannot see,
    which is why `pmset -g therm` stands beside each reading.
  - Other sessions share this Mac (`uptime` at 15:39 read load 1.48, at 16:19:37 3.14, on 8 cores, `sysctl -n
    hw.ncpu`). It is held awake: `pmset -g assertions` at 15:39 and 16:15:06 read `PreventUserIdleSystemSleep 1`,
    Amphetamine's *Single-Use - System* assertion among its holders; it did not keep the machine from hibernating
    on a battery run down: `pmset -g log` holds *"2026-12-18 00:02:45 +0100 Wake ... Wake from Hibernate ... Using
    BATT (Charge:1%)"* (read 16:21:59), and round r-3321's gate crossed it (`git log -1 --format=%B 4ff91abde`, :33:
    *"hibernation from 23:55:41 to 00:02:45"*).
- **A `.hero` file that does not parse on purpose**, kept as evidence, is named `<name>.hero.txt`.
- **End** with a verdict (adopt, adopt with conditions, refuse; a veto only where your seat has one), your conditions,
  the route you built with its key and its runs, and one falsifiable prediction with the milestone at which it
  becomes checkable.
