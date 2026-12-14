# Panel 265: no code generator but the C emitter reads the IR, refused in Part 6 with the one falsifier the C route can show, and the claims that rested on a second backend withdrawn

**Resolution adopted: provisional — author ratification pending.** Full panel but one seat: the compiler-engineer, the
ffi-pragmatist, the spec-warden, the historian, and the completeness critic twice (on the briefs, `critic-briefs.md`,
then on the reports, `critic-reports.md`); the llm-ergonomist's blind reading **not convened**, since no route on the
table writes a token of `spec/heroes-spec.md` and the adopted one writes none (P1 below scores it), and its run is a paid
one the author has not authorised for this sitting. **`retro-record` in its first half**: on 2026-12-03, asked whether
taking M-qbe-backend out of the chain meant *not now* or *never*, the author answered **never**
(`docs/roadmap/scheduling.md`, the entry of 2026-12-03; `docs/roadmap/milestones/M-qbe-backend.md` § Retired); that is
not put to the author again. **Provisional in its second half**: the author ruled the row out of the chain and did not
rule where or how `docs/design.md` says so, which is what the sitting decided. Convened by the coordinator of the lane
`lane-chain` as step 8 of the plan the author approved that day. Briefs: `docs/panel/265-briefs/` (written that evening,
repaired on the critic's first reading, eleven findings, every one taken, and sent out at about 20:30); reports:
`docs/panel/265-reports/`; evidence: `265-reports/evidence.tar.xz` and `evidence.md`. Synthesis written by the
coordinator from 21:16 (`date`).

**The ground** is the tree at `9f181da26002bf6eeb660c31c7fb24fd9bd9228c`, the lane's first commit. **No duration below is
a measurement**: the machine was shared with the nine lanes of a batch, its load 49.65 by `uptime` at 18:51 and 6 to 8
during the synthesis, and every build ran under the second lock BIG BANG's session gave this lane.

## The proposal, as put to the seats

From `00-shared.md` § The proposal, verbatim: *The author's answer leaves design.md false in the passages above. The
sitting decides the text. **The first draft proposed one route** (item 15 struck and left for Part 6, a Part 6 row with
its falsifier, §1.11's point 1 restated, §3.2's QBE bullet corrected, the two citations repaired) **and the critic found
that route one of several and its diff incomplete**. So the proposal is put as its questions.* The five questions, each
with its options in the brief: **Q-A**, what would make the refusal wrong; **Q-B**, what becomes of §1.11 point 1's *the
internal IR stays clean and backend-agnostic*, *only redeemable by actually building a second backend*; **Q-C**, how
wide the refusal is and where it lives (seven options, from a Part 6 row refusing every second code generator to the
*unplaced* form of Part 7's item 12); **Q-D**, whether each neighbour (row 87's wasm, row 91's C compiler inside
`heroes` with cproc on QBE among its candidates, the tcc question, `zig cc`) is a second backend from the IR; **Q-E**,
what panel 019's mortgage, panel 107's prediction, decision 6, issue 938 and feature 813 become. The passages of
design.md at stake are the brief's table: `:623`, `:625-634`, `:700-701`, `:859`, `:866-875`, `:879-880`, `:884-888`,
`:893-894`, `:4265-4270` and `:4804-4805`.

## What the sitting found

- **Nobody objects to *never***: the ffi-pragmatist finds nothing a QBE backend would add that reaches a library C
  emission cannot; the spec-warden calls the removal a scheduling act that is the author's and already recorded; the
  compiler-engineer and the historian argue only the text. **And everybody who voted wants a falsifier written**: the
  spec-warden vetoes any text writing *never* with none (CL-005), the compiler-engineer vetoes a claim nothing checks, the
  ffi-pragmatist writes one, and the historian refuses the QBE bullet kept as it is. Option 7, *unplaced*, is refused by
  both seats that judged it, on its own text: *unplaced* means neither refused nor deferred (`docs/design.md:3728-3731`).
- **A refusal by property lets QBE through** (`critic-reports.md` § 6, R1). A route that generates the program's own
  code with QBE and compiles one clang thunk per crossing from the header clang checked satisfies the brief's option 3
  (*a code generator whose path leaves out clang's reading of the headers*) and the ffi-pragmatist's rewording (*code
  that crosses the C boundary generated from something other than the C clang checked*). Only a refusal of **a code
  generator that reads the IR and writes anything but C** (the compiler-engineer's) refuses it. The property stays the
  reason; it cannot be the scope.
- **A Part 6 row does not reach row 91's cproc if it names what it refuses** (`critic-reports.md` § 2). Part 6 already
  reads its rows by their stated subject: *Macros* is refused as *user code that expands into other code* while §1.11
  point 2 reaches C's macros through doors. A bare *QBE* would refuse cproc, which reads headers itself
  (`M-standalone-compiler.md:59`); a row whose subject is a generator **from this compiler's IR** does not. And the two
  homes differ in one fact nobody had put: CLAUDE.md § 13 names *Anything in design.md Part 6* as where not to go, and no
  pointer of the contract reaches §3.2, so a refusal there binds no session that has not read §3.2.
- **One falsifier can fire while the refusal stands**, the one the spec-warden and the compiler-engineer share: a
  program the compiler needs, or a robustness class (§1.12), that the emitted C cannot close or express and a generator
  from the IR can, its witness a program in `tests/golden/`. **The platform clause cannot fire today**: decision 820
  (closed 2026-09-03) refused cross-compilation, and whether a program crosses to another machine is row 92's question
  (`docs/roadmap/milestones/M-microcontroller-verdict.md:20-27`), which no brief and no seat had named. **The
  compiler-engineer's example of what C cannot express, a guaranteed tail call, runs in C**: two mutually recursive
  functions with `__attribute__((musttail))`, `clang -std=gnu11 -O0`, 100,000,000 calls on an 8,176 KB stack, exit 0, the
  calls compiled to branches (`p265-critic/tail/`).
- **The reason must name the runtime's header, not only the FFI's** (`critic-reports.md` § 6, R2):
  `runtime/heroes_runtime.h` holds 66 function-like macros, the emitter's source names 26 of them, and every one of the
  124 programs with no `extern` group among the first 400 committed emissions read writes at least one. 448 of the 1,455
  run programs have no `extern` line (1,007 have one), so a reason naming the FFI alone leaves a third of the run corpus
  outside it.
- **§1.11 point 1 cannot stay as written**, and its replacement must carry the closure fact. No module of
  `compiler/ir/` has a `use` line naming `compiler/emit/` (0 lines); the chain of `use` lines reaches four `emit/` modules,
  `key_pointer`, `synth`, `synth_places` and `worklist`, every path through `checker` (`critic-closure.py`: 428 modules,
  4 under `emit/`; with `checker` cut, 0), and the checker asks them for walks and not for C
  (`key_pointer.reaches_pointer` 6 times, `synth.field_types` 2, `synth.case_field_types` 1). `ir/verify.hero` justifies
  one of its invariants by the C emitter's labels; `ir/interp.hero` is the lowering of `f"..."`, not an interpreter; and
  the tree already holds a second implementation of the semantics, `tests/harness/gen_eval.hero` (panel 231's R1),
  which no brief named (the critic).
- **Seven sentences beside the question are false or stale**: `heroes cc` (§1.11 point 2) is no verb, `./heroes-next
  --help` listing 17 and §4.19 saying the shim's route is undecided since panel 036; QBE's *~12k lines of C* is **16,104
  lines in 37 files** in release 1.3 without its tests and tools (13,186 in 1.2; the critic, from the tarballs); *no
  DWARF* is false in part since 1.2, whose `dbgfile` and `dbgloc` directives give line tables through the assembler
  (the historian, from QBE's pages and source); QBE gained a Windows target, `amd64_win`, in 1.3; *no headers* is a
  property of the route from this IR, not of QBE, since cproc reads C over it; *`tcc` is not usable on Apple Silicon*
  is contradicted by TinyCC's own CI (`test-aarch64-osx` on `macos-15`, the historian) and by
  `M-standalone-compiler.md:46-50`; and `:634` and `:867` cite item 14 for what is item 15.
- **The web needs a wasm target, and the runtime does not reach it today.** The emitted C of `examples/nbody` and
  `examples/sqlite` compiled to `wasm32-wasi` objects with every assertion in it, and hand-made wrong bindings were
  refused there in clang's words (the ffi-pragmatist, `zig cc`); `runtime/runtime.c` reads **577 errors** for
  `wasm32-wasi` (the critic, `zig cc -fsyntax-only -ferror-limit=0`). So `:700-701` and `:4804-4805` say *backend* where
  *target* is meant, and the sentence that replaces them must not say the target is reached.
- **Panel 107's prediction, scored here** (by the coordinator, 2026-12-03, before this synthesis; § Earlier rulings).
- **Feature 813's home is M-homed-issues**: the compiler-engineer and the spec-warden agree with the lane's reading of
  2026-12-03 and against the re-check of 2026-11-08; the question is a slot's life in the C emitted today. The
  compiler-engineer's frame probe, reproduced by the critic, prices the obvious repair: two blocks each using a
  4,096-byte struct read **8,288 bytes of frame at `-O0` whether the locals are hoisted or declared per block** (4,160
  and 4,144 at `-O2`), so at `-O0` only the emitter reusing one C local for values whose lives do not overlap moves the
  frame. One shape, one clang: an indication.

## Verdicts

| seat | verdict on the adopted route | section | cost · delta | prediction | condition |
|---|---|---|---|---|---|
| compiler-engineer | **no veto**; its Q-C (a Part 6 row refusing a generator that reads the IR and writes anything but C, three things left open by name) is R1's scope; its Q-B, *weakened, naming its instrument*, met by R3's dated facts; its example of what C cannot express, the tail call, refuted by the critic's run and not used | design.md Part 6 `:3615-3624`; §1.11 | no compiler line; spec 0 tokens | P3; its second conditional (below) | veto on a claim kept with no instrument |
| ffi-pragmatist | **no veto on the decision**; its Part 6 home adopted; its scope by property not adopted (the hybrid), kept as the reason; its wasm finding adopted as *target*, its *reached today* refused by the critic's run of the runtime | §1.11 points 2 and 3; spec § 13 | none | P4 | veto on a reason saying a second backend *loses the header check*: R1's reason says the C checked is the C that runs, not that the check is lost |
| spec-warden | **approved its own route, §3.2 with the falsifier**, not this one; **its veto (no falsifier) lifted** by R1; its condition against *a Part 6 row naming QBE without first ruling on row 91's cproc* not met, since the row rules on cproc by name, *not refused*; objects to the home and to the width beyond QBE (§ Disagreements); its Q-B *withdrawn* adopted with the closure fact beside it, which its own refusal of the bare `use` sentence asked | Part 6 `:3615-3624` as CL-005 generalises it; §3.2; §1.6 | spec **14,517 → 14,517** real, measured, digest `1a478758226c55a1` | P1, P2 | objects if point 1 is kept on the verifier or an unbuilt interpreter (it is not) |
| historian (advisory) | **no veto**; its scope by property and its option 4 (a second emission of C left open): the second adopted inside R1, the first refused on the hybrid; its refusal of QBE by name alone adopted; its *decision 6 superseded in dated form* adopted (R6) | the historical appendix | none | P5 | its reading moves if a C emitter that refused a second backend later records a defect class or platform only a generator from its IR would have given it |

## The resolution adopted (provisional)

### R1. Part 6 takes a row: a code generator that reads this compiler's IR and writes anything but C

Its subject is what it refuses; its reason is the boundary's; its falsifier is the one that can fire; and it says what it
does not refuse, by name. Drafted for the table, to be landed by grep against the live file:

> | A code generator that reads this compiler's IR and writes anything but C (QBE's IL, LLVM's `.ll`, wasm, machine code) | **refused because the C clang checks against the headers is the C that runs, and a header's doors, macros and `inline` functions, the runtime's own `heroes_runtime.h` among them, are reached only by compiling C** (§1.11 points 2 and 3, spec § 13): a second generator would either transcribe what clang read, so that what runs is not what was checked, or compile a C unit beside itself for every crossing, which is this route with a second one to keep in step. QBE by the author's word of 2026-12-03, *never*, given when asked whether it meant *not now*; `.ll` and wasm from the IR by panel 265 in its own name. **What would make it wrong**: a robustness class (§1.12), or a program the compiler needs, that the emitted C cannot close or express, with the C-level remedies tried named in `docs/measurements/`, and that a code generator from the IR can; its witness is a program in `tests/golden/` that aborts wrongly, corrupts memory or cannot be built on the C route. The nearest candidates on the row's day, neither a witness, are a frame sized by a whole function's body (feature 813; panel 107's row, scored 2026-12-03, 2 of the compiler's 13,908 functions over 65,536 bytes of frame at `-O0`), and the guaranteed tail call, which C as clang reads it expresses (`musttail`, 100,000,000 calls at `-O0`). **A bound on the reason, not a falsifier**: a route that keeps clang reading every header and generates the code otherwise, every binding refused today still refused, makes this row a cost argument rather than a robustness one. **And a question it leaves to another row**: whether a program crosses to a machine its compiler does not run on is row 92's (decision 820 refused cross-compilation, 2026-09-03); if a crossing is admitted, a target no C compiler generates code for and another generator does is a second falsifier, and this row is read again. **This refuses a second code generator from the IR and nothing else**: not a C compiler below the emitter, whatever it is built on (clang, `zig cc`, GCC, TinyCC, cproc on QBE), which is §3.2's question and rows 91 and 92's, spec § 13 holding each to clang's reading of the header or to a spec change paid under §1.6; not a second emission of C from the IR for another C compiler, owed an instrument that its boundary's lines are the ones clang checked; not a consumer of the IR that writes no code (`compiler/cli/`'s questions to clang, `ir/verify.hero`, an interpreter, which would need a Principle 0 ticket of its own); and not the emitted C compiled to wasm by a C compiler, row 87's question, which needs the runtime ported first (577 errors for `wasm32-wasi` on 2026-12-03) (panel 265, 2026-12-03) |

**Prior art: none.** The row rests on the seats' runs and the critic's readings, not on a precedent the historian
sourced; Nelua's and Vala's refusals by property, which the historian offered for the scope, are what R1 does not adopt.

### R2. §3.2 says what is true of QBE, and points at the row

The QBE bullet (`:866-875`) is rewritten: rejected as primary at panel 001 **and as a second backend by the author on
2026-12-03**, pointing at R1's row; *the scheduled second backend now (Part 7 item 14)* struck; its size **16,104 lines
of C in 37 files in release 1.3** (2026-06-01), tests and tools left out, 13,186 in 1.2, counted by the critic from the
tarballs; its targets amd64 (Linux, macOS and, since 1.3, Windows), arm64 and riscv64; *no headers* said as a property
of **the route from this IR** (QBE's IL has no way to include a C header), with cproc named as the C front end over QBE
that reads headers itself; *no DWARF* corrected to *line tables through the `dbgfile` and `dbgloc` directives since
1.2, no DWARF for variables or types found on its pages* (read 2026-12-03); *readable in an evening*, which no page
settles, dropped; and the learning sentence restated as what is true: decision 6 kept the register-allocation lesson as
its second reason, the hand-written spikes left the tree on 2026-10-25, and where the lesson goes now is the author's
(CLAUDE.md § 4), asked with this sitting. *Reference implementations if that day comes* is struck; DoctorWkt's chapter 63
stays as what it is, a QBE backend written for teaching.

The **LLVM IR as text** bullet's *A possible future third backend* (`:880`) becomes *refused as a code generator from
the IR by Part 6's row (panel 265)*. The **wasm** bullet (`:884-888`) loses *interesting as a future backend* and its
relooper clause: a wasm generator from the IR is refused by the row, and the emitted C compiled to wasm by a C compiler
is a target and row 87's question; its *wasm cannot call native C libraries* stands. The closing paragraph's
*`tcc` is not usable on Apple Silicon* (`:893`) becomes what TinyCC's own CI and row 91's page say, with the sentence it
replaces quoted and dated beneath it; its `zig cc` clause names decision 820 and row 92.

**Prior art: none.** QBE's pages and TinyCC's CI are readings of the tools themselves, not a precedent adopted.

### R3. §1.11 point 1 is withdrawn, and what is true of the IR is written with its commands

Point 1 becomes: **no code generator but the C emitter reads the IR** (Part 6), followed by the sentence it replaces,
quoted and dated, with its history (*the claim was decision 6's first reason for scheduling QBE, and was withdrawn with
that backend on 2026-12-03*), and the facts measured that day with their instruments: no module of `compiler/ir/` has a
`use` line naming one of `compiler/emit/`; the chain of `use` lines reaches four, every path through the checker, which
asks them for walks of a type and not for C (`docs/panel/265-reports/critic-closure.py`); `ir/emissions.hero`'s rule,
*IR instructions, not C: the C backend is `compiler/emit/`*, is the discipline the IR keeps; `ir/verify.hero` justifies
one of its invariants by the C emitter's labels, so the IR's shape carries choices made for C that it does not state;
and what a compiled program means is checked against a second implementation of the semantics,
`tests/harness/gen_eval.hero` (panel 231's R1), over the generator's subset, and against every run golden's `.expected`.
It claims no agnosticism, so it owes no instrument the tree lacks (the compiler-engineer's veto, the spec-warden's
test); it says what the instruments that exist say. **Point 2**: *compiled by `heroes cc`* becomes the route §4.19 leaves
undecided (panel 036 deferred `heroes cc` and a `compile "shim.c"` clause), and *reachable directly* says why: clang
compiles the C that reaches them, which is R1's reason. **Point 3** stands: it is the boundary's living rule and spec
§ 13's. `:623`'s *wasm cannot call native C libraries at all* stands.

**Prior art: none.**

### R4. Part 2 and Part 9 say *target*, and do not say it is reached

`:700-701`, *Frontend needs a wasm backend*, and `:4804-4805`, *Frontend requires a wasm backend*, become *a wasm
target: the emitted C compiled to wasm by a C compiler*, which needs the runtime ported first (577 errors for
`wasm32-wasi` on 2026-12-03, panel 265) and reaches no native C library, so the founding premise breaks for a program
that binds one; whether and how is row 87's.

**Prior art: none.** The historian's reading that four of six C emitters reached the browser through a C or C++ compiler
targeting wasm is the ground of its prediction (P5), not of this wording, which rests on the two runs above.

### R5. Part 7 item 15 leaves the list for Part 6

Struck, its text kept under the strike as item 14's was at panel 141, with *Left this list for Part 6 at panel 265,
2026-12-03* (the author's *never*), *refused with its falsifier in the row*, `.ll` and wasm from the IR with it, and *the
number stays 15 because Part 7's numbers are cited*. Its *~500 lines from the same IR* is dated as the estimate it was,
beside the count of that day, `compiler/emit/` 47,404 lines in 191 files and `emit.hero` 435 more.

**Prior art: none.**

### R6. The earlier rulings

- **Decision 6** (closed 2026-08-03, *QBE becomes a scheduled second backend*) is **superseded by this sitting's
  decision issue**, which names it, and a comment on decision 6 says so with the date, as a closed issue is corrected.
- **Panel 019's mortgage** (`019:199-201`) **lapses by refusal**: its antecedent, a QBE backend consuming the slot form,
  will not exist; the decision, slots and no phi, stands on its own reasons (about 550 lines avoided, the emitter
  hoisting every local, the ergonomist's veto), and `git grep -i -w phi` over the IR prints one comment, a join slot as
  *what replaces a phi node*. A dated line is appended under its resolution.
- **Panel 107's row** (`107:300`), *at least one compiler function still exceeds 65,536 bytes of frame, so a 1,000-deep
  path through it exhausts 64 MB*, is **scored, not moved** (`/step`: a prediction is scored or `lapsed`, never renewed
  with a new milestone name): `clang -std=gnu11 -O0 -c -fstack-usage -I runtime seed/heroes.c` at `9f181da26`, in
  `p265-coordinator/` under the second lock, exit 0, 13,908 functions: **2 over 65,536 bytes** (`h_cliproduce_produce`
  117,904, `h_emitffi_explain` 95,632), **42 over 21,845** (the row's day read 1 and 14 of 2,913), 1,333 over 4,096. **The
  frame half held.** **Its consequence cannot be scored as written**: the compiler has run on a 256 MiB stack since
  `0650990ff` (2026-10-03, defect 169, panel 184's R5; `STACK_BYTES` in `compiler/main.hero`), not 64 MB, and neither
  function calls itself (their 3 and 1 call sites stand outside their bodies; a cycle through other functions is
  unread). The `.su` file and clang's output are in the evidence. A dated line is appended under panel 107's table.
- **Issue 938** closes with the commit that lands R2, its reading done.
- **Feature 813** stays on M-homed-issues, and a comment gives it the sitting's answer, the frame probe and the 42.
- **The milestone M-qbe-backend on GitHub** is the author's to close once 938 is closed, a write asked every time.

**Prior art: none.** The historian's Go 1.8 and Mercury readings show other projects recording an end in a release note;
superseding a decision by a decision issue is this project's own form.

## Not adopted

- **§3.2 as the home, QBE by name, no extension** (the spec-warden's route): the conservative resolution, below. It binds
  no session through CLAUDE.md § 13, and a name lets through a generator of another name.
- **A scope by property** (option 3, the ffi-pragmatist's rewording, the historian's): the hybrid passes it.
- **QBE by bare name in Part 6** (option 2): refuses cproc, which reads headers; refused by three seats.
- **Option 5 as worded**, §3.2 with no falsifier: the spec-warden's veto.
- **Option 7**, *unplaced*: false to *never*.
- **De-scheduled with no refusal written** (the critic's R4): it owes no falsifier because it refuses nothing, and it is
  the weakest guard against relitigation; listed, as the critic asked, and not adopted.
- **Point 1 kept on the verifier, or on an interpreter of the IR**: the verifier passes an IR shaped wholly for C; no
  interpreter exists and the compiler does not need one (a Principle 0 ticket of its own, which nobody filed).
- **Point 1 inverted**, *the IR is the C emitter's IR*: false of the module graph and of `ir/emissions.hero`'s rule, and
  a licence for the next C-shaped field (the compiler-engineer).
- **The platform clause as the row's falsifier**: decision 820 and row 92 first; R1 names it as the second falsifier if
  a crossing is admitted. **The sixth oracle as a falsifier**: refused by both seats who judged it, its witness needing
  the refused artifact built.
- **The compiler-engineer's move of `emit/key_pointer.hero` and the two `synth` walks into `check/`**, which would make
  the closure from the IR reach 0 `emit/` modules: a cleanup the compiler does not need, and the critic counts ten files
  touched and the two modules moving together. Its prediction is recorded below as conditional.

## Disagreements, stated plainly

- **Home.** The spec-warden wants §3.2 and refuses a Part 6 row, for CLAUDE.md § 13's reach into row 91 and for Part 6's
  preamble on locality; the compiler-engineer and the ffi-pragmatist want Part 6. The critic's checks decide it: a row
  whose subject is a generator from this IR does not reach cproc, Part 6's preamble says *most*, not *each*, and its
  line-coverage row is a tool's; and § 13's pointer is exactly what makes a refusal bind a session. The spec-warden did
  not veto the home, and its objection stands here for the author.
- **Width.** The spec-warden: QBE only, *a refusal of every second code generator ... wider than the author's word and
  costed by nobody here*. The other three seats: wider. Adopted wider, and **said in two parts**, QBE by the author's
  word and `.ll` and wasm from the IR by this sitting in its own name, so the author can narrow it; the cost the
  spec-warden asks for is that no route on the table builds one and the row lists what stays open.
- **Scope.** The ffi-pragmatist and the historian refuse by property; the compiler-engineer by subject. The critic's
  hybrid decides for the subject.
- **Point 1.** Withdrawn (the spec-warden), weakened with its instrument (the compiler-engineer), restated or kept on an
  interpreter with Pascal-P's warning (the historian). R3 withdraws the claim and writes the measured facts beside it,
  which is the spec-warden's adoption under the compiler-engineer's condition.
- **Panel 107.** The compiler-engineer would score it in M-homed-issues; the spec-warden now. The rule is the
  spec-warden's, and the coordinator scored it.
- **The web.** The ffi-pragmatist's *a wasm target, which the C emitter and clang reach today*: the reach is refuted for
  the runtime by the critic's run, and R4 says target without it.

## What a veto would compel

The spec-warden's veto compels a falsifier in the text, which R1 writes; its condition on cproc is met by the row naming
cproc as not refused. The compiler-engineer's veto compels point 1 withdrawn or held by an instrument, which R3 does. The
ffi-pragmatist's veto compels a reason that does not say the header check is lost, which R1's does not. No seat vetoes
R1 to R6.

## The conservative resolution

**The spec-warden's route**: §3.2's QBE bullet rewritten as *rejected as primary (panel 001) and as a second backend (the
author, 2026-12-03)*, its reasons, the same falsifier; QBE by name, *as a backend of this compiler from its IR*; item 15
struck with a *Left this list* line pointing at §3.2; `.ll` and wasm left as §3.2's *rejected as primary* entries with
their *future* clauses struck; no Part 6 row. It refuses QBE alone, and no pointer of the contract reaches it; it is
what the author can choose instead of R1.

## Found beside, for the coordinator

- **`git grep -E` does not read `\b` on this machine** (git 2.56.1): the ffi-pragmatist's negative search for platforms
  printed 0 where `-w` finds 7 files (the critic, with a positive control). No instrument of the tree uses `\b` in a `git
  grep -E` (`git grep -n -E 'git grep[^|]*-E[^|]*\\b' -- tests .claude compiler`, 0 lines); a record that does deserves
  the same suspicion.
- **Files this sitting left outside the repository's root**, against the author's rule, every one the author's to
  delete: 1,507 files in `~/.cache/zig` newer than `p265-ffi-pragmatist/probe/nbody.c` (the ffi-pragmatist's first six
  `zig cc` runs, before it pointed zig's caches inside the root; to be removed by that `-newer` list, never the folder);
  the copy of Terei and Chakravarty's paper WebFetch saved for the historian, under `~/.claude/projects/`; and eight files
  in the session's temporary folder (six of the critic's first pass, two of the coordinator's issue listings).
- **The book's plan** names a chapter *Killing QBE* (`docs/records/book/README.md:77`): the author's, who keeps the book.
- **The checker asks `emit/key_pointer.hero` for spec § 11's thread rule** (`gate.hero:20-21` labels the hash refusal
  beside it `unsupported_kind`): a language rule answered by a module of the emitter, which is the edge R3's closure fact
  reads.

## What is open and unrun

- **The author's reason for *never*** is recorded nowhere (`docs/roadmap/scheduling.md:561-586`, `M-qbe-backend.md`
  § Retired): the seats wrote five between them. R1's reason is the boundary's; a falsifier is a statement about a
  reason, so the decision issue asks the author for one line.
- **The register-allocation lesson's home**, the author's (CLAUDE.md § 4), asked with the decision issue.
- Whether GCC-compiled emitted C keeps the parameter check (row 92's page reads 6 `-Wunknown-pragmas` under GCC 15.2);
  whether LLVM's `.ll` takes a decimal `double` only when exact; whether one text for TinyCC needs the header check moved
  out of the unit; whether Apple's assembler builds `.debug_line` from QBE's `.loc`. None bears on R1 to R6.

## Predictions to score

- **P1** (spec-warden): the commit that lands R1 to R5 changes `spec/heroes-spec.md` by zero bytes, and `heroes measure`
  reads `real 14517`, digest `1a478758226c55a1`. Scored at that commit. **Scored 2026-12-04 at
  `fa301b7ce`: HELD.** `git diff --stat 9f181da26 -- spec/heroes-spec.md` printed nothing, and
  `heroes measure spec/heroes-spec.md` read `real 14517` with no stale pin, the pin's digest
  `1a478758226c55a1` (`compiler/measure/pinned.hero:64`).
- **P2** (spec-warden): no issue meeting R1's falsifier is filed before the `v1.0.0` tag. Scored then, by `issues.hero
  -- open` and the closed list, searching for `panel 265`.
- **P3** (compiler-engineer): at feature 813's outcome, a repair that only declares the emitter's temporaries inside the
  block that uses them moves `h_synexpr_compared`'s `-O0` frame (`-fstack-usage` over `examples/interpreter`'s C) by at
  most 16 bytes and the `-O0` recursion ceiling of 323 by 0 levels; falsified if per-block declarations alone move that
  frame by more than 16 bytes. Scored at 813's closing, in M-homed-issues.
- **P4** (ffi-pragmatist): any route that generates `examples/curl`'s machine code without a C compiler cannot link
  `net_set_url`, which exists only as clang-compiled code in the program's own object (`nm` prints `t _net_set_url`) and
  which libcurl's stub does not export. Scored by `nm` on the first object such a route writes; while R1 stands none is
  built, so it is scored the day the row is reopened, and lapses at the `v1.0.0` tag if it is not.
- **P5** (historian): if a route by which a Heroes program runs in a browser lands by 2027-12-03, it compiles the emitted
  C with a C compiler that targets wasm, and is not a wasm code generator from the IR. Scored on 2027-12-03 from row 87's
  page, `ROADMAP.md` and design.md; void if no browser route has landed.
- **Conditional, not registered** (compiler-engineer): moving `emit/key_pointer.hero` and the two `synth` walks into
  `check/` at most 150 changed lines makes `critic-closure.py` print `emit/ modules reached 0`. Nobody is asked to make
  the move; it lapses at the `v1.0.0` tag if nobody does.

## The blind reading

Not convened: no route writes a token of the specification, the adopted one included (P1). Nothing is offered.

## Author's verdict

**Pending.** The decision issue opened with this sitting is titled `Panel 265:`,
https://github.com/heroes-lang/heroes/issues/3065, filed 2026-12-03 at 21:22 (GitHub's `createdAt`, 20:22:31Z) on the milestone M-homed-issues, with
the two questions of § What is open and unrun put to the author, each with its recommendation.

**Read by the author, 2026-12-04 at about 20:51** (the coordinator's question 8, put in BIG BANG's session, which inherited this sitting's aftermath from ROAD that afternoon; the author's answer *8a*, meant as: *R1 as written, and the lesson in `docs/learn/`*). (a) The author gives no reason for *never* beyond the boundary's: R1 stands as written, its falsifier the one the sitting stated. (b) The register-allocation lesson QBE would have taught is a question of `docs/learn/`, on reading `clang -S` of the emitted C, not a backend: `docs/learn/2026-12/04/2026-12-04-2055-reading-clang-s-for-what-the-registers-hold.md`. A reading, not by delegation. Decision 3065 closes on this commit.

**Ratified by the author's reading, 2026-12-06 at about 03:24** (in BIG BANG's session, after the coordinator listed decisions 3065, 3066 and 3072 as the open ones; the author's words, meant as: *I ratify everything*). A reading, not by delegation. The reading of 2026-12-04 (*8a*) had taken R1 as written and said decision 3065 closed on `39f4a1adf`; the issue was not closed then, and is closed now, on the commit that carries this paragraph. R1 to R6 stand as adopted, the provisional mark lifted from design.md's Part 6 row and Part 7 item 15 and from M-qbe-backend's page.

## Scored at M-homed-issues' close, read 2026-12-14

- **P3, the compiler-engineer** (a repair declaring the emitter's temporaries inside the block that
  uses them moves `h_synexpr_compared`'s `-O0` frame by at most 16 bytes, scored at feature 813's
  closing): **lapsed**, its antecedent never met. Feature 813 closed 2026-12-09 out of scope by
  decision 3166 (`7725d0abe`), which closed panel 182's route (g), the per-block scoping this
  prediction was about, with its return condition; no per-block repair was built. 813's closing
  text says so (*"Panel 265's P3, scored at this item's closing, stands unscored: its condition, a
  per-block repair, never happened"*) and adds that the item comes back if route (g)'s or the
  coalescing route's return condition is met: a condition, not a milestone, so the prediction is not
  renewed by it. This sitting wrote no spec byte and no ledger row names it, so nothing returns to a
  decision.
- **P1, the spec-warden**, and **panel 107's frame row** were scored before this close (above, and
  `107`'s *The frame row, scored 2026-12-03*). Nothing more is owed here.
