# Panel 265, compiler-engineer

Written as it went, 2026-12-03, in `.claude/worktrees/lane-chain` at
`9f181da26002bf6eeb660c31c7fb24fd9bd9228c` (`git log -1 --format=%H`). Every
command was run from that tree's root. Nothing of the compiler was built and no
`heroes` binary was run. One probe compiled two hand-written C files of nine
lines each with the system clang, in
`.claude/worktrees/p265-compiler-engineer/su/` (Q-E below). My scripts are in
`.claude/worktrees/p265-compiler-engineer/`.

## Q-B, the claim: what is true of the IR today

### 1. The `use` chain: the checker reaches the emitter, and the IR comes after the checker

`python3 -I docs/panel/265-reports/critic-closure.py .` prints *modules in
closure 428, emit/ modules reached 4* and the four chains, each entering
through `ir/dominators -> checker -> check/crossing`. I read the script before
trusting it. It resolves `use x/y` to `compiler/x/y.hero` and reports 0
unresolved targets. Its `dir-only` mode starts from the 36 modules without
`ir.hero` and prints the same. My own script
(`p265-compiler-engineer/closure2.py`: the same breadth-first walk, plus counts
by directory, start nodes and skipped nodes) agrees, and adds three readings:

| start | skipped | closure | `emit/` reached |
|---|---|---|---|
| `ir/*`, `ir` | none | 428 | 4 |
| `checker` | none | 391 | **4, the same four** |
| `ir/*`, `ir` | `checker` | 327 | **0** |
| `ir/*`, `ir` | `emit/key_pointer`, `emit/synth` | 424 | **0** |

The `emit/` modules the IR reaches are all reached through the checker, and
the checker reaches them by itself. The IR asks the emitter nothing. The edges
belong to the checker, and the IR sits after the checker in the pipeline:
12 of the 36 IR modules have the line `use checker`
(`git ls-files 'compiler/ir/*.hero' | xargs grep -lxF 'use checker'`), and 0
have a `use` line naming `emit` (`... | xargs grep -hE '^use .*emit' | wc -l`).

**What the checker is asked.** `git grep -n -o 'synth\.[a-z_]*' -- compiler/check/`
prints three calls, each to `synth.field_types` or `synth.case_field_types`
(`compiler/emit/synth.hero:196-231`). Both walk the type table for a record's
or a case's written field types, and neither writes or reads any C. The other
asks are of `key_pointer.reaches_pointer`
(`compiler/emit/key_pointer.hero`, 72 lines by `wc -l`), from
`check/crossing.hero:56`, `check/thread_ops.hero:220`,
`check/generic_calls.hero:221` and `check/generic_needs.hero:191,197,232`
(`git grep -n 'key_pointer\.' -- 'compiler/*.hero'`). That function walks the
type table to see whether a type reaches a `ptr` or a `cstr`. In the checker it
enforces spec line 393 (§ 11): *a `ptr` or a `cstr`, or a value holding one,
never crosses* a thread. That is a rule of the language, and its reason is that
the address belongs to C, not that C cannot express a hash.

**Is `key_pointer`'s header a language refusal grounded in the C backend?**
Partly, and the header misdescribes what the checker uses it for. The words
*"a key reaching an address has no hash this backend can write"* describe the
**other** caller, `emit/gate.hero:323`, the `unsupported_kind` gate. That
gate's own header (`emit/gate.hero:1`, *what this backend cannot emit yet*, and
`:20-21`) says *the program is fine and this compiler is unfinished*. Its
comment at `:300-310` says `ptr` and `cstr` *have no descriptor (the runtime ships no row for an
address the program does not own — a refusal, not a feature)*. So:

- the map-key and container-element refusals of `ptr`, `cstr` and anything
  reaching them are **backend capability refusals**, labelled as such
  (`unsupported_kind`). They rest on the runtime's descriptor table, not on
  the spec. I searched the spec for `ptr` on lines naming `map`, `key` or
  `hash` (`grep -n 'ptr' spec/heroes-spec.md`, 9 lines, read). The only
  map-key refusals it states are a handle's (`:461`) and a `partial` record's
  (`:455-457`), not a plain `ptr`'s.
- the checker's use is a **language** rule (spec `:393`) that borrows a type
  walk which happens to be filed under `emit/`.

So this is a misfiled helper, not the IR or the checker depending on C. The
simulated move confirms it: with those two modules out of `emit/`, the IR's
closure reaches no `emit/` module. That move is `reaches_pointer` (72 lines)
and the two walks (about 36 lines of `synth.hero`) into `check/`. **This is an
inference from the simulation; the move was not made.** Another edge,
`check/lock_copies -> emit/lock_screen`, is outside the IR's closure
(`closure2.py` prints *emit/lock_screen not reached*). `check/lock_copies` is
used only by `cli/rounds.hero`
(`git grep -l -E '^use check/lock_copies$'`), and its question really is C's:
*a record C forbids to copy, decided by clang from the header*
(`emit/lock_screen.hero:1-3`).

**The closure also reaches `cli/` (16 modules) and `fetch/` (22)** with the
checker cut: `cli/strings <- ir/print`, and
`fetch/leftover <- module/packages <- module/offered_modules <- parse <- ir/dominators`.
Neither is a backend, but a check of the `layout/lex` shape written as
*no chain from `ir/` reaches `emit/`* would pass while the IR still reaches the
driver's directory. A check meant to hold the IR clean of everything after it
would have to name `cli/` too, and it would be red there.

### 2. What in the IR is shaped by C

Read, not only counted. Starting lists: the 23 lines naming clang in 13 files
(`git ls-files 'compiler/ir/*.hero' | xargs grep -nF clang`, all 23 read in
context), the four `compiler/ir.hero` lines the brief names, and the headers of
`ir/values`, `ir/exits`, `ir/emissions`, `ir/questions`, `ir/layout`,
`ir/uses`, `ir/place_store` and `ir/verify`.

**Comments that explain why, with an invariant that holds for any target:**

- `ir/values.hero:5-12`: dominance (a value is defined on every path that
  reads it) is justified by C. Every temporary is hoisted and uninitialised,
  so a bad read is a clang `-Wuninitialized` mapped onto the author's line.
  The invariant is the one any SSA-like target needs.
- `ir/verify.hero:9-12`: one terminator per block *because the C emits one
  goto+label per block*. Every code generator needs that invariant too.
- `ir/exits.hero:1-14`: the one-exit pass. The growth it cures was *in its IR
  and in its C* (481,201 releases for 402 returns), and clang on Windows only
  made it visible.
- `compiler/ir.hero:79` (*a C function pointer in a temporary*) and `:113`
  (*the C it becomes is a `_Noreturn` call*) describe the emitter's output,
  and the IR's type carries no C.
- `ir/emissions.hero:5`: *IR instructions, not C: the C backend is
  `compiler/emit/`*. The IR's own modules state the separation as their rule.

**Decisions the IR makes because the emitter writes C** (data the IR carries,
or omits, for C):

- `ir/build.hero:136-140` and `ir/emissions.hero:107-110`: a call returning
  `()` has **no destination**, because *`dst = call print(x)` is a hard clang
  error*. The motive is C, but the shape suits any target (a void call has no
  result in QBE or LLVM either).
- `ir/containers.hero:42-49`: the slot's `mutable` flag *rides along* only so
  the emitter can pick `(void *)` or `(const void *)` and clang can refuse a C
  write into an `=` binding. The fact is the program's, carried for clang's
  benefit.
- `compiler/ir.hero:86-93`: `record_shape.given` records which member of each
  **C union** a group record was built through (spec § 13). This is the FFI's
  vocabulary inside the IR. Any backend keeping C's ABI would need it.
- `compiler/ir.hero:135-142`: a float literal is carried as its **spelled
  text**, *the bootstrap parses f64 only to reprint it into C*. This one is C's
  alone. A target wanting a binary or hexadecimal double (LLVM's `.ll` takes
  decimal only when it is exact; that is from memory, not run) would have to
  parse it.
- **Slots and no phi** (panel 019, point 2): mutable locals are memory slots,
  as in a front end's `alloca` form, and the C emitter maps a slot to a local.
  QBE's non-SSA path and LLVM's `alloca` plus `mem2reg` both accept that form,
  so this is not C's alone.
- **Function-wide slots, no scopes.** The IR gives a slot no lifetime or
  lexical extent. The emitter's hoist of every local to the prologue
  (`.claude/rules/generated-c.md`, *all locals hoisted to the prologue*)
  follows from that and from C's `goto`. That is the matter of feature 813,
  below.

**What is in neither list:** `ir/layout.hero` is *where a field lives* as an
**index** (§4.2, §4.9), not a C layout. The C layouts asked of clang live in
`cli/layout.hero` and `emit/layout_*`. `ir/interp.hero` (79 lines) lowers
`f"..."` string interpolation and **is not an interpreter of the IR**; a judge
reading the file list could take it for one.

**Verdict on what is shaped by C:** the IR's operations and invariants carry
no C, by the IR's own stated rule. Its data carries three C-shaped facts (the
union member, the const-ness flag kept for C's cast, the float's spelling). Its
**absence** of slot lifetimes, together with the emitter's hoist, sets every
frame's size. None of that makes the IR *the C emitter's IR*, the brief's
inverted option. That option would be false of `ir/emissions.hero:5` and of
the `use` graph above.

### 3. The IR's second consumer, `cli/`

`git grep -l -E '^use ir(/|$)' -- 'compiler/*.hero'`, files by directory:
`emit` 98, `ir` 34, `cli` 14, `check` 1, top 1 (`emit.hero`). In lines it is
196, 138, 29, 1 and 7; the critic's figures are files. Outside the driver
(`cli/compile.hero`, which runs lower, mono, own, place_store and verify, and
`cli/build_stops.hero`, the `--dump-ir` stop), the `cli/` modules that read the
IR are, by their own headers: `layout`, `pointee`, `pointee_wants`, `probing`,
`switch_ask`, `value_ask`, `value_beside`, `value_fetched`, `const_elements`,
`own_names`, `locks`. **Every one of them puts a question to clang about a
header** (design.md §4.19, spec § 13). They read `ir/containers` and
`ir/lower` to learn which group records and externs the program actually
uses, then compile probe units.

So the IR already has **a consumer that is not the code generator**: the
header check, partly driven from the IR and answered by clang. This matters
for Q-A. The header check is **not wholly inside the emitted C**, so "keep
clang's reading of the headers and generate the code some other way" is a
reorganisation of what exists. It is not a fiction. But it is **not wholly
outside the C either**: `__builtin_classify_type` stands in 11 `emit/` files,
every one an FFI or layout file
(`grep -rlE '__builtin_classify_type' compiler/emit`, listed). The program's
own unit carries the `_Static_assert`s and `__builtin_types_compatible_p`
checks against its headers, and `cli/value_ask.hero:1-3` runs *the program's
own unit* in trap mode. A non-C code generator would have to move every one of
those into a clang-only check unit.

### 4. The instruments the options name

| instrument | what it would prove | cost | what still passes with the IR wrong |
|---|---|---|---|
| a `use`-chain check, *no chain from `ir/` reaches `emit/`* | the IR's modules link without the emitter | a table and a walk in `tests/harness/layout_top.hero`'s shape, tens of lines; **red today** (4 modules), green after moving about 108 lines (above; inference) | everything semantic. It is about the module graph, not about meaning, and a C-shaped field such as the float's text passes it |
| `compiler/ir/verify.hero` (652 lines, 9 `test` blocks) | well-formedness: terminators, preds, copy-out on every exit, dominance, return types, no callee missing after mono | exists; runs three times in every build, after lowering, mono and ownership (`cli/compile.hero:201`, `:216`, `:222`) | **any wrong meaning that is well-formed**: `add` lowered as `sub`, a wrong field index, a missing `decref` that leaves the program well-formed. It is GHC's Lint (its header says so), a type and shape check |
| an interpreter of the printed IR (`--dump-ir`), run against the binary | that the IR alone, without the emitter's knowledge, defines what a program prints | not built; see the estimate below | **every lowering defect**: the interpreter and the binary read the **same** IR, so a wrong lowering is wrong in both and they agree |

The last row has a consequence the brief's option list does not state. **A
second backend from the same IR shares that blind spot.** Two backends
consuming one IR agree on every lowering defect. What M-generated-programs'
*sixth oracle* (*the same generated program through two backends*) would have
found is the class **below** the IR: the emitter, the runtime, clang. An IR
interpreter finds that class too, so on what it detects it is a real
replacement for the lost oracle and not a lesser one. The lowering is judged
today by the `run` goldens' `.expected` files, which come from the contract
(`git ls-files 'tests/golden/run/*.hero' | wc -l`, 1,455 programs) and not
from a second implementation.

**What the interpreter would cost, an estimate and not a measurement:** the
IR has 22 operation kinds, 6 terminators and 16 binary operators
(`awk` over `compiler/ir.hero`'s `OpKind`, `Term`, `BinaryOp`), and
`compiler/inventory.hero` holds 45 `Builtin(` rows. A reader of the printed
form would be about the printer's size (`ir/print.hero`, 605 lines). The
evaluator of operations and terminators would be smaller than `ir/verify.hero`.
The built-ins (strings, maps, `sort`, threads, mailboxes, files) are a second
implementation of the runtime's semantics, and that, not the IR, is where the
cost lies. Programs with an `extern` are outside it, since an interpreter
written in Heroes cannot call a C function chosen at run time. There are 29 IR
goldens (`git ls-files 'tests/golden/ir/*.expected' | wc -l`), and their
printed form shows `incref`/`decref` explicitly (read:
`tests/golden/ir/adversarial-continue-steps.expected`), so ownership would be
interpreted rather than inferred.

### Q-B verdict

- **Adopt: weakened to a sentence an instrument in this tree holds, naming the
  instrument.** For example: *the IR is what the code generator reads and
  nothing it decides is the IR's; `compiler/ir/` reaches `emit/` only through
  the checker, and `ir/verify.hero` holds its well-formedness*, once the 108
  lines have moved and the check exists. Until that move, the true sentence is
  narrower: *no module of `compiler/ir/` names the emitter*.
- **Acceptable, more expensive:** kept and redeemed by the IR interpreter, which
  also gives back the differential oracle. A Principle 0 ticket is owed, since
  the compiler does not need it.
- **Refuse:** kept as written (*"backend-agnostic"*) with no instrument. With
  no second backend ever, the sentence has no way to be redeemed, and design.md
  would claim a property nothing checks; my veto covers exactly that. **Refuse
  also:** *inverted*. "The IR is the C emitter's IR" is false of the module
  graph and of `ir/emissions.hero:5`'s stated rule, and it would license the
  next C-shaped field.
- *Withdrawn* (the sentence deleted, nothing put in its place) is sound and
  loses information. *The whole passage marked as history* is sound for points
  1 and 2's history. Point 3 (`:642-644`, the header check) is a living rule
  and the spec's (§ 13, `:413-414`), so it must not be marked as history.

## Q-A, the falsifier, from the compiler's side

Part 6 asks each row to name *the program or the compiler fact that would make
it wrong*, with the program going in `tests/golden/` and the measurement in
`docs/measurements/` (`docs/design.md:3615-3625`). The candidates, one at a
time:

1. **A needed program that cannot run for want of a C compiler on its
   target.** Checkable, as a **platform fact** and not as a golden program: a
   leg of `.github/workflows/ci.yml` (today four, every one with clang) or a
   row of `.claude/rules/platforms.md`. The row must state two compiler facts
   so the falsifier is not misread. (a) The compiler itself is C:
   `seed/heroes.c` is 383,918 lines (`wc -l`), and `CLAUDE.md` § Commands
   builds it with clang alone. A platform with no C compiler therefore cannot
   build `heroes` from the seed, whatever the backend, and could only be
   reached by cross-compiling. (b) QBE writes assembly, so a QBE path still
   needs an assembler and a linker. The precise falsifier is *a platform among
   the CI's legs, or one a needed program must run on, that has an assembler
   and a linker but no C compiler*. Strong, checkable, and not met today.
2. **A defect class only two implementations of one program find** (the sixth
   oracle). **Not a falsifier of this refusal; it falsifies "no differential
   oracle"**, which is a different claim. Two backends from one IR share every
   lowering defect (Q-B § 4), so what they find is the class **below** the IR,
   which an IR interpreter finds too. Checkable as a measurement: the defects
   whose cause was in `compiler/emit/` or `runtime/` and that no oracle found
   before a person or the CI did, counted from the issues' `area:emit` and
   `area:runtime` labels. Unrun here. **This is the candidate most likely to
   be mistaken for a falsifier.**
3. **A route that keeps clang's reading of the headers and generates the code
   some other way.** Checkable as a **fact of `compiler/`**: it holds exactly
   when no header assertion stands in a program's own code unit. Today 11
   `emit/` files write `__builtin_classify_type` into the unit, all of them
   FFI or layout files, and `cli/value_ask.hero` runs the program's own unit
   (Q-B § 3), so the route does not exist. It is a reorganisation and not a
   fiction, though, because `cli/` already asks most of its header questions
   from the IR. This candidate **removes the reason and not the conclusion**.
   A row whose only reason is *no headers* is refuted the day that
   reorganisation lands. So the row must give more than one reason, and the
   others are compiler facts a command reads. `#line` stands 193 times in
   `compiler/emit/` (the brief's count) and is the debugger's only map;
   `--sanitize` is clang's ASan and UBSan, and LeakSanitizer judges every
   program with an `extern` (`.claude/rules/platforms.md` § Linux), which is
   CLAUDE.md § Precedence rank 3; and the seed, the compiler's own C, keeps
   the C emitter alive for ever, so any second code generator is
   **additional** and never a replacement.
4. **A platform with another code generator and no clang.** This is
   candidate 1 seen from the other side, and checkable the same way (a CI
   leg). If that platform has **another C compiler** (gcc, tcc), it falsifies
   nothing: that is the same C through another compiler, and the CI already
   compiles the seed with gcc on Linux and requires byte-identical emission
   (`.github/workflows/ci.yml:1052-1070`, *"The seed compiled by gcc emits
   the C the seed compiled by clang emits"*).

**One the tree adds: a needed program that C cannot express.** Examples are a
guaranteed tail call, or a frame that C cannot size or place, where the
compiler (closure list) or a measured Part 11 effect needs it. It is checkable
as a `tests/golden/run/` case that fails at every optimisation level on the
four legs, with its measurement in `docs/measurements/`. The tree's evidence so
far runs against it: when frames grew too large, the C emitter took the values
off the frame itself (`compiler/emit/large_value.hero:1-28`, panel 233, *a
room off the frame ... a stack of its own on each thread*). Frame control has
been available inside C emission.

**What would NOT make the refusal wrong, and might be mistaken for it:**
gcc, tcc, `zig cc` or cproc compiling the emitted C (a C compiler **below**
the emitter); clang compiling the emitted C to wasm32 (same C, same header
reading, another target); the compiler itself compiled to wasm
(M-online-compiler's browser engine, which emits C as always); an IR
interpreter or any other consumer of the IR that generates no code (`cli/`
already is one); a dialect of the C emission for another C compiler (Q-D
below); compile speed (CLAUDE.md § 13: performance is not a justification); and
the learning value of register allocation, which is the author's objective and
not a compiler fact.

## Q-D, the neighbours: is each a second backend from the IR?

The line the text should draw, from the emitter: **a backend reads the IR and
writes code. A C compiler reads C.** Which C compiler compiles the emitted C,
and what that compiler is built on, is not a backend of this IR.

- **M-online-compiler, row 87.** Its page weighs `seed/heroes.c` compiled to
  wasm (`docs/roadmap/milestones/M-online-compiler.md:40-46`). The compiler
  runs in the browser and **still emits C**; running the visitor's program
  needs clang hosted in wasm. **Not a backend.** The text must refuse *wasm
  as a code generator from the IR*, and never the bare word *wasm*, or it
  reaches this row.
- **M-standalone-compiler, row 91.** TinyCC, cproc, xcc, c2m, and clang with
  lld inside the binary (`M-standalone-compiler.md:42-75`). Each one reads C,
  so **none is a backend of this IR**. cproc is a C front end over QBE: **QBE
  below a C compiler is not QBE below this IR**, and the text keeps them apart
  only if it refuses by what is read (*a code generator that reads the IR*)
  rather than by the tool's name. A row naming *QBE* refuses part of row 91 by
  accident.
- **The tcc route** (`M-latency-ceiling.md:41`). **Today it is a second
  emission of C from the IR, not the same C through another compiler.** The
  reason is in the emitter. The arithmetic is spelled `__builtin_*_overflow`
  inline at two sites of `compiler/emit/operator.hero` (`:55`, `:116`). That
  half could become the same C again by moving the spelling into the runtime
  header, one text for two compilers; that is an inference, unrun. The
  **header check** is `__builtin_classify_type` in 11 FFI files, plus
  `_Static_assert` and `__builtin_types_compatible_p`, inside the program's
  unit, and `M-standalone-compiler.md:50-56` reads that TinyCC answers none
  of it. A tcc build therefore needs a unit **without** the header check,
  with clang still running that check apart. That is a variant emission and
  the same reorganisation Q-A's candidate 3 needs. The text must leave *a
  second emission of C from the IR* open in so many words (the brief's option
  4), or the plain words *a second backend from the IR* refuse the tcc route.
- **`zig cc`** (`docs/design.md:894`). It is clang inside another binary: the
  same C, the same front end, the same header reading. **Not a backend**,
  under every option.

## Q-E, the earlier rulings that are mine

### Panel 019's mortgage (`019:199-201`)

**Lapsed, not discharged and not reopened.** The decision's reasons are in
the sitting: about 550 lines avoided (`019:55-58`), the emitter hoisting every
local anyway, and the ergonomist's veto against phi or block arguments. None of
them was QBE. The mortgage was a promise that a QBE backend would consume the
slot form without SSA construction, and its antecedent is withdrawn for ever.
That is the shape panel 107's synthesis gave the ffi row whose antecedent never
happened: *not scored and, under §1.6, not renewed* (`107:322-323`). The first
half of the historian's row (`019:277`), no phi or SSA construction to reach
the fixpoint, **holds** as far as a grep can show:
`git grep -n -i -w phi -- compiler/ir.hero 'compiler/ir/*.hero'` prints one
line, a comment at `ir/flatten.hero:253` saying a join slot is *what replaces a
phi node*. The record should say *lapsed by withdrawal, 2026-12-03, the
decision standing on its own reasons*, appended under 019's resolution.

### Panel 107's prediction (`107:300`)

*At least one compiler function still exceeds 65,536 bytes of frame.*
**Unscored and unrun here.** Its instrument is `-fstack-usage` over the
compiler's C, which is a compile of the seed's 383,918 lines, a build of my
own that this brief does not grant. I found no later count: `find` for `*.su`
under the repository printed nothing, and the panels and measurements naming
`fstack-usage` hold no whole-compiler reading (`git grep -l -F fstack-usage -- . | wc -l`,
25 files; the five also naming `65,536` read, none a whole-compiler count). **Its question never belonged to
QBE.** It is about the frames the C emitter writes, and it was put at
M-qbe-backend's close only because feature 813 lived there. **Score it where
813 is decided, in M-homed-issues**: one compile, under the lock, of the stage
2 C at the build's own `flags()`,
`lockf -k .../rebel-scratch/locks/stage2-b clang -std=gnu11 -O0 -c -fstack-usage -I runtime <copy>/seed/heroes.c -o <copy>/heroes.o`,
then a count of the `.su` lines over 65,536. Since the prediction,
panel 233's `emit/large_value.hero` moved every value over `LARGE` off the
frame, so a falsification is plausible. That is an inference.

### Feature 813: which home is right

**The lane's answer of 2026-12-03 is right, and the comment of 2026-11-08 is
wrong.** The question needs no second backend, and the reason is in the IR.
Temporaries are single-assignment (`ir/values.hero:1`, *assigned once*). A
temporary read only in its own block, or a slot whose live range is
computable over the IR's control-flow graph (`ir/dominators.hero` exists), can
be given a narrower life by **the C emitter alone**. So it is a matter for a
repair batch that touches emission, with no ruling needed unless the hoist rule
in `.claude/rules/generated-c.md` changes.

**One finding prices the obvious repair, and it is not the repair the item
names.** Two nine-line C files, a function with two blocks each using a
4,096-byte struct, compiled by this Mac's clang (`clang --version`: Apple
clang 21.0.0, clang-2100.4.1.1) with `-std=gnu11 -c -fstack-usage`:

| | hoisted to the top | declared inside each block |
|---|---|---|
| `-O0` | 8,288 bytes | **8,288 bytes** |
| `-O2` | 4,160 bytes | 4,144 bytes |

(`.claude/worktrees/p265-compiler-engineer/su/*.su`, read with `cat`.)
**Declaring locals per block in the C moved the `-O0` frame by 0 bytes in
this shape**, and at `-O2` clang already overlapped the hoisted pair. One
shape, one clang, one platform: an indication and not a law. If it holds,
813's stated question, *a temporary live inside one basic block does not need a
slot for the whole function*, is answered at `-O0` only by **the emitter
reusing one C local for values whose lives do not overlap**. That is slot
colouring done by the compiler itself, not by C scoping. It is still the C
emitter's work and still needs no second backend.

**Are panel 107's prediction and 813 one question?** One lever, two gauges.
813 is the lever: give slots and temporaries a life shorter than the function.
107's row is a gauge on the compiler's own frames, and 813's recursion
ceilings (323 at `-O0`, 760 at `-O2`, 166 under `--sanitize`, the comment of
2026-11-08) are a gauge on a program's. They belong in one home and are scored
by one instrument, `-fstack-usage`, but they remain two rows: a prediction
scored true or false, and a feature delivered or closed with its reason.

## Q-C, only where it touches my veto

My brief does not ask Q-C. My veto, a falsifier that cannot be checked,
reaches three of its options:

- **Option 3, a refusal by property alone** (*a code generator whose path
  leaves out clang's reading of the headers*), **does not express the
  author's never.** A QBE backend that left the header check to clang
  (Q-A, candidate 3) has the property and would be allowed. The property is a
  good **reason**, but it is no boundary.
- **Option 5, no Part 6 row** (the refusal in §3.2 or Part 2), puts a
  permanent refusal where no falsifier is asked. That is what
  `docs/design.md:3617-3620` calls *the cheapest possible way to make the most
  expensive kind of commitment*. The falsifier here **can** be checked (Q-A,
  candidates 1 and the one I add), so there is no reason to avoid the rule.
  **Option 7** (unplaced) is for what was examined and **not** refused
  (`:4129-4131`), which is the opposite of *never*.
- **Option 2, QBE by name**, refuses cproc as row 91's C compiler by accident.
  It also leaves *Later still: LLVM textual `.ll`, or wasm* scheduled in Part 7
  with no instrument to redeem it, as point 1 was.

**What I would adopt** is options 1 and 4 together: **a Part 6 row refusing a
code generator that reads the IR and writes anything but C** (QBE, LLVM `.ll`,
wasm from the IR). It would say in so many words that three things are **not**
refused: a C compiler below the emitter, whatever it is built on; a second
emission of C from the IR for another C compiler; and a consumer of the IR
that writes no code (`cli/`'s header questions, an interpreter, the verifier).
Its reasons should be compiler facts, more than *no headers* (Q-A, 3), and its
falsifiers are Q-A's 1 and the one I add. The passages that contradict it
change with it: `:880` and `:886` are struck as *future backends*, and
`:700-701` and `:4804` are restated as *the emitted C compiled to wasm*,
because Part 2's frontend needs a wasm **target**, not a wasm **backend of
the IR**. That is an inference about the wording, and the spec-warden's to
judge.

## Verdicts

- **Q-B**: adopt *weakened, naming its instrument*. Until the move,
  *no module of `compiler/ir/` names the emitter*; after it, *no chain of
  `use` lines from `compiler/ir/` reaches `compiler/emit/`*, held by a check of
  `layout_top.hero`'s shape. *Kept and redeemed by an IR interpreter* is
  acceptable with a Principle 0 ticket. **Refuse** *kept without an
  instrument* (**veto**: with no second backend the sentence cannot be
  redeemed, and it would be a claim nothing checks) and *inverted* (false of
  the `use` graph and of `ir/emissions.hero:5`).
- **Q-A**: the falsifiers that can be checked are a platform among the legs
  with an assembler and a linker and no C compiler, and a needed program C
  cannot express, as a `tests/golden/run/` case. **Refuse** the sixth oracle
  as a falsifier: it falsifies *no differential oracle*, and an IR interpreter
  answers that.
- **Q-D**: none of the four is a backend of the IR. The tcc route is, today,
  **a second emission of C**, and the text must leave that open by name.
  cproc's QBE is kept apart only by refusing on what is read, not on a name.
- **Q-E**: panel 019's mortgage **lapsed by withdrawal**, and the decision
  stands. Panel 107's row is **scored where 813 is decided**, M-homed-issues,
  by one `-fstack-usage` compile, unrun here. **813's home is M-homed-issues**,
  a repair to emission with no ruling needed, and its re-check of 2026-11-08
  is wrong to send it to a second backend.

## Predictions

1. **Feature 813, at its outcome in M-homed-issues.** A repair that only
   declares the emitter's temporaries inside the block that uses them moves
   `h_synexpr_compared`'s `-O0` frame (`-fstack-usage` over
   `examples/interpreter`'s C) by **at most 16 bytes**, and the `-O0`
   recursion ceiling of 323 by **0 levels**. Only a repair that reuses one C
   local for values whose lives do not overlap moves either. Falsified if
   per-block declarations alone move that frame by more than 16 bytes.
2. **The `use` graph, whenever the move lands.** Moving
   `emit/key_pointer.hero` and `synth.field_types` and
   `synth.case_field_types` into `check/`, at **at most 150 changed lines** by
   `git diff --stat`, makes `critic-closure.py` print
   `emit/ modules reached 0`, with no other edit.

## Framing facts of the briefs I found false or misleading

1. **My brief**: *`key_pointer.hero`'s header says a key reaching an address
   has no hash this backend can write, and the checker asks it*, put as a
   possible *refusal of the language grounded in what the C backend can
   write*. The checker asks it for spec § 11's thread rule (`:393`), which is
   the language's. The hash refusal belongs to `emit/gate.hero:323`, labelled
   `unsupported_kind`, *the program is fine and this compiler is unfinished*
   (`:20-21`). So: false for the checker, and a backend limit (not a language
   rule) for the gate.
2. **The shared brief, Q-B**: *the chain of `use` lines does reach the
   emitter ... through `ir/dominators` to `checker`*. True, but misleading:
   with `checker` cut, the IR's closure reaches 0 `emit/` modules, and
   `checker` alone reaches the same four. The edge is the checker's.
3. **My brief**: *`git ls-files 'tests/golden/ir/*' | wc -l` gives the cases
   there are*. It prints 58, which is files: 29 cases, each a `.hero` and an
   `.expected`.
4. **The critic's report, § 4**: *`use ir` or `use ir/` lines by directory:
   emit 98, ir 34, cli 14, check 1, top 1*. Those are **files**. The lines
   are 196, 138, 29, 1 and 7 (`git grep -n -E '^use ir(/|$)'`, counted by
   directory).
5. **The critic's report, finding 5**: *whether gcc already compiles the
   emitted C ... is unrun here*. The CI compiles the seed, the compiler's own
   emitted C, with gcc on Linux and requires byte-identical emission from the
   two stage-1 compilers (`.github/workflows/ci.yml:1052-1070`). For a user
   program's C, with its header assertions, it is unrun.
6. **Not a brief fact, but a trap for any judge**: `compiler/ir/interp.hero`
   lowers `f"..."` and is not an interpreter of the IR.
7. **The text being edited**: Part 7 item 15's *~500 lines from the same IR*
   (`docs/design.md:4266-4267`). Today `compiler/emit/` is 47,404 lines in
   191 files, plus `emit.hero`'s 435 (the brief's command, run again). By a
   file-name heuristic, which is an inference, 81 files and 22,463 lines are
   the FFI boundary and 110 files and 24,941 lines the rest. If the struck
   item stays as history, that number must not read as a live estimate.

## Status

Done 2026-12-03. Nothing was built, and nothing was written in the tree but
this file.
