# Panel 265, the completeness critic, pass 2: the reports

Written as it went, 2026-12-03 from 20:55, in `.claude/worktrees/lane-chain` at
`9f181da26002bf6eeb660c31c7fb24fd9bd9228c`. No verdict. Read first: the
repaired briefs (`00-shared.md`, `commands.md`, the four seats'), then pass 1's
report, then the four reports. Every command below ran from the tree's root
unless it says otherwise. Nothing was built; no `heroes` build ran; no paid
run; no credential printed. Scripts and scratch files are under
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/p265-critic/`, and
nothing was written outside the repository's root (pass 1 broke that rule
with six files in the session's temporary folder; the shared brief says so).

## 0. What changes what the synthesis may adopt, first

1. **The "where" dispute is smaller than it reads.** The three seats with a
   vote want a falsifier written (spec-warden's veto, compiler-engineer's
   veto, ffi-pragmatist's row; the historian names the candidate precedent
   supports and refuses the bullet kept as is). What is left is home
   (Part 6 table or §3.2 bullet) and width (QBE, a non-C code generator
   from the IR, or a property). The spec-warden's main premise against
   Part 6, that CLAUDE.md § 13 would carry a QBE row onto row 91's cproc,
   is true of a row that names QBE bare and false of a row that names what
   it refuses, *a code generator that reads this compiler's IR*: Part 6
   already reads that way (§ 2).
2. **Of the falsifiers offered, one can fire while the refusal stands, the
   one the spec-warden and the compiler-engineer share** (a program or a
   robustness class the emitted C cannot express or close, with its witness
   in `tests/golden/`). The platform clause meets issue 820 (cross-compilation
   *considered and not entered*), which no seat cites; the compiler-engineer's
   example of a program C cannot express, a guaranteed tail call, runs in C:
   measured below (§ 3).
3. **The ffi-pragmatist's measured "the web needs a wasm target, which the C
   emitter and clang reach today" is refuted for the runtime**:
   `runtime/runtime.c` has 577 errors for `wasm32-wasi` (§ 4). The two
   Frontend sentences still say *backend* where *target* is meant, but the
   replacement must not claim the target is reached.
4. **Panel 107's prediction cannot go to M-homed-issues**: `/step` says a
   prediction is scored or `lapsed`, *never renewed with a new milestone
   name*. The spec-warden's reading is the rule's; the compiler-engineer's
   is a renewal (§ 4).
5. **The tree already holds a second implementation of the semantics**,
   `tests/harness/gen_eval.hero` (panel 231's R1), the one instrument that
   sees lowering defects, which neither a second backend nor an IR
   interpreter sees. No brief and no report names it (§ 1, § 6).
6. **The author's reason for *never* is not recorded anywhere I could find**,
   and a falsifier is a statement about a reason. The seats supplied five
   reasons between them (§ 7).

## 1. The repaired briefs, run again

Every command of `commands.md` was run again from the tree's root.

| number | brief | today |
|---|---|---|
| design.md grep | 19 lines at the 19 listed | 19, same lines |
| items 14 and 15 | `:4208`, `:4265` | same |
| spec `backend`, clang lines, `wc -l` | 0, `:413`, 526 | 0, `:413`, 526 |
| `heroes-next measure`, `real` | 14,517 | 14,517, exit 0, *Headroom: 1867 ... the FFI floor mortgages 60 of it*; `find -newer` over the tree after it: no file written |
| sittings naming QBE or a second backend | **12** | **33** as written: `git grep -l` lists 21 binary `evidence.tar.xz` and blind-answer archives; with `-I`, **12** |
| seven emitter words | 133, 44, 31, 57, 39, 193, 16 | same |
| `ir/` 36 files, 11,569 lines, `ir.hero` 380; `emit/` 191, 47,404, `emit.hero` 435 | | same |
| `use` lines 0, 12, 6; closure 428 and 4 | | same |
| clang in `ir/` 23 lines, 13 files | | same |
| flags 17/1, 39/5, 4/1 | | same |
| examples 55 and 23; seed 383,918; runtime 155,137 | | same |

**Three sittings name QBE and the brief's list of earlier rulings leaves them
out**: 030 (`:24`, `:176`, the build order), 085 (`:234`, *QBE at ~500*) and
**231**, M-generated-programs' own sitting. The brief cites that milestone's
page for the sixth oracle and not the sitting, whose **R1** reads: the
generator's *printer and its evaluator are a second implementation of the
surface and the semantics, which is what lets oracles 2 and 3 compare two
things rather than one thing with itself*
(`docs/panel/231-programs-nobody-wrote-...md:125-130`, the sentence at `:128`). It exists:
`tests/harness/gen_eval.hero`, 468 lines, header *What it knows is the
language's semantics, written a second time*. And panel 231's ffi-pragmatist,
`231-reports/ffi-pragmatist.md:52`: *Heroes' own float arithmetic is unfused
only because the IR is three-address. No rule says so; a second backend must
keep it.* Neither is in any brief or report of this sitting.

**The brief's table is design.md's alone.** `git grep -l -I -i -w -E
'qbe|second backend|third backend|backend-agnostic'` outside `docs/panel/`
and design.md, read line by line: the site's sources have none (good, since
the site is outward-facing); ROADMAP, scheduling, M-generated-programs,
M-standalone-compiler and M-homed-issues carry the retirement already;
`docs/roadmap/names.md:50`, the book's plan `docs/records/book/README.md:77`
(*Killing QBE*), and two closed milestones' pages,
`M-deferral-ledger.md:18` (*item 15 is M-qbe-backend*) and
`M-typed-inspection.md:47`, `:114`, name the row and stand at their dates.
On GitHub the milestone **M-qbe-backend is still open** (`gh api
.../milestones`, `state open`) with issue 938 on it (`gh issue list
--milestone M-qbe-backend`: 938 alone; 813 is on M-homed-issues since the
comment of 2026-12-03 19:00Z).

**A correction to my own pass 1**, found by the compiler-engineer and
reproduced: my § 4's *`use ir` or `use ir/` lines by directory: emit 98, ir
34, cli 14, check 1, top 1* are **files**. Lines are 196, 138, 29, 1 and 7
(`git grep -n -E '^use ir(/|$)'` by directory). Pass 1 also wrote six scratch
files outside the repository; this pass wrote none.

## 2. Where the refusal lives: each side's premises, checked

The three positions: **spec-warden**, §3.2 with a falsifier, width QBE *as a
backend of this compiler from its IR*, no Part 6 row; **compiler-engineer**,
a Part 6 row refusing *a code generator that reads the IR and writes anything
but C*, three things left open by name; **ffi-pragmatist**, a Part 6 row by
property, *any path in which code that crosses the C boundary is generated
from something other than the C that clang checked against the header*. The
historian adopts option 3 (a property) with option 4.

**What they share, which the coordinator should not lose in the
dispute**: a falsifier is written (spec-warden vetoes its absence,
compiler-engineer vetoes a claim nothing checks, ffi-pragmatist writes one;
the historian refuses the QBE bullet kept as is); option 7, *unplaced*, is
refused by both seats that judged it, and its text says why:
*a permanent refusal would refuse something a judge said yes to*
(`docs/design.md:3729-3731`).

### The spec-warden's premises

| premise | check | what it shows |
|---|---|---|
| CLAUDE.md § 13 puts *Anything in design.md Part 6* off limits | CLAUDE.md § 13, read | **true**, verbatim. And it names Part 6 and Part 7 only, so a refusal in §3.2 carries **no** pointer from CLAUDE.md: what makes a Part 6 row dangerous to cproc is also what makes it bind a session. The spec-warden's route gives that up; nobody says so |
| so a Part 6 row would reach row 91's cproc (`M-standalone-compiler.md:59`, *needing QBE*) | design.md Part 6, `:3633` | **true only of a row naming QBE bare**. Part 6 already holds a row whose bare name the boundary uses: *Macros*, refused as *user code that expands into other code*, while §1.11 point 2 (`:636-641`) reaches C's macros through doors. Rows are read by their stated subject. The spec-warden's own width, *QBE, as a backend of this compiler from its IR*, carries the qualifier that keeps cproc apart, in either home. Its own condition says the same: it objects to a Part 6 row *naming QBE without first ruling on row 91's cproc* |
| every departure from Part 7 was a form a program writes | `grep -n 'Left this list' docs/design.md`, six lines, each read | **true**. Part 6's table (`:3628-3662`, 35 rows) holds 34 forms, language semantics or source formats, and one tool, line coverage, which says so itself |
| Part 6's preamble, *most violate locality*, does not fit a backend | `:3608-3613` | **weaker than stated**: the same preamble says *Most, not each* and names four rows refused *on cost alone* |
| the falsifier standard already travels outside Part 6 | `grep -n -i "what would make this wrong\|panel 039's standard\|The falsifier" docs/design.md`, 20 lines; `:681`, `:1144`, `:2991`, `:4046`, `:4069`, `:4318` read | **true**. And a closer precedent nobody cited: **§3.5, panel 235**, an author's call *recorded `retro-record`*, a toolchain decision placed in Part 3 with *its purpose kept as the admission's falsifier*, and every other per-project file *examined and unplaced, its three conditions kept on M-package-manager's page* (`:942-955`). Same kind of sitting, same Part, falsifier in the paragraph |
| the *unplaced* form has two precedents, not one | `grep -n -i unplaced docs/design.md` | **three**: inline blocks (`:3728`), compile-time evaluation (`:3746`), and other per-project files (`:944`, `:952`, Part 3) |
| *a §3.2 bullet with no falsifier reads stronger than the contract lets it be* (rank 3 reopens any refusal) | CLAUDE.md § Precedence, read | the amendment of 2026-11-22 reads as quoted. A reading, not a measurement; it is what the author is asked to choose (the spec-warden's (i) and (ii)) |

### The compiler-engineer's premises

| premise | check | what it shows |
|---|---|---|
| option 5 puts a permanent refusal where no falsifier is asked (`:3617-3620`) | read | **true of option 5 as the brief worded it; not of the spec-warden's route**, which is §3.2 *with* a falsifier. The compiler-engineer's objection to option 5 does not reach the route it is in fact disagreeing with |
| option 7 is for what was examined and not refused | `:3729-3731`, `:3746-3750` | **true** |
| option 2 by name refuses cproc by accident | as above | true of a bare name, not of a qualified one |
| option 3 *does not express the author's never*: a QBE backend leaving the header check to clang has the property | a reading | **sound, and it reaches the ffi-pragmatist's rewording too** (§ 6, the thunk route) |
| width: QBE, LLVM `.ll` and wasm from the IR | the author's words, `docs/roadmap/scheduling.md:561-586` | the author said *I would take out the QBE backend*, then *never* to *not now or never* (`M-qbe-backend.md`, § Retired). **`.ll` and wasm from the IR are the sitting's extension**, not the author's ruling. The spec-warden says so; the compiler-engineer's row does not say it is wider than the author |

### The ffi-pragmatist's premises

| premise | check | what it shows |
|---|---|---|
| the reader-only route keeps the declaration check (sqlite) | its run, `probe/route/sqlite_reader.c`; not re-run | consistent with spec § 13's own limit for fetched constants (`spec/heroes-spec.md:464`, read) |
| two halves, *no transcription* and *one text* | a reading of its own table | **its own measured losses are not what the property protects**: the per-target lowering of a by-value record and who extends a narrow integer (its table, rows 6 and 7) are lost equally when cproc, TinyCC or GCC compiles the same C, each with its own ABI code (cproc's is QBE's), and the property admits all three. So either those rows are not losses of the boundary (any conforming C compiler derives the lowering from the prototype it reads), or the property must also name clang's code generator, which refuses row 92's GCC route. The report should say which |
| refusal by property refuses QBE | a reading | **not for a hybrid**: QBE for the program's own code and a clang-compiled C unit holding one thunk per crossing (doors included) satisfies *code that crosses the C boundary is generated from the C clang checked*. § 6 |

**Which side's premises are checkable, in one line**: the spec-warden's
CLAUDE.md premise is checkable and true but proves less than it is used for;
the compiler-engineer's objection to option 5 is checkable and true but aims
at a route nobody adopted; the ffi-pragmatist's property is checkable against
routes, and two routes (cproc's ABI, the thunk hybrid) find it inconsistent
or too narrow.

## 3. Each falsifier offered: checkable today, by what, witnessed where

| from | candidate, as worded | checkable today? | instrument | witness | what I ran |
|---|---|---|---|---|---|
| brief 1, compiler-engineer 1, ffi-pragmatist 1 | a platform (a CI leg, one a needed program runs on, one *this project ships to*) with no C compiler, and an assembler and linker or another code generator | **not as worded** | `clang -print-targets`, the CI matrix, GCC's and zig's target lists | `docs/measurements/` | see below |
| compiler-engineer 2, spec-warden | a needed program, or a robustness class (§1.12), that the emitted C cannot express or close, the C-level remedies tried named | **yes, while the refusal stands** | a `tests/golden/run/` case that cannot be written or fails on the four legs | `tests/golden/` and `docs/measurements/` | its example refuted, below |
| brief 2 | a defect class only two implementations find | no (both seats refuse it as a falsifier) | | none while the refusal stands | gen_eval exists, § 1 |
| brief 3 | clang reads the headers, code generated otherwise | yes, as a bound on the reason | a binding refused today, refused on the other route | `tests/golden/fixedbugs/` (spec-warden) | § 6: the hybrid meets it more fully than the reader route |
| ffi-pragmatist 2 | a header clang cannot parse, and a route outside C that binds it with its ABI verified | **first half yes, second half no**: the second needs the refused route built | a golden binding refused for a parse error | `tests/golden/` | unrun |

**The platform clause, three facts no seat put together.**

1. **"On its target" is not "for its target".** This Mac's clang registers 13
   code generators (`clang -print-targets`), none RISC-V; `clang -target
   riscv32-unknown-elf -fsyntax-only` on a one-line C file exits 0, and `-c`
   on the same file exits 1, *No available targets are compatible with triple
   "riscv32-unknown-unknown-elf"*. So a C compiler can read a target's headers
   without generating its code, and a C compiler that generates a target's
   code need not run on it (the ffi-pragmatist's `zig cc` runs for five
   targets). The compiler-engineer's wording (*has an assembler and a linker
   but no C compiler*) names a machine, where the fact that would matter is
   **a target no C compiler generates code for, which another generator
   does**.
2. **Cross-compilation was refused**: decision 820 (closed 2026-09-03,
   `gh issue view 820`): *Considered and not entered ...: cross-compilation
   (the three platforms are measured on real machines by rule)*.
   Row 92's page puts it to that row's sitting
   (`docs/roadmap/milestones/M-microcontroller-verdict.md:20-27`): *it is the
   program and never the compiler that crosses ... The sitting rules which*.
   **While 820 stands, the platform clause cannot fire**: a machine with no
   C compiler cannot build `heroes` from `seed/heroes.c` (C, 383,918 lines)
   whatever the backend, so no second code generator changes the outcome.
   If row 92 admits a program crossing, the clause becomes the wording in 1.
   Either way the clause is row 92's business first. **No brief, no seat and
   no Q-D neighbour names row 92 or issue 820**; the ffi-pragmatist found row
   92 by a second vocabulary and read its toolchain lines only.
3. **The ffi-pragmatist's negative search for such platforms was broken**:
   `git grep -i -E '\b(android|ios|freebsd|...)\b'` prints 0 here because
   `git grep -E` does not read `\b` on this machine (git 2.56.1): positive
   control, `M-standalone-compiler.md` holds *FreeBSD* at `:59`, and
   `git grep -c -i -E '\bfreebsd\b'` prints nothing where `git grep -c -i -P`
   and BSD `grep -c -i -E` print 1. With `-w` the search finds 7 files
   (ROADMAP's row 92, row 92's page 3 times, M-online-compiler's `wasi`,
   M-standalone's FreeBSD, two `haiku`s). Its conclusion (every named
   platform has a header-reading C compiler) survives; its *0 files* was the
   instrument, not the world. Any other `git grep -E '\b...'` in this
   sitting's record deserves the same suspicion.

**The program clause's example does not hold.** The compiler-engineer names
*a guaranteed tail call* as a program C cannot express. Measured in
`p265-critic/tail/`: two mutually recursive functions with
`__attribute__((musttail)) return`, `clang -std=gnu11 -O0`, 100,000,000
calls on an 8,176 KB stack (`ulimit -s`): exit 0, and the calls compile to
`b _g` and `b _f`, branches, not `bl`. The clause stands as a class; its
named member is one C, as clang reads it, expresses. Its other examples:
a frame C cannot size, where panel 233's `emit/large_value.hero` (read,
`:1-6`) already took large values off the frame in C, and feature 813's
recursion ends in `panic: stack exhausted in expr.unary` at 324 levels
(`gh issue view 813 --comments`, the comment of 2026-11-09), an abort the C
route already gives. **No live member found**, in what I read; the historian's
GHC paper names the class's members for a lazy language (*proper tail calls,
first-class labels, access to the runtime stack for garbage collection*), the
first now in clang's C, the third a tracing collector's need, which §1.11's
*Refcounting rather than a tracing GC* (`:621-622`) already refuses.

**Panel 107's and feature 813's measurements are the nearest live
candidates** (the spec-warden). The compiler-engineer's frame probe
reproduces: its two C files, compiled again in `p265-critic/su/`, read
`8288` and `8288` at `-O0`, `4160` and `4144` at `-O2`, as it wrote.

## 4. Claims asserted and not run, and the contradictions between seats

### Settled here

- **Panel 107's prediction, where it is scored.** Compiler-engineer: *score
  it where 813 is decided, in M-homed-issues*. Spec-warden: *scored, not
  lapsed, not moved ... never scored at M-homed-issues close*. **The rule is
  the spec-warden's**: `.claude/skills/step/SKILL.md:188-191`, *A prediction
  is scored, or it is marked `lapsed` ... **never renewed with a new
  milestone name** (panel 046 R2)*, and panel 107's own paragraph
  (`107:330-332`) names the row *M-qbe-backend's*. Unscored by anyone: no
  `*.su` in the tree and no whole-compiler reading in `docs/measurements`,
  `docs/roadmap` or the journals (`git grep -l -E '65,536|65536'`: two
  files, neither a frame count). The score is one compile, named and unrun
  here: `lockf -k
  /Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/rebel-scratch/locks/stage2-b
  clang -std=gnu11 -O0 -c -fstack-usage -I runtime seed/heroes.c -o
  <copy>/heroes.o`, then `awk -F'\t' '$2 > 65536' <copy>/heroes.su | wc -l`.
  The prediction says *selfhost/ function*; the seed is the compiler's C, so
  the count is of its functions.
- **"Frontend needs a wasm backend" is *false as written, measured*
  (ffi-pragmatist).** What was measured is two programs' emitted C compiled
  to `wasm32-wasi` objects; the runtime was left unrun. Run here, zig's
  caches pointed into `p265-critic/zigcache` (0 files written to
  `~/.cache/zig`, `find -newer` a stamp): `zig cc -target wasm32-wasi
  -std=gnu11 -fsyntax-only -ferror-limit=0 -I runtime runtime/runtime.c`
  exits 1 with **577 errors**, `runtime/parts/run.c` 98, `siginstall.c` 90,
  `stack.c` 71, `sigguard.c` 58, `os.c` 40, `spawn.c` 28 among them. Row 87's
  page already says running needs *clang itself hosted in wasm*
  (`M-online-compiler.md:44-46`). So *target* is the right word and *which
  the C emitter and clang reach today* is not: the sentence that replaces
  `:700-701` and `:4804-4805` must say a wasm target needs the runtime ported,
  or say nothing of reach. The compiler-engineer's wording (*the emitted C
  compiled to wasm*) is labelled an inference and makes no reach claim.
- **§1.11's points 2 and 3 *stand as they are: they are true today*
  (spec-warden).** Point 2 says a shim is *compiled by `heroes cc`*
  (`:636`). `./heroes-next --help` lists 17 verbs and no `cc`, and §4.19
  says how a shim is compiled *is undecided — panel 036 deferred both
  candidates, `heroes cc` and a `compile "shim.c"` clause* (`:3113-3115`).
  Any route that rewrites or marks that passage owes point 2 this repair.
- **`tcc` *is not usable on Apple Silicon*** (`:893`, inside the brief's
  `:893-894`): the historian's reading of TinyCC's CI is confirmed by the
  tree against itself, `M-standalone-compiler.md:46-50`, *macOS 15 on Intel
  and on arm64 ... its ten newest runs ... passed*.
- **QBE's *~12k lines of C*** (`:867`), which the historian left unsettled:
  `curl` of `qbe-1.2.tar.xz` and `qbe-1.3.tar.xz` from the releases page into
  `p265-critic/web/`, counted with `find -name '*.[ch]' | xargs cat | wc -l`:
  **1.3, 16,104 lines in 37 files** without `tools/`, `test/` and `minic/`
  (18,208 with them); 1.2, 13,186. QBE 1.3's `main.c:24` declares
  `T_amd64_win`, and `parse.c` names `dbgfile`/`dbgloc` 6 times: issue 938's
  two expirations, in the source.
- **The Goose quotation** (`M-qbe-backend.md:16-19`): fetched raw into
  `p265-critic/web/`; the page's heading is *What an equivalent
  implementation must preserve*, and the tree's ellipsis drops *and the
  specified layouts where bytes or C interfaces expose them*, as the
  historian says; the tree's quotation also starts after *the same type and
  lifetime decisions within that supported subset*.
- **The compiler-engineer's prediction 2** (*moving `emit/key_pointer.hero`
  and the two `synth` walks into `check/` ... with no other edit*): the move
  itself edits **10 files** (`git grep -l` of the three function names and
  `use emit/key_pointer`: `check/crossing`, `generic_calls`, `generic_needs`,
  `handed`, `thread_ops`, `emit/crossing`, `crossing_guard`, `gate`,
  `key_pointer`, `sides`), and `key_pointer.hero` `use`s `emit/synth`
  (`:15`), so the two must move together. Its closure readings reproduce
  exactly with my own script (`p265-critic/closure3.py`): `checker` alone
  391 and the same 4; the IR with `checker` cut 327 and 0, reaching `cli/`
  16 and `fetch/` 22; with the two modules cut 424 and 0.
- **The checker asks `synth` and `key_pointer` for walks, not for C**:
  `git grep -h -o -E '(synth|key_pointer)\.[a-z_]+' -- 'compiler/check/*.hero'`
  prints `key_pointer.reaches_pointer` 6, `synth.field_types` 2,
  `synth.case_field_types` 1 (with `\b`, the same search prints nothing:
  § 3's instrument fault). `field_types` reads `state.written_type` and
  nothing of C (`emit/synth.hero:196-231`, read).

### Each other claim checked, true as stated

Compiler-engineer: `ir/emissions.hero:5`; `key_pointer` header and
`gate.hero:1`, `:20-21`, `:323`; `__builtin_classify_type` in 11 `emit/`
files, all FFI or layout by name; `operator.hero:55`, `:116`; `verify.hero`
652 lines and 9 tests, called at `cli/compile.hero:201`, `:216`, `:222`;
`check/lock_copies` used by `cli/rounds.hero` alone; 29 IR cases (58 files),
1,455 run programs; 45 `Builtin(` rows; `ir/interp.hero` 79 lines, the
lowering of `f"..."`; 25 files naming `fstack-usage`; the gcc stage
(`ci.yml:1052-1070`, *what gcc judges is the seed*); the four legs, each
building with clang (`:412`, `:650`). Spec-warden: the measure's 1,807;
spec `:412`, `:413-414`, `:449-450`; `anchors` walks `compiler` and `tests`
only (`suite_spec.hero:929`); the one golden quoting § 13's sentence (and its
frozen copy under `tests/golden/recovery/corpus/`); `:3729-3731`, `:3746`;
CL-005's title (`case-law.md:105`); decision 6's two reasons, *one backend
proves nothing about IR agnosticism; preserves the register lesson*
(`gh issue view 6`). Ffi-pragmatist: `libm.tbd -> libSystem.tbd`;
`_net_set_url` absent from the SDK's `libcurl.4.tbd` (count 0) and a
`static inline` at `examples/curl/curl_bound.h:29`; the five linking
examples by their `link` words (curl, ledger, nbody, spectral, sqlite);
row 92's `:37`, `:52-53` and `:77-78` as quoted; spec `:464`.

### Unrun, with the command that would settle it

- the ffi-pragmatist's emitted-C counts for sqlite (73 pragma lines, 29
  `_Static_assert`, ...) and its clang-call log: its own artifacts under
  `p265-ffi-pragmatist/probe/`; not re-derived (a build);
- *one text* surviving GCC: row 92's page reads 6 `-Wunknown-pragmas` under
  GCC 15.2 (`:77-78`), so under GCC the parameter probes compile silently and
  clang must check the same C apart; `gcc` here is Apple clang, unrun;
- the compiler-engineer's *LLVM's `.ll` takes a decimal double only when
  exact*, from memory by its own word: `clang -c -x ir` on a two-line `.ll`
  holding `double 0.1` would settle it; unrun, and it bears only on whether
  the float's spelled text is C's alone;
- the compiler-engineer's *moving the overflow spelling into the runtime
  header makes the tcc C one text*: an inference; TinyCC also lacks
  `__builtin_classify_type`, which the header check writes in 11 files, so
  one text for tcc needs the check moved out of the unit as well.

## 5. Framing facts the seats raised: confirmed or refuted

| raised by | fact | verdict |
|---|---|---|
| compiler-engineer | my pass-1 *use ir lines* are files | **confirmed**, my error (§ 1) |
| compiler-engineer | the checker's use of `key_pointer` is spec § 11's thread rule, the hash refusal the gate's `unsupported_kind` | **confirmed**: spec `:393` (*a `ptr` or a `cstr`, or a value holding one, never crosses*), `gate.hero:20-21`, `:323` |
| compiler-engineer | the `use` chain's edge is the checker's | **confirmed** (§ 4) |
| compiler-engineer | the IR cases are 29, not 58 | **confirmed** |
| compiler-engineer | gcc already compiles emitted C in CI | **confirmed for the seed only**, as it says |
| compiler-engineer | item 15's *~500 lines from the same IR* against `emit/` 47,404 | confirmed as a count; its 81/110 file split is its own heuristic |
| spec-warden | the spec makes C the header's reader three times | **confirmed** |
| spec-warden | the unplaced form has two precedents | **three** (§ 2) |
| spec-warden | headroom 1,807, not 1,867 | **confirmed**, the command's own next clause |
| ffi-pragmatist | two of the five link libm, which is libSystem | **confirmed** on this Mac |
| ffi-pragmatist | the brief's three flags miss 15 preprocessor calls and a run probe | its log; unrun here |
| ffi-pragmatist | §1.11 point 2's *reachable directly* holds only under a C code generator | a reading; point 2 is also false on `heroes cc` (§ 4) |
| historian | `:893`'s tcc sentence contradicted | **confirmed in the tree** (§ 4) |
| historian | the Goose quotation elides a clause on C interfaces | **confirmed** (§ 4) |
| historian | §3.2's ten statements: three unsettled | the size is now settled, **stale** (§ 4) |
| historian | `:632-634` inside §1.11; `:892-893` and `:5085-5087` name the six emitters; `:4262-4264` closes item 14 | **confirmed**, read |

**Two files this sitting left outside the repository**, both still there:
WebFetch's copy of the GHC paper,
`/Users/joseph/.claude/projects/-Users-joseph-Temp-heroes-heroes-lang/0a18c451-9705-4be6-800f-f1eafdbfd76c/tool-results/webfetch-1796326626640-af5flt.pdf`,
360,799 bytes; and **1,507 files** in `~/.cache/zig` newer than
`p265-ffi-pragmatist/probe/nbody.c`, inside a cache of 12,200 files and
759 MB that existed before (`find ~/.cache/zig -type f | wc -l`, `du -sh`).
So whoever removes them removes those 1,507 by the `-newer` list, never the
folder. Removal is a destructive operation and is asked for.

## 6. Routes nobody listed

**R1. The hybrid: a non-C generator for the program's own code, a
clang-compiled C unit for every crossing.** One thunk per bound function,
the doors of §1.11 point 2 among them, compiled by clang from the header it
checked; the generated code calls only thunks whose signatures the compiler
itself writes. Tested against each wording on the table, as a reading (no
such route was built):

| wording | the hybrid |
|---|---|
| brief option 3, *a code generator whose path leaves out clang's reading of the headers* | allowed |
| ffi-pragmatist, *code that crosses the C boundary generated from something other than the C clang checked* | **allowed**: what crosses is clang's code from clang's C |
| compiler-engineer, *a code generator that reads the IR and writes anything but C* | refused |
| spec-warden, *QBE ... as a backend of this compiler from its IR* | refused |

So **both property wordings let through a QBE backend from the IR**, which is
what the author refused; the compiler-engineer's objection to option 3 (a
property is a reason, not a boundary) reaches the ffi-pragmatist's rewording
too. The ffi-pragmatist's prediction (*no non-C route links `net_set_url`*)
does not tell the hybrid apart, since the hybrid compiles the door with
clang. The shape is one I know from Go's cgo and GHC's `capi` calling
convention **from memory, unverified in this sitting**; the historian could
source it if the synthesis wants the precedent.

**R2. The runtime's header is a C boundary every program crosses.** The
spec-warden is right that spec § 13 says nothing a clang-free generator would
falsify for a program with no `extern` group (448 of the 1,455 run programs:
`git ls-files 'tests/golden/run/*.hero' | xargs grep -lE
'^[[:space:]]*extern' | wc -l` prints 1,007). But §3.2's own reason,
*macros ... unreachable*, reaches them: `runtime/heroes_runtime.h` holds 66
distinct function-like macros, the emitter's source names 26 of them, and
**every one of the 124 no-`extern` run programs whose committed emission I
read (`tests/emission/run-*.c`, the first 400 files) writes at least one**
(`HERO_STR_STATIC`, `HERO_STR_LIT`, `HERO_DESC_HASH`, ...). A refusal whose
reason names *the FFI* leaves a third of the run corpus outside it; one whose
reason names *a C header, the runtime's included* reaches every program. The
runtime is the project's own, so this is a cost a second generator would pay
(an interface without macros), not an impossibility; which of the two the
text says is the sitting's choice, and no seat made it.

**R3. Q-B kept on an instrument that exists, by changing what is claimed.**
Not *the IR is backend-agnostic* (nothing tests it, and nothing will) but *what
a compiled program means is checked against a second implementation of the
semantics*: `tests/harness/gen_eval.hero` and the run goldens' `.expected`.
The evaluator's own header bounds it (*it computes with the `i64` operators
of the compiler it judges*; the generator's subset, not the language), and
the sentence would have to say so. It is the only instrument in the tree that
sees a lowering defect, which the compiler-engineer shows a second backend
from the same IR, and an IR interpreter, both miss. No seat or option names it.

**R4. De-scheduled, not refused, in design.md.** Strike item 15 and the
claims that rest on it, mark §3.2's QBE bullet as history, and write no
*never* into design.md at all: the author's answer stands in
`docs/roadmap/scheduling.md` and the decision issue, as row 91's page
already says it, *a second backend is no row's* (`M-standalone-compiler.md:151-152`).
It owes no falsifier because it refuses nothing, and it is the weakest guard
against relitigation. It is the one route under which the spec-warden's veto
and the compiler-engineer's both stay silent, which is a reason to list it
and not to adopt it.

**R5. Width, said in two parts.** The author's word covers QBE (§ 2). The
`.ll` and wasm-from-the-IR lines (`:880`, `:886`, item 15's *later still*)
are then either refused by the sitting in its own name, which the
compiler-engineer's row does without saying it goes past the author, or left
as §3.2's *rejected as primary* entries with their *future* clauses struck,
which the spec-warden calls *reconciled* without saying which.

## 7. The questions the sitting should have asked, and did not

1. **What is the author's reason for *never*?** Read: the instruction
   (`docs/roadmap/scheduling.md:561-586`) asked for the roadmap *with a
   rough estimate of the complexity* and to *reduce the open issues*; the
   answer recorded is *never*, with no reason, there or in
   `M-qbe-backend.md` § Retired. The seats wrote five reasons between them:
   *no headers* (§3.2, panel 001), *one text* (ffi-pragmatist), the seed
   keeping C for ever with `#line` and the sanitizers (compiler-engineer),
   robustness rank 3 as the only reopener (spec-warden), and cost (implied by
   the ask). Part 6's rule asks a row to name what would make it wrong, and
   that is a statement about the reason. A falsifier written for a reason the
   author did not give can reopen what the author closed on another ground.
   One line from the author settles it.
2. **Is the register-allocation lesson dropped?** It was decision 6's second
   reason and Part 7 item 15's (*QBE carries the register-allocation and
   instruction-selection lesson*). §3.2 says it *now lives in the scheduled
   second backend, `clang -S`, and the hand-written spikes*; the spikes left
   the tree on 2026-10-25 (`design.md:774`, `:3407`), and the backend leaves
   today. What stays is `clang -S`, a phrase. Part 0 makes comprehension the
   objective and the teaching process is the author's to amend with no panel
   (CLAUDE.md § 4), so this is the author's question, and no brief put it.
3. **Does the platform clause belong to row 92?** Issue 820's refusal of
   cross-compilation and row 92's question 1 decide whether any platform
   falsifier can fire (§ 3). Q-D lists rows 87 and 91 and `zig cc`; row 92
   is the neighbour that rules on the clause.
4. **What in the IR is shaped by C that the IR itself does not say?** Panel
   231's ffi-pragmatist found one the compiler-engineer's list does not hold:
   Heroes' float arithmetic is unfused *only because the IR is three-address*,
   *no rule says so*. With no second backend it matters to Q-B's sentence
   (whatever replaces point 1 should not make the IR's shape sound free of
   such facts) and not to the refusal.
5. **What closes on GitHub.** The milestone M-qbe-backend is open with 938 on
   it; closing a milestone is a GitHub write asked every time, and no seat
   said whether 938 closes with the sitting's commit (spec-warden: yes, when
   §3.2's bullet is edited) or moves.

## What was written, and where

The tree: this file alone. Outside it, all under
`/Users/joseph/Temp/heroes/heroes-lang/.claude/worktrees/p265-critic/`:
`closure3.py`, `rt_macros.txt`, `813-c5.txt`, `rv.c`, `su/` (the
compiler-engineer's two C files compiled again), `tail/` (the `musttail`
probe), `zigcache/` and `tmp/` (zig's and clang's caches and temporaries,
pointed there; `~/.cache/zig` gained 0 files, read after each zig run),
`wasm-runtime*.txt`, and `web/` (QBE's releases page, the 1.2 and 1.3
tarballs and their extraction, Goose's implementation notes; fetched by
`curl`, counted, nothing in them run). Nothing built, no paid run, no
credential printed.
